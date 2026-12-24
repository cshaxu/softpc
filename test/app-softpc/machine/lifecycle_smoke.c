#include "../fixture_time_interface.h"
#include "../compat/ccpu/observer_probe_interface.h"
#include "lib/types/scalar_interface.h"
#include "machine/machine.h"
#include "compat/ccpu/lifecycle_interface.h"
#include "compat/ccpu/abi_interface.h"
#include "../fixture_cleanup_interface.h"
#include "../fixture_floppy_interface.h"

#include <assert.h>

#ifdef _WIN32
#include <windows.h>

static volatile LONG app_softpc_machine_test_lifecycle_result;
static HANDLE app_softpc_machine_test_entered;

static void app_softpc_machine_test_observe_entry(void *context, unsigned long depth, const softpc_ccpu_entry *entry)
{
    (void)context; (void)entry;
    assert(depth == 1u && app_softpc_compat_ccpu_lifecycle_depth() == 1);
    assert(SetEvent(app_softpc_machine_test_entered));
}

static DWORD WINAPI app_softpc_machine_test_lifecycle_run(void *opaque)
{
    app_softpc_machine *machine = (app_softpc_machine *)opaque;
    assert(app_softpc_compat_ccpu_lifecycle_depth() == 0);
    app_softpc_compat_ccpu_lifecycle_observe(app_softpc_machine_test_observe_entry, NULL);
    app_softpc_machine_result result = app_softpc_machine_run(machine);
    assert(app_softpc_compat_ccpu_lifecycle_depth() == 0);
    app_softpc_compat_ccpu_lifecycle_observe(NULL, NULL);
    app_softpc_machine_set_heartbeat(machine, 0);
    InterlockedExchange(&app_softpc_machine_test_lifecycle_result, (LONG)result);
    return 0u;
}

int main(void)
{
    const char *path = "softpc-lifecycle-smoke.img";
    HANDLE worker;
    app_softpc_machine_options options = { path, NULL };
    app_softpc_machine *machine = NULL;

    /* This probe covers executor exit, not direct-media persistence. Keep its
       fixture host-owned so its deletion has no CRT handle-timing dependency. */
    options.floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    options.hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY;

    /* jmp $: execution must leave only through the outer lifecycle request. */
    app_softpc_test_write_idle_sector(path);

    assert(app_softpc_machine_create(&options, &machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    app_softpc_compat_ccpu_test_probe_observer_isolation();
    InterlockedExchange(&app_softpc_machine_test_lifecycle_result, APP_SOFTPC_MACHINE_IO_ERROR);
    app_softpc_machine_set_heartbeat(machine, 1);
    app_softpc_machine_test_entered = CreateEvent(NULL, TRUE, FALSE, NULL);
    assert(app_softpc_machine_test_entered != NULL);
    worker = CreateThread(NULL, 0u, app_softpc_machine_test_lifecycle_run, machine, 0u, NULL);
    assert(worker != NULL);
    assert(WaitForSingleObject(app_softpc_machine_test_entered, 5000u) == WAIT_OBJECT_0);
    app_softpc_machine_request_stop(machine);
    assert(WaitForSingleObject(worker, 5000u) == WAIT_OBJECT_0);
    assert(InterlockedCompareExchange(&app_softpc_machine_test_lifecycle_result, 0, 0) ==
        APP_SOFTPC_MACHINE_OK);
    CloseHandle(worker);
    CloseHandle(app_softpc_machine_test_entered);
    app_softpc_machine_destroy(machine);
    assert(app_softpc_test_remove_image(path));
    return 0;
}
#else
int main(void)
{
    return 0;
}
#endif
