#include "processor_fixture.h"
#include "lib/types/memory_interface.h"
#include "compat/ccpu/abi_interface.h"
#include "compat/platform_interface.h"
#include "compat/ccpu/lifecycle_interface.h"
#include "compat/ccpu/snapshot_interface.h"
#include "insignia.h"
#include "host_def.h"
#include "sas.h"
#include "ios.h"
#include "ica.h"
#undef const
#include <setjmp.h>
#include <stdio.h>

extern IU8 *c_GetPhyAdd(IU32 address);
extern void host_set_hw_int(void);
extern IUH host_get_q_calib_val(void);
extern IU32 lin2phy(IU32 address, ISM32 access);
extern void flush_tlb(void);
extern void MOV_TR(IU32, IU32);
extern IU32 CCPU_TR[8];
#ifdef SPC486
extern void INVLPG(IU32 address);
#endif
extern void TakeNpxExceptionInt(void);
extern void DoNpxException(void);
extern IU32 NpxFIP;
extern IBOOL NpxIntrNeeded;
extern void __real_PF(IU16 error, IU16 code);
extern ISM32 __real_ica_intack(IU32 *hook);
extern void __real_do_intrupt(IU16 vector, IBOOL privilege, IBOOL error, IU16 code);
static jmp_buf app_softpc_machine_test_page_fault;
static int app_softpc_machine_test_checking_page, app_softpc_machine_test_checking_ack, app_softpc_machine_test_ack, app_softpc_machine_test_dispatched, app_softpc_machine_test_failures;
static lib_u32 app_softpc_machine_test_ack_count, app_softpc_machine_test_dispatch_count, app_softpc_machine_test_ack_ip;
static IU16 app_softpc_machine_test_fault_error;
#ifdef SPC486
enum { APP_SOFTPC_MACHINE_TEST_PROFILE486 = 1 };
#else
enum { APP_SOFTPC_MACHINE_TEST_PROFILE486 = 0 };
#endif
#define APP_SOFTPC_MACHINE_TEST_CHECK(condition) do { if (!(condition)) { ++app_softpc_machine_test_failures; \
    fprintf(stderr, "SPC%u line %u: %s\n", APP_SOFTPC_MACHINE_TEST_PROFILE486 ? 486 : 386, \
        (unsigned)__LINE__, #condition); } } while (0)

void __wrap_PF(IU16 error, IU16 code)
{
    if (!app_softpc_machine_test_checking_page) { __real_PF(error, code); return; }
    app_softpc_machine_test_fault_error = error;
    longjmp(app_softpc_machine_test_page_fault, 1);
}
ISM32 __wrap_ica_intack(IU32 *hook)
{
    if (app_softpc_machine_test_checking_ack != 1) return __real_ica_intack(hook);
    app_softpc_machine_test_ack_ip = c_getEIP();
    ++app_softpc_machine_test_ack_count;
    *hook = 0;
    return app_softpc_machine_test_ack;
}
void __wrap_do_intrupt(IU16 vector, IBOOL privilege, IBOOL error, IU16 code)
{
    if (!app_softpc_machine_test_checking_ack) { __real_do_intrupt(vector, privilege, error, code); return; }
    ++app_softpc_machine_test_dispatch_count;
    app_softpc_machine_test_dispatched = vector;
}

/* Execute actual opcode dispatch. The #UD vector and successful fall-through
   meet the same DEBUG breakpoint; the exception stack distinguishes them. */
static void app_softpc_machine_test_instruction(app_softpc_machine *machine, const IU8 *bytes, unsigned size)
{
    IU8 *code = c_GetPhyAdd(0x7000);
    IU16 jump = (IU16)(0x100 - size - 3);
    assert(c_setCS(0) == 0 && c_setDS(0) == 0 && c_setSS(0) == 0);
    c_setEIP(0x7000); c_setESP(0x9000); c_setEFLAGS(2);
    lib_memory_copy(code, bytes, size);
    code[size] = 0xe9;
    lib_memory_copy(code + size + 1, &jump, 2);
    code[0x100] = 0xeb; code[0x101] = 0xfe;
    sas_storedw(6 * 4, 0x7100);
    (void)host_get_q_calib_val();
    assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0x7100) == APP_SOFTPC_MACHINE_OK);
    APP_SOFTPC_MACHINE_TEST_CHECK(host_get_q_calib_val() != 0);
    APP_SOFTPC_MACHINE_TEST_CHECK(host_get_q_calib_val() == 0);
    APP_SOFTPC_MACHINE_TEST_CHECK(c_getESP() == (APP_SOFTPC_MACHINE_TEST_PROFILE486 ? 0x9000u : 0x8ffau));
}

