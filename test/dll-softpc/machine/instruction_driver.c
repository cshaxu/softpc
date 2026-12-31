#include "processor_fixture.h"
#include "../softpc.new/base/ccpu386/instruction_interface.h"

static void dll_softpc_machine_test_reset_cpu(void *context)
{
    assert(dll_softpc_machine_reset(context) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_execute_cpu(void *context, unsigned long address)
{
    assert(dll_softpc_test_execute(context, X86_DEBUG_EXECUTION_BREAK_LINEAR,
        address) == DLL_SOFTPC_MACHINE_OK);
}

static int dll_softpc_machine_test_instruction(const char *path, int (*verify)(const softpc_test_cpu *))
{
    dll_softpc_machine *machine = dll_softpc_machine_test_create_processor(path, 0);
    const softpc_test_cpu cpu = {
        dll_softpc_machine_test_reset_cpu, dll_softpc_machine_test_execute_cpu, machine
    };
    int result = verify(&cpu);
    dll_softpc_machine_test_destroy_processor(machine, path);
    return result;
}

int dll_softpc_machine_test_x87_span(void)
{
    return dll_softpc_machine_test_instruction("x87-span.img", softpc_test_x87_span);
}

int dll_softpc_machine_test_x87_page(void)
{
    return dll_softpc_machine_test_instruction("x87-page.img", softpc_test_x87_page);
}

int dll_softpc_machine_test_bit_index(void)
{
    return dll_softpc_machine_test_instruction("bit-index.img", softpc_test_bit_index);
}
