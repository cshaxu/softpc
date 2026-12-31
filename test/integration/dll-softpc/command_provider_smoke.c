#include "../../dll-softpc/fixture_floppy_interface.h"
#include "kvm/base/publisher_interface.h"
#include "lib/base/sync_interface.h"
#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
#include "ibmpc-product/entry_interface.h"
#include "product/extensions_interface.h"
#include "machine/driver_interface.h"

#include <assert.h>
#include <stdio.h>

static lib_status integration_dll_softpc_test_execute_x86(emulator_machine *machine,
    const emulator_machine_debug_lease *lease, const x86_debug_request *request,
    x86_debug_response *out_response)
{
    lib_size size;
    lib_status status = emulator_machine_debug_execute_with_lease(machine, lease,
        request, sizeof(*request), out_response, sizeof(*out_response), &size);
    assert(size == (status == LIB_STATUS_OK ? sizeof(*out_response) : 0u));
    return status;
}

typedef struct integration_dll_softpc_test_completions {
    lib_base_sync_event *paused;
    lib_base_sync_event *running;
    lib_base_sync_event *stopped;
} integration_dll_softpc_test_completions;

static dll_softpc_machine *integration_dll_softpc_test_observed_product;
static lib_base_sync_event *integration_dll_softpc_test_program_completed;
static lib_status (*integration_dll_softpc_test_copy_product_frame)(void *, kvm_types_window_frame_storage *, lib_bool *);

/* Observe a disposable program's result on the executor, never race a host
 * RAM read against execution. This barrier proves changed CS:EIP was used. */
static lib_status integration_dll_softpc_test_observe_program(void *context, kvm_types_window_frame_storage *frame,
    lib_bool *out_produced)
{
    lib_u32 marker = 0u;
    lib_status copied = integration_dll_softpc_test_copy_product_frame(context, frame, out_produced);
    if (dll_softpc_machine_read_physical(integration_dll_softpc_test_observed_product, 0x600u, &marker, sizeof(marker)) ==
            DLL_SOFTPC_MACHINE_OK && marker == 0x56781234u)
        assert(lib_base_sync_event_signal(integration_dll_softpc_test_program_completed) == LIB_STATUS_OK);
    return copied;
}

static void integration_dll_softpc_test_note_state(void *opaque, emulator_machine_state state, lib_u32 generation)
{
    integration_dll_softpc_test_completions *events = opaque;
    (void)generation;
    fprintf(stderr, "debug probe completion: %d\n", (int)state);
    if (state == EMULATOR_MACHINE_PAUSED || state == EMULATOR_MACHINE_RESET_COMPLETED)
        assert(lib_base_sync_event_signal(events->paused) == LIB_STATUS_OK);
    if (state == EMULATOR_MACHINE_RUNNING) assert(lib_base_sync_event_signal(events->running) == LIB_STATUS_OK);
    if (state == EMULATOR_MACHINE_STOPPED) assert(lib_base_sync_event_signal(events->stopped) == LIB_STATUS_OK);
}

static void integration_dll_softpc_test_wait_for(lib_base_sync_event *event)
{
    assert(lib_base_sync_event_wait(event, 10000u) == LIB_BASE_SYNC_WAIT_SIGNALED);
}

static void integration_dll_softpc_test_submit(emulator_session_command_provider *provider,
    emulator_session_machine_state state, const char *line,
    emulator_session_command_result *out_result)
{
    fprintf(stderr, "debug probe command: %s\n", line);
    provider->submit_line(provider->context, state, line, out_result);
    assert(!out_result->exit_requested);
}

static const char *integration_dll_softpc_test_debug_text(const emulator_session_command_result *result)
{ return result->detail != NULL ? result->detail : result->text; }

static x86_debug_response integration_dll_softpc_test_access(emulator_machine *machine,
    const emulator_machine_debug_lease *lease, x86_debug_request request)
{
    x86_debug_response result;
    assert(integration_dll_softpc_test_execute_x86(machine, lease, &request, &result) == LIB_STATUS_OK);
    return result;
}

static lib_u32 integration_dll_softpc_test_reg(emulator_machine *machine, const emulator_machine_debug_lease *lease,
    lib_u32 id)
{
    return integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_READ_REGISTER, .register_id = id }).value;
}

static void integration_dll_softpc_test_setreg(emulator_machine *machine, const emulator_machine_debug_lease *lease,
    lib_u32 id, lib_u32 value)
{
    (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_WRITE_REGISTER, .register_id = id, .address = value });
}

static void integration_dll_softpc_test_memory_word(emulator_machine *machine, const emulator_machine_debug_lease *lease,
    lib_u32 address, lib_u32 value)
{
    x86_debug_request request = {
        .operation = X86_DEBUG_WRITE_LINEAR, .address = address, .bytes = 4u };
    lib_memory_copy(request.data, &value, 4u);
    (void)integration_dll_softpc_test_access(machine, lease, request);
}

static void integration_dll_softpc_test_ordered_transfers(emulator_machine *machine, const emulator_machine_debug_lease *lease)
{
    x86_debug_request request = { .operation = X86_DEBUG_MOVE_LINEAR,
        .address = 0x2ffcu, .second_address = 0x2ffdu, .bytes = 4u };
    x86_debug_response result;
    assert(integration_dll_softpc_test_access(machine, lease, request).bytes == 4u);
    request.operation = X86_DEBUG_COMPARE_LINEAR;
    result = integration_dll_softpc_test_access(machine, lease, request);
    assert(result.bytes == 4u &&
        !lib_memory_compare(result.data, "\x44\x44\x44\x33\x33\x22\x22\x11", 8u));
    request.second_address = UINT32_MAX;
    assert(integration_dll_softpc_test_execute_x86(machine, lease, &request, &result) == LIB_STATUS_INVALID_ARGUMENT);

    request = (x86_debug_request){ .operation = X86_DEBUG_FILL_LINEAR,
        .address = 0x3ffeu, .bytes = 4u, .data = { 5, 6, 7, 8 } };
    result.value = 0x55u;
    assert(integration_dll_softpc_test_execute_x86(machine, lease, &request, &result) == LIB_STATUS_INVALID_ARGUMENT);
    assert(result.value == 0x55u);
    request.operation = X86_DEBUG_MOVE_LINEAR;
    request.second_address = 0x3000u;
    assert(integration_dll_softpc_test_execute_x86(machine, lease, &request, &result) == LIB_STATUS_INVALID_ARGUMENT);
    request = (x86_debug_request){ .operation = X86_DEBUG_DUMP_LINEAR,
        .address = 0x3000u, .bytes = 4u };
    result = integration_dll_softpc_test_access(machine, lease, request);
    assert(result.bytes == 4u && !lib_memory_compare(result.data, "\x05\x06\x66\x55", 4u));
    request.bytes = 0u;
    assert(integration_dll_softpc_test_execute_x86(machine, lease, &request, &result) == LIB_STATUS_INVALID_ARGUMENT);
    request.bytes = X86_DEBUG_TRANSFER_BYTES + 1u;
    assert(integration_dll_softpc_test_execute_x86(machine, lease, &request, &result) == LIB_STATUS_INVALID_ARGUMENT);
    request.address = UINT32_MAX;
    request.bytes = 2u;
    assert(integration_dll_softpc_test_execute_x86(machine, lease, &request, &result) == LIB_STATUS_INVALID_ARGUMENT);
    integration_dll_softpc_test_memory_word(machine, lease, 0x3ffcu, 0x12345678u);
}