static void app_softpc_machine_test_instructions(app_softpc_machine *machine)
{
    const IU8 bswap[] = { 0x66, 0x0f, 0xc8 };
    const IU8 xadd[][4] = { {0x0f, 0xc0, 0xc0}, {0x0f, 0xc1, 0xc0}, {0x66, 0x0f, 0xc1, 0xc0} };
    const IU8 cmpxchg[][4] = { {0x0f, 0xb0, 0xcb}, {0x0f, 0xb1, 0xcb}, {0x66, 0x0f, 0xb1, 0xcb} };
    const IU8 cache[][5] = { {0x0f,0x08}, {0x0f,0x09}, {0x0f,0x01,0x3e,0x00,0x80} };
    c_setEAX(0x12345678);
    app_softpc_machine_test_instruction(machine, bswap, sizeof(bswap));
    APP_SOFTPC_MACHINE_TEST_CHECK(c_getEAX() == (APP_SOFTPC_MACHINE_TEST_PROFILE486 ? 0x78563412u : 0x12345678u));
    for (unsigned width = 0; width < 3; ++width) {
        IU32 mask = width == 2 ? 0xfffffffful : (width == 1 ? 0xfffful : 0xfful);
        unsigned size = width == 2 ? 4 : 3;
        c_setEAX(0x12345678);
        app_softpc_machine_test_instruction(machine, xadd[width], size);
        APP_SOFTPC_MACHINE_TEST_CHECK(c_getEAX() == (APP_SOFTPC_MACHINE_TEST_PROFILE486 ? ((0x12345678ul & ~mask) | (0x2468acf0ul & mask)) : 0x12345678ul));
        IU8 distinct[4];
        lib_memory_copy(distinct, xadd[width], size);
        distinct[size - 1] = 0xc8; /* XADD accumulator, count register */
        c_setEAX(7); c_setECX(4);
        app_softpc_machine_test_instruction(machine, distinct, size);
        APP_SOFTPC_MACHINE_TEST_CHECK(c_getEAX() == (APP_SOFTPC_MACHINE_TEST_PROFILE486 ? 11u : 7u));
        APP_SOFTPC_MACHINE_TEST_CHECK(c_getECX() == (APP_SOFTPC_MACHINE_TEST_PROFILE486 ? 7u : 4u));
        IU8 memory[] = { 0x66, 0x0f, width == 0 ? 0xc0 : 0xc1, 0x0e, 0x00, 0x80 };
        sas_storedw(0x8000, 7); c_setECX(4);
        app_softpc_machine_test_instruction(machine, memory + (width == 2 ? 0 : 1), width == 2 ? 6 : 5);
        APP_SOFTPC_MACHINE_TEST_CHECK(sas_dw_at(0x8000) == (APP_SOFTPC_MACHINE_TEST_PROFILE486 ? 11u : 7u));
        APP_SOFTPC_MACHINE_TEST_CHECK(c_getECX() == (APP_SOFTPC_MACHINE_TEST_PROFILE486 ? 7u : 4u));
        for (unsigned equal = 0; equal < 2; ++equal) {
            c_setEAX(equal ? 0x12345678 : 0x87654321);
            c_setEBX(0x12345678); c_setECX(0xabcdef01);
            app_softpc_machine_test_instruction(machine, cmpxchg[width], size);
            APP_SOFTPC_MACHINE_TEST_CHECK(c_getEBX() == (APP_SOFTPC_MACHINE_TEST_PROFILE486 && equal ? ((0x12345678ul & ~mask) | (0xabcdef01ul & mask)) : 0x12345678ul));
            if (APP_SOFTPC_MACHINE_TEST_PROFILE486) APP_SOFTPC_MACHINE_TEST_CHECK(((c_getEFLAGS() >> 6) & 1) == equal);
        }
    }
    for (unsigned i = 0; i < 3; ++i) app_softpc_machine_test_instruction(machine, cache[i], i == 2 ? 5 : 2);
    c_setEFLAGS(0x40002);
    APP_SOFTPC_MACHINE_TEST_CHECK(!!(c_getEFLAGS() & 0x40000) == APP_SOFTPC_MACHINE_TEST_PROFILE486);
    c_setEFLAGS(2);
}

static void app_softpc_machine_test_descriptor(IU32 address, IU32 base, IU8 access, IU8 flags)
{
    sas_storedw(address, 0xffffu | (base << 16));
    sas_storedw(address + 4, ((base >> 16) & 0xffu) |
        ((IU32)access << 8) | 0xf0000u | ((IU32)flags << 16) | (base & 0xff000000u));
}

static void app_softpc_machine_test_privilege_gates(app_softpc_machine *machine)
{
    /* TSS supplies the whole new ESP; SS.B controls subsequent push addresses.
       Distinct high halves expose a partial load even when frame bytes match. */
    for (unsigned interrupt = 0; interrupt < 2; ++interrupt)
    for (unsigned tss32 = 0; tss32 < 2; ++tss32)
    for (unsigned gate32 = 0; gate32 < 2; ++gate32)
    for (unsigned stack32 = 0; stack32 < 2; ++stack32) {
        IU32 new_sp = tss32 ? 0x28000 : 0x8000;
        IU32 width = gate32 ? 4 : 2, mask = gate32 ? 0xfffffffful : 0xffff;
        IU32 expected = new_sp - (interrupt ? 5 : 6) * width;
        const IU8 code[] = {0x9a, 0, 0, 0x2b, 0};
        const IU8 int_code[] = {0xcd, 0x80};
        const IU8 observe_sp[] = {0x66, 0x89, 0xe0}; /* MOV EAX,ESP */
        assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
        sas_disable_20_bit_wrapping();
        app_softpc_machine_test_descriptor(0x10008, 0, 0x9a, 0);
        app_softpc_machine_test_descriptor(0x10010, 0x30000, 0x92, stack32 ? 0x40 : 0);
        app_softpc_machine_test_descriptor(0x10018, 0, 0xfa, 0);
        app_softpc_machine_test_descriptor(0x10020, 0x20000, 0xf2, 0x40);
        sas_storedw(0x10028, 0x00086000);
        sas_storedw(0x1002c, gate32 ? 0xec02 : 0xe402); /* two parameters */
        sas_storedw(0x12400, 0x00086000);
        sas_storedw(0x12404, gate32 ? 0xee00 : 0xe600);
        sas_storedw(0x11000 + (tss32 ? 4 : 2), new_sp);
        sas_storew(0x11000 + (tss32 ? 8 : 4), 0x10);
        c_setGDT_BASE_LIMIT(0x10000, 0x2f);
        c_setIDT_BASE_LIMIT(0x12000, 0x407);
        c_setTR_BASE_LIMIT_AR(0x11000, 0x67, tss32 ? 0x8b : 0x83);
        c_setCR0(c_getCR0() | 1);
        c_setCPL(0); c_setEFLAGS(2); c_setCPL(3);
        c_setCS_SELECTOR(0x1b); c_setCS_BASE_LIMIT_AR(0, 0xfffff, 0xfa);
        c_setSS_SELECTOR(0x23); c_setSS_BASE_LIMIT_AR(0x20000, 0xfffff, 0x40f2);
        c_setESP(0x19000); c_setEIP(0x7000);
        lib_memory_copy(c_GetPhyAdd(0x7000), code, sizeof(code));
        if (interrupt) lib_memory_copy(c_GetPhyAdd(0x7000), int_code, sizeof(int_code));
        sas_storedw(0x39000, 0x12345678);
        sas_storedw(0x39000 + width, 0x87654321);
        assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 1) == APP_SOFTPC_MACHINE_OK);
        APP_SOFTPC_MACHINE_TEST_CHECK(c_getCPL() == 0 && c_getCS() == 8 && c_getSS() == 0x10);
        APP_SOFTPC_MACHINE_TEST_CHECK(c_getEIP() == 0x6000);
        APP_SOFTPC_MACHINE_TEST_CHECK(c_getESP() == expected);
        IU32 frame = 0x30000 + (stack32 ? expected : expected & 0xffff);
        const IU32 call_values[] = {0x7005, 0x1b, 0x12345678, 0x87654321, 0x19000, 0x23};
        const IU32 int_values[] = {0x7002, 0x1b, 2, 0x19000, 0x23};
        for (unsigned i = 0; i < (interrupt ? 5u : 6u); ++i) {
            APP_SOFTPC_MACHINE_TEST_CHECK((gate32 ? sas_dw_at(frame + i * width) : sas_w_at(frame + i * width)) ==
                ((interrupt ? int_values[i] : call_values[i]) & mask));
        }
        lib_memory_copy(c_GetPhyAdd(0x6000), observe_sp, sizeof(observe_sp));
        assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 1) == APP_SOFTPC_MACHINE_OK);
        APP_SOFTPC_MACHINE_TEST_CHECK(c_getEAX() == expected && c_getEIP() == 0x6003);
    }
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
}

