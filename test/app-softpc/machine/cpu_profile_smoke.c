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
static jmp_buf page_fault;
static int checking_page, checking_ack, ack, dispatched, failures;
static lib_u32 ack_count, dispatch_count, ack_ip;
static IU16 fault_error;
#ifdef SPC486
enum { profile486 = 1 };
#else
enum { profile486 = 0 };
#endif
#define CHECK(condition) do { if (!(condition)) { ++failures; \
    fprintf(stderr, "SPC%u line %u: %s\n", profile486 ? 486 : 386, \
        (unsigned)__LINE__, #condition); } } while (0)

void __wrap_PF(IU16 error, IU16 code)
{
    if (!checking_page) { __real_PF(error, code); return; }
    fault_error = error;
    longjmp(page_fault, 1);
}
ISM32 __wrap_ica_intack(IU32 *hook)
{
    if (checking_ack != 1) return __real_ica_intack(hook);
    ack_ip = c_getEIP();
    ++ack_count;
    *hook = 0;
    return ack;
}
void __wrap_do_intrupt(IU16 vector, IBOOL privilege, IBOOL error, IU16 code)
{
    if (!checking_ack) { __real_do_intrupt(vector, privilege, error, code); return; }
    ++dispatch_count;
    dispatched = vector;
}

/* Execute actual opcode dispatch. The #UD vector and successful fall-through
   meet the same DEBUG breakpoint; the exception stack distinguishes them. */
static void instruction(softpc_machine *machine, const IU8 *bytes, unsigned size)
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
    assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0x7100) == SOFTPC_MACHINE_OK);
    CHECK(host_get_q_calib_val() != 0);
    CHECK(host_get_q_calib_val() == 0);
    CHECK(c_getESP() == (profile486 ? 0x9000u : 0x8ffau));
}

static void instructions(softpc_machine *machine)
{
    const IU8 bswap[] = { 0x66, 0x0f, 0xc8 };
    const IU8 xadd[][4] = { {0x0f, 0xc0, 0xc0}, {0x0f, 0xc1, 0xc0}, {0x66, 0x0f, 0xc1, 0xc0} };
    const IU8 cmpxchg[][4] = { {0x0f, 0xb0, 0xcb}, {0x0f, 0xb1, 0xcb}, {0x66, 0x0f, 0xb1, 0xcb} };
    const IU8 cache[][5] = { {0x0f,0x08}, {0x0f,0x09}, {0x0f,0x01,0x3e,0x00,0x80} };
    c_setEAX(0x12345678);
    instruction(machine, bswap, sizeof(bswap));
    CHECK(c_getEAX() == (profile486 ? 0x78563412u : 0x12345678u));
    for (unsigned width = 0; width < 3; ++width) {
        IU32 mask = width == 2 ? 0xfffffffful : (width == 1 ? 0xfffful : 0xfful);
        unsigned size = width == 2 ? 4 : 3;
        c_setEAX(0x12345678);
        instruction(machine, xadd[width], size);
        CHECK(c_getEAX() == (profile486 ? ((0x12345678ul & ~mask) | (0x2468acf0ul & mask)) : 0x12345678ul));
        IU8 distinct[4];
        lib_memory_copy(distinct, xadd[width], size);
        distinct[size - 1] = 0xc8; /* XADD accumulator, count register */
        c_setEAX(7); c_setECX(4);
        instruction(machine, distinct, size);
        CHECK(c_getEAX() == (profile486 ? 11u : 7u));
        CHECK(c_getECX() == (profile486 ? 7u : 4u));
        IU8 memory[] = { 0x66, 0x0f, width == 0 ? 0xc0 : 0xc1, 0x0e, 0x00, 0x80 };
        sas_storedw(0x8000, 7); c_setECX(4);
        instruction(machine, memory + (width == 2 ? 0 : 1), width == 2 ? 6 : 5);
        CHECK(sas_dw_at(0x8000) == (profile486 ? 11u : 7u));
        CHECK(c_getECX() == (profile486 ? 7u : 4u));
        for (unsigned equal = 0; equal < 2; ++equal) {
            c_setEAX(equal ? 0x12345678 : 0x87654321);
            c_setEBX(0x12345678); c_setECX(0xabcdef01);
            instruction(machine, cmpxchg[width], size);
            CHECK(c_getEBX() == (profile486 && equal ? ((0x12345678ul & ~mask) | (0xabcdef01ul & mask)) : 0x12345678ul));
            if (profile486) CHECK(((c_getEFLAGS() >> 6) & 1) == equal);
        }
    }
    for (unsigned i = 0; i < 3; ++i) instruction(machine, cache[i], i == 2 ? 5 : 2);
    c_setEFLAGS(0x40002);
    CHECK(!!(c_getEFLAGS() & 0x40000) == profile486);
    c_setEFLAGS(2);
}

