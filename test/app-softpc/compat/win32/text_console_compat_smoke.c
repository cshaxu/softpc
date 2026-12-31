#include <assert.h>
#include <windows.h>
#include "../text_console_probe_interface.h"
#include "compat/console_interface.h"
#include "compat/dib_surface_interface.h"
#include "compat/surface_interface.h"

static unsigned char app_softpc_compat_win32_test_character_at(const unsigned char *cells,
    unsigned long column, unsigned long row, unsigned long stride,
    unsigned long cell_bytes)
{
    return cells[(row * stride + column) * cell_bytes];
}

static unsigned char app_softpc_compat_win32_test_attribute_at(const unsigned char *cells,
    unsigned long column, unsigned long row, unsigned long stride,
    unsigned long cell_bytes)
{
    return cells[(row * stride + column) * cell_bytes + 1u];
}

static void app_softpc_compat_win32_test_expect_damage(long x1, long y1, long x2, long y2)
{
    long left, top, right, bottom;
    assert(softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));
    assert(left == x1 && top == y1 && right == x2 && bottom == y2);
}

static void app_softpc_compat_win32_test_verify_mono_dib_translation(void)
{
    BITMAPINFO info = { 0 };
    CONSOLE_GRAPHICS_BUFFER_INFO binding = { 0 };
    SMALL_RECT rect = { 0, 0, 8, 0 };
    const void *surface;
    const void *surface_info;
    const unsigned char *pixels;
    unsigned long width;
    unsigned long height;

    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = 9;
    info.bmiHeader.biHeight = -1;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 1;
    binding.lpBitMapInfo = &info;
    assert(app_softpc_compat_create_graphics_buffer(&binding) != INVALID_HANDLE_VALUE);
    ((unsigned char *)binding.lpBitMap)[0] = 0x80u;
    ((unsigned char *)binding.lpBitMap)[1] = 0x80u;
    assert(app_softpc_compat_standalone_dib_damage(&rect, TRUE));
    assert(app_softpc_compat_standalone_dib_surface(&surface, &surface_info, &width, &height));
    assert(surface_info != &info && width == 9u && height == 1u);
    pixels = (const unsigned char *)surface;
    assert(binding.lpBitMap != surface);
    assert(pixels[0] == 1u && pixels[1] == 0u && pixels[7] == 0u &&
        pixels[8] == 1u);
    app_softpc_compat_win32_test_expect_damage(0, 0, 8, 0);
}

