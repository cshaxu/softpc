#include "kvm/base/window_frame_interface.h"
#include "lib/types/memory_interface.h"
#include "machine/machine.h"
#include "machine/driver_interface.h"
#include "compat/ccpu/abi_interface.h"
#include "../fixture_cleanup_interface.h"
#include "../fixture_floppy_interface.h"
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
#include "compat/platform_interface.h"
#include "compat/console_interface.h"
#include "compat/devices/snapshot_interface.h"
#include "softpc.new/host/inc/nt_graph.h"
#include "nt_fulsc.h"
#include "cpu_vid.h"
#include "j_c_lang.h"
#include "../softpc.new/video_probe_interface.h"

/* Original SoftPC headers erase const for pre-ANSI compilers.  Restore it
   for this C17 test's public-machine API calls. */
#undef const

#include <assert.h>
#include <stdio.h>
#include <limits.h>

typedef struct {
    unsigned char blue;
    unsigned char green;
    unsigned char red;
    unsigned char reserved;
} app_softpc_machine_test_rgbquad;

typedef struct {
    unsigned char header[40];
    app_softpc_machine_test_rgbquad colours[256];
} app_softpc_machine_test_dib_info;

/* Direct original-renderer probes use the existing detached DIB, not a UI. */
extern void write_word_ev_glue(IU32 address, IU16 value);
extern void inb(io_addr port, half_word *value);
extern void nt_clear_screen(void);
extern void make_cursor_change(void);
extern void nt_text(int ScreenOffset, int ScreenX, int ScreenY, int len,
    int height);
extern ISM32 c_setES(IU16 value);
extern unsigned short c_getAX(void);
extern unsigned short c_getBX(void);
extern unsigned short c_getCX(void);
extern unsigned char Currently_emulated_video_mode;
extern int soft_reset;
extern PC_palette *DAC;
extern void ega_graph_update(void);
extern void ega_split_graph_update(void);
extern void ega_wrap_graph_update(void);
extern void ega_wrap_split_graph_update(void);
extern void vga_graph_update(void);
extern void vga_split_graph_update(void);
extern void vga_ac_outb(io_addr port, half_word value);

static IU32 app_softpc_machine_test_writer_offset, app_softpc_machine_test_writer_value;

static void app_softpc_machine_test_verify_pointer_update_pixels(void)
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

static void app_softpc_machine_test_capture_byte_write(IU32 offset, IU32 value)
{
    app_softpc_machine_test_writer_offset = offset;
    app_softpc_machine_test_writer_value = value;
}

static void app_softpc_machine_test_verify_dib_generation_readiness(void)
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

static void app_softpc_machine_test_capture_word_write(IU32 offset, IU32 value)
{
    app_softpc_machine_test_writer_offset = offset;
    app_softpc_machine_test_writer_value = value;
}

static void app_softpc_machine_test_verify_writer_contract(void)
{
    EVID_WRT_POINTERS saved = c_ev_write_ptr;
    c_ev_write_ptr.b_write = app_softpc_machine_test_capture_byte_write;
    c_ev_write_ptr.w_write = app_softpc_machine_test_capture_word_write;
    write_byte_ev_glue(0xa1234u, 0xa5u);
    assert(app_softpc_machine_test_writer_offset == 0xa1234u && app_softpc_machine_test_writer_value == 0xa5u);
    write_word_ev_glue(0xb1234u, 0xa55au);
    assert(app_softpc_machine_test_writer_offset == 0xb1234u && app_softpc_machine_test_writer_value == 0xa55au);
    c_ev_write_ptr = saved;
}

static void app_softpc_machine_test_verify_text_stride(void)
{
    extern int now_width, now_height;
    enum { cell_size = 4 }; /* Original interleaved CCPU text cells. */
    unsigned char source[4u * 150u * 8u];
    unsigned char expected[5u * 132u * cell_size];
    const int widths[] = {40, 80, 100, 132};
    unsigned char *saved_source = get_screen_ptr(0);
    int saved_columns = get_chars_per_line(), saved_offset = get_offset_per_line();
    int saved_width = now_width, saved_height = now_height;
    void *cells;
    unsigned long columns, rows, stride, cell_bytes;
    assert(app_softpc_compat_standalone_text_surface(&cells, &columns, &rows, &stride, &cell_bytes));
    assert(stride == 80 && cell_bytes == cell_size && rows >= 5);
    assert(get_pix_char_width() > 0 && get_host_char_height() > 0);
    for (unsigned i = 0; i < sizeof(source); ++i) source[i] = (unsigned char)(i * 37u + i / 11u);
    set_screen_ptr(source);
    now_height = 5;
    now_width = 100;
    set_chars_per_line(100);
    set_offset_per_line(200);
    nt_text(0, 0, 0, 200, 1);
    assert(app_softpc_compat_standalone_text_surface(&cells, &columns, &rows, &stride, &cell_bytes));
    assert(columns == 100u && rows == 5u && stride == 100u);
    for (unsigned mode = 0; mode < sizeof(widths)/sizeof(widths[0]); ++mode)
    for (int pitch = widths[mode]; pitch <= widths[mode]+10; pitch += 10)
    {
        int visible = widths[mode];
        const struct { int x, y, width, height; } requests[] = {
            {0, 1, visible, 1}, {0, 1, visible, 3}, {3, 1, 7, 1}, {3, 1, 7, 3},
            {visible - 1, 1, 2, 1}, {3, 4, 7, 2}, {visible - 1, 4, 2, 2},
            {visible, 1, 1, 1}, {3, 5, 1, 1}
        };
        now_width = visible;
        set_chars_per_line(visible);
        set_offset_per_line(pitch * 2);
        assert(softpc_standalone_text_prepare(now_width, now_height));
        assert(app_softpc_compat_standalone_text_surface(&cells, &columns, &rows, &stride, &cell_bytes));
        assert(columns == (unsigned)visible && rows == 5u && stride == columns);
        lib_size bytes = rows * stride * cell_bytes;
        for (unsigned i = 0; i < sizeof(requests) / sizeof(requests[0]); ++i) {
            int x = requests[i].x, y = requests[i].y;
            int width = requests[i].width, height = requests[i].height;
            lib_memory_set(cells, 0xcc, bytes);
            lib_memory_set(expected, 0xcc, bytes);
            for (int row = y; row < y + height && row < now_height; ++row)
            for (int column = x; column < x + width && column < visible; ++column)
                lib_memory_copy(expected + (row * visible + column) * cell_size,
                    source + ((row - y) * pitch + column) * 8u, cell_size);
            nt_text(x * cell_size, x * get_pix_char_width(),
                y * get_host_char_height(), width * 2, height);
            assert(lib_memory_compare(cells, expected, bytes) == 0);
        }
    }
    set_screen_ptr(saved_source);
    set_chars_per_line(saved_columns);
    set_offset_per_line(saved_offset);
    now_width = saved_width;
    now_height = saved_height;
    assert(softpc_standalone_text_prepare(now_width, now_height));
}

static void app_softpc_machine_test_verify_text_scroll_fallback(void)
{
    extern void vd_scroll_down(void);
    extern void c_sas_storew(IU32 address, IU16 value);
    extern IU16 c_sas_w_at(IU32 address);
    unsigned page, clear, row, column;
    IU16 value;
    c_setAH(0); c_setAL(3); BIOS[0x42]();
    host_timer_event(); host_timer_event();
    for (page = 0; page < 2; ++page)
    for (clear = 0; clear < 2; ++clear) {
        /* BIOS writes page zero while CRTC may display a later page. */
        set_screen_start(page ? 0x800 : 0);
        for (row = 0; row < 3; ++row)
        for (column = 0; column < 4; ++column)
            c_sas_storew(0xb8000 + row * 160 + column * 2,
                (IU16)(0x1700 | ('A' + row * 4 + column)));
        c_setCX(0); c_setDX(0x0203); c_setBX(0x0700); c_setAL(clear ? 0 : 1);
        vd_scroll_down();
        for (row = 0; row < 3; ++row)
        for (column = 0; column < 4; ++column) {
            value = c_sas_w_at(0xb8000 + row * 160 + column * 2);
            assert(value == (clear || row == 0 ? 0x0720 :
                (IU16)(0x1700 | ('A' + (row - 1) * 4 + column))));
        }
    }
    set_screen_start(0);
}

static void app_softpc_machine_test_verify_text_clear(void)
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

static void app_softpc_machine_test_verify_cursor_metadata(void)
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

static void app_softpc_machine_test_verify_panning_refresh(void)
{
    struct attribute_controller saved = attribute_controller;
    DISPLAY_GLOBS saved_display = PCDisplay;
    unsigned char unpanned[16];
    IU32 dirty = getVideodirty_total();
    int i;
    set_offset_per_line(80);
    for (i = 0; i < 8; ++i)
        EGA_planes[i] = (unsigned char)(i & 1 ? 0x33 : 0x55);
    attribute_controller.horizontal_pel_panning.as.abyte = 0;
    nt_ega_hi_graph_std(0, 0, 0, 2, 1);
    lib_memory_copy(unpanned, sc.ConsoleBufInfo.lpBitMap, sizeof(unpanned));
    attribute_controller.address.as_bfld.index_state = 0;
    setVideodirty_total(0);
    vga_ac_outb(0x3c0, 0x33);
    vga_ac_outb(0x3c0, 1);
    assert(attribute_controller.horizontal_pel_panning.as.abyte == 1);
    assert(getVideodirty_total() > 20000);
    setVideodirty_total(0);
    vga_ac_outb(0x3c0, 0x33);
    vga_ac_outb(0x3c0, 1);
    assert(getVideodirty_total() == 0);
    nt_ega_hi_graph_std(0, 0, 0, 1, 1);
    /* One pel selects pixels 1..8, including the following plane byte. */
    assert(lib_memory_compare(sc.ConsoleBufInfo.lpBitMap, unpanned + 1, 8) == 0);
    setVideodirty_total(0);
    vga_ac_outb(0x3c0, 0x30);
    vga_ac_outb(0x3c0, attribute_controller.mode_control.as.abyte ^ 0x20);
    assert(getVideodirty_total() > 20000);
    attribute_controller = saved;
    PCDisplay = saved_display;
    setVideodirty_total(dirty);
}

static void app_softpc_machine_test_verify_panning_pixels(void)
{
    void (*painters[])(int,int,int,int,int) = {
        nt_ega_lo_graph_std, nt_ega_med_graph_std, nt_ega_hi_graph_std
    };
    DISPLAY_GLOBS saved = PCDisplay;
    struct attribute_controller saved_ac = attribute_controller;
    int saved_split = EGA_GRAPH.screen_split.as_word;
    int saved_bank = extensions_controller.ram_bank_select.as_bfld.counter_bank_enable;
    unsigned char expected[32];
    unsigned char *surface = sc.ConsoleBufInfo.lpBitMap;
    int p, bank, wrap, pan, split, row, i;
    nt_init_ega_lo_graph();
    set_offset_per_line(80);
    for (i = 0; i < EGA_PLANE_SIZE * 4; ++i)
        EGA_planes[i] = (unsigned char)(i * 37 + (i >> 3));
    for (p = 0; p < 3; ++p)
    for (bank = 0; bank < 2; ++bank)
    for (wrap = 0; wrap < 2; ++wrap) {
        int xscale = p == 0 ? 2 : 1;
        int yscale = p == 2 ? 1 : 2;
        int address;
        extensions_controller.ram_bank_select.as_bfld.counter_bank_enable = bank;
        address = wrap ? EGA_PLANE_DISP_SIZE - 1 : 0;
        set_pc_pix_height(yscale);
        set_screen_split(yscale - 1);
        attribute_controller.horizontal_pel_panning.as.abyte = 0;
        painters[p](address, 0, 0, 1, 1);
        lib_memory_copy(expected, surface, 8 * xscale);
        painters[p](wrap ? 0 : 1, 0, 0, 1, 1);
        lib_memory_copy(expected + 8 * xscale, surface, 8 * xscale);
        for (pan = 0; pan < 8; ++pan)
        for (split = 0; split < 2; ++split)
        for (row = 0; row < 2; ++row) {
            int shift = split && row ? 0 : pan;
            attribute_controller.mode_control.as_bfld.horiz_pan_mode = split;
            attribute_controller.horizontal_pel_panning.as.abyte = pan;
            painters[p](address, 0, row, 1, 1);
            for (i = 0; i < yscale; ++i)
                assert(lib_memory_compare(surface + (row * yscale + i) * sc.PC_W_Width,
                    expected + shift * xscale, 8 * xscale) == 0);
        }
    }
    PCDisplay = saved;
    attribute_controller = saved_ac;
    set_screen_split(saved_split);
    extensions_controller.ram_bank_select.as_bfld.counter_bank_enable = saved_bank;
}

