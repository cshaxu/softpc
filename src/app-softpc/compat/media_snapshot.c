#include "lib/types/types_interface.h"
#include "media_snapshot_interface.h"


enum { MEDIA_SLOTS = 4, MEDIA_BLOCK_BYTES = 4096 };

typedef struct media_page {
    struct media_page *next;
    lib_u64 offset;
    lib_u32 count;
    lib_u8 bytes[MEDIA_BLOCK_BYTES];
} media_page;

typedef struct media_slot {
    lib_u32 present, mode;
    lib_u64 size, page_count;
    lib_u8 digest[BASE_SHA256_BYTES];
    char path[SOFTPC_MEDIA_ARCHIVE_PATH_MAX];
    media_page *pages;
} media_slot;

struct softpc_media_archive {
    media_slot slots[MEDIA_SLOTS];
    lib_bool prepared;
};

static void media_view(unsigned index, softpc_media_view *view)
{
    if (index < 2) softpc_floppy_media_view(index, view);
    else softpc_hdd_media_view(index - 2, view);
}

static lib_status verify_base(const media_slot *slot, lib_storage_medium *base)
{
    lib_u8 digest[BASE_SHA256_BYTES];
    if (lib_storage_medium_byte_count(base) != slot->size) return LIB_STATUS_INVALID_ARGUMENT;
    lib_status status = lib_storage_medium_base_sha256(base, digest, NULL, NULL);
    if (status != LIB_STATUS_OK) return status;
    return lib_memory_compare(digest, slot->digest, sizeof(digest)) == 0 ?
        LIB_STATUS_OK : LIB_STATUS_INVALID_ARGUMENT;
}

void softpc_media_archive_dispose(softpc_media_archive **archive)
{
    unsigned i;
    if (archive == NULL || *archive == NULL) return;
    for (i=0; i<MEDIA_SLOTS; ++i) {
        media_slot *slot = &(*archive)->slots[i];
        media_page *page = slot->pages;
        while (page != NULL) {
            media_page *next = page->next;
            lib_release(page); page = next;
        }
    }
    lib_release(*archive); *archive = NULL;
}

typedef struct media_capture {
    media_page **tail;
    lib_u64 count;
} media_capture;

static lib_status capture_page(void *context, lib_size offset, const lib_u8 *bytes, lib_size count)
{
    media_capture *capture = context;
    media_page *page = lib_allocate_zero(1, sizeof(*page));
    if (page == NULL) return LIB_STATUS_NO_MEMORY;
    page->offset = offset;
    page->count = (lib_u32)count;
    lib_memory_copy(page->bytes, bytes, count);
    *capture->tail = page;
    capture->tail = &page->next;
    ++capture->count;
    return LIB_STATUS_OK;
}

static lib_status capture_slot(media_slot *slot, const softpc_media_view *view)
{
    if (view->medium == NULL) return LIB_STATUS_OK;
    if (view->path == NULL || lib_text_length(view->path) >= sizeof(slot->path))
        return LIB_STATUS_INVALID_ARGUMENT;
    slot->present = 1;
    slot->mode = view->mode;
    slot->size = lib_storage_medium_byte_count(view->medium);
    lib_memory_copy(slot->path, view->path, lib_text_length(view->path) + 1u);
    media_capture capture = { &slot->pages, 0 };
    lib_status status = lib_storage_medium_base_sha256(view->medium, slot->digest,
        capture_page, &capture);
    slot->page_count = capture.count;
    return status;
}

lib_status softpc_media_archive_capture(softpc_media_archive **archive)
{
    softpc_media_archive *result;
    lib_status status = LIB_STATUS_OK;
    unsigned i;
    if (archive == NULL) return LIB_STATUS_INVALID_ARGUMENT;
    result = lib_allocate_zero(1, sizeof(*result));
    if (result == NULL) return LIB_STATUS_NO_MEMORY;
    for (i=0; i<MEDIA_SLOTS && status == LIB_STATUS_OK; ++i) {
        softpc_media_view view;
        media_view(i, &view);
        status = capture_slot(&result->slots[i], &view);
    }
    if (status != LIB_STATUS_OK) { softpc_media_archive_dispose(&result); return status; }
    softpc_media_archive_dispose(archive); *archive = result;
    return LIB_STATUS_OK;
}

