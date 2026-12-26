#include "../dib_probe_interface.h"
#include "kvm/types/frame_interface.h"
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
#include "compat/surface_interface.h"
#include "compat/platform_interface.h"
#include "compat/console_interface.h"
#include "softpc.new/host/inc/nt_graph.h"
#include "nt_fulsc.h"
#include "cpu_vid.h"
#include "j_c_lang.h"
#include "../../softpc.new/video_probe_interface.h"
#undef const

#include <assert.h>

extern void nt_clear_screen(void);
extern void make_cursor_change(void);
extern int soft_reset;

void app_softpc_compat_test_verify_pointer_update_pixels(void)
{
    BITMAPINFO painter = { 0 };
    void *surface;
    void *info;
    const unsigned char *pixels;
    unsigned long width, height;
    unsigned char saved_pattern[256];
    const sys_addr pattern = 0x30000;
    const unsigned long stride = 64u;
    long left, top, right, bottom;
    PALETTEENTRY palette = { 0 };

    painter.bmiHeader.biSize = sizeof(painter.bmiHeader);
    painter.bmiHeader.biWidth = 64;
    painter.bmiHeader.biHeight = -48;
    painter.bmiHeader.biPlanes = 1;
    painter.bmiHeader.biBitCount = 8;
    assert(app_softpc_compat_standalone_dib_bind(&painter));
    assert(app_softpc_compat_standalone_dib_surface(&surface, &info, &width, &height));
    pixels = surface;
    lib_memory_copy(saved_pattern, EGA_planes + pattern, sizeof(saved_pattern));
    /* Transparent mask except one white pixel, sufficient to distinguish
       pointer drawing from its unchanged desktop background. */
    lib_memory_set(EGA_planes + pattern, 0xff, 128u);
    lib_memory_set(EGA_planes + pattern + 128u, 0, 128u);
    EGA_planes[pattern] = 0x7fu;
    EGA_planes[pattern + 128u] = 0x80u;
    lib_memory_set(sc.ConsoleBufInfo.lpBitMap, 0x35, stride * height);
    {
        SMALL_RECT body = { 0, 0, 63, 47 };
        assert(InvalidateConsoleDIBits(sc.ScreenBufHandle, &body));
    }

    /* Exercise the real V7 callbacks and their enclosing host transaction;
       checking the buffer before end_update misses the overwrite regression. */
    host_start_update();
    (*paint_v7ptr)(pattern, (word)4, (word)5);
    host_end_update();
    assert(pixels[5u * stride + 4u] == 0xffu);
    assert(pixels[5u * stride + 5u] == 0x35u);
    assert(sc.ConsoleBufInfo.lpBitMap == surface);
    assert(softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));

    host_start_update();
    (*clear_v7ptr)((word)4, (word)5);
    (*paint_v7ptr)(pattern, (word)8, (word)6);
    host_end_update();
    assert(pixels[5u * stride + 4u] == 0x35u);
    assert(pixels[6u * stride + 8u] == 0xffu);
    assert(softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));
    assert(left == 4 && top == 5 && right == 39 && bottom == 37);
    app_softpc_compat_standalone_dib_set_palette_entries(&palette, 1);
    assert(pixels[6u * stride + 8u] == 0xffu);

    /* Standalone callback damage follows the same completion path. */
    (*clear_v7ptr)((word)8, (word)6);
    assert(pixels[6u * stride + 8u] == 0x35u);
    (*paint_v7ptr)(pattern, (word)63, (word)47);
    assert(pixels[47u * stride + 63u] == 0xffu);
    (*clear_v7ptr)((word)63, (word)47);
    assert(pixels[47u * stride + 63u] == 0x35u);

    assert(softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));
    (*paint_v7ptr)(pattern, (word)0xffffu, (word)0);
    (*paint_v7ptr)(pattern, (word)0, (word)48);
    assert(!softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));

    /* Rebinding invalidates the saved pointer background. */
    (*paint_v7ptr)(pattern, (word)4, (word)5);
    assert(app_softpc_compat_standalone_dib_bind(&painter));
    lib_memory_set(sc.ConsoleBufInfo.lpBitMap, 0x62, stride * height);
    {
        SMALL_RECT body = { 0, 0, 63, 47 };
        assert(InvalidateConsoleDIBits(sc.ScreenBufHandle, &body));
    }
    (*clear_v7ptr)((word)4, (word)5);
    assert(pixels[5u * stride + 4u] == 0x62u);
    /* Enable transitions must reach the existing painter through port A5,
       not only via the direct callback tests above. Position zero avoids
       changing the mode-specific horizontal coordinate interpretation. */
    outb(0x3c4, 6); outb(0x3c5, 0xea);
    outb(0x3c4, 0xa5); outb(0x3c5, 0);
    extensions_controller.interface_control.as_bfld.pointer_bank_select = 0;
    outb(0x3c4, 0x94); outb(0x3c5, 0);
    outb(0x3c4, 0x9c); outb(0x3c5, 0);
    outb(0x3c4, 0x9d); outb(0x3c5, 0);
    outb(0x3c4, 0x9e); outb(0x3c5, 0);
    outb(0x3c4, 0x9f); outb(0x3c5, 0);
    (void)softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom);
    outb(0x3c4, 0xa5); outb(0x3c5, 0x80);
    assert(pixels[0] == 0xff);
    assert(softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));
    /* A full body repaint must not be replaced by the old pointer background. */
    host_start_update();
    lib_memory_set(sc.ConsoleBufInfo.lpBitMap, 0x42, stride * height);
    {
        SMALL_RECT body = { 0, 0, 63, 47 };
        assert(InvalidateConsoleDIBits(sc.ScreenBufHandle, &body));
    }
    (*paint_v7ptr)(pattern, (word)0, (word)0);
    host_end_update();
    assert(pixels[0] == 0xff);
    outb(0x3c4, 0xa5); outb(0x3c5, 0);
    assert(pixels[0] == 0x42);
    outb(0x3c5, 0x80);
    assert(softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));
    outb(0x3c5, 0x80);
    assert(!softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));
    outb(0x3c5, 0x81);
    assert(!softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));
    outb(0x3c5, 1);
    assert(pixels[0] == 0x42);
    assert(softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));
    outb(0x3c5, 0);
    assert(!softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));
    /* Packed monochrome body conversion must precede the final pointer. */
    painter.bmiHeader.biBitCount = 1;
    assert(app_softpc_compat_standalone_dib_bind(&painter));
    host_mark_screen_refresh();
    host_start_update();
    lib_memory_set(sc.ConsoleBufInfo.lpBitMap, 0, 8u * height);
    {
        SMALL_RECT body = { 0, 0, 63, 47 };
        assert(InvalidateConsoleDIBits(sc.ScreenBufHandle, &body));
    }
    host_end_update();
    outb(0x3c4, 0xa5); outb(0x3c5, 0x80);
    (*clear_v7ptr)((word)0, (word)0);
    (void)softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom);
    host_start_update();
    host_end_update();
    assert(pixels[0] == 0xff);
    host_start_update();
    lib_memory_set(sc.ConsoleBufInfo.lpBitMap, 0xff, 8u * height);
    {
        SMALL_RECT body = { 0, 0, 63, 47 };
        assert(InvalidateConsoleDIBits(sc.ScreenBufHandle, &body));
    }
    (*paint_v7ptr)(pattern, (word)0, (word)0);
    host_end_update();
    assert(pixels[0] == 0xff);
    app_softpc_compat_standalone_dib_set_palette_entries(&palette, 1);
    assert(pixels[0] == 0xff);
    app_softpc_compat_standalone_dib_invalidate_all();
    assert(pixels[0] == 0xff);
    outb(0x3c4, 0xa5); outb(0x3c5, 0);
    assert(pixels[0] == 1);
    lib_memory_copy(EGA_planes + pattern, saved_pattern, sizeof(saved_pattern));
}