static void app_softpc_machine_test_verify_ega_dirty_alignment(void)
{
    static const struct {
        void (*update)(void);
        int vga, wrap_rows;
    } routes[] = {
        {ega_graph_update, 0, 0},
        {ega_split_graph_update, 0, 0},
        {ega_wrap_graph_update, 0, 2},
        {ega_wrap_split_graph_update, 0, 1},
        {vga_graph_update, 1, 0},
        {vga_split_graph_update, 1, 0},
        {ega_wrap_graph_update, 0, 0}
    };
    DISPLAY_GLOBS saved = PCDisplay;
    struct attribute_controller saved_ac = attribute_controller;
    void (*saved_paint)() = paint_screen;
    unsigned char *surface = sc.ConsoleBufInfo.lpBitMap;
    lib_size size = (lib_size)sc.PC_W_Width * sc.PC_W_Height;
    unsigned char *complete = lib_allocate(size);
    int offset, i, stride, split, bank, scale, pan;
    int saved_split = EGA_GRAPH.screen_split.as_word;
    int saved_bank = extensions_controller.ram_bank_select.as_bfld.counter_bank_enable;
    assert(complete != NULL);
    set_pc_pix_height(1);
    set_char_height(1);
    set_screen_height(3);
    set_screen_length(320);
    set_display_disabled(0);
    paint_screen = nt_ega_hi_graph_std;
    for (i = 0; i < 4 * EGA_PLANE_SIZE; ++i)
        EGA_planes[i] = (unsigned char)(i * 37 + (i >> 3));
    for (pan = 0; pan < 2; ++pan)
    for (bank = 0; bank < 2; ++bank) {
    int plane_limit;
    attribute_controller.horizontal_pel_panning.as.abyte = pan;
    extensions_controller.ram_bank_select.as_bfld.counter_bank_enable = bank;
    plane_limit = EGA_PLANE_DISP_SIZE;
    for (scale = 1; scale <= 2; ++scale)
    for (stride = 80; stride <= 96; stride += 2)
    for (split = 0; split < 7; ++split)
    for (int cut = (split & 1) && stride == 82 ? 1 : 2;
         cut <= ((split & 1) && stride == 90 ? 3 : 2); ++cut)
    for (offset = 0; offset < 4; ++offset) {
        int row_start[4];
        int vga = routes[split].vga;
        void (*update)(void) = routes[split].update;
        int wrap = routes[split].wrap_rows;
        int origin = wrap ? plane_limit - wrap * stride + offset : offset;
        int columns = stride & 2 ? stride : 80;
        paint_screen = vga ? nt_v7vga_hi_graph_std : nt_ega_hi_graph_std;
        set_pc_pix_height(scale);
        set_screen_height(4 * scale - 1);
        set_bytes_per_line(columns);
        set_offset_per_line(stride);
        set_screen_length(stride * 4);
        set_screen_split(cut * scale - 1 + (split == 3 && scale == 2 && (offset & 1)));
        set_screen_start(origin);
        /* Independent row/address oracle, still using the real painter. */
        lib_memory_set(surface, 0xa5, size);
        for (i = 0; i < 4; ++i) {
            int address = (split % 2 && i >= cut ? (i - cut) * stride :
                origin + i * stride) % plane_limit;
            int first = plane_limit - address;
            row_start[i] = address;
            if (first > columns) first = columns;
            (*paint_screen)(address, 0, i, first, 1);
            if (first < columns)
                (*paint_screen)(0, first * 8, i, columns - first, 1);
        }
        lib_memory_copy(complete, surface, size);
        lib_memory_set(surface, 0xa5, size);
        lib_memory_set(video_copy, 1, 0x8000);
        setVideodirty_total(20001);
        update();
        if (lib_memory_compare(complete, surface, size) != 0)
            fprintf(stderr, "EGA full/oracle mismatch route %d stride %d residue %d\n", split, stride, offset);
        assert(lib_memory_compare(complete, surface, size) == 0);
        if (!pan && !bank && split == 1 && scale == 1 && stride == 80 && !offset) {
            /* Register-only changes must repaint even when VRAM is clean. */
            struct attribute_controller previous = attribute_controller;
            attribute_controller.address.as_bfld.index_state = 0;
            attribute_controller.mode_control.as_bfld.horiz_pan_mode = 0;
            assert(!getVideodirty_total());
            vga_ac_outb(0x3c0, 0x33); vga_ac_outb(0x3c0, 1);
            update();
            assert(lib_memory_compare(surface, complete + 1, 7) == 0);
            int lower = cut * sc.PC_W_Width;
            assert(lib_memory_compare(surface + lower, complete + lower + 1, 7) == 0);
            vga_ac_outb(0x3c0, 0x30);
            vga_ac_outb(0x3c0, attribute_controller.mode_control.as.abyte | 0x20);
            update();
            assert(lib_memory_compare(surface, complete + 1, 7) == 0);
            assert(lib_memory_compare(surface + lower, complete + lower, 8) == 0);
            attribute_controller = previous;
        }
        for (i = 0; i < columns * 4; ++i) {
            int row = i / columns;
            int address = (row_start[row] + i % columns) % plane_limit;
            if (video_copy[address >> 2] != 0)
                fprintf(stderr, "EGA uncleared full mark route %d stride %d residue %d address %d\n",
                    split, stride, offset, address);
            assert(video_copy[address >> 2] == 0);
        }
        lib_memory_set(surface, 0xa5, size);
        lib_memory_set(video_copy, 1, 0x8000);
        setVideodirty_low(0);
        setVideodirty_high(0x7fff);
        setVideodirty_total(1);
        update();
        if (lib_memory_compare(complete, surface, size) != 0) {
            lib_size p = 0;
            while (complete[p] == surface[p]) ++p;
            fprintf(stderr, "EGA dirty/full mismatch route %d stride %d residue %d, pixel %zu: %u/%u, height %d\n",
                split, stride, offset, p, complete[p], surface[p], get_screen_height());
        }
        assert(lib_memory_compare(complete, surface, size) == 0);
        /* A lone terminal group must not disappear through floor division;
           nor may clearing a shared row mark lose its next-row coverage. */
        const int probes[] = {0, 13, columns - 1};
        for (i = 0; i < 12; ++i) {
            int row = i / 3;
            int column = probes[i % 3];
            int address = (row_start[row] + column) % plane_limit;
            EGA_planes[address * (vga ? 1 : 4)] ^= 0xff;
            lib_memory_set(video_copy, 0, 0x8000);
            video_copy[address >> 2] = 1;
            setVideodirty_low(address >> 2);
            setVideodirty_high(address >> 2);
            setVideodirty_total(1);
            update();
            if (video_copy[address >> 2] != 0)
                fprintf(stderr, "EGA uncleared sparse mark route %d stride %d residue %d address %d\n",
                    split, stride, offset, address);
            assert(video_copy[address >> 2] == 0);
            lib_memory_copy(complete, surface, size);
            setVideodirty_total(20001);
            update();
            if (lib_memory_compare(complete, surface, size) != 0)
                fprintf(stderr, "EGA sparse/full mismatch route %d stride %d residue %d address %d\n",
                    split, stride, offset, address);
            assert(lib_memory_compare(complete, surface, size) == 0);
        }
    }
    }
    paint_screen = saved_paint;
    PCDisplay = saved;
    attribute_controller = saved_ac;
    set_screen_split(saved_split);
    extensions_controller.ram_bank_select.as_bfld.counter_bank_enable = saved_bank;
    lib_release(complete);
}

static void app_softpc_machine_test_verify_rgb_pixels(const kvm_types_window_frame *frame, const void *bits,
    const void *info)
{
    const BITMAPINFO *dib = info;
    lib_u32 stride = (frame->graphics->width + 3u) & ~3u;
    for (lib_u32 row = 0u; row < frame->graphics->height; ++row)
        for (lib_u32 col = 0u; col < frame->graphics->width; ++col) {
            lib_u32 rgb = frame->graphics->pixels[row * frame->graphics->stride + col];
            const RGBQUAD *entry = &dib->bmiColors[((const lib_u8 *)bits)[row * stride + col]];
            assert((rgb >> 24u) == 0u && ((rgb >> 16u) & 255u) == entry->rgbRed &&
                ((rgb >> 8u) & 255u) == entry->rgbGreen && (rgb & 255u) == entry->rgbBlue);
        }
}

static lib_bool app_softpc_machine_test_copy_driver_frame(const emulator_machine_driver *driver,
    kvm_types_window_frame_storage *frame)
{
    lib_bool produced;
    assert(driver->copy_frame(driver->context, frame, &produced) == LIB_STATUS_OK);
    if (produced && frame->frame.text) {
        assert(kvm_base_window_frame_validate(&frame->frame) == LIB_STATUS_OK);
    }
    return produced;
}

static void app_softpc_machine_test_verify_cursor_output(emulator_machine_driver *driver,
    kvm_types_window_frame_storage *frame,
    half_word start, lib_bool visible, lib_bool require_frame)
{
    half_word value = 0;
    lib_bool produced;
    outb(0x3d4, 0x0a); inb(0x3d5, &value);
    assert(value == start && is_cursor_visible() == visible);
    host_timer_event(); host_timer_event();
    produced = app_softpc_machine_test_copy_driver_frame(driver, frame);
    assert(!require_frame || produced);
    assert(frame->data.text->cursor_mode == (visible ? KVM_TYPES_CURSOR_HOST : KVM_TYPES_CURSOR_DISABLED));
}

static void app_softpc_machine_test_verify_cursor_disable(emulator_machine_driver *driver,
    kvm_types_window_frame_storage *frame)
{
    const unsigned heights[] = {8u, 14u, 16u, 32u};
    const struct { half_word index, value, start; lib_bool visible, require_frame; } cases[] = {
        {0x0a, 2, 2, LIB_TRUE, LIB_TRUE}, {0x0a, 0x22, 0x22, LIB_FALSE, LIB_TRUE},
        {0x0a, 0x23, 0x23, LIB_FALSE, LIB_FALSE}, {0x0b, 6, 0x23, LIB_FALSE, LIB_FALSE},
        {0x0f, 1, 0x23, LIB_FALSE, LIB_FALSE}, {0x0a, 3, 3, LIB_TRUE, LIB_TRUE},
        {0x0a, 0x23, 0x23, LIB_FALSE, LIB_TRUE}, {0x0a, 3, 3, LIB_TRUE, LIB_TRUE}
    };
    const half_word saved_height = crt_controller.maximum_scan_line.as.abyte;
    const half_word saved_protection = extensions_controller.emulation_control.as.abyte;
    for (unsigned h = 0; h < sizeof(heights) / sizeof(heights[0]); ++h) {
        /* Changing only the font height must not re-enable a disabled cursor. */
        outb(0x3d4, 0x0a); outb(0x3d5, 0x22);
        outb(0x3d4, 9); outb(0x3d5, (saved_height & 0xe0u) | (heights[h] - 1u));
        for (unsigned tick = 0; tick < 4u; ++tick) host_timer_event();
        app_softpc_machine_test_verify_cursor_output(driver, frame, 0x22, LIB_FALSE, LIB_TRUE);
        assert(frame->data.text->font_height == heights[h]);
        outb(0x3d4, 0x0b); outb(0x3d5, 7);
        outb(0x3d4, 0x0f); outb(0x3d5, 0);
        for (unsigned i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
            outb(0x3d4, cases[i].index); outb(0x3d5, cases[i].value);
            app_softpc_machine_test_verify_cursor_output(driver, frame, cases[i].start, cases[i].visible, cases[i].require_frame);
        }
        /* V7 EREB[4] protects both shape registers; the fix cannot bypass it. */
        outb(0x3c4, 6); outb(0x3c5, 0xea);
        outb(0x3c4, 0xeb); outb(0x3c5, saved_protection | 0x10u);
        outb(0x3d4, 0x0a); outb(0x3d5, 0x22);
        outb(0x3d4, 0x0b); outb(0x3d5, 5);
        assert(crt_controller.cursor_start.as.abyte == 3u);
        assert(crt_controller.cursor_end.as_bfld.cursor_end == 6u);
        assert(is_cursor_visible());
        assert(!app_softpc_machine_test_copy_driver_frame(driver, frame));
        outb(0x3c4, 0xeb); outb(0x3c5, saved_protection);
    }
    outb(0x3d4, 9); outb(0x3d5, saved_height);
    for (unsigned tick = 0; tick < 4u; ++tick) host_timer_event();
    outb(0x3d4, 0x0a); outb(0x3d5, 0x3f);
    app_softpc_machine_test_verify_cursor_output(driver, frame, 0x3f, LIB_FALSE, LIB_TRUE);
    outb(0x3d4, 0x0a); outb(0x3d5, 0x1f);
    app_softpc_machine_test_verify_cursor_output(driver, frame, 0x1f, LIB_FALSE, LIB_FALSE);
    /* Original mode programming, not a frontend override, restores visibility. */
    outb(0x3d4, 0x0a); outb(0x3d5, 0x22);
    c_setAH(0); c_setAL(3);
    BIOS[0x42u]();
    for (unsigned tick = 0; tick < 4u; ++tick) host_timer_event();
    assert(!crt_controller.cursor_start.as_bfld.cursor_off);
    app_softpc_machine_test_verify_cursor_output(driver, frame,
        crt_controller.cursor_start.as.abyte, LIB_TRUE, LIB_TRUE);
}

static void app_softpc_machine_test_verify_text_style(emulator_machine_driver *driver,
    kvm_types_window_frame_storage *frame)
{
    app_softpc_machine_test_verify_cursor_disable(driver, frame);
    const unsigned heights[] = {8u, 14u, 16u, 32u};
    const half_word saved_height = crt_controller.maximum_scan_line.as.abyte;
    const half_word saved_end = (half_word)crt_controller.vertical_display_enable_end;
    for (unsigned h = 0; h < sizeof(heights) / sizeof(heights[0]); ++h) {
        const unsigned height = heights[h];
        /* V7 manual CRA/CRB: inclusive VGA end; reversed ranges hide. The
           final two cases preserve the existing overscan boundary policy. */
        const struct { unsigned start, end, top, lines; } shapes[] = {
            {0, 0, 0, 1}, {0, 1, 0, 2}, {2, 2, 2, 1}, {4, 7, 4, 4},
            {7, 2, 0, 0}, {2, 0, 0, 0}, {height - 2, height - 1, height - 2, 2},
            {31, 31, 31, height == 32u ? 1u : 0u},
            {2, height < 32u ? height : 31u, 2, height < 32u ? height - 1u : 30u},
            {2, 31, height < 32u ? 0u : 2u, height < 32u ? height : 30u}
        };
        /* Keep complete character rows while changing the actual font. */
        outb(0x3d4, 0x12); outb(0x3d5, (half_word)(400u / height * height - 1u));
        outb(0x3d4, 9); outb(0x3d5, (saved_height & 0xe0u) | (height - 1u));
        for (unsigned tick = 0; tick < 4u; ++tick) host_timer_event();
        for (unsigned disabled = 0; disabled < 2u; ++disabled)
        for (unsigned i = 0; i < sizeof(shapes) / sizeof(shapes[0]); ++i) {
            const half_word start = (half_word)(shapes[i].start | (disabled ? 0x20u : 0u));
            outb(0x3d4, 0x0a); outb(0x3d5, start);
            outb(0x3d4, 0x0b); outb(0x3d5, (half_word)shapes[i].end);
            if (i == 0u || i == 4u || i == 6u) {
                softpc_device_video_controller_state saved;
                softpc_device_snapshot_capture_video_controller(&saved);
                outb(0x3d4, 0x0a); outb(0x3d5, disabled ? 0u : 0x20u);
                assert(softpc_device_snapshot_restore_video_controller(&saved));
                assert(app_softpc_compat_devices_device_snapshot_rebuild_video_presentation());
            }
            app_softpc_machine_test_verify_cursor_output(driver, frame, start,
                !disabled && shapes[i].lines != 0u, LIB_TRUE);
            const kvm_types_text_frame *text = frame->data.text;
            assert(text->font_height == height);
            if (!disabled && shapes[i].lines != 0u) {
                assert(text->cursor[0].start == shapes[i].top);
                assert(text->cursor[0].height == shapes[i].lines);
                assert(text->cursor[1].height == 0u);
            }
        }
    }
    outb(0x3d4, 0x12); outb(0x3d5, saved_end);
    outb(0x3d4, 9); outb(0x3d5, saved_height);
    for (unsigned tick = 0; tick < 4u; ++tick) host_timer_event();
    assert(app_softpc_machine_test_copy_driver_frame(driver, frame));
    /* A location-only register write must produce without touching characters,
       fonts or synthesizing host_start/end_update in this test. */
    for (unsigned position = 0u; position <= 17u; ++position) {
        assert(!app_softpc_machine_test_copy_driver_frame(driver, frame));
        outb(0x3d4, 0x14); outb(0x3d5, (half_word)position);
        host_timer_event(); host_timer_event();
        assert(app_softpc_machine_test_copy_driver_frame(driver, frame));
        assert(frame->data.text->underline_row == position);
    }
    outb(0x3d4, 0x0a); outb(0x3d5, 14);
    outb(0x3d4, 0x0b); outb(0x3d5, 15);
    outb(0x3d4, 0x14); outb(0x3d5, 31);
    host_timer_event(); host_timer_event();
}

static void app_softpc_machine_test_verify_font_updates(emulator_machine_driver driver,
    kvm_types_window_frame_storage *frame)
{
    /* Real sequencer writes must publish font-only changes through
       the original updater, without a test-supplied host transaction. */
        const unsigned glyph = 'A' * FONT_MAX_HEIGHT;
        unsigned char *bank0 = EGA_planes + FONT_BASE_ADDR + glyph * 4u;
        unsigned char *bank1 = bank0 + (0x4000u << 2);
        unsigned char saved0 = *bank0, saved1 = *bank1;
        unsigned char saved_select = sequencer.character_map_select.as.abyte;
        kvm_types_text_cell saved_cells[80u * 50u];
        *bank0 = 0x55u; *bank1 = 0xaau;
        outb(0x3c4, 3); outb(0x3c5, 0);
        /* Two mode-selection ticks followed by two flush ticks. */
        for (unsigned tick = 0; tick < 4; ++tick) host_timer_event();
        assert(app_softpc_machine_test_copy_driver_frame(&driver, frame));
        assert(frame->data.text->font->primary[glyph] == 0x55u);
        lib_size saved_bytes = frame->data.text->capacity * sizeof(*saved_cells);
        assert(saved_bytes <= sizeof(saved_cells));
        lib_memory_copy(saved_cells, frame->data.text->cells, saved_bytes);
        for (unsigned selection = 0; selection < 2; ++selection) {
            assert(!app_softpc_machine_test_copy_driver_frame(&driver, frame));
            outb(0x3c4, 3); outb(0x3c5, selection == 0 ? 5 : 0);
            for (unsigned tick = 0; tick < 4; ++tick) host_timer_event();
            assert(app_softpc_machine_test_copy_driver_frame(&driver, frame));
            assert(frame->data.text->font->primary[glyph] == (selection == 0 ? 0xaau : 0x55u));
            assert(frame->data.text->font->secondary[glyph] == frame->data.text->font->primary[glyph]);
            assert(lib_memory_compare(saved_cells, frame->data.text->cells, saved_bytes) == 0);
        }
        *bank0 = saved0; *bank1 = saved1;
        outb(0x3c4, 3); outb(0x3c5, saved_select);
        for (unsigned tick = 0; tick < 4; ++tick) host_timer_event();
}