static void descriptor(IU32 address, IU32 base, IU8 access, IU8 flags)
{
    sas_storedw(address, 0xffffu | (base << 16));
    sas_storedw(address + 4, ((base >> 16) & 0xffu) |
        ((IU32)access << 8) | 0xf0000u | ((IU32)flags << 16) | (base & 0xff000000u));
}

static void privilege_gates(softpc_machine *machine)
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
        assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
        sas_disable_20_bit_wrapping();
        descriptor(0x10008, 0, 0x9a, 0);
        descriptor(0x10010, 0x30000, 0x92, stack32 ? 0x40 : 0);
        descriptor(0x10018, 0, 0xfa, 0);
        descriptor(0x10020, 0x20000, 0xf2, 0x40);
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
        assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 1) == SOFTPC_MACHINE_OK);
        CHECK(c_getCPL() == 0 && c_getCS() == 8 && c_getSS() == 0x10);
        CHECK(c_getEIP() == 0x6000);
        CHECK(c_getESP() == expected);
        IU32 frame = 0x30000 + (stack32 ? expected : expected & 0xffff);
        const IU32 call_values[] = {0x7005, 0x1b, 0x12345678, 0x87654321, 0x19000, 0x23};
        const IU32 int_values[] = {0x7002, 0x1b, 2, 0x19000, 0x23};
        for (unsigned i = 0; i < (interrupt ? 5u : 6u); ++i) {
            CHECK((gate32 ? sas_dw_at(frame + i * width) : sas_w_at(frame + i * width)) ==
                ((interrupt ? int_values[i] : call_values[i]) & mask));
        }
        lib_memory_copy(c_GetPhyAdd(0x6000), observe_sp, sizeof(observe_sp));
        assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 1) == SOFTPC_MACHINE_OK);
        CHECK(c_getEAX() == expected && c_getEIP() == 0x6003);
    }
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
}

static void tlb_archive_slots(softpc_machine *machine)
{
    softpc_ccpu_tlb_state saved, restored;
    lib_u8 *index = lib_allocate(SOFTPC_CCPU_FAST_TLB_PAGE_COUNT);
    lib_u8 *again = lib_allocate(SOFTPC_CCPU_FAST_TLB_PAGE_COUNT);
    assert(index && again);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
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
        const softpc_ccpu_tlb_entry_state *item = &saved.entries[set][entry];
        CHECK(item->linear_page == 0x400000 + ((set * 8 + entry) << 12));
        CHECK(item->physical_page == 0x200000 + ((set * 8 + entry) << 12));
        CHECK(item->valid == (set & 1) && item->dirty == ((entry >> 1) & 1));
        CHECK(item->mode == ((set & 2) | (entry & 1)));
    }
    flush_tlb();
    softpc_ccpu_snapshot_restore_tlb(&saved, index);
    for (unsigned set = 0; set < 4; ++set) for (unsigned entry = 0; entry < 8; ++entry) {
        IU32 la = 0x400000 + ((set * 8 + entry) << 12);
        IU32 pa = 0x200000 + ((set * 8 + entry) << 12);
        MOV_TR(6, la | ((set & 1) << 11) | 1);
        CHECK((CCPU_TR[7] & 0xfffff01c) == (pa | 0x10 | (set << 2)));
    }
    softpc_ccpu_snapshot_capture_tlb(&restored, again);
    CHECK(lib_memory_compare(&saved, &restored, sizeof(saved)) == 0);
    CHECK(lib_memory_compare(index, again, SOFTPC_CCPU_FAST_TLB_PAGE_COUNT) == 0);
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
            CHECK(CCPU_TR[7] & 0x10);
            if (!replay) replacement = CCPU_TR[7];
            else CHECK(CCPU_TR[7] == replacement);
        }
    }
    lib_release(index); lib_release(again);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
}

