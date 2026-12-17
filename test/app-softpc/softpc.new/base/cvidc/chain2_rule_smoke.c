#include "lib/types/types_interface.h"
#include "insignia.h"
#include "host_def.h"
#include "j_c_lang.h"
#include "cpu_vid.h"
#include "egacpu.h"
#include "egaports.h"
#undef const
#include <assert.h>
#include <stdio.h>
#include "machine/machine_interface.h"
#include "../../../fixture_cleanup_interface.h"

extern void c_setAH(IU8 value);
extern void c_setAL(IU8 value);
extern void c_setBX(IU16 value);
extern void (*BIOS[256])(void);
extern void host_timer_event(void);
extern void setMarkPointers(IUH value);

extern IHP Gdp;
extern IU8 *EGA_planes;
extern EVID_WRT_POINTERS c_ev_write_ptr, chain2_evid[];
extern EVID_READ_POINTERS read_mode0_evid[], read_mode1_evid[];

extern sys_addr gvi_pc_low_regen;
extern void c_sas_store(IU32 address, IU8 value);
extern void c_sas_storew(IU32 address, IU16 value);
extern void c_sas_storedw(IU32 address, IU32 value);
extern void c_sas_fills(IU32 address, IU8 value, IU32 count);
extern void c_sas_fillsw(IU32 address, IU16 value, IU32 count);
extern void c_sas_fillsdw(IU32 address, IU32 value, IU32 count);
extern void c_sas_move_bytes_forward(IU32 src, IU32 dest, IU32 count);
extern IU8 c_sas_hw_at(IU32 address);

static void check_word_reads(void)
{
    const lib_u32 offsets[] = { 0x100, 0x101, 0x103, 0x107, 0x3fff, 0xfff9, 0xfffd };
    IU32 compare = getVideocolour_comp(), care = getVideodont_care();
    IU32 shift = getVideoread_shift_count();
    lib_u32 chain, mode, plane, entry, i;
    setVideocolour_comp(0);
    setVideodont_care(0);
    for (chain = 0; chain < 3; ++chain)
    for (mode = 0; mode < 2; ++mode)
    for (plane = 0; plane < (chain ? 1u : 4u); ++plane)
    for (entry = 0; entry < sizeof(offsets) / sizeof(offsets[0]); ++entry) {
        lib_u32 offset = offsets[entry];
        lib_u32 expected = mode && chain != 2 ? 0x40302010u : 0x44332211u;
        EVID_READ_POINTERS reader = mode ? read_mode1_evid[chain] : read_mode0_evid[chain];
        setVideoread_shift_count(plane * 8u);
        /* Seed distinct adjacent bytes so a second WORD at +4 or +8 cannot pass. */
        for (i = 0; i < 10; ++i) {
            lib_u32 address = offset + i;
            lib_u8 value = (lib_u8)(0x11u * (i + 1u));
            if (!chain) {
                lib_u32 lane;
                for (lane = 0; lane < 4; ++lane)
                    EGA_planes[4u * address + lane] = mode ?
                        (lib_u8)(value & ~(1u << lane)) : value;
            } else if (chain == 1) {
                lib_u32 physical = 4u * (address & ~1u) + (address & 1u);
                EGA_planes[physical] = value;
                EGA_planes[physical + 2u] = 0xf0;
            } else EGA_planes[address] = value;
        }
        for (i = 0; i < 4; i += 2) {
            r1 = (IUH)Gdp; r3 = offset + i;
            reader.w_read(offset + i);
            assert((lib_u16)r2 == (lib_u16)(expected >> (8u * i)));
            if (chain == 1) {
                lib_u32 latch;
                lib_memory_copy(&latch, EGA_planes + 4u * ((offset + i + 1) & ~1u), 4);
                assert(getVideolatches() == latch);
            }
        }
    }
    setVideocolour_comp(compare);
    setVideodont_care(care);
    setVideoread_shift_count(shift);
}

typedef lib_u8 plane_image[4u * EGA_PLANE_SIZE];