static void app_softpc_machine_test_tlb_archive_slots(app_softpc_machine *machine)
{
    softpc_ccpu_tlb_state saved, restored;
    lib_u8 *index = lib_allocate(APP_SOFTPC_COMPAT_CCPU_FAST_TLB_PAGE_COUNT);
    lib_u8 *again = lib_allocate(APP_SOFTPC_COMPAT_CCPU_FAST_TLB_PAGE_COUNT);
    assert(index && again);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    flush_tlb();
    for (unsigned set = 0; set < 4; ++set) for (unsigned entry = 0; entry < 8; ++entry) {
        IU32 la = 0x400000 + ((set * 8 + entry) << 12);
        IU32 pa = 0x200000 + ((set * 8 + entry) << 12);
        IU32 valid = set & 1, dirty = (entry >> 1) & 1, mode = (set & 2) | (entry & 1);
        MOV_TR(7, pa | 0x10 | (set << 2));
        MOV_TR(6, la | (valid << 11) | (dirty << 10) | ((mode & 2) << 7) | ((mode & 1) << 6));
    }
    softpc_ccpu_snapshot_capture_tlb(&saved, index);
    for (unsigned set = 0; set < 4; ++set) for (unsigned entry = 0; entry < 8; ++entry) {
        const app_softpc_compat_ccpu_tlb_entry_state *item = &saved.entries[set][entry];
        APP_SOFTPC_MACHINE_TEST_CHECK(item->linear_page == 0x400000 + ((set * 8 + entry) << 12));
        APP_SOFTPC_MACHINE_TEST_CHECK(item->physical_page == 0x200000 + ((set * 8 + entry) << 12));
        APP_SOFTPC_MACHINE_TEST_CHECK(item->valid == (set & 1) && item->dirty == ((entry >> 1) & 1));
        APP_SOFTPC_MACHINE_TEST_CHECK(item->mode == ((set & 2) | (entry & 1)));
    }
    flush_tlb();
    softpc_ccpu_snapshot_restore_tlb(&saved, index);
    for (unsigned set = 0; set < 4; ++set) for (unsigned entry = 0; entry < 8; ++entry) {
        IU32 la = 0x400000 + ((set * 8 + entry) << 12);
        IU32 pa = 0x200000 + ((set * 8 + entry) << 12);
        MOV_TR(6, la | ((set & 1) << 11) | 1);
        APP_SOFTPC_MACHINE_TEST_CHECK((CCPU_TR[7] & 0xfffff01c) == (pa | 0x10 | (set << 2)));
    }
    softpc_ccpu_snapshot_capture_tlb(&restored, again);
    APP_SOFTPC_MACHINE_TEST_CHECK(lib_memory_compare(&saved, &restored, sizeof(saved)) == 0);
    APP_SOFTPC_MACHINE_TEST_CHECK(lib_memory_compare(index, again, APP_SOFTPC_COMPAT_CCPU_FAST_TLB_PAGE_COUNT) == 0);
    /* Replay automatic replacement and observe the chosen set through TR7. */
    for (unsigned step = 0; step < 4; ++step) {
        IU32 replacement = 0;
        IU32 la = 0x800000 + (step << 15);
        softpc_ccpu_snapshot_capture_tlb(&saved, index);
        for (unsigned replay = 0; replay < 2; ++replay) {
            if (replay) softpc_ccpu_snapshot_restore_tlb(&saved, index);
            MOV_TR(7, 0x300000);
            MOV_TR(6, la | 0x800);
            MOV_TR(6, la | 0x801);
            APP_SOFTPC_MACHINE_TEST_CHECK(CCPU_TR[7] & 0x10);
            if (!replay) replacement = CCPU_TR[7];
            else APP_SOFTPC_MACHINE_TEST_CHECK(CCPU_TR[7] == replacement);
        }
    }
    lib_release(index); lib_release(again);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
}

extern IU8 phy_r8(IU32 address);
extern IU16 phy_r16(IU32 address);
extern IU32 phy_r32(IU32 address);
extern void phy_w16(IU32 address, IU16 value);
extern void phy_w32(IU32 address, IU32 value);
extern void c_sas_storew(IU32 address, IU16 value);

