#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
#include "lib/storage/medium_interface.h"

static unsigned app_softpc_compat_test_digest_count;
static lib_status app_softpc_compat_test_counted_digest(const lib_storage_medium *medium,
    lib_storage_changed_page visit, void *context, lib_u8 out_digest[LIB_BASE_SHA256_BYTES])
{
    ++app_softpc_compat_test_digest_count;
    return lib_storage_medium_base_sha256(medium, visit, context, out_digest);
}

static int app_softpc_compat_test_allocations_before_failure = -1;
static void *app_softpc_compat_test_allocate_zero(lib_size count, lib_size bytes)
{
    if (app_softpc_compat_test_allocations_before_failure == 0) {
        app_softpc_compat_test_allocations_before_failure = -1;
        return NULL;
    }
    if (app_softpc_compat_test_allocations_before_failure > 0) --app_softpc_compat_test_allocations_before_failure;
    return lib_allocate_zero(count, bytes);
}
#define lib_storage_medium_base_sha256 app_softpc_compat_test_counted_digest
#define lib_allocate_zero app_softpc_compat_test_allocate_zero
/* Test the private archive and real Storage without a CPU or media emulator. */
#include "compat/media_snapshot.c"
#undef lib_allocate_zero
#undef lib_storage_medium_base_sha256
#include <assert.h>
#include <stdio.h>

static app_softpc_compat_media_view app_softpc_compat_test_views[4];
static char app_softpc_compat_test_view_paths[4][APP_SOFTPC_COMPAT_MEDIA_ARCHIVE_PATH_MAX];
static unsigned app_softpc_compat_test_detach_count[4], app_softpc_compat_test_install_count[4];

void app_softpc_compat_floppy_media_view(unsigned slot, app_softpc_compat_media_view *view)
{ *view = app_softpc_compat_test_views[slot]; }
void app_softpc_compat_hdd_media_view(unsigned slot, app_softpc_compat_media_view *view)
{ *view = app_softpc_compat_test_views[slot+2]; }

static lib_status app_softpc_compat_test_replace(unsigned slot, const char *path,
    lib_storage_medium_mode mode, lib_storage_medium **replacement)
{
    lib_storage_medium *retired = NULL;
    lib_status status;
    if (path == NULL) {
        if (*replacement != NULL) return LIB_STATUS_INVALID_ARGUMENT;
        ++app_softpc_compat_test_detach_count[slot];
        return lib_storage_medium_destroy(&app_softpc_compat_test_views[slot].medium);
    }
    if (*replacement == NULL)
        return app_softpc_compat_test_views[slot].medium != NULL && app_softpc_compat_test_views[slot].mode == mode &&
            lib_text_compare(app_softpc_compat_test_views[slot].path, path) == 0 ? LIB_STATUS_OK :
            LIB_STATUS_INVALID_ARGUMENT;
    assert(app_softpc_compat_test_views[slot].medium == NULL);
    ++app_softpc_compat_test_install_count[slot];
    status = lib_storage_medium_replace(&app_softpc_compat_test_views[slot].medium, *replacement, &retired);
    if (status != LIB_STATUS_OK) return status;
    *replacement = NULL;
    status = lib_storage_medium_destroy(&retired);
    if (status != LIB_STATUS_OK) return status;
    app_softpc_compat_test_views[slot].mode = mode;
    lib_memory_copy(app_softpc_compat_test_view_paths[slot], path, lib_text_length(path) + 1u);
    app_softpc_compat_test_views[slot].path = app_softpc_compat_test_view_paths[slot];
    return LIB_STATUS_OK;
}
lib_status app_softpc_compat_floppy_media_install(unsigned slot,
    const char *path, lib_storage_medium_mode mode,
    lib_storage_medium **replacement)
{
    return app_softpc_compat_test_replace(slot, path, mode, replacement);
}
lib_status app_softpc_compat_hdd_media_install(unsigned slot, const char *path,
    lib_storage_medium_mode mode, lib_storage_medium **replacement)
{ return app_softpc_compat_test_replace(slot+2, path, mode, replacement); }