static void app_softpc_machine_test_verify_text_transitions(app_softpc_machine *machine, emulator_machine_driver driver,
    kvm_types_window_frame_storage *frame)
{
    lib_bool produced;
    unsigned saved_columns = get_chars_per_line();
    unsigned saved_height = get_char_height();
    extern int now_width, now_height;
    int saved_width = now_width, saved_rows = now_height;
    extern IU8 c_sas_hw_at(IU32 addr);
    extern void c_sas_store(IU32 addr, IU8 value);
    IU8 saved_font_height = c_sas_hw_at(0x485u);
    set_chars_per_line(81u);
    set_char_height(1u);
    /* Registers can describe the next graphics mode while the
       selected text painter still owns the completed 80x25. */
    host_start_update(); host_end_update();
    assert(app_softpc_machine_test_copy_driver_frame(&driver, frame));
    assert(frame->data.text->text_columns == 80u &&
        frame->data.text->text_rows == 25u);
    set_chars_per_line(0u);
    host_start_update(); host_end_update();
    assert(app_softpc_machine_test_copy_driver_frame(&driver, frame));
    set_chars_per_line(saved_columns);
    set_char_height(saved_height);
    now_width = 81;
    host_start_update(); host_end_update();
    assert(!app_softpc_machine_test_copy_driver_frame(&driver, frame));
    now_width = saved_width;
    {
        const unsigned text_rows[] = {22, 25, 43, 50, 60, 25, 50};
        for (unsigned row_mode = 0; row_mode < sizeof(text_rows)/sizeof(text_rows[0]); ++row_mode) {
            const void *surface;
            lib_u32 columns, rows, stride, cell_bytes;
            lib_bool available;
            now_height = text_rows[row_mode];
            assert(softpc_standalone_text_prepare(now_width, now_height));
            assert(app_softpc_machine_presentation_text(machine, &surface,
                &columns, &rows, &stride, &cell_bytes, &available) == LIB_STATUS_OK && available);
            unsigned char *last = (unsigned char *)surface +
                ((rows - 1u) * stride + 79u) * cell_bytes;
            unsigned char saved = *last;
            *last = 'Z';
            host_start_update(); host_end_update();
            assert(app_softpc_machine_test_copy_driver_frame(&driver, frame));
            assert(frame->data.text->text_rows == rows &&
                (lib_u8)kvm_base_text_symbol(frame->data.text->cells[(rows - 1u) * 80u + 79u]) == 'Z');
            *last = saved;
        }
    }
    now_height = 51;
    host_start_update(); host_end_update();
    assert(!app_softpc_machine_test_copy_driver_frame(&driver, frame));
    now_height = 0;
    host_start_update(); host_end_update();
    assert(!app_softpc_machine_test_copy_driver_frame(&driver, frame));
    now_height = saved_rows;
    assert(softpc_standalone_text_prepare(now_width, now_height));
    c_sas_store(0x485u, 32u);
    host_start_update(); host_end_update();
    assert(app_softpc_machine_test_copy_driver_frame(&driver, frame));
    assert(frame->data.text->font_height == saved_height);
    {
        const unsigned heights[] = {17u, 24u, 32u};
        for (unsigned h = 0; h < sizeof(heights)/sizeof(heights[0]); ++h) {
            set_char_height(heights[h]);
            host_start_update(); host_end_update();
            assert(app_softpc_machine_test_copy_driver_frame(&driver, frame));
            assert(frame->data.text->font_height == heights[h]);
        }
    }
    set_char_height(33u);
    host_start_update(); host_end_update();
    assert(driver.copy_frame(driver.context, frame, &produced) == LIB_STATUS_UNSUPPORTED);
    assert(!produced && frame->data.text->font_height == 33u);
    set_char_height(0u);
    host_start_update(); host_end_update();
    assert(app_softpc_machine_test_copy_driver_frame(&driver, frame));
    assert(frame->data.text->font_height == 0u);
    set_char_height(saved_height);
    c_sas_store(0x485u, saved_font_height);
    /* Intermediate geometry is not a completed unsupported mode. */
    now_height = 50;
    assert(softpc_standalone_text_prepare(now_width, now_height));
    set_display_disabled(1);
    host_start_update(); host_end_update();
    assert(!app_softpc_machine_test_copy_driver_frame(&driver, frame));
    set_display_disabled(0);
    set_mode_change_required(TRUE);
    host_start_update(); host_end_update();
    assert(!app_softpc_machine_test_copy_driver_frame(&driver, frame));
    set_mode_change_required(FALSE);
    host_start_update(); host_end_update();
    assert(app_softpc_machine_test_copy_driver_frame(&driver, frame));
    assert(frame->data.text->text_rows == 50u);
    now_height = saved_rows;
    assert(softpc_standalone_text_prepare(now_width, now_height));
    {
        byte *saved_planes = EGA_planes;
        EGA_planes = NULL;
        host_start_update(); host_end_update();
        assert(driver.copy_frame(driver.context, frame, &produced) == LIB_STATUS_IO_ERROR);
        assert(!produced);
        EGA_planes = saved_planes;
    }
    host_start_update(); host_end_update();
    assert(app_softpc_machine_test_copy_driver_frame(&driver, frame));
}

static void app_softpc_machine_test_verify_attribute_fonts(app_softpc_machine *machine, emulator_machine_driver driver,
    kvm_types_window_frame_storage *frame)
{
    const void *surface;
    lib_u32 columns, rows, stride, cell_bytes;
    lib_bool available;
    unsigned saved_select = get_attrib_font_select();
    assert(app_softpc_machine_presentation_text(machine, &surface,
        &columns, &rows, &stride, &cell_bytes, &available) == LIB_STATUS_OK && available);
    assert(surface && columns && rows && stride == columns && cell_bytes == 4u);
    unsigned char *cells = (unsigned char *)surface;
    unsigned char saved_attribute = cells[1];
    for (unsigned enabled = 0; enabled < 2; ++enabled) {
        set_attrib_font_select(enabled);
        for (unsigned attribute = 0; attribute < 256; ++attribute) {
            cells[1] = (unsigned char)attribute;
            host_start_update(); host_end_update();
            assert(app_softpc_machine_test_copy_driver_frame(&driver, frame));
            assert(!frame->frame.graphics);
            assert((kvm_base_text_attribute(frame->data.text->cells[0]) & 15u) == (attribute & 15u));
            assert(((kvm_base_text_attribute(frame->data.text->cells[0]) >> 4) & 15u) == (attribute >> 4));
            assert(((kvm_base_text_symbol(frame->data.text->cells[0]) - KVM_TYPES_TEXT_GLYPH_BASE) >> 8) ==
                (unsigned)(enabled && (attribute & 8u)));
        }
    }
    cells[1] = saved_attribute;
    set_attrib_font_select(saved_select);
}

static void app_softpc_machine_test_verify_padded_graphics(app_softpc_machine *machine, emulator_machine_driver driver,
    kvm_types_window_frame_storage *frame)
{
    lib_bool produced;
    /* Exercise the actual publication boundary with padded 3-pixel rows. */
        BITMAPINFO painter = {0};
        PBITMAPINFO previous = sc.ConsoleBufInfo.lpBitMapInfo;
        const void *bits, *info;
        lib_u32 width, height;
        SMALL_RECT rect = {0, 0, 2, 1};
        painter.bmiHeader.biWidth = 3;
        painter.bmiHeader.biHeight = -2;
        painter.bmiHeader.biBitCount = 8;
        assert(app_softpc_compat_standalone_dib_bind(&painter));
        assert(app_softpc_machine_presentation_dib(machine, &bits, &info, &width, &height));
        BITMAPINFO *dib = (BITMAPINFO *)info;
        BITMAPINFOHEADER saved = dib->bmiHeader;
        RGBQUAD colours[2] = {dib->bmiColors[0], dib->bmiColors[1]};
        dib->bmiColors[0] = (RGBQUAD){0x56, 0x34, 0x12, 0};
        dib->bmiColors[1] = (RGBQUAD){0xef, 0xcd, 0xab, 0};
        const lib_u8 pattern[] = {0, 1, 0, 255, 1, 0, 1, 254};
        lib_memory_copy((void *)bits, pattern, sizeof(pattern));
        assert(app_softpc_compat_standalone_dib_damage(&rect, TRUE));
        for (unsigned field = 0; field < 6; ++field) {
            dib->bmiHeader = saved;
            if (field == 0) dib->bmiHeader.biSize = 0;
            if (field == 1) dib->bmiHeader.biHeight = 2;
            if (field == 2) dib->bmiHeader.biPlanes = 2;
            if (field == 3) dib->bmiHeader.biBitCount = 24;
            if (field == 4) dib->bmiHeader.biCompression = BI_RLE8;
            if (field == 5) dib->bmiHeader.biClrUsed = 16;
            assert(driver.copy_frame(driver.context, frame, &produced) ==
                (field < 3 ? LIB_STATUS_INVALID_ARGUMENT : LIB_STATUS_UNSUPPORTED));
            assert(!produced);
        }
        dib->bmiHeader = saved;
        /* Rejections did not consume the pending damage. */
        assert(app_softpc_machine_test_copy_driver_frame(&driver, frame));
        const lib_u32 expected[] = {0x123456, 0xabcdef, 0x123456, 0xabcdef, 0x123456, 0xabcdef};
        assert(frame->data.graphics->stride == 3 && frame->data.graphics->height == 2);
        assert(lib_memory_compare(frame->data.graphics->pixels, expected, sizeof(expected)) == 0);
        for (unsigned index = 0; index < 256; ++index) {
            RGBQUAD prior = dib->bmiColors[index];
            dib->bmiColors[index] = (RGBQUAD){0x56, 0x34, 0x12, 0xff};
            ((lib_u8 *)bits)[0] = (lib_u8)index;
            assert(app_softpc_compat_standalone_dib_damage(&rect, TRUE));
            assert(app_softpc_machine_test_copy_driver_frame(&driver, frame));
            assert(frame->data.graphics->pixels[0] == 0x123456u);
            app_softpc_machine_test_verify_rgb_pixels(&frame->frame, bits, info);
            dib->bmiColors[index] = prior;
        }
        dib->bmiColors[0] = colours[0]; dib->bmiColors[1] = colours[1];
        assert(app_softpc_compat_standalone_dib_bind(previous));
        host_flush_screen();
}

static void app_softpc_machine_test_verify_driver_geometry(app_softpc_machine *machine)
{
    static const unsigned modes[] = {
        0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69,
        0x12, 0x13, 0x67, 0x03, 0x60
    };
    static const unsigned widths[] = {
        752, 720, 800, 1024, 1024, 1024, 640, 640, 720, 800,
        640, 640, 640, 0, 752
    };
    app_softpc_machine_vm_driver *adapter = NULL;
    emulator_machine_driver driver;
    kvm_types_window_frame_storage *frame = lib_allocate_zero(1u, sizeof(*frame));
    unsigned index, pass;
    assert(frame != NULL);
    assert(app_softpc_machine_vm_driver_create(&adapter, machine) == LIB_STATUS_OK);
    app_softpc_machine_vm_driver_describe(adapter, &driver);
    for (pass = 0; pass < 2; ++pass)
    for (index = 0; index < sizeof(modes) / sizeof(modes[0]); ++index) {
        const void *bits;
        const void *info;
        lib_u32 width, height;
        lib_i32 left, top, right, bottom;
        SMALL_RECT rect;
        c_setAH(modes[index] >= 0x60 ? 0x6f : 0);
        c_setAL(modes[index] >= 0x60 ? 5 : (unsigned char)modes[index]);
        c_setBX((unsigned short)modes[index]);
        BIOS[0x42u]();
        host_timer_event();
        host_timer_event();
        assert(Currently_emulated_video_mode == modes[index]);
        if (modes[index] == 3) {
            app_softpc_machine_test_verify_text_style(&driver, frame);
            app_softpc_machine_test_verify_font_updates(driver, frame);
            kvm_base_window_frame_release(frame);
            host_start_update(); host_end_update();
            assert(app_softpc_machine_test_copy_driver_frame(&driver, frame));
            assert(!frame->frame.graphics);
            /* Idle sampling has no producer work. Real host mutations rearm it. */
            assert(!app_softpc_machine_test_copy_driver_frame(&driver, frame));
            app_softpc_compat_standalone_dib_begin_update();
            assert(app_softpc_compat_fill_console_character(NULL, 'X', 1u, (COORD){0, 0}, NULL));
            assert(!app_softpc_machine_test_copy_driver_frame(&driver, frame));
            app_softpc_compat_standalone_dib_end_update();
            assert(app_softpc_machine_test_copy_driver_frame(&driver, frame));
            assert((lib_u8)kvm_base_text_symbol(frame->data.text->cells[0]) == 'X');
            assert(!app_softpc_machine_test_copy_driver_frame(&driver, frame));
            outb(0x3d4, 0x0e); outb(0x3d5, 1);
            outb(0x3d4, 0x0f); outb(0x3d5, 67); /* row 4, column 3 */
            host_timer_event(); host_timer_event();
            assert(app_softpc_machine_test_copy_driver_frame(&driver, frame));
            assert(frame->data.text->cursor_column == 3 && frame->data.text->cursor_row == 4);
            assert(!app_softpc_machine_test_copy_driver_frame(&driver, frame));
            for (unsigned attribute = 0; attribute < 256u; ++attribute) {
                app_softpc_compat_standalone_dib_begin_update();
                assert(app_softpc_compat_fill_console_attribute(NULL, (WORD)attribute, 1u,
                    (COORD){0, 0}, NULL));
                app_softpc_compat_standalone_dib_end_update();
                assert(app_softpc_machine_test_copy_driver_frame(&driver, frame));
                assert((kvm_base_text_attribute(frame->data.text->cells[0]) >> 8) == ((attribute & 0x77u) == 1u));
            }
            assert(frame->data.text->text_columns == 80u &&
                frame->data.text->text_rows == 25u);
            app_softpc_machine_test_verify_text_transitions(machine, driver, frame);
            app_softpc_machine_test_verify_attribute_fonts(machine, driver, frame);
            const lib_u16 *map = frame->data.text->font->characters.primary;
            assert(map[0]==' ' && map['A']=='A');
            assert(map[1]==0x263a && map[0x7f]==0x2302);
            assert(map[0xb3]==0x2502 && map[0xc4]==0x2500);
            assert(map[0xda]==0x250c && map[0xdb]==0x2588);
            assert(map[0x82]==0xe9 && map[0xff]==0xa0);
            assert(lib_memory_compare(map, frame->data.text->font->characters.secondary,
                sizeof(frame->data.text->font->characters.primary)) == 0);
            continue;
        }
        assert(app_softpc_machine_presentation_dib(machine, &bits, &info,
            &width, &height));
        assert(width == widths[index]);
        if (get_256_colour_mode() && get_seq_chain4_mode() && get_chain4_mode()) {
            extern IU8 c_sas_hw_at(IU32 addr);
            extern void c_sas_store(IU32 addr, IU8 val);
            IU8 saved_mode = c_sas_hw_at(0x449u);
            unsigned bda_mode;
            for (bda_mode = 0; bda_mode <= 0xffu; ++bda_mode) {
                /* BIOS bookkeeping alone cannot change the active packed
                   painter's geometry, including Win3.1's observed E0h;
                   no display register is written here. */
                c_sas_store(0x449u, (IU8)bda_mode);
                choose_display_mode();
                assert(app_softpc_machine_presentation_dib(machine, &bits, &info,
                    &width, &height));
                assert(width == widths[index]);
            }
            c_sas_store(0x449u, saved_mode);
            choose_display_mode();
        }
        while (app_softpc_machine_presentation_take_dirty(machine, &left, &top,
                &right, &bottom)) { }
        host_mark_screen_refresh();
        host_flush_screen();
        assert(app_softpc_machine_test_copy_driver_frame(&driver, frame));
        assert(frame->frame.graphics);
        assert(frame->data.graphics->width == width && frame->data.graphics->height == height);
        /* A legitimate full-height half repaint must not resize the frame.
         * Both halves are tested across original mode transitions. */
        rect.Left = 0; rect.Top = 0;
        rect.Right = (SHORT)((pass ? width / 2u : width) - 1u);
        rect.Bottom = (SHORT)(height - 1u);
        assert(app_softpc_compat_standalone_dib_damage(&rect, TRUE));
        assert(app_softpc_machine_test_copy_driver_frame(&driver, frame));
        assert(frame->frame.graphics);
        if (frame->data.graphics->width != width || frame->data.graphics->height != height)
            fprintf(stderr, "mode %02x pass %u: DIB %ux%u, frame %ux%u\n",
                modes[index], pass, width, height,
                frame->data.graphics->width, frame->data.graphics->height);
        assert(frame->data.graphics->width == width && frame->data.graphics->height == height);
        assert(frame->data.graphics->stride == width);
        app_softpc_machine_test_verify_rgb_pixels(&frame->frame, bits, info);
        rect.Left = (SHORT)(width / 2u); rect.Right = (SHORT)(width - 1u);
        assert(app_softpc_compat_standalone_dib_damage(&rect, TRUE));
        assert(app_softpc_machine_test_copy_driver_frame(&driver, frame));
        assert(frame->data.graphics->width == width);
        app_softpc_machine_test_verify_rgb_pixels(&frame->frame, bits, info);
        /* A graphics route with no complete dirty frame must publish nothing.
           It must never substitute the text surface: restoration relies on
           this same rule while the indexed painter is being rebuilt. */
        assert(!app_softpc_machine_test_copy_driver_frame(&driver, frame));
        {
            const BITMAPINFO *dib = (const BITMAPINFO *)info;
            PALETTEENTRY colour = { dib->bmiColors[0].rgbRed,
                dib->bmiColors[0].rgbGreen, dib->bmiColors[0].rgbBlue, 0 };
            colour.peRed ^= 0xffu;
            app_softpc_compat_standalone_dib_set_palette_entries(&colour, 1u);
            assert(app_softpc_machine_test_copy_driver_frame(&driver, frame));
            app_softpc_machine_test_verify_rgb_pixels(&frame->frame, bits, info);
            assert(!app_softpc_machine_test_copy_driver_frame(&driver, frame));
            colour.peRed ^= 0xffu;
            app_softpc_compat_standalone_dib_set_palette_entries(&colour, 1u);
            assert(app_softpc_machine_test_copy_driver_frame(&driver, frame));
        }
    }
    app_softpc_machine_test_verify_padded_graphics(machine, driver, frame);
    app_softpc_machine_vm_driver_destroy(adapter);
    kvm_base_window_frame_release(frame); lib_release(frame);
}

