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
#include "machine/machine.h"
#include "../../../fixture_cleanup.h"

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

static void check_rule_reads(void)
{
    const lib_u32 offsets[] = { 0x100, 0x101, 0x103, 0x107, 0x3fff, 0xfff9, 0xfffd };
    IU32 compare = getVideocolour_comp(), care = getVideodont_care();
    IU32 shift = getVideoread_shift_count();
    lib_u32 chain, mode, plane, entry, i;
    {
        extern EVID_READ_POINTERS simple_read_evid;
        IU8 *saved = getVideoscreen_ptr();
        IU8 bytes[] = { 0x55, 0x11, 0x22, 0x33, 0x44 };
        setVideoscreen_ptr(bytes);
        r1 = (IUH)Gdp; r2 = 0xa5a5a5a5u; r3 = 1;
        simple_read_evid.d_read(1);
        assert((IU32)r2 == 0x44332211u);
        setVideoscreen_ptr(saved);
    }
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
        r1 = (IUH)Gdp; r2 = 0xa5a5a5a5u; r3 = offset;
        reader.d_read(offset);
        assert((lib_u32)r2 == expected);
    }
    setVideoread_shift_count(shift);
    /* CHAIN2 masks can differ by plane. CHAIN4 uses the port-driven matrix. */
    setVideocolour_comp(0x00ffff00u);
    setVideodont_care(0xff0000ffu);
    for (mode = 0; mode < 2; ++mode)
    for (unsigned back = 0; back < 2; ++back)
    for (entry = 0; entry < 2; ++entry)
    for (plane = 0; plane < 2; ++plane) {
        lib_u8 bytes[16], scalar[6];
        lib_u32 start = 0x108u + entry;
        EVID_READ_POINTERS reader = mode ? read_mode1_evid[1] : read_mode0_evid[1];
        for (i = 0; i < 64; ++i)
            getVideorplane()[0x400 + i] = (lib_u8)(i * 23u + (i >> 1));
        for (i = 0; i < 6; ++i) {
            unsigned address = back ? start - i : start + i;
            r1 = (IUH)Gdp; r3 = address;
            reader.b_read(address);
            scalar[i] = (lib_u8)r2;
        }
        lib_memory_set(bytes, 0xcc, sizeof(bytes));
        r1 = (IUH)Gdp; r2 = (IUH)(bytes + 8); r3 = start; r4 = 6; r5 = plane;
        if (back) reader.str_bwd_read(bytes + 8, start, 6);
        else reader.str_fwd_read(bytes + 8, start, 6);
        for (i = 0; i < 6; ++i)
            assert(bytes[plane == back ? 8 + i : 8 - i] == scalar[i]);
        {
            lib_u32 latch;
            lib_memory_copy(&latch, getVideorplane() + 4u * ((back ? start - 5u : start + 5u) & ~1u), 4);
            assert(getVideolatches() == latch);
        }
    }
    {
        lib_u8 output[16], expected[6];
        IU32 map = getVideoread_mapped_plane();
        lib_u32 backward, reverse, offset;
        setVideocolour_comp(0x00ff00ffu);
        setVideodont_care(0xff000000u);
        for (i = 0; i < 40; ++i)
            getVideorplane()[0x400 + i] = (lib_u8)(i * 23u + (i >> 1));
        for (plane = 0; plane < 4; ++plane)
        for (entry = 0; entry < 4; ++entry)
        for (backward = 0; backward < 2; ++backward)
        for (reverse = 0; reverse < 2; ++reverse) {
            setVideoread_mapped_plane(plane);
            offset = 0x100 + entry + (backward ? 5u : 0u);
            for (i = 0; i < 6; ++i) {
                lib_u32 at = backward ? offset - i : offset + i;
                const IU8 *group = getVideorplane() + 4u * at;
                expected[i] = (lib_u8)(~group[0] & group[1] & ~group[2]);
                r1 = (IUH)Gdp; r3 = at;
                read_mode1_evid[0].b_read(at);
                assert((lib_u8)r2 == expected[i]);
            }
            lib_memory_set(output, 0xcc, sizeof(output));
            r1 = (IUH)Gdp; r2 = (IUH)(output + 8); r3 = offset; r4 = 6; r5 = reverse;
            if (backward) read_mode1_evid[0].str_bwd_read(output + 8, offset, 6);
            else read_mode1_evid[0].str_fwd_read(output + 8, offset, 6);
            for (i = 0; i < 6; ++i)
                assert(output[backward == reverse ? 8 + i : 8 - i] == expected[i]);
            assert(output[2] == 0xcc && output[14] == 0xcc);
        }
        setVideoread_mapped_plane(map);
    }
    setVideocolour_comp(compare);
    setVideodont_care(care);
}

