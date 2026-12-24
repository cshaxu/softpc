#include "kvm/base/window_frame_interface.h"
#include "lib/types/memory_interface.h"
#include "machine/driver_interface.h"
#include "input.h"
#include "machine/debug_interface.h"
#include "machine/snapshot.h"
#include "compat/ccpu/lifecycle_interface.h"
#include "compat/audio_interface.h"
#include "compat/platform_interface.h"
#include "lib/types/atomic_interface.h"

#include <windows.h>

_Static_assert(KVM_TYPES_WINDOW_FONT_GLYPHS == 256u && KVM_TYPES_WINDOW_FONT_HEIGHT == 32u,
    "Window glyph slots must match the machine presentation contract");

/* Traditional PC glyph approximation belongs to this machine adapter, not Lib. */
static const lib_u16 app_softpc_machine_vm_driver_pc_glyphs[256] = {
    0x0020u, 0x263au, 0x263bu, 0x2665u, 0x2666u, 0x2663u, 0x2660u, 0x2022u,
    0x25d8u, 0x25cbu, 0x25d9u, 0x2642u, 0x2640u, 0x266au, 0x266bu, 0x263cu,
    0x25bau, 0x25c4u, 0x2195u, 0x203cu, 0x00b6u, 0x00a7u, 0x25acu, 0x21a8u,
    0x2191u, 0x2193u, 0x2192u, 0x2190u, 0x221fu, 0x2194u, 0x25b2u, 0x25bcu,
    0x0020u, 0x0021u, 0x0022u, 0x0023u, 0x0024u, 0x0025u, 0x0026u, 0x0027u,
    0x0028u, 0x0029u, 0x002au, 0x002bu, 0x002cu, 0x002du, 0x002eu, 0x002fu,
    0x0030u, 0x0031u, 0x0032u, 0x0033u, 0x0034u, 0x0035u, 0x0036u, 0x0037u,
    0x0038u, 0x0039u, 0x003au, 0x003bu, 0x003cu, 0x003du, 0x003eu, 0x003fu,
    0x0040u, 0x0041u, 0x0042u, 0x0043u, 0x0044u, 0x0045u, 0x0046u, 0x0047u,
    0x0048u, 0x0049u, 0x004au, 0x004bu, 0x004cu, 0x004du, 0x004eu, 0x004fu,
    0x0050u, 0x0051u, 0x0052u, 0x0053u, 0x0054u, 0x0055u, 0x0056u, 0x0057u,
    0x0058u, 0x0059u, 0x005au, 0x005bu, 0x005cu, 0x005du, 0x005eu, 0x005fu,
    0x0060u, 0x0061u, 0x0062u, 0x0063u, 0x0064u, 0x0065u, 0x0066u, 0x0067u,
    0x0068u, 0x0069u, 0x006au, 0x006bu, 0x006cu, 0x006du, 0x006eu, 0x006fu,
    0x0070u, 0x0071u, 0x0072u, 0x0073u, 0x0074u, 0x0075u, 0x0076u, 0x0077u,
    0x0078u, 0x0079u, 0x007au, 0x007bu, 0x007cu, 0x007du, 0x007eu, 0x2302u,
    0x00c7u, 0x00fcu, 0x00e9u, 0x00e2u, 0x00e4u, 0x00e0u, 0x00e5u, 0x00e7u,
    0x00eau, 0x00ebu, 0x00e8u, 0x00efu, 0x00eeu, 0x00ecu, 0x00c4u, 0x00c5u,
    0x00c9u, 0x00e6u, 0x00c6u, 0x00f4u, 0x00f6u, 0x00f2u, 0x00fbu, 0x00f9u,
    0x00ffu, 0x00d6u, 0x00dcu, 0x00a2u, 0x00a3u, 0x00a5u, 0x20a7u, 0x0192u,
    0x00e1u, 0x00edu, 0x00f3u, 0x00fau, 0x00f1u, 0x00d1u, 0x00aau, 0x00bau,
    0x00bfu, 0x2310u, 0x00acu, 0x00bdu, 0x00bcu, 0x00a1u, 0x00abu, 0x00bbu,
    0x2591u, 0x2592u, 0x2593u, 0x2502u, 0x2524u, 0x2561u, 0x2562u, 0x2556u,
    0x2555u, 0x2563u, 0x2551u, 0x2557u, 0x255du, 0x255cu, 0x255bu, 0x2510u,
    0x2514u, 0x2534u, 0x252cu, 0x251cu, 0x2500u, 0x253cu, 0x255eu, 0x255fu,
    0x255au, 0x2554u, 0x2569u, 0x2566u, 0x2560u, 0x2550u, 0x256cu, 0x2567u,
    0x2568u, 0x2564u, 0x2565u, 0x2559u, 0x2558u, 0x2552u, 0x2553u, 0x256bu,
    0x256au, 0x2518u, 0x250cu, 0x2588u, 0x2584u, 0x258cu, 0x2590u, 0x2580u,
    0x03b1u, 0x00dfu, 0x0393u, 0x03c0u, 0x03a3u, 0x03c3u, 0x00b5u, 0x03c4u,
    0x03a6u, 0x0398u, 0x03a9u, 0x03b4u, 0x221eu, 0x03c6u, 0x03b5u, 0x2229u,
    0x2261u, 0x00b1u, 0x2265u, 0x2264u, 0x2320u, 0x2321u, 0x00f7u, 0x2248u,
    0x00b0u, 0x2219u, 0x00b7u, 0x221au, 0x207fu, 0x00b2u, 0x25a0u, 0x00a0u,
};