static void integration_dll_softpc_test_synchronous_access(emulator_machine *machine, const emulator_machine_debug_lease *lease)
{
    x86_debug_response before = integration_dll_softpc_test_access(machine, lease,
        (x86_debug_request){ .operation = X86_DEBUG_GET_CPU_SNAPSHOT });
    x86_debug_response after;
    const lib_u32 ids[] = { X86_DEBUG_EIP, X86_DEBUG_EFLAGS, X86_DEBUG_CS, X86_DEBUG_SS, X86_DEBUG_DS,
        X86_DEBUG_ES, X86_DEBUG_FS, X86_DEBUG_GS, X86_DEBUG_CR2, X86_DEBUG_CR3 };
    lib_size index;
    lib_u32 old, cr0 = before.cpu.cr0, cr3 = before.cpu.cr3;
    x86_debug_request request = { .operation = X86_DEBUG_READ_REGISTER };
    const struct { lib_size request_size, capacity; } invalid_shapes[] = {
        {0, sizeof(after)}, {sizeof(request) - 1u, sizeof(after)},
        {sizeof(request), 0}, {sizeof(request), sizeof(after) - 1u}
    };
    for (index = 0; index < sizeof(invalid_shapes) / sizeof(invalid_shapes[0]); ++index) {
        lib_size response_size = 99u;
        after.value = 0x55u;
        assert(emulator_machine_debug_execute_with_lease(machine, lease,
            &request, invalid_shapes[index].request_size, &after,
            invalid_shapes[index].capacity, &response_size) == LIB_STATUS_INVALID_ARGUMENT);
        assert(response_size == 0u && after.value == 0x55u);
    }
    request.bytes = X86_DEBUG_BYTES + 1u;
    assert(integration_dll_softpc_test_execute_x86(machine, lease, &request, &after) == LIB_STATUS_INVALID_ARGUMENT);
    assert(after.value == 0x55u);
    for (index = 0; index < sizeof(ids) / sizeof(ids[0]); ++index) {
        old = integration_dll_softpc_test_reg(machine, lease, ids[index]);
        integration_dll_softpc_test_setreg(machine, lease, ids[index], old);
        assert(integration_dll_softpc_test_reg(machine, lease, ids[index]) == old);
    }
    after = integration_dll_softpc_test_access(machine, lease,
        (x86_debug_request){ .operation = X86_DEBUG_GET_CPU_SNAPSHOT });
    assert(lib_memory_compare(&before.cpu, &after.cpu, sizeof(before.cpu)) == 0);
    old = integration_dll_softpc_test_reg(machine, lease, X86_DEBUG_DS);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_DS, 0x1234u);
    after = integration_dll_softpc_test_access(machine, lease,
        (x86_debug_request){ .operation = X86_DEBUG_GET_CPU_SNAPSHOT });
    assert(after.cpu.ds.selector == 0x1234u && after.cpu.ds.base == 0x12340u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_DS, old);
    assert(integration_dll_softpc_test_execute_x86(machine, lease,
        &(x86_debug_request){ .operation = X86_DEBUG_WRITE_REGISTER,
            .register_id = X86_DEBUG_CR0, .address = 0x80000000u }, &after) == LIB_STATUS_INVALID_ARGUMENT);
    assert(integration_dll_softpc_test_reg(machine, lease, X86_DEBUG_CR0) == cr0);
    old = integration_dll_softpc_test_reg(machine, lease, X86_DEBUG_DS);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_CR0, cr0 | 1u);
    assert(integration_dll_softpc_test_execute_x86(machine, lease,
        &(x86_debug_request){ .operation = X86_DEBUG_WRITE_REGISTER,
            .register_id = X86_DEBUG_DS, .address = 0xfff8u }, &after) == LIB_STATUS_INVALID_ARGUMENT);
    assert(integration_dll_softpc_test_reg(machine, lease, X86_DEBUG_DS) == old);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_CR0, cr0);
    old = integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_READ_PORT, .port = 0x21u, .bytes = 1u }).value;
    (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_WRITE_PORT, .port = 0x21u, .bytes = 1u, .address = 0x5au });
    assert(integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_READ_PORT, .port = 0x21u, .bytes = 1u }).value == 0x5au);
    (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_WRITE_PORT, .port = 0x21u, .bytes = 1u, .address = old });
    assert(integration_dll_softpc_test_execute_x86(machine, lease,
        &(x86_debug_request){ .operation = X86_DEBUG_READ_PORT,
            .port = 0x21u, .bytes = 2u }, &after) == LIB_STATUS_INVALID_ARGUMENT);
    /* Disposable page directory/table; all accesses remain on the paused executor. */
    integration_dll_softpc_test_memory_word(machine, lease, 0x10000u, 0x11003u);
    integration_dll_softpc_test_memory_word(machine, lease, 0x11000u + 2u * 4u, 0x30003u);
    integration_dll_softpc_test_memory_word(machine, lease, 0x11000u + 3u * 4u, 0x32003u);
    integration_dll_softpc_test_memory_word(machine, lease, 0x11000u + 4u * 4u, 0u);
    integration_dll_softpc_test_memory_word(machine, lease, 0x30ffcu, 0x11223344u);
    integration_dll_softpc_test_memory_word(machine, lease, 0x32000u, 0x55667788u);
    integration_dll_softpc_test_memory_word(machine, lease, 0x32ffcu, 0x12345678u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_CR3, 0x10000u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_CR0, cr0 | 0x80000001u);
    after = integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_READ_LINEAR, .address = 0x2ffcu, .bytes = 8u });
    assert(after.data[0] == 0x44u && after.data[4] == 0x88u);
    request = (x86_debug_request){ .operation = X86_DEBUG_SEARCH_LINEAR,
        .address = 0x2ffeu, .bytes = 2u, .windows = 3u, .data = {0x11u, 0x88u} };
    assert(integration_dll_softpc_test_access(machine, lease, request).value == 2u);
    request.address = 0x3ffeu;
    request.data[0] = 0x34u;
    request.data[1] = 0x12u;
    after.value = 0x55u;
    assert(integration_dll_softpc_test_execute_x86(machine, lease, &request, &after) == LIB_STATUS_INVALID_ARGUMENT);
    assert(after.value == 0x55u);
    request.windows = 0u;
    assert(integration_dll_softpc_test_execute_x86(machine, lease, &request, &after) == LIB_STATUS_INVALID_ARGUMENT);
    request.windows = X86_DEBUG_SEARCH_WINDOWS + 1u;
    assert(integration_dll_softpc_test_execute_x86(machine, lease, &request, &after) == LIB_STATUS_INVALID_ARGUMENT);
    integration_dll_softpc_test_ordered_transfers(machine, lease);
    integration_dll_softpc_test_memory_word(machine, lease, 0x3000u, 0xaabbccddu);
    assert(integration_dll_softpc_test_execute_x86(machine, lease,
        &(x86_debug_request){ .operation = X86_DEBUG_READ_LINEAR,
            .address = 0x4000u, .bytes = 1u }, &after) == LIB_STATUS_INVALID_ARGUMENT);
    assert(integration_dll_softpc_test_reg(machine, lease, X86_DEBUG_CR2) == before.cpu.cr2);
    assert(integration_dll_softpc_test_execute_x86(machine, lease,
        &(x86_debug_request){ .operation = X86_DEBUG_WRITE_LINEAR,
            .address = 0x3ffcu, .bytes = 8u }, &after) == LIB_STATUS_INVALID_ARGUMENT);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_CR0, cr0);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_CR3, cr3);
    after = integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_READ_LINEAR, .address = 0x32000u, .bytes = 4u });
    assert(after.data[0] == 0xddu && after.data[3] == 0xaau);
    after = integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_READ_LINEAR, .address = 0x32ffcu, .bytes = 4u });
    assert(after.data[0] == 0x78u && after.data[3] == 0x12u); /* No partial write. */
    after = integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_READ_LINEAR, .address = 0x10000u, .bytes = 4u });
    assert(after.data[0] == 3u); /* No accessed/dirty mutation by inspection. */
    assert(integration_dll_softpc_test_execute_x86(machine, lease,
        &(x86_debug_request){ .operation = X86_DEBUG_WRITE_REAL,
            .segment = 0xf000u, .offset = 0xfff0u, .bytes = 1u }, &after) == LIB_STATUS_INVALID_ARGUMENT);
}

static void integration_dll_softpc_test_run_plan(emulator_machine *machine, emulator_machine_debug_lease *lease,
    integration_dll_softpc_test_completions *events, x86_debug_request request, lib_u32 expected_ip,
    lib_u32 expected_count)
{
    x86_debug_response result;
    (void)integration_dll_softpc_test_access(machine, lease, request);
    assert(emulator_machine_resume(machine));
    integration_dll_softpc_test_wait_for(events->running);
    integration_dll_softpc_test_wait_for(events->paused);
    assert(emulator_machine_debug_acquire(machine, lease) == LIB_STATUS_OK);
    result = integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_GET_EXECUTION_RESULT });
    fprintf(stderr, "plan completed IP=%lx count=%lu ready=%d\n",
        (unsigned long)integration_dll_softpc_test_reg(machine, lease, X86_DEBUG_EIP),
        (unsigned long)result.value, result.enabled);
    assert(result.enabled && result.value == expected_count);
    assert(integration_dll_softpc_test_reg(machine, lease, X86_DEBUG_EIP) == expected_ip);
}

