#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
#include "machine.h"
#include "compat/ccpu/lifecycle_interface.h"
#include "compat/ccpu/abi_interface.h"
#include "compat/platform_interface.h"
#include "compat/media_snapshot_interface.h"
#include "compat/sb_midi_interface.h"
#include "compat/sb_pcm_interface.h"
#include "compat/sb_resources_interface.h"
#include "compat/dib_surface_interface.h"
#include "snapshot.h"
#include "lib/storage/medium_interface.h"

#include <stdio.h>

/* CCPU's standalone executor entry points.  The wrapper intentionally calls
 * the core directly instead of the historical host shim. */
extern void sas_init(unsigned long size);
extern void sas_term(void);
extern unsigned long c_sas_memory_size(void);
extern void gfi_init(void);
extern void *Gdp;
extern void *setup_global_data_ptr(void);
extern void setup_vga_globals(void);
extern void app_softpc_compat_ccpu_install_video_vector(void);
extern void reset(void);
extern void (*ica_clear_int_func)(unsigned long adapter, unsigned long line);
extern int soft_reset;
extern void mouse_send(int delta_x, int delta_y, int left, int right);
extern void host_timer_shutdown(void);
extern void q_event_init(void);
extern void tic_event_init(void);
extern void host_lpt_close_all(void);
extern void host_com_close_all(void);
extern int SbTerminate(void);
extern FILE *trace_file;

#define APP_SOFTPC_MACHINE_FIXED_RAM_BYTES (16ul * 1024ul * 1024ul)
#define APP_SOFTPC_MACHINE_MEDIA_PATH_MAX 1024u

typedef struct app_softpc_machine_medium {
    char path[APP_SOFTPC_MACHINE_MEDIA_PATH_MAX];
    lib_storage_medium_mode mode;
} app_softpc_machine_medium;

struct app_softpc_machine {
    app_softpc_machine_medium floppy;
    app_softpc_machine_medium hard_disk;
    lib_u32 startup_bytes;
    lib_u8 startup_sb;
    int startup_media;
    int reset;
    int hardware_initialized;
};

static int app_softpc_machine_configure_medium(app_softpc_machine_medium *medium, const char *path,
    lib_storage_medium_mode mode)
{
    lib_size length;
    if (path == NULL) path = "";
    length = lib_text_length(path);
    if (length >= sizeof(medium->path)) return 0;
    lib_memory_copy(medium->path, path, length + 1u);
    medium->mode = mode;
    return 1;
}

static const char *app_softpc_machine_medium_path(const app_softpc_machine_medium *medium)
{
    return medium->path[0] ? medium->path : NULL;
}

static int app_softpc_machine_probe_floppy(const char *path, lib_storage_medium_mode mode)
{
    lib_storage_medium *medium = NULL;
    lib_size bytes;
    if (path == NULL) return 1;
    if (lib_storage_medium_open(path, mode, &medium) != LIB_STATUS_OK) return 0;
    bytes = lib_storage_medium_byte_count(medium);
    return lib_storage_medium_destroy(&medium) == LIB_STATUS_OK &&
        app_softpc_compat_floppy_size_supported(bytes);
}