static void app_softpc_machine_test_physical_ram_access(void)
{
    IU8 *ram = c_GetPhyAdd(0x17000);
    IU8 *high = c_GetPhyAdd(0x117081);
    lib_memory_set(high, 0, 4);
    sas_enable_20_bit_wrapping();
    ram[0x81] = 0xe1;
    ram[0x82] = 0x7b;
    APP_SOFTPC_MACHINE_TEST_CHECK(phy_r16(0x117081) == 0x7be1);
    phy_w16(0x117081, 0xa2d5);
    APP_SOFTPC_MACHINE_TEST_CHECK(ram[0x81] == 0xd5 && ram[0x82] == 0xa2 && high[0] == 0);
    phy_w32(0x117081, 0x3412beefu);
    APP_SOFTPC_MACHINE_TEST_CHECK(ram[0x81] == 0xef && ram[0x84] == 0x34 && high[0] == 0);
    APP_SOFTPC_MACHINE_TEST_CHECK(phy_r32(0x117081) == 0x3412beefu);
    sas_disable_20_bit_wrapping();

    for (unsigned i = 4089; i <= 4096; ++i) {
        IU16 value = (IU16)(0xabfe + i);
        ram[i] = (IU8)value;
        ram[i + 1] = (IU8)(value >> 8);
        APP_SOFTPC_MACHINE_TEST_CHECK(phy_r16(0x17000 + i) == value);
        ram[i + 1] ^= 1;
        APP_SOFTPC_MACHINE_TEST_CHECK(phy_r16(0x17000 + i) == (value ^ 0x100));
        ram[i - 1] = ram[i + 2] = ram[i + 4] = 0x42;
        phy_w16(0x17000 + i, 0x72a1);
        APP_SOFTPC_MACHINE_TEST_CHECK(ram[i - 1] == 0x42 && ram[i] == 0xa1 && ram[i + 1] == 0x72 && ram[i + 2] == 0x42);
        phy_w32(0x17000 + i, 0x159e03c4u);
        APP_SOFTPC_MACHINE_TEST_CHECK(ram[i - 1] == 0x42 && ram[i] == 0xc4 && ram[i + 1] == 3 &&
            ram[i + 2] == 0x9e && ram[i + 3] == 0x15 && ram[i + 4] == 0x42);
        APP_SOFTPC_MACHINE_TEST_CHECK(phy_r32(0x17000 + i) == 0x159e03c4u);
    }
    ram[4095] = 0xab;
    ram[4096] = 0x77;
    ram[4097] = 0x55;
    ram[4098] = 0x66;
    sas_connect_memory(0x18000, 0x18fff, SAS_ROM);
    APP_SOFTPC_MACHINE_TEST_CHECK(phy_r16(0x17fff) == 0x77ab);
    APP_SOFTPC_MACHINE_TEST_CHECK(phy_r16(0x18001) == 0x6655);
    phy_w16(0x18001, 0xaabb);
    c_sas_storew(0x17fff, 0xccde);
    APP_SOFTPC_MACHINE_TEST_CHECK(ram[4095] == 0xde && ram[4096] == 0x77 && ram[4097] == 0x55 && ram[4098] == 0x66);
    phy_w32(0x17ffe, 0xaabb1234u);
    APP_SOFTPC_MACHINE_TEST_CHECK(phy_r32(0x17ffe) == 0x55771234u);
    sas_connect_memory(0x18000, 0x18fff, SAS_INACCESSIBLE);
    phy_w16(0x18000, 0x1122);
    phy_w32(0x18000, 0xccddeeffu);
    APP_SOFTPC_MACHINE_TEST_CHECK(ram[4096] == 0x77 && ram[4097] == 0x55);
    APP_SOFTPC_MACHINE_TEST_CHECK(phy_r32(0x17ffe) == 0xffff1234u);
    APP_SOFTPC_MACHINE_TEST_CHECK(phy_r16(0x17fff) == 0xff12);
    APP_SOFTPC_MACHINE_TEST_CHECK(phy_r16(0x18000) == 0xffff);
    sas_connect_memory(0x18000, 0x18fff, SAS_RAM);
}

static void app_softpc_machine_test_physical_ram_tail(app_softpc_machine *machine)
{
    lib_u8 data[16], actual[16];
    lib_u32 length = app_softpc_machine_memory_bytes(machine);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    app_softpc_machine_test_physical_ram_access();
    for (unsigned i = 0; i < sizeof(data); ++i) data[i] = 0x31u + i * 7u;
    assert(app_softpc_machine_write_physical(machine, length - sizeof(data),
        data, sizeof(data)) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_read_physical(machine, length - sizeof(data),
        actual, sizeof(actual)) == APP_SOFTPC_MACHINE_OK);
    APP_SOFTPC_MACHINE_TEST_CHECK(lib_memory_compare(data, actual, sizeof(data)) == 0);
    for (unsigned width = 1; width <= 4; width *= 2)
    for (unsigned offset = width; offset <= sizeof(data); ++offset) {
        IU32 expected = 0;
        for (unsigned byte = 0; byte < width; ++byte)
            expected |= (IU32)data[sizeof(data) - offset + byte] << (8u * byte);
        IU32 address = length - offset;
        IU32 value = width == 1 ? phy_r8(address) :
            width == 2 ? phy_r16(address) : phy_r32(address);
        APP_SOFTPC_MACHINE_TEST_CHECK(value == expected);
    }
    phy_w16(length - 2, 0xee12);
    phy_w16(length - 1, 0x2345);
    APP_SOFTPC_MACHINE_TEST_CHECK(phy_r16(length - 2) == 0xee12);
    phy_w32(length - 4, 0x44332211u);
    APP_SOFTPC_MACHINE_TEST_CHECK(phy_r16(length - 4) == 0x2211 && phy_r16(length - 2) == 0x4433);
    phy_w32(length - 3, 0x88776655u);
    APP_SOFTPC_MACHINE_TEST_CHECK(phy_r32(length - 3) == 0xfefe6655u && phy_r8(length - 1) == 0x44);
    APP_SOFTPC_MACHINE_TEST_CHECK(phy_r8(length) == 0xfeu);
    APP_SOFTPC_MACHINE_TEST_CHECK(phy_r16(length - 1) == 0xfefeu);
    APP_SOFTPC_MACHINE_TEST_CHECK(phy_r16(0xfffffffful) == 0xfefeu);
    APP_SOFTPC_MACHINE_TEST_CHECK(phy_r16(length) == 0xfefeu);
    APP_SOFTPC_MACHINE_TEST_CHECK(phy_r32(length) == 0xfefefefeul);
    APP_SOFTPC_MACHINE_TEST_CHECK(phy_r8(0xfffffffcul) == 0xfeu);
    APP_SOFTPC_MACHINE_TEST_CHECK(phy_r16(0xfffffffcul) == 0xfefeu);
    APP_SOFTPC_MACHINE_TEST_CHECK(phy_r32(0xfffffffcul) == 0xfefefefeul);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
}