static void integration_dll_softpc_test_execution_plans(emulator_machine *machine, emulator_machine_debug_lease *lease,
    integration_dll_softpc_test_completions *events)
{
    x86_debug_request trace = { .operation = X86_DEBUG_SET_EXECUTION_PLAN,
        .execution_kind = X86_DEBUG_EXECUTION_TRACE, .instruction_count = 1u };
    lib_u32 flags = integration_dll_softpc_test_reg(machine, lease, X86_DEBUG_EFLAGS);
    lib_u32 index;
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EFLAGS, 2u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_CS, 0u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_SS, 0u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_ESP, 0x900u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EIP, 0x500u);
    (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_WRITE_LINEAR, .address = 0x500u, .bytes = 7u,
        .data = { 0xb8,1,0,0x40,0x40,0xeb,0xfe } });
    trace.instruction_count = 3u;
    integration_dll_softpc_test_run_plan(machine, lease, events, trace, 0x505u, 3u);
    assert(integration_dll_softpc_test_reg(machine, lease, X86_DEBUG_EAX) == 3u);
    /* Every interrupt-shadow bypass is one retirement, not zero or two. */
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EAX, 0u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EIP, 0x500u);
    (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_WRITE_LINEAR, .address = 0x500u, .bytes = 7u,
        .data = { 0x8e,0xd0,0xfb,0xfa,0x16,0x17,0x90 } });
    trace.instruction_count = 1u;
    for (index = 0x502u; index <= 0x507u; ++index)
        integration_dll_softpc_test_run_plan(machine, lease, events, trace, index, 1u);
    /* IRET retires once; stack/control transfer remains original CPU work. */
    integration_dll_softpc_test_memory_word(machine, lease, 0x900u, 0x580u);
    integration_dll_softpc_test_memory_word(machine, lease, 0x904u, 2u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EIP, 0x570u);
    (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_WRITE_LINEAR, .address = 0x570u, .bytes = 1u,
        .data = { 0xcf } });
    integration_dll_softpc_test_run_plan(machine, lease, events, trace, 0x580u, 1u);
    /* REP is one completed instruction even when it writes four bytes. */
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_ECX, 4u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EDI, 0xa00u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_ES, 0u);
    (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_WRITE_LINEAR, .address = 0x580u, .bytes = 2u,
        .data = { 0xf3,0xaa } });
    integration_dll_softpc_test_run_plan(machine, lease, events, trace, 0x582u, 1u);
    assert(integration_dll_softpc_test_reg(machine, lease, X86_DEBUG_ECX) == 0u);
    /* A fault is not a retirement. Count the handler's first NOP instead. */
    integration_dll_softpc_test_memory_word(machine, lease, 6u * 4u, 0x700u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_ESP, 0x900u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EIP, 0x580u);
    (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_WRITE_LINEAR, .address = 0x580u, .bytes = 2u,
        .data = { 0x0f,0xff } });
    (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_WRITE_LINEAR, .address = 0x700u, .bytes = 2u,
        .data = { 0x90,0x90 } });
    integration_dll_softpc_test_run_plan(machine, lease, events, trace, 0x701u, 1u);
    /* Guest TF still delivers its own INT 1 before the next instruction. */
    integration_dll_softpc_test_memory_word(machine, lease, 4u, 0x700u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EIP, 0x701u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EFLAGS, 0x102u);
    integration_dll_softpc_test_run_plan(machine, lease, events, trace, 0x700u, 1u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EFLAGS, 2u);
    /* A breakpoint stops before its instruction; rearming progresses first. */
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EIP, 0x500u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EAX, 0u);
    (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_WRITE_LINEAR, .address = 0x500u, .bytes = 3u,
        .data = { 0x40,0xeb,0xfd } });
    trace.execution_kind = X86_DEBUG_EXECUTION_BREAK_LINEAR;
    trace.address = 0x501u;
    integration_dll_softpc_test_run_plan(machine, lease, events, trace, 0x501u, 1u);
    trace.execution_kind = X86_DEBUG_EXECUTION_BREAK_REAL;
    trace.segment = 0u;
    trace.offset = 0x501u;
    integration_dll_softpc_test_run_plan(machine, lease, events, trace, 0x501u, 2u);
    assert(integration_dll_softpc_test_reg(machine, lease, X86_DEBUG_EAX) == 2u);
    /* User cancellation cannot later turn an ordinary pause into a debug hit. */
    trace.execution_kind = X86_DEBUG_EXECUTION_BREAK_LINEAR;
    trace.address = 0x800u;
    (void)integration_dll_softpc_test_access(machine, lease, trace);
    assert(emulator_machine_resume(machine));
    integration_dll_softpc_test_wait_for(events->running);
    emulator_machine_debug_cancel(machine);
    assert(emulator_machine_pause(machine));
    integration_dll_softpc_test_wait_for(events->paused);
    assert(emulator_machine_debug_acquire(machine, lease) == LIB_STATUS_OK);
    assert(!integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_GET_EXECUTION_RESULT }).enabled);
    (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_CLEAR_EXECUTION_PLAN });
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EFLAGS, flags);
}

static void integration_dll_softpc_test_command_matrix(emulator_machine *machine, emulator_machine_debug_lease *lease,
    emulator_session_command_provider *provider)
{
    emulator_session_command_result result;
    x86_debug_response bytes;
    const struct { const char *line, *contains; } commands[] = {
        {"e 0:b00 12 34", ""}, {"f 0:b02 b03 56", ""},
        {"m 0:b00 b03 0:b10", ""}, {"c 0:b00 b03 0:b10", ""},
        {"s 0:b10 b13 12 34", "0000:0B10"}, {"d 0:b10 b13", "12 34 56 56"},
        {"xe b20 90 90", ""}, {"xf b22 2 cc", ""}, {"xd b20 4", "90 90 CC CC"},
        {"xm b20 b30 4", ""}, {"xc b20 b30 4", ""},
        {"xs b30 4 90 90", "00000B30"}, {"xd b30 4", "90 90 CC CC"},
        {"xa b40", ""}, {"nop", ""}, {"clc", ""}, {"", ""},
        {"xu b40 2", "CLC"}, {"xr", "EAX=12345678"},
        {"xreg", "EAX=12345678"}, {"xsreg", "CS"}, {"xcreg", "CR0"},
        {"h 1 2", "0003"}, {"v", ""}, {"AB", "41 42"},
        {"xw r b00", ""}, {"xw", "Watch-read"}, {"xw r", "removed"},
        {"xw w b00", ""}, {"xw w", "removed"}, {"xw e b40", ""}, {"xw e", "removed"},
        {"n debug-cli-transfer.bin", ""}, {"w 0:b00", "Writing"},
        {"l 0:b50", ""}, {"d 0:b50 b53", "12 34 56 56"}
    };
    unsigned i;
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EAX, 0x12345678u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EBX, 0u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_ECX, 4u);
    for (i = 0; i < sizeof(commands)/sizeof(commands[0]); ++i) {
        integration_dll_softpc_test_submit(provider, EMULATOR_SESSION_MACHINE_PAUSED, commands[i].line, &result);
        assert(!lib_text_find_substring(integration_dll_softpc_test_debug_text(&result), "failed") && !lib_text_find_substring(integration_dll_softpc_test_debug_text(&result), "unsupported"));
        assert(lib_text_find_substring(integration_dll_softpc_test_debug_text(&result), commands[i].contains));
        assert(result.request == EMULATOR_SESSION_REQUEST_NONE);
    }
    integration_dll_softpc_test_submit(provider, EMULATOR_SESSION_MACHINE_PAUSED, "xf c00 22 41", &result);
    integration_dll_softpc_test_submit(provider, EMULATOR_SESSION_MACHINE_PAUSED, "xs c00 22 41 41", &result);
    assert(lib_text_find_substring(integration_dll_softpc_test_debug_text(&result), "L00000C1E\nL00000C1F\nL00000C20"));
    bytes = integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_READ_LINEAR, .address = 0xb50u, .bytes = 4u });
    assert(lib_memory_compare(bytes.data, "\x12\x34\x56\x56", 4u) == 0);
    assert(remove("debug-cli-transfer.bin") == 0);
    bytes = integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_READ_LINEAR, .address = 0xb40u, .bytes = 2u });
    assert(bytes.data[0] == 0x90 && bytes.data[1] == 0xf8);
    integration_dll_softpc_test_submit(provider, EMULATOR_SESSION_MACHINE_PAUSED, "xd 0 1000", &result);
    assert(result.detail != NULL && lib_text_length(result.detail) > 16384u);
    assert(lib_text_find_substring(result.detail, "L00000FF0") != NULL);
    /* Invalid watch/register/plan requests cannot dispatch execution. */
    integration_dll_softpc_test_submit(provider, EMULATOR_SESSION_MACHINE_PAUSED, "xw w nonsense", &result);
    assert(result.request == EMULATOR_SESSION_REQUEST_NONE);
    assert(!integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_GET_WATCH, .watch_kind = X86_DEBUG_WATCH_WRITE }).enabled);
    {
        lib_u32 ip = integration_dll_softpc_test_reg(machine, lease, X86_DEBUG_EIP);
        integration_dll_softpc_test_submit(provider, EMULATOR_SESSION_MACHINE_PAUSED, "g 0:800 nonsense", &result);
        assert(result.request == EMULATOR_SESSION_REQUEST_NONE);
        assert(integration_dll_softpc_test_reg(machine, lease, X86_DEBUG_EIP) == ip);
        integration_dll_softpc_test_submit(provider, EMULATOR_SESSION_MACHINE_PAUSED, "t 0:800 nonsense", &result);
        assert(result.request == EMULATOR_SESSION_REQUEST_NONE);
        assert(integration_dll_softpc_test_reg(machine, lease, X86_DEBUG_EIP) == ip);
        integration_dll_softpc_test_submit(provider, EMULATOR_SESSION_MACHINE_PAUSED, "t 0:800 0", &result);
        assert(result.request == EMULATOR_SESSION_REQUEST_NONE);
        assert(integration_dll_softpc_test_reg(machine, lease, X86_DEBUG_EIP) == ((ip & 0xffff0000u) | 0x800u));
        integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EIP, ip);
    }
    assert(integration_dll_softpc_test_execute_x86(machine, lease,
        &(x86_debug_request){ .operation = X86_DEBUG_SET_WATCH,
            .watch_kind = (x86_debug_watch_kind)3 }, &bytes) == LIB_STATUS_INVALID_ARGUMENT);
}

