#include "lib/types/types_interface.h"
#include "machine/machine_interface.h"
#include "compat/ccpu/abi_interface.h"
#include "insignia.h"
#include "host_def.h"
#include "sas.h"
#undef const
#include "../../../fixture_cleanup_interface.h"
#include "../../../fixture_floppy_interface.h"
#include <assert.h>
#include <stdio.h>

extern void c_setCPL(ISM32 value);
extern void c_setVM(ISM32 value);
extern void flush_tlb(void);
extern IU8 *c_GetPhyAdd(IU32 address);
extern IBOOL __real_xtrn2phy(IU32 address, IUM8 access, IU32 *physical);
extern void __real_host_simulate(void);
static int probing, mapped, translations, fallback;
static IUM8 requested;
static int force_fallback;

/* Permission cases observe the real mapper and substitute the nested handler.
   Width cases force one outer miss, then execute the original ROM fallback. */
IBOOL __wrap_xtrn2phy(IU32 address, IUM8 access, IU32 *physical)
{
    if (force_fallback && address == 0x6100) {
        force_fallback = 0;
        return FALSE;
    }
    IBOOL result = __real_xtrn2phy(address, access, physical);
    if (probing && address >= 0x400100 && address < 0x400104) {
        ++translations; requested = access; mapped = result;
    }
    return result;
}
void __wrap_host_simulate(void)
{
    if (!probing) {
        __real_host_simulate();
        return;
    }
    ++fallback;
    assert(c_getCS() == 0xf000);
    c_setEAX(0x5a);
}

/* Force only the outer mapping attempt to fallback; the real CPU then reads
   valid memory through the unchanged embedded BIOS, without a mock EAX value. */
static IU32 read_width(IU32 address, unsigned width)
{
    if (width == 1) return sas_hw_at(address);
    if (width == 2) return sas_w_at(address);
    return sas_dw_at(address);
}

static unsigned verify_fallback_width(void)
{
    static const IU32 values[] = { 0x12345678ul, 0xfedcba98ul };
    unsigned pattern, width, failures = 0;
    c_setVM(0); c_setCPL(0); c_setEFLAGS(2);
    c_setVM(1); c_setCPL(3);
    assert(c_setCS(0x1000) == 0 && c_setDS(0) == 0);
    for (pattern = 0; pattern < 2; ++pattern)
    for (width = 1; width <= 4; width *= 2) {
        IU32 result, expected = values[pattern];
        IU32 mask = width == 4 ? 0xfffffffful : (1ul << (width * 8)) - 1;
        IU16 cs = c_getCS(), ds = c_getDS();
        lib_memory_copy(c_GetPhyAdd(0x6100), &expected, 4);
        c_setEAX(0xaabbccdd); c_setEDX(0x13572468);
        c_setEBP(0x24681357); c_setEIP(0x1234);
        flush_tlb(); force_fallback = 1;
        result = read_width(0x6100, width);
        assert(!force_fallback);
        assert(c_getCS() == cs && c_getDS() == ds && c_getEIP() == 0x1234);
        assert(c_getEAX() == 0xaabbccdd && c_getEDX() == 0x13572468 &&
            c_getEBP() == 0x24681357);
        if (result != (expected & mask)) {
            ++failures;
            fprintf(stderr, "BIOS fallback V86 width=%u expected=%08lx actual=%08lx\n",
                width, expected & mask, result);
        }
    }
    c_setVM(0); c_setCPL(0);
    printf("BIOS original-ROM fallback: %u/6 passed\n", 6 - failures);
    return failures;
}

static void verify_linear_pages(IU32 *pages)
{
    IU8 source[4098], copy[4098];
    for (unsigned i = 0; i < sizeof(source); ++i)
        source[i] = (IU8)(i ^ (i >> 8));
    pages[0x201] = 0x220007;
    flush_tlb();
    sas_stores(0x200fff, source, sizeof(source));
    assert(*c_GetPhyAdd(0x200fff) == source[0]);
    assert(*c_GetPhyAdd(0x202000) == source[4097]);
    for (unsigned i = 0; i < 4096; ++i)
        assert(c_GetPhyAdd(0x220000)[i] == source[i + 1]);

    sas_connect_memory(0x220000, 0x220fff, SAS_ROM);
    lib_memory_set(copy, 0xea, sizeof(copy));
    sas_stores(0x200fff, copy, sizeof(copy));
    sas_loads(0x200fff, copy, sizeof(copy));
    assert(copy[0] == 0xea && copy[4097] == 0xea);
    for (unsigned i = 1; i <= 4096; ++i) assert(copy[i] == source[i]);
    sas_connect_memory(0x220000, 0x220fff, SAS_RAM);
    pages[0x201] = 0x201007;
    flush_tlb();
}