static void app_softpc_machine_test_paged_word(app_softpc_machine *machine)
{
    /* Read, swap AL and AH, then write across two nonadjacent frames. */
    const IU8 code[] = {0xa1,0xff,0x0f, 0x86,0xe0, 0xa3,0xff,0x0f};
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    sas_disable_20_bit_wrapping();
    assert(c_setCS(0) == 0);
    assert(c_setDS(0x1000) == 0);
    c_setEIP(0x7000); c_setEFLAGS(2);
    lib_memory_copy(c_GetPhyAdd(0x7000), code, sizeof(code));
    IU32 *pages = (IU32 *)c_GetPhyAdd(0x301000);
    lib_memory_set(c_GetPhyAdd(0x300000), 0, 8192);
    *(IU32 *)c_GetPhyAdd(0x300000) = 0x301007;
    pages[7] = 0x7007;
    pages[16] = 0x200007;
    pages[17] = 0x203007;
    *c_GetPhyAdd(0x200fff) = 0x34;
    *c_GetPhyAdd(0x201000) = 0xaa;
    *c_GetPhyAdd(0x203000) = 0x12;
    c_setCR3(0x300000);
    c_setCR0(c_getCR0() | 0x80000001ul);
    assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 1) == APP_SOFTPC_MACHINE_OK);
    APP_SOFTPC_MACHINE_TEST_CHECK((c_getEAX() & 0xffff) == 0x1234);
    APP_SOFTPC_MACHINE_TEST_CHECK(pages[16] == 0x200027);
    APP_SOFTPC_MACHINE_TEST_CHECK(pages[17] == 0x203027);
    assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 2) == APP_SOFTPC_MACHINE_OK);
    APP_SOFTPC_MACHINE_TEST_CHECK(*c_GetPhyAdd(0x200fff) == 0x12);
    APP_SOFTPC_MACHINE_TEST_CHECK(*c_GetPhyAdd(0x203000) == 0x34);
    APP_SOFTPC_MACHINE_TEST_CHECK(*c_GetPhyAdd(0x201000) == 0xaa);
    APP_SOFTPC_MACHINE_TEST_CHECK(pages[16] == 0x200067);
    APP_SOFTPC_MACHINE_TEST_CHECK(pages[17] == 0x203067);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
}

static void app_softpc_machine_test_write_protect(void)
{
    IU32 original = c_getCR0();
    sas_disable_20_bit_wrapping();
    IU32 *directory = (IU32 *)c_GetPhyAdd(0x300000);
    IU32 *pages = (IU32 *)c_GetPhyAdd(0x301000);
    lib_memory_set(directory, 0, 4096);
    lib_memory_set(pages, 0, 4096);
    directory[1] = 0x301007;
    pages[0] = 0x200005; /* user/read-only */
    c_setCPL(0); c_setCR3(0x300000);
    c_setCR0(original | 0x80000001ul);
    flush_tlb();
    APP_SOFTPC_MACHINE_TEST_CHECK(lin2phy(0x400100, 1) == 0x200100); /* warm supervisor-write permission */
    pages[0] = 0x201005;
    /* An unchanged CR0 (486), or an ignored reserved WP bit (386), must
       not discard the warm translation and expose the edited page table. */
    c_setCR0(c_getCR0() | (APP_SOFTPC_MACHINE_TEST_PROFILE486 ? 0ul : 0x10000ul));
    APP_SOFTPC_MACHINE_TEST_CHECK(lin2phy(0x400100, 1) == 0x200100);
    pages[0] = 0x200005;
    c_setCR0(c_getCR0() | 0x10000);
    app_softpc_machine_test_checking_page = 1;
    if (setjmp(app_softpc_machine_test_page_fault) == 0) {
        APP_SOFTPC_MACHINE_TEST_CHECK(lin2phy(0x400100, 1) == 0x200100);
        APP_SOFTPC_MACHINE_TEST_CHECK(!APP_SOFTPC_MACHINE_TEST_PROFILE486);
    } else {
        APP_SOFTPC_MACHINE_TEST_CHECK(APP_SOFTPC_MACHINE_TEST_PROFILE486 && app_softpc_machine_test_fault_error == 3 && c_getCR2() == 0x400100);
    }
    app_softpc_machine_test_checking_page = 0;
    c_setCR0(c_getCR0() & ~0x10000ul);
    APP_SOFTPC_MACHINE_TEST_CHECK(lin2phy(0x400100, 1) == 0x200100);
#ifdef SPC486
    pages[0] = 0x201005;
    APP_SOFTPC_MACHINE_TEST_CHECK(lin2phy(0x400100, 1) == 0x200100);
    INVLPG(0x400100);
    APP_SOFTPC_MACHINE_TEST_CHECK(lin2phy(0x400100, 1) == 0x201100);
#endif
    c_setCR0(original);
}

static void app_softpc_machine_test_npx_acknowledgement(void)
{
    IU8 master, slave;
    c_setEFLAGS(0x202);
    inb(0x21, &master); inb(0xa1, &slave);
    outb(0x21, 0xff); outb(0xa1, 0xff);
    /* Observe dispatch but let the masked PIC supply the acknowledgement. */
    app_softpc_machine_test_checking_ack = 2;
    app_softpc_machine_test_dispatched = -1;
    DoNpxException();
    TakeNpxExceptionInt();
    APP_SOFTPC_MACHINE_TEST_CHECK(app_softpc_machine_test_dispatched == -1 && !NpxIntrNeeded);
    outb(0xa1, slave); outb(0x21, master);
    app_softpc_machine_test_checking_ack = 1;
    for (unsigned valid = 0; valid < 2; ++valid) {
        app_softpc_machine_test_ack = valid ? 0x75 : -1;
        app_softpc_machine_test_dispatched = -1;
        NpxFIP = 0x1234;
        DoNpxException();
        TakeNpxExceptionInt();
        APP_SOFTPC_MACHINE_TEST_CHECK(app_softpc_machine_test_dispatched == (valid ? 0x75 : -1));
        APP_SOFTPC_MACHINE_TEST_CHECK(!NpxIntrNeeded);
    }
    app_softpc_machine_test_checking_ack = 0;
    c_setEFLAGS(2);
}

