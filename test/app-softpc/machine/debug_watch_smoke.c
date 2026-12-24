#include "machine/debug_interface.h"

#include <assert.h>

int main(void)
{
    app_softpc_machine_debug_state state = { 0 };
    lib_bool enabled[3] = { 0 };
    lib_u32 addresses[3] = { 0 };
    x86_debug_response result;
    /* All combinations, repeated set/clear, address replacement and isolation. */
    for (unsigned combination = 0u; combination < 8u; ++combination) {
        for (unsigned kind = 0u; kind < 3u; ++kind) {
            enabled[kind] = (combination & (1u << kind)) != 0u;
            if (enabled[kind]) addresses[kind] = 0x100u + combination * 3u + kind;
            const x86_debug_request request = {
                .operation = enabled[kind] ? X86_DEBUG_SET_WATCH : X86_DEBUG_CLEAR_WATCH,
                .watch_kind = kind, .address = addresses[kind] };
            for (unsigned repeat = 0u; repeat < 2u; ++repeat) {
                assert(app_softpc_machine_debug(&state, &request, &result) == LIB_STATUS_OK);
                assert(result.enabled == enabled[kind] && result.value == addresses[kind]);
                for (unsigned other = 0u; other < 3u; ++other) {
                    const x86_debug_request query = {
                        .operation = X86_DEBUG_GET_WATCH, .watch_kind = other };
                    assert(app_softpc_machine_debug(&state, &query, &result) == LIB_STATUS_OK);
                    assert(result.enabled == enabled[other] && result.value == addresses[other]);
                }
            }
        }
    }
    for (int invalid = -1; invalid <= 3; invalid += 4) {
        const x86_debug_request request = {
            .operation = X86_DEBUG_SET_WATCH, .watch_kind = (x86_debug_watch_kind)invalid };
        assert(app_softpc_machine_debug(&state, &request, &result) == LIB_STATUS_INVALID_ARGUMENT);
    }
    return 0;
}