static void integration_dll_softpc_test_watchpoints(emulator_machine *machine, emulator_machine_debug_lease *lease,
    integration_dll_softpc_test_completions *events, emulator_session_command_provider *provider)
{
    x86_debug_response value;
    emulator_session_command_result output;
    unsigned kind;
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_CS, 0u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_DS, 0u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EFLAGS, 2u);
    /* word store, word load, loop. Watch the SECOND byte to prove overlap. */
    (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_WRITE_LINEAR, .address = 0x800u, .bytes = 11u,
        .data = { 0xc7,0x06,0x00,0x0a,0x34,0x12,0xa1,0x00,0x0a,0xeb,0xf5 } });
    for (kind = 0u; kind < 3u; ++kind) {
        lib_u32 target = kind == X86_DEBUG_WATCH_EXECUTE ? 0x806u : 0xa01u;
        integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EIP, 0x800u);
        (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
            .operation = X86_DEBUG_CLEAR_EXECUTION_PLAN });
        value = integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
            .operation = X86_DEBUG_SET_WATCH, .watch_kind = kind, .address = target });
        assert(value.enabled && value.value == target);
        value = integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
            .operation = X86_DEBUG_GET_WATCH, .watch_kind = kind });
        assert(value.enabled && value.value == target);
        /* Inspection and debugger writes cannot self-trigger the watch. */
        integration_dll_softpc_test_memory_word(machine, lease, 0xa00u, 0u);
        (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
            .operation = X86_DEBUG_READ_LINEAR, .address = 0xa00u, .bytes = 2u });
        assert(!integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
            .operation = X86_DEBUG_GET_EXECUTION_RESULT }).enabled);
        integration_dll_softpc_test_submit(provider, EMULATOR_SESSION_MACHINE_PAUSED, "g", &output);
        assert(output.request == EMULATOR_SESSION_REQUEST_RESUME);
        assert(emulator_machine_resume(machine));
        integration_dll_softpc_test_wait_for(events->running);
        provider->note_runtime(provider->context, EMULATOR_SESSION_MACHINE_PAUSED,
            EMULATOR_SESSION_MACHINE_RUNNING, &output);
        integration_dll_softpc_test_wait_for(events->paused);
        assert(emulator_machine_debug_acquire(machine, lease) == LIB_STATUS_OK);
        value = integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
            .operation = X86_DEBUG_GET_EXECUTION_RESULT });
        assert(value.enabled && value.observation.watch_hit);
        assert(value.observation.watch_kind == kind && value.observation.watch_address == target);
        assert(integration_dll_softpc_test_reg(machine, lease, X86_DEBUG_EIP) == (kind == 0u ? 0x809u : 0x806u));
        if (kind < 2u) {
            assert(value.observation.count == 1u);
            assert(value.observation.accesses[0].data == 0x1234u);
            assert(value.observation.accesses[0].bytes == 2u);
        }
        provider->note_runtime(provider->context, EMULATOR_SESSION_MACHINE_RUNNING,
            EMULATOR_SESSION_MACHINE_PAUSED, &output);
        assert(lib_text_find_substring(integration_dll_softpc_test_debug_text(&output), "Watch-") && lib_text_find_substring(integration_dll_softpc_test_debug_text(&output), " hit:"));
        assert(output.request == EMULATOR_SESSION_REQUEST_NONE);
        if (kind == X86_DEBUG_WATCH_EXECUTE) {
            /* T from the just-hit execute watch must execute, not re-hit. */
            integration_dll_softpc_test_run_plan(machine, lease, events, (x86_debug_request){
                .operation = X86_DEBUG_SET_EXECUTION_PLAN,
                .execution_kind = X86_DEBUG_EXECUTION_TRACE,
                .instruction_count = 1u }, 0x809u, 1u);
            assert(!integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
                .operation = X86_DEBUG_GET_EXECUTION_RESULT }).observation.watch_hit);
        }
        (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
            .operation = X86_DEBUG_CLEAR_WATCH, .watch_kind = kind });
        assert(!integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
            .operation = X86_DEBUG_GET_WATCH, .watch_kind = kind }).enabled);
    }
    /* A non-overlapping watch must not stop the first store; trace does. */
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EIP, 0x800u);
    (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_SET_WATCH, .watch_kind = X86_DEBUG_WATCH_WRITE,
        .address = 0xa02u });
    integration_dll_softpc_test_run_plan(machine, lease, events, (x86_debug_request){
        .operation = X86_DEBUG_SET_EXECUTION_PLAN,
        .execution_kind = X86_DEBUG_EXECUTION_TRACE, .instruction_count = 1u }, 0x806u, 1u);
    value = integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_GET_EXECUTION_RESULT });
    assert(!value.observation.watch_hit && value.observation.count == 1u);
    integration_dll_softpc_test_submit(provider, EMULATOR_SESSION_MACHINE_PAUSED, "xw u", &output);
    assert(lib_text_find_substring(integration_dll_softpc_test_debug_text(&output), "All watch points removed"));
    /* XT receives its observation through the same copied result, not a sink. */
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EIP, 0x800u);
    integration_dll_softpc_test_submit(provider, EMULATOR_SESSION_MACHINE_PAUSED, "xt", &output);
    assert(output.request == EMULATOR_SESSION_REQUEST_RESUME);
    assert(emulator_machine_resume(machine)); integration_dll_softpc_test_wait_for(events->running); integration_dll_softpc_test_wait_for(events->paused);
    provider->note_runtime(provider->context, EMULATOR_SESSION_MACHINE_RUNNING,
        EMULATOR_SESSION_MACHINE_PAUSED, &output);
    assert(lib_text_find_substring(integration_dll_softpc_test_debug_text(&output), "Write: Lin=00000a00"));
    assert(emulator_machine_debug_acquire(machine, lease) == LIB_STATUS_OK);
}

static void integration_dll_softpc_test_access_boundaries(emulator_machine *machine, emulator_machine_debug_lease *lease,
    integration_dll_softpc_test_completions *events)
{
    x86_debug_request trace = {
        .operation = X86_DEBUG_SET_EXECUTION_PLAN,
        .execution_kind = X86_DEBUG_EXECUTION_TRACE, .instruction_count = 1u };
    x86_debug_response value;
    /* Byte and dword operands; implicit stack; reverse-buffer x87 qword. */
    const unsigned char program[] = {
        0xa0,0x00,0x0a, 0x66,0xa1,0x00,0x0a, 0xa2,0x04,0x0a,
        0x66,0xa3,0x04,0x0a, 0x50,0x58, 0xdb,0xe3, 0xdf,0x2e,0x00,0x0a,
        0xdf,0x3e,0x10,0x0a,
        0xa0,0,0, 0xa1,0,0 };
    const unsigned ends[] = {3,7,10,14,15,16,18,22,26,29,32,36,39};
    const unsigned widths[] = {1,4,1,4,2,2,0,8,8,1,2,4,2};
    unsigned i;
    x86_debug_request write = { .operation = X86_DEBUG_WRITE_LINEAR,
        .address = 0x800u, .bytes = sizeof(program) };
    lib_memory_copy(write.data, program, sizeof(program));
    (void)integration_dll_softpc_test_access(machine, lease, write);
    (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_WRITE_LINEAR, .address = 0x800u + sizeof(program),
        .bytes = 7u, .data = {0x66,0xa1,0,0, 0xa1,0,0x0a} });
    /* Exactly representable: check both operand observation and integer roundtrip. */
    integration_dll_softpc_test_memory_word(machine, lease, 0xa00u, 0x1234u);
    integration_dll_softpc_test_memory_word(machine, lease, 0xa04u, 0u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EIP, 0x800u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_SS, 0u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_ESP, 0x900u);
    for (i = 0; i < sizeof(ends)/sizeof(ends[0]); ++i) {
        integration_dll_softpc_test_run_plan(machine, lease, events, trace, 0x800u + ends[i], 1u);
        value = integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
            .operation = X86_DEBUG_GET_EXECUTION_RESULT });
        assert(value.observation.count == (widths[i] ? 1u : 0u));
        if (!widths[i]) continue;
        assert(value.observation.accesses[0].bytes == widths[i]);
        if (i >= 9u && i <= 11u) assert(value.observation.accesses[0].linear == 0u);
        if (i == 7u)
            assert(value.observation.accesses[0].data == 0x0000123400001234ull);
        if (i == 8u) {
            lib_u64 stored;
            x86_debug_response bytes = integration_dll_softpc_test_access(machine, lease,
                (x86_debug_request){ .operation = X86_DEBUG_READ_LINEAR,
                    .address = 0xa10u, .bytes = 8u });
            lib_memory_copy(&stored, bytes.data, sizeof(stored));
            /* Both the observation and arithmetic must preserve this exact integer. */
            assert(value.observation.accesses[0].data == stored);
            assert(stored == 0x0000123400001234ull);
        }
    }
    /* Observation capacity never limits watch matching: hit byte 39. */
    (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_WRITE_LINEAR, .address = 0x800u,
        .bytes = 2u, .data = {0xf3,0xaa} });
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EIP, 0x800u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_ES, 0u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EDI, 0xa00u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_ECX, 40u);
    (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_SET_WATCH,
        .watch_kind = X86_DEBUG_WATCH_WRITE, .address = 0xa27u });
    integration_dll_softpc_test_run_plan(machine, lease, events, trace, 0x802u, 1u);
    value = integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_GET_EXECUTION_RESULT });
    assert(value.observation.truncated && value.observation.count == 32u);
    assert(value.observation.watch_hit && value.observation.watch_address == 0xa27u);
    (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_CLEAR_WATCH, .watch_kind = X86_DEBUG_WATCH_WRITE });
    /* #UD's internal exception stack writes are not a completed instruction. */
    integration_dll_softpc_test_memory_word(machine, lease, 24u, 0x700u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_ESP, 0x900u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EIP, 0x800u);
    (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_WRITE_LINEAR, .address = 0x800u,
        .bytes = 2u, .data = {0x0f,0xff} });
    (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_SET_WATCH,
        .watch_kind = X86_DEBUG_WATCH_WRITE, .address = 0x8ffu });
    integration_dll_softpc_test_run_plan(machine, lease, events, trace, 0x701u, 1u);
    value = integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_GET_EXECUTION_RESULT });
    assert(!value.observation.watch_hit && value.observation.count == 0u);
    emulator_machine_debug_cancel(machine);
    /* Synchronous query is ordered after cancel on the same executor. */
    assert(!integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_GET_WATCH,
        .watch_kind = X86_DEBUG_WATCH_WRITE }).enabled);
}

