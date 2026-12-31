#include <assert.h>
#include "machine/machine_interface.h"
#include "../compat/platform_probe_interface.h"
#include "../fixture_floppy_interface.h"
#include "../fixture_cleanup_interface.h"

static void dll_softpc_machine_test_reject_reset(void *machine)
{
    assert(dll_softpc_machine_reset(machine) == DLL_SOFTPC_MACHINE_IO_ERROR);
}

static void dll_softpc_machine_test_reject_run(void *machine)
{
    assert(dll_softpc_machine_run(machine) == DLL_SOFTPC_MACHINE_IO_ERROR);
}

static void dll_softpc_machine_test_run(void *machine)
{
    assert(dll_softpc_machine_run(machine) == DLL_SOFTPC_MACHINE_OK);
}

int main(void)
{
    const char *path = "softpc-platform-failure.img";
    const unsigned char halt[] = {0xfa, 0xf4, 0xeb, 0xfd}; /* cli; hlt; loop */
    dll_softpc_machine_options options = {0};
    dll_softpc_machine *machine = NULL;

    dll_softpc_compat_test_probe_host();
    dll_softpc_test_blank_image(path, 512L);
    options.floppy_path = path;
    options.floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    options.hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    assert(dll_softpc_machine_create(&options, &machine) == DLL_SOFTPC_MACHINE_OK);
    dll_softpc_compat_test_probe_reset_failures(dll_softpc_machine_test_reject_reset, machine);
    assert(dll_softpc_machine_reset(machine) == DLL_SOFTPC_MACHINE_OK);
    dll_softpc_compat_test_probe_clocks(dll_softpc_machine_test_run, dll_softpc_machine_test_reject_run, machine);
    assert(dll_softpc_machine_reset(machine) == DLL_SOFTPC_MACHINE_OK);

    /* Execute the real CCPU HLT and its existing outer unwind, not a mock jump. */
    assert(dll_softpc_machine_write_physical(machine, 0x500u, halt, sizeof(halt)) ==
        DLL_SOFTPC_MACHINE_OK);
    dll_softpc_compat_test_probe_halt(dll_softpc_machine_test_reject_run, machine);
    dll_softpc_machine_destroy(machine);
    dll_softpc_compat_test_probe_shutdown();

    assert(dll_softpc_machine_create(&options, &machine) == DLL_SOFTPC_MACHINE_OK);
    dll_softpc_compat_test_probe_sound_start(dll_softpc_machine_test_reject_reset, machine);
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_create(&options, &machine) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_reset(machine) == DLL_SOFTPC_MACHINE_OK);
    dll_softpc_compat_test_probe_sound_stop(dll_softpc_machine_test_reject_run, machine);
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_test_remove_image(path));
    return 0;
}