extern IU8 phy_r8(IU32 address);
extern IU16 phy_r16(IU32 address);
extern IU32 phy_r32(IU32 address);
extern void phy_w16(IU32 address, IU16 value);
extern void phy_w32(IU32 address, IU32 value);
extern void c_sas_storew(IU32 address, IU16 value);

static void physical_ram_access(void)
{
    IU8 *ram = c_GetPhyAdd(0x17000);
    IU8 *high = c_GetPhyAdd(0x117081);
    lib_memory_set(high, 0, 4);
    sas_enable_20_bit_wrapping();
    ram[0x81] = 0xe1;
    ram[0x82] = 0x7b;
    CHECK(phy_r16(0x117081) == 0x7be1);
    phy_w16(0x117081, 0xa2d5);
    CHECK(ram[0x81] == 0xd5 && ram[0x82] == 0xa2 && high[0] == 0);
    phy_w32(0x117081, 0x3412beefu);
    CHECK(ram[0x81] == 0xef && ram[0x84] == 0x34 && high[0] == 0);
    CHECK(phy_r32(0x117081) == 0x3412beefu);
    sas_disable_20_bit_wrapping();

    for (unsigned i = 4089; i <= 4096; ++i) {
        IU16 value = (IU16)(0xabfe + i);
        ram[i] = (IU8)value;
        ram[i + 1] = (IU8)(value >> 8);
        CHECK(phy_r16(0x17000 + i) == value);
        ram[i + 1] ^= 1;
        CHECK(phy_r16(0x17000 + i) == (value ^ 0x100));
        ram[i - 1] = ram[i + 2] = ram[i + 4] = 0x42;
        phy_w16(0x17000 + i, 0x72a1);
        CHECK(ram[i - 1] == 0x42 && ram[i] == 0xa1 && ram[i + 1] == 0x72 && ram[i + 2] == 0x42);
        phy_w32(0x17000 + i, 0x159e03c4u);
        CHECK(ram[i - 1] == 0x42 && ram[i] == 0xc4 && ram[i + 1] == 3 &&
            ram[i + 2] == 0x9e && ram[i + 3] == 0x15 && ram[i + 4] == 0x42);
        CHECK(phy_r32(0x17000 + i) == 0x159e03c4u);
    }
    ram[4095] = 0xab;
    ram[4096] = 0x77;
    ram[4097] = 0x55;
    ram[4098] = 0x66;
    sas_connect_memory(0x18000, 0x18fff, SAS_ROM);
    CHECK(phy_r16(0x17fff) == 0x77ab);
    CHECK(phy_r16(0x18001) == 0x6655);
    phy_w16(0x18001, 0xaabb);
    c_sas_storew(0x17fff, 0xccde);
    CHECK(ram[4095] == 0xde && ram[4096] == 0x77 && ram[4097] == 0x55 && ram[4098] == 0x66);
    phy_w32(0x17ffe, 0xaabb1234u);
    CHECK(phy_r32(0x17ffe) == 0x55771234u);
    sas_connect_memory(0x18000, 0x18fff, SAS_INACCESSIBLE);
    phy_w16(0x18000, 0x1122);
    phy_w32(0x18000, 0xccddeeffu);
    CHECK(ram[4096] == 0x77 && ram[4097] == 0x55);
    CHECK(phy_r32(0x17ffe) == 0xffff1234u);
    CHECK(phy_r16(0x17fff) == 0xff12);
    CHECK(phy_r16(0x18000) == 0xffff);
    sas_connect_memory(0x18000, 0x18fff, SAS_RAM);
}