static void app_softpc_machine_test_verify_snapshot_rebuilds_graphics_surface(app_softpc_machine *machine)
{
    softpc_device_video_controller_state saved;
    softpc_device_video_controller_state captured;
    const void *bits;
    const void *info;
    lib_u32 width;
    lib_u32 height;
    unsigned reset;
    unsigned saved_char_height;
    unsigned saved_offset;
    unsigned saved_length;

    /* Earlier painter probes intentionally override derived geometry. Start
       this round trip from an actual BIOS-programmed controller instead. */
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    c_setAH(0x6fu); c_setAL(5u); c_setBX(0x0060u);
    BIOS[0x42u]();
    host_timer_event(); host_timer_event();
    saved_char_height = get_char_height();
    saved_offset = get_offset_per_line();
    saved_length = get_screen_length();

    /* The controller archive carries the V7 mode identity alongside raw
       registers.  Full presentation rebuilding additionally depends on the
       complete core-memory archive, so that is covered by snapshot tests. */
    softpc_device_snapshot_capture_video_controller(&saved);
    assert(saved.plane_enable == getVideoplane_enable());
    assert(saved.graphics[4] == getVideoread_mapped_plane());
    assert(saved.graphics[8] == (getVideobit_prot_mask() & 0xff));
    assert(saved.dac_mask == get_DAC_mask());
    c_setAH(0x6fu); c_setAL(5u); c_setBX(0x0063u);
    BIOS[0x42u]();
    host_timer_event(); host_timer_event();
    assert(app_softpc_machine_presentation_dib(machine, &bits, &info, &width, &height));
    assert(width == 1024u && height == 768u);
    assert(softpc_device_snapshot_restore_video_controller(&saved));
    assert(!get_double_pix_wid());
    assert(!get_graph_shift_reg());
    assert(!get_256_colour_mode());
    assert(app_softpc_compat_devices_device_snapshot_rebuild_video_presentation());
    assert(get_char_height() == saved_char_height);
    assert(get_offset_per_line() == saved_offset);
    assert(get_screen_length() == saved_length);
    assert(get_display_disabled() == 0);
    /* Register 5 selects both display flags. Restore mode changes
       across actual ports, including the zero-valued register. */
    for (int shift = 0; shift <= 2; ++shift) {
        outb(0x3ce, 5); outb(0x3cf, (half_word)(shift << 5));
        assert(!!get_graph_shift_reg() == (shift == 1));
        assert(!!get_256_colour_mode() == (shift == 2));
        outb(0x3c4, 1); outb(0x3c5, saved.clocking_mode | 8);
        outb(0x3c4, 4); outb(0x3c5, 0x0e);
        assert(get_chain4_mode());
        assert(get_double_pix_wid());
        assert(softpc_device_snapshot_restore_video_controller(&saved));
        assert(!get_chain4_mode() && !get_graph_shift_reg());
        assert(!get_256_colour_mode() && !get_double_pix_wid());
    }
    /* Lock CRTC only after programming it. The restored lock must still work. */
    outb(0x3c4, 6); outb(0x3c5, 0xea);
    outb(0x3c4, 0xeb); outb(0x3c5, 0);
    outb(0x3d4, 0x0a); outb(0x3d5, 5);
    outb(0x3c4, 0xeb); outb(0x3c5, 0x38);
    outb(0x3c4, 0xa5); outb(0x3c5, 0x7f);
    outb(0x3c4, 0xf3); outb(0x3c5, 0xff);
    outb(0x3c4, 0xf9); outb(0x3c5, 0xff);
    outb(0x3c4, 0xfe); outb(0x3c5, 0xf1);
    outb(0x3c4, 0x83); outb(0x3c5, 0xb3);
    softpc_device_snapshot_capture_video_controller(&captured);
    assert(captured.attribute_index == 0xb3);
    assert(attribute_controller.address.as.abyte == 0xb3);
    assert(captured.v7[6] == 9 && captured.v7[14] == 3);
    assert(captured.v7[20] == 1 && captured.v7[25] == 0);
    assert(captured.crtc[10] == 5);
    assert(softpc_device_snapshot_restore_video_controller(&captured));
    assert(crt_controller.cursor_start.as.abyte == 5);
    assert(attribute_controller.address.as.abyte == 0xb3);
    outb(0x3c0, 5);
    assert(attribute_controller.horizontal_pel_panning.as.abyte == 5);
    outb(0x3d4, 0x0a); outb(0x3d5, 6);
    assert(crt_controller.cursor_start.as.abyte == 5);
    assert(softpc_device_snapshot_restore_video_controller(&saved));
    /* SR0 reads as 3. A later clock write may supersede its display state. */
    for (reset = 0; reset < 4; ++reset) {
        half_word value;
        outb(0x3c4, 0); outb(0x3c5, (half_word)reset);
        inb(0x3c5, &value);
        assert(value == 3);
        softpc_device_snapshot_capture_video_controller(&captured);
        assert(captured.display_disabled == ((~reset) & 3));
        outb(0x3c5, (half_word)(reset ^ 3));
        assert(softpc_device_snapshot_restore_video_controller(&captured));
        assert(get_display_disabled() == ((~reset) & 3));
    }
    outb(0x3c4, 0); outb(0x3c5, 0);
    outb(0x3c4, 1); outb(0x3c5, saved.clocking_mode | 0x20);
    outb(0x3c5, saved.clocking_mode);
    assert(get_display_disabled() == 0);
    softpc_device_snapshot_capture_video_controller(&captured);
    assert(softpc_device_snapshot_restore_video_controller(&captured));
    assert(get_display_disabled() == 0);
    outb(0x3c5, saved.clocking_mode | 0x20);
    outb(0x3c4, 0); outb(0x3c5, 3);
    assert(get_display_disabled() == 0);
    softpc_device_snapshot_capture_video_controller(&captured);
    assert(softpc_device_snapshot_restore_video_controller(&captured));
    assert(get_display_disabled() == 0);
    assert(softpc_device_snapshot_restore_video_controller(&saved));
}

static void app_softpc_machine_test_verify_v7_cpu_scanout(app_softpc_machine *machine)
{
        extern IU8 c_sas_hw_at(IU32 addr);
    extern void c_sas_store(IU32 addr, IU8 value);
    extern void remove_v7ptr(void);
    const unsigned modes[] = { 0x66, 0x67, 0x68, 0x69 };
    const unsigned widths[] = { 640, 640, 720, 800 };
    const unsigned heights[] = { 400, 480, 540, 600 };
    unsigned mode, origin, step;

    for (mode = 0; mode < 4; ++mode) {
        c_setAH(0x6f); c_setAL(5); c_setBX((unsigned short)modes[mode]);
        BIOS[0x42]();
        outb(0x3c4, 6); outb(0x3c5, 0xea);
        outb(0x3c4, 0xf9); outb(0x3c5, 0);
        /* Include the virtual pitch used by the captured 640-mode driver. */
        if (mode < 2) {
            outb(0x3d4, 0x13); outb(0x3d5, 0x80);
        }
        unsigned pitch = mode < 2 ? 1024 : widths[mode];
        unsigned memory_mode = sequencer.memory_mode.as.abyte;
        outb(0x3c4, 2); outb(0x3c5, 1);
        outb(0x3ce, 4); outb(0x3cf, 0);
        for (origin = 0; origin <= 4; origin += 4) {
            outb(0x3d4, 0x0c); outb(0x3d5, 0);
            outb(0x3d4, 0x0d); outb(0x3d5, (half_word)origin);
            /* Enabled, disabled, enabled: use the real SR4 receiver. */
            for (step = 0; step < 3; ++step) {
                const void *bits, *info;
                lib_u32 width, height;
                unsigned char *surface;
                unsigned row, address;
                outb(0x3c4, 4);
                outb(0x3c5, (half_word)(step == 1 ?
                    memory_mode & ~8u : memory_mode));
                host_timer_event(); host_timer_event();
                assert(app_softpc_machine_presentation_dib(machine, &bits, &info,
                    &width, &height));
                assert(width == widths[mode] && height == heights[mode]);
                assert(get_offset_per_line() == (int)pitch);
                assert(get_screen_start() == (int)origin);
                assert(paint_screen == nt_v7vga_hi_graph_std);
                surface = (unsigned char *)bits;

                /* CPU access must still select different backing addresses;
                   display independence must not disable CPU chain4 behavior. */
                EGA_planes[0x120] = EGA_planes[0x480] = 0;
                c_sas_store(0xa0120, 0x5a);
                address = step == 1 ? 0x480 : 0x120;
                assert(EGA_planes[address] == 0x5a);
                assert(EGA_planes[step == 1 ? 0x120 : 0x480] == 0);
                assert(c_sas_hw_at(0xa0120) == 0x5a);

                for (address = 0; address < 4u * EGA_PLANE_SIZE; ++address)
                    EGA_planes[address] = (unsigned char)(address * 37u +
                        (address >> 10));
                host_mark_screen_refresh();
                vga_graph_update();
                /* Independent raw-byte row oracle; no corrected test stride
                   or directly selected painter is supplied to the updater. */
                for (row = 0; row < height; ++row)
                    assert(lib_memory_compare(surface + row * width,
                        EGA_planes + origin + row * pitch, width) == 0);
                row = height / 2;
                address = origin + row * pitch + width - 1;
                EGA_planes[address] ^= 0xff;
                lib_memory_set(video_copy, 0, 0x8000);
                video_copy[address >> 2] = 1;
                setVideodirty_low(address >> 2);
                setVideodirty_high(address >> 2);
                setVideodirty_total(1);
                vga_graph_update();
                assert(surface[row * width + width - 1] == EGA_planes[address]);
                for (row = 0; row < height; ++row)
                    assert(lib_memory_compare(surface + row * width,
                        EGA_planes + origin + row * pitch, width) == 0);

                /* Program the original pointer registers and invoke its
                   coordinate conversion, not the already-converted callback. */
                extensions_controller.interface_control.as_bfld.pointer_bank_select = 0;
                extensions_controller.pointer_pattern = 0;
                lib_memory_set(EGA_planes + 0x30000, 0xff, 128);
                lib_memory_set(EGA_planes + 0x30080, 0, 128);
                EGA_planes[0x30000] = 0x7f;
                EGA_planes[0x30080] = 0x80;
                surface[6u * width + 8u] = 0x35;
                extensions_controller.cursor_attrs.as_bfld.pointer_enable = 1;
                outb(0x3c4, 0x9c); outb(0x3c5, 0);
                outb(0x3c4, 0x9d); outb(0x3c5, 16);
                outb(0x3c4, 0x9e); outb(0x3c5, 0);
                outb(0x3c4, 0x9f); outb(0x3c5, 6);
                assert(surface[6u * width + 8u] == 0xff);
                remove_v7ptr();
                extensions_controller.cursor_attrs.as_bfld.pointer_enable = 0;
            }
        }
    }
}

static void app_softpc_machine_test_verify_bios_cga_pixel_handoff(void)
{
    for (unsigned mode = 4; mode <= 6; ++mode) {
        c_setAH(0); c_setAL((IU8)mode);
        BIOS[0x42]();
        for (unsigned y = 0; y < 3; ++y)
        for (unsigned x = 0; x < 20; ++x) {
            IU8 colour = (IU8)(mode == 6 ? 1 : 3);
            c_setAH(0x0c); c_setAL(colour); c_setBX(0);
            c_setCX((IU16)x); c_setDX((IU16)y);
            BIOS[0x42]();
            c_setAH(0x0d);
            BIOS[0x42]();
            assert((c_getAX() & 0xff) == colour);
            if (mode != 6) {
                c_setAH(0x0c); c_setAL(0x81); c_setBX(0);
                c_setCX((IU16)x); c_setDX((IU16)y);
                BIOS[0x42]();
                c_setAH(0x0d);
                BIOS[0x42]();
                assert((c_getAX() & 0xff) == 2);
            }
        }
    }
}

static void app_softpc_machine_test_verify_text_bios_aperture(void)
{
    extern sys_addr video_pc_low_regen, video_pc_high_regen;
    extern IU32 read_byte_ev_glue(IU32 address);
    c_setAH(0); c_setAL(3);
    BIOS[0x42]();
    /* Select the existing SAS path with unchained access, still at B8000.
       The cached physical-mode aperture must not override the BDA text mode. */
    outb(0x3c4, 4); outb(0x3c5, 6);
    outb(0x3ce, 5); outb(0x3cf, 0);
    outb(0x3ce, 6); outb(0x3cf, 0x0c);
    video_pc_low_regen = 0xa0000;
    video_pc_high_regen = 0xaffff;
    c_setAH(2); c_setBX(0); c_setDX(0);
    BIOS[0x42]();
    c_setAH(9); c_setAL('A'); c_setBX(7); c_setCX(1);
    BIOS[0x42]();
    assert((IU8)read_byte_ev_glue(0xb8000) == 'A');
    assert((IU8)read_byte_ev_glue(0xb8001) == 7);
    c_setAH(0x0a); c_setAL('B'); c_setBX(0); c_setCX(1);
    BIOS[0x42]();
    c_setAH(8);
    BIOS[0x42]();
    assert(c_getAX() == 0x0742);
    /* Full-width clear uses the text aperture's upper bound as well. */
    c_setAH(6); c_setAL(0); c_setBX(0x0700); c_setCX(0); c_setDX(79);
    BIOS[0x42]();
    assert((IU8)read_byte_ev_glue(0xb8000) == ' ');
    assert((IU8)read_byte_ev_glue(0xb809e) == ' ');
    /* The hardware may display a different page from the BIOS caller. */
    set_screen_start(0x800);
    for (unsigned op = 6; op <= 7; ++op) {
        for (unsigned last = 1; last <= 79; last += 78) {
            write_byte_ev_glue(0xb8000, 'X');
            write_byte_ev_glue(0xb80a0, 'Y');
            c_setAH(op); c_setAL(1); c_setBX(0x1700); c_setCX(0); c_setDX(0x100 | last);
            BIOS[0x42]();
            assert((IU8)read_byte_ev_glue(0xb8000) == (op == 6 ? 'Y' : ' '));
            assert((IU8)read_byte_ev_glue(0xb80a0) == (op == 6 ? ' ' : 'X'));
        }
    }
    set_screen_start(0);
    write_byte_ev_glue(0xb80a0, 'X');
    write_byte_ev_glue(0xb8140, 'Z');
    c_setAH(6); c_setAL(0); c_setBX(0x1700); c_setCX(0); c_setDX(0x014f);
    BIOS[0x42]();
    assert((IU8)read_byte_ev_glue(0xb80a0) == ' ');
    assert((IU8)read_byte_ev_glue(0xb8140) == 'Z');
    c_setAH(2); c_setBX(0); c_setDX(0);
    BIOS[0x42]();
    c_setAH(0x0e); c_setAL('T');
    BIOS[0x42]();
    assert((IU8)read_byte_ev_glue(0xb8000) == 'T');
    c_setAH(2); c_setBX(0); c_setDX(0x1800);
    BIOS[0x42]();
    write_byte_ev_glue(0xb8f01, 0x37);
    c_setAH(0x0e); c_setAL(10);
    BIOS[0x42]();
    assert((IU8)read_byte_ev_glue(0xb8f01) == 0x37);
    assert(video_pc_low_regen == 0xa0000 && video_pc_high_regen == 0xaffff);
    {
        extern void c_sas_storew(IU32, IU16);
        /* Only two complete cells fit before the BIOS page limit. */
        video_pc_high_regen = 0xbfffd;
        c_sas_storew(0x44e, 0x7ffc);
        write_byte_ev_glue(0xbfffc, 'X');
        write_byte_ev_glue(0xbfffe, 'Y');
        c_setAH(6); c_setAL(0); c_setBX(0x1700); c_setCX(0); c_setDX(79);
        BIOS[0x42]();
        assert((IU8)read_byte_ev_glue(0xbfffc) == ' ');
        assert((IU8)read_byte_ev_glue(0xbfffe) == ' ');
        c_sas_storew(0x44e, 0);
    }
    video_pc_low_regen = 0xb8000;
    video_pc_high_regen = 0xbffff;
}

