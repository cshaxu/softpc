#ifndef DLL_SOFTPC_COMPAT_MEDIA_SNAPSHOT_H
#define DLL_SOFTPC_COMPAT_MEDIA_SNAPSHOT_H

#include "snapshot_stream.h"
#include "lib/storage/medium_interface.h"

/* Borrowed only during an executor-owned media operation. */
typedef struct dll_softpc_compat_media_view {
    lib_storage_medium *medium;
    const char *path;
    lib_storage_medium_mode mode;
} dll_softpc_compat_media_view;

enum { DLL_SOFTPC_COMPAT_MEDIA_ARCHIVE_PATH_MAX = 1024u };
#define DLL_SOFTPC_COMPAT_DISK_SECTOR_BYTES 512u

/* Apply the same address limits at decode and attach, before narrowing. */
static inline lib_bool dll_softpc_compat_floppy_size_supported(lib_u64 bytes)
{
    return bytes != 0u && bytes <= LONG_MAX && bytes % DLL_SOFTPC_COMPAT_DISK_SECTOR_BYTES == 0u;
}

static inline lib_bool dll_softpc_compat_hdd_size_supported(lib_u64 bytes)
{
    /* The final sector of a 2-GiB disk starts at a signed 32-bit offset. */
    return bytes >= DLL_SOFTPC_COMPAT_DISK_SECTOR_BYTES && bytes <= (lib_u64)INT_MAX + 1u;
}

void dll_softpc_compat_floppy_media_view(unsigned slot, dll_softpc_compat_media_view *view);
void dll_softpc_compat_hdd_media_view(unsigned slot, dll_softpc_compat_media_view *view);
/* Attach and snapshot replay both pass a validated local drive index and
 * a bounded path with an owned medium, or a null pair to eject. On commit
 * the replacement is consumed even if closing the previous medium fails. */
lib_status dll_softpc_compat_floppy_media_install(unsigned slot,
    const char *path, lib_storage_medium_mode mode,
    lib_storage_medium **replacement);
lib_status dll_softpc_compat_hdd_media_install(unsigned slot,
    const char *path, lib_storage_medium_mode mode,
    lib_storage_medium **replacement);

typedef struct dll_softpc_compat_media_archive dll_softpc_compat_media_archive;
void dll_softpc_compat_media_archive_dispose(dll_softpc_compat_media_archive **archive);
lib_status dll_softpc_compat_media_archive_capture(dll_softpc_compat_media_archive **archive);
lib_status dll_softpc_compat_media_archive_write(const dll_softpc_compat_media_archive *archive,
    dll_softpc_compat_snapshot_bytes_write write, void *context);
lib_status dll_softpc_compat_media_archive_read(dll_softpc_compat_media_archive **archive,
    dll_softpc_compat_snapshot_bytes_read read, void *context);
/* Prepare owns verified replacements until restore or disposal.
 * A conflicting exclusive path is reopened and verified after detach. */
lib_status dll_softpc_compat_media_archive_prepare(dll_softpc_compat_media_archive *archive);
lib_status dll_softpc_compat_media_archive_restore(dll_softpc_compat_media_archive *archive);

#endif
