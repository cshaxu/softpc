#include "lib/types/memory_interface.h"
#include "compat/ccpu/abi_interface.h"
#include "insignia.h"
#include "host_def.h"
#include "bios.h"
#include "xt.h"
#include "gmi.h"
#include "gfx_upd.h"
#include "egamode.h"
#include "gvi.h"
#include "egagraph.h"
#include "egaports.h"
#include "egavideo.h"
#include "egacpu.h"
#include "config.h"
#include "vgaports.h"
#include "compat/dib_surface_interface.h"
#include "softpc.new/host/inc/nt_graph.h"
#include "cpu_vid.h"
#include "j_c_lang.h"
#include "gdpvar.h"

#include "video_probe_interface.h"
#undef const
#include <assert.h>
#include <stdio.h>
#include <limits.h>

extern EVID_WRT_POINTERS chain2_evid[];
extern IHP Gdp;
extern void setMarkPointers(IUH markset);

typedef struct {
    void (*paint)(int, int, int, int, int);
    int x_pixels, width_pixels, y_pixels, source_group;
} painter_probe;

static void check_paint(const painter_probe *p, unsigned char *guard,
    int offset, int x, int y, int width, int height, int expected_w,
    int expected_h)
{
    int dx, dy;
    long left, top, right, bottom;
    lib_size size = (lib_size)sc.PC_W_Width * sc.PC_W_Height;
    lib_memory_set(guard, 0xa5, size + 32u);
    (void)softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom);
    p->paint(offset, x, y, width, height);
    if (p->paint == nt_vga_med_graph_std) {
        int dirty = softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom);
        assert(dirty == (expected_w > 0 && expected_h > 0));
        if (dirty) {
            assert(left == x * 8 && top == y * 2);
            assert(right == left + expected_w * 8 - 1 && bottom == top + expected_h * 2 - 1);
        }
    }
    for (dy = 0; dy < sc.PC_W_Height; ++dy)
        for (dx = 0; dx < sc.PC_W_Width; ++dx) {
            int inside = expected_w > 0 && expected_h > 0 &&
                dx >= x * p->x_pixels && dy >= y * p->y_pixels &&
                dx < x * p->x_pixels + expected_w * p->width_pixels &&
                dy < y * p->y_pixels + expected_h * p->y_pixels;
            assert(guard[16u + (lib_size)dy * sc.PC_W_Width + dx] ==
                (inside ? 0 : 0xa5));
        }
    for (dx = 0; dx < 16; ++dx) {
        assert(guard[dx] == 0xa5);
        assert(guard[16u + size + dx] == 0xa5);
    }
}

