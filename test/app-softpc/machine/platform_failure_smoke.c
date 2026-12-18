#include <assert.h>
#include "machine/machine_interface.h"
#include "../compat/platform_probe_interface.h"
#include "../fixture_floppy_interface.h"
#include "../fixture_cleanup_interface.h"

static void reject_reset(void *machine)
{
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_IO_ERROR);
}

static void reject_run(void *machine)
{
    assert(softpc_machine_run(machine) == SOFTPC_MACHINE_IO_ERROR);
}

static void run(void *machine)
{
    assert(softpc_machine_run(machine) == SOFTPC_MACHINE_OK);
}

int main(void)
{
    const char *path = "softpc-platform-failure.img";
    const unsigned char halt[] = {0xfa, 0xf4, 0xeb, 0xfd}; /* cli; hlt; loop */
    softpc_machine_options options = {0};
    softpc_machine *machine = NULL;

    probe_host();
    softpc_test_blank_image(path, 512L);
    options.floppy_path = path;
    options.floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    options.hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    probe_reset_failures(reject_reset, machine);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    probe_clocks(run, reject_run, machine);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);

    /* Execute the real CCPU HLT and its existing outer unwind, not a mock jump. */
    assert(softpc_machine_write_physical(machine, 0x500u, halt, sizeof(halt)) ==
        SOFTPC_MACHINE_OK);
    probe_halt(reject_run, machine);
    softpc_machine_destroy(machine);
    probe_shutdown();

    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    probe_sound_start(reject_reset, machine);
    assert(softpc_machine_destroy(machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    probe_sound_stop(reject_run, machine);
    assert(softpc_machine_destroy(machine) == SOFTPC_MACHINE_OK);
    assert(softpc_test_remove_image(path));
    return 0;
}