static void app_softpc_machine_test_verify_ega_active_width(void)
{
    const unsigned char modes[] = {0x0d, 0x0e, 0x12};
    const int groups[] = {42, 84, 96};

    for (int i = 0; i < 3; ++i) {
        half_word protect;
        unsigned char *surface;

        c_setAH(0); c_setAL(modes[i]); BIOS[0x42u]();
        host_timer_event(); host_timer_event();
        outb(0x3d4, 0x11); inb(0x3d5, &protect);
        outb(0x3d5, protect & 0x7f);
        outb(0x3d4, 1); outb(0x3d5, groups[i] - 1);
        host_timer_event(); host_timer_event();
        assert(get_bytes_per_line() == groups[i] && sc.PC_W_Width == 640);
        surface = sc.ConsoleBufInfo.lpBitMap;
        lib_memory_set(EGA_planes, 0, 4u * EGA_PLANE_SIZE);
        surface[0] = surface[639] = 0xa5;
        setVideodirty_total(20001);
        (*update_alg.calc_update)();
        assert(surface == sc.ConsoleBufInfo.lpBitMap);
        assert(surface[0] == 0 && surface[639] == 0);
    }
}

static void app_softpc_machine_test_verify_ega_plane_panning(void)
{
    c_setAH(0); c_setAL(0x12); BIOS[0x42u]();
    host_timer_event(); host_timer_event();
    assert(paint_screen == nt_ega_hi_graph_std);
    for (int i = 0; i < 12; ++i)
        EGA_planes[i] = (unsigned char)(37 * i + 19);
    for (int mask = 0; mask < 16; ++mask) {
        half_word status;
        inb(0x3da, &status);
        outb(0x3c0, 0x32); outb(0x3c0, mask);
        assert(get_plane_mask() == mask);
        for (int pan = 0; pan < 8; ++pan) {
            const unsigned char *pixels = sc.ConsoleBufInfo.lpBitMap;
            outb(0x3c0, 0x33); outb(0x3c0, pan);
            (*paint_screen)(0, 0, 0, 2, 1);
            for (int x = 0; x < 16; ++x) {
                int bit = x + pan;
                int expected = 0;
                for (int p = 0; p < 4; ++p)
                    if (EGA_planes[4 * (bit / 8) + p] & (0x80 >> (bit % 8)))
                        expected |= 1 << p;
                assert(pixels[x] == (expected & mask));
            }
        }
    }
}

static void app_softpc_machine_test_verify_text_cursor_and_resize(void)
{
    extern LONG dirty_curs_offs, dirty_curs_x, dirty_curs_y;
    void *cells;
    unsigned long columns, rows, stride, cell_bytes;

    c_setAH(0); c_setAL(3); BIOS[0x42u]();
    host_timer_event(); host_timer_event();
    outb(0x3d4, 0x0d); outb(0x3d5, 8);
    outb(0x3d4, 0x0f); outb(0x3d5, 7);
    outb(0x3d4, 0x0a); outb(0x3d5, 14);
    outb(0x3d4, 0x0b); outb(0x3d5, 15);
    assert(is_cursor_visible() && get_cur_x() == -1 && !get_cur_y());
    setVideodirty_total(20001);
    ega_text_update();
    assert(dirty_curs_offs == 28 && dirty_curs_x == -1 && !dirty_curs_y);
    outb(0x3d4, 0x0a); outb(0x3d5, 0x2e);
    setVideodirty_total(1);
    ega_text_update();
    assert(dirty_curs_offs == -1);

    outb(0x3d4, 9); outb(0x3d5, 3);
    for (int i = 0; i < 10; ++i) host_timer_event();
    assert(app_softpc_compat_standalone_text_surface(&cells, &columns, &rows, &stride, &cell_bytes));
    assert(columns == 80 && rows == 100);
}

static void app_softpc_machine_test_verify_text_plane_handoff(void)
{
        extern IU32 read_byte_ev_glue(IU32 address);
    extern void (*bios_ch2_byte_wrt_fn)(ULONG value, ULONG offset);
    extern void (*bios_ch2_word_wrt_fn)(ULONG value, ULONG offset);
    unsigned cell, plane;
    c_setAH(0); c_setAL(3);
    BIOS[0x42]();
    for (cell = 0; cell < 160; ++cell) {
        if (cell & 1u) {
            bios_ch2_word_wrt_fn(((1u + cell % 15u) << 8) | ('A' + cell % 26u), 2u * cell);
        } else {
            write_byte_ev_glue(0xb8000u + 2u * cell, (IU8)('A' + cell % 26u));
            bios_ch2_byte_wrt_fn(1u + cell % 15u, 2u * cell + 1u);
        }
    }
    /* Win31 VDD's text save/restore changes access mode, not video RAM.
       Plane byte offsets keep their low address bit; cells use even offsets. */
    outb(0x3c4, 4); outb(0x3c5, 6);
    outb(0x3ce, 5); outb(0x3cf, 0);
    outb(0x3ce, 6); outb(0x3cf, 4);
    for (plane = 0; plane < 2; ++plane) {
        outb(0x3ce, 4); outb(0x3cf, (IU8)plane);
        outb(0x3c4, 2); outb(0x3c5, (IU8)(1u << plane));
        for (cell = 0; cell < 160; ++cell) {
            unsigned expected = plane ? 1u + cell % 15u : 'A' + cell % 26u;
            assert((IU8)read_byte_ev_glue(0xa0000u + 2u * cell) == expected);
            write_byte_ev_glue(0xa0000u + 2u * cell, (IU8)(expected + 1u));
        }
    }
    outb(0x3c4, 2); outb(0x3c5, 3);
    outb(0x3ce, 4); outb(0x3cf, 0);
    outb(0x3c4, 4); outb(0x3c5, 2);
    outb(0x3ce, 5); outb(0x3cf, 0x10);
    outb(0x3ce, 6); outb(0x3cf, 0x0e);
    for (cell = 0; cell < 160; ++cell) {
        assert((IU8)read_byte_ev_glue(0xb8000u + 2u * cell) == 'B' + cell % 26u);
        assert((IU8)read_byte_ev_glue(0xb8001u + 2u * cell) == 2u + cell % 15u);
    }
}

static unsigned app_softpc_machine_test_verify_colour_resolution_matrix(app_softpc_machine *machine)
{
    const unsigned modes[] = {
        4, 5, 6, 0x0d, 0x0e, 0x10, 0x11, 0x12, 0x13,
        0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69
    };
    const unsigned widths[] = {
        640, 640, 640, 640, 640, 640, 640, 640, 640,
        752, 720, 800, 1024, 1024, 1024, 640, 640, 720, 800
    };
    const unsigned heights[] = {
        400, 400, 400, 400, 400, 350, 480, 480, 400,
        410, 540, 600, 768, 768, 768, 400, 480, 540, 600
    };
        extern void c_sas_store(IU32 addr, IU8 value);
    extern void c_sas_storew(IU32 addr, IU16 value);
    extern void c_sas_storedw(IU32 addr, IU32 value);
    extern void remove_v7ptr(void);
    unsigned pass, index, failures = 0;

    /* Original ega_set_mode explicitly maps V7's unsupported mono 07h/0Fh
       requests to mode 00h. Do not mistake their text surface for graphics. */
    for (index = 0; index < 2; ++index) {
        c_setAH(0); c_setAL(index ? 0x0f : 7);
        BIOS[0x42]();
        host_timer_event(); host_timer_event();
        assert(Currently_emulated_video_mode == 0);
        assert(!app_softpc_machine_presentation_is_graphics(machine));
    }

    /* BIOS-selected states, not invented register mixtures. Reverse order
       checks that returning from another depth/resolution restores the mode. */
    for (pass = 0; pass < 2; ++pass)
    for (index = 0; index < sizeof(modes) / sizeof(modes[0]); ++index) {
        unsigned entry = pass ? sizeof(modes) / sizeof(modes[0]) - index - 1 : index;
        unsigned mode = modes[entry], address;
        const void *bits, *info;
        lib_u32 width, height;
        unsigned char *surface, *incremental;
        lib_size size;
        c_setAH(mode >= 0x60 ? 0x6f : 0);
        c_setAL(mode >= 0x60 ? 5 : (unsigned char)mode);
        c_setBX((unsigned short)mode);
        BIOS[0x42]();
        host_timer_event(); host_timer_event();
        assert(app_softpc_machine_presentation_dib(machine, &bits, &info, &width, &height));
        if (width != widths[entry] || height != heights[entry])
            fprintf(stderr, "colour matrix mode %02x: %ux%u, expected %ux%u\n",
                mode, width, height, widths[entry], heights[entry]);
        assert(width == widths[entry] && height == heights[entry]);
        assert(!!get_256_colour_mode() == (mode == 0x13 || mode >= 0x66));
        assert((mode >= 0x66) == (paint_screen == nt_v7vga_hi_graph_std));
        assert(update_alg.calc_update != NULL);
        surface = (unsigned char *)bits;
        size = (lib_size)width * height;
        incremental = lib_allocate(size);
        assert(incremental != NULL);
        for (address = 0; address < 4u * EGA_PLANE_SIZE; ++address)
            EGA_planes[address] = (unsigned char)(address * 37u + (address >> 3));
        /* Establish the fresh surface through the original refresh request;
           the later 20001 repaint still covers the update-loop threshold. */
        host_mark_screen_refresh();
        (*update_alg.calc_update)();
        lib_memory_copy(incremental, surface, size);
        /* Real CPU writes must reach the selected incremental updater.
           Comparing it with a subsequent full repaint detects stale regions. */
        for (address = 0; address < 16; ++address)
            c_sas_store((mode <= 6 ? 0xb8100 : 0xa0100) + address, (IU8)(address ^ 0xa5));
        c_sas_storew((mode <= 6 ? 0xb8100 : 0xa0100) + 18, 0x5aa5);
        c_sas_storedw((mode <= 6 ? 0xb8100 : 0xa0100) + 22, 0xa55a5aa5);
        c_sas_storew((mode <= 6 ? 0xb8100 : 0xa0100) + 37, 0xa55a);
        c_sas_storedw((mode <= 6 ? 0xb8100 : 0xa0100) + 41, 0x5aa5a55a);
        /* Dirty dispatch must not remove the Copy writer's address decoding. */
        assert(EGA_planes[0] == 0 && EGA_planes[1] == 37 &&
            EGA_planes[2] == 74 && EGA_planes[3] == 111);
        assert(getVideodirty_total() != 0);
        (*update_alg.calc_update)();
        if (lib_memory_compare(incremental, surface, size) == 0) {
            fprintf(stderr, "colour matrix mode %02x: incremental unchanged\n", mode);
            ++failures;
        }
        lib_memory_copy(incremental, surface, size);
        setVideodirty_total(20001);
        (*update_alg.calc_update)();
        if (lib_memory_compare(incremental, surface, size) != 0) {
            fprintf(stderr, "colour matrix mode %02x: incremental/full mismatch\n", mode);
            ++failures;
            lib_memory_copy(incremental, surface, size);
        }

        if (mode >= 0x60) {
            unsigned position, previous = 0;
            unsigned coordinate_scale = mode >= 0x66 ? 2 : 1;
            outb(0x3c4, 6); outb(0x3c5, 0xea);
            extensions_controller.interface_control.as_bfld.pointer_bank_select = 0;
            extensions_controller.pointer_pattern = 0;
            lib_memory_set(EGA_planes + 0x30000, 0xff, 128);
            lib_memory_set(EGA_planes + 0x30080, 0, 128);
            EGA_planes[0x30000] = 0x7f;
            EGA_planes[0x30080] = 0x80;
            extensions_controller.cursor_attrs.as_bfld.pointer_enable = 1;
            for (position = 0; position < 3; ++position) {
                unsigned x = position == 2 ? width - 16 : 16 + 8 * position;
                unsigned y = position == 2 ? height - 16 : 6 + position;
                unsigned encoded_x = x * coordinate_scale;
                outb(0x3c4, 0x9c); outb(0x3c5, (half_word)(encoded_x >> 8));
                outb(0x3c4, 0x9d); outb(0x3c5, (half_word)encoded_x);
                outb(0x3c4, 0x9e); outb(0x3c5, (half_word)(y >> 8));
                outb(0x3c4, 0x9f); outb(0x3c5, (half_word)y);
                assert(surface[y * width + x] == 0xff);
                if (position)
                    assert(surface[previous] == incremental[previous]);
                previous = y * width + x;
            }
            remove_v7ptr();
            extensions_controller.cursor_attrs.as_bfld.pointer_enable = 0;
            assert(lib_memory_compare(incremental, surface, size) == 0);
        }
        lib_release(incremental);
    }
    return failures;
}

static void app_softpc_machine_test_verify_vga_pitch(void)
{
    extern void c_sas_store(IU32 address, IU8 value);
    extern boolean choose_vga_display_mode(void);

    c_setAH(0); c_setAL(0x13); BIOS[0x42]();
    host_timer_event(); host_timer_event();
    outb(0x3d4, 0x13); outb(0x3d5, 41); /* 320 visible bytes, 328 per row */
    outb(0x3d4, 0x0c); outb(0x3d5, 0xd6);
    choose_vga_display_mode();
    host_timer_event(); host_timer_event();
    for (int full = 0; full < 2; ++full) {
        const unsigned char *pixels = sc.ConsoleBufInfo.lpBitMap;
        c_sas_store(0xad608, 0x31 + full);
        c_sas_store(0xad608 + 328, 0x41 + full);
        c_sas_store(0xa0000, 0x51 + full); /* 0xd600 + 32 * 328 + 256 wraps */
        if (full) setVideodirty_total(20001);
        (*update_alg.calc_update)();
        assert(pixels[16] == 0x31 + full && pixels[2 * 640 + 16] == 0x41 + full);
        assert(pixels[64 * 640 + 512] == 0x51 + full);
    }
}