typedef struct app_softpc_compat_test_bytes_stream {
    lib_u8 bytes[32768];
    lib_size count, position;
} app_softpc_compat_test_bytes_stream;

static lib_status app_softpc_compat_test_write_bytes(void *context, const lib_u8 *bytes, lib_size count)
{
    app_softpc_compat_test_bytes_stream *s = context;
    if (count > sizeof(s->bytes)-s->count) return LIB_STATUS_LIMIT_EXCEEDED;
    lib_memory_copy(s->bytes+s->count, bytes, count); s->count += count;
    return LIB_STATUS_OK;
}
static lib_status app_softpc_compat_test_read_bytes(void *context, lib_u8 *bytes, lib_size count)
{
    app_softpc_compat_test_bytes_stream *s = context;
    if (count > s->count-s->position) return LIB_STATUS_IO_ERROR;
    lib_memory_copy(bytes, s->bytes+s->position, count); s->position += count;
    return LIB_STATUS_OK;
}

static void app_softpc_compat_test_attach(unsigned slot, const char *path, lib_storage_medium_mode mode)
{
    assert(lib_storage_medium_destroy(&app_softpc_compat_test_views[slot].medium) == LIB_STATUS_OK);
    app_softpc_compat_test_views[slot] = (app_softpc_compat_media_view){NULL,NULL,mode};
    lib_memory_copy(app_softpc_compat_test_view_paths[slot], path, lib_text_length(path) + 1u);
    app_softpc_compat_test_views[slot].path = app_softpc_compat_test_view_paths[slot];
    assert(lib_storage_medium_open(path, mode, &app_softpc_compat_test_views[slot].medium) == LIB_STATUS_OK);
}

static void app_softpc_compat_test_check_base_tail(const char *path)
{
    lib_storage_medium *medium = NULL;
    app_softpc_compat_media_slot slot = {0};
    lib_base_sha256 *hash;
    assert(lib_base_sha256_create(&hash) == LIB_STATUS_OK);
    lib_u8 bytes[512];
    FILE *file = fopen(path, "wb");
    assert(file != NULL);
    for (unsigned i = 0; i < 129u; ++i) {
        lib_memory_set(bytes, i, sizeof(bytes));
        assert(fwrite(bytes, 1, sizeof(bytes), file) == sizeof(bytes));
        assert(lib_base_sha256_update(hash, bytes, sizeof(bytes)) == LIB_STATUS_OK);
    }
    assert(fclose(file) == 0);
    slot.size = 129u * sizeof(bytes);
    assert(lib_base_sha256_finish(hash, slot.digest) == LIB_STATUS_OK);
    assert(lib_storage_medium_open(path, LIB_STORAGE_MEDIUM_READONLY, &medium) == LIB_STATUS_OK);
    assert(app_softpc_compat_verify_base(&slot, medium) == LIB_STATUS_OK);
    assert(lib_storage_medium_destroy(&medium) == LIB_STATUS_OK);
    {
        app_softpc_compat_media_archive *archive = NULL;
        app_softpc_compat_test_attach(0, path, LIB_STORAGE_MEDIUM_OVERLAY);
        assert(lib_storage_medium_fill_at(app_softpc_compat_test_views[0].medium, 0, 1, 0xee) == LIB_STATUS_OK);
        assert(lib_storage_medium_fill_at(app_softpc_compat_test_views[0].medium, 65535, 2, 0xff) == LIB_STATUS_OK);
        /* Allocated but unchanged overlay pages must not enter the archive. */
        assert(lib_storage_medium_fill_at(app_softpc_compat_test_views[0].medium, 4096, 1, 8) == LIB_STATUS_OK);
        assert(app_softpc_compat_media_archive_capture(&archive) == LIB_STATUS_OK);
        const app_softpc_compat_media_page *page = archive->slots[0].pages;
        assert(archive->slots[0].page_count == 3);
        assert(page->offset == 0 && page->count == 4096 && page->bytes[0] == 0xee);
        page = page->next;
        assert(page->offset == 61440 && page->count == 4096 && page->bytes[4095] == 0xff);
        page = page->next;
        assert(page->offset == 65536 && page->count == 512 && page->bytes[0] == 0xff);
        assert(page->next == NULL);
        app_softpc_compat_media_archive *previous = archive;
        app_softpc_compat_test_allocations_before_failure = 2; /* Archive plus first changed page. */
        assert(app_softpc_compat_media_archive_capture(&archive) == LIB_STATUS_NO_MEMORY);
        app_softpc_compat_test_allocations_before_failure = -1;
        assert(archive == previous);
        app_softpc_compat_media_archive_dispose(&archive);
        assert(lib_storage_medium_destroy(&app_softpc_compat_test_views[0].medium) == LIB_STATUS_OK);
    }
    /* A change beyond the first 64 KiB must still invalidate the base. */
    file = fopen(path, "r+b"); assert(file != NULL);
    assert(fseek(file, (long)slot.size - 1, SEEK_SET) == 0);
    assert(fputc(0xff, file) == 0xff && fclose(file) == 0);
    assert(lib_storage_medium_open(path, LIB_STORAGE_MEDIUM_READONLY, &medium) == LIB_STATUS_OK);
    assert(app_softpc_compat_verify_base(&slot, medium) == LIB_STATUS_INVALID_ARGUMENT);
    assert(lib_storage_medium_destroy(&medium) == LIB_STATUS_OK);
}