void app_softpc_compat_test_verify_dib_generation_readiness(void)
{
    BITMAPINFO painter = { 0 };
    SMALL_RECT body = { 0, 0, 63, 47 };
    SMALL_RECT patch = { 0, 0, 7, 3 };
    SMALL_RECT outside = { 64, 48, 65, 49 };
    PALETTEENTRY palette = { 7, 11, 13, 0 };
    long left, top, right, bottom;
    void *bits, *info;
    unsigned long width, height;

    unsigned char saved_pattern[256];
    lib_memory_copy(saved_pattern, EGA_planes, sizeof(saved_pattern));
    lib_memory_set(EGA_planes, 0xff, 128u);
    lib_memory_set(EGA_planes + 128u, 0, 128u); /* Transparent pointer. */
    painter.bmiHeader.biSize = sizeof(painter.bmiHeader);
    painter.bmiHeader.biWidth = 64;
    painter.bmiHeader.biHeight = -48;
    painter.bmiHeader.biPlanes = 1;
    for (unsigned bpp = 1; bpp <= 8; bpp += 7) {
        painter.bmiHeader.biBitCount = (WORD)bpp;
        assert(app_softpc_compat_standalone_dib_bind(&painter));
        assert(getVideodirty_total() >= 1000000L);
        host_start_update();
        (*paint_v7ptr)(0, (word)4, (word)5);
        host_end_update();
        assert(!softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));
        app_softpc_compat_standalone_dib_set_palette_entries(&palette, 1);
        app_softpc_compat_standalone_dib_invalidate_all();
        assert(!softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));

        /* Neither an empty update, invalid damage nor a partial body update
           outside the original full-refresh path can establish readiness. */
        host_start_update();
        host_end_update();
        assert(!app_softpc_compat_standalone_dib_damage(&outside, TRUE));
        setVideodirty_total(1);
        assert(InvalidateConsoleDIBits(sc.ScreenBufHandle, &patch));
        assert(!softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));

        host_mark_screen_refresh();
        host_start_update();
        host_start_update();
        lib_memory_set(sc.ConsoleBufInfo.lpBitMap, 0xff, bpp == 8 ? 64u * 48u : 8u * 48u);
        assert(InvalidateConsoleDIBits(sc.ScreenBufHandle, &body));
        (*paint_v7ptr)(0, (word)4, (word)5);
        host_end_update();
        assert(!softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));
        /* Original updaters clear dirty before their final host_end_update. */
        setVideodirty_total(0);
        host_end_update();
        assert(softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));
        assert(left == 0 && top == 0 && right == 63 && bottom == 47);
        assert(app_softpc_compat_standalone_dib_surface(&bits, &info, &width, &height));
        assert(((const unsigned char *)bits)[0] == (bpp == 8 ? 255 : 1));
        assert(((const unsigned char *)bits)[64u * 48u - 1u] == (bpp == 8 ? 255 : 1));
        assert(((const unsigned char *)bits)[5u * 64u + 4u] == (bpp == 8 ? 255 : 1));
        assert(app_softpc_compat_standalone_dib_damage(&patch, FALSE));
        assert(softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));
        assert(right == 7 && bottom == 3);
        app_softpc_compat_standalone_dib_set_palette_entries(&palette, 1);
        assert(softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));
        assert(right == 63 && bottom == 47);

        /* Same-size bind in a nested transaction also discards the old
           generation's completed and pending damage, not just its pixels. */
        host_start_update();
        host_mark_screen_refresh();
        assert(InvalidateConsoleDIBits(sc.ScreenBufHandle, &body));
        host_start_update();
        assert(app_softpc_compat_standalone_dib_bind(&painter));
        host_end_update();
        app_softpc_compat_standalone_dib_set_palette_entries(&palette, 1);
        (*paint_v7ptr)(0, (word)8, (word)6);
        host_end_update();
        assert(!softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));
    }
    lib_memory_copy(EGA_planes, saved_pattern, sizeof(saved_pattern));
}

