#include "media_fixture.h"
#include "lib/types/text_interface.h"

#include "compat/gfi_image.c"

int main(void)
{
    lib_storage_medium *replacement = NULL;
    app_softpc_compat_media_view view;
    unsigned calls;
    app_softpc_compat_test_make_disk("gfi-first.img");
    app_softpc_compat_test_make_disk("gfi-second.img");
    assert(app_softpc_compat_platform_floppy_attach("gfi-first.img", LIB_STORAGE_MEDIUM_OVERLAY));
    assert(lib_storage_medium_create_zero_overlay(513u, &replacement) == LIB_STATUS_OK);
    assert(app_softpc_compat_floppy_media_install(0u, "unaligned", LIB_STORAGE_MEDIUM_OVERLAY,
        &replacement) == LIB_STATUS_INVALID_ARGUMENT);
    app_softpc_compat_floppy_media_view(0u, &view);
    assert(replacement != NULL && lib_text_compare(view.path, "gfi-first.img") == 0);
    assert(lib_storage_medium_destroy(&replacement) == LIB_STATUS_OK);
    app_softpc_compat_test_fail_close = 1;
    assert(!app_softpc_compat_platform_floppy_attach("gfi-second.img", LIB_STORAGE_MEDIUM_OVERLAY));
    app_softpc_compat_floppy_media_view(0u, &view);
    assert(view.medium != NULL && lib_text_compare(view.path, "gfi-second.img") == 0);
    assert(lib_storage_medium_open("gfi-first.img", LIB_STORAGE_MEDIUM_OVERLAY, &replacement) == LIB_STATUS_OK);
    assert(app_softpc_compat_floppy_media_install(0u, "third", LIB_STORAGE_MEDIUM_OVERLAY,
        &replacement) == LIB_STATUS_IO_ERROR);
    app_softpc_compat_floppy_media_view(0u, &view);
    assert(replacement == NULL && view.medium != NULL);
    assert(lib_text_compare(view.path, "third") == 0);
    assert(app_softpc_compat_floppy_media_install(0u, NULL, LIB_STORAGE_MEDIUM_OVERLAY,
        &replacement) == LIB_STATUS_IO_ERROR);
    app_softpc_compat_floppy_media_view(0u, &view);
    assert(view.medium == NULL && view.path[0] == '\0');
    assert(app_softpc_compat_gfi_drives[0].drive_type != GFI_DRIVE_TYPE_NULL);
    calls = app_softpc_compat_test_closes;
    assert(app_softpc_compat_floppy_media_install(0u, NULL, LIB_STORAGE_MEDIUM_OVERLAY,
        &replacement) == LIB_STATUS_OK && app_softpc_compat_test_closes == calls);
    app_softpc_compat_test_fail_close = 0;
    assert(lib_storage_medium_create_zero_overlay((lib_size)LONG_MAX + 1u, &replacement) == LIB_STATUS_OK);
    assert(app_softpc_compat_floppy_media_install(0u, "oversize", LIB_STORAGE_MEDIUM_OVERLAY,
        &replacement) == LIB_STATUS_INVALID_ARGUMENT && replacement != NULL);
    assert(lib_storage_medium_destroy(&replacement) == LIB_STATUS_OK);
    assert(remove("gfi-first.img") == 0 && remove("gfi-second.img") == 0);
    puts("App-SoftPC GFI media failure and capacity: OK");
    return 0;
}
