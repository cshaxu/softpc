#ifndef SOFTPC_DEVICE_ARCHIVE_H
#define SOFTPC_DEVICE_ARCHIVE_H

#include "../snapshot_stream.h"

/* Opaque private archive. Queue links, callback addresses and legacy
   controller structs stay inside the device implementation. Capture can
   reuse an existing archive. Read receives an empty output slot. Only
   successful operations publish an archive for restore or write. */
typedef struct softpc_device_archive softpc_device_archive;

void softpc_device_archive_dispose(softpc_device_archive *archive);
int softpc_device_archive_capture(softpc_device_archive **slot);
lib_u8 softpc_device_archive_sb_resources(const softpc_device_archive *archive);
int softpc_device_archive_restore(softpc_device_archive *archive);
lib_status softpc_device_archive_write(const softpc_device_archive *archive,
    softpc_snapshot_bytes_write write, void *context);
lib_status softpc_device_archive_read(softpc_device_archive **out_archive,
    softpc_snapshot_bytes_read read, void *context);

#endif
