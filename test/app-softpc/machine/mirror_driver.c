#include "processor_fixture.h"
#include "../softpc.new/processor_interface.h"

static int app_softpc_machine_test_verify_mirror(app_softpc_machine *machine)
{
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    return softpc_test_mirror();
}

int main(void)
{
    return app_softpc_machine_test_run_processor_probe("mirror.img", 0, app_softpc_machine_test_verify_mirror);
}