void app_softpc_compat_test_verify_text_clear(void)
{
    void *cells;
    unsigned long columns;
    unsigned long rows;
    unsigned long stride;
    unsigned long cell_bytes;
    HANDLE saved_screen_buffer = sc.ScreenBufHandle;
    int saved_soft_reset = soft_reset;
    BOOL saved_console_initialised = ConsoleInitialised;
    BOOL saved_console_no_updates = ConsoleNoUpdates;
    COORD origin;
    DWORD written;
    unsigned long cell;

    assert(app_softpc_compat_set_console_buffer_size(NULL, (COORD){80, 25}));
    assert(app_softpc_compat_standalone_text_surface(&cells, &columns, &rows, &stride,
        &cell_bytes));
    assert(columns >= 80u && rows >= 25u && stride >= 80u && cell_bytes >= 2u);
    origin.X = 0;
    origin.Y = 0;
    assert(app_softpc_compat_fill_console_character(NULL, 'X', 80u * 25u,
        origin, &written));
    assert(written == 80u * 25u);

    /* Production retains the original WINDOWED host state. */
    sc.ScreenBufHandle = NULL;
    assert(sc.ScreenState == WINDOWED);
    soft_reset = 1;
    ConsoleInitialised = TRUE;
    ConsoleNoUpdates = FALSE;
    nt_clear_screen();
    for (cell = 0u; cell < 80u * 25u; ++cell)
        assert(((const unsigned char *)cells)[cell * cell_bytes] == ' ');

    sc.ScreenBufHandle = saved_screen_buffer;
    soft_reset = saved_soft_reset;
    ConsoleInitialised = saved_console_initialised;
    ConsoleNoUpdates = saved_console_no_updates;
}