static void app_softpc_machine_test_verify_vga_first_line_split(void)
{
    extern boolean choose_vga_display_mode(void);
    half_word value;

    c_setAH(0); c_setAL(0x13); BIOS[0x42u]();
    host_timer_event(); host_timer_event();
    outb(0x3d4, 0x11); inb(0x3d5, &value); outb(0x3d5, value & 0x7f);
    outb(0x3d4, 7); inb(0x3d5, &value); outb(0x3d5, value & 0xef);
    outb(0x3d4, 9); inb(0x3d5, &value); outb(0x3d5, value & 0xbf);
    outb(0x3d4, 0x18); outb(0x3d5, 0);
    choose_vga_display_mode();
    assert(paint_screen == nt_vga_graph_std && get_screen_split() == 1);
    EGA_planes[0] = 0x73;
    setVideodirty_total(20001);
    (*update_alg.calc_update)();
    assert(((unsigned char *)sc.ConsoleBufInfo.lpBitMap)[0] == 0x73);
}

static void app_softpc_machine_test_verify_display_stride(void)
{
    extern boolean choose_vga_display_mode(void);
    unsigned colour, chained, chain4, edge;
    /* CPU odd/even does not double planar 256-color scanout. */
    c_setAH(0); c_setAL(0x13); BIOS[0x42]();
    outb(0x3c4, 6); outb(0x3c5, 0xea);
    outb(0x3c4, 0xfc); outb(0x3c5, 0);
    outb(0x3c4, 0xf6); outb(0x3c5, 0);
    outb(0x3c4, 4); outb(0x3c5, 2);
    outb(0x3ce, 5); outb(0x3cf, 0x50);
    outb(0x3d4, 0x13); outb(0x3d5, 40);
    assert(EGA_CPU.chain == CHAIN2 && get_256_colour_mode() && !get_chain4_mode());
    for (edge = 0; edge < 2; ++edge) {
        unsigned origin = 65536 - 80 * 200 + edge;
        outb(0x3d4, 0x0c); outb(0x3d5, (half_word)(origin >> 8));
        outb(0x3d4, 0x0d); outb(0x3d5, (half_word)origin);
        choose_vga_display_mode();
        assert(app_softpc_compat_platform_presentation_is_graphics());
        assert(paint_screen == nt_vga_med_graph_std);
        unsigned char *surface = sc.ConsoleBufInfo.lpBitMap;
        EGA_planes[origin * 4] = 0x4d;
        EGA_planes[(origin + 80) * 4] = 0x3c;
        EGA_planes[((origin + 15999) & 0xffff) * 4 + 3] = 0x7b;
        (*update_alg.calc_update)();
        assert(sc.PC_W_Height == 400 && sc.PC_W_Width == 640);
        assert(surface[400 * 640 - 1] == 0x7b);
        assert(EGA_CPU.chain == CHAIN2);
        assert(surface[0] == 0x4d && surface[2 * sc.PC_W_Width] == 0x3c);
        assert(get_offset_per_line() == 80);
        assert(get_screen_length() == 80 * 200);
        assert(!!get_screen_can_wrap() == edge);
    }
    outb(0x3ce, 5); outb(0x3cf, 0x10);
    choose_vga_display_mode();
    assert(get_memory_chained() && get_offset_per_line() == 160);
    /* Exercise the original mode selector, not a painter with a manually
       corrected stride. The same derived units govern length and wrap. */
    set_actual_offset_per_line(80);
    set_seq_chain_mode(FALSE);
    set_seq_chain4_mode(FALSE);
    for (colour = 0; colour < 2; ++colour)
    for (chained = 0; chained < 2; ++chained)
    for (chain4 = 0; chain4 < 2; ++chain4)
    for (edge = 0; edge < 2; ++edge) {
        unsigned scale = chain4 ? 4 : chained && !colour ? 2 : 1;
        set_screen_height(399);
        set_char_height(1);
        set_256_colour_mode(colour);
        EGA_CPU.chain = chain4 ? CHAIN4 : chained ? CHAIN2 : UNCHAINED;
        set_chain4_mode(chain4);
        set_screen_start(EGA_PLANE_DISP_SIZE - 80 * 400 + edge);
        choose_vga_display_mode();
        assert(get_offset_per_line() == 80 * scale);
        assert(get_screen_length() == 80 * scale * 400);
        assert(!!get_screen_can_wrap() == edge);
    }
}

static void app_softpc_machine_test_verify_preserved_v7_modes(void)
{
        extern IU8 c_sas_hw_at(IU32 addr);
    extern void c_sas_store(IU32 addr, IU8 val);
    unsigned mode;
    for (mode = 0x40; mode <= 0x69; ++mode) {
        if (mode == 0x46)
            mode = 0x60;
        c_setAH(0x6f); c_setAL(5); c_setBX((unsigned short)mode);
        BIOS[0x42]();
        assert(Currently_emulated_video_mode == mode);
        EGA_planes[0] = 0x5a;
        c_setAH(0x6f); c_setAL(5); c_setBX((unsigned short)(mode | 0x80));
        BIOS[0x42]();
        assert(Currently_emulated_video_mode == mode);
        if (mode >= 0x60)
            assert(EGA_planes[0] == 0x5a);
        /* Query the mode through the BIOS, not just its cached variable. */
        c_setAH(0x6f); c_setAL(4);
        BIOS[0x42]();
        assert((c_getAX() & 0xff) == mode);
        if (mode >= 0x60) {
            c_setAH(0x6f); c_setAL(5); c_setBX((unsigned short)mode);
            BIOS[0x42]();
            assert(EGA_planes[0] != 0x5a);
        }
    }
    /* A different preserved mode must actually activate, not silently retain
       the previous valid mode. This is the driver initialization failure. */
    c_setAH(0x6f); c_setAL(5); c_setBX(0xe7);
    BIOS[0x42]();
    assert(Currently_emulated_video_mode == 0x67);
    /* The requested packed mode must establish independent CPU banks too. */
    outb(0x3c4, 6); outb(0x3c5, 0xea);
    outb(0x3c4, 0xf9); outb(0x3c5, 0);
    c_sas_store(0xa0000, 0x5a);
    outb(0x3c4, 0xf9); outb(0x3c5, 1);
    c_sas_store(0xa0000, 0xa5);
    assert(c_sas_hw_at(0xa0000) == 0xa5);
    outb(0x3c4, 0xf9); outb(0x3c5, 0);
    assert(c_sas_hw_at(0xa0000) == 0x5a);
    c_setAH(0x6f); c_setAL(5); c_setBX(0xff);
    BIOS[0x42]();
    assert(Currently_emulated_video_mode == 0x67);
}

static void app_softpc_machine_test_verify_snapshot_video_writes(app_softpc_machine *machine)
{
    extern void vga_gc_outw(io_addr port, word value);
    extern void vga_seq_map_mask(io_addr port, half_word value);
        softpc_device_video_controller_state saved;
    unsigned char expected[4];
    unsigned mode, mask, plane;

    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    c_setAH(0x6f); c_setAL(5); c_setBX(0x60);
    BIOS[0x42]();
    outb(0x3c4, 6); outb(0x3c5, 0xea);
    for (mode = 0; mode < 4; ++mode) {
        for (mask = 0; mask < 2; ++mask) {
            vga_seq_map_mask(0x3c5, mask ? 5 : 15);
            vga_gc_outw(0x3ce, 0x0000);
            vga_gc_outw(0x3ce, 0x0001);
            vga_gc_outw(0x3ce, 0x0003);
            vga_gc_outw(0x3ce, (word)((mode << 8) | 4));
            vga_gc_outw(0x3ce, (word)((mode << 8) | 5));
            vga_gc_outw(0x3ce, (word)(((mask ? 0x55 : 0xff) << 8) | 8));
            setVideolatches(0x12345678);
            softpc_device_snapshot_capture_video_controller(&saved);
            assert(saved.plane_enable == (mask ? 5 : 15));
            assert(saved.graphics[4] == mode);
            lib_memory_set(EGA_planes, 0, sizeof(expected));
            write_byte_ev_glue(0xa0000, 0xa5);
            lib_memory_copy(expected, EGA_planes, sizeof(expected));
            if (mode == 0 && mask == 0)
                for (plane = 0; plane < sizeof(expected); ++plane)
                    assert(expected[plane] == 0xa5);

            /* A different live write state must not survive register replay,
               including saved zero-valued registers and an all-ones mask. */
            vga_gc_outw(0x3ce, 0x0f00);
            vga_gc_outw(0x3ce, 0x0f01);
            vga_gc_outw(0x3ce, 0x1803);
            vga_gc_outw(0x3ce, 0x0305);
            vga_gc_outw(0x3ce, 0x3308);
            assert(softpc_device_snapshot_restore_video_controller(&saved));
            assert(EGA_CPU.set_reset == (saved.graphics[0] & 15));
            assert(EGA_CPU.sr_enable == (saved.graphics[1] & 15));
            assert(write_state.func == ((saved.graphics[3] >> 3) & 3));
            assert(getVideoread_mapped_plane() == mode);
            assert(sequencer.extensions_control.as.abyte ==
                saved.sequencer_extension_control);
            lib_memory_set(EGA_planes, 0, sizeof(expected));
            write_byte_ev_glue(0xa0000, 0xa5);
            for (plane = 0; plane < sizeof(expected); ++plane)
                assert(EGA_planes[plane] == expected[plane]);
            /* V7 pointer writes must still reach V7, not alias index 4 and
               switch the VGA memory layout when the pointer moves. */
            outb(0x3c4, 0x9c); outb(0x3c5, 3);
            assert(sequencer.memory_mode.as.abyte == saved.memory_mode);
            assert(extensions_controller.ptr_horiz_posn_hi.as.abyte == 3);
        }
    }
}

static void app_softpc_machine_test_verify_default_dac_width(void)
{
    c_setAH(0); c_setAL(3); BIOS[0x42u]();
    for (int table = 0; table < 3; ++table) {
        for (unsigned enabled = 0; enabled < 2; ++enabled) {
            const half_word index = enabled ? 0xc1u : 5u;
            outb(0x3c4, 6); outb(0x3c5, 0xea);
            outb(0x3c4, 0xc1); outb(0x3c5, 0xa5);
            outb(0x3c4, 6); outb(0x3c5, enabled ? 0xea : 0xae);
            outb(0x3c4, index);
            if (table == 1) {
                c_setAH(0x6f); c_setAL(5); c_setBX(0x63);
            } else {
                c_setAH(0); c_setAL(table == 0 ? 3 : 0x13);
            }
            BIOS[0x42u]();
            assert(sequencer.address.as.abyte == 6);
            assert(!sequencer.extensions_control.as_bfld.extension_enable);
            assert(DAC_data_bits == 6 && DAC_data_mask == 0x3f);
            assert(extensions_controller.dac_control.as.abyte == 0xa4);
            assert(DAC[7].red == 0x2a && DAC[7].green == 0x2a && DAC[7].blue == 0x2a);
            outb(0x3c8, 7); outb(0x3c9, 0xff);
            assert(DAC[7].red == 0x3f); /* Six-bit writes are masked too. */
            outb(0x3c4, 6); outb(0x3c5, 0xea);
            outb(0x3c4, 0xc1); outb(0x3c5, 0xa5);
            outb(0x3c8, 7); outb(0x3c9, 0x81);
            assert(DAC_data_bits == 8 && DAC_data_mask == 0xff);
            assert(DAC[7].red == 0x81); /* Explicit eight-bit reentry survives. */
        }
    }
    /* Return from the explicit eight-bit palette to DOS text mode. */
    c_setAH(0); c_setAL(3); BIOS[0x42u]();
    assert(DAC_data_bits == 6 && DAC[7].red == 0x2a);
}

static void app_softpc_machine_test_verify_bios_dac_block_and_state(void)
{
    extern IU8 c_sas_hw_at(IU32 addr);
    extern void c_sas_store(IU32 addr, IU8 value);
    const IU32 input = 0x6000u, output = 0x6400u, saved = 0x6800u;
    unsigned char expected[768];

    c_setAH(0);
    c_setAL(0x13);
    BIOS[0x42u]();
    (void)c_setES(0);
    for (unsigned i = 0; i < sizeof(expected); ++i) {
        expected[i] = (unsigned char)((i * 17u + i / 3u + 7u) & 63u);
        c_sas_store(input + i, expected[i]);
    }
    c_setAH(0x10);
    c_setAL(0x12);
    c_setBX(0);
    c_setCX(256);
    c_setDX((IU16)input);
    BIOS[0x42u]();

    /* Full DAC save needs a counter wider than the byte-sized entry index.
       The BIOS state layout has a 32-byte header and three DAC metadata bytes. */
    c_sas_store(saved - 1, 0xa5);
    c_sas_store(saved + 35u + sizeof(expected), 0x5a);
    c_setAH(0x1c);
    c_setAL(1);
    c_setCX(4);
    c_setBX((IU16)saved);
    BIOS[0x42u]();
    assert(c_sas_hw_at(saved - 1) == 0xa5);
    assert(c_sas_hw_at(saved + 35u + sizeof(expected)) == 0x5a);
    for (unsigned i = 0; i < sizeof(expected); ++i)
        assert(c_sas_hw_at(saved + 35u + i) == expected[i]);

    for (unsigned pass = 0; pass < 3; ++pass) {
        if (pass == 1) {
            for (unsigned i = 0; i < sizeof(expected); ++i)
                c_sas_store(input + i, (IU8)(expected[i] ^ 63u));
            c_setAH(0x10);
            c_setAL(0x12);
            c_setBX(0);
            c_setCX(256);
            c_setDX((IU16)input);
            BIOS[0x42u]();
        } else if (pass == 2) {
            c_setAH(0x1c);
            c_setAL(2);
            c_setCX(4);
            c_setBX((IU16)saved);
            BIOS[0x42u]();
        }
        c_sas_store(output - 1, 0xa5);
        c_sas_store(output + sizeof(expected), 0x5a);
        c_setAH(0x10);
        c_setAL(0x17);
        c_setBX(0);
        c_setCX(256);
        c_setDX((IU16)output);
        BIOS[0x42u]();
        assert(c_sas_hw_at(output - 1) == 0xa5);
        assert(c_sas_hw_at(output + sizeof(expected)) == 0x5a);
        for (unsigned i = 0; i < sizeof(expected); ++i)
            assert(c_sas_hw_at(output + i) ==
                (pass == 1 ? (expected[i] ^ 63u) : expected[i]));
    }
}

/* Exercise the actual BIOS/SAS virtual-I/O boundary; replace only the nested
   guest instruction executor, not recalc_text or its register accessors. */
