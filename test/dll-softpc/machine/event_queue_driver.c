#include "processor_fixture.h"
#include "compat/platform_interface.h"
#include "../softpc.new/base/system/event_queue_interface.h"

static int dll_softpc_machine_test_events(dll_softpc_machine *machine)
{
    assert(dll_softpc_machine_reset(machine) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_compat_platform_set_clock_running(0));
    softpc_test_verify_event_queue();
    assert(dll_softpc_compat_platform_set_clock_running(1));

    assert(dll_softpc_machine_reset(machine) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_compat_platform_set_clock_running(0));
    softpc_test_verify_event_queue_archive();
    assert(dll_softpc_compat_platform_set_clock_running(1));
    return 0;
}

int dll_softpc_machine_test_event_queue(void)
{
    return dll_softpc_machine_test_run_processor_probe("softpc-event-queue.img", 0,
        dll_softpc_machine_test_events);
}
