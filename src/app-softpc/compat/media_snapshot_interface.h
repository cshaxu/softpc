#ifndef SOFTPC_MEDIA_SNAPSHOT_H
#define SOFTPC_MEDIA_SNAPSHOT_H

#include "snapshot_stream.h"
#include "lib/storage/medium_interface.h"

/* Borrowed only during an executor-owned media operation. */
typedef struct softpc_media_view {
    lib_storage_medium *medium;
    const char *path;
    lib_storage_medium_mode mode;
} softpc_media_view;

enum { SOFTPC_MEDIA_ARCHIVE_PATH_MAX = 1024u };
#define SOFTPC_DISK_SECTOR_BYTES 512u

/* Apply the same address limits at decode and attach, before narrowing. */
static inline lib_bool softpc_floppy_size_supported(lib_u64 bytes)
{
    return bytes != 0u && bytes <= LONG_MAX && bytes % SOFTPC_DISK_SECTOR_BYTES == 0u;
}

static inline lib_bool softpc_hdd_size_supported(lib_u64 bytes)
{
    /* The final sector of a 2-GiB disk starts at a signed 32-bit offset. */
    return bytes >= SOFTPC_DISK_SECTOR_BYTES && bytes <= (lib_u64)INT_MAX + 1u;
}

void softpc_floppy_media_view(unsigned slot, softpc_media_view *view);
void softpc_hdd_media_view(unsigned slot, softpc_media_view *view);
/* Attach and snapshot replay both pass a validated local drive index and
 * a bounded path with an owned medium, or a null pair to eject. On commit
 * the replacement is consumed even if closing the previous medium fails. */
lib_status softpc_floppy_media_install(unsigned slot,
    const char *path, lib_storage_medium_mode mode,
    lib_storage_medium **replacement);
lib_status softpc_hdd_media_install(unsigned slot,
    const char *path, lib_storage_medium_mode mode,
    lib_storage_medium **replacement);

typedef struct softpc_media_archive softpc_media_archive;
void softpc_media_archive_dispose(softpc_media_archive **archive);
lib_status softpc_media_archive_capture(softpc_media_archive **archive);
lib_status softpc_media_archive_write(const softpc_media_archive *archive,
    softpc_snapshot_bytes_write write, void *context);
lib_status softpc_media_archive_read(softpc_media_archive **archive,
    softpc_snapshot_bytes_read read, void *context);
/* Prepare owns verified replacements until restore or disposal.
 * A conflicting exclusive path is reopened and verified after detach. */
lib_status softpc_media_archive_prepare(softpc_media_archive *archive);
lib_status softpc_media_archive_restore(softpc_media_archive *archive);

#endif