static void integration_dll_softpc_test_x87_values(emulator_machine *machine, emulator_machine_debug_lease *lease,
    integration_dll_softpc_test_completions *events)
{
    /* Real instructions on the existing executor; no host FP oracle or media writes. */
    static const struct {
        unsigned char opcode, load, store, bytes;
        unsigned char value[10];
    } formats[] = {
        {0xd9,0x06,0x1e,4, {0,0,0xc0,0x3f}}, /* FLD/FSTP single +1.5 */
        {0xd9,0x06,0x1e,4, {0,0,0xc0,0xbf}}, /* -1.5 */
        {0xdd,0x06,0x1e,8, {0,0,0,0,0,0,0xf8,0x3f}}, /* double +1.5 */
        {0xdd,0x06,0x1e,8, {0,0,0,0,0,0,0xf8,0xbf}},
        {0xdd,0x06,0x1e,8, {0,0,0,0,0,0,0,0}}, /* signed zeros */
        {0xdd,0x06,0x1e,8, {0,0,0,0,0,0,0,0x80}},
        {0xdd,0x06,0x1e,8, {0,0,0,0,0,0,0xf0,0x7f}}, /* infinities */
        {0xdd,0x06,0x1e,8, {0,0,0,0,0,0,0xf0,0xff}},
        {0xdd,0x06,0x1e,8, {0,0,0,0,0,0,0xf8,0x7f}}, /* quiet NaN */
        {0xdb,0x2e,0x3e,10,{0,0,0,0,0,0,0,0xc0,0xff,0x3f}}, /* extended */
        {0xdb,0x2e,0x3e,10,{0,0,0,0,0,0,0,0xc0,0xff,0xbf}},
        {0xdb,0x2e,0x3e,10,{1,0,0,0,0,0,0,0x80,0xff,0x3f}}, /* 1 + 2^-63 */
        {0xdb,0x2e,0x3e,10,{0,0,0,0,0,0,0,0x80,0xff,0x43}}, /* 2^1024 */
        {0xdf,0x2e,0x3e,8, {0x34,0x12,0,0,0x34,0x12,0,0}}, /* integer */
        {0xdf,0x2e,0x3e,8, {0xcc,0xed,0xff,0xff,0xcb,0xed,0xff,0xff}},
        {0xdf,0x26,0x36,10,{0x56,0x34,0x12,0,0,0,0,0,0,0}}, /* packed BCD */
        {0xdf,0x26,0x36,10,{0x56,0x34,0x12,0,0,0,0,0,0,0x80}}
    };
    static const struct { unsigned char modrm; double left, right, expected; } arithmetic[] = {
        {0x06,6.0,2.0,8.0}, {0x0e,6.0,2.0,12.0},
        {0x26,6.0,2.0,4.0}, {0x36,6.0,2.0,3.0},
        /* Characterize the retained double arithmetic limit, not x87 equivalence. */
        {0x06,9007199254740992.0,1.0,0.0}
    };
    x86_debug_request trace = {
        .operation = X86_DEBUG_SET_EXECUTION_PLAN,
        .execution_kind = X86_DEBUG_EXECUTION_TRACE, .instruction_count = 3u };
    x86_debug_request write = { .operation = X86_DEBUG_WRITE_LINEAR };
    unsigned i;
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_CS, 0u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_DS, 0u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EFLAGS, 2u);
    for (i = 0; i < sizeof(formats) / sizeof(formats[0]); ++i) {
        unsigned char program[] = {0xdb,0xe3, formats[i].opcode,formats[i].load,0,0x0a,
            formats[i].opcode,formats[i].store,0x20,0x0a};
        x86_debug_response result;
        write.address = 0xa00u; write.bytes = formats[i].bytes;
        lib_memory_copy(write.data, formats[i].value, write.bytes);
        (void)integration_dll_softpc_test_access(machine, lease, write);
        write.address = 0x800u; write.bytes = sizeof(program);
        lib_memory_copy(write.data, program, sizeof(program));
        (void)integration_dll_softpc_test_access(machine, lease, write);
        integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EIP, 0x800u);
        integration_dll_softpc_test_run_plan(machine, lease, events, trace, 0x800u + sizeof(program), 3u);
        result = integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
            .operation = X86_DEBUG_READ_LINEAR, .address = 0xa20u,
            .bytes = formats[i].bytes });
        assert(lib_memory_compare(result.data, formats[i].value, formats[i].bytes) == 0);
    }
    /* Cross formats so matching load/store layout errors cannot cancel. */
    {
        const unsigned char program[] = {
            0xdb,0xe3, 0xd9,0x06,0,0x0a, 0xdb,0x2e,4,0x0a, 0xde,0xc1,
            0xdf,0x36,0x20,0x0a, 0xdd,0x3e,0x2a,0x0a };
        x86_debug_response result;
        const unsigned char one[10] = {1};
        (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
            .operation = X86_DEBUG_WRITE_LINEAR, .address = 0xa00u, .bytes = 14u,
            .data = {0,0,0xc0,0xbf, 0,0,0,0,0,0,0,0xa0,0,0x40} }); /* -1.5f + 2.5L */
        write.address = 0x800u; write.bytes = sizeof(program);
        lib_memory_copy(write.data, program, sizeof(program));
        (void)integration_dll_softpc_test_access(machine, lease, write);
        integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EIP, 0x800u);
        trace.instruction_count = 6u;
        integration_dll_softpc_test_run_plan(machine, lease, events, trace, 0x800u + sizeof(program), 6u);
        result = integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
            .operation = X86_DEBUG_READ_LINEAR, .address = 0xa20u, .bytes = 12u });
        assert(lib_memory_compare(result.data, one, sizeof(one)) == 0);
        assert((result.data[10] & 0x3fu) == 0u);
    }
    trace.instruction_count = 4u;
    for (i = 0; i < sizeof(arithmetic) / sizeof(arithmetic[0]); ++i) {
        unsigned char program[] = {0xdb,0xe3,0xdd,0x06,0,0x0a,
            0xdc,arithmetic[i].modrm,0x10,0x0a,0xdd,0x1e,0x20,0x0a,
            0xdd,0x1e,0x20,0x0a};
        unsigned length = 14u, instructions = 4u;
        const double operands[] = {arithmetic[i].left,arithmetic[i].right};
        x86_debug_response result;
        double actual;
        if (i == 4u) {
            /* (2^53 + 1) - 2^53 exposes intermediate precision before store. */
            program[10] = 0xdc; program[11] = 0x26;
            program[12] = 0; program[13] = 0x0a;
            length = sizeof(program); instructions = 5u;
        }
        write.bytes = sizeof(double); write.address = 0xa00u;
        lib_memory_copy(write.data, &operands[0], write.bytes);
        (void)integration_dll_softpc_test_access(machine, lease, write);
        write.address = 0xa10u;
        lib_memory_copy(write.data, &operands[1], write.bytes);
        (void)integration_dll_softpc_test_access(machine, lease, write);
        write.address = 0x800u; write.bytes = length;
        lib_memory_copy(write.data, program, write.bytes);
        (void)integration_dll_softpc_test_access(machine, lease, write);
        integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EIP, 0x800u);
        trace.instruction_count = instructions;
        integration_dll_softpc_test_run_plan(machine, lease, events, trace, 0x800u + length, instructions);
        result = integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
            .operation = X86_DEBUG_READ_LINEAR, .address = 0xa20u, .bytes = 8u });
        lib_memory_copy(&actual, result.data, sizeof(actual));
        assert(actual == arithmetic[i].expected);
    }
}

static void integration_dll_softpc_test_x87_rounding(emulator_machine *machine, emulator_machine_debug_lease *lease,
    integration_dll_softpc_test_completions *events)
{
    static const double input[] = {2.5,3.5,-2.5,-3.5,0.5,-0.5,0.25,-0.25,
        32767.0,32768.0,-32768.0,-32769.0,
        2147483647.0,2147483648.0,-2147483648.0,-2147483649.0,
        9223372036854775808.0,-9223372036854775808.0,18446744073709551616.0};
    static const double limit[] = {32768.0,2147483648.0,9223372036854775808.0};
    static const int expected[4][8] = {
        {2,4,-2,-4,0,0,0,0}, {2,3,-3,-4,0,-1,0,-1},
        {3,4,-2,-3,1,0,1,0}, {2,3,-2,-3,0,0,0,0}
    };
    x86_debug_request trace = {
        .operation = X86_DEBUG_SET_EXECUTION_PLAN,
        .execution_kind = X86_DEBUG_EXECUTION_TRACE, .instruction_count = 4u };
    x86_debug_request write = { .operation = X86_DEBUG_WRITE_LINEAR };
    unsigned mode, index, width;
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_CS, 0u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_DS, 0u);
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EFLAGS, 2u);
    for (mode = 0; mode < 4u; ++mode) {
        for (index = 0; index < sizeof(input) / sizeof(input[0]); ++index) {
            for (width = 0; width < 3u; ++width) {
                /* FNINIT; FLDCW; FLD m64; FISTP m16/m32/m64; FNSTSW. */
                unsigned char program[] = {0xdb,0xe3,0xd9,0x2e,0x10,0x0a,
                    0xdd,0x06,0,0x0a,0xdf,0x1e,0x20,0x0a,0xdd,0x3e,0x30,0x0a};
                unsigned bytes = 2u << width, b;
                x86_debug_response result;
                double rounded = index < 8u ? expected[mode][index] : input[index];
                int overflow = rounded < -limit[width] || rounded >= limit[width];
                lib_u64 bits = overflow
                    ? (lib_u64)1u << (8u * bytes - 1u) : (lib_u64)(lib_i64)rounded;
                program[10] = width == 1u ? 0xdb : 0xdf;
                program[11] = width == 2u ? 0x3e : 0x1e;
                write.address = 0xa00u; write.bytes = sizeof(double);
                lib_memory_copy(write.data, &input[index], sizeof(double));
                (void)integration_dll_softpc_test_access(machine, lease, write);
                integration_dll_softpc_test_memory_word(machine, lease, 0xa10u, (unsigned short)(0x37fu | (mode << 10)));
                write.address = 0x800u; write.bytes = sizeof(program);
                lib_memory_copy(write.data, program, sizeof(program));
                (void)integration_dll_softpc_test_access(machine, lease, write);
                integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EIP, 0x800u);
                trace.instruction_count = 5u;
                integration_dll_softpc_test_run_plan(machine, lease, events, trace, 0x800u + sizeof(program), 5u);
                result = integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
                    .operation = X86_DEBUG_READ_LINEAR,
                    .address = 0xa20u, .bytes = bytes });
                for (b = 0; b < bytes; ++b) {
                    if (result.data[b] != (unsigned char)(bits >> (8u * b)))
                        fprintf(stderr, "FIST rounding mode=%u input=%g width=%u byte=%u actual=%02x expected=%02x\n",
                            mode, input[index], bytes, b, result.data[b],
                            (unsigned char)(bits >> (8u * b)));
                    assert(result.data[b] == (unsigned char)(bits >> (8u * b)));
                }
                result = integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
                    .operation = X86_DEBUG_READ_LINEAR,
                    .address = 0xa30u, .bytes = 2u });
                assert((result.data[0] & 1u) == (unsigned)overflow);
            }
        }
    }
}