static void verify_linear_aliases(void)
{
    IU8 *ram = c_GetPhyAdd(0x8200);
    sas_enable_20_bit_wrapping();
    /* XP copies forward. Each byte sees the previous byte's write. */
    lib_memory_set(ram, 0, 64);
    ram[0] = 0x5a;
    sas_stores(0x108201, ram, 63);
    for (unsigned i = 1; i < 64; ++i) assert(ram[i] == 0x5a);
    ram[0] = 0xa5;
    sas_loads(0x108200, ram + 1, 63);
    for (unsigned i = 1; i < 64; ++i) assert(ram[i] == 0xa5);
    sas_disable_20_bit_wrapping();
}

int main(void)
{
    softpc_machine_options options = { "bios-access.img", NULL };
    softpc_machine *machine = NULL;
    IU32 *directory, *pages, *target;
    unsigned state, page, write, width, i, failures = 0, cases = 0;
    unsigned long original_cr0, original_flags;
    softpc_test_write_idle_sector(options.floppy_path);
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    original_cr0 = c_getCR0(); original_flags = c_getEFLAGS();
    verify_linear_aliases();
    directory = (IU32 *)c_GetPhyAdd(0x300000);
    pages = (IU32 *)c_GetPhyAdd(0x301000);
    target = (IU32 *)c_GetPhyAdd(0x302000);
    lib_memory_set(directory, 0, 4096);
    lib_memory_set(target, 0, 4096);
    for (i = 0; i < 1024; ++i) pages[i] = i * 4096u | 7u;
    directory[0] = 0x301007;
    c_setCR3(0x300000);
    c_setCR0(original_cr0 | 0x80000001ul);
    verify_linear_pages(pages);
    for (state = 0; state < 5; ++state)
    for (page = 0; page < 4; ++page)
    for (write = 0; write < 2; ++write)
    for (width = 1; width <= 4; ++width) {
        unsigned cpl = state == 4 ? 3 : state;
        unsigned user = page >> 1, writable = page & 1;
        int allowed = cpl < 3 || (user && (!write || writable));
        /* Width three exercises the string API alongside scalar widths. */
        int accesses = width == 3 && !allowed ? 3 : 1;
        IU32 result = 0, mask = width == 4 ? 0xfffffffful : (1ul << (width * 8)) - 1;
        IU8 *data = c_GetPhyAdd(0x200100);
        directory[1] = 0x302001 | (user << 2) | (writable << 1);
        target[0] = 0x200001 | (user << 2) | (writable << 1);
        flush_tlb();
        c_setEFLAGS((original_flags & ~0x20000ul) | (state == 4 ? 0x20000ul : 0));
        c_setVM(state == 4);
        c_setCPL((ISM32)cpl);
        lib_memory_set(data, 0x5a, 4);
        translations = fallback = 0; probing = 1;
        if (width == 3) {
            IU8 src[] = { 0xa5, 0xa5, 0xa5 };
            if (write) sas_stores(0x400100, src, sizeof(src));
            else sas_loads(0x400100, (IU8 *)&result, sizeof(src));
        } else if (write) {
            if (width == 1) sas_store(0x400100, 0xa5);
            else if (width == 2) sas_storew(0x400100, 0xa5a5);
            else sas_storedw(0x400100, 0xa5a5a5a5);
        } else {
            result = read_width(0x400100, width);
        }
        probing = 0; ++cases;
        if (translations != accesses || requested != (write | (cpl == 3 ? 2 : 0) |
            (state == 4 ? 4 : 0)) || mapped != allowed ||
            fallback != (state == 4 && !allowed ? accesses : 0) ||
            (!write && allowed && result != (0x5a5a5a5aul & mask)) ||
            (write && data[0] != (allowed ? 0xa5 : 0x5a))) {
            ++failures;
            fprintf(stderr, "BIOS access state=%u page=%u write=%u width=%u request=%u "
                "mapped=%d translations=%d fallback=%d\n",
                state, page, write, width, requested, mapped, translations, fallback);
        }
    }
    c_setVM(0); c_setCPL(0); c_setEFLAGS(original_flags); c_setCR0(original_cr0);
    c_setCR0(original_cr0 | 0x80000001ul);
    failures += verify_fallback_width();
    c_setCR0(original_cr0);
    assert(softpc_machine_destroy(machine) == SOFTPC_MACHINE_OK);
    assert(softpc_test_remove_image(options.floppy_path));
    printf("BIOS page access: %u cases, combined failures=%u\n", cases, failures);
    return failures != 0;
}
