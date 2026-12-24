#include "../../app-softpc/fixture_execution_interface.h"
#include "lib/types/memory_interface.h"
#include "machine/machine_interface.h"
#include "../../app-softpc/fixture_cleanup_interface.h"

#include <assert.h>
#include <stdio.h>

/* This image deliberately has one physical disk only.  Its MBR contains a
 * primary partition and an extended partition whose EBR describes a logical
 * volume.  The boot program reads both data sectors through original INT 13h;
 * the standalone host never parses either partition table. */
#define INTEGRATION_APP_SOFTPC_TEST_PARTITION_SECTOR_BYTES 512u
#define INTEGRATION_APP_SOFTPC_TEST_PARTITION_SECTORS 64u
#define INTEGRATION_APP_SOFTPC_TEST_PRIMARY_MARKER 0xa7u
#define INTEGRATION_APP_SOFTPC_TEST_LOGICAL_MARKER 0x5cu

static void integration_app_softpc_test_partition_put_le32(unsigned char *target,
    unsigned long value)
{
    target[0] = (unsigned char)value;
    target[1] = (unsigned char)(value >> 8u);
    target[2] = (unsigned char)(value >> 16u);
    target[3] = (unsigned char)(value >> 24u);
}

static void integration_app_softpc_test_partition_entry(unsigned char *entry,
    unsigned char type, unsigned long start_lba, unsigned long sectors)
{
    lib_memory_set(entry, 0, 16u);
    entry[0] = 0x80u;
    entry[4] = type;
    integration_app_softpc_test_partition_put_le32(entry + 8u, start_lba);
    integration_app_softpc_test_partition_put_le32(entry + 12u, sectors);
}

static unsigned integration_app_softpc_test_partition_write_image(const char *path)
{
    unsigned char image[INTEGRATION_APP_SOFTPC_TEST_PARTITION_SECTOR_BYTES * INTEGRATION_APP_SOFTPC_TEST_PARTITION_SECTORS];
    unsigned char *mbr = image;
    unsigned char *ebr = image + 17u * INTEGRATION_APP_SOFTPC_TEST_PARTITION_SECTOR_BYTES;
    FILE *file;
    /* INT 13h on drive 80h, cylinder/head zero. Each transfer uses
       a distinct destination so the readback cannot reuse the write buffer. */
    static const unsigned char boot_program[] = {
        0xfa, 0x31, 0xc0, 0x8e, 0xc0, /* cli; xor ax,ax; mov es,ax */
        /* Read LBA 1 and 2 to 0600h in one request. */
        0xbb, 0, 6, 0xb8, 2, 2, 0xb9, 2, 0, 0xba, 0x80, 0, 0xcd, 0x13,
        /* Read logical LBA 18 to 0a00h, then write it to LBA 2. */
        0xbb, 0, 10, 0xb8, 1, 2, 0xb9, 19, 0, 0xba, 0x80, 0, 0xcd, 0x13,
        0xbb, 0, 10, 0xb8, 1, 3, 0xb9, 3, 0, 0xba, 0x80, 0, 0xcd, 0x13,
        /* Read the changed sector and both neighbors to 0c00h. */
        0xbb, 0, 12, 0xb8, 3, 2, 0xb9, 2, 0, 0xba, 0x80, 0, 0xcd, 0x13,
        0xeb, 0xfe
    };

    lib_memory_set(image, 0, sizeof(image));
    lib_memory_copy(mbr, boot_program, sizeof(boot_program));
    integration_app_softpc_test_partition_entry(mbr + 0x1beu, 0x06u, 1u, 16u);
    integration_app_softpc_test_partition_entry(mbr + 0x1ceu, 0x05u, 17u, 32u);
    mbr[510] = 0x55u;
    mbr[511] = 0xaau;
    /* The EBR is guest metadata. The host sees only bytes at LBA 17. */
    integration_app_softpc_test_partition_entry(ebr + 0x1beu, 0x06u, 1u, 8u);
    ebr[510] = 0x55u;
    ebr[511] = 0xaau;
    image[1u * INTEGRATION_APP_SOFTPC_TEST_PARTITION_SECTOR_BYTES] = INTEGRATION_APP_SOFTPC_TEST_PRIMARY_MARKER;
    image[2u * INTEGRATION_APP_SOFTPC_TEST_PARTITION_SECTOR_BYTES] = 0x39u;
    image[3u * INTEGRATION_APP_SOFTPC_TEST_PARTITION_SECTOR_BYTES] = 0xe4u;
    image[18u * INTEGRATION_APP_SOFTPC_TEST_PARTITION_SECTOR_BYTES] = INTEGRATION_APP_SOFTPC_TEST_LOGICAL_MARKER;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(image, 1u, sizeof(image), file) == sizeof(image));
    assert(fclose(file) == 0);
    return 0x7c00u + sizeof(boot_program) - 2u;
}