static void check_plane_reads(void)
{
    lib_u32 i;
    /* Odd/even selects a plane without compacting its address. Independent
       physical offsets distinguish adjacent cells and preserve font planes. */
    lib_memory_set(EGA_planes, 0x5a, sizeof(plane_image));
    c_ev_write_ptr = chain2_evid[4];
    for (i = 0; i < 8; ++i) {
        r1 = (IUH)Gdp; r2 = 0x100u + i; r3 = 0x30u + i;
        c_ev_write_ptr.b_write(0x100u + i, 0x30u + i);
    }
    for (i = 0; i < 4; ++i) {
        assert(EGA_planes[0x400u + i * 8u] == 0x30u + i * 2u);
        assert(EGA_planes[0x401u + i * 8u] == 0x31u + i * 2u);
        assert(EGA_planes[0x402u + i * 8u] == 0x5a);
        assert(EGA_planes[0x404u + i * 8u] == 0x5a);
        r1 = (IUH)Gdp; r3 = 0x100u + i * 2u;
        read_mode0_evid[1].w_read(0x100u + i * 2u);
        assert((lib_u16)r2 == (lib_u16)((0x31u + i * 2u) * 256u + 0x30u + i * 2u));
    }
    for (i = 0; i < 7; ++i) {
        r1 = (IUH)Gdp; r3 = 0x100u + i;
        read_mode0_evid[1].w_read(0x100u + i);
        assert((lib_u16)r2 == (lib_u16)((0x31u + i) * 256u + 0x30u + i));
    }
}

static void check_copy_spans(lib_u8 *expected)
{
    const lib_u32 starts[] = { 0x100, 0x101, 0x103, 0x107, 0x3fff, 0xffe1 };
    const lib_u32 values[] = { 0x44332211u, 0x89abcdefu, 0, 0xffffffffu };
    const lib_u32 counts[] = { 1, 2, 7, 0 };
    for (unsigned width = 1; width <= 4; width *= 2)
    for (unsigned start = 0; start < sizeof(starts) / sizeof(starts[0]); ++start)
    for (unsigned value = 0; value < sizeof(values) / sizeof(values[0]); ++value)
    for (unsigned count = 0; count < sizeof(counts) / sizeof(counts[0]); ++count) {
        IU32 dest = gvi_pc_low_regen + starts[start];
        lib_memory_set(EGA_planes, 0x5a, sizeof(plane_image));
        lib_memory_set(expected, 0x5a, sizeof(plane_image));
        for (unsigned i = 0; i < counts[count] * width; ++i) {
            lib_u32 address = starts[start] + i;
            expected[4u * (address & ~1u) + (address & 1u)] =
                (lib_u8)(values[value] >> ((i % width) * 8u));
        }
        setVideodirty_total(0);
        switch (width) {
        case 1: c_sas_fills(dest, (IU8)values[value], counts[count]); break;
        case 2: c_sas_fillsw(dest, (IU16)values[value], counts[count]); break;
        case 4: c_sas_fillsdw(dest, values[value], counts[count]); break;
        }
        if (!counts[count]) assert(getVideodirty_total() == 0);
        assert(lib_memory_compare(EGA_planes, expected, sizeof(plane_image)) == 0);
    }
}