static void app_softpc_compat_test_check_mode_pairs(const char *path, const char *second_path)
{
    app_softpc_compat_media_archive *saved = NULL;
    unsigned slot;
    /* Each saved mode overrides every current mode, for both drive kinds.
       Same-path restore must detach/install once, not retain an old handle. */
    for (unsigned saved_mode=0;saved_mode<=LIB_STORAGE_MEDIUM_OVERLAY;++saved_mode) {
        for (unsigned live_mode=0;live_mode<=LIB_STORAGE_MEDIUM_OVERLAY;++live_mode) {
            app_softpc_compat_test_attach(0,path,(lib_storage_medium_mode)saved_mode);
            app_softpc_compat_test_attach(2,second_path,(lib_storage_medium_mode)saved_mode);
            assert(app_softpc_compat_media_archive_capture(&saved)==LIB_STATUS_OK);
            app_softpc_compat_test_attach(0,path,(lib_storage_medium_mode)live_mode);
            app_softpc_compat_test_attach(2,second_path,(lib_storage_medium_mode)live_mode);
            lib_memory_set(app_softpc_compat_test_detach_count,0,sizeof(app_softpc_compat_test_detach_count));
            lib_memory_set(app_softpc_compat_test_install_count,0,sizeof(app_softpc_compat_test_install_count));
            app_softpc_compat_test_digest_count = 0;
            assert(app_softpc_compat_media_archive_prepare(saved)==LIB_STATUS_OK);
            assert(app_softpc_compat_test_detach_count[0]==0 && app_softpc_compat_test_detach_count[2]==0);
            assert(app_softpc_compat_media_archive_restore(saved)==LIB_STATUS_OK);
            assert(app_softpc_compat_test_digest_count == ((saved_mode == LIB_STORAGE_MEDIUM_DIRECT ||
                live_mode == LIB_STORAGE_MEDIUM_DIRECT) ? 4u : 2u));
            assert(app_softpc_compat_media_archive_restore(saved)==LIB_STATUS_INVALID_STATE);
            for (slot=0;slot<4;slot+=2) {
                assert(app_softpc_compat_test_detach_count[slot]==1 && app_softpc_compat_test_install_count[slot]==1);
                assert(app_softpc_compat_test_views[slot].mode==(lib_storage_medium_mode)saved_mode);
            }
            app_softpc_compat_media_archive_dispose(&saved);
        }
    }
}