static void integration_dll_softpc_test_trace_cli(emulator_machine *machine, emulator_machine_debug_lease *lease,
    integration_dll_softpc_test_completions *events, emulator_session_command_provider *provider)
{
    emulator_session_command_result result;
    unsigned index, kind;
    const char *trace_commands[] = { "t 2", "xt 2" };
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EFLAGS, 2u);
    for (kind = 0u; kind < 2u; ++kind) {
        integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EIP, 0x700u);
        integration_dll_softpc_test_submit(provider, EMULATOR_SESSION_MACHINE_PAUSED, trace_commands[kind], &result);
        assert(result.request == EMULATOR_SESSION_REQUEST_RESUME);
        for (index = 0; index < 2u; ++index) {
            assert(emulator_machine_resume(machine));
            integration_dll_softpc_test_wait_for(events->running);
            provider->note_runtime(provider->context, EMULATOR_SESSION_MACHINE_PAUSED,
                EMULATOR_SESSION_MACHINE_RUNNING, &result);
            integration_dll_softpc_test_wait_for(events->paused);
            provider->note_runtime(provider->context, EMULATOR_SESSION_MACHINE_RUNNING,
                EMULATOR_SESSION_MACHINE_PAUSED, &result);
            assert(lib_text_find_substring(integration_dll_softpc_test_debug_text(&result), kind ? "EAX=" : "AX=") != NULL);
            assert((lib_text_find_substring(integration_dll_softpc_test_debug_text(&result), "EIP=") != NULL) == (kind != 0u));
            assert(lib_text_find_substring(result.text, "Machine paused.") != NULL);
            assert(result.request == (index == 0u ? EMULATOR_SESSION_REQUEST_RESUME :
                EMULATOR_SESSION_REQUEST_NONE));
        }
        assert(emulator_machine_debug_acquire(machine, lease) == LIB_STATUS_OK);
        assert(integration_dll_softpc_test_reg(machine, lease, X86_DEBUG_EIP) == 0x702u);
    }
    (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_WRITE_LINEAR, .address = 0x700u,
        .bytes = 3u, .data = {0x40,0xeb,0xfd} });
    integration_dll_softpc_test_setreg(machine, lease, X86_DEBUG_EIP, 0x700u);
    integration_dll_softpc_test_submit(provider, EMULATOR_SESSION_MACHINE_PAUSED, "xg 701 2", &result);
    assert(result.request == EMULATOR_SESSION_REQUEST_RESUME);
    for (index = 0u; index < 2u; ++index) {
        assert(emulator_machine_resume(machine)); integration_dll_softpc_test_wait_for(events->running);
        provider->note_runtime(provider->context, EMULATOR_SESSION_MACHINE_PAUSED,
            EMULATOR_SESSION_MACHINE_RUNNING, &result);
        integration_dll_softpc_test_wait_for(events->paused);
        provider->note_runtime(provider->context, EMULATOR_SESSION_MACHINE_RUNNING,
            EMULATOR_SESSION_MACHINE_PAUSED, &result);
        assert(lib_text_find_substring(integration_dll_softpc_test_debug_text(&result), "instructions executed before the break point."));
        assert(lib_text_find_substring(integration_dll_softpc_test_debug_text(&result), "EAX=") && lib_text_find_substring(integration_dll_softpc_test_debug_text(&result), "EIP=00000701"));
        assert(result.request == (index == 0u ? EMULATOR_SESSION_REQUEST_RESUME :
            EMULATOR_SESSION_REQUEST_NONE));
    }
    assert(emulator_machine_debug_acquire(machine, lease) == LIB_STATUS_OK);
    /* Restore the fault-handler fixture used by the operand tests. */
    (void)integration_dll_softpc_test_access(machine, lease, (x86_debug_request){
        .operation = X86_DEBUG_WRITE_LINEAR, .address = 0x700u,
        .bytes = 2u, .data = {0x90,0x90} });
}

static void integration_dll_softpc_test_check_vm_owner(const char *path)
{
    dll_softpc_machine_options options = { .floppy_path = path,
        .floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY,
        .hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY };
    dll_softpc_machine_options invalid = { .memory_bytes = 1u, .floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY,
        .hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY };
    dll_softpc_machine_vm_driver *first = NULL, *second = NULL;
    emulator_machine_driver driver;
    unsigned int index;
    /* Failure after ownership acquisition must allow a subsequent create. */
    assert(dll_softpc_machine_vm_create(&invalid, &first) == LIB_STATUS_INVALID_ARGUMENT);
    assert(first == NULL);
    for (index = 0u; index < 2u; ++index) {
        assert(dll_softpc_machine_vm_create(&options, &first) == LIB_STATUS_OK);
        assert(dll_softpc_machine_vm_create(&options, &second) == LIB_STATUS_INVALID_STATE);
        assert(second == NULL);
        assert(dll_softpc_machine_vm_destroy(second) == LIB_STATUS_OK); /* Null cleanup must not release the live owner. */
        assert(dll_softpc_machine_vm_create(&invalid, &second) == LIB_STATUS_INVALID_STATE);
        invalid.floppy_mode = (lib_storage_medium_mode)(LIB_STORAGE_MEDIUM_OVERLAY + 1);
        assert(dll_softpc_machine_vm_create(&invalid, &second) == LIB_STATUS_INVALID_ARGUMENT && second == NULL);
        invalid.floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY;
        dll_softpc_machine_vm_driver_describe(NULL, &driver);
        assert(!driver.context && !driver.run && !driver.reset);
        dll_softpc_machine_vm_driver_describe(first, &driver);
        assert(driver.reset(driver.context));
        assert(dll_softpc_machine_vm_destroy(first) == LIB_STATUS_OK);
        first = NULL;
    }
}

static void integration_dll_softpc_test_expect_prompt(const emulator_session_command_result *result, const char *prompt)
{
    assert(result->arm_prompt);
    assert(lib_text_compare(result->prompt, prompt) == 0);
}

static void integration_dll_softpc_test_check_failed_session(emulator_session_command_provider provider)
{
    emulator_session_command_result result = {0};
    const char *rejected[] = { "start", "pause", "resume", "reset", "stop",
        "save state", "load state", "floppy eject",
        "floppy insert overlay debug-commands-smoke.img" };
    for (unsigned index = 0; index < sizeof(rejected) / sizeof(rejected[0]); ++index) {
        integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_ERROR, rejected[index], &result);
        assert(result.request == EMULATOR_SESSION_REQUEST_NONE);
        assert(lib_text_find_substring(result.text, "Machine has failed;") != NULL);
        integration_dll_softpc_test_expect_prompt(&result, "> ");
    }
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_ERROR, "help", &result);
    assert(lib_text_find_substring(result.text, "Control your virtual machine") != NULL);
    provider.submit_line(provider.context, EMULATOR_SESSION_MACHINE_ERROR, "exit", &result);
    assert(result.exit_requested);
}