typedef lib_u8 plane_image[4u * EGA_PLANE_SIZE];

static void seed_planes(void)
{
    for (lib_u32 i = 0; i < sizeof(plane_image); ++i)
        EGA_planes[i] = (lib_u8)(i * 37u + (i >> 3));
}

static void check_plane_reads(void)
{
    lib_u32 mode, parity, slot, i, offset;
    lib_u8 output[64], first[64];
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
    /* String readers must traverse the same cells as scalar reads. */
    for (mode = 0; mode < 2; ++mode)
    for (parity = 0; parity < 2; ++parity)
    for (slot = 0; slot < 2; ++slot) {
        EVID_READ_POINTERS reader = mode ? read_mode1_evid[1] : read_mode0_evid[1];
        offset = slot ? 0x107u - parity : 0x100u + parity;
        for (i = 0; i < 4; ++i) {
            lib_u32 address = slot ? offset - i : offset + i;
            r1 = (IUH)Gdp; r3 = address;
            reader.b_read(address);
            first[i] = (lib_u8)r2;
        }
        lib_memory_set(output, 0xcc, sizeof(output));
        r1 = (IUH)Gdp; r2 = (IUH)(output + 24); r3 = offset; r4 = 4; r5 = slot;
        if (slot) reader.str_bwd_read(output + 24, offset, 4);
        else reader.str_fwd_read(output + 24, offset, 4);
        if (lib_memory_compare(first, output + 24, 4) != 0)
            fprintf(stderr, "string read mode=%u parity=%u backward=%u expected=%02x actual=%02x\n", mode, parity, slot, first[0], output[24]);
        assert(lib_memory_compare(first, output + 24, 4) == 0);
    }
}

