#ifndef APP_SOFTPC_TEST_EXECUTION_FIXTURE_H
#define APP_SOFTPC_TEST_EXECUTION_FIXTURE_H

#include "machine/debug_interface.h"
#include <assert.h>

typedef struct app_softpc_test_execution {
    app_softpc_machine *machine;
    app_softpc_machine_debug_state debug;
} app_softpc_test_execution;

static void app_softpc_test_execution_event(void *context)
{
    app_softpc_test_execution *execution = context;
    x86_debug_response result;
    const x86_debug_request request = { .operation = X86_DEBUG_GET_EXECUTION_RESULT };
    assert(app_softpc_machine_debug(&execution->debug,
        &request, &result) == LIB_STATUS_OK);
    if (result.enabled) app_softpc_machine_request_stop(execution->machine);
}

static inline app_softpc_machine_result app_softpc_test_execute(app_softpc_machine *machine,
    x86_debug_execution_plan_kind kind, lib_u32 value)
{
    app_softpc_test_execution execution = { .machine = machine };
    x86_debug_request request = { .operation = X86_DEBUG_SET_EXECUTION_PLAN,
        .execution_kind = kind, .instruction_count = value, .address = value };
    x86_debug_response response;
    app_softpc_machine_result result;
    assert(app_softpc_machine_debug(&execution.debug, &request, &response) == LIB_STATUS_OK);
    app_softpc_machine_debug_bind(&execution.debug);
    app_softpc_machine_set_executor_callback(machine, app_softpc_test_execution_event, &execution);
    result = app_softpc_machine_run(machine);
    app_softpc_machine_set_executor_callback(machine, NULL, NULL);
    app_softpc_machine_debug_bind(NULL);
    if (result == APP_SOFTPC_MACHINE_OK) {
        request.operation = X86_DEBUG_GET_EXECUTION_RESULT;
        assert(app_softpc_machine_debug(&execution.debug, &request, &response) == LIB_STATUS_OK);
        assert(response.enabled);
        if (kind == X86_DEBUG_EXECUTION_TRACE) assert(response.value == value);
    }
    return result;
}

#endif
