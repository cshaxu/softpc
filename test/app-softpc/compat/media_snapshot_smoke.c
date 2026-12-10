#include "lib/types/types_interface.h"
static int allocations_before_failure = -1;
static void *allocate_zero(lib_size count, lib_size bytes)
{
    if (allocations_before_failure == 0) {
        allocations_before_failure = -1;
        return NULL;
    }
    if (allocations_before_failure > 0) --allocations_before_failure;
    return lib_allocate_zero(count, bytes);
}
#define lib_allocate_zero allocate_zero
/* Test the private archive and real Storage without a CPU or media emulator. */
#include "compat/media_snapshot.c"
#undef lib_allocate_zero
#include <assert.h>
#include <stdio.h>

static softpc_media_view views[4];
static char view_paths[4][SOFTPC_MEDIA_ARCHIVE_PATH_MAX];
static unsigned detach_count[4], install_count[4];

void softpc_floppy_media_view(unsigned slot, softpc_media_view *view)
{ *view = views[slot]; }
void softpc_hdd_media_view(unsigned slot, softpc_media_view *view)
{ *view = views[slot+2]; }

static lib_status replace(unsigned slot, const char *path,
    lib_storage_medium_mode mode, lib_storage_medium **replacement)
{
    lib_storage_medium *retired = NULL;
    lib_status status;
    if (path == NULL) {
        if (*replacement != NULL) return LIB_STATUS_INVALID_ARGUMENT;
        ++detach_count[slot];
        return lib_storage_medium_destroy(&views[slot].medium);
    }
    if (*replacement == NULL)
        return views[slot].medium != NULL && views[slot].mode == mode &&
            lib_text_compare(views[slot].path, path) == 0 ? LIB_STATUS_OK :
            LIB_STATUS_INVALID_ARGUMENT;
    assert(views[slot].medium == NULL);
    ++install_count[slot];
    status = lib_storage_medium_replace(&views[slot].medium, *replacement, &retired);
    if (status != LIB_STATUS_OK) return status;
    *replacement = NULL;
    status = lib_storage_medium_destroy(&retired);
    if (status != LIB_STATUS_OK) return status;
    views[slot].mode = mode;
    lib_memory_copy(view_paths[slot], path, lib_text_length(path) + 1u);
    views[slot].path = view_paths[slot];
    return LIB_STATUS_OK;
}
lib_status softpc_floppy_media_restore(unsigned slot,
    const char *path, lib_storage_medium_mode mode,
    lib_storage_medium **replacement, lib_u32 cylinder)
{
    views[slot].cylinder = cylinder;
    return replace(slot, path, mode, replacement);
}
lib_status softpc_hdd_media_restore(unsigned slot, const char *path,
    lib_storage_medium_mode mode, lib_storage_medium **replacement)
{ return replace(slot+2, path, mode, replacement); }

typedef struct bytes_stream {
    lib_u8 bytes[32768];
    lib_size count, position;
} bytes_stream;

static lib_status write_bytes(void *context, const lib_u8 *bytes, lib_size count)
{
    bytes_stream *s = context;
    if (count > sizeof(s->bytes)-s->count) return LIB_STATUS_LIMIT_EXCEEDED;
    lib_memory_copy(s->bytes+s->count, bytes, count); s->count += count;
    return LIB_STATUS_OK;
}
static lib_status read_bytes(void *context, lib_u8 *bytes, lib_size count)
{
    bytes_stream *s = context;
    if (count > s->count-s->position) return LIB_STATUS_IO_ERROR;
    lib_memory_copy(bytes, s->bytes+s->position, count); s->position += count;
    return LIB_STATUS_OK;
}

static void attach(unsigned slot, const char *path, lib_storage_medium_mode mode)
{
    assert(lib_storage_medium_destroy(&views[slot].medium) == LIB_STATUS_OK);
    views[slot] = (softpc_media_view){NULL,NULL,mode,0};
    lib_memory_copy(view_paths[slot], path, lib_text_length(path) + 1u);
    views[slot].path = view_paths[slot];
    assert(lib_storage_medium_open(path, mode, &views[slot].medium) == LIB_STATUS_OK);
}