static void check_copy_spans(lib_u8 *expected, lib_u8 *input)
{
    lib_u32 mode, parity, slot, pass, i, offset;
    /* Independent physical-plane oracle for the registered byte/word Copy fills. */
    for (parity = 0; parity < 2; ++parity)
    for (slot = 0; slot < 2; ++slot) {
        lib_u32 width = 1u << slot;
        lib_memory_set(EGA_planes, 0x5a, sizeof(plane_image));
        r1 = (IUH)Gdp; r2 = 0x100u + parity; r3 = 0x11111111u; r4 = 8u / width;
        if (slot == 0) c_ev_write_ptr.b_fill(0x100u + parity, 0x11, 8);
        else c_ev_write_ptr.w_fill(0x100u + parity, 0x1111, 4);
        for (i = 0; i < 8; ++i) {
            lib_u32 address = 0x100u + parity + i;
            if (EGA_planes[4u * (address & ~1u) + (address & 1u)] != (lib_u8)(0x11111111u >> ((i % width) * 8u)))
                fprintf(stderr, "copy fill parity=%u width=%u byte=%u actual=%02x\n", parity, width, i, EGA_planes[4u * (address & ~1u) + (address & 1u)]);
            assert(EGA_planes[4u * (address & ~1u) + (address & 1u)] ==
                (lib_u8)(0x11111111u >> ((i % width) * 8u)));
        }
    }
    /* An empty Copy must neither touch planes nor mark a dirty group. */
    lib_memory_set(EGA_planes, 0x5a, sizeof(plane_image));
    lib_memory_set(expected, 0x5a, sizeof(plane_image));
    for (mode = 0; mode < 3; ++mode) {
        setMarkPointers(mode);
        for (parity = 0; parity < 2; ++parity)
        for (slot = 0; slot < 7; ++slot) {
            IHPE source = slot < 3 ? 0x2211 : slot < 5 ? (IHPE)(input + 32) : 0x700u;
            offset = 0x100u + parity;
            setVideodirty_total(0); setVideodirty_low(0x7fffffff); setVideodirty_high(-1);
            r1 = (IUH)Gdp; r2 = offset; r3 = source; r4 = 0; r5 = slot < 5;
            switch (slot) {
            case 0: c_ev_write_ptr.b_fill(offset, 0x11, 0); break;
            case 1: c_ev_write_ptr.w_fill(offset, 0x2211, 0); break;
            case 2: c_ev_write_ptr.d_fill(offset, 0x2211, 0); break;
            case 3: case 5: c_ev_write_ptr.b_fwd_move(offset, source, 0, slot < 5); break;
            case 4: case 6: c_ev_write_ptr.b_bwd_move(offset, source, 0, slot < 5); break;
            }
            assert(getVideodirty_total() == 0 && getVideodirty_low() == 0x7fffffff && getVideodirty_high() == -1);
            assert(lib_memory_compare(EGA_planes, expected, sizeof(plane_image)) == 0);
        }
    }
    /* RAM order is reversed relative to guest offsets in both directions. */
    for (slot = 0; slot < 2; ++slot)
    for (parity = 0; parity < 8; ++parity)
    for (pass = 1; pass <= 8; ++pass) {
        offset = 0x100u + parity;
        lib_memory_set(expected, 0x5a, sizeof(plane_image));
        lib_memory_set(EGA_planes, 0x5a, sizeof(plane_image));
        for (i = 0; i < pass; ++i) {
            lib_u32 address = slot ? offset - i : offset + i;
            expected[4u * (address & ~1u) + (address & 1u)] = input[slot ? 32 + i : 32 - i];
        }
        r1 = (IUH)Gdp; r2 = offset; r3 = (IUH)(input + 32); r4 = pass; r5 = 1;
        if (slot) c_ev_write_ptr.b_bwd_move(offset, (IHPE)(input + 32), pass, TRUE);
        else c_ev_write_ptr.b_fwd_move(offset, (IHPE)(input + 32), pass, TRUE);
        assert(lib_memory_compare(expected, EGA_planes, sizeof(plane_image)) == 0);
    }
    /* A complete plane oracle also catches writes beyond the requested tail. */
    {
        const lib_u32 starts[] = { 0x100, 0x101, 0x103, 0x107, 0x3fff, 0xffe1 };
        const lib_u32 values[] = { 0x44332211u, 0x89abcdefu, 0, 0xffffffffu };
        const lib_u32 counts[] = { 1, 2, 7, 0 };
        lib_u32 start, value, count, cases = 0, failures = 0;
        for (start = 0; start < sizeof(starts) / sizeof(starts[0]); ++start)
        for (value = 0; value < sizeof(values) / sizeof(values[0]); ++value)
        for (count = 0; count < sizeof(counts) / sizeof(counts[0]); ++count) {
            lib_memory_set(EGA_planes, 0x5a, sizeof(plane_image));
            lib_memory_set(expected, 0x5a, sizeof(plane_image));
            for (i = 0; i < counts[count] * 4u; ++i) {
                lib_u32 address = starts[start] + i;
                expected[4u * (address & ~1u) + (address & 1u)] =
                    (lib_u8)(values[value] >> ((i % 4u) * 8u));
            }
            r1 = (IUH)Gdp; r2 = starts[start]; r3 = values[value]; r4 = counts[count];
            c_ev_write_ptr.d_fill(starts[start], values[value], counts[count]);
            ++cases;
            if (lib_memory_compare(EGA_planes, expected, sizeof(plane_image)) != 0)
                ++failures;
        }
        printf("CHAIN2 Copy DWORD fill: %u/%u passed\n", cases - failures, cases);
        assert(failures == 0);
    }
}

static void check_compound_writes(lib_u8 *expected)
{
    lib_u32 mode, parity, slot, pass, flag, i, offset;
    static const lib_u32 passes[] = {0, 1, 1, 4, 9, 9};
    /* Guest offsets are consecutive. The byte rule alone maps each lane
       to an odd/even plane. Compare all planes, including untouched bytes. */
    for (flag = 0; flag < 2; ++flag)
    for (mode = 0; mode < 5; ++mode)
    for (parity = 0; parity < 8; ++parity)
    for (slot = 1; slot < 6; ++slot)
    for (pass = 1; pass <= passes[slot]; ++pass) {
        const lib_u32 width = 1u << (slot % 3u);
        const lib_u32 value = flag ? 0x3c5ae197u : 0x44332211u;
        if (flag && mode == 3) {
            setVideosr_masked_val(0xffffffffu);
            setVideobit_prot_mask(0xffffffffu);
            setVideolatches(0);
        }
        offset = 0x100u + parity;
        c_ev_write_ptr = chain2_evid[mode];
        lib_memory_set(EGA_planes, 0x5a, sizeof(plane_image));
        for (i = 0; i < width * pass; ++i) {
            lib_u8 byte = (lib_u8)(value >> (8u * (i % width)));
            r1 = (IUH)Gdp; r2 = offset + i; r3 = byte;
            c_ev_write_ptr.b_write(offset + i, byte);
        }
        lib_memory_copy(expected, EGA_planes, sizeof(plane_image));
        lib_memory_set(EGA_planes, 0x5a, sizeof(plane_image));
        r1 = (IUH)Gdp; r2 = offset; r3 = value; r4 = pass;
        switch (slot) {
        case 1: c_ev_write_ptr.w_write(offset, (lib_u16)value); break;
        case 2: c_ev_write_ptr.d_write(offset, value); break;
        case 3: c_ev_write_ptr.b_fill(offset, (lib_u8)value, pass); break;
        case 4: c_ev_write_ptr.w_fill(offset, (lib_u16)value, pass); break;
        case 5: c_ev_write_ptr.d_fill(offset, value, pass); break;
        }
        assert(lib_memory_compare(expected, EGA_planes, sizeof(plane_image)) == 0);
    }
}

