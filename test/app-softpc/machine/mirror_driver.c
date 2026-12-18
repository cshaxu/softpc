#include "processor_fixture.h"
#include "../softpc.new/processor_interface.h"

static int verify_mirror(softpc_machine *machine)
{
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    return softpc_test_mirror();
}

int main(void)
{
    return run_processor_probe("mirror.img", 0, verify_mirror);
}