static void check_sha256(void)
{
    static const lib_u8 expected[32] = {
        0xba,0x78,0x16,0xbf,0x8f,0x01,0xcf,0xea,0x41,0x41,0x40,0xde,0x5d,0xae,0x22,0x23,
        0xb0,0x03,0x61,0xa3,0x96,0x17,0x7a,0x9c,0xb4,0x10,0xff,0x61,0xf2,0x00,0x15,0xad
    };
    static const lib_u8 long_expected[32] = {
        0xcd,0xc7,0x6e,0x5c,0x99,0x14,0xfb,0x92,0x81,0xa1,0xc7,0xe2,0x84,0xd7,0x3e,0x67,
        0xf1,0x80,0x9a,0x48,0xa4,0x97,0x20,0x0e,0x04,0x6d,0x39,0xcc,0xc7,0x11,0x2c,0xd0
    };
    media_hash h = hash_begin();
    lib_u8 digest[32], a[1000];
    hash_add(&h,(const lib_u8 *)"a",1);
    hash_add(&h,(const lib_u8 *)"bc",2);
    hash_end(&h,digest);
    assert(lib_memory_compare(digest,expected,32)==0);
    h=hash_begin(); lib_memory_set(a,'a',sizeof(a));
    for (unsigned i=0;i<1000;++i) hash_add(&h,a,sizeof(a));
    hash_end(&h,digest);
    assert(lib_memory_compare(digest,long_expected,32)==0);
}

static void check_base_tail(const char *path)
{
    lib_storage_medium *medium = NULL;
    media_slot slot = {0};
    media_hash hash = hash_begin();
    lib_u8 bytes[512];
    FILE *file = fopen(path, "wb");
    assert(file != NULL);
    for (unsigned i = 0; i < 129u; ++i) {
        lib_memory_set(bytes, i, sizeof(bytes));
        assert(fwrite(bytes, 1, sizeof(bytes), file) == sizeof(bytes));
        hash_add(&hash, bytes, sizeof(bytes));
    }
    assert(fclose(file) == 0);
    slot.size = 129u * sizeof(bytes);
    hash_end(&hash, slot.digest);
    assert(lib_storage_medium_open(path, LIB_STORAGE_MEDIUM_READONLY, &medium) == LIB_STATUS_OK);
    assert(verify_base(&slot, medium) == LIB_STATUS_OK);
    assert(lib_storage_medium_destroy(&medium) == LIB_STATUS_OK);
    {
        softpc_media_archive *archive = NULL;
        attach(0, path, LIB_STORAGE_MEDIUM_OVERLAY);
        assert(lib_storage_medium_fill_at(views[0].medium, 0, 1, 0xee) == LIB_STATUS_OK);
        assert(lib_storage_medium_fill_at(views[0].medium, 65535, 2, 0xff) == LIB_STATUS_OK);
        /* Allocated but unchanged overlay pages must not enter the archive. */
        assert(lib_storage_medium_fill_at(views[0].medium, 4096, 1, 8) == LIB_STATUS_OK);
        assert(softpc_media_archive_capture(&archive) == LIB_STATUS_OK);
        const media_page *page = archive->slots[0].pages;
        assert(archive->slots[0].page_count == 3);
        assert(page->offset == 0 && page->count == 4096 && page->bytes[0] == 0xee);
        page = page->next;
        assert(page->offset == 61440 && page->count == 4096 && page->bytes[4095] == 0xff);
        page = page->next;
        assert(page->offset == 65536 && page->count == 512 && page->bytes[0] == 0xff);
        assert(page->next == NULL);
        softpc_media_archive *previous = archive;
        allocations_before_failure = 2; /* Archive plus first changed page. */
        assert(softpc_media_archive_capture(&archive) == LIB_STATUS_NO_MEMORY);
        allocations_before_failure = -1;
        assert(archive == previous);
        softpc_media_archive_dispose(&archive);
        assert(lib_storage_medium_destroy(&views[0].medium) == LIB_STATUS_OK);
    }
    /* A change beyond the first 64 KiB must still invalidate the base. */
    file = fopen(path, "r+b"); assert(file != NULL);
    assert(fseek(file, (long)slot.size - 1, SEEK_SET) == 0);
    assert(fputc(0xff, file) == 0xff && fclose(file) == 0);
    assert(lib_storage_medium_open(path, LIB_STORAGE_MEDIUM_READONLY, &medium) == LIB_STATUS_OK);
    assert(verify_base(&slot, medium) == LIB_STATUS_INVALID_ARGUMENT);
    assert(lib_storage_medium_destroy(&medium) == LIB_STATUS_OK);
}

