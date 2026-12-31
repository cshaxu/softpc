#include "processor_fixture.h"
#include "../softpc.new/processor_interface.h"

static int dll_softpc_machine_test_verify_mirror(dll_softpc_machine *machine)
{
    assert(dll_softpc_machine_reset(machine) == DLL_SOFTPC_MACHINE_OK);
    return softpc_test_mirror();
}

int main(void)
{
    return dll_softpc_machine_test_run_processor_probe("mirror.img", 0, dll_softpc_machine_test_verify_mirror);
}