void app_softpc_compat_test_verify_cursor_metadata(void)
{
    DISPLAY_GLOBS saved_display = PCDisplay;
    CONSOLE_CURSOR_INFO hidden;
    COORD position;
    kvm_types_text_frame text = {0};

    position.X = 7;
    position.Y = 8;
    assert(app_softpc_compat_set_console_cursor_position(NULL, position));
    hidden.dwSize = 1u;
    hidden.bVisible = FALSE;
    assert(app_softpc_compat_set_console_cursor_info(NULL, &hidden));

    /* Legacy host percentage caches are not the presentation authority. */
    assert(sc.ScreenState == WINDOWED);
    set_cursor_visible(FALSE);
    make_cursor_change();
    set_cursor_visible(TRUE);
    set_cursor_height(1);
    assert(sc.ScreenState == WINDOWED);
    make_cursor_change();
    app_softpc_compat_platform_presentation_text_style(&text);
    assert(text.cursor_column == get_cur_x() && text.cursor_row == get_cur_y());
    assert(text.cursor_mode == KVM_TYPES_CURSOR_HOST && text.cursor[0].height == 1u);

    PCDisplay = saved_display;
}

void app_softpc_compat_test_prepare_paint(void)
{
    long left, top, right, bottom;
    app_softpc_compat_test_drain_damage();
    host_flush_screen();
    app_softpc_compat_standalone_dib_invalidate_all();
    assert(softpc_standalone_dib_take_dirty(&left, &top,
        &right, &bottom));
}

app_softpc_compat_test_painter app_softpc_compat_test_current_painter(void)
{
    return (app_softpc_compat_test_painter){sc.ConsoleBufInfo.lpBitMap, sc.PC_W_Width, sc.PC_W_Height};
}

const lib_u8 *app_softpc_compat_test_pixels(unsigned long *width, unsigned long *height)
{
    void *bits, *info;
    assert(app_softpc_compat_standalone_dib_surface(&bits, &info, width, height));
    assert(bits && info);
    return bits;
}

/* Independent oracle for the packed RGB and reserved-byte checks. */
lib_u32 app_softpc_compat_test_rgb(unsigned index)
{
    void *bits, *info;
    unsigned long width, height;
    assert(app_softpc_compat_standalone_dib_surface(&bits, &info, &width, &height));
    const RGBQUAD *entry = &((BITMAPINFO *)info)->bmiColors[index];
    return ((lib_u32)entry->rgbRed << 16) | ((lib_u32)entry->rgbGreen << 8) | entry->rgbBlue;
}

void app_softpc_compat_test_damage(long left, long right, long bottom)
{
    SMALL_RECT rect = {(SHORT)left, 0, (SHORT)right, (SHORT)bottom};
    assert(app_softpc_compat_standalone_dib_damage(&rect, TRUE));
}

void app_softpc_compat_test_flip_red(void)
{
    lib_u32 rgb = app_softpc_compat_test_rgb(0);
    PALETTEENTRY colour = {(BYTE)((rgb >> 16) ^ 0xff), (BYTE)(rgb >> 8), (BYTE)rgb, 0};
    app_softpc_compat_standalone_dib_set_palette_entries(&colour, 1);
}

void app_softpc_compat_test_drain_damage(void)
{
    long left, top, right, bottom;
    while (softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom)) { }
}

void app_softpc_compat_test_expect_damage(long right, long bottom)
{
    long x0, y0, x1, y1;
    assert(softpc_standalone_dib_take_dirty(&x0, &y0, &x1, &y1));
    assert(x0 == 0 && y0 == 0 && x1 == right && y1 == bottom);
}

