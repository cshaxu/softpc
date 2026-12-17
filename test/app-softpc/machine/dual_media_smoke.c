#include "../fixture_execution_interface.h"
#include "machine/machine.h"
#include "../fixture_cleanup_interface.h"

#include <assert.h>
#include <stdio.h>

#include "insignia.h"
#include "host_def.h"
#include "xt.h"
#include "cmos.h"

static void write_boot_image(const char *path, unsigned char marker)
{
    unsigned char sector[512] = { 0 };
    FILE *file;

    /* mov byte ptr [0500], marker; jmp $ */
    sector[0] = 0xc6u;
    sector[1] = 0x06u;
    sector[2] = 0x00u;
    sector[3] = 0x05u;
    sector[4] = marker;
    sector[5] = 0xebu;
    sector[6] = 0xfeu;
    sector[510] = 0x55u;
    sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
}

int main(void)
{
    const char *floppy = "softpc-dual-media-floppy.img";
    const char *replacement_floppy = "softpc-dual-media-replacement.img";
    const char *invalid_floppy = "softpc-dual-media-invalid.img";
    const char *hard_disk = "softpc-dual-media-hdd.img";
    const char *empty_disk = "softpc-dual-media-empty-hdd.img";
    softpc_machine_options options = { floppy, hard_disk };
    softpc_machine *machine = NULL;
    unsigned char marker = 0u;
    unsigned char fixed_disk_count = 0u;
    unsigned short cmos_disk = 0u;

    write_boot_image(floppy, 0x42u);
    write_boot_image(hard_disk, 0x77u);
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0x7c05u) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_read_physical(machine, 0x500u, &marker, 1u) ==
        SOFTPC_MACHINE_OK);
    assert(softpc_machine_read_physical(machine, 0x475u, &fixed_disk_count,
        1u) == SOFTPC_MACHINE_OK);
    assert(marker == 0x42u);
    assert(fixed_disk_count == 1u);
    /* The original CMOS controller obtains fixed-media presence from the
       standalone host configuration port, then retains the original C: type
       3 encoding.  This is not a second disk-profile implementation. */
    cmos_post();
    assert(cmos_read_byte(CMOS_DISK, &cmos_disk) == SUCCESS);
    assert(cmos_disk == 0x30u);
    /* Direct media owns an exclusive native lease. Repeating the same
       attachment must reach GFI's idempotent route instead of first trying a
       redundant readonly probe that the live direct attachment rejects. */
    assert(softpc_machine_set_floppy(machine, floppy,
        LIB_STORAGE_MEDIUM_DIRECT) == SOFTPC_MACHINE_OK);
    /* The mounted floppy is live machine state.  A later cold reset must not
       reopen startup configuration or discard this accepted replacement. */
    write_boot_image(replacement_floppy, 0x63u);
    assert(softpc_machine_set_floppy(machine, replacement_floppy,
        LIB_STORAGE_MEDIUM_OVERLAY) == SOFTPC_MACHINE_OK);
    {
        FILE *file = fopen(invalid_floppy, "wb");
        assert(file != NULL);
        assert(fclose(file) == 0);
    }
    assert(softpc_machine_set_floppy(machine, invalid_floppy,
        LIB_STORAGE_MEDIUM_READONLY) == SOFTPC_MACHINE_IO_ERROR);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0x7c05u) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_read_physical(machine, 0x500u, &marker, 1u) ==
        SOFTPC_MACHINE_OK);
    assert(marker == 0x63u);
    softpc_machine_destroy(machine);
    assert(softpc_test_remove_image(floppy));
    assert(softpc_test_remove_image(replacement_floppy));
    assert(softpc_test_remove_image(invalid_floppy));
    assert(softpc_test_remove_image(hard_disk));

    /* Original nt_fdisk activation fails when the selected fixed medium
       cannot be opened as a disk.  A zero-byte raw file is equally not an
       attachable disk; do not let the standalone configuration port claim
       that C: exists and leave the original controller with phantom media. */
    {
        FILE *file = fopen(empty_disk, "wb");
        softpc_machine_options empty_options = { NULL, empty_disk };
        assert(file != NULL);
        assert(fclose(file) == 0);
        machine = NULL;
        assert(softpc_machine_create(&empty_options, &machine) ==
            SOFTPC_MACHINE_OK);
        assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_IO_ERROR);
        softpc_machine_destroy(machine);
        assert(softpc_test_remove_image(empty_disk));
    }
    return 0;
}