extern void __real_OUT8(IU32 port, IU32 value);
static app_softpc_machine *app_softpc_machine_test_wake_machine;
static unsigned app_softpc_machine_test_wake_ip, app_softpc_machine_test_wake_ack;

void __wrap_OUT8(IU32 port, IU32 value)
{
    if (app_softpc_machine_test_wake_machine && port == 0xe9) app_softpc_machine_request_wake(app_softpc_machine_test_wake_machine);
    else __real_OUT8(port, value);
}

static void app_softpc_machine_test_observe_wake(void *context)
{
    app_softpc_machine_test_wake_ip = c_getEIP();
    app_softpc_machine_test_wake_ack = app_softpc_machine_test_ack_count;
    app_softpc_machine_request_stop(context);
}

static void app_softpc_machine_test_instruction_wake(app_softpc_machine *machine)
{
    /* OUT requests wake. It must retire before dispatch, without executing INC AX. */
    const IU8 code[] = {0xe6, 0xe9, 0x40, 0xfb, 0xeb, 0xfe};
    for (unsigned mode = 0; mode < 3; ++mode) {
        app_softpc_machine_debug_state trace = {
            .kind = X86_DEBUG_EXECUTION_TRACE, .target_count = 2u
        };
        assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
        assert(c_setCS(0) == 0 && c_setSS(0) == 0);
        c_setEIP(0x7000); c_setESP(0x9000); c_setEFLAGS(0x202); c_setEAX(0);
        lib_memory_copy(c_GetPhyAdd(0x7000), code, sizeof(code));
        app_softpc_machine_test_ack = -1; app_softpc_machine_test_ack_count = 0; app_softpc_machine_test_checking_ack = 1;
        assert(app_softpc_compat_platform_set_clock_running(0));
        softpc_platform_dispatch_pending_events();
        app_softpc_machine_test_wake_ip = app_softpc_machine_test_wake_ack = 0;
        app_softpc_machine_set_executor_callback(machine, app_softpc_machine_test_observe_wake, machine);
        if (mode == 2) app_softpc_machine_request_wake(machine);
        else {
            app_softpc_machine_test_wake_machine = machine;
            app_softpc_machine_debug_bind(&trace);
        }
        if (mode == 1) host_set_hw_int();
        assert(app_softpc_machine_run(machine) == APP_SOFTPC_MACHINE_OK);
        app_softpc_machine_debug_bind(NULL);
        app_softpc_machine_set_executor_callback(machine, NULL, NULL);
        app_softpc_machine_test_wake_machine = NULL; app_softpc_machine_test_checking_ack = 0;
        assert(app_softpc_compat_platform_set_clock_running(1));
        APP_SOFTPC_MACHINE_TEST_CHECK(trace.executed == (mode == 2 ? 0u : 1u));
        APP_SOFTPC_MACHINE_TEST_CHECK(app_softpc_machine_test_wake_ip == (mode == 2 ? 0x7000u : 0x7002u));
        APP_SOFTPC_MACHINE_TEST_CHECK(c_getEAX() == 0 && app_softpc_machine_test_wake_ack == 0);
    }
}

static void app_softpc_machine_test_trace_retirement(app_softpc_machine *machine)
{
    /* POP SS, MOV SS, IRET and STI skip the ordinary retirement path.
       The next INC must still be pending after a single step. */
    static const IU8 code[][4] = {
        {0x17, 0x40, 0xfb}, {0x8e, 0xd0, 0x40, 0xfb},
        {0xcf, 0x40, 0xfb}, {0xfb, 0x40, 0xfb}, {0x90, 0x40, 0xfb}
    };
    for (unsigned i = 0; i < sizeof(code) / sizeof(code[0]); ++i) {
        assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
        assert(c_setCS(0) == 0 && c_setSS(0) == 0);
        c_setEIP(0x7000); c_setESP(0x9000); c_setEFLAGS(2); c_setEAX(0);
        lib_memory_copy(c_GetPhyAdd(0x7000), code[i], sizeof(code[i]));
        sas_storew(0x9000, i == 2 ? 0x7001 : 0);
        sas_storew(0x9002, 0); sas_storew(0x9004, 2);
        assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 1) == APP_SOFTPC_MACHINE_OK);
        APP_SOFTPC_MACHINE_TEST_CHECK(c_getEIP() == (i == 1 ? 0x7002u : 0x7001u) && c_getEAX() == 0);
    }
}

static void app_softpc_machine_test_masked_irq(app_softpc_machine *machine)
{
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    assert(c_setCS(0x710) == 0);
    c_setEIP(0xffff); c_setEFLAGS(2);
    /* NOP wraps IP to zero. Only the wrapped stream enables interrupts. */
    *c_GetPhyAdd(0x170ff) = 0x90;
    sas_storew(0x17100, 0x90fa); /* CLI, NOP */
    sas_storew(0x7100, 0x90fb);  /* STI, NOP */
    app_softpc_machine_test_ack = -1; app_softpc_machine_test_ack_count = 0; app_softpc_machine_test_checking_ack = 1;
    host_set_hw_int();
    assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 3) == APP_SOFTPC_MACHINE_OK);
    app_softpc_machine_test_checking_ack = 0;
    APP_SOFTPC_MACHINE_TEST_CHECK(app_softpc_machine_test_ack_count == 1 && app_softpc_machine_test_ack_ip == 2);
    APP_SOFTPC_MACHINE_TEST_CHECK(c_getEIP() == 2 && (cpu_interrupt_map & 1u) == 0);
}

