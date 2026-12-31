#ifndef DLL_SOFTPC_COMPAT_DEVICES_DEVICE_ARCHIVE_H
#define DLL_SOFTPC_COMPAT_DEVICES_DEVICE_ARCHIVE_H

#include "../snapshot_stream.h"

/* Opaque private archive. Queue links, callback addresses and legacy
   controller structs stay inside the device implementation. Capture can
   reuse an existing archive. Read receives an empty output slot. Only
   successful operations publish an archive for restore or write. */
typedef struct dll_softpc_compat_devices_device_archive dll_softpc_compat_devices_device_archive;

void dll_softpc_compat_devices_device_archive_dispose(dll_softpc_compat_devices_device_archive *archive);
int dll_softpc_compat_devices_device_archive_capture(dll_softpc_compat_devices_device_archive **slot);
lib_u8 dll_softpc_compat_devices_device_archive_sb_resources(const dll_softpc_compat_devices_device_archive *archive);
int dll_softpc_compat_devices_device_archive_restore(dll_softpc_compat_devices_device_archive *archive);
lib_status dll_softpc_compat_devices_device_archive_write(const dll_softpc_compat_devices_device_archive *archive,
    dll_softpc_compat_snapshot_bytes_write write, void *context);
lib_status dll_softpc_compat_devices_device_archive_read(dll_softpc_compat_devices_device_archive **out_archive,
    dll_softpc_compat_snapshot_bytes_read read, void *context);

#endif