app_softpc_machine_result app_softpc_machine_create(const app_softpc_machine_options *options,
    app_softpc_machine **machine_out)
{
    app_softpc_machine *machine;
    if (machine_out != NULL) *machine_out = NULL;
    if (options == NULL || machine_out == NULL ||
        options->floppy_mode > LIB_STORAGE_MEDIUM_OVERLAY ||
        options->hard_disk_mode > LIB_STORAGE_MEDIUM_OVERLAY)
        return APP_SOFTPC_MACHINE_INVALID_ARGUMENT;
    machine = lib_allocate_zero(1u, sizeof(*machine));
    if (machine == NULL) return APP_SOFTPC_MACHINE_IO_ERROR;
    machine->startup_sb = options->sb_resources;
    machine->startup_bytes = options->memory_bytes ? options->memory_bytes : APP_SOFTPC_MACHINE_FIXED_RAM_BYTES;
    if (machine->startup_bytes < APP_SOFTPC_MACHINE_MINIMUM_RAM_BYTES ||
        !softpc_host_configure_sb(options->sb_resources) ||
        !app_softpc_machine_configure_medium(&machine->floppy, options->floppy_path, options->floppy_mode) ||
        !app_softpc_machine_configure_medium(&machine->hard_disk, options->hard_disk_path, options->hard_disk_mode) ||
        !app_softpc_compat_host_com_set_output_path(0, options->serial_output_path) ||
        !app_softpc_compat_host_lpt_set_output_path(0, options->printer_output_path)) {
        lib_release(machine);
        return APP_SOFTPC_MACHINE_INVALID_ARGUMENT;
    }
    if (app_softpc_compat_sb_midi_prepare() != LIB_STATUS_OK) {
        lib_release(machine);
        return APP_SOFTPC_MACHINE_IO_ERROR;
    }
    *machine_out = machine;
    return APP_SOFTPC_MACHINE_OK;
}

app_softpc_machine_result app_softpc_machine_reset(app_softpc_machine *machine)
{
    return app_softpc_machine_reset_for_image(machine, NULL);
}

static int app_softpc_machine_mount_media(app_softpc_machine *machine, const app_softpc_machine_snapshot_image *image)
{
    if (image) {
        machine->startup_media = 0;
        return app_softpc_compat_media_archive_restore(image->media) == LIB_STATUS_OK;
    }
    if (machine->startup_media) return 1;
    app_softpc_compat_platform_floppy_detach();
    if (!app_softpc_compat_platform_hdd_attach(app_softpc_machine_medium_path(&machine->hard_disk), machine->hard_disk.mode) ||
        !app_softpc_compat_platform_floppy_attach(app_softpc_machine_medium_path(&machine->floppy), machine->floppy.mode))
        return 0;
    machine->startup_media = 1;
    return 1;
}

static void app_softpc_machine_release_hardware_memory(void)
{
    app_softpc_compat_standalone_text_release();
    lib_release(Gdp);
    Gdp = NULL;
    sas_term();
}