static void integration_dll_softpc_test_check_inactive_commands(emulator_session_command_provider provider,
    ibmpc_product_context *commands, emulator_machine *machine)
{
    emulator_session_command_result result = {0};
    const emulator_session_machine_state inactive[] = {
        EMULATOR_SESSION_MACHINE_INIT, EMULATOR_SESSION_MACHINE_STOPPED };
    lib_size index;
    /* The monitor begins in INIT. SoftPC load retains its historic
       INIT-as-stopped admission rule; a missing file proves the extension
       does not reject INIT as paused before it reaches file handling. */
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_INIT,
        "load missing-snapshot.spcs", &result);
    assert(lib_text_find_substring(result.text, "Cannot load machine state.") != NULL &&
        result.arm_prompt);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_STOPPED, "floppy eject", &result);
    assert(lib_text_compare(result.text, "Floppy ejected.\r\n") == 0);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_INIT,
        "floppy insert overlay debug-commands-smoke.img", &result);
    assert(lib_text_compare(result.text, "Floppy inserted.\r\n") == 0);
    integration_dll_softpc_test_check_failed_session(provider);
    /* Exercise the actual composed provider, not a second hotkey dispatcher. */
    assert(provider.context == &commands->monitor &&
        provider.open == emulator_product_monitor_provider_open);
    assert(provider.submit_line && provider.reject_line && provider.note_runtime);
    const char *keys[] = {"send-ctrl-alt-del", "send-alt-tab"};
    for (index = 0; index < sizeof(keys) / sizeof(keys[0]); ++index) {
        assert(provider.handle_hotkey(provider.context, EMULATOR_SESSION_MACHINE_PAUSED,
            keys[index], &result) && result.request == EMULATOR_SESSION_REQUEST_NONE);
    }
    assert(provider.handle_hotkey(provider.context, EMULATOR_SESSION_MACHINE_PAUSED,
        "release-window-mouse", &result) && result.request == EMULATOR_SESSION_REQUEST_NONE);
    assert(!provider.handle_hotkey(provider.context, EMULATOR_SESSION_MACHINE_PAUSED,
        NULL, &result));
    for (index = 0u; index < sizeof(inactive) / sizeof(inactive[0]); ++index) {
        integration_dll_softpc_test_submit(&provider, inactive[index], "debug", &result);
        assert(commands->command.debug_active && result.request == EMULATOR_SESSION_REQUEST_NONE);
        integration_dll_softpc_test_expect_prompt(&result, "-");
        integration_dll_softpc_test_submit(&provider, inactive[index], "v", &result);
        integration_dll_softpc_test_expect_prompt(&result, ":");
        provider.reject_line(provider.context, &result);
        integration_dll_softpc_test_expect_prompt(&result, ":");
        integration_dll_softpc_test_submit(&provider, inactive[index], "A", &result);
        assert(lib_text_find_substring(integration_dll_softpc_test_debug_text(&result), "41") != NULL);
        integration_dll_softpc_test_expect_prompt(&result, "-");
        integration_dll_softpc_test_submit(&provider, inactive[index], "?", &result);
        assert(lib_text_find_substring(integration_dll_softpc_test_debug_text(&result), "assemble") != NULL);
        integration_dll_softpc_test_submit(&provider, inactive[index], "r", &result);
        assert(lib_text_find_substring(integration_dll_softpc_test_debug_text(&result), "must be paused") != NULL && commands->command.debug_active);
        integration_dll_softpc_test_submit(&provider, inactive[index], "q", &result);
        assert(!commands->command.debug_active && emulator_machine_state_get(machine) == EMULATOR_MACHINE_STOPPED);
    }
}

