#include <assert.h>
#include "machine/machine_interface.h"
#include "../compat/platform_probe_interface.h"
#include "../fixture_floppy_interface.h"
#include "../fixture_cleanup_interface.h"

static void app_softpc_machine_test_reject_reset(void *machine)
{
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_IO_ERROR);
}

static void app_softpc_machine_test_reject_run(void *machine)
{
    assert(app_softpc_machine_run(machine) == APP_SOFTPC_MACHINE_IO_ERROR);
}

static void app_softpc_machine_test_run(void *machine)
{
    assert(app_softpc_machine_run(machine) == APP_SOFTPC_MACHINE_OK);
}

int main(void)
{
    const char *path = "softpc-platform-failure.img";
    const unsigned char halt[] = {0xfa, 0xf4, 0xeb, 0xfd}; /* cli; hlt; loop */
    app_softpc_machine_options options = {0};
    app_softpc_machine *machine = NULL;

    app_softpc_compat_test_probe_host();
    app_softpc_test_blank_image(path, 512L);
    options.floppy_path = path;
    options.floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    options.hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    assert(app_softpc_machine_create(&options, &machine) == APP_SOFTPC_MACHINE_OK);
    app_softpc_compat_test_probe_reset_failures(app_softpc_machine_test_reject_reset, machine);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    app_softpc_compat_test_probe_clocks(app_softpc_machine_test_run, app_softpc_machine_test_reject_run, machine);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);

    /* Execute the real CCPU HLT and its existing outer unwind, not a mock jump. */
    assert(app_softpc_machine_write_physical(machine, 0x500u, halt, sizeof(halt)) ==
        APP_SOFTPC_MACHINE_OK);
    app_softpc_compat_test_probe_halt(app_softpc_machine_test_reject_run, machine);
    app_softpc_machine_destroy(machine);
    app_softpc_compat_test_probe_shutdown();

    assert(app_softpc_machine_create(&options, &machine) == APP_SOFTPC_MACHINE_OK);
    app_softpc_compat_test_probe_sound_start(app_softpc_machine_test_reject_reset, machine);
    assert(app_softpc_machine_destroy(machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_create(&options, &machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    app_softpc_compat_test_probe_sound_stop(app_softpc_machine_test_reject_run, machine);
    assert(app_softpc_machine_destroy(machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_test_remove_image(path));
    return 0;
}