static void app_softpc_compat_test_check_slot_size(unsigned index, lib_u64 size, lib_status expected)
{
    /* Stop after the size. Only a valid geometry may try to read the digest. */
    app_softpc_compat_test_bytes_stream stream = {0};
    app_softpc_compat_media_slot slot = {0};
    lib_u32 header[] = {1u, LIB_STORAGE_MEDIUM_READONLY};
    assert(app_softpc_compat_test_write_bytes(&stream, (const lib_u8 *)header, sizeof(header)) == LIB_STATUS_OK);
    assert(app_softpc_compat_test_write_bytes(&stream, (const lib_u8 *)&size, sizeof(size)) == LIB_STATUS_OK);
    assert(app_softpc_compat_read_slot(&slot, index, app_softpc_compat_test_read_bytes, &stream) == expected);
}

int main(void)
{
    const char *path = "media-snapshot-base.img";
    const char *second_path = "media-snapshot-second-base.img";
    const char *third_path = "media-snapshot-third-base.img";
    app_softpc_compat_media_archive *saved=NULL, *decoded=NULL;
    app_softpc_compat_test_bytes_stream stream={0};
    lib_u8 base[8704]={0}, data[8704];
    FILE *file;
    unsigned slot;
    app_softpc_compat_test_check_slot_size(0, 0x7ffffe00u, LIB_STATUS_IO_ERROR);
    app_softpc_compat_test_check_slot_size(0, 0x80000000u, LIB_STATUS_INVALID_ARGUMENT);
    app_softpc_compat_test_check_slot_size(2, 0x80000000u, LIB_STATUS_IO_ERROR);
    app_softpc_compat_test_check_slot_size(2, 0x80000001u, LIB_STATUS_INVALID_ARGUMENT);
    app_softpc_compat_test_check_slot_size(2, (lib_u64)1u << 32, LIB_STATUS_INVALID_ARGUMENT);
    app_softpc_compat_test_check_base_tail(path);
    const char *paths[] = {path, second_path, third_path};
    for (unsigned i = 0; i < sizeof(paths) / sizeof(paths[0]); ++i) {
        file = fopen(paths[i], "wb");
        assert(file != NULL);
        assert(fwrite(base, 1, sizeof(base), file) == sizeof(base));
        assert(fclose(file) == 0);
    }
    app_softpc_compat_test_attach(0,path,LIB_STORAGE_MEDIUM_OVERLAY);
    app_softpc_compat_test_attach(2,path,LIB_STORAGE_MEDIUM_OVERLAY);
    for(slot=0;slot<4;slot+=2) {
        assert(lib_storage_medium_fill_at(app_softpc_compat_test_views[slot].medium,4090,12,0x41+slot)==LIB_STATUS_OK);
        assert(lib_storage_medium_fill_at(app_softpc_compat_test_views[slot].medium,8192,512,0x51+slot)==LIB_STATUS_OK);
    }
    assert(app_softpc_compat_media_archive_capture(&saved)==LIB_STATUS_OK);
    assert(saved->slots[0].page_count==3 && saved->slots[2].page_count==3);
    assert(saved->slots[0].pages->next->next->count==512);
    assert(app_softpc_compat_media_archive_write(saved,app_softpc_compat_test_write_bytes,&stream)==LIB_STATUS_OK);
    { /* SCPW media payload for two overlays with three pages each. */
        static const lib_u8 expected[32]={
            0x60,0x15,0x7e,0x09,0x5c,0xda,0x68,0x45,0xb8,0x5e,0x97,0x7a,0x48,0x64,0x2a,0x4e,
            0x0e,0xe3,0x0a,0x4f,0xcb,0x3f,0x92,0x8f,0x12,0x7c,0x77,0xbc,0xdd,0xed,0x34,0xbe
        };
        lib_base_sha256 *hash;
        assert(lib_base_sha256_create(&hash) == LIB_STATUS_OK);
        lib_u8 digest[32];
        assert(stream.count==17654u);
        assert(lib_base_sha256_update(hash,stream.bytes,stream.count) == LIB_STATUS_OK);
        assert(lib_base_sha256_finish(hash,digest) == LIB_STATUS_OK);
        assert(lib_memory_compare(digest,expected,sizeof(digest))==0);
    }
    assert(app_softpc_compat_media_archive_read(&decoded,app_softpc_compat_test_read_bytes,&stream)==LIB_STATUS_OK);
    assert(stream.position==stream.count);
    assert(app_softpc_compat_media_archive_prepare(decoded) == LIB_STATUS_OK);
    /* A later write must not survive replacement, including an old dirty page. */
    assert(lib_storage_medium_fill_at(app_softpc_compat_test_views[0].medium,1024,512,0xee)==LIB_STATUS_OK);
    assert(app_softpc_compat_media_archive_restore(decoded)==LIB_STATUS_OK);
    for(slot=0;slot<4;slot+=2) {
        lib_memory_set(base,0,sizeof(base)); lib_memory_set(base+4090,0x41+slot,12);
        lib_memory_set(base+8192,0x51+slot,512);
        assert(lib_storage_medium_read_at(app_softpc_compat_test_views[slot].medium,0,sizeof(data),data)==LIB_STATUS_OK);
        assert(lib_memory_compare(base,data,sizeof(base))==0);
    }
    app_softpc_compat_media_archive_dispose(&decoded);
    /* Every truncation in the media payload fails without exposing partial state. */
    {
        lib_size full=stream.count;
        for(lib_size n=0;n<full;++n) {
            stream.count=n; stream.position=0;
            assert(app_softpc_compat_media_archive_read(&decoded,app_softpc_compat_test_read_bytes,&stream)!=LIB_STATUS_OK);
            assert(decoded==NULL);
        }
        stream.count=full;
    }
    /* Slot 0's first page follows its fixed fields, copied path and count. */
    {
        lib_size first = 4u + 4u + 8u + 32u + 4u + lib_text_length(path) + 8u;
        stream.bytes[first]=1; stream.position=0;
        assert(app_softpc_compat_media_archive_read(&decoded,app_softpc_compat_test_read_bytes,&stream)!=LIB_STATUS_OK);
        stream.bytes[first]=0;
        {
            lib_size second=first+12u+4096u;
            lib_u8 old=stream.bytes[second+1u];
            stream.bytes[second+1u]=0; stream.position=0;
            assert(app_softpc_compat_media_archive_read(&decoded,app_softpc_compat_test_read_bytes,&stream)!=LIB_STATUS_OK);
            stream.bytes[second+1u]=old;
        }
    }
    app_softpc_compat_media_archive_dispose(&saved);
    for(slot=0;slot<4;slot+=2) assert(lib_storage_medium_destroy(&app_softpc_compat_test_views[slot].medium)==LIB_STATUS_OK);
    file=fopen(path,"rb"); assert(file!=NULL);
    assert(fread(data,1,sizeof(data),file)==sizeof(data)); assert(fclose(file)==0);
    lib_memory_set(base,0,sizeof(base)); assert(lib_memory_compare(base,data,sizeof(base))==0);

    /* Empty overlay, readonly, and exclusive direct sources use the same codec. */
    for(unsigned mode=0;mode<=LIB_STORAGE_MEDIUM_OVERLAY;++mode) {
        app_softpc_compat_test_attach(0,path,(lib_storage_medium_mode)mode);
        assert(app_softpc_compat_media_archive_capture(&saved)==LIB_STATUS_OK);
        assert(saved->slots[0].page_count==0);
        assert(app_softpc_compat_media_archive_prepare(saved)==LIB_STATUS_OK);
        assert(app_softpc_compat_media_archive_restore(saved)==LIB_STATUS_OK);
        assert(lib_storage_medium_destroy(&app_softpc_compat_test_views[0].medium)==LIB_STATUS_OK);
        /* The saved external base must not silently change after capture. */
        file=fopen(path,"r+b"); assert(file!=NULL);
        assert(fputc(0x77,file)==0x77); assert(fclose(file)==0);
        assert(app_softpc_compat_media_archive_prepare(saved)!=LIB_STATUS_OK);
        file=fopen(path,"r+b"); assert(file!=NULL);
        assert(fputc(0,file)==0); assert(fclose(file)==0);
        app_softpc_compat_media_archive_dispose(&saved);
    }
    app_softpc_compat_test_check_mode_pairs(path, second_path);
    /* Swapped live direct paths must both close before either saved path opens. */
    assert(lib_storage_medium_destroy(&app_softpc_compat_test_views[0].medium)==LIB_STATUS_OK);
    assert(lib_storage_medium_destroy(&app_softpc_compat_test_views[2].medium)==LIB_STATUS_OK);
    app_softpc_compat_test_attach(0,path,LIB_STORAGE_MEDIUM_DIRECT);
    app_softpc_compat_test_attach(2,second_path,LIB_STORAGE_MEDIUM_DIRECT);
    assert(app_softpc_compat_media_archive_capture(&saved)==LIB_STATUS_OK);
    assert(lib_storage_medium_destroy(&app_softpc_compat_test_views[0].medium)==LIB_STATUS_OK);
    assert(lib_storage_medium_destroy(&app_softpc_compat_test_views[2].medium)==LIB_STATUS_OK);
    app_softpc_compat_test_attach(0,second_path,LIB_STORAGE_MEDIUM_DIRECT);
    app_softpc_compat_test_attach(2,path,LIB_STORAGE_MEDIUM_DIRECT);
    assert(app_softpc_compat_media_archive_prepare(saved)==LIB_STATUS_OK);
    assert(app_softpc_compat_media_archive_restore(saved)==LIB_STATUS_OK);
    assert(lib_text_compare(app_softpc_compat_test_views[0].path,path)==0 && lib_text_compare(app_softpc_compat_test_views[2].path,second_path)==0);
    app_softpc_compat_media_archive_dispose(&saved);

    /* A fresh exclusive target is retained until installation. */
    app_softpc_compat_test_attach(0,path,LIB_STORAGE_MEDIUM_DIRECT);
    assert(app_softpc_compat_media_archive_capture(&saved)==LIB_STATUS_OK);
    assert(lib_storage_medium_destroy(&app_softpc_compat_test_views[0].medium)==LIB_STATUS_OK);
    app_softpc_compat_test_views[0].path=NULL;
    /* Identical live content at another path cannot replace a missing saved
       source; failed validation must not detach the existing HDD. */
    {
        char first = saved->slots[0].path[0];
        unsigned detached = app_softpc_compat_test_detach_count[2];
        saved->slots[0].path[0] = '!';
        assert(app_softpc_compat_media_archive_prepare(saved)!=LIB_STATUS_OK);
        saved->slots[0].path[0] = first;
        ++saved->slots[0].size;
        assert(app_softpc_compat_media_archive_prepare(saved)!=LIB_STATUS_OK);
        --saved->slots[0].size;
        saved->slots[2].digest[0] ^= 1;
        assert(app_softpc_compat_media_archive_prepare(saved)!=LIB_STATUS_OK);
        assert(saved->slots[0].medium==NULL);
        saved->slots[2].digest[0] ^= 1;
        assert(app_softpc_compat_test_detach_count[2]==detached);
    }
    assert(app_softpc_compat_media_archive_prepare(saved)==LIB_STATUS_OK);
    assert(saved->slots[0].medium!=NULL);
    assert(app_softpc_compat_media_archive_prepare(saved)==LIB_STATUS_OK);
    assert(app_softpc_compat_media_archive_restore(saved)==LIB_STATUS_OK);
    assert(app_softpc_compat_test_views[0].mode==LIB_STORAGE_MEDIUM_DIRECT);
    app_softpc_compat_media_archive_dispose(&saved);

    /* A readonly snapshot replaces a live overlay and discards its later dirt. */
    app_softpc_compat_test_attach(2,second_path,LIB_STORAGE_MEDIUM_READONLY);
    assert(app_softpc_compat_media_archive_capture(&saved)==LIB_STATUS_OK);
    app_softpc_compat_test_attach(2,second_path,LIB_STORAGE_MEDIUM_OVERLAY);
    assert(lib_storage_medium_fill_at(app_softpc_compat_test_views[2].medium,1024,1,0x99)==LIB_STATUS_OK);
    assert(app_softpc_compat_media_archive_prepare(saved)==LIB_STATUS_OK);
    assert(app_softpc_compat_media_archive_restore(saved)==LIB_STATUS_OK);
    assert(lib_storage_medium_read_at(app_softpc_compat_test_views[2].medium,1024,1,data)==LIB_STATUS_OK);
    assert(data[0]==0u);
    app_softpc_compat_media_archive_dispose(&saved);

    /* Once restore begins, it owns the destructive handoff. A vanished
       replacement is reported and the prior attachment is not resurrected. */
    app_softpc_compat_test_attach(2,third_path,LIB_STORAGE_MEDIUM_READONLY);
    assert(app_softpc_compat_media_archive_capture(&saved)==LIB_STATUS_OK);
    app_softpc_compat_test_attach(2,third_path,LIB_STORAGE_MEDIUM_DIRECT);
    assert(app_softpc_compat_media_archive_prepare(saved)==LIB_STATUS_OK);
    assert(lib_storage_medium_destroy(&app_softpc_compat_test_views[2].medium)==LIB_STATUS_OK);
    assert(remove(third_path)==0);
    assert(app_softpc_compat_media_archive_restore(saved)!=LIB_STATUS_OK);
    assert(app_softpc_compat_test_views[2].medium==NULL);
    file=fopen(third_path,"wb"); assert(file!=NULL);
    assert(fwrite(base,1,sizeof(base),file)==sizeof(base)); assert(fclose(file)==0);
    app_softpc_compat_media_archive_dispose(&saved);

    /* Saved overlay pages remain overlay data and do not modify the base. */
    app_softpc_compat_test_attach(2,second_path,LIB_STORAGE_MEDIUM_OVERLAY);
    assert(lib_storage_medium_fill_at(app_softpc_compat_test_views[2].medium,4096,512,0x9c)==LIB_STATUS_OK);
    assert(app_softpc_compat_media_archive_capture(&saved)==LIB_STATUS_OK);
    assert(app_softpc_compat_media_archive_prepare(saved)==LIB_STATUS_OK);
    assert(app_softpc_compat_media_archive_restore(saved)==LIB_STATUS_OK);
    assert(lib_text_compare(app_softpc_compat_test_views[2].path,second_path)==0 &&
        app_softpc_compat_test_views[2].mode==LIB_STORAGE_MEDIUM_OVERLAY);
    assert(lib_storage_medium_read_at(app_softpc_compat_test_views[2].medium,4096,512,data)==LIB_STATUS_OK);
    lib_memory_set(base,0x9c,512); assert(lib_memory_compare(base,data,512)==0);
    app_softpc_compat_media_archive_dispose(&saved);
    assert(lib_storage_medium_destroy(&app_softpc_compat_test_views[0].medium)==LIB_STATUS_OK);
    assert(lib_storage_medium_destroy(&app_softpc_compat_test_views[2].medium)==LIB_STATUS_OK);
    file=fopen(second_path,"rb"); assert(file!=NULL);
    assert(fseek(file,4096,SEEK_SET)==0);
    assert(fgetc(file)==0); assert(fclose(file)==0);
    /* Absent saved slots detach subsequently mounted media. */
    assert(app_softpc_compat_media_archive_capture(&saved)==LIB_STATUS_OK);
    app_softpc_compat_test_attach(0,path,LIB_STORAGE_MEDIUM_READONLY);
    app_softpc_compat_test_attach(2,second_path,LIB_STORAGE_MEDIUM_READONLY);
    assert(app_softpc_compat_media_archive_prepare(saved)==LIB_STATUS_OK);
    assert(app_softpc_compat_media_archive_restore(saved)==LIB_STATUS_OK);
    assert(app_softpc_compat_test_views[0].medium==NULL && app_softpc_compat_test_views[2].medium==NULL);
    app_softpc_compat_media_archive_dispose(&saved);
    assert(remove(path)==0);
    assert(remove(second_path)==0);
    assert(remove(third_path)==0);
    puts("media archive: overlay replacement, modes, SHA-256 and malformed streams passed");
    return 0;
}