app_softpc_machine_result app_softpc_machine_reset_for_image(app_softpc_machine *machine,
    const app_softpc_machine_snapshot_image *image)
{
    if (machine == NULL) return APP_SOFTPC_MACHINE_INVALID_ARGUMENT;
    lib_u32 bytes = image ? image->ccpu.sas.memory_bytes : machine->startup_bytes;
    lib_u8 resources = image ? app_softpc_compat_devices_device_archive_sb_resources(image->devices) :
        machine->startup_sb;
    /* Cancel old DMA/IRQ events before reset recreates their queues/tables. */
    if (machine->hardware_initialized && !SbTerminate())
        return APP_SOFTPC_MACHINE_IO_ERROR;
    if (!softpc_host_configure_sb(resources)) return APP_SOFTPC_MACHINE_INVALID_ARGUMENT;
    app_softpc_compat_ccpu_lifecycle_clear_exit();
    /* A public cold run starts only after the executor completed the prior
       run. CCPU's private asynchronous-event map is not reset by
       c_cpu_reset(), so old-run bits must not redirect the new reset vector. */
    app_softpc_compat_ccpu_lifecycle_clear_pending_interrupts();
    /* SAS loads ROM through linear addresses. Leave the previous guest's
       paging context before rebuilding RAM and entering BIOS POST. */
    trace_file = stderr;
    c_cpu_init();
    if (!machine->hardware_initialized || bytes != c_sas_memory_size()) {
        if (machine->hardware_initialized) sas_term();
        sas_init(bytes);
    }
    if (!machine->hardware_initialized) {
        app_softpc_compat_device_bop_register_machine_services();
        gfi_init();
        if (setup_global_data_ptr() == NULL) {
            sas_term();
            return APP_SOFTPC_MACHINE_IO_ERROR;
        }
        lib_memory_set(Gdp, 0, 64u * 1024u);
        setup_vga_globals();
        app_softpc_compat_ccpu_install_video_vector();
        app_softpc_compat_platform_bind_reset_host_functions();
        /* nt_init_screen() immediately issues the original C-VID dirty
           notification.  Its generated vector and data carrier therefore
           have to exist before the renderer host is initialized. */
        if (!app_softpc_compat_platform_video_buffers_init()) {
            app_softpc_machine_release_hardware_memory();
            return APP_SOFTPC_MACHINE_IO_ERROR;
        }
        machine->hardware_initialized = 1;
    }
    host_lpt_close_all();
    if (!app_softpc_machine_mount_media(machine, image)) return APP_SOFTPC_MACHINE_IO_ERROR;
    /* The original non-NT reset path creates queues only on a soft reset.
       A standalone first boot needs them before its original FDC POST. */
    q_event_init();
    tic_event_init();
    /* This public standalone operation is the monitor's cold-start boundary,
       not the guest's hardware warm-reset line.  Reusing `machine` after a
       stopped run must therefore repeat the original cold initialisation
       (FDC, mouse and fixed-disk setup included).  Guest Ctrl+Alt+Del still
       reaches CCPU's independent CPU reset path and retains its original
       warm-reset semantics. */
    soft_reset = 0;
    reset();
    /* The original reset recreates the keyboard controller, but an IRQ1 that
       was already asserted by the completed standalone run is an interrupt
       line, not controller state.  Drop that line at the cold-run boundary;
       the new controller will assert it again only for new input. */
    if (ica_clear_int_func != NULL)
        ica_clear_int_func(0u, 1u);
    app_softpc_compat_platform_keyboard_discard_stale_output();
    /* reset() can service the old PIC line while rebuilding devices. Clear
       the CCPU delivery map after that final line drop, rather than only
       before reset(), so no old IRQ1 reaches the new boot image. */
    app_softpc_compat_ccpu_lifecycle_clear_pending_interrupts();
    app_softpc_compat_platform_reset_boot_clock();
    if (!app_softpc_compat_platform_executor_ready()) return APP_SOFTPC_MACHINE_IO_ERROR;
    machine->reset = 1;
    return APP_SOFTPC_MACHINE_OK;
}

lib_u32 app_softpc_machine_memory_bytes(const app_softpc_machine *machine)
{
    if (!machine) return 0;
    return machine->hardware_initialized ? c_sas_memory_size() : machine->startup_bytes;
}

app_softpc_machine_result app_softpc_machine_key_scancode(app_softpc_machine *machine,
    lib_u8 scan_code)
{
    if (machine == NULL || !machine->reset)
        return APP_SOFTPC_MACHINE_INVALID_ARGUMENT;
    return app_softpc_compat_platform_keyboard_scancode((unsigned char)scan_code) ?
        APP_SOFTPC_MACHINE_OK : APP_SOFTPC_MACHINE_IO_ERROR;
}

app_softpc_machine_result app_softpc_machine_key_number(app_softpc_machine *machine,
    lib_u8 key_number, lib_u8 released)
{
    if (machine == NULL || !machine->reset || key_number == 0u)
        return APP_SOFTPC_MACHINE_INVALID_ARGUMENT;
    return app_softpc_compat_platform_keyboard_key((int)key_number, released != 0u) ?
        APP_SOFTPC_MACHINE_OK : APP_SOFTPC_MACHINE_IO_ERROR;
}

app_softpc_machine_result app_softpc_machine_mouse_input(app_softpc_machine *machine,
    lib_i32 delta_x, lib_i32 delta_y, lib_u8 left_down, lib_u8 right_down)
{
    if (machine == NULL || !machine->reset)
        return APP_SOFTPC_MACHINE_INVALID_ARGUMENT;
    mouse_send((int)delta_x, (int)delta_y, left_down != 0u, right_down != 0u);
    /* Windows' V7 driver can update its software cursor through its virtual
       display path without an ordinary mapped VGA write.  Ask the imported
       renderer for its own complete refresh after a real InPort event. */
    app_softpc_compat_platform_presentation_request_refresh();
    return APP_SOFTPC_MACHINE_OK;
}

