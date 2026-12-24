#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
#include "media_snapshot_interface.h"


enum { APP_SOFTPC_COMPAT_MEDIA_SLOTS = 4, APP_SOFTPC_COMPAT_MEDIA_BLOCK_BYTES = 4096 };

typedef struct app_softpc_compat_media_page {
    struct app_softpc_compat_media_page *next;
    lib_u64 offset;
    lib_u32 count;
    lib_u8 bytes[APP_SOFTPC_COMPAT_MEDIA_BLOCK_BYTES];
} app_softpc_compat_media_page;

typedef struct app_softpc_compat_media_slot {
    lib_u32 present, mode;
    lib_u64 size, page_count;
    lib_u8 digest[LIB_BASE_SHA256_BYTES];
    char path[APP_SOFTPC_COMPAT_MEDIA_ARCHIVE_PATH_MAX];
    app_softpc_compat_media_page *pages;
    lib_storage_medium *medium;
} app_softpc_compat_media_slot;

struct app_softpc_compat_media_archive {
    app_softpc_compat_media_slot slots[APP_SOFTPC_COMPAT_MEDIA_SLOTS];
    lib_bool prepared;
};

static void app_softpc_compat_get_media_view(unsigned index, app_softpc_compat_media_view *view)
{
    if (index < 2) app_softpc_compat_floppy_media_view(index, view);
    else app_softpc_compat_hdd_media_view(index - 2, view);
}

static lib_status app_softpc_compat_verify_base(const app_softpc_compat_media_slot *slot, lib_storage_medium *base)
{
    lib_u8 digest[LIB_BASE_SHA256_BYTES];
    if (lib_storage_medium_byte_count(base) != slot->size) return LIB_STATUS_INVALID_ARGUMENT;
    lib_status status = lib_storage_medium_base_sha256(base, NULL, NULL, digest);
    if (status != LIB_STATUS_OK) return status;
    return lib_memory_compare(digest, slot->digest, sizeof(digest)) == 0 ?
        LIB_STATUS_OK : LIB_STATUS_INVALID_ARGUMENT;
}

static void app_softpc_compat_release_media(app_softpc_compat_media_archive *archive)
{
    unsigned i;
    for (i = 0; i < APP_SOFTPC_COMPAT_MEDIA_SLOTS; ++i)
        (void)lib_storage_medium_destroy(&archive->slots[i].medium);
    archive->prepared = LIB_FALSE;
}

void app_softpc_compat_media_archive_dispose(app_softpc_compat_media_archive **archive)
{
    unsigned i;
    if (archive == NULL || *archive == NULL) return;
    app_softpc_compat_release_media(*archive);
    for (i=0; i<APP_SOFTPC_COMPAT_MEDIA_SLOTS; ++i) {
        app_softpc_compat_media_slot *slot = &(*archive)->slots[i];
        app_softpc_compat_media_page *page = slot->pages;
        while (page != NULL) {
            app_softpc_compat_media_page *next = page->next;
            lib_release(page); page = next;
        }
    }
    lib_release(*archive); *archive = NULL;
}

typedef struct app_softpc_compat_media_capture {
    app_softpc_compat_media_page **tail;
    lib_u64 count;
} app_softpc_compat_media_capture;

static lib_status app_softpc_compat_capture_page(void *context, lib_size offset, const lib_u8 *bytes, lib_size count)
{
    app_softpc_compat_media_capture *capture = context;
    app_softpc_compat_media_page *page = lib_allocate_zero(1, sizeof(*page));
    if (page == NULL) return LIB_STATUS_NO_MEMORY;
    page->offset = offset;
    page->count = (lib_u32)count;
    lib_memory_copy(page->bytes, bytes, count);
    *capture->tail = page;
    capture->tail = &page->next;
    ++capture->count;
    return LIB_STATUS_OK;
}

static lib_status app_softpc_compat_capture_slot(app_softpc_compat_media_slot *slot, const app_softpc_compat_media_view *view)
{
    if (view->medium == NULL) return LIB_STATUS_OK;
    slot->present = 1;
    slot->mode = view->mode;
    slot->size = lib_storage_medium_byte_count(view->medium);
    lib_memory_copy(slot->path, view->path, lib_text_length(view->path) + 1u);
    app_softpc_compat_media_capture capture = { &slot->pages, 0 };
    lib_status status = lib_storage_medium_base_sha256(view->medium, app_softpc_compat_capture_page, &capture,
        slot->digest);
    slot->page_count = capture.count;
    return status;
}

