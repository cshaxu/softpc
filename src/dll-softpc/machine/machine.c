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
#include "compat/surface_interface.h"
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
extern void dll_softpc_compat_ccpu_install_video_vector(void);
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

#define DLL_SOFTPC_MACHINE_FIXED_RAM_BYTES (16ul * 1024ul * 1024ul)
#define DLL_SOFTPC_MACHINE_MEDIA_PATH_MAX 1024u

typedef struct dll_softpc_machine_medium {
    char path[DLL_SOFTPC_MACHINE_MEDIA_PATH_MAX];
    lib_storage_medium_mode mode;
} dll_softpc_machine_medium;

struct dll_softpc_machine {
    dll_softpc_machine_medium floppy;
    dll_softpc_machine_medium hard_disk;
    lib_u32 startup_bytes;
    lib_u8 startup_sb;
    int startup_media;
    int reset;
    int hardware_initialized;
};

static int dll_softpc_machine_configure_medium(dll_softpc_machine_medium *medium, const char *path,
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

static const char *dll_softpc_machine_medium_path(const dll_softpc_machine_medium *medium)
{
    return medium->path[0] ? medium->path : NULL;
}

static int dll_softpc_machine_probe_floppy(const char *path, lib_storage_medium_mode mode)
{
    lib_storage_medium *medium = NULL;
    lib_size bytes;
    if (path == NULL) return 1;
    if (lib_storage_medium_open(path, mode, &medium) != LIB_STATUS_OK) return 0;
    bytes = lib_storage_medium_byte_count(medium);
    return lib_storage_medium_destroy(&medium) == LIB_STATUS_OK &&
        dll_softpc_compat_floppy_size_supported(bytes);
}

dll_softpc_machine_result dll_softpc_machine_create(const dll_softpc_machine_options *options,
    dll_softpc_machine **machine_out)
{
    dll_softpc_machine *machine;
    if (machine_out != NULL) *machine_out = NULL;
    if (options == NULL || machine_out == NULL ||
        options->floppy_mode > LIB_STORAGE_MEDIUM_OVERLAY ||
        options->hard_disk_mode > LIB_STORAGE_MEDIUM_OVERLAY)
        return DLL_SOFTPC_MACHINE_INVALID_ARGUMENT;
    machine = lib_allocate_zero(1u, sizeof(*machine));
    if (machine == NULL) return DLL_SOFTPC_MACHINE_IO_ERROR;
    machine->startup_sb = options->sb_resources;
    machine->startup_bytes = options->memory_bytes ? options->memory_bytes : DLL_SOFTPC_MACHINE_FIXED_RAM_BYTES;
    if (machine->startup_bytes < DLL_SOFTPC_MACHINE_MINIMUM_RAM_BYTES ||
        !softpc_host_configure_sb(options->sb_resources) ||
        !dll_softpc_machine_configure_medium(&machine->floppy, options->floppy_path, options->floppy_mode) ||
        !dll_softpc_machine_configure_medium(&machine->hard_disk, options->hard_disk_path, options->hard_disk_mode) ||
        !dll_softpc_compat_host_com_set_output_path(0, options->serial_output_path) ||
        !dll_softpc_compat_host_lpt_set_output_path(0, options->printer_output_path)) {
        lib_release(machine);
        return DLL_SOFTPC_MACHINE_INVALID_ARGUMENT;
    }
    if (dll_softpc_compat_sb_midi_prepare() != LIB_STATUS_OK) {
        lib_release(machine);
        return DLL_SOFTPC_MACHINE_IO_ERROR;
    }
    *machine_out = machine;
    return DLL_SOFTPC_MACHINE_OK;
}

dll_softpc_machine_result dll_softpc_machine_reset(dll_softpc_machine *machine)
{
    return dll_softpc_machine_reset_for_image(machine, NULL);
}

static int dll_softpc_machine_mount_media(dll_softpc_machine *machine, const dll_softpc_machine_snapshot_image *image)
{
    if (image) {
        machine->startup_media = 0;
        return dll_softpc_compat_media_archive_restore(image->media) == LIB_STATUS_OK;
    }
    if (machine->startup_media) return 1;
    dll_softpc_compat_platform_floppy_detach();
    if (!dll_softpc_compat_platform_hdd_attach(dll_softpc_machine_medium_path(&machine->hard_disk), machine->hard_disk.mode) ||
        !dll_softpc_compat_platform_floppy_attach(dll_softpc_machine_medium_path(&machine->floppy), machine->floppy.mode))
        return 0;
    machine->startup_media = 1;
    return 1;
}

static void dll_softpc_machine_release_hardware_memory(void)
{
    dll_softpc_compat_standalone_text_release();
    lib_release(Gdp);
    Gdp = NULL;
    sas_term();
}

dll_softpc_machine_result dll_softpc_machine_reset_for_image(dll_softpc_machine *machine,
    const dll_softpc_machine_snapshot_image *image)
{
    if (machine == NULL) return DLL_SOFTPC_MACHINE_INVALID_ARGUMENT;
    lib_u32 bytes = image ? image->ccpu.sas.memory_bytes : machine->startup_bytes;
    lib_u8 resources = image ? dll_softpc_compat_devices_device_archive_sb_resources(image->devices) :
        machine->startup_sb;
    /* Cancel old DMA/IRQ events before reset recreates their queues/tables. */
    if (machine->hardware_initialized && !SbTerminate())
        return DLL_SOFTPC_MACHINE_IO_ERROR;
    if (!softpc_host_configure_sb(resources)) return DLL_SOFTPC_MACHINE_INVALID_ARGUMENT;
    dll_softpc_compat_ccpu_lifecycle_clear_exit();
    /* A public cold run starts only after the executor completed the prior
       run. CCPU's private asynchronous-event map is not reset by
       c_cpu_reset(), so old-run bits must not redirect the new reset vector. */
    dll_softpc_compat_ccpu_lifecycle_clear_pending_interrupts();
    /* SAS loads ROM through linear addresses. Leave the previous guest's
       paging context before rebuilding RAM and entering BIOS POST. */
    trace_file = stderr;
    c_cpu_init();
    if (!machine->hardware_initialized || bytes != c_sas_memory_size()) {
        if (machine->hardware_initialized) sas_term();
        sas_init(bytes);
    }
    if (!machine->hardware_initialized) {
        dll_softpc_compat_device_bop_register_machine_services();
        gfi_init();
        if (setup_global_data_ptr() == NULL) {
            sas_term();
            return DLL_SOFTPC_MACHINE_IO_ERROR;
        }
        lib_memory_set(Gdp, 0, 64u * 1024u);
        setup_vga_globals();
        dll_softpc_compat_ccpu_install_video_vector();
        dll_softpc_compat_platform_bind_reset_host_functions();
        /* nt_init_screen() immediately issues the original C-VID dirty
           notification.  Its generated vector and data carrier therefore
           have to exist before the renderer host is initialized. */
        if (!dll_softpc_compat_platform_video_buffers_init()) {
            dll_softpc_machine_release_hardware_memory();
            return DLL_SOFTPC_MACHINE_IO_ERROR;
        }
        machine->hardware_initialized = 1;
    }
    host_lpt_close_all();
    if (!dll_softpc_machine_mount_media(machine, image)) return DLL_SOFTPC_MACHINE_IO_ERROR;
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
    dll_softpc_compat_platform_keyboard_discard_stale_output();
    /* reset() can service the old PIC line while rebuilding devices. Clear
       the CCPU delivery map after that final line drop, rather than only
       before reset(), so no old IRQ1 reaches the new boot image. */
    dll_softpc_compat_ccpu_lifecycle_clear_pending_interrupts();
    dll_softpc_compat_platform_reset_boot_clock();
    if (!dll_softpc_compat_platform_executor_ready()) return DLL_SOFTPC_MACHINE_IO_ERROR;
    machine->reset = 1;
    return DLL_SOFTPC_MACHINE_OK;
}

lib_u32 dll_softpc_machine_memory_bytes(const dll_softpc_machine *machine)
{
    if (!machine) return 0;
    return machine->hardware_initialized ? c_sas_memory_size() : machine->startup_bytes;
}

dll_softpc_machine_result dll_softpc_machine_key_scancode(dll_softpc_machine *machine,
    lib_u8 scan_code)
{
    if (machine == NULL || !machine->reset)
        return DLL_SOFTPC_MACHINE_INVALID_ARGUMENT;
    return dll_softpc_compat_platform_keyboard_scancode((unsigned char)scan_code) ?
        DLL_SOFTPC_MACHINE_OK : DLL_SOFTPC_MACHINE_IO_ERROR;
}

dll_softpc_machine_result dll_softpc_machine_key_number(dll_softpc_machine *machine,
    lib_u8 key_number, lib_u8 released)
{
    if (machine == NULL || !machine->reset || key_number == 0u)
        return DLL_SOFTPC_MACHINE_INVALID_ARGUMENT;
    return dll_softpc_compat_platform_keyboard_key((int)key_number, released != 0u) ?
        DLL_SOFTPC_MACHINE_OK : DLL_SOFTPC_MACHINE_IO_ERROR;
}

dll_softpc_machine_result dll_softpc_machine_mouse_input(dll_softpc_machine *machine,
    lib_i32 delta_x, lib_i32 delta_y, lib_u8 left_down, lib_u8 right_down)
{
    if (machine == NULL || !machine->reset)
        return DLL_SOFTPC_MACHINE_INVALID_ARGUMENT;
    mouse_send((int)delta_x, (int)delta_y, left_down != 0u, right_down != 0u);
    /* Windows' V7 driver can update its software cursor through its virtual
       display path without an ordinary mapped VGA write.  Ask the imported
       renderer for its own complete refresh after a real InPort event. */
    dll_softpc_compat_platform_presentation_request_refresh();
    return DLL_SOFTPC_MACHINE_OK;
}

dll_softpc_machine_result dll_softpc_machine_set_floppy(dll_softpc_machine *machine,
    const char *path, lib_storage_medium_mode mode)
{
    dll_softpc_machine_medium floppy = {0};
    if (machine == NULL || mode > LIB_STORAGE_MEDIUM_OVERLAY ||
        !dll_softpc_machine_configure_medium(&floppy, path, path ? mode : machine->floppy.mode))
        return DLL_SOFTPC_MACHINE_INVALID_ARGUMENT;
    if (!(machine->hardware_initialized ? dll_softpc_compat_platform_floppy_attach(path, mode) :
            dll_softpc_machine_probe_floppy(path, mode)))
        return DLL_SOFTPC_MACHINE_IO_ERROR;
    machine->floppy = floppy;
    return DLL_SOFTPC_MACHINE_OK;
}

dll_softpc_machine_result dll_softpc_machine_read_physical(const dll_softpc_machine *machine,
    lib_u32 address, void *buffer, lib_u32 bytes)
{
    if (machine == NULL || buffer == NULL || !machine->reset || bytes == 0u)
        return DLL_SOFTPC_MACHINE_INVALID_ARGUMENT;
    return dll_softpc_compat_platform_read_physical((unsigned long)address,
        (unsigned char *)buffer, (unsigned long)bytes) ?
        DLL_SOFTPC_MACHINE_OK : DLL_SOFTPC_MACHINE_INVALID_ARGUMENT;
}

dll_softpc_machine_result dll_softpc_machine_write_physical(dll_softpc_machine *machine,
    lib_u32 address, const void *buffer, lib_u32 bytes)
{
    if (machine == NULL || buffer == NULL || !machine->reset || bytes == 0u)
        return DLL_SOFTPC_MACHINE_INVALID_ARGUMENT;
    return dll_softpc_compat_platform_write_physical((unsigned long)address,
        (const unsigned char *)buffer, (unsigned long)bytes) ?
        DLL_SOFTPC_MACHINE_OK : DLL_SOFTPC_MACHINE_INVALID_ARGUMENT;
}

dll_softpc_machine_result dll_softpc_machine_run(dll_softpc_machine *machine)
{
    if (machine == NULL || !machine->reset)
        return DLL_SOFTPC_MACHINE_INVALID_ARGUMENT;
    if (!dll_softpc_compat_platform_executor_ready()) return DLL_SOFTPC_MACHINE_IO_ERROR;
    c_cpu_simulate();
    dll_softpc_compat_ccpu_lifecycle_clear_exit();
    return dll_softpc_compat_platform_executor_ready() ? DLL_SOFTPC_MACHINE_OK :
        DLL_SOFTPC_MACHINE_IO_ERROR;
}

void dll_softpc_machine_request_wake(dll_softpc_machine *machine)
{
    if (machine != NULL && machine->reset)
        dll_softpc_compat_platform_request_executor_wake();
}

void dll_softpc_machine_request_stop(dll_softpc_machine *machine)
{
    if (machine != NULL && machine->reset) {
        dll_softpc_compat_ccpu_lifecycle_request_exit();
        /* Compat retains cancellation failures for SbGetStatus on the executor. */
        (void)dll_softpc_compat_sb_midi_cancel();
        dll_softpc_compat_platform_request_executor_wake();
    }
}

void dll_softpc_machine_set_heartbeat(dll_softpc_machine *machine, int enabled)
{
    if (machine == NULL || !machine->reset) return;
    dll_softpc_compat_platform_set_runtime_heartbeat(enabled);
}

void dll_softpc_machine_set_executor_callback(dll_softpc_machine *machine,
    dll_softpc_machine_executor_callback callback, void *context)
{
    if (machine == NULL) return;
    dll_softpc_compat_platform_set_executor_callback(callback, context);
}

dll_softpc_machine_result dll_softpc_machine_instruction_pointer(
    const dll_softpc_machine *machine, lib_u16 *cs, lib_u32 *eip)
{
    if (machine == NULL || cs == NULL || eip == NULL || !machine->reset)
        return DLL_SOFTPC_MACHINE_INVALID_ARGUMENT;
    *cs = (lib_u16)c_getCS();
    *eip = (lib_u32)c_getEIP();
    return DLL_SOFTPC_MACHINE_OK;
}

int dll_softpc_machine_presentation_is_graphics(const dll_softpc_machine *machine)
{
    return machine->reset && dll_softpc_compat_platform_presentation_is_graphics();
}

int dll_softpc_machine_presentation_take_text_dirty(const dll_softpc_machine *machine)
{
    return machine->reset && dll_softpc_compat_standalone_text_take_dirty();
}

lib_status dll_softpc_machine_presentation_text(const dll_softpc_machine *machine,
    const void **cells_out, lib_u32 *columns_out, lib_u32 *rows_out,
    lib_u32 *stride_out, lib_u32 *cell_bytes_out, lib_bool *available)
{
    unsigned long columns;
    unsigned long rows;
    unsigned long stride;
    unsigned long cell_bytes;
    unsigned long visible_columns, visible_rows;
    *available = LIB_FALSE;
    if (!machine->reset || !dll_softpc_compat_platform_presentation_text_extent(
            &visible_columns, &visible_rows)) return LIB_STATUS_OK;
    if (!dll_softpc_compat_standalone_text_surface(cells_out,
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

int dll_softpc_machine_presentation_fonts(const dll_softpc_machine *machine,
    lib_u8 primary[256u * 32u], lib_u8 secondary[256u * 32u],
    lib_u32 *height_out, lib_u32 *attribute_select_out)
{
    return machine->reset &&
        dll_softpc_compat_platform_presentation_fonts(primary, secondary, height_out, attribute_select_out);
}

dll_softpc_machine_result dll_softpc_machine_destroy(dll_softpc_machine *machine)
{
    if (machine == NULL) return DLL_SOFTPC_MACHINE_OK;
    if (machine->hardware_initialized) {
        dll_softpc_compat_platform_set_runtime_heartbeat(0);
        if (!SbTerminate() || dll_softpc_compat_sb_pcm_dispose() != LIB_STATUS_OK)
            return DLL_SOFTPC_MACHINE_IO_ERROR;
        dll_softpc_compat_platform_set_executor_callback(NULL, NULL);
        host_timer_shutdown();
        host_lpt_close_all();
        host_com_close_all();
        dll_softpc_compat_platform_hdd_detach();
        dll_softpc_compat_platform_floppy_detach();
        c_cpu_terminate();
        dll_softpc_machine_release_hardware_memory();
    }
    if (dll_softpc_compat_sb_midi_dispose() != LIB_STATUS_OK)
        return DLL_SOFTPC_MACHINE_IO_ERROR;
    lib_release(machine);
    return DLL_SOFTPC_MACHINE_OK;
}