static void check_compound_writes(lib_u8 *expected)
{
    for (unsigned flag = 0; flag < 2; ++flag)
    for (unsigned mode = 0; mode < 5; ++mode)
    for (unsigned offset = 0x100; offset < 0x108; ++offset)
    for (unsigned width = 2; width <= 4; width += 2) {
        const lib_u32 value = flag ? 0x3c5ae197u : 0x44332211u;
        if (flag && mode == 3) {
            setVideosr_masked_val(0xffffffffu);
            setVideobit_prot_mask(0xffffffffu);
            setVideolatches(0);
        }
        c_ev_write_ptr = chain2_evid[mode];
        lib_memory_set(EGA_planes, 0x5a, sizeof(plane_image));
        for (unsigned i = 0; i < width; ++i) {
            lib_u8 byte = (lib_u8)(value >> (8u * i));
            r1 = (IUH)Gdp; r2 = offset + i; r3 = byte;
            c_ev_write_ptr.b_write(offset + i, byte);
        }
        lib_memory_copy(expected, EGA_planes, sizeof(plane_image));
        lib_memory_set(EGA_planes, 0x5a, sizeof(plane_image));
        if (width == 2) c_sas_storew(gvi_pc_low_regen + offset, (IU16)value);
        else c_sas_storedw(gvi_pc_low_regen + offset, value);
        assert(lib_memory_compare(expected, EGA_planes, sizeof(plane_image)) == 0);
    }
}

static void check_move_damage(lib_u8 *expected, IU8 *video_copy)
{
    lib_u32 parity, slot, pass, flag, i, offset;
    c_ev_write_ptr = chain2_evid[4];
    setMarkPointers(2);
    for (slot = 0; slot < 2; ++slot)
    for (parity = 0; parity < 2; ++parity)
    for (flag = 0; flag < 2; ++flag)
    for (pass = 9; pass > 0; --pass) {
        lib_u32 source = 0x1c0 + flag, count = pass - 1;
        offset = 0x108 + parity;
        lib_memory_set(EGA_planes, 0x5a, sizeof(plane_image));
        lib_memory_set(expected, 0x5a, sizeof(plane_image));
        for (i = 0; i < count; ++i) {
            lib_u32 address = slot ? offset - i : offset + i;
            lib_u32 cell = slot ? source - i : source + i;
            lib_u32 from = 4u * (cell & ~1u) + (cell & 1u);
            expected[from] = EGA_planes[from] = (lib_u8)(0x30 + i);
            expected[4u * (address & ~1u) + (address & 1u)] = expected[from];
        }
        if (slot) {
            for (i = 0; i < count; ++i)
                c_sas_store(gvi_pc_low_regen + offset - i, c_sas_hw_at(gvi_pc_low_regen + source - i));
        } else c_sas_move_bytes_forward(gvi_pc_low_regen + source, gvi_pc_low_regen + offset, count);
        assert(lib_memory_compare(expected, EGA_planes, sizeof(plane_image)) == 0);
    }
    lib_memory_set(video_copy, 0, EGA_PLANE_SIZE);
    setVideodirty_low(0x7fffffff); setVideodirty_high(-1);
    c_sas_storedw(gvi_pc_low_regen + 0x103, 0x12345678);
    assert(video_copy[0x40] && video_copy[0x41]);
    assert(getVideodirty_high() == 0x41);
}

static void check_chain2_continuations(void)
{
    static plane_image expected;
    EVID_WRT_POINTERS saved = c_ev_write_ptr;
    IU8 *video_copy = getVideovideo_copy();
    check_word_reads();
    check_plane_reads();
    check_copy_spans(expected);
    check_compound_writes(expected);

    check_move_damage(expected, video_copy);
    c_ev_write_ptr = saved;
}

int main(void)
{
    softpc_machine_options options = { "chain2.img", NULL };
    softpc_machine *machine = NULL;
    IU8 boot[512] = {0};
    FILE *file = fopen(options.floppy_path, "wb");
    assert(file);
    boot[510] = 0x55; boot[511] = 0xaa;
    assert(fwrite(boot, 1, sizeof(boot), file) == sizeof(boot));
    assert(fclose(file) == 0);
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    c_setAH(0x6f); c_setAL(5); c_setBX(0x63);
    BIOS[0x42]();
    host_timer_event(); host_timer_event();
    assert(EGA_CPU.chain == CHAIN2);
    setMarkPointers(2);
    setVideov7_bank_vid_copy_off(0);
    check_chain2_continuations();
    assert(softpc_machine_destroy(machine) == SOFTPC_MACHINE_OK);
    assert(softpc_test_remove_image(options.floppy_path));
    return 0;
}