struct app_softpc_machine_vm_driver {
    app_softpc_machine *machine;
    app_softpc_machine_debug_state debug;
    app_softpc_machine_snapshot capture;
    app_softpc_machine_snapshot_image captured_image;
    emulator_machine_state_writer state_writer;
    lib_status state_read_status;
    lib_bool state_read_ready;
    app_softpc_machine_snapshot_image staged_image;
    lib_bool restore_pending;
    lib_bool restore_active;
    lib_bool restore_rendezvous_pending;
    emulator_machine_executor_callback executor_callback;
    void *executor_context;
};

/* The recovered core and host endpoints are process-global. This is resource
 * admission, not a second machine lifecycle state. */
static lib_atomic_flag app_softpc_machine_vm_owned = LIB_ATOMIC_FLAG_INITIALIZER;

lib_status app_softpc_machine_vm_create(const app_softpc_machine_options *options, app_softpc_machine_vm_driver **out_driver)
{
    app_softpc_machine *machine = NULL;
    app_softpc_machine_result result;
    lib_status status;
    if (out_driver == NULL) return LIB_STATUS_INVALID_ARGUMENT;
    *out_driver = NULL;
    if (options == NULL) return LIB_STATUS_INVALID_ARGUMENT;
    if (options->floppy_mode > LIB_STORAGE_MEDIUM_OVERLAY ||
        options->hard_disk_mode > LIB_STORAGE_MEDIUM_OVERLAY)
        return LIB_STATUS_INVALID_ARGUMENT;
    if (lib_atomic_flag_test_and_set_explicit(&app_softpc_machine_vm_owned, LIB_MEMORY_ORDER_ACQUIRE))
        return LIB_STATUS_INVALID_STATE;
    result = app_softpc_machine_create(options, &machine);
    if (result != APP_SOFTPC_MACHINE_OK) {
        status = result == APP_SOFTPC_MACHINE_INVALID_ARGUMENT ?
            LIB_STATUS_INVALID_ARGUMENT : LIB_STATUS_IO_ERROR;
        goto failed;
    }
    status = app_softpc_compat_platform_audio_start();
    if (status == LIB_STATUS_OK)
        status = app_softpc_machine_vm_driver_create(out_driver, machine);
    if (status == LIB_STATUS_OK) return status;
    if (app_softpc_compat_platform_audio_shutdown() != LIB_STATUS_OK)
        return LIB_STATUS_IO_ERROR;
    if (app_softpc_machine_destroy(machine) != APP_SOFTPC_MACHINE_OK)
        return LIB_STATUS_IO_ERROR;
failed:
    lib_atomic_flag_clear_explicit(&app_softpc_machine_vm_owned, LIB_MEMORY_ORDER_RELEASE);
    return status;
}