static void physical_ram_tail(softpc_machine *machine)
{
    lib_u8 data[16], actual[16];
    lib_u32 length = softpc_machine_memory_bytes(machine);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    physical_ram_access();
    for (unsigned i = 0; i < sizeof(data); ++i) data[i] = 0x31u + i * 7u;
    assert(softpc_machine_write_physical(machine, length - sizeof(data),
        data, sizeof(data)) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_read_physical(machine, length - sizeof(data),
        actual, sizeof(actual)) == SOFTPC_MACHINE_OK);
    CHECK(lib_memory_compare(data, actual, sizeof(data)) == 0);
    for (unsigned width = 1; width <= 4; width *= 2)
    for (unsigned offset = width; offset <= sizeof(data); ++offset) {
        IU32 expected = 0;
        for (unsigned byte = 0; byte < width; ++byte)
            expected |= (IU32)data[sizeof(data) - offset + byte] << (8u * byte);
        IU32 address = length - offset;
        IU32 value = width == 1 ? phy_r8(address) :
            width == 2 ? phy_r16(address) : phy_r32(address);
        CHECK(value == expected);
    }
    phy_w16(length - 2, 0xee12);
    phy_w16(length - 1, 0x2345);
    CHECK(phy_r16(length - 2) == 0xee12);
    phy_w32(length - 4, 0x44332211u);
    CHECK(phy_r16(length - 4) == 0x2211 && phy_r16(length - 2) == 0x4433);
    phy_w32(length - 3, 0x88776655u);
    CHECK(phy_r32(length - 3) == 0xfefe6655u && phy_r8(length - 1) == 0x44);
    CHECK(phy_r8(length) == 0xfeu);
    CHECK(phy_r16(length - 1) == 0xfefeu);
    CHECK(phy_r16(0xfffffffful) == 0xfefeu);
    CHECK(phy_r16(length) == 0xfefeu);
    CHECK(phy_r32(length) == 0xfefefefeul);
    CHECK(phy_r8(0xfffffffcul) == 0xfeu);
    CHECK(phy_r16(0xfffffffcul) == 0xfefeu);
    CHECK(phy_r32(0xfffffffcul) == 0xfefefefeul);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
}

static void paged_word(softpc_machine *machine)
{
    /* Read, swap AL and AH, then write across two nonadjacent frames. */
    const IU8 code[] = {0xa1,0xff,0x0f, 0x86,0xe0, 0xa3,0xff,0x0f};
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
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
    assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 1) == SOFTPC_MACHINE_OK);
    CHECK((c_getEAX() & 0xffff) == 0x1234);
    CHECK(pages[16] == 0x200027);
    CHECK(pages[17] == 0x203027);
    assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 2) == SOFTPC_MACHINE_OK);
    CHECK(*c_GetPhyAdd(0x200fff) == 0x12);
    CHECK(*c_GetPhyAdd(0x203000) == 0x34);
    CHECK(*c_GetPhyAdd(0x201000) == 0xaa);
    CHECK(pages[16] == 0x200067);
    CHECK(pages[17] == 0x203067);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
}

static void write_protect(void)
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
    CHECK(lin2phy(0x400100, 1) == 0x200100); /* warm supervisor-write permission */
    pages[0] = 0x201005;
    /* An unchanged CR0 (486), or an ignored reserved WP bit (386), must
       not discard the warm translation and expose the edited page table. */
    c_setCR0(c_getCR0() | (profile486 ? 0ul : 0x10000ul));
    CHECK(lin2phy(0x400100, 1) == 0x200100);
    pages[0] = 0x200005;
    c_setCR0(c_getCR0() | 0x10000);
    checking_page = 1;
    if (setjmp(page_fault) == 0) {
        CHECK(lin2phy(0x400100, 1) == 0x200100);
        CHECK(!profile486);
    } else {
        CHECK(profile486 && fault_error == 3 && c_getCR2() == 0x400100);
    }
    checking_page = 0;
    c_setCR0(c_getCR0() & ~0x10000ul);
    CHECK(lin2phy(0x400100, 1) == 0x200100);
#ifdef SPC486
    pages[0] = 0x201005;
    CHECK(lin2phy(0x400100, 1) == 0x200100);
    INVLPG(0x400100);
    CHECK(lin2phy(0x400100, 1) == 0x201100);
#endif
    c_setCR0(original);
}

static void npx_acknowledgement(void)
{
    IU8 master, slave;
    c_setEFLAGS(0x202);
    inb(0x21, &master); inb(0xa1, &slave);
    outb(0x21, 0xff); outb(0xa1, 0xff);
    /* Observe dispatch but let the masked PIC supply the acknowledgement. */
    checking_ack = 2;
    dispatched = -1;
    DoNpxException();
    TakeNpxExceptionInt();
    CHECK(dispatched == -1 && !NpxIntrNeeded);
    outb(0xa1, slave); outb(0x21, master);
    checking_ack = 1;
    for (unsigned valid = 0; valid < 2; ++valid) {
        ack = valid ? 0x75 : -1;
        dispatched = -1;
        NpxFIP = 0x1234;
        DoNpxException();
        TakeNpxExceptionInt();
        CHECK(dispatched == (valid ? 0x75 : -1));
        CHECK(!NpxIntrNeeded);
    }
    checking_ack = 0;
    c_setEFLAGS(2);
}

