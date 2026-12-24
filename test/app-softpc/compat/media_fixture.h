#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include "lib/storage/medium_interface.h"

static unsigned app_softpc_compat_test_closes, app_softpc_compat_test_opens;
static int app_softpc_compat_test_fail_close;
static lib_size app_softpc_compat_test_opened_bytes = 512u, app_softpc_compat_test_reported_bytes;
static lib_storage_medium *app_softpc_compat_test_sized_medium;

/* Real small leases, scripted close status and reported size: no host media,
   native audio device or multi-gigabyte allocation is needed by these units. */
static lib_status app_softpc_compat_test_close_medium(lib_storage_medium **medium)
{
    int fail = 0;
    if (*medium != NULL) {
        fail = app_softpc_compat_test_fail_close;
        ++app_softpc_compat_test_closes;
        if (*medium == app_softpc_compat_test_sized_medium) app_softpc_compat_test_sized_medium = NULL;
    }
    assert(lib_storage_medium_destroy(medium) == LIB_STATUS_OK);
    return fail ? LIB_STATUS_IO_ERROR : LIB_STATUS_OK;
}

static lib_status app_softpc_compat_test_open_medium(const char *path, lib_storage_medium_mode mode,
    lib_storage_medium **medium)
{
    (void)path; (void)mode;
    ++app_softpc_compat_test_opens;
    assert(lib_storage_medium_create_zero_overlay(512u, medium) == LIB_STATUS_OK);
    app_softpc_compat_test_sized_medium = *medium;
    app_softpc_compat_test_reported_bytes = app_softpc_compat_test_opened_bytes;
    return LIB_STATUS_OK;
}

static lib_size app_softpc_compat_test_medium_bytes(const lib_storage_medium *medium)
{
    return medium == app_softpc_compat_test_sized_medium ? app_softpc_compat_test_reported_bytes :
        lib_storage_medium_byte_count(medium);
}
