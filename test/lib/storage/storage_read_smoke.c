#include "lib/types/test_interface.h"
#include "lib/storage/file.h"

static lib_size reads;
static lib_status counted_read(const lib_storage_file *file, void *bytes, lib_size size)
{
    ++reads;
    return lib_storage_file_read_exact(file, bytes, size);
}

#define lib_storage_file_read_exact counted_read
#include "lib/storage/medium.c"

int main(void)
{
    enum { page = LIB_STORAGE_MEDIUM_PAGE_BYTES, length = 16 * page + 7 };
    static lib_u8 expected[length], actual[length];
    lib_storage_medium *medium;
    for (lib_size i = 0; i < length; ++i) expected[i] = (lib_u8)(i / page + i);
    lib_test_assert(lib_storage_medium_create_zero_overlay(length, &medium) == LIB_STATUS_OK);
    medium->file.stream = lib_c_tmpfile();
    lib_test_assert(medium->file.stream != LIB_NULL);
    lib_test_assert(lib_c_fwrite(expected, 1, length, medium->file.stream) == length);

    lib_test_assert(lib_storage_medium_read_at(medium, 0, actual, 16 * page) == LIB_STATUS_OK);
    lib_test_assert(reads == 1 && !lib_memory_compare(actual, expected, 16 * page));

    lib_memory_set(expected + 3 * page - 5, 0xac, 10);
    lib_test_assert(lib_storage_medium_write_at(medium, 3 * page - 5,
        expected + 3 * page - 5, 10) == LIB_STATUS_OK);
    reads = 0;
    lib_memory_set(actual, 0, length);
    lib_test_assert(lib_storage_medium_read_at(medium, 11, actual + 11, length - 11) == LIB_STATUS_OK);
    lib_test_assert(reads == 2 && !lib_memory_compare(actual + 11, expected + 11, length - 11));
    lib_test_assert(actual[10] == 0);
    lib_test_assert(lib_storage_medium_destroy(&medium) == LIB_STATUS_OK);
    return 0;
}
