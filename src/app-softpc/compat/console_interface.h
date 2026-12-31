#ifndef APP_SOFTPC_COMPAT_CONSOLE_INTERFACE_H
#define APP_SOFTPC_COMPAT_CONSOLE_INTERFACE_H

#include "dib_surface_interface.h"

HANDLE app_softpc_compat_create_graphics_buffer(
    PCONSOLE_GRAPHICS_BUFFER_INFO info);
BOOL app_softpc_compat_get_console_buffer_info(HANDLE output,
    PCONSOLE_SCREEN_BUFFER_INFO info);
BOOL app_softpc_compat_set_console_window_info(HANDLE output, BOOL absolute,
    const SMALL_RECT *window);
BOOL app_softpc_compat_set_console_buffer_size(HANDLE output, COORD size);
BOOL app_softpc_compat_fill_console_character(HANDLE output, CHAR value,
    DWORD count, COORD coordinate, LPDWORD written);
BOOL app_softpc_compat_fill_console_attribute(HANDLE output, WORD value,
    DWORD count, COORD coordinate, LPDWORD written);
BOOL app_softpc_compat_set_console_cursor_position(HANDLE output, COORD position);
BOOL app_softpc_compat_set_console_cursor_info(HANDLE output,
    const CONSOLE_CURSOR_INFO *cursor);

#endif
