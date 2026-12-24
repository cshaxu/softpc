#include "processor_fixture.h"
#include "lib/types/memory_interface.h"
#include "compat/ccpu/abi_interface.h"
#include "compat/ccpu/archive_interface.h"
#include "compat/ccpu/lifecycle_interface.h"
#include "insignia.h"
#include "host_def.h"
#include "sas.h"
#undef const
#include <stdio.h>

extern IU8 *c_GetPhyAdd(IU32 address);
extern IU32 CCPU_DR[8];
extern BOOL debug_exception_pending;
extern void reboot(void);
extern void __real_Int1_t(void);
extern void __real_Int1_f(void);
extern void setup_breakpoints(void);
extern void MOV_DR(IU32, IU32);
extern void c_cpu_continue(void);
static lib_u32 app_softpc_machine_test_deliveries, app_softpc_machine_test_first_ip;

/* Observe real #DB delivery; bound the broken repeated-trap case. */
void __wrap_Int1_t(void)
{
    if (++app_softpc_machine_test_deliveries == 1) {
        app_softpc_machine_test_first_ip = c_getEIP();
        __real_Int1_t();
    }
    c_setEIP(0x7500);
    c_cpu_continue();
}

void __wrap_Int1_f(void)
{
    if (++app_softpc_machine_test_deliveries == 1) {
        app_softpc_machine_test_first_ip = c_getEIP();
        __real_Int1_f();
    }
    c_setEIP(0x7500);
    c_cpu_continue();
}

static lib_i32 app_softpc_machine_test_task_case(app_softpc_machine *machine, lib_bool wide,
    lib_bool trap, lib_bool sticky, lib_bool nesting, lib_u32 enable)
{
    lib_u8 jump[] = {nesting ? 0x9a : 0xea, 0, 0, 0x20, 0};
    const lib_u8 task[] = {0xff, 0x06, 0x00, 0x03, 0xe9, 0xf9, 0x01};
    const lib_u8 handler[] = {0xff, 0x06, 0x02, 0x03, 0x66, 0xcf};
    lib_bool expected = (wide && trap) || enable == 2u, ok;
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    sas_disable_20_bit_wrapping();
    lib_memory_set(c_GetPhyAdd(0x10000), 0, 0x4000);
    sas_storedw(0x10008, 0x0000ffff); sas_storedw(0x1000c, 0x00009b00);
    sas_storedw(0x10010, 0x0000ffff); sas_storedw(0x10014, 0x00009300);
    sas_storedw(0x10018, 0x10000067); sas_storedw(0x1001c, 0x00008b01);
    sas_storedw(0x10020, wide ? 0x30000067 : 0x3000002b);
    sas_storedw(0x10024, wide ? 0x00008901 : 0x00008101);
    c_setGDT_BASE_LIMIT(0x10000, 0x27);
    sas_storedw(0x12008, 0x00087400); sas_storedw(0x1200c, 0x00008e00);
    c_setIDT_BASE_LIMIT(0x12000, 15);
    if (wide) {
        sas_storedw(0x13020, 0x7300); sas_storedw(0x13024, 2);
        sas_storedw(0x13038, 0x9000);
        sas_storew(0x13048, 0x10); sas_storew(0x1304c, 8);
        sas_storew(0x13050, 0x10); sas_storew(0x13054, 0x10);
    } else {
        sas_storew(0x1300e, 0x7300); sas_storew(0x13010, 2);
        sas_storew(0x1301a, 0x9000);
        sas_storew(0x13022, 0x10); sas_storew(0x13024, 8);
        sas_storew(0x13026, 0x10); sas_storew(0x13028, 0x10);
    }
    /* A 286 TSS must not read the 386 T-bit outside its limit. */
    sas_store(0x13064, trap);
    sas_storew(0x300, 0); sas_storew(0x302, 0);
    lib_memory_copy(c_GetPhyAdd(0x7000), jump, sizeof(jump));
    lib_memory_copy(c_GetPhyAdd(0x7300), task, sizeof(task));
    lib_memory_copy(c_GetPhyAdd(0x7400), handler, sizeof(handler));
    sas_storew(0x7500, 0xfeeb);
    c_setCR0(c_getCR0() | 1); c_setCPL(0); c_setEFLAGS(2);
    assert(c_setCS(8) == 0 && c_setSS(0x10) == 0 && c_setDS(0x10) == 0);
    c_setTR_SELECTOR(0x18); c_setTR_BASE_LIMIT_AR(0x11000, 0x67, 0x8b);
    c_setESP(0x9000); c_setEIP(0x7000);
    MOV_DR(0, 0x7300); MOV_DR(7, enable);
    CCPU_DR[6] = sticky ? 0x8000 : 0;
    app_softpc_machine_test_deliveries = app_softpc_machine_test_first_ip = 0;
    assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR,
        0x7500) == APP_SOFTPC_MACHINE_OK);
    ok = app_softpc_machine_test_deliveries == expected && (!expected || app_softpc_machine_test_first_ip == 0x7300) &&
        sas_hw_at(0x300) == 1 && sas_hw_at(0x302) == expected &&
        ((CCPU_DR[6] & 0x8000) != 0) == (sticky || (wide && trap));
    if (!ok) printf("TSS=%u T=%u sticky=%u call=%u deliveries=%u first=%lx task=%u handler=%u: FAIL\n",
        wide ? 32u : 16u, trap, sticky, nesting, app_softpc_machine_test_deliveries, (unsigned long)app_softpc_machine_test_first_ip,
        sas_hw_at(0x300), sas_hw_at(0x302));
    return !ok;
}

