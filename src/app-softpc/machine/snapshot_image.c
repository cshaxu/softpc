#include "lib/types/scalar_interface.h"
#include "snapshot.h"
#include "machine.h"

#define APP_SOFTPC_MACHINE_SNAPSHOT_FORMAT 0x57504353u

static lib_status
app_softpc_machine_snapshot_count_write(void *context, const lib_u8 *bytes,
    lib_size byte_count)
{
    lib_u64 *count = context;
    (void)bytes;
    if ((lib_u64)byte_count > UINT64_MAX - *count)
        return LIB_STATUS_INVALID_ARGUMENT;
    *count += (lib_u64)byte_count;
    return LIB_STATUS_OK;
}

typedef struct app_softpc_machine_snapshot_section_reader {
    app_softpc_compat_snapshot_bytes_read read;
    void *context;
    lib_u64 remaining;
} app_softpc_machine_snapshot_section_reader;

static lib_status
app_softpc_machine_snapshot_section_read(void *opaque, lib_u8 *bytes, lib_size byte_count)
{
    app_softpc_machine_snapshot_section_reader *reader = opaque;
    lib_status status;

    if ((lib_u64)byte_count > reader->remaining)
        return LIB_STATUS_INVALID_ARGUMENT;
    status = reader->read(reader->context, bytes, byte_count);
    if (status == LIB_STATUS_OK) reader->remaining -= (lib_u64)byte_count;
    return status;
}

void app_softpc_machine_snapshot_image_dispose(app_softpc_machine_snapshot_image *image)
{
    if (image == NULL) return;
    app_softpc_compat_ccpu_archive_dispose(&image->ccpu);
    app_softpc_compat_devices_device_archive_dispose(image->devices);
    image->devices = NULL;
    app_softpc_compat_media_archive_dispose(&image->media);
    image->entry = (softpc_ccpu_entry){0};
}

lib_status app_softpc_machine_snapshot_image_capture(app_softpc_machine_snapshot_image *image,
    const softpc_ccpu_entry *entry)
{
    if (image == NULL || entry == NULL ||
        !app_softpc_compat_ccpu_entry_valid(entry->halted, entry->trap))
        return LIB_STATUS_INVALID_ARGUMENT;
    lib_status status = LIB_STATUS_IO_ERROR;
    if (app_softpc_compat_ccpu_archive_capture(&image->ccpu) &&
        app_softpc_compat_devices_device_archive_capture(&image->devices))
        status = app_softpc_compat_media_archive_capture(&image->media);
    if (status == LIB_STATUS_OK) image->entry = *entry;
    else app_softpc_machine_snapshot_image_dispose(image);
    return status;
}

static lib_bool app_softpc_machine_image_complete(const app_softpc_machine_snapshot_image *image)
{
    return image != NULL && image->ccpu.memory != NULL &&
        image->devices != NULL && image->media != NULL &&
        app_softpc_compat_ccpu_entry_valid(image->entry.halted, image->entry.trap);
}

lib_status app_softpc_machine_snapshot_image_restore(app_softpc_machine_snapshot_image *image)
{
    if (!app_softpc_machine_image_complete(image)) return LIB_STATUS_INVALID_ARGUMENT;
    if (!app_softpc_compat_ccpu_archive_restore(&image->ccpu) ||
        !app_softpc_compat_devices_device_archive_restore(image->devices)) return LIB_STATUS_IO_ERROR;
    return LIB_STATUS_OK;
}