lib_status app_softpc_machine_vm_destroy(app_softpc_machine_vm_driver *driver)
{
    lib_status status;
    if (driver == NULL) return LIB_STATUS_OK;
    status = app_softpc_compat_platform_audio_shutdown();
    if (status != LIB_STATUS_OK) return status;
    if (app_softpc_machine_destroy(driver->machine) != APP_SOFTPC_MACHINE_OK)
        return LIB_STATUS_IO_ERROR;
    app_softpc_machine_vm_driver_destroy(driver);
    lib_atomic_flag_clear_explicit(&app_softpc_machine_vm_owned, LIB_MEMORY_ORDER_RELEASE);
    return LIB_STATUS_OK;
}

static lib_bool app_softpc_machine_vm_driver_reset(void *opaque)
{
    app_softpc_machine_vm_driver *driver = (app_softpc_machine_vm_driver *)opaque;
    driver->debug = (app_softpc_machine_debug_state) { 0 };
    return app_softpc_machine_reset(driver->machine) == APP_SOFTPC_MACHINE_OK;
}

static void app_softpc_machine_vm_driver_executor_event(void *opaque)
{
    app_softpc_machine_vm_driver *driver = (app_softpc_machine_vm_driver *)opaque;
    if (!driver->restore_active &&
        driver->executor_callback != NULL) {
        driver->executor_callback(driver->executor_context);
        /* Paused commands can change the plan or watches before we resume. */
        app_softpc_machine_debug_bind(&driver->debug);
    }
}

static void app_softpc_machine_vm_driver_snapshot_observe(void *opaque, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    app_softpc_machine_vm_driver *driver = (app_softpc_machine_vm_driver *)opaque;
    lib_status status;
    if (driver->restore_rendezvous_pending) {
        driver->restore_rendezvous_pending = LIB_FALSE;
        app_softpc_compat_ccpu_lifecycle_observe(NULL, NULL);
        app_softpc_machine_vm_driver_executor_event(driver);
        return;
    }
    if (!app_softpc_machine_snapshot_checkpoint(&driver->capture, depth)) return;
    status = driver->capture.status;
    if (status == LIB_STATUS_OK) {
        status = app_softpc_machine_snapshot_image_capture(&driver->captured_image, entry);
        if (status == LIB_STATUS_OK)
            status = app_softpc_machine_snapshot_image_write(&driver->captured_image,
                driver->state_writer.write,
                driver->state_writer.context);
    }
    app_softpc_machine_snapshot_finish(&driver->capture);
    driver->state_read_status = status;
    driver->state_read_ready = LIB_TRUE;
    /* The parked executor may bind the next capture before returning. */
    app_softpc_compat_ccpu_lifecycle_observe(NULL, NULL);
    app_softpc_machine_snapshot_image_dispose(&driver->captured_image);
    app_softpc_machine_vm_driver_executor_event(driver);
    driver->state_read_ready = LIB_FALSE;
}