extern void recalc_text(int height);
extern IU8 c_sas_hw_at(IU32 addr);
extern IU16 c_sas_w_at(IU32 addr);
extern void c_sas_store(IU32 addr, IU8 value);
extern void c_sas_storew(IU32 addr, IU16 value);
extern void c_setVM(ISM32 value);
extern void c_setCPL(ISM32 value);
extern void __real_host_simulate(void);
static IU8 app_softpc_machine_test_virtual_crtc[256], app_softpc_machine_test_virtual_index, app_softpc_machine_test_initial_index;
static unsigned app_softpc_machine_test_virtual_height_reads;
static IU16 app_softpc_machine_test_virtual_port;
static int app_softpc_machine_test_virtual_height_check;
void __wrap_host_simulate(void)
{
    if (!app_softpc_machine_test_virtual_port) {
        __real_host_simulate();
        return;
    }
    IU16 port = (IU16)c_getEDX();
    IU8 value = (IU8)c_getEAX();
    assert(port == 0x3d4 || port == 0x3d5 ||
        port == app_softpc_machine_test_virtual_port || port == app_softpc_machine_test_virtual_port + 1);
    if (c_getEIP() == 0x3020) {
        if ((port & 1u) && (app_softpc_machine_test_virtual_index == 7 || app_softpc_machine_test_virtual_index == 0x12 || app_softpc_machine_test_virtual_index == 0x17)) {
            if (app_softpc_machine_test_virtual_height_check && app_softpc_machine_test_virtual_height_reads < 3)
                assert(port == app_softpc_machine_test_virtual_port + 1);
            ++app_softpc_machine_test_virtual_height_reads;
        }
        c_setEAX(!(port & 1u) ? app_softpc_machine_test_virtual_index : app_softpc_machine_test_virtual_crtc[app_softpc_machine_test_virtual_index]);
    } else {
        assert(c_getEIP() == 0x3050);
        if (!(port & 1u)) {
            if (value == 9 && app_softpc_machine_test_virtual_height_reads != 0)
                assert(app_softpc_machine_test_virtual_index == app_softpc_machine_test_initial_index); /* Read preserves index. */
            app_softpc_machine_test_virtual_index = value;
        } else app_softpc_machine_test_virtual_crtc[app_softpc_machine_test_virtual_index] = value;
    }
}
static void app_softpc_machine_test_verify_virtual_text_height(void)
{
    static const unsigned heights[] = { 8, 14, 16 };
    static const unsigned extents[] = { 399, 599 };
    unsigned mode, scale, extent, font, monochrome;
    IU32 flags = c_getEFLAGS(), cr0 = c_getCR0();
    c_setCR0((cr0 | 1u) & ~0x80000000u);
    for (mode = 0; mode < 3; ++mode)
    for (monochrome = 0; monochrome < 2; ++monochrome)
    for (scale = 0; scale < 2; ++scale)
    for (extent = 0; extent < 2; ++extent)
    for (font = 0; font < 3; ++font) {
        unsigned scan_lines, rows;
        c_setVM(0); c_setCPL(0);
        video_adapter = mode == 2 ? EGA : VGA;
        set_screen_height(479);
        set_pc_pix_height(1);
        EGA_GRAPH.multiply_vert_by_two = mode == 1 ? !scale : scale;
        /* Mode 7 avoids EGA's separate 200-line low-resolution rule. */
        c_sas_store(0x449, 7); c_sas_storew(0x44a, 80);
        app_softpc_machine_test_virtual_port = monochrome ? 0x3b4 : 0x3d4;
        c_sas_storew(0x463, app_softpc_machine_test_virtual_port);
        app_softpc_machine_test_virtual_index = app_softpc_machine_test_initial_index = 0x18;
        lib_memory_set(app_softpc_machine_test_virtual_crtc, 0, sizeof(app_softpc_machine_test_virtual_crtc));
        app_softpc_machine_test_virtual_crtc[0x12] = (IU8)extents[extent];
        app_softpc_machine_test_virtual_crtc[0x17] = (IU8)(scale << 2);
        app_softpc_machine_test_virtual_crtc[7] = (IU8)(((extents[extent] & 0x100) >> 7) |
            ((extents[extent] & 0x200) >> 3));
        app_softpc_machine_test_virtual_height_reads = 0;
        app_softpc_machine_test_virtual_height_check = mode == 1;
        c_setVM(mode != 0); c_setCPL(mode != 0 ? 3 : 0);
        recalc_text((int)heights[font]);
        scan_lines = mode == 1 ? ((extents[extent] + 1) << scale) + 1 :
            mode == 0 ? (480u << scale) + 1 : 481;
        rows = scan_lines / heights[font];
        assert(c_sas_hw_at(0x484) == rows - 1);
        assert(c_sas_hw_at(0x485) == heights[font]);
        assert(c_sas_w_at(0x44c) == rows * 160);
        if (mode == 1) assert(app_softpc_machine_test_virtual_height_reads >= 3);
    }
    c_setVM(0); c_setCPL(0); c_setEFLAGS(flags); c_setCR0(cr0);
    app_softpc_machine_test_virtual_port = 0;
    video_adapter = VGA;
}

static unsigned app_softpc_machine_test_text_geometry_paints;

static void app_softpc_machine_test_text_geometry_paint(int offset, int x, int y, int width, int height)
{
    (void)offset;
    (void)x;
    (void)y;
    assert(height == 1);
    /* Cursor erasure is a separate, single-cell paint. */
    if (width != 2) ++app_softpc_machine_test_text_geometry_paints;
}

static void app_softpc_machine_test_verify_chain2_text_shadow(void)
{
    void (*updates[])(void) = { ega_text_update, ega_split_text_update,
        ega_wrap_text_update, ega_wrap_split_text_update, ega_wrap_split_text_update };
    void (*saved_paint)() = paint_screen;
    unsigned char *saved = get_screen_ptr(0);
    int split = EGA_GRAPH.screen_split.as_word, visible = is_cursor_visible();
    assert(get_screen_start() == 0 && get_offset_per_line() == 160);
    set_screen_split((10 * get_char_height() >> EGA_GRAPH.multiply_vert_by_two) - 1);
    paint_screen = (void (*)())app_softpc_machine_test_text_geometry_paint;
    for (unsigned pair = 0; pair <= 2; pair += 2)
    for (unsigned mode = 0; mode < 5; ++mode) {
        unsigned page = mode == 4 ? 65536 - 160 : 2048;
        set_screen_start(page);
        set_cursor_visible(mode == 0);
        unsigned char *planes = EGA_planes + pair;
        set_screen_ptr(planes);
        lib_memory_set(video_copy, 0, 0x20000);
        for (unsigned i = 0; i < 65536; ++i) {
            planes[i * 8] = (unsigned char)(i + 1);
            planes[i * 8 + 1] = (unsigned char)((i >> 8) ^ 7);
        }
        setVideodirty_total(1501);
        updates[mode]();
        for (unsigned i = 0; i < 2000; ++i) {
            unsigned cell = mode == 4 ? (page + i) % 65536 :
                (mode & 1) && i >= 800 ? i - 800 : page + i;
            assert(video_copy[cell * 2] == planes[cell * 8]);
            assert(video_copy[cell * 2 + 1] == planes[cell * 8 + 1]);
        }
        unsigned first = page + 81, last = page + 158;
        planes[first * 8] ^= 1;
        planes[last * 8 + 1] ^= 2;
        if (mode == 4) {
            app_softpc_machine_test_text_geometry_paints = 0;
            setVideodirty_total(1);
            ega_wrap_text_update();
            assert(app_softpc_machine_test_text_geometry_paints == 1);
            assert(video_copy[first * 2] == planes[first * 8]);
            planes[first * 8] ^= 4;
        }
        setVideodirty_total(1);
        updates[mode]();
        assert(video_copy[first * 2] == planes[first * 8]);
        assert(video_copy[last * 2 + 1] == planes[last * 8 + 1]);
        app_softpc_machine_test_text_geometry_paints = 0;
        setVideodirty_total(1);
        updates[mode]();
        assert(!app_softpc_machine_test_text_geometry_paints);
    }
    paint_screen = saved_paint;
    set_cursor_visible(visible);
    set_screen_split(split);
    set_screen_start(0);
    set_screen_ptr(saved);
}

static unsigned app_softpc_machine_test_cga_paints;

static void app_softpc_machine_test_cga_shadow_paint(int offset, int x, int y, int width, int height)
{
    assert(height == 1);
    if (getVideodirty_total() == 1) {
        assert(offset == (int)(app_softpc_machine_test_cga_paints * 8192 + 3 * 80 + 4) * 2);
        assert(y == 12 + (int)app_softpc_machine_test_cga_paints * 2 && x == 32 && width == 70);
    }
    ++app_softpc_machine_test_cga_paints;
}

static void app_softpc_machine_test_verify_chain2_cga_shadow(void)
{
    void (*saved_paint)() = paint_screen;
    c_setAH(0); c_setAL(4);
    BIOS[0x42]();
    host_timer_event(); host_timer_event();
    assert(get_screen_scale() == 2 && paint_screen == nt_cga_colour_med_graph_std);
    unsigned char *planes = get_screen_ptr(0);
    paint_screen = (void (*)())app_softpc_machine_test_cga_shadow_paint;
    for (unsigned i = 0; i < 8192; ++i) {
        planes[8 * i] = (unsigned char)i;
        planes[8 * i + 1] = (unsigned char)(i >> 8);
    }
    for (unsigned pass = 0; pass < 3; ++pass) {
        if (pass == 1) {
            for (unsigned bank = 0; bank < 2; ++bank) {
                unsigned base = bank * 8192 + 3 * 80;
                planes[(base + 4) * 4] ^= 1;
                planes[(base + 72) * 4 + 1] ^= 2;
            }
        }
        app_softpc_machine_test_cga_paints = 0;
        setVideodirty_low(3 * 80); setVideodirty_high(4 * 80 + 79);
        setVideodirty_total(pass ? 1 : 5001);
        cga_med_graph_update();
        assert(app_softpc_machine_test_cga_paints == (pass == 0 ? 200 : pass == 1 ? 2 : 0));
        for (unsigned i = 0; i < 8192; ++i) {
            assert(video_copy[2 * i] == planes[8 * i]);
            assert(video_copy[2 * i + 1] == planes[8 * i + 1]);
        }
    }
    paint_screen = saved_paint;
}

static void app_softpc_machine_test_verify_text_geometry_capacity(app_softpc_machine *machine)
{
    const unsigned rows[] = {25, 400, 768, 769, 400, 400, 512, 256, 25};

    for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); ++i) {
        half_word protect, overflow;
        unsigned extent = rows[i] - 1;
        assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
        c_setAH(0); c_setAL(3);
        BIOS[0x42]();
        outb(0x3d4, 0x11); inb(0x3d5, &protect);
        outb(0x3d5, protect & 0x7f);
        if (i == 0) {
            outb(0x3d4, 1); outb(0x3d5, 160);
            outb(0x3d4, 0x13); outb(0x3d5, 81);
        } else {
            outb(0x3d4, 9); outb(0x3d5, 0);
            outb(0x3d4, 7); inb(0x3d5, &overflow);
            outb(0x3d5, (overflow & ~0x42) |
                ((extent & 0x100) >> 7) | ((extent & 0x200) >> 3));
            outb(0x3d4, 0x12); outb(0x3d5, extent & 255);
        }
        if (i >= 4) {
            outb(0x3c4, 6); outb(0x3c5, 0xea);
            outb(0x3c4, 0xf6); outb(0x3c5, 0x40);
            if (i == 4) {
                outb(0x3d4, 0x13); outb(0x3d5, 127);
            } else if (i == 5) {
                outb(0x3d4, 0x0c); outb(0x3d5, 0x9c);
                outb(0x3d4, 0x0d); outb(0x3d5, 0x40);
            } else if (i == 7) {
                outb(0x3d4, 0x13); outb(0x3d5, 128);
                outb(0x3d4, 0x0d); outb(0x3d5, 1);
            } else if (i == 8) {
                outb(0x3d4, 0x13); outb(0x3d5, 0);
            } else {
                outb(0x3d4, 1); outb(0x3d5, 159);
                outb(0x3d4, 0x13); outb(0x3d5, 64);
            }
        }
        host_timer_event(); host_timer_event();
        assert(get_chars_per_line() == (i == 0 ? 161 : i == 6 ? 160 : 80));
        if (i == 8) assert(!get_offset_per_line());
        else assert(get_screen_length() / get_offset_per_line() == (int)rows[i]);
        assert(get_display_disabled() == 0);
        assert(get_screen_start() == (i == 5 ? 40000 : i == 7 ? 1 : 0));
        void (*saved_paint)() = paint_screen;
        paint_screen = (void (*)())app_softpc_machine_test_text_geometry_paint;
        app_softpc_machine_test_text_geometry_paints = 0;
        lib_memory_set(video_copy, 0, 0x20000);
        lib_memory_set(EGA_planes, 0x41, 4 * EGA_PLANE_SIZE);
        setVideodirty_total(1);
        ega_text_update();
        assert(app_softpc_machine_test_text_geometry_paints == (i < 3 ? rows[i] : 0));
        paint_screen = saved_paint;
    }
    outb(0x3c4, 6); outb(0x3c5, 0xea);
    outb(0x3c4, 0xf6); outb(0x3c5, 0);
    c_setAH(0); c_setAL(3);
    BIOS[0x42]();
    host_timer_event(); host_timer_event();
}

static void app_softpc_machine_test_prepare_paint(app_softpc_machine *machine)
{
    lib_i32 left, top, right, bottom;
    while (app_softpc_machine_presentation_take_dirty(machine, &left, &top,
        &right, &bottom)) {
    }
    host_flush_screen();
    app_softpc_compat_standalone_dib_invalidate_all();
    assert(app_softpc_machine_presentation_take_dirty(machine, &left, &top,
        &right, &bottom));
}

static void app_softpc_machine_test_verify_packed_pair(app_softpc_machine *machine, const void *bits,
    unsigned char first, unsigned char second)
{
    lib_i32 left;
    lib_i32 top;
    lib_i32 right;
    lib_i32 bottom;
    unsigned char *surface = (unsigned char *)bits;

    app_softpc_machine_test_prepare_paint(machine);
    EGA_planes[0] = first;
    EGA_planes[1] = second;
    nt_v7vga_hi_graph_std(0, 0, 0, 2, 1);
    assert(surface[0] == first);
    assert(surface[1] == second);
    assert(app_softpc_machine_presentation_take_dirty(machine, &left, &top,
        &right, &bottom));
    assert(left == 0 && top == 0 && right == 1 && bottom == 0);
}

static void app_softpc_machine_test_verify_loaded_fonts(app_softpc_machine *machine)
{
    /* The standalone front end gets its glyphs from the original loaded
       EGA/VGA font plane, never a host-installed TrueType font. */
    {
        unsigned char font[256u * FONT_MAX_HEIGHT];
        unsigned char secondary_font[256u * FONT_MAX_HEIGHT];
        lib_u32 font_height = 0;
        lib_u32 attribute_font_select = 0;
        unsigned int row;
        unsigned int populated = 0;
        assert(app_softpc_machine_presentation_fonts(machine, font,
            secondary_font, &font_height, &attribute_font_select));
        assert(font_height == 16u);
        for (row = 0u; row < font_height; ++row)
            populated |= font[(unsigned int)'A' * FONT_MAX_HEIGHT + row];
        assert(populated != 0u);
        /* Exercise the actual producer, including bank offsets and padding.
           Restore every touched guest byte/register before subsequent cases. */
        {
            const unsigned heights[] = {0u, 8u, 14u, 16u, 24u, 32u, 33u};
            unsigned saved_primary = get_prim_font_index();
            unsigned saved_secondary = get_sec_font_index();
            unsigned char saved[2][FONT_MAX_HEIGHT];
            unsigned char *planes[2] = {
                EGA_planes + FONT_BASE_ADDR + (255u * FONT_MAX_HEIGHT << 2),
                EGA_planes + FONT_BASE_ADDR + (0x4000u << 2) + (255u * FONT_MAX_HEIGHT << 2)
            };
            _Static_assert(FONT_MAX_HEIGHT == KVM_TYPES_WINDOW_FONT_HEIGHT,
                "Original and copied glyph slots must agree");
            set_prim_font_index(0u);
            set_sec_font_index(1u);
            for (unsigned bank = 0; bank < 2u; ++bank)
                for (row = 0; row < FONT_MAX_HEIGHT; ++row) {
                    saved[bank][row] = planes[bank][row << 2];
                    planes[bank][row << 2] = (unsigned char)(1u + row + bank * 32u);
                }
            for (unsigned h = 0; h < sizeof(heights)/sizeof(heights[0]); ++h) {
                unsigned active = heights[h] ? heights[h] : 16u;
                set_char_height(heights[h]);
                assert(app_softpc_machine_presentation_fonts(machine, font,
                    secondary_font, &font_height, &attribute_font_select));
                assert(font_height == heights[h]);
                for (row = 0; row < FONT_MAX_HEIGHT; ++row) {
                    unsigned visible = active <= FONT_MAX_HEIGHT && row < active;
                    assert(font[255u * FONT_MAX_HEIGHT + row] == (visible ? 1u + row : 0u));
                    assert(secondary_font[255u * FONT_MAX_HEIGHT + row] == (visible ? 33u + row : 0u));
                }
                set_sec_font_index(0u);
                lib_memory_set(secondary_font, 0xcc, sizeof(secondary_font));
                assert(app_softpc_machine_presentation_fonts(machine, font,
                    secondary_font, &font_height, &attribute_font_select));
                assert(lib_memory_compare(font, secondary_font, sizeof(font)) == 0);
                set_sec_font_index(1u);
            }
            for (unsigned bank = 0; bank < 2u; ++bank)
                for (row = 0; row < FONT_MAX_HEIGHT; ++row)
                    planes[bank][row << 2] = saved[bank][row];
            set_char_height(16u);
            set_prim_font_index(saved_primary);
            set_sec_font_index(saved_secondary);
        }
    }
}

