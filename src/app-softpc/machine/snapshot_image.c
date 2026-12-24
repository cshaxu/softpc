#include "lib/types/scalar_interface.h"
#include "snapshot.h"
#include "machine.h"

#define SOFTPC_SNAPSHOT_FORMAT 0x57504353u

static lib_status
softpc_snapshot_count_write(void *context, const lib_u8 *bytes,
    lib_size byte_count)
{
    lib_u64 *count = context;
    (void)bytes;
    if ((lib_u64)byte_count > UINT64_MAX - *count)
        return LIB_STATUS_INVALID_ARGUMENT;
    *count += (lib_u64)byte_count;
    return LIB_STATUS_OK;
}

typedef struct softpc_snapshot_section_reader {
    softpc_snapshot_bytes_read read;
    void *context;
    lib_u64 remaining;
} softpc_snapshot_section_reader;

static lib_status
softpc_snapshot_section_read(void *opaque, lib_u8 *bytes, lib_size byte_count)
{
    softpc_snapshot_section_reader *reader = opaque;
    lib_status status;

    if ((lib_u64)byte_count > reader->remaining)
        return LIB_STATUS_INVALID_ARGUMENT;
    status = reader->read(reader->context, bytes, byte_count);
    if (status == LIB_STATUS_OK) reader->remaining -= (lib_u64)byte_count;
    return status;
}

void softpc_snapshot_image_dispose(softpc_snapshot_image *image)
{
    if (image == NULL) return;
    softpc_ccpu_archive_dispose(&image->ccpu);
    softpc_device_archive_dispose(image->devices);
    image->devices = NULL;
    softpc_media_archive_dispose(&image->media);
    image->entry = (softpc_ccpu_entry){0};
}

lib_status softpc_snapshot_image_capture(softpc_snapshot_image *image,
    const softpc_ccpu_entry *entry)
{
    if (image == NULL || entry == NULL ||
        !softpc_ccpu_entry_valid(entry->halted, entry->trap))
        return LIB_STATUS_INVALID_ARGUMENT;
    lib_status status = LIB_STATUS_IO_ERROR;
    if (softpc_ccpu_archive_capture(&image->ccpu) &&
        softpc_device_archive_capture(&image->devices))
        status = softpc_media_archive_capture(&image->media);
    if (status == LIB_STATUS_OK) image->entry = *entry;
    else softpc_snapshot_image_dispose(image);
    return status;
}

static lib_bool image_complete(const softpc_snapshot_image *image)
{
    return image != NULL && image->ccpu.memory != NULL &&
        image->devices != NULL && image->media != NULL &&
        softpc_ccpu_entry_valid(image->entry.halted, image->entry.trap);
}

lib_status softpc_snapshot_image_restore(softpc_snapshot_image *image)
{
    if (!image_complete(image)) return LIB_STATUS_INVALID_ARGUMENT;
    if (!softpc_ccpu_archive_restore(&image->ccpu) ||
        !softpc_device_archive_restore(image->devices)) return LIB_STATUS_IO_ERROR;
    return LIB_STATUS_OK;
}

