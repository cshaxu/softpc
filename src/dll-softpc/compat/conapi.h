#ifndef DLL_SOFTPC_COMPAT_CONAPI_H
#define DLL_SOFTPC_COMPAT_CONAPI_H

/* Standalone replacement for the small Console API surface used by the
 * original SoftPC renderers.  It deliberately exposes a DIB endpoint, not a
 * console-server or VDM service. */
#include <windows.h>
#include "console_interface.h"

#define CONSOLE_GRAPHICS_BUFFER 2
#define SYSPAL_STATIC 1

/* MinGW exposes generic Console spellings as A/W selection macros.  This
 * standalone adapter intentionally replaces those generic spellings below. */
#ifdef FillConsoleOutputCharacter
#undef FillConsoleOutputCharacter
#endif
#ifdef ScrollConsoleScreenBuffer
#undef ScrollConsoleScreenBuffer
#endif

BOOL dll_softpc_compat_set_console_palette(HANDLE output, HPALETTE palette,
    UINT usage);
BOOL dll_softpc_compat_set_console_active_buffer(HANDLE output);
BOOL dll_softpc_compat_close_handle(HANDLE object);
UINT dll_softpc_compat_set_palette_entries(HPALETTE palette, UINT start,
    UINT count, const PALETTEENTRY *entries);
BOOL dll_softpc_compat_scroll_console_buffer(HANDLE output,
    const SMALL_RECT *scroll, const SMALL_RECT *clip, COORD destination,
    const CHAR_INFO *fill);
BOOL dll_softpc_compat_get_current_console_font(HANDLE output, BOOL maximum,
    PCONSOLE_FONT_INFO font);
COORD dll_softpc_compat_get_console_font_size(HANDLE output, DWORD font);
BOOL dll_softpc_compat_write_console(HANDLE output, const void *buffer,
    DWORD count, LPDWORD written, void *reserved);

#define CreateConsoleScreenBuffer(access, share, security, type, info) \
    dll_softpc_compat_create_graphics_buffer((PCONSOLE_GRAPHICS_BUFFER_INFO)(info))
#define SetConsolePalette(output, palette, usage) \
    dll_softpc_compat_set_console_palette((output), (palette), (usage))
#define SetConsoleActiveScreenBuffer(output) \
    dll_softpc_compat_set_console_active_buffer((output))
#define CloseHandle(object) dll_softpc_compat_close_handle((object))
#define SetPaletteEntries(palette, start, count, entries) \
    dll_softpc_compat_set_palette_entries((palette), (start), (count), (entries))
#define GetConsoleScreenBufferInfo(output, info) \
    dll_softpc_compat_get_console_buffer_info((output), (info))
#define SetConsoleWindowInfo(output, absolute, window) \
    dll_softpc_compat_set_console_window_info((output), (absolute), (window))
#define SetConsoleScreenBufferSize(output, size) \
    dll_softpc_compat_set_console_buffer_size((output), (size))
#define FillConsoleOutputCharacter(output, value, count, coordinate, written) \
    dll_softpc_compat_fill_console_character((output), (value), (count), \
        (coordinate), (written))
#define FillConsoleOutputAttribute(output, value, count, coordinate, written) \
    dll_softpc_compat_fill_console_attribute((output), (value), (count), \
        (coordinate), (written))
#define ScrollConsoleScreenBuffer(output, scroll, clip, destination, fill) \
    dll_softpc_compat_scroll_console_buffer((output), (scroll), (clip), \
        (destination), (fill))
#define SetConsoleCursorPosition(output, position) \
    dll_softpc_compat_set_console_cursor_position((output), (position))
#define SetConsoleCursorInfo(output, cursor) \
    dll_softpc_compat_set_console_cursor_info((output), (cursor))
#define GetCurrentConsoleFont(output, maximum, font) \
    dll_softpc_compat_get_current_console_font((output), (maximum), (font))
#define GetConsoleFontSize(output, font) \
    dll_softpc_compat_get_console_font_size((output), (font))
#define WriteConsoleA(output, buffer, count, written, reserved) \
    dll_softpc_compat_write_console((output), (buffer), (count), (written), \
        (reserved))

#endif