extern void __real_OUT8(IU32 port, IU32 value);
static softpc_machine *wake_machine;
static unsigned wake_ip, wake_ack;

void __wrap_OUT8(IU32 port, IU32 value)
{
    if (wake_machine && port == 0xe9) softpc_machine_request_wake(wake_machine);
    else __real_OUT8(port, value);
}

static void observe_wake(void *context)
{
    wake_ip = c_getEIP();
    wake_ack = ack_count;
    softpc_machine_request_stop(context);
}

static void instruction_wake(softpc_machine *machine)
{
    /* OUT requests wake. It must retire before dispatch, without executing INC AX. */
    const IU8 code[] = {0xe6, 0xe9, 0x40, 0xfb, 0xeb, 0xfe};
    for (unsigned mode = 0; mode < 3; ++mode) {
        softpc_debug_state trace = {
            .kind = X86_DEBUG_EXECUTION_TRACE, .target_count = 2u
        };
        assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
        assert(c_setCS(0) == 0 && c_setSS(0) == 0);
        c_setEIP(0x7000); c_setESP(0x9000); c_setEFLAGS(0x202); c_setEAX(0);
        lib_memory_copy(c_GetPhyAdd(0x7000), code, sizeof(code));
        ack = -1; ack_count = 0; checking_ack = 1;
        assert(softpc_platform_set_clock_running(0));
        softpc_platform_dispatch_pending_events();
        wake_ip = wake_ack = 0;
        softpc_machine_set_executor_callback(machine, observe_wake, machine);
        if (mode == 2) softpc_machine_request_wake(machine);
        else {
            wake_machine = machine;
            softpc_debug_bind(&trace);
        }
        if (mode == 1) host_set_hw_int();
        assert(softpc_machine_run(machine) == SOFTPC_MACHINE_OK);
        softpc_debug_bind(NULL);
        softpc_machine_set_executor_callback(machine, NULL, NULL);
        wake_machine = NULL; checking_ack = 0;
        assert(softpc_platform_set_clock_running(1));
        CHECK(trace.executed == (mode == 2 ? 0u : 1u));
        CHECK(wake_ip == (mode == 2 ? 0x7000u : 0x7002u));
        CHECK(c_getEAX() == 0 && wake_ack == 0);
    }
}

static void trace_retirement(softpc_machine *machine)
{
    /* POP SS, MOV SS, IRET and STI skip the ordinary retirement path.
       The next INC must still be pending after a single step. */
    static const IU8 code[][4] = {
        {0x17, 0x40, 0xfb}, {0x8e, 0xd0, 0x40, 0xfb},
        {0xcf, 0x40, 0xfb}, {0xfb, 0x40, 0xfb}, {0x90, 0x40, 0xfb}
    };
    for (unsigned i = 0; i < sizeof(code) / sizeof(code[0]); ++i) {
        assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
        assert(c_setCS(0) == 0 && c_setSS(0) == 0);
        c_setEIP(0x7000); c_setESP(0x9000); c_setEFLAGS(2); c_setEAX(0);
        lib_memory_copy(c_GetPhyAdd(0x7000), code[i], sizeof(code[i]));
        sas_storew(0x9000, i == 2 ? 0x7001 : 0);
        sas_storew(0x9002, 0); sas_storew(0x9004, 2);
        assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 1) == SOFTPC_MACHINE_OK);
        CHECK(c_getEIP() == (i == 1 ? 0x7002u : 0x7001u) && c_getEAX() == 0);
    }
}

static void masked_irq(softpc_machine *machine)
{
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    assert(c_setCS(0x710) == 0);
    c_setEIP(0xffff); c_setEFLAGS(2);
    /* NOP wraps IP to zero. Only the wrapped stream enables interrupts. */
    *c_GetPhyAdd(0x170ff) = 0x90;
    sas_storew(0x17100, 0x90fa); /* CLI, NOP */
    sas_storew(0x7100, 0x90fb);  /* STI, NOP */
    ack = -1; ack_count = 0; checking_ack = 1;
    host_set_hw_int();
    assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 3) == SOFTPC_MACHINE_OK);
    checking_ack = 0;
    CHECK(ack_count == 1 && ack_ip == 2);
    CHECK(c_getEIP() == 2 && (cpu_interrupt_map & 1u) == 0);
}

