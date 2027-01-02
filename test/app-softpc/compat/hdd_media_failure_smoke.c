#include "media_fixture.h"
#include "lib/types/text_interface.h"

#include "compat/hdd_media.c"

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
    assert(app_softpc_compat_platform_hdd_attach("hdd-test.img", LIB_STORAGE_MEDIUM_OVERLAY));
    assert(lib_storage_medium_open("hdd-test.img", LIB_STORAGE_MEDIUM_OVERLAY, &replacement) == LIB_STATUS_OK);
    assert(app_softpc_compat_hdd_media_install(1u, "other", LIB_STORAGE_MEDIUM_OVERLAY,
        &replacement) == LIB_STATUS_OK);
    app_softpc_compat_test_fail_close = 1; calls = app_softpc_compat_test_closes;
    assert(!app_softpc_compat_platform_hdd_attach("hdd-test.img", LIB_STORAGE_MEDIUM_OVERLAY));
    assert(app_softpc_compat_test_closes == calls + 2u); /* Both consumed leases cleared before returning. */
    app_softpc_compat_hdd_media_view(0u, &view);
    assert(view.medium == NULL && view.path[0] == '\0');
    app_softpc_compat_hdd_media_view(1u, &view);
    assert(view.medium == NULL && view.path[0] == '\0');
    app_softpc_compat_test_fail_close = 0;
    assert(app_softpc_compat_platform_hdd_attach("hdd-test.img", LIB_STORAGE_MEDIUM_OVERLAY));
    assert(lib_storage_medium_open("hdd-test.img", LIB_STORAGE_MEDIUM_OVERLAY, &replacement) == LIB_STATUS_OK);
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
    char buffer[512] = {0};
    assert(lib_storage_medium_create_zero_overlay(limit, &replacement) == LIB_STATUS_OK);
    assert(app_softpc_compat_hdd_media_install(0u, "restored-limit", LIB_STORAGE_MEDIUM_OVERLAY,
        &replacement) == LIB_STATUS_OK && !replacement);
    assert(host_fdisk_rd(0, 0, 1, buffer));
    buffer[511] = 73;
    assert(host_fdisk_wt(0, INT_MAX - 511, 1, buffer));
    buffer[511] = 0;
    assert(host_fdisk_rd(0, INT_MAX - 511, 1, buffer) && buffer[511] == 73);
    assert(!host_fdisk_rd(0, INT_MAX - 511, 2, buffer));
    assert(!host_fdisk_wt(0, 0, INT_MAX, buffer));
    assert(!host_fdisk_rd(0, -1, 1, buffer));
    assert(!host_fdisk_rd(0, 0, -1, buffer));
    assert(lib_storage_medium_create_zero_overlay(limit + 512u, &replacement) == LIB_STATUS_OK);
    assert(app_softpc_compat_hdd_media_install(0u, "too-large", LIB_STORAGE_MEDIUM_OVERLAY,
        &replacement) == LIB_STATUS_INVALID_ARGUMENT && replacement);
    assert(app_softpc_compat_hdd_media[0].total_sectors == 4194304u);
    assert(lib_storage_medium_destroy(&replacement) == LIB_STATUS_OK);
    assert(lib_storage_medium_create_zero_overlay(511u, &replacement) == LIB_STATUS_OK);
    assert(app_softpc_compat_hdd_media_install(0u, "short", LIB_STORAGE_MEDIUM_OVERLAY,
        &replacement) == LIB_STATUS_INVALID_ARGUMENT && replacement);
    assert(lib_storage_medium_destroy(&replacement) == LIB_STATUS_OK);
    assert(app_softpc_compat_platform_hdd_attach("hdd-test.img", LIB_STORAGE_MEDIUM_OVERLAY));
    assert(host_fdisk_rd(0, 0, 1, buffer));
    assert(!host_fdisk_rd(0, 512, 1, buffer));
    app_softpc_compat_platform_hdd_detach();
    assert(app_softpc_compat_test_detaches == 1u && app_softpc_compat_hdd_media[0].medium == NULL);
}

int main(void)
{
    app_softpc_compat_test_make_disk("hdd-test.img");
    app_softpc_compat_test_check_hdd();
    app_softpc_compat_test_check_hdd_bounds();
    assert(remove("hdd-test.img") == 0);
    puts("App-SoftPC HDD media failure and capacity: OK");
    return 0;
}
