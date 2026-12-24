#ifndef APP_SOFTPC_COMPAT_DEVICES_DEVICE_ARCHIVE_H
#define APP_SOFTPC_COMPAT_DEVICES_DEVICE_ARCHIVE_H

#include "../snapshot_stream.h"

/* Opaque private archive. Queue links, callback addresses and legacy
   controller structs stay inside the device implementation. Capture can
   reuse an existing archive. Read receives an empty output slot. Only
   successful operations publish an archive for restore or write. */
typedef struct app_softpc_compat_devices_device_archive app_softpc_compat_devices_device_archive;

void app_softpc_compat_devices_device_archive_dispose(app_softpc_compat_devices_device_archive *archive);
int app_softpc_compat_devices_device_archive_capture(app_softpc_compat_devices_device_archive **slot);
lib_u8 app_softpc_compat_devices_device_archive_sb_resources(const app_softpc_compat_devices_device_archive *archive);
int app_softpc_compat_devices_device_archive_restore(app_softpc_compat_devices_device_archive *archive);
lib_status app_softpc_compat_devices_device_archive_write(const app_softpc_compat_devices_device_archive *archive,
    app_softpc_compat_snapshot_bytes_write write, void *context);
lib_status app_softpc_compat_devices_device_archive_read(app_softpc_compat_devices_device_archive **out_archive,
    app_softpc_compat_snapshot_bytes_read read, void *context);

#endif