static lib_bool app_softpc_machine_vm_driver_run(void *opaque)
{
    app_softpc_machine_vm_driver *driver = (app_softpc_machine_vm_driver *)opaque;
    lib_bool result;
    app_softpc_machine_debug_bind(&driver->debug);
    if (driver->restore_pending) {
        driver->restore_pending = LIB_FALSE;
        driver->restore_active = LIB_TRUE;
        result = app_softpc_machine_reset_for_image(driver->machine,
            &driver->staged_image) == APP_SOFTPC_MACHINE_OK &&
            app_softpc_compat_platform_set_clock_running(0);
        if (result) {
            /* Bootstrap notifications are not part of the saved execution.
               Join before discarding them; restore cannot manufacture ticks. */
            app_softpc_compat_platform_reset_boot_clock();
            result = app_softpc_machine_snapshot_image_restore(&driver->staged_image) == LIB_STATUS_OK;
        }
        /* Only the continuation is borrowed during resume. Release the image
           before the first checkpoint parks the restored CPU. */
        softpc_ccpu_entry entry = driver->staged_image.entry;
        app_softpc_machine_snapshot_image_dispose(&driver->staged_image);
        if (result) {
            driver->restore_active = LIB_FALSE;
            driver->restore_rendezvous_pending = LIB_TRUE;
            app_softpc_compat_ccpu_lifecycle_observe(app_softpc_machine_vm_driver_snapshot_observe, driver);
            result = app_softpc_compat_ccpu_lifecycle_resume(&entry) != 0;
        }
        driver->restore_active = LIB_FALSE;
        driver->restore_rendezvous_pending = LIB_FALSE;
        if (result) app_softpc_machine_vm_driver_executor_event(driver);
        result = result && app_softpc_compat_platform_executor_ready();
    } else
        result = app_softpc_machine_run(driver->machine) == APP_SOFTPC_MACHINE_OK;
    app_softpc_compat_ccpu_lifecycle_observe(NULL, NULL);
    app_softpc_machine_debug_bind(NULL);
    return result;
}

static void app_softpc_machine_vm_driver_request_stop(void *opaque)
{
    app_softpc_machine_vm_driver *driver = (app_softpc_machine_vm_driver *)opaque;
    app_softpc_machine_request_stop(driver->machine);
}

static void app_softpc_machine_vm_driver_request_wake(void *opaque)
{
    app_softpc_machine_vm_driver *driver = (app_softpc_machine_vm_driver *)opaque;
    app_softpc_machine_request_wake(driver->machine);
}

static void app_softpc_machine_vm_driver_set_heartbeat(void *opaque, lib_bool enabled)
{
    app_softpc_machine_vm_driver *driver = (app_softpc_machine_vm_driver *)opaque;
    if (!enabled || !driver->restore_pending)
        app_softpc_machine_set_heartbeat(driver->machine, enabled != 0);
}

static void app_softpc_machine_vm_driver_set_executor_callback(void *opaque,
    emulator_machine_executor_callback callback, void *callback_context)
{
    app_softpc_machine_vm_driver *driver = (app_softpc_machine_vm_driver *)opaque;
    driver->executor_callback = callback;
    driver->executor_context = callback_context;
    app_softpc_machine_set_executor_callback(driver->machine,
        callback == NULL ? NULL : app_softpc_machine_vm_driver_executor_event,
        callback == NULL ? NULL : driver);
}

static void app_softpc_machine_vm_driver_deliver_input(void *opaque,
    const kvm_types_input_event *event)
{
    app_softpc_machine_vm_driver *driver = (app_softpc_machine_vm_driver *)opaque;
    if (event->type == KVM_TYPES_EVENT_KEY)
        (void)app_softpc_machine_vm_keyboard_inject_machine_event(driver->machine, event);
    else if (event->type == KVM_TYPES_EVENT_MOUSE)
        (void)app_softpc_machine_mouse_input(driver->machine,
            event->data.mouse.delta_x, event->data.mouse.delta_y,
            (event->data.mouse.buttons & LIB_MOUSE_BUTTON_LEFT) != 0u,
            (event->data.mouse.buttons & LIB_MOUSE_BUTTON_RIGHT) != 0u);
}

static void app_softpc_machine_copy_palette(lib_u32 *palette, const BITMAPINFO *dib, lib_size count)
{
    for (lib_size i = 0; i < count; ++i) {
        const RGBQUAD *colour = &dib->bmiColors[i];
        palette[i] = ((lib_u32)colour->rgbRed << 16u) |
            ((lib_u32)colour->rgbGreen << 8u) | colour->rgbBlue;
    }
}