int main(void)
{
    const char *path = "media-snapshot-base.img";
    const char *second_path = "media-snapshot-second-base.img";
    const char *third_path = "media-snapshot-third-base.img";
    softpc_media_archive *saved=NULL, *decoded=NULL;
    bytes_stream stream={0};
    lib_u8 base[8704]={0}, data[8704];
    FILE *file;
    unsigned slot;
    check_sha256();
    check_base_tail(path);
    file=fopen(path,"wb"); assert(file!=NULL);
    assert(fwrite(base,1,sizeof(base),file)==sizeof(base)); assert(fclose(file)==0);
    file=fopen(second_path,"wb"); assert(file!=NULL);
    assert(fwrite(base,1,sizeof(base),file)==sizeof(base)); assert(fclose(file)==0);
    file=fopen(third_path,"wb"); assert(file!=NULL);
    assert(fwrite(base,1,sizeof(base),file)==sizeof(base)); assert(fclose(file)==0);
    attach(0,path,LIB_STORAGE_MEDIUM_OVERLAY);
    attach(2,path,LIB_STORAGE_MEDIUM_OVERLAY);
    views[0].cylinder=37;
    for(slot=0;slot<4;slot+=2) {
        assert(lib_storage_medium_fill_at(views[slot].medium,4090,12,0x41+slot)==LIB_STATUS_OK);
        assert(lib_storage_medium_fill_at(views[slot].medium,8192,512,0x51+slot)==LIB_STATUS_OK);
    }
    assert(softpc_media_archive_capture(&saved)==LIB_STATUS_OK);
    assert(saved->slots[0].page_count==3 && saved->slots[2].page_count==3);
    assert(saved->slots[0].pages->next->next->count==512);
    assert(softpc_media_archive_write(saved,write_bytes,&stream)==LIB_STATUS_OK);
    { /* Golden media payload from the pre-index linked-list implementation. */
        static const lib_u8 expected[32]={
            0x93,0xd1,0x5a,0x71,0x7c,0x8a,0xb7,0xf3,0xf7,0x8d,0xb3,0x1f,0x6d,0x66,0x65,0x09,
            0xa0,0x84,0x5f,0x2e,0x21,0x10,0xc8,0xef,0x07,0xd0,0xd0,0xa1,0x5d,0xf5,0x11,0xf4
        };
        media_hash hash=hash_begin();
        lib_u8 digest[32];
        assert(stream.count==17662u);
        hash_add(&hash,stream.bytes,stream.count); hash_end(&hash,digest);
        assert(lib_memory_compare(digest,expected,sizeof(digest))==0);
    }
    assert(softpc_media_archive_read(&decoded,read_bytes,&stream)==LIB_STATUS_OK);
    assert(stream.position==stream.count);
    assert(softpc_media_archive_prepare(decoded) == LIB_STATUS_OK);
    /* A later write must not survive replacement, including an old dirty page. */
    assert(lib_storage_medium_fill_at(views[0].medium,1024,512,0xee)==LIB_STATUS_OK);
    views[0].cylinder=0;
    assert(softpc_media_archive_restore(decoded)==LIB_STATUS_OK);
    assert(views[0].cylinder==37);
    for(slot=0;slot<4;slot+=2) {
        lib_memory_set(base,0,sizeof(base)); lib_memory_set(base+4090,0x41+slot,12);
        lib_memory_set(base+8192,0x51+slot,512);
        assert(lib_storage_medium_read_at(views[slot].medium,0,data,sizeof(data))==LIB_STATUS_OK);
        assert(lib_memory_compare(base,data,sizeof(base))==0);
    }
    softpc_media_archive_dispose(&decoded);
    /* Every truncation in the media payload fails without exposing partial state. */
    {
        lib_size full=stream.count;
        for(lib_size n=0;n<full;++n) {
            stream.count=n; stream.position=0;
            assert(softpc_media_archive_read(&decoded,read_bytes,&stream)!=LIB_STATUS_OK);
            assert(decoded==NULL);
        }
        stream.count=full;
    }
    /* Slot 0's first page follows its fixed fields, copied path and count. */
    {
        lib_size first = 4u + 4u + 4u + 8u + 32u + 4u + lib_text_length(path) + 8u;
        stream.bytes[first]=1; stream.position=0;
        assert(softpc_media_archive_read(&decoded,read_bytes,&stream)!=LIB_STATUS_OK);
        stream.bytes[first]=0;
        {
            lib_size second=first+12u+4096u;
            lib_u8 old=stream.bytes[second+1u];
            stream.bytes[second+1u]=0; stream.position=0;
            assert(softpc_media_archive_read(&decoded,read_bytes,&stream)!=LIB_STATUS_OK);
            stream.bytes[second+1u]=old;
        }
    }
    softpc_media_archive_dispose(&saved);
    for(slot=0;slot<4;slot+=2) assert(lib_storage_medium_destroy(&views[slot].medium)==LIB_STATUS_OK);
    file=fopen(path,"rb"); assert(file!=NULL);
    assert(fread(data,1,sizeof(data),file)==sizeof(data)); assert(fclose(file)==0);
    lib_memory_set(base,0,sizeof(base)); assert(lib_memory_compare(base,data,sizeof(base))==0);

    /* Empty overlay, readonly, and exclusive direct sources use the same codec. */
    for(unsigned mode=0;mode<=LIB_STORAGE_MEDIUM_OVERLAY;++mode) {
        attach(0,path,(lib_storage_medium_mode)mode);
        assert(softpc_media_archive_capture(&saved)==LIB_STATUS_OK);
        assert(saved->slots[0].page_count==0);
        assert(softpc_media_archive_prepare(saved)==LIB_STATUS_OK);
        assert(softpc_media_archive_restore(saved)==LIB_STATUS_OK);
        assert(lib_storage_medium_destroy(&views[0].medium)==LIB_STATUS_OK);
        /* The saved external base must not silently change after capture. */
        file=fopen(path,"r+b"); assert(file!=NULL);
        assert(fputc(0x77,file)==0x77); assert(fclose(file)==0);
        assert(softpc_media_archive_prepare(saved)!=LIB_STATUS_OK);
        file=fopen(path,"r+b"); assert(file!=NULL);
        assert(fputc(0,file)==0); assert(fclose(file)==0);
        softpc_media_archive_dispose(&saved);
    }
    /* Each saved mode overrides every current mode, for both drive kinds.
       Same-path restore must detach/install once, not retain an old handle. */
    for (unsigned saved_mode=0;saved_mode<=LIB_STORAGE_MEDIUM_OVERLAY;++saved_mode) {
        for (unsigned live_mode=0;live_mode<=LIB_STORAGE_MEDIUM_OVERLAY;++live_mode) {
            attach(0,path,(lib_storage_medium_mode)saved_mode);
            attach(2,second_path,(lib_storage_medium_mode)saved_mode);
            assert(softpc_media_archive_capture(&saved)==LIB_STATUS_OK);
            attach(0,path,(lib_storage_medium_mode)live_mode);
            attach(2,second_path,(lib_storage_medium_mode)live_mode);
            lib_memory_set(detach_count,0,sizeof(detach_count));
            lib_memory_set(install_count,0,sizeof(install_count));
            assert(softpc_media_archive_prepare(saved)==LIB_STATUS_OK);
            assert(detach_count[0]==0 && detach_count[2]==0);
            assert(softpc_media_archive_restore(saved)==LIB_STATUS_OK);
            for (slot=0;slot<4;slot+=2) {
                assert(detach_count[slot]==1 && install_count[slot]==1);
                assert(views[slot].mode==(lib_storage_medium_mode)saved_mode);
            }
            softpc_media_archive_dispose(&saved);
        }
    }
    /* Swapped live direct paths must both close before either saved path opens. */
    assert(lib_storage_medium_destroy(&views[0].medium)==LIB_STATUS_OK);
    assert(lib_storage_medium_destroy(&views[2].medium)==LIB_STATUS_OK);
    attach(0,path,LIB_STORAGE_MEDIUM_DIRECT);
    attach(2,second_path,LIB_STORAGE_MEDIUM_DIRECT);
    assert(softpc_media_archive_capture(&saved)==LIB_STATUS_OK);
    assert(lib_storage_medium_destroy(&views[0].medium)==LIB_STATUS_OK);
    assert(lib_storage_medium_destroy(&views[2].medium)==LIB_STATUS_OK);
    attach(0,second_path,LIB_STORAGE_MEDIUM_DIRECT);
    attach(2,path,LIB_STORAGE_MEDIUM_DIRECT);
    assert(softpc_media_archive_prepare(saved)==LIB_STATUS_OK);
    assert(softpc_media_archive_restore(saved)==LIB_STATUS_OK);
    assert(lib_text_compare(views[0].path,path)==0 && lib_text_compare(views[2].path,second_path)==0);
    softpc_media_archive_dispose(&saved);

    /* Preparation has no retained verifier: a fresh direct target can open
       after the readonly base check closes. */
    attach(0,path,LIB_STORAGE_MEDIUM_DIRECT);
    assert(softpc_media_archive_capture(&saved)==LIB_STATUS_OK);
    assert(lib_storage_medium_destroy(&views[0].medium)==LIB_STATUS_OK);
    views[0].path=NULL;
    /* Identical live content at another path cannot replace a missing saved
       source; failed validation must not detach the existing HDD. */
    {
        char first = saved->slots[0].path[0];
        unsigned detached = detach_count[2];
        saved->slots[0].path[0] = '!';
        assert(softpc_media_archive_prepare(saved)!=LIB_STATUS_OK);
        saved->slots[0].path[0] = first;
        ++saved->slots[0].size;
        assert(softpc_media_archive_prepare(saved)!=LIB_STATUS_OK);
        --saved->slots[0].size;
        assert(detach_count[2]==detached);
    }
    assert(softpc_media_archive_prepare(saved)==LIB_STATUS_OK);
    {
        const char *attachment;
        lib_storage_medium_mode mode;
        assert(softpc_media_archive_attachment(saved,0u,&attachment,&mode)==LIB_STATUS_OK);
        assert(lib_text_compare(attachment,path)==0 && mode==LIB_STORAGE_MEDIUM_DIRECT);
    }
    assert(softpc_media_archive_restore(saved)==LIB_STATUS_OK);
    assert(views[0].mode==LIB_STORAGE_MEDIUM_DIRECT);
    softpc_media_archive_dispose(&saved);

    /* A readonly snapshot replaces a live overlay and discards its later dirt. */
    attach(2,second_path,LIB_STORAGE_MEDIUM_READONLY);
    assert(softpc_media_archive_capture(&saved)==LIB_STATUS_OK);
    attach(2,second_path,LIB_STORAGE_MEDIUM_OVERLAY);
    assert(lib_storage_medium_fill_at(views[2].medium,1024,1,0x99)==LIB_STATUS_OK);
    assert(softpc_media_archive_prepare(saved)==LIB_STATUS_OK);
    assert(softpc_media_archive_restore(saved)==LIB_STATUS_OK);
    assert(lib_storage_medium_read_at(views[2].medium,1024,data,1)==LIB_STATUS_OK);
    assert(data[0]==0u);
    softpc_media_archive_dispose(&saved);

    /* Once restore begins, it owns the destructive handoff. A vanished
       replacement is reported and the prior attachment is not resurrected. */
    attach(2,third_path,LIB_STORAGE_MEDIUM_READONLY);
    assert(softpc_media_archive_capture(&saved)==LIB_STATUS_OK);
    attach(2,second_path,LIB_STORAGE_MEDIUM_READONLY);
    assert(softpc_media_archive_prepare(saved)==LIB_STATUS_OK);
    assert(remove(third_path)==0);
    assert(softpc_media_archive_restore(saved)!=LIB_STATUS_OK);
    assert(views[2].medium==NULL);
    file=fopen(third_path,"wb"); assert(file!=NULL);
    assert(fwrite(base,1,sizeof(base),file)==sizeof(base)); assert(fclose(file)==0);
    softpc_media_archive_dispose(&saved);

    /* Saved overlay pages remain overlay data and do not modify the base. */
    attach(2,second_path,LIB_STORAGE_MEDIUM_OVERLAY);
    assert(lib_storage_medium_fill_at(views[2].medium,4096,512,0x9c)==LIB_STATUS_OK);
    assert(softpc_media_archive_capture(&saved)==LIB_STATUS_OK);
    assert(softpc_media_archive_prepare(saved)==LIB_STATUS_OK);
    assert(softpc_media_archive_restore(saved)==LIB_STATUS_OK);
    assert(lib_text_compare(views[2].path,second_path)==0 &&
        views[2].mode==LIB_STORAGE_MEDIUM_OVERLAY);
    assert(lib_storage_medium_read_at(views[2].medium,4096,data,512)==LIB_STATUS_OK);
    lib_memory_set(base,0x9c,512); assert(lib_memory_compare(base,data,512)==0);
    softpc_media_archive_dispose(&saved);
    assert(lib_storage_medium_destroy(&views[0].medium)==LIB_STATUS_OK);
    assert(lib_storage_medium_destroy(&views[2].medium)==LIB_STATUS_OK);
    file=fopen(second_path,"rb"); assert(file!=NULL);
    assert(fseek(file,4096,SEEK_SET)==0);
    assert(fgetc(file)==0); assert(fclose(file)==0);
    /* Absent saved slots detach subsequently mounted media. */
    assert(softpc_media_archive_capture(&saved)==LIB_STATUS_OK);
    attach(0,path,LIB_STORAGE_MEDIUM_READONLY);
    attach(2,second_path,LIB_STORAGE_MEDIUM_READONLY);
    assert(softpc_media_archive_prepare(saved)==LIB_STATUS_OK);
    assert(softpc_media_archive_restore(saved)==LIB_STATUS_OK);
    assert(views[0].medium==NULL && views[2].medium==NULL);
    softpc_media_archive_dispose(&saved);
    assert(remove(path)==0);
    assert(remove(second_path)==0);
    assert(remove(third_path)==0);
    puts("media archive: overlay replacement, modes, SHA-256 and malformed streams passed");
    return 0;
}
