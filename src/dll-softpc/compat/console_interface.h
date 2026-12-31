#ifndef DLL_SOFTPC_COMPAT_CONSOLE_INTERFACE_H
#define DLL_SOFTPC_COMPAT_CONSOLE_INTERFACE_H

#include "dib_surface_interface.h"

HANDLE dll_softpc_compat_create_graphics_buffer(
    PCONSOLE_GRAPHICS_BUFFER_INFO info);
BOOL dll_softpc_compat_get_console_buffer_info(HANDLE output,
    PCONSOLE_SCREEN_BUFFER_INFO info);
BOOL dll_softpc_compat_set_console_window_info(HANDLE output, BOOL absolute,
    const SMALL_RECT *window);
BOOL dll_softpc_compat_set_console_buffer_size(HANDLE output, COORD size);
BOOL dll_softpc_compat_fill_console_character(HANDLE output, CHAR value,
    DWORD count, COORD coordinate, LPDWORD written);
BOOL dll_softpc_compat_fill_console_attribute(HANDLE output, WORD value,
    DWORD count, COORD coordinate, LPDWORD written);
BOOL dll_softpc_compat_set_console_cursor_position(HANDLE output, COORD position);
BOOL dll_softpc_compat_set_console_cursor_info(HANDLE output,
    const CONSOLE_CURSOR_INFO *cursor);

#endif