void verify_painter_bounds(void)
{
    static const painter_probe painters[] = {
        { nt_ega_lo_graph_std, 2, 16, 2, 4 },
        { nt_ega_med_graph_std, 1, 8, 2, 4 },
        { nt_ega_hi_graph_std, 1, 8, 1, 4 },
        { nt_vga_graph_std, 2, 2, 2, 1 },
        { nt_vga_med_graph_std, 8, 8, 2, 4 },
        { nt_vga_hi_graph_std, 8, 8, 1, 4 },
        { nt_v7vga_hi_graph_std, 1, 1, 1, 1 }
    };
    void *saved = sc.ConsoleBufInfo.lpBitMap;
    lib_size size = (lib_size)sc.PC_W_Width * sc.PC_W_Height;
    unsigned char *guard = lib_allocate(size + 32u);
    lib_size i;
    assert(guard != NULL);
    nt_init_ega_lo_graph();
    lib_memory_set(EGA_planes, 0, 4u * EGA_PLANE_SIZE);
    sc.ConsoleBufInfo.lpBitMap = guard + 16u;
    for (i = 0; i < sizeof(painters) / sizeof(painters[0]); ++i) {
        const painter_probe *p = &painters[i];
        int x = (sc.PC_W_Width - p->width_pixels) / p->x_pixels;
        int y = sc.PC_W_Height / p->y_pixels - 1;
        int capacity = 4 * EGA_PLANE_SIZE / p->source_group;
        /* Use bounded requests for the doubled VGA modes. */
        int extent = p->paint == nt_vga_graph_std ||
            p->paint == nt_vga_med_graph_std ? 2 : INT_MAX;
        if (p->paint == nt_vga_med_graph_std) {
            int saved_height = sc.PC_W_Height;
            int pitch = get_offset_per_line();
            set_offset_per_line(sc.PC_W_Width / 8);
            check_paint(p, guard, 0, 0, 0, x + 1, y + 1, x + 1, y + 1);
            set_offset_per_line(0);
            check_paint(p, guard, 0, 0, 0, 1, 1, 0, 0);
            set_offset_per_line(1024);
            check_paint(p, guard, 0, x + 1, 0, 1, 1, 0, 0);
            check_paint(p, guard, capacity - 1, 0, 0, 1, 1, 1, 1);
            check_paint(p, guard, capacity - 1025, 3, 4, 2, 2, 2, 1);
            check_paint(p, guard, capacity - 1, 0, 0, 2, 2, 1, 1);
            set_offset_per_line(pitch);
            sc.PC_W_Height = 399;
            check_paint(p, guard, 0, 0, 198, 1, 2, 1, 1);
            check_paint(p, guard, 0, 0, 199, 1, 1, 0, 0);
            sc.PC_W_Height = saved_height;
        }
        check_paint(p, guard, 0, 8, 2, 2, 2, 2, 2);
        check_paint(p, guard, 0, 0, 0, 1, 0, 0, 0);
        check_paint(p, guard, 0, 0, 0, 0, 1, 0, 0);
        check_paint(p, guard, 0, 0, 0, -1, 1, 0, 0);
        check_paint(p, guard, 0, 0, 0, 1, -1, 0, 0);
        check_paint(p, guard, 0, INT_MAX, INT_MAX, 1, 1, 0, 0);
        check_paint(p, guard, 0, x, y, extent, extent, 1, 1);
        if (p->paint == nt_vga_graph_std) {
            check_paint(p, guard, capacity - 1, 8, 2, 1, 1, 1, 1);
            continue;
        }
        check_paint(p, guard, INT_MAX, 0, 0, 1, 1, 0, 0);
        check_paint(p, guard, capacity - 1, 8, 2, 2, 2, 1, 1);
        check_paint(p, guard, capacity, 0, 0, 1, 1, 0, 0);
    }
    sc.ConsoleBufInfo.lpBitMap = saved;
    lib_release(guard);
}

static void video_gc(unsigned index, unsigned value)
{
    outb(0x3ce, (half_word)index); outb(0x3cf, (half_word)value);
}

static unsigned plane_match(unsigned plane, unsigned bits, unsigned compare, unsigned care)
{
    unsigned mask = 1u << plane;
    if (!(care & mask)) return 255;
    return (compare & mask) ? bits : (bits ^ 255);
}

static unsigned seed_chain_pixels(unsigned chain4, unsigned offset,
    unsigned compare, unsigned care)
{
    unsigned expected = 0;
    for (unsigned part = 0; part < 4; ++part) {
        unsigned address = offset + part, result = 255;
        unsigned physical = chain4 ? address : 4 * (address & ~1u) + (address & 1);
        unsigned lanes = chain4 ? 1 : 2;
        for (unsigned lane = 0; lane < lanes; ++lane) {
            unsigned plane = chain4 ? 0 : (address & 1) + 2 * lane;
            unsigned bits = (address * 37 + plane * 61 + 0x53) & 255;
            EGA_planes[physical + 2 * lane] = (IU8)bits;
            result &= plane_match(plane, bits, compare, care);
        }
        expected |= result << (8 * part);
    }
    return expected;
}

