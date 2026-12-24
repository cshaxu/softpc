#ifndef APP_SOFTPC_MACHINE_SNAPSHOT_INTERFACE_H
#define APP_SOFTPC_MACHINE_SNAPSHOT_INTERFACE_H

#include "lib/types/scalar_interface.h"
#include "compat/ccpu/lifecycle_interface.h"
#include "compat/ccpu/archive_interface.h"
#include "compat/devices/archive_interface.h"
#include "compat/media_snapshot_interface.h"

/* Owned by the VM. Emulator only sees the serialized stream. */
typedef struct app_softpc_machine_snapshot_image {
    app_softpc_compat_ccpu_archive ccpu;
    app_softpc_compat_devices_device_archive *devices;
    app_softpc_compat_media_archive *media;
    softpc_ccpu_entry entry;
} app_softpc_machine_snapshot_image;

void app_softpc_machine_snapshot_image_dispose(app_softpc_machine_snapshot_image *image);
lib_status app_softpc_machine_snapshot_image_read(app_softpc_machine_snapshot_image *image,
    app_softpc_compat_snapshot_bytes_read read, void *context);

#endif
