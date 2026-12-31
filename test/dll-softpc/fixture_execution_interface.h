#ifndef DLL_SOFTPC_TEST_EXECUTION_FIXTURE_H
#define DLL_SOFTPC_TEST_EXECUTION_FIXTURE_H

#include "machine/debug_interface.h"
#include <assert.h>

typedef struct dll_softpc_test_execution {
    dll_softpc_machine *machine;
    dll_softpc_machine_debug_state debug;
} dll_softpc_test_execution;

static void dll_softpc_test_execution_event(void *context)
{
    dll_softpc_test_execution *execution = context;
    x86_debug_response result;
    const x86_debug_request request = { .operation = X86_DEBUG_GET_EXECUTION_RESULT };
    assert(dll_softpc_machine_debug(&execution->debug,
        &request, &result) == LIB_STATUS_OK);
    if (result.enabled) dll_softpc_machine_request_stop(execution->machine);
}

static inline dll_softpc_machine_result dll_softpc_test_execute(dll_softpc_machine *machine,
    x86_debug_execution_plan_kind kind, lib_u32 value)
{
    dll_softpc_test_execution execution = { .machine = machine };
    x86_debug_request request = { .operation = X86_DEBUG_SET_EXECUTION_PLAN,
        .execution_kind = kind, .instruction_count = value, .address = value };
    x86_debug_response response;
    dll_softpc_machine_result result;
    assert(dll_softpc_machine_debug(&execution.debug, &request, &response) == LIB_STATUS_OK);
    dll_softpc_machine_debug_bind(&execution.debug);
    dll_softpc_machine_set_executor_callback(machine, dll_softpc_test_execution_event, &execution);
    result = dll_softpc_machine_run(machine);
    dll_softpc_machine_set_executor_callback(machine, NULL, NULL);
    dll_softpc_machine_debug_bind(NULL);
    if (result == DLL_SOFTPC_MACHINE_OK) {
        request.operation = X86_DEBUG_GET_EXECUTION_RESULT;
        assert(dll_softpc_machine_debug(&execution.debug, &request, &response) == LIB_STATUS_OK);
        assert(response.enabled);
        if (kind == X86_DEBUG_EXECUTION_TRACE) assert(response.value == value);
    }
    return result;
}

#endif