static void check_write_reentry(lib_u8 *expected, lib_u8 *input, IU8 *video_copy)
{
    lib_u32 mode, parity, slot, pass, flag, i, offset;
    for (mode = 0; mode < 5; ++mode)
    for (parity = 0; parity < 4; ++parity) {
        offset = 0x100u + parity;
        c_ev_write_ptr = chain2_evid[mode];
        /* Exercise all compound entries with valid native RAM pointers.
           Replay checks stable output and a scalar sentinel checks that nested
           returns leave the next ordinary call usable. No missing video-source
           bulk callback is manufactured by this fixture. */
        for (slot = 0; slot < 12; ++slot)
        for (flag = 1; flag <= (mode == 4 && slot >= 6 ? 2u : 1u); ++flag)
        for (pass = 0; pass < 2; ++pass) {
            IBOOL in_ram = flag == 1;
            IHPE source = in_ram ? (IHPE)(input + ((slot & 1u) ? 64u : 32u) + (parity & 1u)) : (IHPE)0x700u;
            seed_planes();
            int move = mode < 4 && slot >= 6 && slot <= 9;
            if (move) {
                setVideodirty_total(0);
                lib_memory_set(video_copy, 0, EGA_PLANE_SIZE);
            }
            r1 = (IUH)Gdp; r2 = offset; r3 = 0xa5; r4 = 4; r5 = in_ram;
            if (slot >= 6) r3 = (IUH)source;
            switch (slot) {
            case 0: c_ev_write_ptr.b_write(offset, 0xa5); break;
            case 1: c_ev_write_ptr.w_write(offset, 0xa5); break;
            case 2: c_ev_write_ptr.d_write(offset, 0xa5); break;
            case 3: c_ev_write_ptr.b_fill(offset, 0xa5, 4); break;
            case 4: c_ev_write_ptr.w_fill(offset, 0xa5, 4); break;
            case 5: c_ev_write_ptr.d_fill(offset, 0xa5, 4); break;
            case 6: c_ev_write_ptr.b_fwd_move(offset, source, 4, in_ram); break;
            case 7: c_ev_write_ptr.b_bwd_move(offset, source, 4, in_ram); break;
            case 8: c_ev_write_ptr.w_fwd_move(offset, source, 4, in_ram); break;
            case 9: c_ev_write_ptr.w_bwd_move(offset, source, 4, in_ram); break;
            case 10: c_ev_write_ptr.d_fwd_move(offset, source, 4, in_ram); break;
            case 11: c_ev_write_ptr.d_bwd_move(offset, source, 4, in_ram); break;
            }
            if (move) {
                assert(getVideodirty_total() == (slot < 8 ? 4 : 8));
                assert(video_copy[offset >> 2]);
                for (i = 0x380; i < 0x480; ++i)
                    if (EGA_planes[i] != (lib_u8)(i * 37u + (i >> 3)))
                        assert(video_copy[i >> 4]);
            }
            r1 = (IUH)Gdp; r2 = 0x500; r3 = 0x69;
            c_ev_write_ptr.b_write(0x500, 0x69);
            if (!pass) lib_memory_copy(expected, EGA_planes, sizeof(plane_image));
            else assert(lib_memory_compare(expected, EGA_planes, sizeof(plane_image)) == 0);
        }
    }
}