static void app_softpc_compat_win32_test_verify_dib_update_transaction(void)
{
    BITMAPINFO info;
    PALETTEENTRY palette;
    SMALL_RECT rect;
    long left, top, right, bottom;

    ZeroMemory(&info, sizeof(info));
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = 640;
    info.bmiHeader.biHeight = -480;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 8;
    assert(app_softpc_compat_standalone_dib_bind(&info));
    assert(!softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));
    rect.Left = rect.Top = 0;
    rect.Right = 639; rect.Bottom = 479;
    assert(app_softpc_compat_standalone_dib_damage(&rect, TRUE));
    app_softpc_compat_win32_test_expect_damage(0, 0, 639, 479);

    ZeroMemory(&palette, sizeof(palette));
    rect.Left = 0;
    rect.Top = 4;
    rect.Right = 5;
    rect.Bottom = 6;
    /* A host callback without an enclosing original display update is still
       one complete transaction; no producer-specific outlet is needed. */
    assert(app_softpc_compat_standalone_dib_damage(&rect, FALSE));
    app_softpc_compat_win32_test_expect_damage(0, 4, 5, 6);

    app_softpc_compat_standalone_dib_begin_update();
    assert(app_softpc_compat_standalone_dib_damage(&rect, FALSE));
    assert(!softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));
    app_softpc_compat_standalone_dib_set_palette_entries(&palette, 1);
    assert(!softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));
    app_softpc_compat_standalone_dib_end_update();
    app_softpc_compat_win32_test_expect_damage(0, 0, 639, 479);

    rect.Left = 7;
    rect.Top = 8;
    rect.Right = 9;
    rect.Bottom = 10;
    app_softpc_compat_standalone_dib_begin_update();
    app_softpc_compat_standalone_dib_begin_update();
    assert(app_softpc_compat_standalone_dib_damage(&rect, FALSE));
    app_softpc_compat_standalone_dib_end_update();
    assert(!softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));
    app_softpc_compat_standalone_dib_end_update();
    app_softpc_compat_win32_test_expect_damage(7, 8, 9, 10);

    /* Consecutive complete updates before a frame copy retain both damage
       regions.  The presentation side will copy only the newest surface. */
    rect.Left = 11;
    rect.Top = 12;
    rect.Right = 13;
    rect.Bottom = 14;
    app_softpc_compat_standalone_dib_begin_update();
    assert(app_softpc_compat_standalone_dib_damage(&rect, FALSE));
    app_softpc_compat_standalone_dib_end_update();
    rect.Left = 15;
    rect.Top = 16;
    rect.Right = 17;
    rect.Bottom = 18;
    app_softpc_compat_standalone_dib_begin_update();
    assert(app_softpc_compat_standalone_dib_damage(&rect, FALSE));
    app_softpc_compat_standalone_dib_end_update();
    app_softpc_compat_win32_test_expect_damage(11, 12, 17, 18);

    app_softpc_compat_standalone_dib_begin_update();
    app_softpc_compat_standalone_dib_set_palette_entries(&palette, 1);
    app_softpc_compat_standalone_dib_end_update();
    app_softpc_compat_win32_test_expect_damage(0, 0, 639, 479);

    info.bmiHeader.biWidth = 1280;
    assert(app_softpc_compat_standalone_dib_bind(&info));
    assert(!softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));
    app_softpc_compat_standalone_dib_invalidate_all();
    assert(!softpc_standalone_dib_take_dirty(&left, &top, &right, &bottom));
    rect.Left = rect.Top = 0;
    rect.Right = 1279; rect.Bottom = 479;
    assert(app_softpc_compat_standalone_dib_damage(&rect, TRUE));
    app_softpc_compat_win32_test_expect_damage(0, 0, 1279, 479);
}

static const unsigned char *app_softpc_compat_win32_test_expect_surface(unsigned long width, unsigned long height,
    unsigned long *stride, unsigned long *cell_bytes)
{
    const void *surface;
    unsigned long columns, rows;
    assert(app_softpc_compat_standalone_text_surface(&surface, &columns, &rows, stride, cell_bytes));
    assert(surface != NULL && *cell_bytes >= 2u);
    assert(columns == width && rows == height && *stride == width);
    return surface;
}

