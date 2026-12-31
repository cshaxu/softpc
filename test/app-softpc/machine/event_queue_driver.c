#include "processor_fixture.h"
#include "compat/platform_interface.h"
#include "../softpc.new/base/system/event_queue_interface.h"

static int app_softpc_machine_test_events(app_softpc_machine *machine)
{
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_compat_platform_set_clock_running(0));
    softpc_test_verify_event_queue();
    assert(app_softpc_compat_platform_set_clock_running(1));

    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_compat_platform_set_clock_running(0));
    softpc_test_verify_event_queue_archive();
    assert(app_softpc_compat_platform_set_clock_running(1));
    return 0;
}

int app_softpc_machine_test_event_queue(void)
{
    return app_softpc_machine_test_run_processor_probe("softpc-event-queue.img", 0,
        app_softpc_machine_test_events);
}
