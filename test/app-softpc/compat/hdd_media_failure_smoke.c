#include "media_fixture.h"
#include "lib/types/text_interface.h"

static unsigned app_softpc_compat_test_transfers;
static lib_size app_softpc_compat_test_transfer_offset, app_softpc_compat_test_transfer_bytes;

static lib_status app_softpc_compat_test_read_medium(const lib_storage_medium *medium, lib_size offset,
    lib_size bytes, void *buffer)
{
    assert(medium != NULL && buffer != NULL);
    ++app_softpc_compat_test_transfers; app_softpc_compat_test_transfer_offset = offset; app_softpc_compat_test_transfer_bytes = bytes;
    return LIB_STATUS_OK;
}

static lib_status app_softpc_compat_test_write_medium(lib_storage_medium *medium, lib_size offset,
    const void *buffer, lib_size bytes)
{ return app_softpc_compat_test_read_medium(medium, offset, bytes, (void *)buffer); }

#define lib_storage_medium_open app_softpc_compat_test_open_medium
#define lib_storage_medium_destroy app_softpc_compat_test_close_medium
#define lib_storage_medium_byte_count app_softpc_compat_test_medium_bytes
#define lib_storage_medium_read_at app_softpc_compat_test_read_medium
#define lib_storage_medium_write_at app_softpc_compat_test_write_medium
#include "compat/hdd_media.c"
#undef lib_storage_medium_write_at
#undef lib_storage_medium_read_at
#undef lib_storage_medium_byte_count
#undef lib_storage_medium_destroy
#undef lib_storage_medium_open

static unsigned app_softpc_compat_test_detaches;

void fdisk_iodetach(void)
{
    assert(app_softpc_compat_hdd_media[0].medium != NULL);
    ++app_softpc_compat_test_detaches;
}

static void app_softpc_compat_test_check_hdd(void)
{
    lib_storage_medium *replacement = NULL;
    app_softpc_compat_media_view view;
    unsigned calls;
    assert(app_softpc_compat_platform_hdd_attach("first", LIB_STORAGE_MEDIUM_OVERLAY));
    assert(lib_storage_medium_create_zero_overlay(512u, &replacement) == LIB_STATUS_OK);
    assert(app_softpc_compat_hdd_media_install(1u, "other", LIB_STORAGE_MEDIUM_OVERLAY,
        &replacement) == LIB_STATUS_OK);
    app_softpc_compat_test_fail_close = 1; calls = app_softpc_compat_test_opens;
    assert(!app_softpc_compat_platform_hdd_attach("second", LIB_STORAGE_MEDIUM_OVERLAY));
    assert(app_softpc_compat_test_opens == calls); /* Both consumed leases cleared before returning. */
    app_softpc_compat_hdd_media_view(0u, &view);
    assert(view.medium == NULL && view.path[0] == '\0');
    app_softpc_compat_hdd_media_view(1u, &view);
    assert(view.medium == NULL && view.path[0] == '\0');
    app_softpc_compat_test_fail_close = 0;
    assert(app_softpc_compat_platform_hdd_attach("first", LIB_STORAGE_MEDIUM_OVERLAY));
    assert(lib_storage_medium_create_zero_overlay(512u, &replacement) == LIB_STATUS_OK);
    app_softpc_compat_test_fail_close = 1;
    assert(app_softpc_compat_hdd_media_install(0u, "replacement", LIB_STORAGE_MEDIUM_OVERLAY,
        &replacement) == LIB_STATUS_IO_ERROR);
    app_softpc_compat_hdd_media_view(0u, &view);
    assert(replacement == NULL && view.medium != NULL);
    assert(lib_text_compare(view.path, "replacement") == 0);
    assert(app_softpc_compat_hdd_media_install(0u, NULL, LIB_STORAGE_MEDIUM_OVERLAY,
        &replacement) == LIB_STATUS_IO_ERROR);
    app_softpc_compat_hdd_media_view(0u, &view);
    assert(view.medium == NULL && view.path[0] == '\0');
    calls = app_softpc_compat_test_closes;
    assert(app_softpc_compat_hdd_media_install(0u, NULL, LIB_STORAGE_MEDIUM_OVERLAY,
        &replacement) == LIB_STATUS_OK && app_softpc_compat_test_closes == calls);
    app_softpc_compat_test_fail_close = 0;
}