void app_softpc_compat_test_prepare_text(unsigned width, unsigned height)
{
    assert(softpc_standalone_text_prepare(width, height));
}

void app_softpc_compat_test_begin_character(lib_u8 value)
{
    app_softpc_compat_standalone_dib_begin_update();
    assert(app_softpc_compat_fill_console_character(NULL, value, 1u, (COORD){0, 0}, NULL));
}

void app_softpc_compat_test_end_character(void)
{
    app_softpc_compat_standalone_dib_end_update();
}

void app_softpc_compat_test_attribute(lib_u8 value)
{
    app_softpc_compat_standalone_dib_begin_update();
    assert(app_softpc_compat_fill_console_attribute(NULL, value, 1u, (COORD){0, 0}, NULL));
    app_softpc_compat_standalone_dib_end_update();
}

void app_softpc_compat_test_padded(void (*observe)(void *, lib_status, const lib_u32 *),
    void *context)
{
    BITMAPINFO painter = {0};
    PBITMAPINFO previous = sc.ConsoleBufInfo.lpBitMapInfo;
    void *bits, *info;
    unsigned long width, height;
    SMALL_RECT rect = {0, 0, 2, 1};
    painter.bmiHeader.biWidth = 3;
    painter.bmiHeader.biHeight = -2;
    painter.bmiHeader.biBitCount = 8;
    assert(app_softpc_compat_standalone_dib_bind(&painter));
    assert(app_softpc_compat_standalone_dib_surface(&bits, &info, &width, &height));
    BITMAPINFO *dib = (BITMAPINFO *)info;
    BITMAPINFOHEADER saved = dib->bmiHeader;
    RGBQUAD colours[2] = {dib->bmiColors[0], dib->bmiColors[1]};
    dib->bmiColors[0] = (RGBQUAD){0x56, 0x34, 0x12, 0};
    dib->bmiColors[1] = (RGBQUAD){0xef, 0xcd, 0xab, 0};
    const lib_u8 pattern[] = {0, 1, 0, 255, 1, 0, 1, 254};
    lib_memory_copy((void *)bits, pattern, sizeof(pattern));
    assert(app_softpc_compat_standalone_dib_damage(&rect, TRUE));
    for (unsigned field = 0; field < 7; ++field) {
        dib->bmiHeader = saved;
        if (field == 0) dib->bmiHeader.biSize = 0;
        if (field == 1) dib->bmiHeader.biHeight = 2;
        if (field == 2) dib->bmiHeader.biPlanes = 2;
        if (field == 3) dib->bmiHeader.biWidth = 4;
        if (field == 4) dib->bmiHeader.biBitCount = 24;
        if (field == 5) dib->bmiHeader.biCompression = BI_RLE8;
        if (field == 6) dib->bmiHeader.biClrUsed = 16;
        lib_status status = field < 4 ? LIB_STATUS_INVALID_ARGUMENT : LIB_STATUS_UNSUPPORTED;
        app_softpc_compat_indexed_surface rejected;
        assert(app_softpc_compat_take_graphics(&rejected) == status && !rejected.bits);
        observe(context, status, NULL);
    }
    dib->bmiHeader = saved;
    /* Rejections must leave the initial damage pending. */
    lib_u32 expected[] = {0x123456, 0xabcdef, 0x123456, 0xabcdef, 0x123456, 0xabcdef};
    observe(context, LIB_STATUS_OK, expected);
    for (unsigned index = 0; index < 256; ++index) {
        RGBQUAD prior = dib->bmiColors[index];
        dib->bmiColors[index] = (RGBQUAD){0x56, 0x34, 0x12, 0xff};
        ((lib_u8 *)bits)[0] = (lib_u8)index;
        assert(app_softpc_compat_standalone_dib_damage(&rect, TRUE));
        for (unsigned i = 0; i < 6; ++i)
            expected[i] = app_softpc_compat_test_rgb(((lib_u8 *)bits)[i + i / 3]);
        observe(context, LIB_STATUS_OK, expected);
        dib->bmiColors[index] = prior;
    }
    dib->bmiColors[0] = colours[0];
    dib->bmiColors[1] = colours[1];
    assert(app_softpc_compat_standalone_dib_bind(previous));
    host_flush_screen();
}