static lib_i32 app_softpc_machine_test_breakpoint_case(app_softpc_machine *machine, lib_u32 kind, lib_bool sticky)
{
    const lib_u8 load[] = {0x90, 0xa0, 0x00, 0x03, 0x90, 0xe9, 0xf8, 0x04};
    const lib_u8 divide[] = {0x90, 0xf6, 0x36, 0x00, 0x03, 0x90, 0xe9, 0xf7, 0x04};
    const lib_u8 handler[] = {0xff, 0x06, 0x02, 0x03, 0xcf};
    const lib_u8 fault[] = {0xff, 0x06, 0x04, 0x03, 0x55, 0x89, 0xe5,
        0x83, 0x46, 0x02, 0x04, 0x5d, 0xcf};
    lib_bool ok, expected = kind != 2;
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    c_setCS(0); c_setSS(0); c_setDS(0); c_setESP(0x9000); c_setEIP(0x7000);
    c_setEFLAGS(2); c_setIDT_BASE_LIMIT(0, 0x3ff);
    sas_storedw(0, 0x7420); sas_storedw(4, 0x7400);
    sas_storedw(0x300, 0); sas_storew(0x304, 0);
    lib_memory_copy(c_GetPhyAdd(0x7000), kind == 2 ? divide : load,
        kind == 2 ? sizeof(divide) : sizeof(load));
    lib_memory_copy(c_GetPhyAdd(0x7400), handler, sizeof(handler));
    lib_memory_copy(c_GetPhyAdd(0x7420), fault, sizeof(fault));
    sas_storew(0x7500, 0xfeeb);
    CCPU_DR[0] = kind == 1 ? 0x7001 : 0x300;
    CCPU_DR[7] = kind == 1 ? 1 : 0x30001;
    CCPU_DR[6] = sticky ? 0x8000 : 0;
    if (kind == 3) {
        /* A previous single step must not trigger the code breakpoint early. */
        CCPU_DR[0] = 0x7004;
        CCPU_DR[7] = 1;
        CCPU_DR[6] = 0x4000;
    }
    setup_breakpoints(); app_softpc_machine_test_deliveries = app_softpc_machine_test_first_ip = 0;
    assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR,
        0x7500) == APP_SOFTPC_MACHINE_OK);
    ok = app_softpc_machine_test_deliveries == expected && sas_hw_at(0x302) == expected &&
        sas_hw_at(0x304) == (kind == 2) && (CCPU_DR[6] & 1) != 0 &&
        (!expected || app_softpc_machine_test_first_ip == (kind == 1 ? 0x7001u : 0x7004u));
    if (!ok) printf("breakpoint kind=%u sticky=%u deliveries=%u first=%lx: FAIL\n",
        kind, sticky, app_softpc_machine_test_deliveries, (unsigned long)app_softpc_machine_test_first_ip);
    return !ok;
}