lib_status app_softpc_compat_media_archive_capture(app_softpc_compat_media_archive **archive)
{
    app_softpc_compat_media_archive *result;
    lib_status status = LIB_STATUS_OK;
    unsigned i;
    if (archive == NULL) return LIB_STATUS_INVALID_ARGUMENT;
    result = lib_allocate_zero(1, sizeof(*result));
    if (result == NULL) return LIB_STATUS_NO_MEMORY;
    for (i=0; i<APP_SOFTPC_COMPAT_MEDIA_SLOTS && status == LIB_STATUS_OK; ++i) {
        app_softpc_compat_media_view view;
        app_softpc_compat_get_media_view(i, &view);
        status = app_softpc_compat_capture_slot(&result->slots[i], &view);
    }
    if (status != LIB_STATUS_OK) { app_softpc_compat_media_archive_dispose(&result); return status; }
    app_softpc_compat_media_archive_dispose(archive); *archive = result;
    return LIB_STATUS_OK;
}

lib_status app_softpc_compat_media_archive_write(const app_softpc_compat_media_archive *archive,
    app_softpc_compat_snapshot_bytes_write write, void *context)
{
    lib_status status;
    unsigned i;
    if (archive == NULL || write == NULL) return LIB_STATUS_INVALID_ARGUMENT;
    for (i=0, status=LIB_STATUS_OK; i<APP_SOFTPC_COMPAT_MEDIA_SLOTS && status == LIB_STATUS_OK; ++i) {
        const app_softpc_compat_media_slot *slot = &archive->slots[i];
        const app_softpc_compat_media_page *page;
        status = app_softpc_compat_snapshot_stream_write_u32(write, context, slot->present);
        if (status != LIB_STATUS_OK || !slot->present) continue;
        status = app_softpc_compat_snapshot_stream_write_u32(write, context, slot->mode);
        if (status == LIB_STATUS_OK) status = app_softpc_compat_snapshot_stream_write_u64(write, context, slot->size);
        if (status == LIB_STATUS_OK) status = write(context, slot->digest, sizeof(slot->digest));
        if (status == LIB_STATUS_OK) status = app_softpc_compat_snapshot_stream_write_u32(write,
            context, (lib_u32)lib_text_length(slot->path));
        if (status == LIB_STATUS_OK) status = write(context,
            (const lib_u8 *)slot->path, lib_text_length(slot->path));
        if (status == LIB_STATUS_OK) status = app_softpc_compat_snapshot_stream_write_u64(write, context, slot->page_count);
        for (page=slot->pages; page != NULL && status == LIB_STATUS_OK; page=page->next) {
            status = app_softpc_compat_snapshot_stream_write_u64(write, context, page->offset);
            if (status == LIB_STATUS_OK) status = app_softpc_compat_snapshot_stream_write_u32(write, context, page->count);
            if (status == LIB_STATUS_OK) status = write(context, page->bytes, page->count);
        }
    }
    return status;
}

