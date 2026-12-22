#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
#include "mirror_types_interface.h"
#include "host_def.h"
#include "platform_interface.h"

#include "fdisk.h"
#include "lib/storage/medium_interface.h"
#include "hdd_media.h"
#include "media_snapshot_interface.h"

typedef struct softpc_disk_media
{
    lib_storage_medium *medium;
    lib_storage_medium_mode mode;
    IU32 total_sectors;
    char path[SOFTPC_MEDIA_ARCHIVE_PATH_MAX];
} softpc_disk_media;

static softpc_disk_media softpc_hdd_media[2];
#define SOFTPC_DISK_SECTOR_BYTES 512u

static int softpc_hdd_size_supported(lib_size bytes)
{
    /* Original controller/host byte offsets are signed 32-bit values. The
       final sector of a 2-GiB image still starts at a representable offset. */
    return bytes >= SOFTPC_DISK_SECTOR_BYTES && bytes <= (lib_size)INT_MAX + 1u;
}

const CHAR *softpc_hdd_media_config_path(unsigned int index)
{
    if (index >= 2u)
        return NULL;
    return softpc_hdd_media[index].path[0] == '\0' ? NULL :
        softpc_hdd_media[index].path;
}

static int close_disks(void)
{
    unsigned index;
    int closed = 1;
    for (index = 0; index < 2; ++index) {
        if (lib_storage_medium_destroy(&softpc_hdd_media[index].medium) !=
            LIB_STATUS_OK) closed = 0;
        softpc_hdd_media[index] = (softpc_disk_media){0};
    }
    return closed;
}

int softpc_platform_hdd_attach(const char *path, lib_storage_medium_mode mode)
{
    lib_storage_medium *medium = NULL;
    lib_status status;
    if (!close_disks()) return 0;
    if (path == NULL) return 1;
    if (lib_text_length(path) >= SOFTPC_MEDIA_ARCHIVE_PATH_MAX) return 0;
    if (lib_storage_medium_open(path, mode, &medium) != LIB_STATUS_OK) return 0;
    status = softpc_hdd_media_install(0, path, mode, &medium);
    lib_storage_medium_destroy(&medium);
    return status == LIB_STATUS_OK;
}

void softpc_platform_hdd_detach(void)
{
    fdisk_iodetach();
    close_disks();
}

void host_fdisk_get_params(driveid, cylinders, heads, sectors) int driveid;
int *cylinders;
int *heads;
int *sectors;
{
    IU32 total_sectors = 0u;
    if ((unsigned)driveid < 2u)
        total_sectors = softpc_hdd_media[driveid].total_sectors;
    *heads = 16;
    *sectors = 63;
    *cylinders = (int)(total_sectors / ((IU32)*heads * (IU32)*sectors));
    if (*cylinders < 1)
        *cylinders = 1;
}

static softpc_disk_media *softpc_hdd_transfer(int driveid, int offset,
    int sectors, lib_size *bytes)
{
    softpc_disk_media *media;
    lib_size extent;
    if ((unsigned)driveid >= 2u || offset < 0 || sectors < 0)
        return NULL;
    media = &softpc_hdd_media[driveid];
    extent = (lib_size)media->total_sectors * SOFTPC_DISK_SECTOR_BYTES;
    if (media->medium == NULL || (lib_size)offset > extent ||
        (lib_size)sectors > (extent - (lib_size)offset) / SOFTPC_DISK_SECTOR_BYTES)
        return NULL;
    *bytes = (lib_size)sectors * SOFTPC_DISK_SECTOR_BYTES;
    return media;
}

int host_fdisk_rd(driveid, offset, sectors, buffer)
int driveid;
int offset;
int sectors;
char *buffer;
{
    lib_size bytes;
    softpc_disk_media *media = softpc_hdd_transfer(driveid, offset, sectors, &bytes);
    return media != NULL && lib_storage_medium_read_at(media->medium, (lib_size)offset, buffer,
        bytes) == LIB_STATUS_OK;
}

int host_fdisk_wt(driveid, offset, sectors, buffer)
int driveid;
int offset;
int sectors;
char *buffer;
{
    lib_size bytes;
    softpc_disk_media *media = softpc_hdd_transfer(driveid, offset, sectors, &bytes);
    return media != NULL && lib_storage_medium_write_at(media->medium, (lib_size)offset, buffer,
        bytes) == LIB_STATUS_OK;
}

void host_fdisk_seek0(driveid) int driveid;
{
    UNUSED(driveid);
}

void softpc_hdd_media_view(unsigned slot, softpc_media_view *view)
{
    *view = (softpc_media_view){0};
    if (slot >= 2u) return;
    view->medium = softpc_hdd_media[slot].medium;
    view->path = softpc_hdd_media[slot].path;
    view->mode = softpc_hdd_media[slot].mode;
}

lib_status softpc_hdd_media_install(unsigned slot, const char *path,
    lib_storage_medium_mode mode, lib_storage_medium **replacement)
{
    softpc_disk_media *media = &softpc_hdd_media[slot];
    lib_storage_medium *retired = NULL;
    lib_size bytes = 0;
    lib_status status;
    if (path != NULL) {
        bytes = lib_storage_medium_byte_count(*replacement);
        if (!softpc_hdd_size_supported(bytes)) return LIB_STATUS_INVALID_ARGUMENT;
    }
    status = lib_storage_medium_replace(&media->medium, *replacement, &retired);
    if (status != LIB_STATUS_OK) return status;
    *replacement = NULL;
    media->mode = mode;
    media->total_sectors = (IU32)(bytes / SOFTPC_DISK_SECTOR_BYTES);
    if (path != NULL) lib_memory_copy(media->path, path, lib_text_length(path) + 1u);
    else media->path[0] = '\0';
    return lib_storage_medium_destroy(&retired);
}