static void hardware_acknowledgement(softpc_machine *machine)
{
    /* INTR occupies bit 0 in the CCPU pending map. */
    const lib_i32 vectors[] = {-1, 0, 255};
    const lib_u8 code[] = {0x90, 0xe9, 0xfc, 0x00}; /* NOP; JMP 7100 */
    for (lib_u32 i = 0; i < 3; ++i) {
        assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
        assert(c_setCS(0) == 0 && c_setSS(0) == 0);
        c_setEIP(0x7000); c_setESP(0x9000); c_setEFLAGS(0x202);
        lib_memory_copy(c_GetPhyAdd(0x7000), code, sizeof(code));
        sas_storew(0x7100, 0xfeeb);
        ack = vectors[i]; dispatched = -1;
        ack_count = dispatch_count = 0; checking_ack = 1;
        CHECK((cpu_interrupt_map & 1u) == 0);
        host_set_hw_int();
        CHECK((cpu_interrupt_map & 1u) != 0);
        assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR,
            0x7100) == SOFTPC_MACHINE_OK);
        checking_ack = 0;
        CHECK(ack_count == 1 && dispatch_count == (vectors[i] >= 0));
        CHECK(dispatched == vectors[i]);
        CHECK((cpu_interrupt_map & 1u) == 0);
    }
    c_setEFLAGS(2);
}

static unsigned deepest_video_entry;

static void observe_video_depth(void *unused, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    (void)unused; (void)entry;
    if (depth > deepest_video_entry) deepest_video_entry = depth;
}

static void video_reentry_capacity(softpc_machine *machine)
{
    /* Chain the real INT 10h vector. Re-enter teletype only for AH=0Ah,
       nineteen times; cursor and other BIOS operations pass through. */
    IU8 hook[] = {
        0x80,0xfc,0x0a,0x75,0x10,
        0x1e,0x50,0x31,0xc0,0x8e,0xd8,0xfe,0x0e,0x00,0x69,0x58,0x1f,
        0x74,0x02,0xb4,0x0e,0x9c,0x9a,0,0,0,0,0xcf
    };
    const IU8 outer[] = {0xb8,0x41,0x0e,0xcd,0x10,0xeb,0xfe};
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    IU16 offset = sas_w_at(0x40), segment = sas_w_at(0x42);
    hook[23] = offset; hook[24] = offset >> 8;
    hook[25] = segment; hook[26] = segment >> 8;
    assert(softpc_machine_write_physical(machine, 0x7000, hook, sizeof(hook)) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_write_physical(machine, 0x6000, outer, sizeof(outer)) == SOFTPC_MACHINE_OK);
    sas_store(0x6900, 19);
    sas_storew(0x40, 0x7000); sas_storew(0x42, 0);
    assert(c_setCS(0) == 0 && c_setSS(0) == 0);
    c_setEIP(0x6000); c_setESP(0x9000); c_setEFLAGS(2);
    c_setEBX(7); c_setECX(1);
    softpc_ccpu_lifecycle_observe(observe_video_depth, NULL);
    assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0x6005) == SOFTPC_MACHINE_OK);
    softpc_ccpu_lifecycle_observe(NULL, NULL);
    CHECK(deepest_video_entry == 20 && sas_hw_at(0x6900) == 0);
    CHECK(softpc_ccpu_lifecycle_depth() == 0);
    sas_storew(0x40, offset); sas_storew(0x42, segment);
}

