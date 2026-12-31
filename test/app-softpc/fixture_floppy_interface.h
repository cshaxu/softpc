#ifndef APP_SOFTPC_TEST_FIXTURE_FLOPPY_H
#define APP_SOFTPC_TEST_FIXTURE_FLOPPY_H

#include <assert.h>
#include <stdio.h>

static inline void app_softpc_test_blank_image(const char *path, long bytes)
{
    FILE *file = fopen(path, "wb");
    assert(file != NULL);
    assert(fseek(file, bytes - 1L, SEEK_SET) == 0);
    assert(fputc(0, file) == 0);
    assert(fclose(file) == 0);
}

static void app_softpc_test_write_image(const char *path, unsigned char sector[512], long bytes)
{
    FILE *file = fopen(path, "wb");
    assert(file != NULL);
    sector[510] = 0x55u;
    sector[511] = 0xaau;
    assert(fwrite(sector, 1u, 512u, file) == 512u);
    if (bytes > 512) {
        assert(fseek(file, bytes - 1, SEEK_SET) == 0);
        assert(fputc(0, file) == 0);
    }
    assert(fclose(file) == 0);
}

static inline void app_softpc_test_write_floppy(const char *path, unsigned char sector[512])
{
    app_softpc_test_write_image(path, sector, 1474560L);
}

static inline void app_softpc_test_write_marker_sector(const char *path, unsigned char marker)
{
    /* mov byte ptr [0500], marker; jmp $ */
    unsigned char sector[512] = {0xc6, 0x06, 0, 5, marker, 0xeb, 0xfe};
    app_softpc_test_write_image(path, sector, sizeof(sector));
}

static inline void app_softpc_test_write_idle_sector(const char *path)
{
    unsigned char sector[512] = {0xeb, 0xfe};
    app_softpc_test_write_image(path, sector, sizeof(sector));
}

#endif
