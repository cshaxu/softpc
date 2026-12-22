#ifndef SOFTPC_SNAPSHOT_INTERFACE_H
#define SOFTPC_SNAPSHOT_INTERFACE_H

#include "lib/types/scalar_interface.h"
#include "compat/ccpu/lifecycle_interface.h"
#include "compat/ccpu/archive_interface.h"
#include "compat/devices/archive_interface.h"
#include "compat/media_snapshot_interface.h"

/* Owned by the VM. Emulator only sees the serialized stream. */
typedef struct softpc_snapshot_image {
    softpc_ccpu_archive ccpu;
    softpc_device_archive *devices;
    softpc_media_archive *media;
    softpc_ccpu_entry entry;
} softpc_snapshot_image;

void softpc_snapshot_image_dispose(softpc_snapshot_image *image);
lib_status softpc_snapshot_image_read(softpc_snapshot_image *image,
    softpc_snapshot_bytes_read read, void *context);

#endif