static unsigned encode_branch(unsigned char *code, unsigned cs32, unsigned op32,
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

static void verify_branch_ip_width(softpc_machine *machine)
{
    /* Independent target/fall-through oracles, including the Win95 trigger:
       a 32-bit CS, 66 JECXZ and nonzero ECX must retain the high EIP bits. */
    static const unsigned long starts[][4] = {
        {0x2340, 0xfffc, 0xfffe, 0x12340},
        {0x2340, 0xfffc, 0x12340, 0x12340}
    };
    unsigned cs32, op32, addr32, kind, taken, location, backwards;
    for (cs32 = 0; cs32 < 2; ++cs32)
    for (op32 = 0; op32 < 2; ++op32)
    for (addr32 = 0; addr32 < 2; ++addr32)
    for (kind = 0; kind < 6; ++kind)
    for (taken = 0; taken < 2; ++taken)
    for (location = 0; location < 4; ++location)
    for (backwards = 0; backwards < 2; ++backwards) {
        unsigned char code[8] = {0};
        unsigned length;
        unsigned long start = starts[cs32][location];
        unsigned long displacement = backwards ? (unsigned long)-7 : 7u;
        unsigned long count, expected, flags = 2u;
        length = encode_branch(code, cs32, op32, addr32, kind, displacement);
        if (kind < 2) flags |= taken ? 0u : 0x40u;
        if (kind == 4) flags |= 0x40u;
        count = kind == 2 ? (taken ? 0u : 7u) : (taken ? 2u : 1u);
        if (!addr32) count |= 0x12340000u;
        expected = start + length;
        if (taken) {
            expected += displacement;
            if (!op32) expected &= 0xffffu;
        } else if (!cs32 && start < 0x10000u) expected &= 0xffffu;
        assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
        assert(softpc_machine_write_physical(machine,
            start, code, length) == SOFTPC_MACHINE_OK);
        c_setCS_SELECTOR(8);
        c_setCS_BASE_LIMIT_AR(0, 0xffffffffu, cs32 ? 0x409b : 0x009b);
        c_setCPL(0); c_setCR0(1);
        c_setEIP(start); c_setECX(count); c_setEFLAGS(flags);
        assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 1u) == SOFTPC_MACHINE_OK);
        if (c_getEIP() != expected)
            fprintf(stderr, "branch CS%u OP%u ADDR%u kind%u taken%u start%lx back%u: %lx != %lx\n",
                cs32, op32, addr32, kind, taken, start, backwards, c_getEIP(), expected);
        assert(c_getEIP() == expected);
        if (kind >= 3) assert(c_getECX() == (addr32 ? count - 1u :
            (count & 0xffff0000u) | ((count - 1u) & 0xffffu)));
    }
}

static void verify_return_stack_width(softpc_machine *machine)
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
        assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
        gdt[8] = gdt[9] = 0xff;
        gdt[13] = 0xfb; /* Present ring-3 code. */
        gdt[16] = gdt[17] = 0xff;
        gdt[21] = 0xf3; /* Present ring-3 writable data. */
        gdt[22] = big ? 0x40 : 0;
        for (i = 0; i < (kind ? 4u : 5u); ++i) for (j = 0; j < width; ++j)
            stack[i * width + j + (i >= 2 ? adjustment : 0)] =
                (unsigned char)(values[i] >> (8 * j));
        assert(softpc_machine_write_physical(machine, 0x700, gdt, sizeof(gdt)) == SOFTPC_MACHINE_OK);
        assert(softpc_machine_write_physical(machine, 0x900, stack, sizeof(stack)) == SOFTPC_MACHINE_OK);
        assert(softpc_machine_write_physical(machine, 0x500, code + !wide, (wide ? 2 : 1) + (kind == 2 ? 2 : 0)) == SOFTPC_MACHINE_OK);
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
        assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 1u) == SOFTPC_MACHINE_OK);
        assert(c_getCPL() == 3 && c_getEIP() == 0x600u);
        assert(c_getCS() == 0x0bu && c_getSS() == 0x13u);
        /* A 32-bit return restores ESP even when the returned SS has B=0. */
        if (wide) assert(c_getESP() == 0x12345678u + adjustment);
        else assert((c_getESP() & 0xffffu) == 0x5678u + adjustment);
    }
}

static int verify_processor(softpc_machine *machine)
{
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    CHECK(c_getEDX() == (profile486 ? 0xe401u : 0x303u));
    instructions(machine);
    privilege_gates(machine);
    tlb_archive_slots(machine);
    physical_ram_tail(machine);
    paged_word(machine);
    write_protect();
    npx_acknowledgement();
    instruction_wake(machine);
    trace_retirement(machine);
    masked_irq(machine);
    hardware_acknowledgement(machine);
    video_reentry_capacity(machine);
    verify_branch_ip_width(machine);
    verify_return_stack_width(machine);
    printf("SPC%u actual CPU dispatch/paging/NPX, 16 privilege gates: %d failures\n", profile486 ? 486 : 386, failures);
    return failures != 0;
}

int main(void)
{
    return run_processor_probe("cpu-profile.img", 16u * 1024u * 1024u + 113u, verify_processor);
}
