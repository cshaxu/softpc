#ifndef APP_SOFTPC_MACHINE_VM_DEBUG_H
#define APP_SOFTPC_MACHINE_VM_DEBUG_H

#include "machine/machine_interface.h"
#include "x86-debug/product/protocol_interface.h"

/* Product driver owns this state; only its executor accesses it. */
typedef struct app_softpc_machine_debug_state {
    x86_debug_execution_plan_kind kind;
    lib_u64 target_count;
    lib_u32 address, executed, stopped_address;
    lib_bool stop_pending, result_ready, skip_first;
    lib_bool in_instruction;
    lib_u32 watch_mask;
    lib_u32 watch_addresses[3];
    x86_debug_observation observation;
} app_softpc_machine_debug_state;

void app_softpc_machine_debug_bind(app_softpc_machine_debug_state *state);
lib_status app_softpc_machine_debug(app_softpc_machine_debug_state *state,
    const x86_debug_request *request,
    x86_debug_response *result);

#endif