int main(void)
{
    const char *path = "softpc-partition-image-smoke.img";
    app_softpc_machine_options options = { NULL, path };
    app_softpc_machine *machine = NULL;
    static const unsigned char expected[6][INTEGRATION_APP_SOFTPC_TEST_PARTITION_SECTOR_BYTES] = {
        { INTEGRATION_APP_SOFTPC_TEST_PRIMARY_MARKER }, { 0x39u }, { INTEGRATION_APP_SOFTPC_TEST_LOGICAL_MARKER },
        { INTEGRATION_APP_SOFTPC_TEST_PRIMARY_MARKER }, { INTEGRATION_APP_SOFTPC_TEST_LOGICAL_MARKER }, { 0xe4u }
    };
    unsigned char actual[sizeof(expected)];
    unsigned char mbr_table[32];
    unsigned char ebr_table[16];
    FILE *file;
    unsigned stop = integration_app_softpc_test_partition_write_image(path);
    options.floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    options.hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    assert(app_softpc_machine_create(&options, &machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, stop) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_read_physical(machine, 0x600u, actual,
        sizeof(actual)) == APP_SOFTPC_MACHINE_OK);
    assert(!lib_memory_compare(actual, expected, sizeof(actual)));
    app_softpc_machine_destroy(machine);

    /* Overlay writes are not committed, and the host has not modified or
       normalized the MBR/EBR records while presenting the complete disk. */
    file = fopen(path, "rb");
    assert(file != NULL);
    assert(fseek(file, 0x1beL, SEEK_SET) == 0);
    assert(fread(mbr_table, 1u, sizeof(mbr_table), file) == sizeof(mbr_table));
    assert(fseek(file, INTEGRATION_APP_SOFTPC_TEST_PARTITION_SECTOR_BYTES, SEEK_SET) == 0);
    assert(fread(actual, INTEGRATION_APP_SOFTPC_TEST_PARTITION_SECTOR_BYTES, 3, file) == 3);
    assert(!lib_memory_compare(actual, expected, 2 * INTEGRATION_APP_SOFTPC_TEST_PARTITION_SECTOR_BYTES));
    assert(!lib_memory_compare(actual + 2 * INTEGRATION_APP_SOFTPC_TEST_PARTITION_SECTOR_BYTES,
        expected[5], INTEGRATION_APP_SOFTPC_TEST_PARTITION_SECTOR_BYTES));
    assert(fseek(file, 17L * INTEGRATION_APP_SOFTPC_TEST_PARTITION_SECTOR_BYTES + 0x1beL,
        SEEK_SET) == 0);
    assert(fread(ebr_table, 1u, sizeof(ebr_table), file) == sizeof(ebr_table));
    assert(fclose(file) == 0);
    assert(mbr_table[4] == 0x06u && mbr_table[16u + 4u] == 0x05u);
    assert(ebr_table[4] == 0x06u);
    assert(app_softpc_test_remove_image(path));
    return 0;
}