static void app_softpc_machine_test_hardware_acknowledgement(app_softpc_machine *machine)
{
    /* INTR occupies bit 0 in the CCPU pending map. */
    const lib_i32 vectors[] = {-1, 0, 255};
    const lib_u8 code[] = {0x90, 0xe9, 0xfc, 0x00}; /* NOP; JMP 7100 */
    for (lib_u32 i = 0; i < 3; ++i) {
        assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
        assert(c_setCS(0) == 0 && c_setSS(0) == 0);
        c_setEIP(0x7000); c_setESP(0x9000); c_setEFLAGS(0x202);
        lib_memory_copy(c_GetPhyAdd(0x7000), code, sizeof(code));
        sas_storew(0x7100, 0xfeeb);
        app_softpc_machine_test_ack = vectors[i]; app_softpc_machine_test_dispatched = -1;
        app_softpc_machine_test_ack_count = app_softpc_machine_test_dispatch_count = 0; app_softpc_machine_test_checking_ack = 1;
        APP_SOFTPC_MACHINE_TEST_CHECK((cpu_interrupt_map & 1u) == 0);
        host_set_hw_int();
        APP_SOFTPC_MACHINE_TEST_CHECK((cpu_interrupt_map & 1u) != 0);
        assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR,
            0x7100) == APP_SOFTPC_MACHINE_OK);
        app_softpc_machine_test_checking_ack = 0;
        APP_SOFTPC_MACHINE_TEST_CHECK(app_softpc_machine_test_ack_count == 1 && app_softpc_machine_test_dispatch_count == (vectors[i] >= 0));
        APP_SOFTPC_MACHINE_TEST_CHECK(app_softpc_machine_test_dispatched == vectors[i]);
        APP_SOFTPC_MACHINE_TEST_CHECK((cpu_interrupt_map & 1u) == 0);
    }
    c_setEFLAGS(2);
}

static unsigned app_softpc_machine_test_deepest_video_entry;

static void app_softpc_machine_test_observe_video_depth(void *unused, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    (void)unused; (void)entry;
    if (depth > app_softpc_machine_test_deepest_video_entry) app_softpc_machine_test_deepest_video_entry = depth;
}

static void app_softpc_machine_test_video_reentry_capacity(app_softpc_machine *machine)
{
    /* Chain the real INT 10h vector. Re-enter teletype only for AH=0Ah,
       nineteen times; cursor and other BIOS operations pass through. */
    IU8 hook[] = {
        0x80,0xfc,0x0a,0x75,0x10,
        0x1e,0x50,0x31,0xc0,0x8e,0xd8,0xfe,0x0e,0x00,0x69,0x58,0x1f,
        0x74,0x02,0xb4,0x0e,0x9c,0x9a,0,0,0,0,0xcf
    };
    const IU8 outer[] = {0xb8,0x41,0x0e,0xcd,0x10,0xeb,0xfe};
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    IU16 offset = sas_w_at(0x40), segment = sas_w_at(0x42);
    hook[23] = offset; hook[24] = offset >> 8;
    hook[25] = segment; hook[26] = segment >> 8;
    assert(app_softpc_machine_write_physical(machine, 0x7000, hook, sizeof(hook)) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_write_physical(machine, 0x6000, outer, sizeof(outer)) == APP_SOFTPC_MACHINE_OK);
    sas_store(0x6900, 19);
    sas_storew(0x40, 0x7000); sas_storew(0x42, 0);
    assert(c_setCS(0) == 0 && c_setSS(0) == 0);
    c_setEIP(0x6000); c_setESP(0x9000); c_setEFLAGS(2);
    c_setEBX(7); c_setECX(1);
    app_softpc_compat_ccpu_lifecycle_observe(app_softpc_machine_test_observe_video_depth, NULL);
    assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0x6005) == APP_SOFTPC_MACHINE_OK);
    app_softpc_compat_ccpu_lifecycle_observe(NULL, NULL);
    APP_SOFTPC_MACHINE_TEST_CHECK(app_softpc_machine_test_deepest_video_entry == 20 && sas_hw_at(0x6900) == 0);
    APP_SOFTPC_MACHINE_TEST_CHECK(app_softpc_compat_ccpu_lifecycle_depth() == 0);
    sas_storew(0x40, offset); sas_storew(0x42, segment);
}

static unsigned app_softpc_machine_test_encode_branch(unsigned char *code, unsigned cs32, unsigned op32,
    unsigned addr32, unsigned kind, unsigned long displacement)
{
    unsigned length = 0, i;
    if (op32 != cs32) code[length++] = 0x66;
    if (addr32 != cs32) code[length++] = 0x67;
    if (kind == 1) {
        code[length++] = 0x0f; code[length++] = 0x85;
        for (i = 0; i < (op32 ? 4u : 2u); ++i)
            code[length++] = (unsigned char)(displacement >> (8u * i));
    } else {
        static const unsigned char opcode[] = {0x75, 0, 0xe3, 0xe2, 0xe1, 0xe0};
        code[length++] = opcode[kind];
        code[length++] = (unsigned char)displacement;
    }
    return length;
}