unsigned verify_video_masks(void)
{
    extern IU32 read_byte_ev_glue(IU32 address);
    extern IU32 read_word_ev_glue(IU32 address);
    extern void c_sas_loads(IU32 src, IU8 *dest, IU32 count);
    extern IU32 c_sas_dw_at(IU32 address);
    extern void c_sas_store(IU32 address, IU8 value);
    extern void c_sas_storew(IU32 address, IU16 value);
    unsigned failures[3] = {0}, checks[3] = {0};
    /* Real port writes must switch away from the unmasked CPU40 writer. */
    c_setAH(0); c_setAL(0x12); BIOS[0x42]();
    outb(0x3c4, 2); outb(0x3c5, 15);
    video_gc(0, 5);
    for (unsigned set_reset = 0; set_reset < 2; ++set_reset)
    for (unsigned function = 0; function < 4; ++function) {
        video_gc(1, set_reset ? 15 : 0); video_gc(3, function << 3);
        video_gc(8, 255); video_gc(5, 1); video_gc(5, 0);
        for (unsigned mask = 0; mask < 256; ++mask) {
            video_gc(8, 0xff); video_gc(8, mask);
            for (unsigned plane = 0; plane < 4; ++plane) EGA_planes[0x400 + plane] = 0x5a;
            (void)read_byte_ev_glue(0xa0100);
            write_byte_ev_glue(0xa0100, 0xa5);
            for (unsigned plane = 0; plane < 4; ++plane) {
                unsigned data = set_reset ? ((5 & (1u << plane)) ? 255 : 0) : 0xa5;
                if (function == 1) data &= 0x5a;
                if (function == 2) data |= 0x5a;
                if (function == 3) data ^= 0x5a;
                unsigned expected = (data & mask) | (0x5a & (255 ^ mask));
                ++checks[0]; failures[0] += EGA_planes[0x400 + plane] != expected;
            }
        }
    }
    video_gc(8, 0xff); video_gc(3, 0);
    video_gc(1, 0);
    /* Exercise all rotations, including the transition back to zero. */
    for (unsigned pass = 1; pass <= 8; ++pass) {
        unsigned shift = pass % 8;
        video_gc(3, shift);
        c_sas_store(0xa0100, 0x93);
        c_sas_storew(0xa0101, 0x6da7);
        for (unsigned cell = 0; cell < 3; ++cell) {
            unsigned data = (0x6da793u >> (cell * 8)) & 255;
            IU8 rotated = (IU8)((data >> shift) | (data << (8 - shift)));
            for (unsigned lane = 0; lane < 4; ++lane)
                assert(EGA_planes[0x400 + 4 * cell + lane] == rotated);
        }
    }
    c_setAH(0); c_setAL(0x12); BIOS[0x42]();
    video_gc(5, 8);
    assert(EGA_CPU.chain == UNCHAINED);
    for (unsigned compare = 0; compare < 16; ++compare)
    for (unsigned care = 0; care < 16; ++care) {
        video_gc(2, compare); video_gc(7, care);
        unsigned packed = 0;
        for (unsigned cell = 0; cell < 4; ++cell) {
            unsigned match = 255;
            for (unsigned lane = 0; lane < 4; ++lane) {
                unsigned bits = (0x35 + lane * 47 + cell * 83) & 255;
                EGA_planes[0x400 + cell * 4 + lane] = (IU8)bits;
                match &= plane_match(lane, bits, compare, care);
            }
            packed |= match << (cell * 8);
        }
        unsigned expected = packed & 255;
        assert((read_byte_ev_glue(0xa0100) & 255) == expected);
        assert(c_sas_dw_at(0xa0100) == packed);
        for (unsigned plane = 0; plane < 4; ++plane) {
            IU8 sample = (IU8)~expected;
            video_gc(4, plane);
            assert(getVideoread_mapped_plane() == plane);
            c_sas_loads(0xa0100, &sample, 1);
            assert(sample == expected);
        }
    }
    /* Each expectation comes from plane bytes and GC inputs, not GDP masks.
       BIOS selects actual text CHAIN2 and packed CHAIN4 mappings. */
    for (unsigned chain = 0; chain < 2; ++chain) {
        c_setAH(0); c_setAL(chain ? 0x13 : 3); BIOS[0x42]();
        video_gc(5, chain ? 0x48 : 0x18);
        assert(EGA_CPU.chain == (chain ? CHAIN4 : CHAIN2));
        unsigned base = chain ? 0xa0000 : 0xb8000;
        for (unsigned compare = 0; compare < 16; ++compare)
        for (unsigned care = 0; care < 16; ++care) {
            video_gc(2, compare ^ 15); video_gc(2, compare);
            video_gc(7, care ^ 15); video_gc(7, care);
            if (chain) {
                assert(getVideocolour_comp() == ((compare & 1) ? 0u : 0xffffffffu));
                assert(getVideodont_care() == ((care & 1) ? 0u : 0xffffffffu));
            }
            for (unsigned offset = 0x100; offset < 0x108; ++offset) {
                unsigned expected = seed_chain_pixels(chain, offset, compare, care);
                unsigned actual = read_byte_ev_glue(base + offset);
                ++checks[chain + 1]; failures[chain + 1] += (actual & 255) != (expected & 255);
                actual = read_word_ev_glue(base + offset);
                ++checks[chain + 1]; failures[chain + 1] += (actual & 65535) != (expected & 65535);
                actual = c_sas_dw_at(base + offset);
                ++checks[chain + 1]; failures[chain + 1] += actual != expected;
                IU8 copied[4];
                c_sas_loads(base + offset, copied, 4);
                for (unsigned part = 0; part < 4; ++part) {
                    ++checks[chain + 1];
                    failures[chain + 1] += copied[part] != ((expected >> (8 * part)) & 255);
                }
            }
        }
    }
    for (unsigned group = 0; group < 3; ++group)
        fprintf(stderr, "video masks group %u: %u/%u failed\n", group, failures[group], checks[group]);
    return failures[0] + failures[1] + failures[2];
}