lib_status app_softpc_machine_snapshot_image_write(const app_softpc_machine_snapshot_image *image,
    app_softpc_compat_snapshot_bytes_write write, void *context)
{
    lib_u64 core = 0, devices = 0, media = 0;
    lib_status status;
    if (!app_softpc_machine_image_complete(image) || write == NULL)
        return LIB_STATUS_INVALID_ARGUMENT;
    const lib_u32 header[] = { APP_SOFTPC_MACHINE_SNAPSHOT_FORMAT, image->ccpu.sas.memory_bytes };
    const lib_u32 entry[] = { (lib_u32)image->entry.halted, (lib_u32)image->entry.trap };
    status = app_softpc_compat_ccpu_archive_write_core(&image->ccpu,
        app_softpc_machine_snapshot_count_write, &core);
    if (status == LIB_STATUS_OK) status = app_softpc_compat_devices_device_archive_write(
        image->devices, app_softpc_machine_snapshot_count_write, &devices);
    if (status == LIB_STATUS_OK) status = app_softpc_compat_media_archive_write(
        image->media, app_softpc_machine_snapshot_count_write, &media);
    if (status == LIB_STATUS_OK) status = write(context, (const lib_u8 *)header, sizeof(header));
    if (status == LIB_STATUS_OK) status = write(context, (const lib_u8 *)&core, sizeof(core));
    if (status == LIB_STATUS_OK) status = app_softpc_compat_ccpu_archive_write_core(
        &image->ccpu, write, context);
    if (status == LIB_STATUS_OK) status = write(context, (const lib_u8 *)&devices, sizeof(devices));
    if (status == LIB_STATUS_OK) status = app_softpc_compat_devices_device_archive_write(
        image->devices, write, context);
    if (status == LIB_STATUS_OK) status = write(context, (const lib_u8 *)&media, sizeof(media));
    if (status == LIB_STATUS_OK) status = app_softpc_compat_media_archive_write(
        image->media, write, context);
    if (status == LIB_STATUS_OK) status = write(context, (const lib_u8 *)entry, sizeof(entry));
    return status;
}

static lib_status app_softpc_machine_begin_section(app_softpc_machine_snapshot_section_reader *section)
{
    if (section->remaining != 0u) return LIB_STATUS_INVALID_ARGUMENT;
    return section->read(section->context, (lib_u8 *)&section->remaining,
        sizeof(section->remaining));
}

lib_status app_softpc_machine_snapshot_image_read(app_softpc_machine_snapshot_image *image,
    app_softpc_compat_snapshot_bytes_read read, void *context)
{
    app_softpc_machine_snapshot_section_reader section = { read, context, 0 };
    app_softpc_machine_snapshot_image decoded = {0};
    lib_u32 format, memory_bytes, entry[2];
    lib_status status;
    if (image == NULL || read == NULL)
        return LIB_STATUS_INVALID_ARGUMENT;
    status = read(context, (lib_u8 *)&format, sizeof(format));
    if (status != LIB_STATUS_OK) return status;
    if (format != APP_SOFTPC_MACHINE_SNAPSHOT_FORMAT) return LIB_STATUS_INVALID_ARGUMENT;
    status = read(context, (lib_u8 *)&memory_bytes, sizeof(memory_bytes));
    if (status != LIB_STATUS_OK) return status;
    if (memory_bytes < APP_SOFTPC_MACHINE_MINIMUM_RAM_BYTES) return LIB_STATUS_INVALID_ARGUMENT;

    /* Each decoder requires a header. A zero length fails on its first read. */
    status = app_softpc_machine_begin_section(&section);
    if (status == LIB_STATUS_OK && section.remaining < memory_bytes)
        return LIB_STATUS_INVALID_ARGUMENT;
    if (status == LIB_STATUS_OK) status = app_softpc_compat_ccpu_archive_read_core(
        &decoded.ccpu, memory_bytes, app_softpc_machine_snapshot_section_read, &section);
    if (status == LIB_STATUS_OK) status = app_softpc_machine_begin_section(&section);
    if (status == LIB_STATUS_OK) status = app_softpc_compat_devices_device_archive_read(
        &decoded.devices, app_softpc_machine_snapshot_section_read, &section);
    if (status == LIB_STATUS_OK) status = app_softpc_machine_begin_section(&section);
    if (status == LIB_STATUS_OK) status = app_softpc_compat_media_archive_read(
        &decoded.media, app_softpc_machine_snapshot_section_read, &section);
    if (status == LIB_STATUS_OK && section.remaining != 0u)
        status = LIB_STATUS_INVALID_ARGUMENT;
    if (status == LIB_STATUS_OK) status = read(context, (lib_u8 *)entry, sizeof(entry));
    if (status == LIB_STATUS_OK && !app_softpc_compat_ccpu_entry_valid(entry[0], entry[1]))
        status = LIB_STATUS_INVALID_ARGUMENT;
    if (status != LIB_STATUS_OK) {
        app_softpc_machine_snapshot_image_dispose(&decoded);
        return status;
    }
    decoded.entry = (softpc_ccpu_entry){ (int)entry[0], entry[1] };
    app_softpc_machine_snapshot_image_dispose(image);
    *image = decoded;
    return LIB_STATUS_OK;
}
