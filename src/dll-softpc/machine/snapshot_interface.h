#ifndef DLL_SOFTPC_MACHINE_SNAPSHOT_INTERFACE_H
#define DLL_SOFTPC_MACHINE_SNAPSHOT_INTERFACE_H

#include "lib/types/scalar_interface.h"
#include "compat/ccpu/lifecycle_interface.h"
#include "compat/ccpu/archive_interface.h"
#include "compat/devices/archive_interface.h"
#include "compat/media_snapshot_interface.h"

/* Owned by the VM. Emulator only sees the serialized stream. */
typedef struct dll_softpc_machine_snapshot_image {
    dll_softpc_compat_ccpu_archive ccpu;
    dll_softpc_compat_devices_device_archive *devices;
    dll_softpc_compat_media_archive *media;
    softpc_ccpu_entry entry;
} dll_softpc_machine_snapshot_image;

void dll_softpc_machine_snapshot_image_dispose(dll_softpc_machine_snapshot_image *image);
lib_status dll_softpc_machine_snapshot_image_read(dll_softpc_machine_snapshot_image *image,
    dll_softpc_compat_snapshot_bytes_read read, void *context);

#endif
