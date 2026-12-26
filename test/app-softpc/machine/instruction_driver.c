#include "processor_fixture.h"
#include "../softpc.new/base/ccpu386/instruction_interface.h"

static void app_softpc_machine_test_reset_cpu(void *context)
{
    assert(app_softpc_machine_reset(context) == APP_SOFTPC_MACHINE_OK);
}

static void app_softpc_machine_test_execute_cpu(void *context, unsigned long address)
{
    assert(app_softpc_test_execute(context, X86_DEBUG_EXECUTION_BREAK_LINEAR,
        address) == APP_SOFTPC_MACHINE_OK);
}

static int app_softpc_machine_test_instruction(const char *path, int (*verify)(const softpc_test_cpu *))
{
    app_softpc_machine *machine = app_softpc_machine_test_create_processor(path, 0);
    const softpc_test_cpu cpu = {
        app_softpc_machine_test_reset_cpu, app_softpc_machine_test_execute_cpu, machine
    };
    int result = verify(&cpu);
    app_softpc_machine_test_destroy_processor(machine, path);
    return result;
}

int app_softpc_machine_test_x87_span(void)
{
    return app_softpc_machine_test_instruction("x87-span.img", softpc_test_x87_span);
}

int app_softpc_machine_test_x87_page(void)
{
    return app_softpc_machine_test_instruction("x87-page.img", softpc_test_x87_page);
}

int app_softpc_machine_test_bit_index(void)
{
    return app_softpc_machine_test_instruction("bit-index.img", softpc_test_bit_index);
}