static lib_status app_softpc_machine_vm_driver_copy_graphics(app_softpc_machine_vm_driver *driver,
    kvm_types_window_frame_storage *frame, lib_bool *produced)
{
    kvm_types_window_graphics_frame *image;
    const void *bits;
    const void *info;
    lib_u32 width;
    lib_u32 height;
    lib_u32 row_stride;
    lib_i32 left;
    lib_i32 top;
    lib_i32 right;
    lib_i32 bottom;
    const BITMAPINFO *dib;
    lib_u32 palette[256];
    lib_u32 row;
    lib_status status;

    if (!app_softpc_machine_presentation_dib(driver->machine, &bits, &info, &width,
            &height)) return LIB_STATUS_OK;
    dib = (const BITMAPINFO *)info;
    if (dib->bmiHeader.biSize != sizeof(BITMAPINFOHEADER) ||
        dib->bmiHeader.biWidth != (LONG)width ||
        dib->bmiHeader.biHeight != -(LONG)height || dib->bmiHeader.biPlanes != 1u)
        return LIB_STATUS_INVALID_ARGUMENT;
    if (dib->bmiHeader.biBitCount != 8u || dib->bmiHeader.biCompression != BI_RGB ||
        dib->bmiHeader.biClrUsed != 256u)
        return LIB_STATUS_UNSUPPORTED;
    if (!app_softpc_machine_presentation_take_dirty(driver->machine, &left, &top,
            &right, &bottom)) return LIB_STATUS_OK;
    row_stride = (width + 3u) & ~3u;
    status = kvm_base_window_frame_prepare_graphics(frame, width, height, width);
    if (status != LIB_STATUS_OK) return status;
    image = frame->data.graphics;
    app_softpc_machine_copy_palette(palette, dib, 256u);
    for (row = 0u; row < height; ++row) {
        const lib_u8 *source = (const lib_u8 *)bits + row * row_stride;
        lib_u32 *destination = image->pixels + row * width;
        for (lib_u32 column = 0u; column < width; ++column)
            destination[column] = palette[source[column]];
    }
    *produced = LIB_TRUE;
    return LIB_STATUS_OK;
}

static lib_status app_softpc_machine_vm_driver_copy_text(app_softpc_machine_vm_driver *driver,
    kvm_types_window_frame_storage *frame, lib_bool *produced)
{
    const void *surface;
    lib_u32 columns;
    lib_u32 rows;
    lib_u32 stride;
    lib_u32 cell_bytes;
    const lib_u8 *cells;
    lib_u32 text_row;
    lib_u32 attribute_select;
    kvm_types_text_frame *target;
    const void *bits, *info;
    lib_u32 width, height;
    kvm_types_text_cell attributes[256];
    lib_status status;

    lib_bool available;
    status = app_softpc_machine_presentation_text(driver->machine, &surface, &columns,
        &rows, &stride, &cell_bytes, &available);
    if (status != LIB_STATUS_OK || !available) return status;
    if (!app_softpc_machine_presentation_take_text_dirty(driver->machine))
        return LIB_STATUS_OK;
    status = kvm_base_window_frame_prepare_text(frame, columns, rows, columns, LIB_TRUE);
    if (status != LIB_STATUS_OK) return status;
    target = frame->data.text;
    if (!app_softpc_machine_presentation_fonts(driver->machine, target->font->primary,
        target->font->secondary, &target->font_height,
        &attribute_select))
        return LIB_STATUS_IO_ERROR;
    if (target->font_height > KVM_TYPES_WINDOW_FONT_HEIGHT) return LIB_STATUS_UNSUPPORTED;
    for (lib_u32 attribute = 0u; attribute < 256u; ++attribute)
        attributes[attribute] = kvm_base_text_glyph(attribute_select && (attribute & 8u) ? 256u : 0u,
            attribute | (app_softpc_compat_platform_text_underline((lib_u8)attribute) ? 256u : 0u));
    cells = (const lib_u8 *)surface;
    for (text_row = 0u; text_row < rows; ++text_row) {
        lib_u32 text_column;
        for (text_column = 0u; text_column < columns; ++text_column) {
            lib_size source = ((lib_size)text_row * stride + text_column) * cell_bytes;
            lib_size destination = (lib_size)text_row * columns + text_column;
            target->cells[destination] = attributes[cells[source + 1u]] | cells[source];
        }
    }
    if (app_softpc_machine_presentation_dib(driver->machine, &bits, &info, &width,
            &height))
        app_softpc_machine_copy_palette(target->text_palette, info, 16u);
    else
        lib_memory_set(target->text_palette, 0, sizeof(target->text_palette));
    app_softpc_compat_platform_presentation_text_style(target);

    lib_memory_copy(target->font->characters.primary, app_softpc_machine_vm_driver_pc_glyphs, sizeof(app_softpc_machine_vm_driver_pc_glyphs));
    lib_memory_copy(target->font->characters.secondary, app_softpc_machine_vm_driver_pc_glyphs, sizeof(app_softpc_machine_vm_driver_pc_glyphs));
    *produced = LIB_TRUE;
    return LIB_STATUS_OK;
}

