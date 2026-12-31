#include "lib/base/sync_interface.h"
#include "../compat/ccpu/observer_probe_interface.h"
#include "lib/types/scalar_interface.h"
#include "machine/machine.h"
#include "compat/ccpu/lifecycle_interface.h"
#include "compat/ccpu/abi_interface.h"
#include "../fixture_cleanup_interface.h"
#include "../fixture_floppy_interface.h"

#include <assert.h>

static dll_softpc_machine_result dll_softpc_machine_test_lifecycle_result;
static lib_base_sync_event *dll_softpc_machine_test_entered;
static lib_base_sync_event *dll_softpc_machine_test_completed;

static void dll_softpc_machine_test_observe_entry(void *context, unsigned long depth, const softpc_ccpu_entry *entry)
{
    (void)context; (void)entry;
    assert(depth == 1u && dll_softpc_compat_ccpu_lifecycle_depth() == 1);
    assert(lib_base_sync_event_signal(dll_softpc_machine_test_entered) == LIB_STATUS_OK);
}

static void dll_softpc_machine_test_lifecycle_run(void *opaque, const lib_base_sync_task *task)
{
    dll_softpc_machine *machine = (dll_softpc_machine *)opaque;
    (void)task;
    assert(dll_softpc_compat_ccpu_lifecycle_depth() == 0);
    dll_softpc_compat_ccpu_lifecycle_observe(dll_softpc_machine_test_observe_entry, NULL);
    dll_softpc_machine_test_lifecycle_result = dll_softpc_machine_run(machine);
    assert(dll_softpc_compat_ccpu_lifecycle_depth() == 0);
    dll_softpc_compat_ccpu_lifecycle_observe(NULL, NULL);
    dll_softpc_machine_set_heartbeat(machine, 0);
    assert(lib_base_sync_event_signal(dll_softpc_machine_test_completed) == LIB_STATUS_OK);
}

int main(void)
{
    const char *path = "softpc-lifecycle-smoke.img";
    lib_base_sync_task *worker;
    dll_softpc_machine_options options = { path, NULL };
    dll_softpc_machine *machine = NULL;

    /* This probe covers executor exit, not direct-media persistence. Keep its
       fixture host-owned so its deletion has no CRT handle-timing dependency. */
    options.floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    options.hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY;

    /* jmp $: execution must leave only through the outer lifecycle request. */
    dll_softpc_test_write_idle_sector(path);

    assert(dll_softpc_machine_create(&options, &machine) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_reset(machine) == DLL_SOFTPC_MACHINE_OK);
    dll_softpc_compat_ccpu_test_probe_observer_isolation();
    dll_softpc_machine_test_lifecycle_result = DLL_SOFTPC_MACHINE_IO_ERROR;
    dll_softpc_machine_set_heartbeat(machine, 1);
    assert(lib_base_sync_event_create(LIB_BASE_SYNC_EVENT_MANUAL_RESET, &dll_softpc_machine_test_entered) == LIB_STATUS_OK);
    assert(lib_base_sync_event_create(LIB_BASE_SYNC_EVENT_MANUAL_RESET, &dll_softpc_machine_test_completed) == LIB_STATUS_OK);
    assert(lib_base_sync_task_create(dll_softpc_machine_test_lifecycle_run, machine, &worker) == LIB_STATUS_OK);
    assert(lib_base_sync_event_wait(dll_softpc_machine_test_entered, 5000u) == LIB_BASE_SYNC_WAIT_SIGNALED);
    dll_softpc_machine_request_stop(machine);
    assert(lib_base_sync_event_wait(dll_softpc_machine_test_completed, 5000u) == LIB_BASE_SYNC_WAIT_SIGNALED);
    assert(lib_base_sync_task_destroy(worker) == LIB_STATUS_OK);
    assert(dll_softpc_machine_test_lifecycle_result == DLL_SOFTPC_MACHINE_OK);
    lib_base_sync_event_destroy(dll_softpc_machine_test_completed);
    lib_base_sync_event_destroy(dll_softpc_machine_test_entered);
    dll_softpc_machine_destroy(machine);
    assert(dll_softpc_test_remove_image(path));
    return 0;
}