static void app_softpc_machine_test_verify_branch_ip_width(app_softpc_machine *machine)
{
    /* Independent target/fall-through oracles, including the Win95 trigger:
       a 32-bit CS, 66 JECXZ and nonzero ECX must retain the high EIP bits. */
    static const unsigned long starts[] = {0x2340, 0xfffc, 0xfffe, 0x12340};
    unsigned cs32, op32, addr32, kind, taken, location, backwards;
    /* Each trace rewrites its code, CS, privilege, IP, counter and flags. */
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    for (cs32 = 0; cs32 < 2; ++cs32)
    for (op32 = 0; op32 < 2; ++op32)
    for (addr32 = 0; addr32 < 2; ++addr32)
    for (kind = 0; kind < 6; ++kind)
    for (taken = 0; taken < 2; ++taken)
    for (location = 0; location < 4; ++location)
    for (backwards = 0; backwards < 2; ++backwards) {
        unsigned char code[8] = {0};
        unsigned length;
        unsigned long start = starts[location];
        unsigned long displacement = backwards ? (unsigned long)-7 : 7u;
        unsigned long count, expected, flags = 2u;
        length = app_softpc_machine_test_encode_branch(code, cs32, op32, addr32, kind, displacement);
        if (kind < 2) flags |= taken ? 0u : 0x40u;
        if (kind == 4) flags |= 0x40u;
        count = kind == 2 ? (taken ? 0u : 7u) : (taken ? 2u : 1u);
        if (!addr32) count |= 0x12340000u;
        expected = start + length;
        if (taken) {
            expected += displacement;
            if (!op32) expected &= 0xffffu;
        } else if (!cs32 && start < 0x10000u) expected &= 0xffffu;
        assert(app_softpc_machine_write_physical(machine,
            start, code, length) == APP_SOFTPC_MACHINE_OK);
        c_setCS_SELECTOR(8);
        c_setCS_BASE_LIMIT_AR(0, 0xffffffffu, cs32 ? 0x409b : 0x009b);
        c_setCPL(0); c_setCR0(1);
        c_setEIP(start); c_setECX(count); c_setEFLAGS(flags);
        assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 1u) == APP_SOFTPC_MACHINE_OK);
        if (c_getEIP() != expected)
            fprintf(stderr, "branch CS%u OP%u ADDR%u kind%u taken%u start%lx back%u: %lx != %lx\n",
                cs32, op32, addr32, kind, taken, start, backwards, c_getEIP(), expected);
        assert(c_getEIP() == expected);
        if (kind >= 3) assert(c_getECX() == (addr32 ? count - 1u :
            (count & 0xffff0000u) | ((count - 1u) & 0xffffu)));
    }
}

static void app_softpc_machine_test_verify_return_stack_width(app_softpc_machine *machine)
{
    /* Real CCPU execution: ring 0 -> ring 3, with independent operand/SS sizes.
       The existing stack is 16-bit, so its high ESP bits are distinguishable. */
    unsigned kind, wide, big;
    for (kind = 0; kind < 3; ++kind)
    for (wide = 0; wide < 2; ++wide) for (big = 0; big < 2; ++big) {
        unsigned char gdt[24] = {0};
        unsigned char stack[24] = {0};
        /* IRET, RETF, RETF 4: exercise the original decoder and stack frame. */
        static const unsigned char opcode[] = {0xcf, 0xcb, 0xca};
        const unsigned char code[] = {0x66, opcode[kind], 4, 0};
        const unsigned long values[] = {0x600, 0x0b,
            kind ? 0x12345678 : 2, kind ? 0x13 : 0x12345678, 0x13};
        unsigned i, j, width = wide ? 4 : 2;
        unsigned adjustment = kind == 2 ? 4u : 0u;
        assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
        gdt[8] = gdt[9] = 0xff;
        gdt[13] = 0xfb; /* Present ring-3 code. */
        gdt[16] = gdt[17] = 0xff;
        gdt[21] = 0xf3; /* Present ring-3 writable data. */
        gdt[22] = big ? 0x40 : 0;
        for (i = 0; i < (kind ? 4u : 5u); ++i) for (j = 0; j < width; ++j)
            stack[i * width + j + (i >= 2 ? adjustment : 0)] =
                (unsigned char)(values[i] >> (8 * j));
        assert(app_softpc_machine_write_physical(machine, 0x700, gdt, sizeof(gdt)) == APP_SOFTPC_MACHINE_OK);
        assert(app_softpc_machine_write_physical(machine, 0x900, stack, sizeof(stack)) == APP_SOFTPC_MACHINE_OK);
        assert(app_softpc_machine_write_physical(machine, 0x500, code + !wide, (wide ? 2 : 1) + (kind == 2 ? 2 : 0)) == APP_SOFTPC_MACHINE_OK);
        c_setGDT_BASE_LIMIT(0x700, sizeof(gdt) - 1);
        c_setCS_SELECTOR(8);
        c_setCS_BASE_LIMIT_AR(0, 0xffff, 0x9b);
        c_setSS_SELECTOR(16);
        c_setSS_BASE_LIMIT_AR(0, 0xffff, 0x93);
        c_setEFLAGS(2);
        c_setESP(0xabcd0900);
        c_setEIP(0x500);
        c_setCPL(0);
        c_setCR0(1);
        assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 1u) == APP_SOFTPC_MACHINE_OK);
        assert(c_getCPL() == 3 && c_getEIP() == 0x600u);
        assert(c_getCS() == 0x0bu && c_getSS() == 0x13u);
        /* A 32-bit return restores ESP even when the returned SS has B=0. */
        if (wide) assert(c_getESP() == 0x12345678u + adjustment);
        else assert((c_getESP() & 0xffffu) == 0x5678u + adjustment);
    }
}

static int app_softpc_machine_test_verify_processor(app_softpc_machine *machine)
{
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    APP_SOFTPC_MACHINE_TEST_CHECK(c_getEDX() == (APP_SOFTPC_MACHINE_TEST_PROFILE486 ? 0xe401u : 0x303u));
    app_softpc_machine_test_instructions(machine);
    app_softpc_machine_test_privilege_gates(machine);
    app_softpc_machine_test_tlb_archive_slots(machine);
    app_softpc_machine_test_physical_ram_tail(machine);
    app_softpc_machine_test_paged_word(machine);
    app_softpc_machine_test_write_protect();
    app_softpc_machine_test_npx_acknowledgement();
    app_softpc_machine_test_instruction_wake(machine);
    app_softpc_machine_test_trace_retirement(machine);
    app_softpc_machine_test_masked_irq(machine);
    app_softpc_machine_test_hardware_acknowledgement(machine);
    app_softpc_machine_test_video_reentry_capacity(machine);
    app_softpc_machine_test_verify_branch_ip_width(machine);
    app_softpc_machine_test_verify_return_stack_width(machine);
    printf("SPC%u actual CPU dispatch/paging/NPX, 16 privilege gates: %d failures\n", APP_SOFTPC_MACHINE_TEST_PROFILE486 ? 486 : 386, app_softpc_machine_test_failures);
    return app_softpc_machine_test_failures != 0;
}

int main(void)
{
    return app_softpc_machine_test_run_processor_probe("cpu-profile.img", 16u * 1024u * 1024u + 113u, app_softpc_machine_test_verify_processor);
}