lib_status softpc_media_archive_write(const softpc_media_archive *archive,
    softpc_snapshot_bytes_write write, void *context)
{
    lib_status status;
    unsigned i;
    if (archive == NULL || write == NULL) return LIB_STATUS_INVALID_ARGUMENT;
    for (i=0, status=LIB_STATUS_OK; i<MEDIA_SLOTS && status == LIB_STATUS_OK; ++i) {
        const media_slot *slot = &archive->slots[i];
        const media_page *page;
        status = softpc_snapshot_stream_write_u32(write, context, slot->present);
        if (status != LIB_STATUS_OK || !slot->present) continue;
        status = softpc_snapshot_stream_write_u32(write, context, slot->mode);
        if (status == LIB_STATUS_OK) status = softpc_snapshot_stream_write_u64(write, context, slot->size);
        if (status == LIB_STATUS_OK) status = write(context, slot->digest, sizeof(slot->digest));
        if (status == LIB_STATUS_OK) status = softpc_snapshot_stream_write_u32(write,
            context, (lib_u32)lib_text_length(slot->path));
        if (status == LIB_STATUS_OK) status = write(context,
            (const lib_u8 *)slot->path, lib_text_length(slot->path));
        if (status == LIB_STATUS_OK) status = softpc_snapshot_stream_write_u64(write, context, slot->page_count);
        for (page=slot->pages; page != NULL && status == LIB_STATUS_OK; page=page->next) {
            status = softpc_snapshot_stream_write_u64(write, context, page->offset);
            if (status == LIB_STATUS_OK) status = softpc_snapshot_stream_write_u32(write, context, page->count);
            if (status == LIB_STATUS_OK) status = write(context, page->bytes, page->count);
        }
    }
    return status;
}