static void app_softpc_machine_test_capture_hit(void *context, unsigned long depth, const softpc_ccpu_entry *entry)
{
    if (c_getEIP() != 0x7004) return;
    assert(depth == 1 && !entry->halted);
    assert(app_softpc_compat_ccpu_archive_capture(context));
}

static int app_softpc_machine_test_deferred_hit(app_softpc_machine *machine)
{
    /* MOV SS,[0300] defers the watched read until after INC AX. */
    const lib_u8 code[] = {0x8e, 0x16, 0, 3, 0x40, 0xe9, 0xf8, 4};
    app_softpc_compat_ccpu_archive image = {0};
    int failed;
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    assert(c_setCS(0) == 0 && c_setDS(0) == 0 && c_setSS(0) == 0);
    c_setEIP(0x7000); c_setESP(0x9000); c_setEAX(0);
    c_setEFLAGS(2); c_setIDT_BASE_LIMIT(0, 0x3ff);
    sas_storedw(4, 0x7500);
    sas_storew(0x300, 0);
    sas_storew(0x7500, 0xfeeb);
    lib_memory_copy(c_GetPhyAdd(0x7000), code, sizeof(code));
    MOV_DR(0, 0x300);
    MOV_DR(7, 0x30001);
    app_softpc_machine_test_deliveries = 0;
    app_softpc_compat_ccpu_lifecycle_observe(app_softpc_machine_test_capture_hit, &image);
    assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0x7500) == APP_SOFTPC_MACHINE_OK);
    app_softpc_compat_ccpu_lifecycle_observe(NULL, NULL);
    failed = app_softpc_machine_test_deliveries != 1 || app_softpc_machine_test_first_ip != 0x7005 || c_getEAX() != 1;
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_compat_ccpu_archive_restore(&image));
    app_softpc_compat_ccpu_archive_dispose(&image);
    app_softpc_machine_test_deliveries = app_softpc_machine_test_first_ip = 0;
    assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0x7500) == APP_SOFTPC_MACHINE_OK);
    return failed || app_softpc_machine_test_deliveries != 1 || app_softpc_machine_test_first_ip != 0x7005 || c_getEAX() != 1;
}

static int app_softpc_machine_test_reset_at_hit(app_softpc_machine *machine)
{
    const lib_u8 store[] = {0xa2, 0, 3, 0xc4, 0xc4, 0xfe};
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    assert(c_setCS(0) == 0 && c_setDS(0) == 0);
    c_setEIP(0x7000);
    c_setEFLAGS(2);
    c_setEAX(0x41);
    sas_store(0x300, 0);
    lib_memory_copy(c_GetPhyAdd(0x7000), store, sizeof(store));
    MOV_DR(0, 0x300);
    MOV_DR(7, 0x30001);
    app_softpc_machine_test_deliveries = 0;
    /* RESET takes priority over the data hit on the retiring store. */
    reboot();
    assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR,
        0xffff0) == APP_SOFTPC_MACHINE_OK);
    return sas_hw_at(0x300) != 0x41 || debug_exception_pending || app_softpc_machine_test_deliveries || c_getEIP() != 0xfff0;
}