static lib_status app_softpc_compat_read_pages(app_softpc_compat_media_slot *slot, app_softpc_compat_snapshot_bytes_read read,
    void *context)
{
    app_softpc_compat_media_page **tail = &slot->pages;
    lib_u64 i, next = 0;
    lib_status status = app_softpc_compat_snapshot_stream_read_u64(read, context, &slot->page_count);
    if (status != LIB_STATUS_OK) return status;
    if (slot->page_count > (slot->size - 1) / APP_SOFTPC_COMPAT_MEDIA_BLOCK_BYTES + 1 ||
        (slot->mode != LIB_STORAGE_MEDIUM_OVERLAY && slot->page_count != 0))
        return LIB_STATUS_INVALID_ARGUMENT;
    for (i = 0; i < slot->page_count; ++i) {
        lib_u64 offset, remaining;
        lib_u32 bytes;
        app_softpc_compat_media_page *page;
        status = app_softpc_compat_snapshot_stream_read_u64(read, context, &offset);
        if (status != LIB_STATUS_OK) return status;
        status = app_softpc_compat_snapshot_stream_read_u32(read, context, &bytes);
        if (status != LIB_STATUS_OK) return status;
        if (offset < next || offset >= slot->size || offset % APP_SOFTPC_COMPAT_MEDIA_BLOCK_BYTES != 0)
            return LIB_STATUS_INVALID_ARGUMENT;
        remaining = slot->size - offset;
        if (bytes != (remaining < APP_SOFTPC_COMPAT_MEDIA_BLOCK_BYTES ? remaining : APP_SOFTPC_COMPAT_MEDIA_BLOCK_BYTES))
            return LIB_STATUS_INVALID_ARGUMENT;
        page = lib_allocate_zero(1, sizeof(*page));
        if (page == NULL) return LIB_STATUS_NO_MEMORY;
        page->offset = offset;
        page->count = bytes;
        *tail = page;
        tail = &page->next;
        next = offset + bytes;
        status = read(context, page->bytes, bytes);
        if (status != LIB_STATUS_OK) return status;
    }
    return LIB_STATUS_OK;
}

static lib_status app_softpc_compat_read_slot(app_softpc_compat_media_slot *slot, unsigned index,
    app_softpc_compat_snapshot_bytes_read read, void *context)
{
    lib_u32 length;
    lib_status status = app_softpc_compat_snapshot_stream_read_u32(read, context, &slot->present);
    if (status != LIB_STATUS_OK || !slot->present) return status;
    if (slot->present != 1) return LIB_STATUS_INVALID_ARGUMENT;
    status = app_softpc_compat_snapshot_stream_read_u32(read, context, &slot->mode);
    if (status != LIB_STATUS_OK) return status;
    status = app_softpc_compat_snapshot_stream_read_u64(read, context, &slot->size);
    if (status != LIB_STATUS_OK) return status;
    if (slot->mode > LIB_STORAGE_MEDIUM_OVERLAY ||
        !(index < 2 ? app_softpc_compat_floppy_size_supported(slot->size) :
            app_softpc_compat_hdd_size_supported(slot->size)))
        return LIB_STATUS_INVALID_ARGUMENT;
    status = read(context, slot->digest, sizeof(slot->digest));
    if (status != LIB_STATUS_OK) return status;
    status = app_softpc_compat_snapshot_stream_read_u32(read, context, &length);
    if (status != LIB_STATUS_OK) return status;
    if (length == 0u || length >= sizeof(slot->path)) return LIB_STATUS_INVALID_ARGUMENT;
    /* The archive starts zeroed, including the byte after the path. */
    status = read(context, (lib_u8 *)slot->path, length);
    if (status != LIB_STATUS_OK) return status;
    return app_softpc_compat_read_pages(slot, read, context);
}

lib_status app_softpc_compat_media_archive_read(app_softpc_compat_media_archive **archive,
    app_softpc_compat_snapshot_bytes_read read, void *context)
{
    app_softpc_compat_media_archive *result;
    unsigned i;
    if (archive == NULL || read == NULL) return LIB_STATUS_INVALID_ARGUMENT;
    result = lib_allocate_zero(1, sizeof(*result));
    if (result == NULL) return LIB_STATUS_NO_MEMORY;
    for (i = 0; i < APP_SOFTPC_COMPAT_MEDIA_SLOTS; ++i) {
        lib_status status = app_softpc_compat_read_slot(&result->slots[i], i, read, context);
        if (status != LIB_STATUS_OK) {
            app_softpc_compat_media_archive_dispose(&result);
            return status;
        }
    }
    app_softpc_compat_media_archive_dispose(archive);
    *archive = result;
    return LIB_STATUS_OK;
}

static lib_bool app_softpc_compat_media_same_path(const app_softpc_compat_media_slot *slot,
    const app_softpc_compat_media_view *view)
{
    return view->medium != NULL &&
        lib_text_compare(slot->path, view->path) == 0;
}

static lib_status app_softpc_compat_media_apply_pages(const app_softpc_compat_media_slot *slot,
    lib_storage_medium *medium)
{
    const app_softpc_compat_media_page *page;
    lib_status status = LIB_STATUS_OK;
    for (page = slot->pages; page != NULL && status == LIB_STATUS_OK;
        page = page->next)
        status = lib_storage_medium_write_at(medium, (lib_size)page->offset,
            page->bytes, page->count);
    return status;
}