static lib_status read_pages(media_slot *slot, softpc_snapshot_bytes_read read,
    void *context)
{
    media_page **tail = &slot->pages;
    lib_u64 i, next = 0;
    lib_status status = softpc_snapshot_stream_read_u64(read, context, &slot->page_count);
    if (status != LIB_STATUS_OK) return status;
    if (slot->page_count > (slot->size - 1) / MEDIA_BLOCK_BYTES + 1 ||
        (slot->mode != LIB_STORAGE_MEDIUM_OVERLAY && slot->page_count != 0))
        return LIB_STATUS_INVALID_ARGUMENT;
    for (i = 0; i < slot->page_count; ++i) {
        lib_u64 offset, remaining;
        lib_u32 bytes;
        media_page *page;
        status = softpc_snapshot_stream_read_u64(read, context, &offset);
        if (status != LIB_STATUS_OK) return status;
        status = softpc_snapshot_stream_read_u32(read, context, &bytes);
        if (status != LIB_STATUS_OK) return status;
        if (offset < next || offset >= slot->size || offset % MEDIA_BLOCK_BYTES != 0)
            return LIB_STATUS_INVALID_ARGUMENT;
        remaining = slot->size - offset;
        if (bytes != (remaining < MEDIA_BLOCK_BYTES ? remaining : MEDIA_BLOCK_BYTES))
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

static lib_status read_slot(media_slot *slot, unsigned index,
    softpc_snapshot_bytes_read read, void *context)
{
    lib_u32 length;
    lib_status status = softpc_snapshot_stream_read_u32(read, context, &slot->present);
    if (status != LIB_STATUS_OK || !slot->present) return status;
    if (slot->present != 1) return LIB_STATUS_INVALID_ARGUMENT;
    status = softpc_snapshot_stream_read_u32(read, context, &slot->mode);
    if (status != LIB_STATUS_OK) return status;
    status = softpc_snapshot_stream_read_u64(read, context, &slot->size);
    if (status != LIB_STATUS_OK) return status;
    if (slot->mode > LIB_STORAGE_MEDIUM_OVERLAY || slot->size < 512 ||
        slot->size > LIB_SIZE_MAX || (index < 2 && slot->size % 512 != 0))
        return LIB_STATUS_INVALID_ARGUMENT;
    status = read(context, slot->digest, sizeof(slot->digest));
    if (status != LIB_STATUS_OK) return status;
    status = softpc_snapshot_stream_read_u32(read, context, &length);
    if (status != LIB_STATUS_OK) return status;
    if (length == 0u || length >= sizeof(slot->path)) return LIB_STATUS_INVALID_ARGUMENT;
    /* The archive starts zeroed, including the byte after the path. */
    status = read(context, (lib_u8 *)slot->path, length);
    if (status != LIB_STATUS_OK) return status;
    return read_pages(slot, read, context);
}

lib_status softpc_media_archive_read(softpc_media_archive **archive,
    softpc_snapshot_bytes_read read, void *context)
{
    softpc_media_archive *result;
    unsigned i;
    if (archive == NULL || read == NULL) return LIB_STATUS_INVALID_ARGUMENT;
    result = lib_allocate_zero(1, sizeof(*result));
    if (result == NULL) return LIB_STATUS_NO_MEMORY;
    for (i = 0; i < MEDIA_SLOTS; ++i) {
        lib_status status = read_slot(&result->slots[i], i, read, context);
        if (status != LIB_STATUS_OK) {
            softpc_media_archive_dispose(&result);
            return status;
        }
    }
    softpc_media_archive_dispose(archive);
    *archive = result;
    return LIB_STATUS_OK;
}

static lib_bool media_same_path(const media_slot *slot,
    const softpc_media_view *view)
{
    return view->medium != NULL && view->path != NULL &&
        lib_text_compare(slot->path, view->path) == 0;
}

static lib_status media_apply_pages(const media_slot *slot,
    lib_storage_medium *medium)
{
    const media_page *page;
    lib_status status = LIB_STATUS_OK;
    for (page = slot->pages; page != NULL && status == LIB_STATUS_OK;
        page = page->next)
        status = lib_storage_medium_write_at(medium, (lib_size)page->offset,
            page->bytes, page->count);
    return status;
}

static lib_status media_prepare_slot(const media_slot *slot)
{
    softpc_media_view view;
    lib_storage_medium *base_opened = NULL;
    lib_storage_medium *base = NULL;
    lib_status status;
    unsigned i;

    if (!slot->present) return LIB_STATUS_OK;
    for (i = 0; i < MEDIA_SLOTS && base == NULL; ++i) {
        media_view(i, &view);
        if (media_same_path(slot, &view) &&
            view.mode != LIB_STORAGE_MEDIUM_OVERLAY)
            base = view.medium;
    }
    if (base == NULL) {
        status = lib_storage_medium_open(slot->path, LIB_STORAGE_MEDIUM_READONLY,
            &base_opened);
        if (status != LIB_STATUS_OK) return status;
        base = base_opened;
    }
    status = verify_base(slot, base);
    {
        lib_status closed = lib_storage_medium_destroy(&base_opened);
        if (status == LIB_STATUS_OK) status = closed;
    }
    return status;
}

lib_status softpc_media_archive_prepare(softpc_media_archive *archive)
{
    lib_status status = LIB_STATUS_OK;
    unsigned i;

    if (archive == NULL)
        return LIB_STATUS_INVALID_ARGUMENT;
    archive->prepared = LIB_FALSE;
    /* This product exposes only floppy A: and fixed disk C:.  Rejecting a
       populated unsupported slot avoids silently claiming to restore it. */
    if (archive->slots[1].present || archive->slots[3].present)
        return LIB_STATUS_INVALID_ARGUMENT;
    for (i = 0; i < MEDIA_SLOTS && status == LIB_STATUS_OK; ++i) {
        media_slot *slot = &archive->slots[i];
        status = media_prepare_slot(slot);
    }
    if (status != LIB_STATUS_OK) return status;
    archive->prepared = LIB_TRUE;
    return LIB_STATUS_OK;
}

static lib_status install_slot(unsigned index, const media_slot *slot,
    lib_storage_medium **medium)
{
    const char *path = *medium ? slot->path : NULL;
    lib_storage_medium_mode mode = (lib_storage_medium_mode)slot->mode;
    return index < 2 ? softpc_floppy_media_install(index, path, mode, medium) :
        softpc_hdd_media_install(index - 2, path, mode, medium);
}

lib_status softpc_media_archive_restore(softpc_media_archive *archive)
{
    unsigned i;
    lib_status status;

    if (archive == NULL || !archive->prepared) return LIB_STATUS_INVALID_STATE;
    /* Restore is the sole mutation phase.  A failure after detaching a live
       attachment deliberately leaves that slot detached: preparation is the
       no-side-effect validation boundary, not a rollback transaction. */
    archive->prepared = LIB_FALSE;
    /* Retire every old slot before opening any saved path: another slot may
       currently hold that path with exclusive direct access. */
    for (i = 0; i < MEDIA_SLOTS; ++i) {
        lib_storage_medium *replacement = NULL;
        status = install_slot(i, &archive->slots[i], &replacement);
        if (status != LIB_STATUS_OK) return status;
    }
    for (i = 0; i < MEDIA_SLOTS; ++i) {
        media_slot *slot = &archive->slots[i];
        lib_storage_medium *replacement = NULL;
        lib_storage_medium_mode mode = (lib_storage_medium_mode)slot->mode;
        if (!slot->present) continue;
        status = lib_storage_medium_open(slot->path, mode, &replacement);
        if (status == LIB_STATUS_OK) status = verify_base(slot, replacement);
        if (status == LIB_STATUS_OK) status = media_apply_pages(slot, replacement);
        if (status == LIB_STATUS_OK) status = install_slot(i, slot, &replacement);
        if (status != LIB_STATUS_OK) {
            (void)lib_storage_medium_destroy(&replacement);
            return status;
        }
    }
    return LIB_STATUS_OK;
}