app_softpc_machine_result app_softpc_machine_set_floppy(app_softpc_machine *machine,
    const char *path, lib_storage_medium_mode mode)
{
    app_softpc_machine_medium floppy = {0};
    if (machine == NULL || mode > LIB_STORAGE_MEDIUM_OVERLAY ||
        !app_softpc_machine_configure_medium(&floppy, path, path ? mode : machine->floppy.mode))
        return APP_SOFTPC_MACHINE_INVALID_ARGUMENT;
    if (!(machine->hardware_initialized ? app_softpc_compat_platform_floppy_attach(path, mode) :
            app_softpc_machine_probe_floppy(path, mode)))
        return APP_SOFTPC_MACHINE_IO_ERROR;
    machine->floppy = floppy;
    return APP_SOFTPC_MACHINE_OK;
}

app_softpc_machine_result app_softpc_machine_read_physical(const app_softpc_machine *machine,
    lib_u32 address, void *buffer, lib_u32 bytes)
{
    if (machine == NULL || buffer == NULL || !machine->reset || bytes == 0u)
        return APP_SOFTPC_MACHINE_INVALID_ARGUMENT;
    return app_softpc_compat_platform_read_physical((unsigned long)address,
        (unsigned char *)buffer, (unsigned long)bytes) ?
        APP_SOFTPC_MACHINE_OK : APP_SOFTPC_MACHINE_INVALID_ARGUMENT;
}

app_softpc_machine_result app_softpc_machine_write_physical(app_softpc_machine *machine,
    lib_u32 address, const void *buffer, lib_u32 bytes)
{
    if (machine == NULL || buffer == NULL || !machine->reset || bytes == 0u)
        return APP_SOFTPC_MACHINE_INVALID_ARGUMENT;
    return app_softpc_compat_platform_write_physical((unsigned long)address,
        (const unsigned char *)buffer, (unsigned long)bytes) ?
        APP_SOFTPC_MACHINE_OK : APP_SOFTPC_MACHINE_INVALID_ARGUMENT;
}

app_softpc_machine_result app_softpc_machine_run(app_softpc_machine *machine)
{
    if (machine == NULL || !machine->reset)
        return APP_SOFTPC_MACHINE_INVALID_ARGUMENT;
    if (!app_softpc_compat_platform_executor_ready()) return APP_SOFTPC_MACHINE_IO_ERROR;
    c_cpu_simulate();
    app_softpc_compat_ccpu_lifecycle_clear_exit();
    return app_softpc_compat_platform_executor_ready() ? APP_SOFTPC_MACHINE_OK :
        APP_SOFTPC_MACHINE_IO_ERROR;
}

void app_softpc_machine_request_wake(app_softpc_machine *machine)
{
    if (machine != NULL && machine->reset)
        app_softpc_compat_platform_request_executor_wake();
}

void app_softpc_machine_request_stop(app_softpc_machine *machine)
{
    if (machine != NULL && machine->reset) {
        app_softpc_compat_ccpu_lifecycle_request_exit();
        /* Compat retains cancellation failures for SbGetStatus on the executor. */
        (void)app_softpc_compat_sb_midi_cancel();
        app_softpc_compat_platform_request_executor_wake();
    }
}

void app_softpc_machine_set_heartbeat(app_softpc_machine *machine, int enabled)
{
    if (machine == NULL || !machine->reset) return;
    app_softpc_compat_platform_set_runtime_heartbeat(enabled);
}

void app_softpc_machine_set_executor_callback(app_softpc_machine *machine,
    app_softpc_machine_executor_callback callback, void *context)
{
    if (machine == NULL) return;
    app_softpc_compat_platform_set_executor_callback(callback, context);
}

app_softpc_machine_result app_softpc_machine_instruction_pointer(
    const app_softpc_machine *machine, lib_u16 *cs, lib_u32 *eip)
{
    if (machine == NULL || cs == NULL || eip == NULL || !machine->reset)
        return APP_SOFTPC_MACHINE_INVALID_ARGUMENT;
    *cs = (lib_u16)c_getCS();
    *eip = (lib_u32)c_getEIP();
    return APP_SOFTPC_MACHINE_OK;
}

