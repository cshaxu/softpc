#include "lib/types/memory_interface.h"
#include <windows.h>

#include "mirror_types_interface.h"
#include "host_def.h"
#include "conapi.h"
#include "nt_graph.h"
#include "dib_surface_interface.h"

BYTE Red[] = { 0, 0, 0, 0, 128, 128, 128, 192, 128, 0, 0, 0,
    255, 255, 255, 255 };
BYTE Green[] = { 0, 0, 128, 128, 0, 0, 128, 192, 128, 0, 255, 255,
    0, 0, 255, 255 };
BYTE Blue[] = { 0, 128, 0, 128, 0, 128, 0, 192, 128, 255, 0, 255,
    0, 255, 0, 255 };
BOOL ConsoleInitialised = TRUE;
BOOL ConsoleNoUpdates = FALSE;
static LONG app_softpc_compat_cursor_column;
static LONG app_softpc_compat_cursor_row;
static DWORD app_softpc_compat_cursor_size = 20u;
static int app_softpc_compat_cursor_position_valid;
static int app_softpc_compat_cursor_visible = 1;
/* Logical Console dimensions may change before the painter is rebound. */
static COORD app_softpc_compat_console_size = { 80, 25 };
static SMALL_RECT app_softpc_compat_console_window = { 0, 0, 79, 24 };

BOOL CreateDisplayPalette(void)
{
    sc.ColPalette = (HPALETTE)(UINT_PTR)1;
    return TRUE;
}

void MouseDetachMenuItem(BOOL detached)
{
    UNUSED(detached);
}

void MouseAttachMenuItem(HANDLE output)
{
    UNUSED(output);
}

void MouseDisplay(void)
{
}

void DelayMouseEvents(ULONG count)
{
    UNUSED(count);
}

HANDLE app_softpc_compat_create_graphics_buffer(
    PCONSOLE_GRAPHICS_BUFFER_INFO info)
{
    if (info == NULL ||
        !app_softpc_compat_standalone_dib_bind(info->lpBitMapInfo))
        return INVALID_HANDLE_VALUE;
    info->lpBitMap = sc.ConsoleBufInfo.lpBitMap;
    return (HANDLE)(UINT_PTR)1;
}

BOOL app_softpc_compat_set_console_palette(HANDLE output, HPALETTE palette,
    UINT usage)
{
    UNUSED(output); UNUSED(palette); UNUSED(usage);
    return TRUE;
}

BOOL app_softpc_compat_set_console_active_buffer(HANDLE output)
{
    UNUSED(output);
    return TRUE;
}

BOOL app_softpc_compat_close_handle(HANDLE object)
{
    UNUSED(object);
    return TRUE;
}

UINT app_softpc_compat_set_palette_entries(HPALETTE palette, UINT start,
    UINT count, const PALETTEENTRY *entries)
{
    UNUSED(palette);
    if (entries == NULL || start != 0 || count > 256u) return 0;
    app_softpc_compat_standalone_dib_set_palette_entries(entries, (int)count);
    return count;
}

BOOL app_softpc_compat_get_console_buffer_info(HANDLE output,
    PCONSOLE_SCREEN_BUFFER_INFO info)
{
    UNUSED(output);
    if (info == NULL) return FALSE;
    lib_memory_set(info, 0, sizeof(*info));
    info->dwSize = app_softpc_compat_console_size;
    info->dwMaximumWindowSize = app_softpc_compat_console_size;
    info->srWindow = app_softpc_compat_console_window;
    if (app_softpc_compat_cursor_position_valid) {
        info->dwCursorPosition.X = (SHORT)app_softpc_compat_cursor_column;
        info->dwCursorPosition.Y = (SHORT)app_softpc_compat_cursor_row;
    }
    return TRUE;
}

BOOL app_softpc_compat_set_console_window_info(HANDLE output, BOOL absolute,
    const SMALL_RECT *window)
{
    SMALL_RECT next;

    UNUSED(output);
    if (window == NULL) return FALSE;
    next = *window;
    if (!absolute) {
        next.Left = (SHORT)(next.Left + app_softpc_compat_console_window.Left);
        next.Right = (SHORT)(next.Right + app_softpc_compat_console_window.Right);
        next.Top = (SHORT)(next.Top + app_softpc_compat_console_window.Top);
        next.Bottom = (SHORT)(next.Bottom + app_softpc_compat_console_window.Bottom);
    }
    if (next.Left < 0 || next.Top < 0 || next.Right < next.Left ||
        next.Bottom < next.Top || next.Right >= app_softpc_compat_console_size.X ||
        next.Bottom >= app_softpc_compat_console_size.Y) return FALSE;
    app_softpc_compat_console_window = next;
    return TRUE;
}