int main(void)
{
    const char *path = "debug-commands-smoke.img";
    const char *snapshot_path = "debug-commands-smoke.spcs";
    dll_softpc_machine_options options = { .floppy_path = path,
        .floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY,
        .hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY };
    dll_softpc_machine *product = NULL;
    dll_softpc_machine_vm_driver *adapter = NULL;
    emulator_machine_driver driver = { 0 };
    kvm_base_publisher publisher;
    emulator_machine *machine = NULL;
    ibmpc_product_context commands = { 0 };
    ibmpc_product_extensions extensions = { 0 };
    emulator_session_command_provider provider = { 0 };
    emulator_session_command_result result = { 0 };
    emulator_machine_debug_lease lease;
    x86_debug_response value;
    integration_dll_softpc_test_completions events;
    lib_u32 saved_eax;
    assert(lib_base_sync_event_create(LIB_BASE_SYNC_EVENT_AUTO_RESET, &events.paused) == LIB_STATUS_OK);
    assert(lib_base_sync_event_create(LIB_BASE_SYNC_EVENT_AUTO_RESET, &events.running) == LIB_STATUS_OK);
    assert(lib_base_sync_event_create(LIB_BASE_SYNC_EVENT_AUTO_RESET, &events.stopped) == LIB_STATUS_OK);
    dll_softpc_test_write_idle_sector(path);
    assert(dll_softpc_machine_create(&options, &product) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_vm_driver_create(&adapter, product) == LIB_STATUS_OK);
    dll_softpc_machine_vm_driver_describe(adapter, &driver);
    integration_dll_softpc_test_observed_product = product;
    assert(lib_base_sync_event_create(LIB_BASE_SYNC_EVENT_AUTO_RESET,
        &integration_dll_softpc_test_program_completed) == LIB_STATUS_OK);
    integration_dll_softpc_test_copy_product_frame = driver.copy_frame;
    driver.copy_frame = integration_dll_softpc_test_observe_program;
    assert(kvm_base_publisher_initialize(&publisher) == LIB_STATUS_OK);
    assert(emulator_machine_create(&driver, kvm_base_publisher_output(&publisher),
        &machine) == LIB_STATUS_OK);
    emulator_machine_set_state_sink(machine, integration_dll_softpc_test_note_state, &events);
    assert(dll_softpc_product_configure_extensions(LIB_NULL,
        &extensions) == LIB_STATUS_OK);
    assert(ibmpc_product_initialize(&commands, machine,
        &extensions,
        &provider) == LIB_STATUS_OK);
    integration_dll_softpc_test_check_inactive_commands(provider, &commands, machine);
    assert(emulator_machine_reset(machine));
    integration_dll_softpc_test_wait_for(events.paused);
    provider.note_runtime(provider.context, EMULATOR_SESSION_MACHINE_INIT,
        EMULATOR_SESSION_MACHINE_RESET_COMPLETED, &result);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_PAUSED, "floppy eject", &result);
    assert(lib_text_compare(result.text, "Floppy ejected.\r\n") == 0);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_PAUSED,
        "floppy insert overlay debug-commands-smoke.img", &result);
    assert(lib_text_compare(result.text, "Floppy inserted.\r\n") == 0);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_PAUSED, "debug", &result);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_PAUSED, "r", &result);
    assert(lib_text_find_substring(integration_dll_softpc_test_debug_text(&result), "AX=") != NULL && lib_text_find_substring(integration_dll_softpc_test_debug_text(&result), "failed") == NULL);
    assert(emulator_machine_debug_acquire(machine, &lease) == LIB_STATUS_OK);
    integration_dll_softpc_test_synchronous_access(machine, &lease);
    saved_eax = integration_dll_softpc_test_reg(machine, &lease, X86_DEBUG_EAX);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_PAUSED, "r ax", &result);
    integration_dll_softpc_test_expect_prompt(&result, ":");
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_PAUSED, "1234", &result);
    assert((integration_dll_softpc_test_reg(machine, &lease, X86_DEBUG_EAX) & 0xffffu) == 0x1234u);
    integration_dll_softpc_test_setreg(machine, &lease, X86_DEBUG_EAX, saved_eax);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_PAUSED, "e 0:500 12 34", &result);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_PAUSED, "d 0:500", &result);
    assert(lib_text_find_substring(integration_dll_softpc_test_debug_text(&result), "12 34") != NULL);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_PAUSED, "u f000:fff0", &result);
    assert(lib_text_find_substring(integration_dll_softpc_test_debug_text(&result), "F000:FFF0") != NULL);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_PAUSED, "a 0:510", &result);
    integration_dll_softpc_test_expect_prompt(&result, "0000:0510 ");
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_PAUSED, "nop", &result);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_PAUSED, "", &result);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_PAUSED, "d 0:510", &result);
    assert(lib_text_find_substring(integration_dll_softpc_test_debug_text(&result), "90") != NULL);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_PAUSED, "i 60", &result);
    assert(lib_text_find_substring(integration_dll_softpc_test_debug_text(&result), "unsupported") == NULL && lib_text_find_substring(integration_dll_softpc_test_debug_text(&result), "failed") == NULL);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_PAUSED, "xd ffffffff 1", &result);
    /* With A20 wrapping enabled this is the last ROM byte, not an invalid
     * host pointer. The original SAS bus, not host RAM bounds, decides. */
    assert(lib_text_find_substring(integration_dll_softpc_test_debug_text(&result), "failed") == NULL);
    /* Pause/resume policy does not imply an instruction-fetch boundary. Keep
       this debug fixture in its own non-HLT loop, rather than arbitrary BIOS
       code which may halt before execution_plans clears IF. */
    (void)integration_dll_softpc_test_access(machine, &lease, (x86_debug_request){
        .operation = X86_DEBUG_WRITE_LINEAR, .address = 0x520u, .bytes = 2u,
        .data = { 0xeb, 0xfe } });
    integration_dll_softpc_test_setreg(machine, &lease, X86_DEBUG_CS, 0u);
    integration_dll_softpc_test_setreg(machine, &lease, X86_DEBUG_EIP, 0x520u);
    integration_dll_softpc_test_setreg(machine, &lease, X86_DEBUG_EFLAGS, 2u);
    assert(provider.handle_hotkey(provider.context, EMULATOR_SESSION_MACHINE_PAUSED,
        "pause-toggle", &result));
    assert(commands.command.debug_active && result.request == EMULATOR_SESSION_REQUEST_RESUME);
    assert(emulator_machine_resume(machine));
    integration_dll_softpc_test_wait_for(events.running);
    provider.note_runtime(provider.context, EMULATOR_SESSION_MACHINE_PAUSED,
        EMULATOR_SESSION_MACHINE_RUNNING, &result);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_RUNNING, "r", &result);
    assert(lib_text_find_substring(integration_dll_softpc_test_debug_text(&result), "must be paused") != NULL && commands.command.debug_active);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_RUNNING, "q", &result);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_RUNNING, "debug", &result);
    assert(commands.command.debug_active && emulator_machine_state_get(machine) == EMULATOR_MACHINE_RUNNING);
    assert(provider.handle_hotkey(provider.context, EMULATOR_SESSION_MACHINE_RUNNING,
        "pause-toggle", &result));
    assert(result.request == EMULATOR_SESSION_REQUEST_PAUSE);
    assert(emulator_machine_pause(machine));
    integration_dll_softpc_test_wait_for(events.paused);
    provider.note_runtime(provider.context, EMULATOR_SESSION_MACHINE_RUNNING,
        EMULATOR_SESSION_MACHINE_PAUSED, &result);
    assert(integration_dll_softpc_test_execute_x86(machine, &lease,
        &(x86_debug_request){0}, &value) == LIB_STATUS_INVALID_STATE);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_PAUSED, "r", &result);
    assert(lib_text_find_substring(integration_dll_softpc_test_debug_text(&result), "AX=") != NULL);
    assert(emulator_machine_debug_acquire(machine, &lease) == LIB_STATUS_OK);
    /* mov word [0600],1234; mov word [0602],5678; jmp $ */
    assert(integration_dll_softpc_test_reg(machine, &lease, X86_DEBUG_CS) == 0u);
    assert(integration_dll_softpc_test_reg(machine, &lease, X86_DEBUG_EIP) == 0x520u);
    assert(integration_dll_softpc_test_access(machine, &lease, (x86_debug_request){
        .operation = X86_DEBUG_READ_PORT, .port = 0x3f7u, .bytes = 1u }).value & 0x80u);
    integration_dll_softpc_test_execution_plans(machine, &lease, &events);
    integration_dll_softpc_test_command_matrix(machine, &lease, &provider);
    integration_dll_softpc_test_trace_cli(machine, &lease, &events, &provider);
    integration_dll_softpc_test_watchpoints(machine, &lease, &events, &provider);
    integration_dll_softpc_test_access_boundaries(machine, &lease, &events);
    integration_dll_softpc_test_x87_values(machine, &lease, &events);
    integration_dll_softpc_test_x87_rounding(machine, &lease, &events);
    (void)integration_dll_softpc_test_access(machine, &lease, (x86_debug_request){
        .operation = X86_DEBUG_SET_WATCH, .watch_kind = X86_DEBUG_WATCH_READ,
        .address = 0xa00u });
    (void)integration_dll_softpc_test_access(machine, &lease, (x86_debug_request){
        .operation = X86_DEBUG_SET_EXECUTION_PLAN,
        .execution_kind = X86_DEBUG_EXECUTION_BREAK_LINEAR, .address = 0x12345678u });
    assert(emulator_machine_reset(machine));
    integration_dll_softpc_test_wait_for(events.paused);
    provider.note_runtime(provider.context, EMULATOR_SESSION_MACHINE_PAUSED,
        EMULATOR_SESSION_MACHINE_RESET_COMPLETED, &result);
    assert(emulator_machine_debug_acquire(machine, &lease) == LIB_STATUS_OK);
    assert(!integration_dll_softpc_test_access(machine, &lease, (x86_debug_request){
        .operation = X86_DEBUG_GET_EXECUTION_RESULT }).enabled);
    assert(!integration_dll_softpc_test_access(machine, &lease, (x86_debug_request){
        .operation = X86_DEBUG_GET_WATCH, .watch_kind = X86_DEBUG_WATCH_READ }).enabled);
    (void)integration_dll_softpc_test_access(machine, &lease, (x86_debug_request){
        .operation = X86_DEBUG_WRITE_REAL, .offset = 0x520u, .bytes = 14u,
        .data = { 0xc7,0x06,0x00,0x06,0x34,0x12,0xc7,0x06,0x02,0x06,0x78,0x56,0xeb,0xfe } });
    integration_dll_softpc_test_memory_word(machine, &lease, 0x600u, 0u);
    integration_dll_softpc_test_setreg(machine, &lease, X86_DEBUG_DS, 0u);
    integration_dll_softpc_test_setreg(machine, &lease, X86_DEBUG_CS, 0u);
    integration_dll_softpc_test_setreg(machine, &lease, X86_DEBUG_EIP, 0x520u);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_PAUSED, "g", &result);
    assert(result.request == EMULATOR_SESSION_REQUEST_RESUME && commands.command.debug_active);
    assert(emulator_machine_resume(machine));
    integration_dll_softpc_test_wait_for(events.running);
    integration_dll_softpc_test_wait_for(integration_dll_softpc_test_program_completed);
    provider.note_runtime(provider.context, EMULATOR_SESSION_MACHINE_PAUSED,
        EMULATOR_SESSION_MACHINE_RUNNING, &result);
    assert(emulator_machine_stop(machine));
    integration_dll_softpc_test_wait_for(events.stopped);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_STOPPED, "q", &result);
    integration_dll_softpc_test_expect_prompt(&result, "> ");
    /* Product commands use the actual provider, Emulator rendezvous and VM
       archive; only the test owns these two disposable files. */
    assert(emulator_machine_start(machine));
    integration_dll_softpc_test_wait_for(events.running);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_RUNNING,
        "save debug-commands-smoke.spcs", &result);
    assert(result.arm_prompt &&
        lib_text_find_substring(result.text, "Machine saved and paused.") != NULL);
    integration_dll_softpc_test_wait_for(events.paused);
    provider.note_runtime(provider.context, EMULATOR_SESSION_MACHINE_RUNNING,
        EMULATOR_SESSION_MACHINE_PAUSED, &result);
    integration_dll_softpc_test_expect_prompt(&result, "> ");
    /* A second save must capture paused edits, not reuse the first image. */
    assert(emulator_machine_debug_acquire(machine, &lease) == LIB_STATUS_OK);
    (void)integration_dll_softpc_test_access(machine, &lease, (x86_debug_request){
        .operation = X86_DEBUG_WRITE_REAL, .offset = 0x520u, .bytes = 2u,
        .data = {0xeb, 0xfe} });
    integration_dll_softpc_test_setreg(machine, &lease, X86_DEBUG_CS, 0u);
    integration_dll_softpc_test_setreg(machine, &lease, X86_DEBUG_EIP, 0x520u);
    integration_dll_softpc_test_setreg(machine, &lease, X86_DEBUG_EAX, 0x2468ace0u);
    integration_dll_softpc_test_memory_word(machine, &lease, 0x680u, 0x13579bdfu);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_PAUSED,
        "save debug-commands-smoke.spcs", &result);
    integration_dll_softpc_test_expect_prompt(&result, "> ");
    assert(lib_text_find_substring(result.text, "Machine saved and paused.") != NULL);
    assert(emulator_machine_stop(machine));
    integration_dll_softpc_test_wait_for(events.stopped);
    provider.note_runtime(provider.context, EMULATOR_SESSION_MACHINE_PAUSED,
        EMULATOR_SESSION_MACHINE_STOPPED, &result);
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_STOPPED,
        "load missing-snapshot.spcs", &result);
    assert(lib_text_find_substring(result.text, "Cannot load machine state.") != NULL &&
        result.arm_prompt);
    /* A valid initial load reaches the actual Emulator state reader and
       preserves its established paused completion. */
    integration_dll_softpc_test_submit(&provider, EMULATOR_SESSION_MACHINE_INIT,
        "load debug-commands-smoke.spcs", &result);
    assert(result.arm_prompt &&
        lib_text_find_substring(result.text, "Machine loaded and paused.") != NULL);
    integration_dll_softpc_test_wait_for(events.paused);
    provider.note_runtime(provider.context, EMULATOR_SESSION_MACHINE_STOPPED,
        EMULATOR_SESSION_MACHINE_PAUSED, &result);
    /* The successful load already owns its completion and prompt. The queued
       STOPPED-to-PAUSED fact must not publish a second monitor transaction. */
    assert(!result.arm_prompt && result.text[0] == '\0');
    assert(emulator_machine_debug_acquire(machine, &lease) == LIB_STATUS_OK);
    assert(integration_dll_softpc_test_reg(machine, &lease, X86_DEBUG_EAX) == 0x2468ace0u);
    {
        x86_debug_response saved = integration_dll_softpc_test_access(machine, &lease, (x86_debug_request){
            .operation = X86_DEBUG_READ_LINEAR, .address = 0x680u, .bytes = 4u });
        assert(saved.data[0] == 0xdf && saved.data[1] == 0x9b &&
            saved.data[2] == 0x57 && saved.data[3] == 0x13);
    }
    assert(emulator_machine_resume(machine));
    integration_dll_softpc_test_wait_for(events.running);
    provider.note_runtime(provider.context, EMULATOR_SESSION_MACHINE_PAUSED,
        EMULATOR_SESSION_MACHINE_RUNNING, &result);
    assert(emulator_machine_stop(machine));
    integration_dll_softpc_test_wait_for(events.stopped);
    provider.note_runtime(provider.context, EMULATOR_SESSION_MACHINE_RUNNING,
        EMULATOR_SESSION_MACHINE_STOPPED, &result);
    ibmpc_product_dispose(&commands);
    emulator_machine_destroy(machine);
    kvm_base_publisher_dispose(&publisher);
    dll_softpc_machine_vm_driver_destroy(adapter);
    dll_softpc_machine_destroy(product);
    integration_dll_softpc_test_check_vm_owner(path);
    assert(remove(snapshot_path) == 0);
    assert(remove(path) == 0);
    lib_base_sync_event_destroy(events.paused);
    lib_base_sync_event_destroy(events.running);
    lib_base_sync_event_destroy(events.stopped);
    lib_base_sync_event_destroy(integration_dll_softpc_test_program_completed);
    puts("debug commands: four-state CLI, real registers/memory, CAP and errors passed");
    return 0;
}