static lib_status app_softpc_machine_vm_driver_copy_frame(void *opaque, kvm_types_window_frame_storage *frame,
    lib_bool *produced)
{
    app_softpc_machine_vm_driver *driver = (app_softpc_machine_vm_driver *)opaque;
    *produced = LIB_FALSE;
    /* A graphics route has one valid representation: a complete graphics
       frame.  In particular, restoration must wait for the rebuilt painter
       rather than publishing an 80x25 text fallback as a false graphics
       result; that fallback would create a wrongly sized black Window. */
    if (app_softpc_machine_presentation_is_graphics(driver->machine))
        return app_softpc_machine_vm_driver_copy_graphics(driver, frame, produced);
    return app_softpc_machine_vm_driver_copy_text(driver, frame, produced);
}

static lib_bool app_softpc_machine_vm_driver_set_removable_media(void *opaque,
    const char *path, lib_storage_medium_mode mode)
{
    app_softpc_machine_vm_driver *driver = (app_softpc_machine_vm_driver *)opaque;
    return app_softpc_machine_set_floppy(driver->machine, path,
        mode) == APP_SOFTPC_MACHINE_OK;
}

static lib_status app_softpc_machine_vm_driver_debug(void *opaque,
    const void *request, lib_size request_size,
    void *response, lib_size response_capacity, lib_size *response_size)
{
    app_softpc_machine_vm_driver *driver = opaque;
    x86_debug_request operation;
    x86_debug_response result;
    lib_status status;
    *response_size = 0u;
    if (request_size != sizeof(operation) ||
        response_capacity < sizeof(result))
        return LIB_STATUS_INVALID_ARGUMENT;
    lib_memory_copy(&operation, request, sizeof(operation));
    status = app_softpc_machine_debug(&driver->debug, &operation, &result);
    if (status == LIB_STATUS_OK) {
        lib_memory_copy(response, &result, sizeof(result));
        *response_size = sizeof(result);
    }
    return status;
}

static lib_bool app_softpc_machine_vm_driver_take_debug_stop(void *opaque)
{
    app_softpc_machine_vm_driver *driver = opaque;
    lib_bool pending = driver->debug.stop_pending && driver->debug.result_ready;
    if (pending) driver->debug.stop_pending = LIB_FALSE;
    return pending;
}

static void app_softpc_machine_vm_driver_cancel_debug(void *opaque)
{
    app_softpc_machine_vm_driver *driver = opaque;
    driver->debug = (app_softpc_machine_debug_state) { 0 };
}