static void app_softpc_compat_test_check_hdd_bounds(void)
{
    const lib_size limit = (lib_size)INT_MAX + 1u;
    lib_storage_medium *replacement = NULL;
    char buffer[512];
    unsigned calls;
    app_softpc_compat_test_opened_bytes = limit;
    assert(app_softpc_compat_platform_hdd_attach("limit", LIB_STORAGE_MEDIUM_OVERLAY));
    assert(app_softpc_compat_test_open_medium("restored-limit", LIB_STORAGE_MEDIUM_OVERLAY, &replacement) == LIB_STATUS_OK);
    assert(app_softpc_compat_hdd_media_install(0u, "restored-limit", LIB_STORAGE_MEDIUM_OVERLAY,
        &replacement) == LIB_STATUS_OK && replacement == NULL);
    assert(host_fdisk_rd(0, 0, 1, buffer));
    assert(host_fdisk_wt(0, INT_MAX - 511, 1, buffer));
    assert(app_softpc_compat_test_transfer_offset == limit - 512u && app_softpc_compat_test_transfer_bytes == 512u);
    calls = app_softpc_compat_test_transfers;
    assert(!host_fdisk_rd(0, INT_MAX - 511, 2, buffer));
    assert(!host_fdisk_wt(0, 0, INT_MAX, buffer));
    assert(!host_fdisk_rd(0, -1, 1, buffer));
    assert(!host_fdisk_rd(0, 0, -1, buffer));
    assert(app_softpc_compat_test_transfers == calls);
    assert(app_softpc_compat_test_open_medium("too-large", LIB_STORAGE_MEDIUM_OVERLAY, &replacement) == LIB_STATUS_OK);
    app_softpc_compat_test_reported_bytes = limit + 512u;
    assert(app_softpc_compat_hdd_media_install(0u, "too-large", LIB_STORAGE_MEDIUM_OVERLAY,
        &replacement) == LIB_STATUS_INVALID_ARGUMENT && replacement != NULL);
    assert(app_softpc_compat_hdd_media[0].total_sectors == 4194304u);
    assert(app_softpc_compat_test_close_medium(&replacement) == LIB_STATUS_OK);
    app_softpc_compat_test_opened_bytes = limit + 512u;
    assert(!app_softpc_compat_platform_hdd_attach("too-large", LIB_STORAGE_MEDIUM_OVERLAY));
    assert(app_softpc_compat_hdd_media[0].medium == NULL);
    if (sizeof(lib_size) > 4u) {
        app_softpc_compat_test_opened_bytes = (lib_size)((lib_u64)1u << 32);
        assert(!app_softpc_compat_platform_hdd_attach("4-GiB", LIB_STORAGE_MEDIUM_OVERLAY));
    }
    app_softpc_compat_test_opened_bytes = 511u;
    assert(!app_softpc_compat_platform_hdd_attach("short", LIB_STORAGE_MEDIUM_OVERLAY));
    app_softpc_compat_test_opened_bytes = 512u;
    assert(app_softpc_compat_platform_hdd_attach("small", LIB_STORAGE_MEDIUM_OVERLAY));
    assert(host_fdisk_rd(0, 0, 1, buffer));
    assert(!host_fdisk_rd(0, 512, 1, buffer));
    app_softpc_compat_platform_hdd_detach();
    assert(app_softpc_compat_test_detaches == 1u && app_softpc_compat_hdd_media[0].medium == NULL);
}

int main(void)
{
    app_softpc_compat_test_check_hdd();
    app_softpc_compat_test_check_hdd_bounds();
    puts("App-SoftPC HDD media failure and capacity: OK");
    return 0;
}