static lib_status app_softpc_compat_open_verified(app_softpc_compat_media_slot *slot)
{
    lib_status status = lib_storage_medium_open(slot->path,
        (lib_storage_medium_mode)slot->mode, &slot->medium);
    return status == LIB_STATUS_OK ? app_softpc_compat_verify_base(slot, slot->medium) : status;
}

static lib_status app_softpc_compat_media_prepare_slot(app_softpc_compat_media_slot *slot)
{
    unsigned i;
    if (!slot->present) return LIB_STATUS_OK;
    /* An exclusive handoff can only borrow the live base until detach. */
    for (i = 0; i < APP_SOFTPC_COMPAT_MEDIA_SLOTS; ++i) {
        app_softpc_compat_media_view view;
        app_softpc_compat_get_media_view(i, &view);
        if (app_softpc_compat_media_same_path(slot, &view) &&
            (slot->mode == LIB_STORAGE_MEDIUM_DIRECT || view.mode == LIB_STORAGE_MEDIUM_DIRECT))
            return app_softpc_compat_verify_base(slot, view.medium);
    }
    return app_softpc_compat_open_verified(slot);
}

lib_status app_softpc_compat_media_archive_prepare(app_softpc_compat_media_archive *archive)
{
    lib_status status = LIB_STATUS_OK;
    unsigned i;

    if (archive == NULL)
        return LIB_STATUS_INVALID_ARGUMENT;
    app_softpc_compat_release_media(archive);
    /* This product exposes only floppy A: and fixed disk C:.  Rejecting a
       populated unsupported slot avoids silently claiming to restore it. */
    if (archive->slots[1].present || archive->slots[3].present)
        return LIB_STATUS_INVALID_ARGUMENT;
    for (i = 0; i < APP_SOFTPC_COMPAT_MEDIA_SLOTS && status == LIB_STATUS_OK; ++i)
        status = app_softpc_compat_media_prepare_slot(&archive->slots[i]);
    if (status == LIB_STATUS_OK) archive->prepared = LIB_TRUE;
    else app_softpc_compat_release_media(archive);
    return status;
}

static lib_status app_softpc_compat_install_slot(unsigned index, const app_softpc_compat_media_slot *slot,
    lib_storage_medium **medium)
{
    const char *path = *medium ? slot->path : NULL;
    lib_storage_medium_mode mode = (lib_storage_medium_mode)slot->mode;
    return index < 2 ? app_softpc_compat_floppy_media_install(index, path, mode, medium) :
        app_softpc_compat_hdd_media_install(index - 2, path, mode, medium);
}

lib_status app_softpc_compat_media_archive_restore(app_softpc_compat_media_archive *archive)
{
    unsigned i;
    lib_status status;

    if (archive == NULL || !archive->prepared) return LIB_STATUS_INVALID_STATE;
    /* Restore is the sole mutation phase.  A failure after detaching a live
       attachment deliberately leaves that slot detached: preparation is the
       no-side-effect validation boundary, not a rollback transaction. */
    archive->prepared = LIB_FALSE;
    /* Retire all slots before reopening deferred exclusive paths. */
    status = LIB_STATUS_OK;
    for (i = 0; i < APP_SOFTPC_COMPAT_MEDIA_SLOTS && status == LIB_STATUS_OK; ++i) {
        lib_storage_medium *empty = NULL;
        status = app_softpc_compat_install_slot(i, &archive->slots[i], &empty);
    }
    for (i = 0; i < APP_SOFTPC_COMPAT_MEDIA_SLOTS && status == LIB_STATUS_OK; ++i) {
        app_softpc_compat_media_slot *slot = &archive->slots[i];
        if (!slot->present) continue;
        if (slot->medium == NULL) status = app_softpc_compat_open_verified(slot);
        if (status == LIB_STATUS_OK) status = app_softpc_compat_media_apply_pages(slot, slot->medium);
        if (status == LIB_STATUS_OK) status = app_softpc_compat_install_slot(i, slot, &slot->medium);
    }
    if (status != LIB_STATUS_OK) app_softpc_compat_release_media(archive);
    return status;
}