static void app_softpc_machine_test_verify_graphics_blink(app_softpc_machine *machine)
{
    extern half_word bg_col_mask;
    softpc_device_video_controller_state saved;
    const void *bits, *info;
    lib_u32 width, height;
    half_word status;

    for (unsigned blink = 0; blink < 2; ++blink) {
        c_setAH(0); c_setAL(3); BIOS[0x42]();
        c_setAH(0x10); c_setAL(3); c_setBX(blink); BIOS[0x42]();
        assert(bg_col_mask == (blink ? 0x70 : 0xf0));
        c_setAH(0); c_setAL(0x13); BIOS[0x42]();
        assert(get_256_colour_mode());
        c_setAH(0); c_setAL(0x12); BIOS[0x42]();
        host_timer_event(); host_timer_event();
        assert(!get_256_colour_mode());
        assert(app_softpc_machine_presentation_dib(machine, &bits, &info, &width, &height));
        const app_softpc_machine_test_dib_info *dib = info;
        unsigned mode = (attribute_controller.mode_control.as.abyte & ~8u) | (blink << 3);
        inb(0x3da, &status);
        outb(0x3c0, 0x30); outb(0x3c0, mode);
        assert(get_intensity() == blink);
        assert(bg_col_mask == (blink ? 0x70 : 0xf0));
        softpc_device_snapshot_capture_video_controller(&saved);
        outb(0x3c0, 0x30); outb(0x3c0, mode ^ 8);
        assert(softpc_device_snapshot_restore_video_controller(&saved));
        assert(attribute_controller.mode_control.as.abyte == mode);
        /* BIOS 1003h takes bit zero for AC10 but tests all of BL for text. */
        if (!blink) {
            c_setAH(0x10); c_setAL(3); c_setBX(2); BIOS[0x42]();
            assert(bg_col_mask == 0x70);
            assert(!(attribute_controller.mode_control.as.abyte & 8));
            set_the_vlt();
            assert(dib->colours[0].red == 0);
        }
        for (unsigned mask = 0x70; mask <= 0xf0; mask += 0x80) {
            bg_col_mask = mask;
            set_the_vlt();
            unsigned grey = blink ? 84 : 0;
            assert(dib->colours[0].red == grey && dib->colours[0].green == grey &&
                dib->colours[0].blue == grey);
            assert(dib->colours[8].red == 84 && dib->colours[8].green == 84 &&
                dib->colours[8].blue == 84);
        }
        bg_col_mask = blink ? 0x70 : 0xf0;
    }
}

int main(void)
{
    const char *path = "softpc-original-dib-smoke.img";
    app_softpc_machine_options options = { path, NULL };
    app_softpc_machine *machine = NULL;
    const void *bits = NULL;
    const void *info = NULL;
    lib_u32 width = 0;
    lib_u32 height = 0;

    app_softpc_test_write_floppy(path, (unsigned char[512]){0});
    assert(app_softpc_machine_create(&options, &machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);

    /* ModeType becomes authoritative only after the original controller has
       selected its first display mode.  Do not impose the retired standalone
       dispatcher's reset-time TEXT default here. */
    assert(app_softpc_machine_presentation_dib(machine, &bits, &info, &width,
        &height));
    assert(bits != NULL && info != NULL);
    assert(width == 1280u && height == 768u);
    app_softpc_machine_test_verify_text_geometry_capacity(machine);
    app_softpc_machine_test_verify_chain2_text_shadow();
    app_softpc_machine_test_verify_text_stride();
    app_softpc_machine_test_verify_text_clear();
    app_softpc_machine_test_verify_text_scroll_fallback();
    app_softpc_machine_test_verify_cursor_metadata();

    /* Original mode selection has a bounded two-tick wait. Repeated
       invalidations must not indefinitely postpone selecting the painter. */
    {
        unsigned tick;
        for (tick = 0; tick < 20; ++tick) {
            flag_mode_change_required();
            host_timer_event();
            assert(get_mode_change_required() == ((tick & 1u) == 0u));
        }
    }

    /* This fixed V7 model is the original 512 KiB card: INT 10h/6Fh/07h
       reports two 256 KiB blocks.  Do not infer a 1 MiB virtual adapter from
       any host-side surface allocation. */
    c_setAH(0x6fu);
    c_setAL(7u);
    BIOS[0x42u]();
    assert(c_getAX() == 0x826fu);
    assert(c_getBX() == 0x7070u);
    assert(c_getCX() == 0u);

    app_softpc_machine_test_verify_loaded_fonts(machine);

    /* The C-VID mode-transition path can emit an empty text repaint. */
    nt_text(0, 0, 0, 160, 0);

    /* The V7 ROM hands INT 10h extension 6Fh to the original EGA BOP 42h.
       Per v7_video.c, subfunction 5 selects 60h: 752x410, 16 colours. */
    c_setAH(0x6fu);
    c_setAL(5u);
    c_setBX(0x0060u);
    BIOS[0x42u]();
    assert(c_getAX() == 0x6f05u);
    assert(c_getBX() == 0x0060u);
    assert(Currently_emulated_video_mode == 0x60u);
    host_timer_event();
    host_timer_event();
    assert(app_softpc_machine_presentation_is_graphics(machine));
    /* nt_graph must carry its original mode-change tail into the standalone
       host: selecting V7 640x400 recreates the DIB at the controller's
       original 752x410 host geometry (including its border), rather than
       leaving painters on the initial 1280x768 allocation. */
    assert(app_softpc_machine_presentation_dib(machine, &bits, &info, &width,
        &height));
    assert(width == 752u && height == 410u);

    /* A dirty-region transition may be clipped to zero height.  The original
       VGA painter must reject that empty region before its historical
       do/while loop consumes the VGA-plane buffer. */
    nt_ega_hi_graph_std(0, 0, 0, 1, 0);
    nt_ega_med_graph_std(0, 0, 0, 1, 0);
    nt_ega_lo_graph_std(0, 0, 0, 1, 0);
    nt_vga_hi_graph_std(0, 0, 0, 1, 0);

    /* A V7 wrap-edge dirty record can name the final source byte but an
       overlarge height.  The original painter must clip the source rows to
       the allocated four-plane buffer before dereferencing the next row. */
    nt_vga_hi_graph_std(EGA_PLANE_SIZE - 1, 0, 0, 1, 768);

    /* 63h is the original 1024x768 two-colour V7 mode, not 800x600 packed
       256-colour.  This test deliberately does not call the packed painter
       while it is selected. */
    c_setAH(0x6fu);
    c_setAL(5u);
    c_setBX(0x0063u);
    BIOS[0x42u]();
    assert(c_getAX() == 0x6f05u);
    assert(c_getBX() == 0x0063u);
    assert(Currently_emulated_video_mode == 0x63u);
    host_timer_event();
    host_timer_event();
    assert(app_softpc_machine_presentation_is_graphics(machine));
    assert(app_softpc_machine_presentation_dib(machine, &bits, &info, &width,
        &height));
    assert(width == 1024u && height == 768u);

    /* Modes 60h-65h are not all packed 256-colour layouts.  The original
       V7 BIOS selects 65h as its 1024x768 16-colour mode; nt_graph therefore
       selects nt_ega_hi_graph_std and its original four-plane LUT path.  The
       standalone host owns only the destination DIB and dirty callback. */
    c_setAH(0x6fu);
    c_setAL(5u);
    c_setBX(0x0065u);
    BIOS[0x42u]();
    assert(Currently_emulated_video_mode == 0x65u);
    host_timer_event();
    host_timer_event();
    assert(app_softpc_machine_presentation_is_graphics(machine));
    assert(app_softpc_machine_presentation_dib(machine, &bits, &info, &width,
        &height));
    assert(width == 1024u && height == 768u);
    {
        lib_i32 left;
        lib_i32 top;
        lib_i32 right;
        lib_i32 bottom;

        app_softpc_machine_test_prepare_paint(machine);
        EGA_planes[0] = 0x80u;
        EGA_planes[1] = 0x00u;
        EGA_planes[2] = 0x00u;
        EGA_planes[3] = 0x00u;
        nt_ega_hi_graph_std(0, 0, 0, 1, 1);
        assert(app_softpc_machine_presentation_take_dirty(machine, &left, &top,
            &right, &bottom));
        assert(left == 0 && top == 0 && right == 7 && bottom == 0);
    }

    /* 66h and 67h are the two original packed 256-colour V7 modes whose
       nt_v7vga_hi_graph_std output contract is exercised here. */
    c_setAH(0x6fu);
    c_setAL(5u);
    c_setBX(0x0066u);
    BIOS[0x42u]();
    assert(Currently_emulated_video_mode == 0x66u);
    host_timer_event();
    host_timer_event();
    assert(app_softpc_machine_presentation_dib(machine, &bits, &info, &width,
        &height));
    assert(width == 640u && height == 400u);

    /* Surface geometry follows the current V7 controller encoding, not the
       historical last-BIOS-request field.  This is the first-windowed-mode
       regression boundary: a controller reprogram must not alternate the
       detached DIB between its packed width and the generic CRTC width. */
    Currently_emulated_video_mode = 0u;
    assert(app_softpc_compat_devices_device_snapshot_rebuild_video_presentation());
    assert(app_softpc_machine_presentation_dib(machine, &bits, &info, &width,
        &height));
    assert(width == 640u && height == 400u);

    c_setAH(0x6fu);
    c_setAL(5u);
    c_setBX(0x0067u);
    BIOS[0x42u]();
    assert(Currently_emulated_video_mode == 0x67u);
    host_timer_event();
    host_timer_event();
    assert(app_softpc_machine_presentation_dib(machine, &bits, &info, &width,
        &height));
    assert(width == 640u && height == 480u);
    {
        unsigned char *surface = (unsigned char *)bits;
        app_softpc_machine_test_verify_packed_pair(machine, bits, 0x2au, 0x7eu);

        unsigned last = width * height - 1;
        assert(get_offset_per_line() == 640);
        EGA_planes[last] = 0x57;
        surface[last] = 0;
        setVideodirty_total(20001);
        (*update_alg.calc_update)();
        assert(surface[last] == 0x57);
    }

    /* 68h and 69h use the same original packed V7 painter at the remaining
       two geometries listed in v7_video.c. */
    c_setAH(0x6fu);
    c_setAL(5u);
    c_setBX(0x0068u);
    BIOS[0x42u]();
    assert(Currently_emulated_video_mode == 0x68u);
    host_timer_event();
    host_timer_event();
    assert(app_softpc_machine_presentation_dib(machine, &bits, &info, &width,
        &height));
    assert(width == 720u && height == 540u);

    c_setAH(0x6fu);
    c_setAL(5u);
    c_setBX(0x0069u);
    BIOS[0x42u]();
    assert(Currently_emulated_video_mode == 0x69u);
    host_timer_event();
    host_timer_event();
    assert(app_softpc_machine_presentation_dib(machine, &bits, &info, &width,
        &height));
    assert(width == 800u && height == 600u);
    verify_painter_bounds();
    app_softpc_machine_test_verify_packed_pair(machine, bits, 0x33u, 0x66u);

    /* The original nt_graph VLT maps the attribute-controller palette to
       DIB entries; simply copying DAC[] would leave index zero black here. */
    {
        const app_softpc_machine_test_dib_info *dib = (const app_softpc_machine_test_dib_info *)info;
        lib_i32 left;
        lib_i32 top;
        lib_i32 right;
        lib_i32 bottom;
        set_256_colour_mode(FALSE);
        set_colour_select(FALSE);
        set_top_pixel_pad(0);
        set_DAC_mask(0xffu);
        set_palette_val(0, 1u);
        DAC[1].red = 1u;
        DAC[1].green = 2u;
        DAC[1].blue = 3u;
        while (app_softpc_machine_presentation_take_dirty(machine, &left, &top,
            &right, &bottom)) {
        }
        /* Route through the original VIDEOFUNCS mark-refresh callback. */
        host_mark_screen_refresh();
        host_timer_event();
        assert(dib->colours[0].red == 4u);
        assert(dib->colours[0].green == 8u);
        assert(dib->colours[0].blue == 12u);
        /* Palette-only writes change no EGA plane.  The original console
           redraws after SetConsolePalette; the standalone RGB snapshot must
           publish the same change so a guest such as Windows Setup cannot
           retain stale red/white entries after programming blue/yellow. */
        assert(app_softpc_machine_presentation_take_dirty(machine, &left, &top,
            &right, &bottom));
        assert(left == 0 && top == 0 && right == (lib_i32)width - 1 &&
            bottom == (lib_i32)height - 1);
    }
    {
        const app_softpc_machine_test_dib_info *dib = (const app_softpc_machine_test_dib_info *)info;
        half_word saved_dac_control = extensions_controller.dac_control.as.abyte;
        PC_palette saved_dac = DAC[1];
        int saved_256 = get_256_colour_mode();
        for (int eight = 0; eight < 2; ++eight) {
            outb(0x3c4, 6); outb(0x3c5, 0xea);
            outb(0x3c4, 0xc1);
            outb(0x3c5, (saved_dac_control & ~1u) | eight);
            unsigned mask = eight ? 255 : 63;
            unsigned shift = eight ? 0 : 2;
            for (unsigned red = 0; red <= mask; ++red) {
                unsigned green = mask - red, blue = (red + 17) & mask;
                half_word channel;
                outb(0x3c8, 1);
                outb(0x3c9, red);
                outb(0x3c9, green);
                outb(0x3c9, blue);
                for (int packed = 0; packed < 2; ++packed) {
                    set_256_colour_mode(packed);
                    set_the_vlt();
                    assert(dib->colours[packed].red == (red << shift));
                    assert(dib->colours[packed].green == (green << shift));
                    assert(dib->colours[packed].blue == (blue << shift));
                }
                outb(0x3c7, 1);
                inb(0x3c9, &channel); assert(channel == red);
                inb(0x3c9, &channel); assert(channel == green);
                inb(0x3c9, &channel); assert(channel == blue);
            }
        }
        outb(0x3c4, 0xc1); outb(0x3c5, saved_dac_control);
        DAC[1] = saved_dac;
        set_256_colour_mode(saved_256);
        set_the_vlt();
    }
    app_softpc_machine_test_verify_ega_dirty_alignment();
    app_softpc_machine_test_verify_panning_refresh();
    app_softpc_machine_test_verify_panning_pixels();
    app_softpc_machine_test_verify_writer_contract();
    app_softpc_machine_test_verify_graphics_blink(machine);
    app_softpc_machine_test_verify_driver_geometry(machine);
    app_softpc_machine_test_verify_snapshot_rebuilds_graphics_surface(machine);
    app_softpc_machine_test_verify_snapshot_video_writes(machine);
    app_softpc_machine_test_verify_default_dac_width();
    app_softpc_machine_test_verify_bios_dac_block_and_state();
    app_softpc_machine_test_verify_preserved_v7_modes();
    app_softpc_machine_test_verify_v7_cpu_scanout(machine);
    app_softpc_machine_test_verify_chain2_cga_shadow();
    app_softpc_machine_test_verify_bios_cga_pixel_handoff();
    app_softpc_machine_test_verify_text_bios_aperture();
    app_softpc_machine_test_verify_ega_active_width();
    app_softpc_machine_test_verify_ega_plane_panning();
    app_softpc_machine_test_verify_text_cursor_and_resize();
    app_softpc_machine_test_verify_text_plane_handoff();
    verify_bios_chain2_writers();
    verify_chain2_dirty_entries();
    const unsigned colour_resolution_failures = app_softpc_machine_test_verify_colour_resolution_matrix(machine);
    app_softpc_machine_test_verify_vga_pitch();
    app_softpc_machine_test_verify_vga_first_line_split();
    app_softpc_machine_test_verify_display_stride();
    app_softpc_machine_test_verify_pointer_update_pixels();
    app_softpc_machine_test_verify_dib_generation_readiness();
    app_softpc_machine_test_verify_virtual_text_height();
    verify_mode2_plane_enable();
    verify_cvid_accessors();
    verify_chain4_mode2_planes();
    const unsigned mask_failures = verify_video_masks();
    app_softpc_machine_destroy(machine);
    assert(app_softpc_test_remove_image(path));
    assert(colour_resolution_failures == 0);
    assert(mask_failures == 0);
    return 0;
}