lib_status softpc_snapshot_image_write(const softpc_snapshot_image *image,
    softpc_snapshot_bytes_write write, void *context)
{
    lib_u64 core = 0, devices = 0, media = 0;
    lib_status status;
    if (!image_complete(image) || write == NULL)
        return LIB_STATUS_INVALID_ARGUMENT;
    const lib_u32 header[] = { SOFTPC_SNAPSHOT_FORMAT, image->ccpu.sas.memory_bytes };
    const lib_u32 entry[] = { (lib_u32)image->entry.halted, (lib_u32)image->entry.trap };
    status = softpc_ccpu_archive_write_core(&image->ccpu,
        softpc_snapshot_count_write, &core);
    if (status == LIB_STATUS_OK) status = softpc_device_archive_write(
        image->devices, softpc_snapshot_count_write, &devices);
    if (status == LIB_STATUS_OK) status = softpc_media_archive_write(
        image->media, softpc_snapshot_count_write, &media);
    if (status == LIB_STATUS_OK) status = write(context, (const lib_u8 *)header, sizeof(header));
    if (status == LIB_STATUS_OK) status = write(context, (const lib_u8 *)&core, sizeof(core));
    if (status == LIB_STATUS_OK) status = softpc_ccpu_archive_write_core(
        &image->ccpu, write, context);
    if (status == LIB_STATUS_OK) status = write(context, (const lib_u8 *)&devices, sizeof(devices));
    if (status == LIB_STATUS_OK) status = softpc_device_archive_write(
        image->devices, write, context);
    if (status == LIB_STATUS_OK) status = write(context, (const lib_u8 *)&media, sizeof(media));
    if (status == LIB_STATUS_OK) status = softpc_media_archive_write(
        image->media, write, context);
    if (status == LIB_STATUS_OK) status = write(context, (const lib_u8 *)entry, sizeof(entry));
    return status;
}

static lib_status begin_section(softpc_snapshot_section_reader *section)
{
    if (section->remaining != 0u) return LIB_STATUS_INVALID_ARGUMENT;
    return section->read(section->context, (lib_u8 *)&section->remaining,
        sizeof(section->remaining));
}

lib_status softpc_snapshot_image_read(softpc_snapshot_image *image,
    softpc_snapshot_bytes_read read, void *context)
{
    softpc_snapshot_section_reader section = { read, context, 0 };
    softpc_snapshot_image decoded = {0};
    lib_u32 format, memory_bytes, entry[2];
    lib_status status;
    if (image == NULL || read == NULL)
        return LIB_STATUS_INVALID_ARGUMENT;
    status = read(context, (lib_u8 *)&format, sizeof(format));
    if (status != LIB_STATUS_OK) return status;
    if (format != SOFTPC_SNAPSHOT_FORMAT) return LIB_STATUS_INVALID_ARGUMENT;
    status = read(context, (lib_u8 *)&memory_bytes, sizeof(memory_bytes));
    if (status != LIB_STATUS_OK) return status;
    if (memory_bytes < SOFTPC_MINIMUM_RAM_BYTES) return LIB_STATUS_INVALID_ARGUMENT;

    /* Each decoder requires a header. A zero length fails on its first read. */
    status = begin_section(&section);
    if (status == LIB_STATUS_OK && section.remaining < memory_bytes)
        return LIB_STATUS_INVALID_ARGUMENT;
    if (status == LIB_STATUS_OK) status = softpc_ccpu_archive_read_core(
        &decoded.ccpu, memory_bytes, softpc_snapshot_section_read, &section);
    if (status == LIB_STATUS_OK) status = begin_section(&section);
    if (status == LIB_STATUS_OK) status = softpc_device_archive_read(
        &decoded.devices, softpc_snapshot_section_read, &section);
    if (status == LIB_STATUS_OK) status = begin_section(&section);
    if (status == LIB_STATUS_OK) status = softpc_media_archive_read(
        &decoded.media, softpc_snapshot_section_read, &section);
    if (status == LIB_STATUS_OK && section.remaining != 0u)
        status = LIB_STATUS_INVALID_ARGUMENT;
    if (status == LIB_STATUS_OK) status = read(context, (lib_u8 *)entry, sizeof(entry));
    if (status == LIB_STATUS_OK && !softpc_ccpu_entry_valid(entry[0], entry[1]))
        status = LIB_STATUS_INVALID_ARGUMENT;
    if (status != LIB_STATUS_OK) {
        softpc_snapshot_image_dispose(&decoded);
        return status;
    }
    decoded.entry = (softpc_ccpu_entry){ (int)entry[0], entry[1] };
    softpc_snapshot_image_dispose(image);
    *image = decoded;
    return LIB_STATUS_OK;
}