static void app_softpc_machine_test_change_instruction(void *context)
{
    app_softpc_test_execution *execution = context;
    x86_debug_request request = { .operation = X86_DEBUG_GET_EXECUTION_RESULT };
    x86_debug_response response;
    assert(app_softpc_machine_debug(&execution->debug,
        &request, &response) == LIB_STATUS_OK);
    if (!response.enabled) return;
    if (c_getEIP() != 0x7000) {
        app_softpc_machine_request_stop(execution->machine);
        return;
    }
    /* Resume on a different instruction with single-step enabled. */
    request.operation = X86_DEBUG_WRITE_REGISTER;
    request.register_id = X86_DEBUG_EIP;
    request.address = 0x7100;
    assert(app_softpc_machine_debug(&execution->debug,
        &request, &response) == LIB_STATUS_OK);
    request.register_id = X86_DEBUG_EFLAGS;
    request.address = 0x102;
    assert(app_softpc_machine_debug(&execution->debug,
        &request, &response) == LIB_STATUS_OK);
    request.operation = X86_DEBUG_SET_EXECUTION_PLAN;
    request.execution_kind = X86_DEBUG_EXECUTION_TRACE;
    request.instruction_count = 1;
    assert(app_softpc_machine_debug(&execution->debug,
        &request, &response) == LIB_STATUS_OK);
    app_softpc_machine_debug_bind(&execution->debug);
}

static int app_softpc_machine_test_debug_refetch(app_softpc_machine *machine)
{
    app_softpc_test_execution execution = { .machine = machine };
    x86_debug_request request = { .operation = X86_DEBUG_SET_EXECUTION_PLAN,
        .execution_kind = X86_DEBUG_EXECUTION_BREAK_LINEAR, .address = 0x7000 };
    x86_debug_response response;
    const IU8 code[] = {0x40, 0xc4, 0xc4, 0xfe}; /* INC AX then exit */
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    assert(c_setCS(0) == 0 && c_setSS(0) == 0);
    c_setESP(0x9000); c_setEIP(0x7000);
    c_setEFLAGS(2); c_setEAX(0); c_setIDT_BASE_LIMIT(0, 0x3ff);
    sas_storedw(4, 0x7400);
    lib_memory_copy(c_GetPhyAdd(0x7000), code + 1, 3);
    lib_memory_copy(c_GetPhyAdd(0x7100), code, sizeof(code));
    lib_memory_copy(c_GetPhyAdd(0x7400), code + 1, 3);
    app_softpc_machine_test_deliveries = app_softpc_machine_test_first_ip = 0;
    assert(app_softpc_machine_debug(&execution.debug, &request, &response) == LIB_STATUS_OK);
    app_softpc_machine_debug_bind(&execution.debug);
    app_softpc_machine_set_executor_callback(machine, app_softpc_machine_test_change_instruction, &execution);
    assert(app_softpc_machine_run(machine) == APP_SOFTPC_MACHINE_OK);
    app_softpc_machine_set_executor_callback(machine, NULL, NULL);
    app_softpc_machine_debug_bind(NULL);
    return c_getEAX() != 1 || app_softpc_machine_test_deliveries != 1 || app_softpc_machine_test_first_ip != 0x7101 || c_getEIP() != 0x7400;
}

static int app_softpc_machine_test_verify_processor(app_softpc_machine *machine)
{
    lib_i32 failures = 0;
    failures += app_softpc_machine_test_breakpoint_case(machine, 3, LIB_FALSE);
    failures += app_softpc_machine_test_deferred_hit(machine);
    failures += app_softpc_machine_test_reset_at_hit(machine);
    failures += app_softpc_machine_test_debug_refetch(machine);
    for (lib_u32 nesting = 0; nesting < 2; ++nesting)
    for (lib_u32 wide = 0; wide < 2; ++wide)
    for (lib_u32 trap = 0; trap < 2; ++trap)
    for (lib_u32 sticky = 0; sticky < 2; ++sticky)
    for (lib_u32 enable = 0; enable < 3; ++enable) {
        if (enable == 2u && trap) continue;
        failures += app_softpc_machine_test_task_case(machine, (lib_bool)wide, (lib_bool)trap,
            (lib_bool)sticky, (lib_bool)nesting, enable);
    }
    for (lib_u32 kind = 0; kind < 3; ++kind)
    for (lib_u32 sticky = 0; sticky < 2; ++sticky)
        failures += app_softpc_machine_test_breakpoint_case(machine, kind, (lib_bool)sticky);
    printf("tss-debug cases=50 failures=%d\n", failures);
    return failures != 0;
}

int main(void)
{
    return app_softpc_machine_test_run_processor_probe("tss-debug.img", 0, app_softpc_machine_test_verify_processor);
}
