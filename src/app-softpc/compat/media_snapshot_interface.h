#ifndef APP_SOFTPC_COMPAT_MEDIA_SNAPSHOT_H
#define APP_SOFTPC_COMPAT_MEDIA_SNAPSHOT_H

#include "snapshot_stream.h"
#include "lib/storage/medium_interface.h"

/* Borrowed only during an executor-owned media operation. */
typedef struct app_softpc_compat_media_view {
    lib_storage_medium *medium;
    const char *path;
    lib_storage_medium_mode mode;
} app_softpc_compat_media_view;

enum { APP_SOFTPC_COMPAT_MEDIA_ARCHIVE_PATH_MAX = 1024u };
#define APP_SOFTPC_COMPAT_DISK_SECTOR_BYTES 512u

/* Apply the same address limits at decode and attach, before narrowing. */
static inline lib_bool app_softpc_compat_floppy_size_supported(lib_u64 bytes)
{
    return bytes != 0u && bytes <= LONG_MAX && bytes % APP_SOFTPC_COMPAT_DISK_SECTOR_BYTES == 0u;
}

static inline lib_bool app_softpc_compat_hdd_size_supported(lib_u64 bytes)
{
    /* The final sector of a 2-GiB disk starts at a signed 32-bit offset. */
    return bytes >= APP_SOFTPC_COMPAT_DISK_SECTOR_BYTES && bytes <= (lib_u64)INT_MAX + 1u;
}

void app_softpc_compat_floppy_media_view(unsigned slot, app_softpc_compat_media_view *view);
void app_softpc_compat_hdd_media_view(unsigned slot, app_softpc_compat_media_view *view);
/* Attach and snapshot replay both pass a validated local drive index and
 * a bounded path with an owned medium, or a null pair to eject. On commit
 * the replacement is consumed even if closing the previous medium fails. */
lib_status app_softpc_compat_floppy_media_install(unsigned slot,
    const char *path, lib_storage_medium_mode mode,
    lib_storage_medium **replacement);
lib_status app_softpc_compat_hdd_media_install(unsigned slot,
    const char *path, lib_storage_medium_mode mode,
    lib_storage_medium **replacement);

typedef struct app_softpc_compat_media_archive app_softpc_compat_media_archive;
void app_softpc_compat_media_archive_dispose(app_softpc_compat_media_archive **archive);
lib_status app_softpc_compat_media_archive_capture(app_softpc_compat_media_archive **archive);
lib_status app_softpc_compat_media_archive_write(const app_softpc_compat_media_archive *archive,
    app_softpc_compat_snapshot_bytes_write write, void *context);
lib_status app_softpc_compat_media_archive_read(app_softpc_compat_media_archive **archive,
    app_softpc_compat_snapshot_bytes_read read, void *context);
/* Prepare owns verified replacements until restore or disposal.
 * A conflicting exclusive path is reopened and verified after detach. */
lib_status app_softpc_compat_media_archive_prepare(app_softpc_compat_media_archive *archive);
lib_status app_softpc_compat_media_archive_restore(app_softpc_compat_media_archive *archive);

#endif