BOOL app_softpc_compat_set_console_buffer_size(HANDLE output, COORD size)
{
    UNUSED(output);
    if (size.X <= 0 || size.Y <= 0) return FALSE;
    if (!softpc_standalone_text_prepare((unsigned long)size.X, (unsigned long)size.Y))
        return FALSE;
    app_softpc_compat_console_size = size;
    if (app_softpc_compat_console_window.Right >= size.X)
        app_softpc_compat_console_window.Right = (SHORT)(size.X - 1);
    if (app_softpc_compat_console_window.Bottom >= size.Y)
        app_softpc_compat_console_window.Bottom = (SHORT)(size.Y - 1);
    if (app_softpc_compat_console_window.Left > app_softpc_compat_console_window.Right)
        app_softpc_compat_console_window.Left = 0;
    if (app_softpc_compat_console_window.Top > app_softpc_compat_console_window.Bottom)
        app_softpc_compat_console_window.Top = 0;
    return TRUE;
}

static BOOL app_softpc_compat_fill_console_cell(HANDLE output, unsigned char value,
    DWORD count, COORD coordinate, LPDWORD written, int attribute)
{
    unsigned long columns;
    unsigned long rows;
    unsigned long actual;
    unsigned long start;

    UNUSED(output);
    if (written != NULL) *written = 0u;
    if ((unsigned)coordinate.X >= (unsigned)app_softpc_compat_console_size.X ||
        (unsigned)coordinate.Y >= (unsigned)app_softpc_compat_console_size.Y) return FALSE;
    columns = (unsigned long)app_softpc_compat_console_size.X;
    rows = (unsigned long)app_softpc_compat_console_size.Y;
    start = (unsigned long)coordinate.Y * columns + (unsigned long)coordinate.X;
    actual = (unsigned long)count;
    if (actual > columns * rows - start) actual = columns * rows - start;
    if (!app_softpc_compat_standalone_text_surface_fill(coordinate.X, coordinate.Y,
            columns, actual, attribute, value)) return FALSE;
    if (written != NULL) *written = (DWORD)actual;
    return TRUE;
}

BOOL app_softpc_compat_fill_console_character(HANDLE output, CHAR value,
    DWORD count, COORD coordinate, LPDWORD written)
{
    return app_softpc_compat_fill_console_cell(output, (unsigned char)value, count,
        coordinate, written, 0);
}

BOOL app_softpc_compat_fill_console_attribute(HANDLE output, WORD value,
    DWORD count, COORD coordinate, LPDWORD written)
{
    return app_softpc_compat_fill_console_cell(output, (unsigned char)value, count,
        coordinate, written, 1);
}

BOOL app_softpc_compat_scroll_console_buffer(HANDLE output,
    const SMALL_RECT *scroll, const SMALL_RECT *clip, COORD destination,
    const CHAR_INFO *fill)
{
    UNUSED(output); UNUSED(scroll); UNUSED(clip); UNUSED(destination);
    UNUSED(fill);
    return TRUE;
}

BOOL app_softpc_compat_set_console_cursor_position(HANDLE output, COORD position)
{
    UNUSED(output);
    if (!app_softpc_compat_cursor_position_valid ||
        app_softpc_compat_cursor_column != position.X || app_softpc_compat_cursor_row != position.Y)
        app_softpc_compat_standalone_text_damage();
    app_softpc_compat_cursor_column = position.X;
    app_softpc_compat_cursor_row = position.Y;
    app_softpc_compat_cursor_position_valid = 1;
    return TRUE;
}

BOOL app_softpc_compat_set_console_cursor_info(HANDLE output,
    const CONSOLE_CURSOR_INFO *cursor)
{
    UNUSED(output);
    if (cursor != NULL) {
        if (app_softpc_compat_cursor_size != cursor->dwSize ||
            app_softpc_compat_cursor_visible != (cursor->bVisible != FALSE))
            app_softpc_compat_standalone_text_damage();
        app_softpc_compat_cursor_size = cursor->dwSize;
        app_softpc_compat_cursor_visible = cursor->bVisible != FALSE;
    }
    return TRUE;
}

BOOL app_softpc_compat_get_current_console_font(HANDLE output, BOOL maximum,
    PCONSOLE_FONT_INFO font)
{
    UNUSED(output); UNUSED(maximum); UNUSED(font);
    return FALSE;
}

COORD app_softpc_compat_get_console_font_size(HANDLE output, DWORD font)
{
    COORD size;
    UNUSED(output); UNUSED(font);
    size.X = 0; size.Y = 0;
    return size;
}

BOOL app_softpc_compat_write_console(HANDLE output, const void *buffer,
    DWORD count, LPDWORD written, void *reserved)
{
    UNUSED(output); UNUSED(buffer); UNUSED(reserved);
    if (written != NULL) *written = count;
    return TRUE;
}
