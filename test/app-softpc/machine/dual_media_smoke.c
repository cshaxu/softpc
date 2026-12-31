#include "../fixture_execution_interface.h"
#include "machine/machine.h"
#include "lib/storage/medium_interface.h"
#include "../fixture_cleanup_interface.h"
#include "../fixture_floppy_interface.h"

#include <assert.h>
#include <stdio.h>

#include "insignia.h"
#include "host_def.h"
#include "xt.h"
#include "cmos.h"
#include "ios.h"

int main(void)
{
    const char *floppy = "softpc-dual-media-floppy.img";
    const char *replacement_floppy = "softpc-dual-media-replacement.img";
    const char *invalid_floppy = "softpc-dual-media-invalid.img";
    const char *hard_disk = "softpc-dual-media-hdd.img";
    const char *empty_disk = "softpc-dual-media-empty-hdd.img";
    app_softpc_machine_options options = { floppy, hard_disk };
    app_softpc_machine *machine = NULL;
    lib_storage_medium *reader = NULL;
    unsigned char marker = 0u;
    unsigned short cmos_disk = 0u;

    app_softpc_test_write_marker_sector(floppy, 0x42u);
    app_softpc_test_write_marker_sector(hard_disk, 0x77u);
    assert(app_softpc_machine_create(&options, &machine) == APP_SOFTPC_MACHINE_OK);
    /* The drive is not initialized yet. Rejected replacements must leave
       the previously selected boot sector available for the first reset. */
    assert(app_softpc_machine_set_floppy(machine, floppy,
        LIB_STORAGE_MEDIUM_DIRECT) == APP_SOFTPC_MACHINE_OK);
    app_softpc_test_blank_image(invalid_floppy, 513L);
    assert(app_softpc_machine_set_floppy(machine, invalid_floppy,
        LIB_STORAGE_MEDIUM_READONLY) == APP_SOFTPC_MACHINE_IO_ERROR);
    {
        FILE *file = fopen(invalid_floppy, "wb");
        assert(file != NULL);
        assert(fclose(file) == 0);
    }
    assert(app_softpc_machine_set_floppy(machine, invalid_floppy,
        LIB_STORAGE_MEDIUM_OVERLAY) == APP_SOFTPC_MACHINE_IO_ERROR);
    app_softpc_test_write_marker_sector(replacement_floppy, 0x63u);
    assert(lib_storage_medium_open(replacement_floppy,
        LIB_STORAGE_MEDIUM_READONLY, &reader) == LIB_STATUS_OK);
    assert(app_softpc_machine_set_floppy(machine, replacement_floppy,
        LIB_STORAGE_MEDIUM_DIRECT) == APP_SOFTPC_MACHINE_IO_ERROR);
    assert(lib_storage_medium_destroy(&reader) == LIB_STATUS_OK);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0x7c05u) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_read_physical(machine, 0x500u, &marker, 1u) == APP_SOFTPC_MACHINE_OK);
    assert(marker == 0x42u);
    /* The original CMOS controller obtains fixed-media presence from the
       standalone host configuration port, then retains the original C: type
       3 encoding.  This is not a second disk-profile implementation. */
    cmos_post();
    assert(cmos_read_byte(CMOS_DISK, &cmos_disk) == SUCCESS);
    assert(cmos_disk == 0x30u);
    /* Direct media owns an exclusive native lease. Repeating the same
       attachment must reach GFI's idempotent route instead of first trying a
       redundant readonly probe that the live direct attachment rejects. */
    assert(app_softpc_machine_set_floppy(machine, floppy,
        LIB_STORAGE_MEDIUM_DIRECT) == APP_SOFTPC_MACHINE_OK);
    /* The mounted floppy is live machine state.  A later cold reset must not
       reopen startup configuration or discard this accepted replacement. */
    assert(app_softpc_machine_set_floppy(machine, replacement_floppy,
        LIB_STORAGE_MEDIUM_OVERLAY) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_set_floppy(machine, invalid_floppy,
        LIB_STORAGE_MEDIUM_READONLY) == APP_SOFTPC_MACHINE_IO_ERROR);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0x7c05u) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_read_physical(machine, 0x500u, &marker, 1u) ==
        APP_SOFTPC_MACHINE_OK);
    assert(marker == 0x63u);
    assert(Ios_in_adapter_table[DISK_PORT_START] == HDA_ADAPTOR);
    assert(Ios_out_adapter_table[DISK_PORT_START] == HDA_ADAPTOR);
    assert(app_softpc_machine_destroy(machine) == APP_SOFTPC_MACHINE_OK);
    assert(Ios_in_adapter_table[DISK_PORT_START] == EMPTY_ADAPTOR);
    assert(Ios_out_adapter_table[DISK_PORT_START] == EMPTY_ADAPTOR);
    assert(app_softpc_test_remove_image(floppy));
    assert(app_softpc_test_remove_image(replacement_floppy));
    assert(app_softpc_test_remove_image(invalid_floppy));
    assert(app_softpc_test_remove_image(hard_disk));

    /* Original nt_fdisk activation fails when the selected fixed medium
       cannot be opened as a disk.  A zero-byte raw file is equally not an
       attachable disk; do not let the standalone configuration port claim
       that C: exists and leave the original controller with phantom media. */
    {
        FILE *file = fopen(empty_disk, "wb");
        app_softpc_machine_options empty_options = { NULL, empty_disk };
        assert(file != NULL);
        assert(fclose(file) == 0);
        machine = NULL;
        assert(app_softpc_machine_create(&empty_options, &machine) ==
            APP_SOFTPC_MACHINE_OK);
        assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_IO_ERROR);
        app_softpc_machine_destroy(machine);
        assert(app_softpc_test_remove_image(empty_disk));
    }
    return 0;
}
