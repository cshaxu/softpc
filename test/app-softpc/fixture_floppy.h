#ifndef SOFTPC_TEST_FIXTURE_FLOPPY_H
#define SOFTPC_TEST_FIXTURE_FLOPPY_H

#include <assert.h>
#include <stdio.h>

static void softpc_test_write_floppy(const char *path, unsigned char sector[512])
{
    FILE *file = fopen(path, "wb");
    assert(file != NULL);
    sector[510] = 0x55u;
    sector[511] = 0xaau;
    assert(fwrite(sector, 1u, 512u, file) == 512u);
    assert(fseek(file, 1474560L - 1L, SEEK_SET) == 0);
    assert(fputc(0, file) == 0);
    assert(fclose(file) == 0);
}

#endif