static void check_read_reentry(void)
{
    lib_u32 mode, parity, slot, pass, flag, i, offset;
    lib_u8 output[64], first[64];
    seed_planes();
    for (mode = 0; mode < 2; ++mode)
    for (parity = 0; parity < 4; ++parity)
    for (slot = 0; slot < 5; ++slot)
    for (flag = 0; flag < (slot >= 3 ? 2u : 1u); ++flag) {
        EVID_READ_POINTERS reader = mode ? read_mode1_evid[1] : read_mode0_evid[1];
        lib_u32 first_value = 0;
        offset = 0x100u + parity;
        for (pass = 0; pass < 2; ++pass) {
            lib_memory_set(output, 0xcc, sizeof(output));
            r1 = (IUH)Gdp; r2 = (IUH)(output + 24u);
            r3 = offset; r4 = 4; r5 = flag;
            switch (slot) {
            case 0: reader.b_read(offset); break;
            case 1: reader.w_read(offset); break;
            case 2: reader.d_read(offset); break;
            case 3: reader.str_fwd_read(output + 24u, offset, 4); break;
            case 4: reader.str_bwd_read(output + 24u, offset, 4); break;
            }
            if (!pass) {
                first_value = (lib_u32)r2;
                lib_memory_copy(first, output, sizeof(first));
            } else {
                if (slot < 3) assert(first_value == (lib_u32)r2);
                assert(lib_memory_compare(first, output, sizeof(first)) == 0);
            }
            for (i = 0; i < 8; ++i) {
                assert(output[i] == 0xcc);
                assert(output[sizeof(output) - 1u - i] == 0xcc);
            }
        }
    }
}

static void check_move_damage(lib_u8 *expected, lib_u8 *input, IU8 *video_copy)
{
    lib_u32 mode, parity, slot, pass, flag, i, offset;
    for (mode = 0; mode < 5; ++mode)
    for (slot = 0; slot < (mode == 4 ? 1u : 2u); ++slot) {
        lib_u32 width = slot + 1u;
        c_ev_write_ptr = chain2_evid[mode];
        lib_memory_set(video_copy, 0, EGA_PLANE_SIZE);
        setVideodirty_low(0x7fffffff); setVideodirty_high(-1);
        r1 = (IUH)Gdp; r2 = 0x108; r3 = (IHPE)(input + 32); r4 = 7; r5 = TRUE;
        if (slot) c_ev_write_ptr.w_bwd_move(0x108, (IHPE)(input + 32), 7, TRUE);
        else c_ev_write_ptr.b_bwd_move(0x108, (IHPE)(input + 32), 7, TRUE);
        assert(getVideodirty_high() <= 0x43);
        for (i = 0x108 - 6 * width; i < 0x108 + width; ++i)
            assert(video_copy[i >> 2] != 0);
    }
    c_ev_write_ptr = chain2_evid[4];
    for (slot = 0; slot < 2; ++slot)
    for (parity = 0; parity < 2; ++parity)
    for (flag = 0; flag < 2; ++flag)
    for (pass = 9; pass > 0; --pass) {
        lib_u32 source = 0x700 + flag, count = pass - 1;
        offset = 0x108 + parity;
        lib_memory_set(EGA_planes, 0x5a, sizeof(plane_image));
        lib_memory_set(expected, 0x5a, sizeof(plane_image));
        for (i = 0; i < count; ++i) {
            lib_u32 address = slot ? offset - i : offset + i;
            lib_u32 cell = slot ? 0x1c0 + flag - i : 0x1c0 + flag + i;
            lib_u32 from = 4u * (cell & ~1u) + (cell & 1u);
            expected[from] = EGA_planes[from] = (lib_u8)(0x30 + i);
            expected[4u * (address & ~1u) + (address & 1u)] = expected[from];
        }
        r1 = (IUH)Gdp; r2 = offset; r3 = source; r4 = count; r5 = FALSE;
        if (slot) c_ev_write_ptr.b_bwd_move(offset, source, count, FALSE);
        else c_ev_write_ptr.b_fwd_move(offset, source, count, FALSE);
        assert(lib_memory_compare(expected, EGA_planes, sizeof(plane_image)) == 0);
    }
    lib_memory_set(video_copy, 0, EGA_PLANE_SIZE);
    setVideodirty_low(0x7fffffff); setVideodirty_high(-1);
    r1 = (IUH)Gdp; r2 = 0x103; r3 = 0x12345678;
    c_ev_write_ptr.d_write(0x103, 0x12345678);
    assert(video_copy[0x40] && video_copy[0x41]);
    assert(getVideodirty_high() == 0x41);
}

static void check_chain2_continuations(void)
{
    static plane_image expected;
    lib_u8 input[128];
    EVID_WRT_POINTERS saved = c_ev_write_ptr;
    IU8 *video_copy = getVideovideo_copy();
    for (lib_u32 i = 0; i < sizeof(input); ++i) input[i] = (lib_u8)(i * 17u + 0x35u);
    check_rule_reads();
    check_plane_reads();
    check_copy_spans(expected, input);
    check_compound_writes(expected);
    check_write_reentry(expected, input, video_copy);
    check_read_reentry();
    check_move_damage(expected, input, video_copy);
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