static lib_status app_softpc_machine_vm_driver_begin_state_read(void *opaque,
    const emulator_machine_state_writer *writer)
{
    app_softpc_machine_vm_driver *driver = (app_softpc_machine_vm_driver *)opaque;
    lib_status status = app_softpc_machine_snapshot_begin(&driver->capture);
    if (status != LIB_STATUS_OK) return status;
    driver->state_writer = *writer;
    driver->state_read_ready = LIB_FALSE;
    app_softpc_compat_ccpu_lifecycle_observe(app_softpc_machine_vm_driver_snapshot_observe, driver);
    return LIB_STATUS_OK;
}

static lib_bool app_softpc_machine_vm_driver_take_state_read_result(void *opaque,
    lib_status *out_status)
{
    app_softpc_machine_vm_driver *driver = (app_softpc_machine_vm_driver *)opaque;
    if (!driver->state_read_ready)
        return LIB_FALSE;
    *out_status = driver->state_read_status;
    return LIB_TRUE;
}

static lib_status app_softpc_machine_vm_driver_write_state(void *opaque,
    const emulator_machine_state_reader *reader)
{
    app_softpc_machine_vm_driver *driver = opaque;
    app_softpc_machine_snapshot_image staged = {0};
    lib_status status;
    if (driver->restore_pending) return LIB_STATUS_INVALID_STATE;
    status = app_softpc_machine_snapshot_image_read(&staged,
        reader->read, reader->context);
    if (status == LIB_STATUS_OK)
        status = app_softpc_compat_media_archive_prepare(staged.media);
    if (status != LIB_STATUS_OK) {
        app_softpc_machine_snapshot_image_dispose(&staged);
        return status;
    }
    driver->staged_image = staged;
    driver->restore_pending = LIB_TRUE;
    return LIB_STATUS_OK;
}

lib_status app_softpc_machine_vm_driver_create(app_softpc_machine_vm_driver **out_driver,
    app_softpc_machine *machine)
{
    app_softpc_machine_vm_driver *driver;
    *out_driver = NULL;
    driver = lib_allocate_zero(1u, sizeof(*driver));
    if (driver == NULL) return LIB_STATUS_NO_MEMORY;
    driver->machine = machine;
    *out_driver = driver;
    return LIB_STATUS_OK;
}

void app_softpc_machine_vm_driver_destroy(app_softpc_machine_vm_driver *driver)
{
    if (driver == NULL) return;
    app_softpc_machine_snapshot_image_dispose(&driver->captured_image);
    app_softpc_machine_snapshot_image_dispose(&driver->staged_image);
    lib_release(driver);
}

void app_softpc_machine_vm_driver_describe(app_softpc_machine_vm_driver *driver,
    emulator_machine_driver *out_driver)
{
    if (out_driver == NULL) return;
    *out_driver = (emulator_machine_driver) { 0 };
    if (driver == NULL) return;
    out_driver->context = driver;
    out_driver->reset = app_softpc_machine_vm_driver_reset;
    out_driver->run = app_softpc_machine_vm_driver_run;
    out_driver->request_stop = app_softpc_machine_vm_driver_request_stop;
    out_driver->request_wake = app_softpc_machine_vm_driver_request_wake;
    out_driver->set_heartbeat = app_softpc_machine_vm_driver_set_heartbeat;
    out_driver->set_executor_callback = app_softpc_machine_vm_driver_set_executor_callback;
    out_driver->deliver_input = app_softpc_machine_vm_driver_deliver_input;
    out_driver->copy_frame = app_softpc_machine_vm_driver_copy_frame;
    out_driver->set_removable_media = app_softpc_machine_vm_driver_set_removable_media;
    out_driver->begin_state_read = app_softpc_machine_vm_driver_begin_state_read;
    out_driver->take_state_read_result = app_softpc_machine_vm_driver_take_state_read_result;
    out_driver->execute_debug = app_softpc_machine_vm_driver_debug;
    out_driver->take_debug_stop = app_softpc_machine_vm_driver_take_debug_stop;
    out_driver->cancel_debug = app_softpc_machine_vm_driver_cancel_debug;
    out_driver->write_state = app_softpc_machine_vm_driver_write_state;
}