void app_softpc_compat_test_probe_text_console(void)
{
    const unsigned char *cells;
    unsigned long stride;
    unsigned long cell_bytes;
    CONSOLE_SCREEN_BUFFER_INFO info;
    const COORD origin = {0, 0};
    COORD final_cell;
    COORD invalid;
    DWORD written;
    unsigned long index;

    assert(app_softpc_compat_standalone_dib_init());
    app_softpc_compat_win32_test_verify_mono_dib_translation();
    app_softpc_compat_win32_test_verify_dib_update_transaction();
    /* Rebind indexed -> mono -> indexed without losing either contract. */
    app_softpc_compat_win32_test_verify_mono_dib_translation();
    app_softpc_compat_win32_test_verify_dib_update_transaction();
    cells = app_softpc_compat_win32_test_expect_surface(80u, 25u, &stride, &cell_bytes);

    assert(app_softpc_compat_get_console_buffer_info(NULL, &info));
    assert(info.dwSize.X == 80 && info.dwSize.Y == 25);
    assert(info.srWindow.Left == 0 && info.srWindow.Top == 0 &&
        info.srWindow.Right == 79 && info.srWindow.Bottom == 24);

    assert(app_softpc_compat_fill_console_character(NULL, 'X', 80u * 25u,
        origin, &written));
    assert(written == 80u * 25u);
    assert(app_softpc_compat_fill_console_attribute(NULL, 0x1eu,
        80u * 25u, origin, &written));
    assert(written == 80u * 25u);
    for (index = 0u; index < 80u * 25u; ++index) {
        assert(cells[index * cell_bytes] == 'X');
        assert(cells[index * cell_bytes + 1u] == 0x1eu);
    }

    final_cell.X = 0;
    final_cell.Y = 25;
    assert(!app_softpc_compat_fill_console_character(NULL, 'Z', 1u, final_cell,
        &written));
    assert(written == 0u);

    final_cell.X = 132;
    final_cell.Y = 25;
    assert(app_softpc_compat_set_console_buffer_size(NULL, final_cell));
    cells = app_softpc_compat_win32_test_expect_surface(132u, 25u, &stride, &cell_bytes);
    assert(app_softpc_compat_get_console_buffer_info(NULL, &info));
    assert(info.dwSize.X == 132 && info.dwSize.Y == 25);
    assert(info.dwMaximumWindowSize.X == 132 && info.dwMaximumWindowSize.Y == 25);
    {
        SMALL_RECT viewport = {0, 0, 131, 24};
        assert(app_softpc_compat_set_console_window_info(NULL, TRUE, &viewport));
        assert(app_softpc_compat_get_console_buffer_info(NULL, &info));
        assert(info.srWindow.Right == 131 && info.srWindow.Bottom == 24);
    }

    assert(app_softpc_compat_fill_console_character(NULL, ' ', 132u * 25u,
        origin, &written));
    assert(written == 132u * 25u);
    for (index = 0u; index < 132u * 25u; ++index)
        assert(cells[index * cell_bytes] == ' ');

    /* The painter can be smaller than the logical 132-column Console. */
    assert(softpc_standalone_text_prepare(80u, 25u));
    cells = app_softpc_compat_win32_test_expect_surface(80u, 25u, &stride, &cell_bytes);
    assert(app_softpc_compat_standalone_text_take_dirty());
    assert(app_softpc_compat_fill_console_character(NULL, 'Y', 52u, (COORD){80, 0}, &written));
    assert(written == 52u && !app_softpc_compat_standalone_text_take_dirty());
    assert(app_softpc_compat_fill_console_character(NULL, 'Z', 54u, (COORD){79, 0}, &written));
    assert(written == 54u && app_softpc_compat_standalone_text_take_dirty());
    for (index = 0u; index < 80u * 25u; ++index)
        assert(cells[index * cell_bytes] == (index == 79u || index == 80u ? 'Z' : 0));

    final_cell.X = 80;
    final_cell.Y = 50;
    assert(app_softpc_compat_set_console_buffer_size(NULL, final_cell));
    cells = app_softpc_compat_win32_test_expect_surface(80u, 50u, &stride, &cell_bytes);

    final_cell.X = 78;
    final_cell.Y = 49;
    assert(app_softpc_compat_fill_console_character(NULL, ' ', 5u, final_cell,
        &written));
    assert(written == 2u);
    assert(app_softpc_compat_win32_test_character_at(cells, 78u, 49u, stride, cell_bytes) == ' ');
    assert(app_softpc_compat_win32_test_character_at(cells, 79u, 49u, stride, cell_bytes) == ' ');
    assert(app_softpc_compat_win32_test_attribute_at(cells, 78u, 49u, stride, cell_bytes) == 0u);

    assert(app_softpc_compat_fill_console_attribute(NULL, 0x07u, 5u, final_cell,
        &written));
    assert(written == 2u);
    assert(app_softpc_compat_win32_test_attribute_at(cells, 78u, 49u, stride, cell_bytes) == 0x07u);
    assert(app_softpc_compat_win32_test_attribute_at(cells, 79u, 49u, stride, cell_bytes) == 0x07u);
    assert(app_softpc_compat_win32_test_character_at(cells, 78u, 49u, stride, cell_bytes) == ' ');

    invalid.X = -1;
    invalid.Y = 0;
    assert(!app_softpc_compat_fill_console_character(NULL, 'Z', 1u, invalid,
        &written));
    assert(written == 0u);
    assert(app_softpc_compat_win32_test_character_at(cells, 0u, 0u, stride, cell_bytes) == 0u);
}