int app_softpc_machine_presentation_is_graphics(const app_softpc_machine *machine)
{
    return machine->reset && app_softpc_compat_platform_presentation_is_graphics();
}

int app_softpc_machine_presentation_take_dirty(const app_softpc_machine *machine,
    lib_i32 *left, lib_i32 *top, lib_i32 *right, lib_i32 *bottom)
{
    long native_left;
    long native_top;
    long native_right;
    long native_bottom;
    if (!machine->reset || !softpc_standalone_dib_take_dirty(
            &native_left, &native_top, &native_right, &native_bottom)) return 0;
    *left = (lib_i32)native_left;
    *top = (lib_i32)native_top;
    *right = (lib_i32)native_right;
    *bottom = (lib_i32)native_bottom;
    return 1;
}

int app_softpc_machine_presentation_dib(const app_softpc_machine *machine,
    const void **bits_out, const void **info_out, lib_u32 *width_out,
    lib_u32 *height_out)
{
    unsigned long width;
    unsigned long height;
    if (machine == NULL ||
        !app_softpc_compat_standalone_dib_surface(bits_out, info_out, &width, &height))
        return 0;
    *width_out = (lib_u32)width;
    *height_out = (lib_u32)height;
    return 1;
}

int app_softpc_machine_presentation_take_text_dirty(const app_softpc_machine *machine)
{
    return machine->reset && app_softpc_compat_standalone_text_take_dirty();
}

lib_status app_softpc_machine_presentation_text(const app_softpc_machine *machine,
    const void **cells_out, lib_u32 *columns_out, lib_u32 *rows_out,
    lib_u32 *stride_out, lib_u32 *cell_bytes_out, lib_bool *available)
{
    unsigned long columns;
    unsigned long rows;
    unsigned long stride;
    unsigned long cell_bytes;
    unsigned long visible_columns, visible_rows;
    *available = LIB_FALSE;
    if (!machine->reset || !app_softpc_compat_platform_presentation_text_extent(
            &visible_columns, &visible_rows)) return LIB_STATUS_OK;
    if (!app_softpc_compat_standalone_text_surface(cells_out,
            &columns, &rows, &stride, &cell_bytes)) return LIB_STATUS_NO_MEMORY;
    /* A newly selected geometry is not a frame until its painter wrote it. */
    if (columns != visible_columns || rows != visible_rows) return LIB_STATUS_OK;
    *columns_out = (lib_u32)columns;
    *rows_out = (lib_u32)rows;
    *stride_out = (lib_u32)stride;
    *cell_bytes_out = (lib_u32)cell_bytes;
    *available = LIB_TRUE;
    return LIB_STATUS_OK;
}

int app_softpc_machine_presentation_fonts(const app_softpc_machine *machine,
    lib_u8 primary[256u * 32u], lib_u8 secondary[256u * 32u],
    lib_u32 *height_out, lib_u32 *attribute_select_out)
{
    return machine->reset &&
        app_softpc_compat_platform_presentation_fonts(primary, secondary, height_out, attribute_select_out);
}

app_softpc_machine_result app_softpc_machine_destroy(app_softpc_machine *machine)
{
    if (machine == NULL) return APP_SOFTPC_MACHINE_OK;
    if (machine->hardware_initialized) {
        app_softpc_compat_platform_set_runtime_heartbeat(0);
        if (!SbTerminate() || app_softpc_compat_sb_pcm_dispose() != LIB_STATUS_OK)
            return APP_SOFTPC_MACHINE_IO_ERROR;
        app_softpc_compat_platform_set_executor_callback(NULL, NULL);
        host_timer_shutdown();
        host_lpt_close_all();
        host_com_close_all();
        app_softpc_compat_platform_hdd_detach();
        app_softpc_compat_platform_floppy_detach();
        c_cpu_terminate();
        app_softpc_machine_release_hardware_memory();
    }
    if (app_softpc_compat_sb_midi_dispose() != LIB_STATUS_OK)
        return APP_SOFTPC_MACHINE_IO_ERROR;
    lib_release(machine);
    return APP_SOFTPC_MACHINE_OK;
}