void verify_mode2_plane_enable(void)
{
    extern void (*bios_ch2_byte_wrt_fn)(ULONG value, ULONG offset);
    c_setAH(0); c_setAL(3);
    BIOS[0x42]();
    outb(0x3ce, 3); outb(0x3cf, 0);
    outb(0x3ce, 8); outb(0x3cf, 0xff);
    outb(0x3ce, 5); outb(0x3cf, 0x12);
    assert(EGA_CPU.chain == CHAIN2 && !EGA_CPU.fun_or_protection);
    for (unsigned mask = 4; mask <= 8; mask += 4) {
        outb(0x3c4, 2); outb(0x3c5, (half_word)mask);
        for (unsigned plane = 0; plane < 4; ++plane)
            EGA_planes[plane] = 0x5a;
        bios_ch2_byte_wrt_fn(4, 0);
        assert(EGA_planes[2] == (mask == 4 ? 0xff : 0x5a));
        assert(EGA_planes[0] == 0x5a && EGA_planes[1] == 0x5a &&
            EGA_planes[3] == 0x5a);
    }
}

void verify_cvid_accessors(void)
{
    lib_u8 sample[2] = {0x5a, 0xa5};
    extern IUH SubrRingBuffer[25];

    assert(GLOBAL_SubrRingLowIncl == SubrRingBuffer);
    assert(GLOBAL_SubrRingHighIncl == SubrRingBuffer + 24);
    assert(GLOBAL_SubrRingPtr >= GLOBAL_SubrRingLowIncl &&
        GLOBAL_SubrRingPtr <= GLOBAL_SubrRingHighIncl);
    /* Exercise the installed getters/setters, including zero after nonzero,
       then restore each field before any device execution can consume it. */
#define CHECK_VIDEO_ACCESSOR(name, type, value) do { \
    type original = C_Video.GetVideo##name(); \
    type expected = (value); \
    C_Video.SetVideo##name(expected); \
    assert(C_Video.GetVideo##name() == expected); \
    C_Video.SetVideo##name(0); \
    assert(C_Video.GetVideo##name() == 0); \
    C_Video.SetVideo##name(original); \
    assert(C_Video.GetVideo##name() == original); \
} while (0)
    CHECK_VIDEO_ACCESSOR(latches, lib_u32, 0xa5b6c7d8u);
    CHECK_VIDEO_ACCESSOR(rplane, void *, sample);
    CHECK_VIDEO_ACCESSOR(wplane, void *, sample);
    CHECK_VIDEO_ACCESSOR(scratch, void *, sample);
    CHECK_VIDEO_ACCESSOR(sr_masked_val, lib_u32, 0xa5b6c7d8u);
    CHECK_VIDEO_ACCESSOR(sr_nmask, lib_u32, 0xa5b6c7d8u);
    CHECK_VIDEO_ACCESSOR(data_and_mask, lib_u32, 0xa5b6c7d8u);
    CHECK_VIDEO_ACCESSOR(data_xor_mask, lib_u32, 0xa5b6c7d8u);
    CHECK_VIDEO_ACCESSOR(latch_xor_mask, lib_u32, 0xa5b6c7d8u);
    CHECK_VIDEO_ACCESSOR(bit_prot_mask, lib_u32, 0xa5b6c7d8u);
    CHECK_VIDEO_ACCESSOR(plane_enable, lib_u32, 0xa5b6c7d8u);
    CHECK_VIDEO_ACCESSOR(plane_enable_mask, lib_u32, 0xa5b6c7d8u);
    CHECK_VIDEO_ACCESSOR(sr_lookup, void *, sample);
    CHECK_VIDEO_ACCESSOR(fwd_str_read_addr, void *, sample);
    CHECK_VIDEO_ACCESSOR(bwd_str_read_addr, void *, sample);
    CHECK_VIDEO_ACCESSOR(dirty_total, lib_u32, 0xa5b6c7d8u);
    CHECK_VIDEO_ACCESSOR(dirty_low, lib_u32, 0xa5b6c7d8u);
    CHECK_VIDEO_ACCESSOR(dirty_high, lib_u32, 0xa5b6c7d8u);
    CHECK_VIDEO_ACCESSOR(video_copy, void *, sample);
    CHECK_VIDEO_ACCESSOR(mark_byte, void *, sample);
    CHECK_VIDEO_ACCESSOR(mark_word, void *, sample);
    CHECK_VIDEO_ACCESSOR(mark_string, void *, sample);
    CHECK_VIDEO_ACCESSOR(read_shift_count, lib_u32, 0xa5b6c7d8u);
    CHECK_VIDEO_ACCESSOR(read_mapped_plane, lib_u32, 0xa5b6c7d8u);
    CHECK_VIDEO_ACCESSOR(colour_comp, lib_u32, 0xa5b6c7d8u);
    CHECK_VIDEO_ACCESSOR(dont_care, lib_u32, 0xa5b6c7d8u);
    CHECK_VIDEO_ACCESSOR(v7_bank_vid_copy_off, lib_u32, 0xa5b6c7d8u);
    CHECK_VIDEO_ACCESSOR(screen_ptr, void *, sample);
    CHECK_VIDEO_ACCESSOR(rotate, lib_u32, 0xa5b6c7d8u);
    CHECK_VIDEO_ACCESSOR(calc_data_xor, lib_u32, 0xa5b6c7d8u);
    CHECK_VIDEO_ACCESSOR(calc_latch_xor, lib_u32, 0xa5b6c7d8u);
    CHECK_VIDEO_ACCESSOR(read_byte_addr, void *, sample);
    CHECK_VIDEO_ACCESSOR(v7_fg_latches, lib_u32, 0xa5b6c7d8u);
    CHECK_VIDEO_ACCESSOR(GC_regs, void *, sample);
    CHECK_VIDEO_ACCESSOR(last_GC_index, lib_u8, 0xa5u);
    CHECK_VIDEO_ACCESSOR(dither, lib_u8, 0xa5u);
    CHECK_VIDEO_ACCESSOR(wrmode, lib_u8, 0xa5u);
    CHECK_VIDEO_ACCESSOR(chain, lib_u8, 0xa5u);
    CHECK_VIDEO_ACCESSOR(wrstate, lib_u8, 0xa5u);
#undef CHECK_VIDEO_ACCESSOR
}

void verify_chain4_mode2_planes(void)
{
    extern void c_sas_store(IU32 address, IU8 value);
    extern void c_sas_storew(IU32 address, IU16 value);
    extern IU32 read_byte_ev_glue(IU32 address);
    extern void c_sas_storedw(IU32 address, IU32 value);
    const unsigned latch[4] = {0x12, 0x34, 0x56, 0x78};
    c_setAH(0); c_setAL(0x13);
    BIOS[0x42]();
    outb(0x3c4, 4); outb(0x3c5, 0x0e);
    outb(0x3ce, 5); outb(0x3cf, 0x42);
    for (unsigned planes = 7; planes <= 15; planes += 8)
    for (unsigned op = 0; op < 4; ++op)
    for (unsigned masked = 0; masked < 2; ++masked) {
        unsigned mask = masked ? 0x0f : 0xff;
        outb(0x3c4, 2); outb(0x3c5, (half_word)planes);
        outb(0x3ce, 3); outb(0x3cf, (half_word)(op << 3));
        outb(0x3ce, 8); outb(0x3cf, (half_word)mask);
        for (unsigned residue = 0; residue < 4; ++residue)
        for (unsigned data = 0; data < 16; ++data)
        for (unsigned width = 1; width <= 4; width *= 2) {
            unsigned offset = 0x100 + residue;
            IU32 value = 0;
            for (unsigned i = 0; i < width; ++i)
                value |= (IU32)((data + i) & 15u) << (8 * i);
            for (unsigned i = 0; i < 16; ++i)
                EGA_planes[0x100 + i] = 0x5a;
            for (unsigned i = 0; i < 4; ++i)
                EGA_planes[0x200 + i] = (IU8)latch[i];
            (void)read_byte_ev_glue(0xa0200);
            assert(getVideolatches() == 0x78563412);
            if (width == 1) c_sas_store(0xa0000 + offset, (IU8)value);
            if (width == 2) c_sas_storew(0xa0000 + offset, (IU16)value);
            if (width == 4) c_sas_storedw(0xa0000 + offset, value);
            for (unsigned i = 0; i < 16; ++i) {
                unsigned address = 0x100 + i, expected = 0x5a;
                if (address >= offset && address < offset + width &&
                    (planes & (1u << (address & 3)))) {
                    unsigned plane = address & 3;
                    unsigned byte = (unsigned)(value >> (8 * (address - offset))) & 255u;
                    expected = (byte & (1u << plane)) ? 255u : 0u;
                    if (op == 1) expected &= latch[plane];
                    if (op == 2) expected |= latch[plane];
                    if (op == 3) expected ^= latch[plane];
                    expected = (expected & mask) | (latch[plane] & (~mask & 255u));
                }
                assert(EGA_planes[address] == expected);
            }
        }
    }
}

void verify_bios_chain2_writers(void)
{
    extern void c_sas_storew(IU32, IU16);
    c_setAH(0); c_setAL(3); BIOS[0x42]();
    c_setAH(2); c_setBX(0x100); c_setDX(0); BIOS[0x42]();
    for (unsigned mode = 0; mode < 3; ++mode)
    for (unsigned planes = mode ? 15 : 3; planes; planes = mode == 2 && planes == 15 ? 4 : 0)
    for (unsigned masked = 0; masked <= 1; ++masked)
    for (unsigned odd = 0; odd <= 1; ++odd)
    for (unsigned word_write = 0; word_write <= 1; ++word_write) {
        outb(0x3c4, 2); outb(0x3c5, (IU8)planes);
        video_gc(5, 0x10 | mode);
        video_gc(8, masked ? 0x0f : 0xff);
        assert(EGA_CPU.chain == CHAIN2);
        /* BH selects page one. The guest BDA supplies its byte stride. */
        c_sas_storew(0x44c, 0x1000 + odd);
        setVideolatches(0x44332211);
        lib_memory_set(EGA_planes + 0x4000, 0x55, 12);
        c_setAH(word_write ? 9 : 10); c_setAL(0xaf); c_setBX(0x105); c_setCX(1);
        BIOS[0x42]();
        IU8 expected[12];
        lib_memory_set(expected, 0x55, sizeof(expected));
        for (unsigned i = 0; i <= word_write; ++i) {
            unsigned cell = (odd + i) / 2, lane = (odd + i) % 2;
            unsigned data = i ? 5 : 0xaf;
            for (unsigned plane = lane; plane < 4; plane += 2) {
                if (!(planes & (1u << plane))) continue;
                unsigned latch = 0x11 * (plane + 1);
                unsigned value = mode == 0 ? data : mode == 1 ? latch :
                    (data & (1u << plane)) ? 0xff : 0;
                if (masked) value = (value & 15) | (latch & 0xf0);
                expected[8 * cell + plane] = (IU8)value;
            }
        }
        assert(!lib_memory_compare(EGA_planes + 0x4000, expected, sizeof(expected)));
    }
    c_setAH(0); c_setAL(3); BIOS[0x42]();
}

void verify_chain2_dirty_entries(void)
{
    extern void c_sas_fills(IU32 address, IU8 value, IU32 count);
    const unsigned offsets[] = { 0x100, 0x101, 0x107, 0x2100, 0xfffe, 0xffff };
    EVID_WRT_POINTERS saved_writer;
    unsigned marking, mode, entry, group;

    extern void c_sas_storew(IU32 addr, IU16 value);

    /* Enter graphics from text before selecting any marker by hand. */
    c_setAH(0); c_setAL(3); BIOS[0x42]();
    host_timer_event(); host_timer_event();
    c_setAH(0x6f); c_setAL(5); c_setBX(0x63);
    BIOS[0x42]();
    host_timer_event(); host_timer_event();
    assert(EGA_CPU.chain == CHAIN2);
    outb(0x3c4, 2); outb(0x3c5, 3);
    outb(0x3ce, 8); outb(0x3cf, 0x0f);
    assert(getVideowrmode() == 0);
    video_copy[0x40] = 0;
    EGA_planes[0x401] = EGA_planes[0x408] = 0;
    setVideodirty_total(0); setVideodirty_low(INT_MAX); setVideodirty_high(-1);
    c_sas_storew(0xa0101, 0xacab);
    assert((EGA_planes[0x401] & 15) == 11 && (EGA_planes[0x408] & 15) == 12);
    assert(video_copy[0x40] && getVideodirty_low() == 0x40 && getVideodirty_high() == 0x40);
    video_gc(0, 3);
    for (mode = 1; mode <= 3; ++mode) {
        video_gc(5, 0x10 | mode);
        assert(getVideowrmode() == mode && EGA_CPU.chain == CHAIN2);
        setVideolatches(0);
        lib_memory_set(EGA_planes + 0x400, 0x55, 16);
        video_copy[0x40] = 0;
        setVideodirty_total(0); setVideodirty_low(INT_MAX); setVideodirty_high(-1);
        c_sas_storew(0xa0101, 0xadab);
        assert(video_copy[0x40] && getVideodirty_low() == 0x40 && getVideodirty_high() == 0x40);
        assert(EGA_planes[0x401] == (mode == 1 ? 0 : mode == 2 ? 15 : 11));
        assert(EGA_planes[0x408] == (mode == 1 ? 0 : mode == 2 ? 15 : 13));
        assert(EGA_planes[0x400] == 0x55 && EGA_planes[0x409] == 0x55);
    }
    video_gc(5, 0x10);
    video_gc(0, 0);
    outb(0x3ce, 8); outb(0x3cf, 0xff);
    assert(getVideowrmode() == 4);
    for (entry = 0; entry < 2; ++entry) {
        extern void c_sas_store(IU32 addr, IU8 value);
        video_copy[0x40] = 0;
        lib_memory_set(EGA_planes + 0x400, 0x55, 16);
        setVideodirty_total(0); setVideodirty_low(INT_MAX); setVideodirty_high(-1);
        if (entry) c_sas_storew(0xa0101, 0xadab);
        else c_sas_store(0xa0101, 0xab);
        assert(EGA_planes[0x401] == 0xab && EGA_planes[0x408] == (entry ? 0xad : 0x55));
        assert(video_copy[0x40] && getVideodirty_low() == 0x40 && getVideodirty_high() == 0x40);
    }
    {
        extern void c_sas_fillsdw(IU32 dest, IU32 value, IU32 count);
        extern void c_sas_move_doubles_forward(IU32 src, IU32 dest, IU32 count);
        lib_memory_set(EGA_planes + 0x400, 0x55, 0x100);
        c_sas_fillsdw(0xa0101, 0x44332211, 3);
        c_sas_move_doubles_forward(0xa0101, 0xa0121, 3);
        for (entry = 0; entry < 0x40; ++entry) {
            unsigned cell = entry & 31;
            unsigned value = cell && cell <= 12 ? 0x11 * (1 + (cell - 1) % 4) : 0x55;
            assert(EGA_planes[0x400 + 4 * (entry & ~1u) + (entry & 1u)] == value);
        }
    }
    saved_writer = c_ev_write_ptr;

    /* Exercise all five selected byte writers, parity/group boundaries and
       CGA bank folding. CCPU string operations use SAS byte/word entry points,
       not the legacy generated ModeX fill/move nesting. */
    for (marking = 0; marking < 3; ++marking)
    for (mode = 0; mode < 5; ++mode)
    for (entry = 0; entry < sizeof(offsets) / sizeof(offsets[0]); ++entry) {
        unsigned offset = offsets[entry];
        setMarkPointers(marking);
        c_ev_write_ptr = chain2_evid[mode];
        lib_memory_set(video_copy, 0, EGA_PLANE_SIZE);
        setVideodirty_total(0);
        setVideodirty_low(INT_MAX);
        setVideodirty_high(-1);
        r1 = (IUH)Gdp; r2 = offset; r3 = 0xa5;
        c_ev_write_ptr.b_write(offset, 0xa5);
        assert(getVideodirty_total() != 0);
        if (marking == 2) {
            assert(getVideodirty_low() == (offset >> 2));
            assert(getVideodirty_high() >= (offset >> 2));
            assert(getVideodirty_high() <= (offset >> 2) + 1);
            assert(video_copy[offset >> 2] != 0);
        } else {
            for (group = 0; group < EGA_PLANE_SIZE; ++group)
                assert(video_copy[group] == 0);
            if (marking == 1)
                assert(getVideodirty_low() == (offset & 0xdfff));
        }
    }
    /* Bank conversion belongs to the existing marker, not each writer.
       Probe it without manufacturing a different physical write mapping. */
    setMarkPointers(2);
    for (entry = 0; entry < sizeof(offsets) / sizeof(offsets[0]); ++entry) {
        unsigned offset = offsets[entry];
        lib_memory_set(video_copy, 0, EGA_PLANE_SIZE);
        setVideodirty_total(0); setVideodirty_low(INT_MAX); setVideodirty_high(-1);
        r1 = (IUH)Gdp; r2 = offset; r3 = 0xa5;
        ((IUH (*)(IUH, IUH, IUH, IUH))getVideomark_word())(0, 0, 0, 0);
        assert(video_copy[offset >> 2] != 0);
        assert(video_copy[(offset + 1) >> 2] != 0);
        assert(getVideodirty_low() == (offset >> 2));
        assert(getVideodirty_high() >= ((offset + 1) >> 2));
        assert(r2 == offset && r3 == 0xa5);
    }
    for (group = 0; group < 2; ++group)
    for (entry = 0; entry < sizeof(offsets) / sizeof(offsets[0]); ++entry) {
        unsigned bank = group ? 0x4000 : 0;
        unsigned offset = offsets[entry], count;
        setVideov7_bank_vid_copy_off(bank);
        for (count = 1; count <= 16 && count <= 0x10000 - offset; ++count) {
            unsigned first = bank + offset / 4;
            unsigned last = bank + (offset + count - 1) / 4, cell;
            lib_memory_set(video_copy, 0, EGA_PLANE_SIZE);
            setVideodirty_total(0); setVideodirty_low(INT_MAX); setVideodirty_high(-1);
            c_sas_fills(gvi_pc_low_regen + offset, 0xa5, count);
            for (cell = first; cell <= last; ++cell) assert(video_copy[cell] != 0);
            assert(getVideodirty_low() == first);
            assert(getVideodirty_high() == last);
            assert(video_copy[first - 1] == 0 && video_copy[last + 1] == 0);
        }
        video_copy[bank + offset / 4] = 0;
        setVideodirty_total(0); setVideodirty_low(INT_MAX); setVideodirty_high(-1);
        c_sas_fills(gvi_pc_low_regen + offset, 0xa5, 0);
        assert(getVideodirty_total() == 0);
        assert(getVideodirty_low() == INT_MAX && getVideodirty_high() == -1);
        assert(video_copy[bank + offset / 4] == 0);
    }
    setVideov7_bank_vid_copy_off(0);
    c_ev_write_ptr = saved_writer;
    set_mark_funcs();
}
