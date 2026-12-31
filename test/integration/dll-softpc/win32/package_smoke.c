#include "../../../dll-softpc/fixture_time_interface.h"
#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
#include "dll-softpc/product/config_interface.h"
#include "lib/storage/file_interface.h"
#include <stdio.h>

#include <windows.h>
#include <wchar.h>

#ifndef SOFTPC_PACKAGE_DIRECTORY
#error SOFTPC_PACKAGE_DIRECTORY is required
#endif
#ifndef SOFTPC_PACKAGE_EXECUTABLE
#error SOFTPC_PACKAGE_EXECUTABLE is required
#endif
#ifndef SOFTPC_PACKAGE_MEDIA_DIRECTORY
#error SOFTPC_PACKAGE_MEDIA_DIRECTORY is required
#endif

static char integration_dll_softpc_win32_test_package_last_screen[4096];
static DWORD integration_dll_softpc_win32_test_package_last_screen_width;
static DWORD integration_dll_softpc_win32_test_package_last_screen_length;
static int integration_dll_softpc_win32_test_package_compact_console;

static int integration_dll_softpc_win32_test_absolute_path(const char *path, WCHAR *resolved)
{
    WCHAR wide[DLL_SOFTPC_PRODUCT_CONFIG_PATH_MAX];
    DWORD length;
    if (!MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, path, -1,
            wide, DLL_SOFTPC_PRODUCT_CONFIG_PATH_MAX)) return 0;
    length = GetFullPathNameW(wide, DLL_SOFTPC_PRODUCT_CONFIG_PATH_MAX, resolved, NULL);
    return length != 0u && length < DLL_SOFTPC_PRODUCT_CONFIG_PATH_MAX;
}

static int integration_dll_softpc_win32_test_package_media_exists(const char *path)
{
    WCHAR candidate[DLL_SOFTPC_PRODUCT_CONFIG_PATH_MAX], root[DLL_SOFTPC_PRODUCT_CONFIG_PATH_MAX];
    lib_size length;
    DWORD attributes;

    if (!integration_dll_softpc_win32_test_absolute_path(path, candidate) ||
        !integration_dll_softpc_win32_test_absolute_path(SOFTPC_PACKAGE_MEDIA_DIRECTORY, root)) return 0;
    length = wcslen(root);
    if (_wcsnicmp(candidate, root, length) != 0 || candidate[length] != L'\\')
        return 0;
    attributes = GetFileAttributesW(candidate);
    return attributes != INVALID_FILE_ATTRIBUTES && !(attributes & FILE_ATTRIBUTE_DIRECTORY);
}

static int integration_dll_softpc_win32_test_verify_fixed_ini(void)
{
    const char *disk = SOFTPC_PACKAGE_MEDIA_DIRECTORY "/win31_en_installed.img";
    const char *expected = "[common]\nbackend=softpc32.dll\nconsole_control=1\n"
        "[softpc]\nfixed_disk0=\"" SOFTPC_PACKAGE_MEDIA_DIRECTORY "/win31_en_installed.img\"\n"
        "fixed_disk0_mode=overlay\n";
    char *document;
    if (lib_storage_file_read_text(SOFTPC_PACKAGE_DIRECTORY "/nxvm.ini", 65536, &document) != LIB_STATUS_OK)
        return 0;
    int valid = !lib_text_compare(document, expected) && integration_dll_softpc_win32_test_package_media_exists(disk);
    lib_release(document);
    return valid;
}

static int integration_dll_softpc_win32_test_package_send_key_event(HANDLE input, WORD virtual_key,
    WORD scan_code, CHAR character, DWORD modifiers, WORD count)
{
    INPUT_RECORD record = { 0 };
    DWORD written = 0u;

    record.EventType = KEY_EVENT;
    record.Event.KeyEvent.bKeyDown = count != 0u;
    record.Event.KeyEvent.wRepeatCount = count ? count : 1u;
    record.Event.KeyEvent.wVirtualKeyCode = virtual_key;
    record.Event.KeyEvent.wVirtualScanCode = scan_code;
    record.Event.KeyEvent.uChar.AsciiChar = count ? character : 0;
    record.Event.KeyEvent.dwControlKeyState = modifiers;
    return WriteConsoleInputA(input, &record, 1u, &written) && written == 1u;
}

static int integration_dll_softpc_win32_test_package_send_key(HANDLE input, WORD virtual_key, WORD scan_code,
    CHAR character, DWORD modifiers)
{
    return integration_dll_softpc_win32_test_package_send_key_event(input, virtual_key, scan_code, character,
        modifiers, 1) && integration_dll_softpc_win32_test_package_send_key_event(input, virtual_key, scan_code,
        0, modifiers, 0);
}

static int integration_dll_softpc_win32_test_package_send_text(HANDLE input, const char *text)
{
    lib_size index;
    if (input == INVALID_HANDLE_VALUE || text == NULL) return 0;
    for (index = 0u; text[index] != '\0'; ++index) {
        CHAR character = text[index];
        WORD virtual_key = character == '\r' ? VK_RETURN : 0u;
        if (!integration_dll_softpc_win32_test_package_send_key(input, virtual_key, 0u, character, 0u)) return 0;
    }
    return 1;
}

static int integration_dll_softpc_win32_test_package_read_viewport(HANDLE output)
{
    CONSOLE_SCREEN_BUFFER_INFO info;
    COORD origin;
    DWORD width;

    integration_dll_softpc_win32_test_package_last_screen_length = 0u;
    if (!GetConsoleScreenBufferInfo(output, &info)) return 0;
    width = (DWORD)(info.srWindow.Right - info.srWindow.Left + 1);
    if (width * (DWORD)(info.srWindow.Bottom - info.srWindow.Top + 1) >=
            sizeof(integration_dll_softpc_win32_test_package_last_screen)) return 0;
    origin.X = info.srWindow.Left;
    for (origin.Y = info.srWindow.Top; origin.Y <= info.srWindow.Bottom; ++origin.Y) {
        DWORD read = 0u;
        if (!ReadConsoleOutputCharacterA(output,
                integration_dll_softpc_win32_test_package_last_screen + integration_dll_softpc_win32_test_package_last_screen_length,
                width, origin, &read) || read != width) return 0;
        integration_dll_softpc_win32_test_package_last_screen_length += read;
    }
    integration_dll_softpc_win32_test_package_last_screen[integration_dll_softpc_win32_test_package_last_screen_length] = '\0';
    integration_dll_softpc_win32_test_package_last_screen_width = width;
    return 1;
}

static int integration_dll_softpc_win32_test_package_screen_contains(HANDLE output, const char *needle)
{
    int succeeded;
    if (output == INVALID_HANDLE_VALUE || needle == NULL) return 0;
    /* Reopen the active buffer, not a saved cooked-history handle. */
    output = CreateFileA("CONOUT$", GENERIC_READ | GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0u, NULL);
    if (output == INVALID_HANDLE_VALUE) return 0;
    succeeded = integration_dll_softpc_win32_test_package_read_viewport(output);
    CloseHandle(output);
    return succeeded && lib_text_find_substring(integration_dll_softpc_win32_test_package_last_screen, needle) != NULL;
}

static int integration_dll_softpc_win32_test_package_check_viewport(void)
{
    HANDLE output = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, CONSOLE_TEXTMODE_BUFFER, NULL);
    SMALL_RECT viewport = {0, 0, 29, 9};
    COORD extent = {80, 30}, outside = {40, 0}, visible = {0, 8};
    DWORD written;
    int succeeded;
    if (output == INVALID_HANDLE_VALUE) return 0;
    /* Never activate this buffer or change the child's actual screen. */
    succeeded = SetConsoleWindowInfo(output, TRUE, &viewport) &&
        SetConsoleScreenBufferSize(output, extent) &&
        WriteConsoleOutputCharacterA(output, "OUTSIDE", 7u, outside, &written) &&
        written == 7u &&
        WriteConsoleOutputCharacterA(output, "VISIBLE", 7u, visible, &written) &&
        written == 7u && integration_dll_softpc_win32_test_package_read_viewport(output) &&
        lib_text_find_substring(integration_dll_softpc_win32_test_package_last_screen, "OUTSIDE") == NULL &&
        lib_text_find_substring(integration_dll_softpc_win32_test_package_last_screen, "VISIBLE") != NULL;
    if (!CloseHandle(output)) succeeded = 0;
    return succeeded;
}

/* Raw KVM frames may be larger than a deliberately compact native viewport.
 * Guest boot progress belongs to the backing frame, not only its visible
 * top-left cells. Monitor assertions above intentionally remain viewport-only. */
static int integration_dll_softpc_win32_test_package_buffer_contains(HANDLE output, const char *needle)
{
    CONSOLE_SCREEN_BUFFER_INFO info;
    char text[4096];
    DWORD read = 0u;
    COORD origin = { 0, 0 };
    DWORD count;

    if (output == INVALID_HANDLE_VALUE || needle == NULL) return 0;
    output = CreateFileA("CONOUT$", GENERIC_READ | GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0u, NULL);
    if (output == INVALID_HANDLE_VALUE) return 0;
    if (!GetConsoleScreenBufferInfo(output, &info)) {
        CloseHandle(output);
        return 0;
    }
    count = (DWORD)info.dwSize.X * (DWORD)info.dwSize.Y;
    if (count >= sizeof(text)) count = sizeof(text) - 1u;
    if (!ReadConsoleOutputCharacterA(output, text, count, origin, &read)) {
        CloseHandle(output);
        return 0;
    }
    CloseHandle(output);
    text[read] = '\0';
    lib_memory_copy(integration_dll_softpc_win32_test_package_last_screen, text, read + 1u);
    integration_dll_softpc_win32_test_package_last_screen_width = (DWORD)info.dwSize.X;
    integration_dll_softpc_win32_test_package_last_screen_length = read;
    return lib_text_find_substring(text, needle) != NULL;
}

static void integration_dll_softpc_win32_test_package_report_last_screen(void)
{
    DWORD offset;
    if (integration_dll_softpc_win32_test_package_last_screen_width == 0u || integration_dll_softpc_win32_test_package_last_screen_length == 0u)
        return;
    fputs("softpc-package-smoke: final Console viewport:\n", stderr);
    for (offset = 0u; offset < integration_dll_softpc_win32_test_package_last_screen_length;
        offset += integration_dll_softpc_win32_test_package_last_screen_width) {
        DWORD length = integration_dll_softpc_win32_test_package_last_screen_width;
        if (length > integration_dll_softpc_win32_test_package_last_screen_length - offset)
            length = integration_dll_softpc_win32_test_package_last_screen_length - offset;
        fwrite(integration_dll_softpc_win32_test_package_last_screen + offset, 1u, length, stderr);
        fputc('\n', stderr);
    }
}

static int integration_dll_softpc_win32_test_package_wait_for_text(HANDLE output, const char *needle,
    DWORD timeout_ms)
{
    lib_u64 deadline = dll_softpc_test_clock_milliseconds() + timeout_ms;
    do {
        if (integration_dll_softpc_win32_test_package_screen_contains(output, needle)) return 1;
        dll_softpc_test_sleep_milliseconds(20u);
    } while (dll_softpc_test_clock_milliseconds() < deadline);
    return 0;
}

static int integration_dll_softpc_win32_test_package_wait_for_buffer_text(HANDLE output, const char *needle,
    DWORD timeout_ms)
{
    lib_u64 deadline = dll_softpc_test_clock_milliseconds() + timeout_ms;
    do {
        if (integration_dll_softpc_win32_test_package_buffer_contains(output, needle)) return 1;
        dll_softpc_test_sleep_milliseconds(20u);
    } while (dll_softpc_test_clock_milliseconds() < deadline);
    return 0;
}

static int integration_dll_softpc_win32_test_package_wait_for_dos_prompt(HANDLE output, DWORD timeout_ms)
{
    lib_u64 deadline = dll_softpc_test_clock_milliseconds() + timeout_ms;
    do {
        if (integration_dll_softpc_win32_test_package_buffer_contains(output, "A:\\>") ||
            integration_dll_softpc_win32_test_package_buffer_contains(output, "C:\\>")) return 1;
        dll_softpc_test_sleep_milliseconds(20u);
    } while (dll_softpc_test_clock_milliseconds() < deadline);
    return 0;
}

/* Text can remain in scrollback after raw-to-cooked selection. Verify the
 * active line's native cursor instead of accepting an old monitor prompt. */
static int integration_dll_softpc_win32_test_package_wait_monitor_prompt(HANDLE output, HANDLE process, DWORD timeout_ms)
{
    lib_u64 deadline = dll_softpc_test_clock_milliseconds() + timeout_ms;
    do {
        CONSOLE_SCREEN_BUFFER_INFO info;
        COORD position;
        char prompt[2];
        DWORD read;

        if (WaitForSingleObject(process, 0u) == WAIT_OBJECT_0) return 0;
        if (GetConsoleScreenBufferInfo(output, &info) &&
            info.dwCursorPosition.X == 2) {
            position = info.dwCursorPosition;
            position.X = 0;
            if (ReadConsoleOutputCharacterA(output, prompt, sizeof(prompt), position,
                    &read) && read == sizeof(prompt) &&
                prompt[0] == '>' && prompt[1] == ' ') return 1;
        }
        dll_softpc_test_sleep_milliseconds(20u);
    } while (dll_softpc_test_clock_milliseconds() < deadline);
    return 0;
}

static int integration_dll_softpc_win32_test_package_wait_for_absent_dos_prompt(HANDLE output, DWORD timeout_ms)
{
    lib_u64 deadline = dll_softpc_test_clock_milliseconds() + timeout_ms;
    do {
        if (!integration_dll_softpc_win32_test_package_buffer_contains(output, "A:\\>") &&
            !integration_dll_softpc_win32_test_package_buffer_contains(output, "C:\\>")) return 1;
        dll_softpc_test_sleep_milliseconds(20u);
    } while (dll_softpc_test_clock_milliseconds() < deadline);
    return 0;
}

static int integration_dll_softpc_win32_test_package_wait_debug_prompt(HANDLE output)
{
    lib_u64 deadline = dll_softpc_test_clock_milliseconds() + 5000u;
    do {
        CONSOLE_SCREEN_BUFFER_INFO info;
        COORD position;
        char character;
        DWORD read;
        if (GetConsoleScreenBufferInfo(output, &info) && info.dwCursorPosition.X == 1) {
            position = info.dwCursorPosition;
            position.X = 0;
            if (ReadConsoleOutputCharacterA(output, &character, 1u, position, &read) &&
                read == 1u && character == '-') return 1;
        }
        dll_softpc_test_sleep_milliseconds(20u);
    } while (dll_softpc_test_clock_milliseconds() < deadline);
    return 0;
}

static int integration_dll_softpc_win32_test_package_wait_for_absent_text(HANDLE output, const char *needle,
    DWORD timeout_ms)
{
    lib_u64 deadline = dll_softpc_test_clock_milliseconds() + timeout_ms;
    do {
        if (!integration_dll_softpc_win32_test_package_screen_contains(output, needle)) return 1;
        dll_softpc_test_sleep_milliseconds(20u);
    } while (dll_softpc_test_clock_milliseconds() < deadline);
    return 0;
}

static int integration_dll_softpc_win32_test_package_wait_for_absent_buffer_text(HANDLE output, const char *needle,
    DWORD timeout_ms)
{
    lib_u64 deadline = dll_softpc_test_clock_milliseconds() + timeout_ms;
    do {
        if (!integration_dll_softpc_win32_test_package_buffer_contains(output, needle)) return 1;
        dll_softpc_test_sleep_milliseconds(20u);
    } while (dll_softpc_test_clock_milliseconds() < deadline);
    return 0;
}

typedef struct integration_dll_softpc_win32_test_package_window_probe { DWORD process; HWND window; } integration_dll_softpc_win32_test_package_window_probe;
static BOOL CALLBACK integration_dll_softpc_win32_test_package_find_window(HWND window, LPARAM opaque)
{
    integration_dll_softpc_win32_test_package_window_probe *probe = (integration_dll_softpc_win32_test_package_window_probe *)opaque;
    DWORD process;
    char name[64];
    GetWindowThreadProcessId(window, &process);
    if (process == probe->process && GetClassNameA(window, name, sizeof(name)) &&
        lib_text_compare(name, "LibKvmWindow") == 0) probe->window = window;
    return TRUE;
}

static HWND integration_dll_softpc_win32_test_package_window(DWORD process)
{
    integration_dll_softpc_win32_test_package_window_probe probe = { process, NULL };
    EnumWindows(integration_dll_softpc_win32_test_package_find_window, (LPARAM)&probe);
    return probe.window;
}

static int integration_dll_softpc_win32_test_package_wait_window(DWORD process, const char *state)
{
    lib_u64 deadline = dll_softpc_test_clock_milliseconds() + 10000u;
    HWND observed = NULL;
    int visible = 0;
    char title[128] = { 0 };
    do {
        observed = integration_dll_softpc_win32_test_package_window(process);
        visible = observed != NULL && IsWindowVisible(observed);
        title[0] = '\0';
        if (observed != NULL) GetWindowTextA(observed, title, sizeof(title));
        if (state == NULL && observed == NULL) return 1;
        if (state != NULL && visible && lib_text_find_substring(title, state))
            return SendMessageTimeoutA(observed, WM_NULL, 0, 0,
                SMTO_ABORTIFHUNG, 1000u, NULL) != 0;
        dll_softpc_test_sleep_milliseconds(20u);
    } while (dll_softpc_test_clock_milliseconds() < deadline);
    fprintf(stderr, "package Window timeout: expected=%s exists=%d visible=%d title=%s\n",
        state == NULL ? "absent" : state, observed != NULL, visible, title);
    return 0;
}

/* The Window reads GetKeyState, not the Console record mask. Share only
 * the test child's queue for the chord, without desktop-wide SendInput.
 * Deliver the release before detaching the input queues. */
static int integration_dll_softpc_win32_test_package_window_chord(HWND window, WORD key, WORD scan)
{
    DWORD thread = GetWindowThreadProcessId(window, NULL);
    LPARAM make = ((LPARAM)scan << 16) | 1;
    BYTE keys[256] = { 0 };
    int sent;

    if (!AttachThreadInput(GetCurrentThreadId(), thread, TRUE)) return 0;
    keys[VK_CONTROL] = keys[VK_MENU] = 0x80u;
    sent = SetKeyboardState(keys) &&
        SendMessageTimeoutA(window, WM_KEYDOWN, key, make,
            SMTO_ABORTIFHUNG, 1000u, NULL) &&
        SendMessageTimeoutA(window, WM_KEYUP, key, make | (LPARAM)0xc0000000u,
            SMTO_ABORTIFHUNG, 1000u, NULL);
    AttachThreadInput(GetCurrentThreadId(), thread, FALSE);
    return sent;
}

static int integration_dll_softpc_win32_test_package_wait_bounds(HWND window, const RECT *bounds, LONG frame)
{
    lib_u64 begin = dll_softpc_test_clock_milliseconds();
    RECT actual, client;
    do {
        if (GetWindowRect(window, &actual) && (!bounds || EqualRect(&actual, bounds)) &&
            (GetWindowLongA(window, GWL_STYLE) & (WS_CAPTION | WS_THICKFRAME)) == frame &&
            (frame || (GetClientRect(window, &client) && client.right == bounds->right - bounds->left &&
                client.bottom == bounds->bottom - bounds->top))) {
            fprintf(stderr, "CAF %s %lu ms\n", frame ? "restore" : "fullscreen",
                (unsigned long)(dll_softpc_test_clock_milliseconds() - begin));
            return 1;
        }
        dll_softpc_test_sleep_milliseconds(20u);
    } while (dll_softpc_test_clock_milliseconds() - begin < 5000u);
    return 0;
}

static int integration_dll_softpc_win32_test_package_fullscreen(HWND window)
{
    MONITORINFO monitor = { sizeof(monitor) };
    RECT saved;
    /* A non-default rectangle distinguishes restore from a fresh layout. */
    return GetWindowRect(window, &saved) &&
        SetWindowPos(window, NULL, saved.left + 7, saved.top + 5,
            saved.right - saved.left - 16, saved.bottom - saved.top - 12,
            SWP_NOZORDER | SWP_NOACTIVATE) &&
        GetWindowRect(window, &saved) &&
        GetMonitorInfoA(MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST), &monitor) &&
        integration_dll_softpc_win32_test_package_window_chord(window, 'F', 0x21u) &&
        integration_dll_softpc_win32_test_package_wait_bounds(window, &monitor.rcMonitor, 0) &&
        integration_dll_softpc_win32_test_package_window_chord(window, 'F', 0x21u) &&
        integration_dll_softpc_win32_test_package_wait_bounds(window, &saved, WS_CAPTION | WS_THICKFRAME);
}

static int integration_dll_softpc_win32_test_package_select_window(DWORD process, HANDLE input)
{
    DWORD chord = LEFT_CTRL_PRESSED | LEFT_ALT_PRESSED;
    /* Repeated make, then release. The selection must change only once. */
    return integration_dll_softpc_win32_test_package_send_key_event(input, 'I', 0x17u, 'i', chord, 2u) &&
        integration_dll_softpc_win32_test_package_send_key_event(input, 'I', 0x17u, 0, chord, 0u) &&
        integration_dll_softpc_win32_test_package_wait_window(process, "Running");
}

static int integration_dll_softpc_win32_test_package_debug_execution(HANDLE input, HANDLE output)
{
    /* Disposable RAM only; the surrounding test stops and cold-starts next.
     * Unique IP values prove actual G/T completion through the shipping queue,
     * not an old prompt or a library-only callback. */
    return integration_dll_softpc_win32_test_package_send_text(input, "debug\r") &&
        integration_dll_softpc_win32_test_package_wait_debug_prompt(output) &&
        integration_dll_softpc_win32_test_package_send_text(input, "e 0:500 fa 90 90 90 90 eb fe\r") &&
        integration_dll_softpc_win32_test_package_send_text(input, "g 0:500 0:501\r") &&
        integration_dll_softpc_win32_test_package_wait_for_text(output, "IP=0501", 5000u) &&
        integration_dll_softpc_win32_test_package_send_text(input, "t 2\r") &&
        integration_dll_softpc_win32_test_package_wait_for_text(output, "IP=0503", 5000u) &&
        integration_dll_softpc_win32_test_package_send_text(input, "xw e 504\r") &&
        integration_dll_softpc_win32_test_package_send_text(input, "g\r") &&
        integration_dll_softpc_win32_test_package_wait_for_text(output, "Watch-execute hit: Lin=00000504", 5000u) &&
        integration_dll_softpc_win32_test_package_send_text(input, "xw u\r") &&
        integration_dll_softpc_win32_test_package_wait_for_text(output, "All watch points removed.", 5000u) &&
        integration_dll_softpc_win32_test_package_send_text(input, "q\r");
}

static int integration_dll_softpc_win32_test_package_window_reload(DWORD pid, HANDLE input, HANDLE output)
{
    return integration_dll_softpc_win32_test_package_send_text(input, "save ui-test.spcs\r") &&
        integration_dll_softpc_win32_test_package_wait_for_text(output, "Machine saved and paused.", 15000u) &&
        integration_dll_softpc_win32_test_package_send_text(input, "reset\r") &&
        integration_dll_softpc_win32_test_package_wait_for_text(output, "Machine reset and paused.", 5000u) &&
        integration_dll_softpc_win32_test_package_wait_window(pid, "Paused") &&
        integration_dll_softpc_win32_test_package_send_text(input, "stop\r") &&
        integration_dll_softpc_win32_test_package_wait_window(pid, NULL) &&
        integration_dll_softpc_win32_test_package_send_text(input, "load ui-test.spcs\r") &&
        integration_dll_softpc_win32_test_package_wait_for_text(output, "Machine loaded and paused.", 15000u) &&
        integration_dll_softpc_win32_test_package_send_text(input, "resume\r") &&
        integration_dll_softpc_win32_test_package_wait_window(pid, "Running") &&
        integration_dll_softpc_win32_test_package_send_text(input, "pause\r") &&
        integration_dll_softpc_win32_test_package_wait_window(pid, "Paused");
}

static int integration_dll_softpc_win32_test_package_switch_views(DWORD pid, HANDLE input, HANDLE output)
{
    MONITORINFO monitor = { sizeof(monitor) };
    if (!integration_dll_softpc_win32_test_package_select_window(pid, input)) return 0;
    HWND window = integration_dll_softpc_win32_test_package_window(pid);
    if (!GetMonitorInfoA(MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST), &monitor) ||
        !integration_dll_softpc_win32_test_package_window_chord(window, 'F', 0x21u) ||
        !integration_dll_softpc_win32_test_package_wait_bounds(window, &monitor.rcMonitor, 0) ||
        !integration_dll_softpc_win32_test_package_window_chord(window, 'I', 0x17u) ||
        !integration_dll_softpc_win32_test_package_wait_window(pid, NULL) ||
        !integration_dll_softpc_win32_test_package_wait_for_dos_prompt(output, 5000u)) return 0;
    /* Console consumes CAF without injecting an F or splitting the DOS line. */
    if (!integration_dll_softpc_win32_test_package_send_text(input, "v") ||
        !integration_dll_softpc_win32_test_package_send_key(input, 'F', 0x21u, 'f', LEFT_CTRL_PRESSED | LEFT_ALT_PRESSED) ||
        !integration_dll_softpc_win32_test_package_send_text(input, "er\r") ||
        !integration_dll_softpc_win32_test_package_wait_for_buffer_text(output, "Version", 5000u) ||
        integration_dll_softpc_win32_test_package_window(pid) || !integration_dll_softpc_win32_test_package_select_window(pid, input)) return 0;
    window = integration_dll_softpc_win32_test_package_window(pid);
    return integration_dll_softpc_win32_test_package_wait_bounds(window, &monitor.rcMonitor, 0) &&
        integration_dll_softpc_win32_test_package_window_chord(window, 'F', 0x21u) &&
        integration_dll_softpc_win32_test_package_wait_bounds(window, NULL, WS_CAPTION | WS_THICKFRAME) &&
        integration_dll_softpc_win32_test_package_fullscreen(window);
}

static int integration_dll_softpc_win32_test_package_window_restart(PROCESS_INFORMATION *process, HANDLE input, HANDLE output)
{
    DWORD pid = process->dwProcessId;
    if (!integration_dll_softpc_win32_test_package_switch_views(pid, input, output)) return 0;
    if (!integration_dll_softpc_win32_test_package_send_text(input, "pause\r") ||
        !integration_dll_softpc_win32_test_package_wait_for_text(output, "Machine paused.", 5000u) ||
        !integration_dll_softpc_win32_test_package_wait_window(pid, "Paused")) return 0;
    if (!integration_dll_softpc_win32_test_package_window_reload(pid, input, output)) return 0;
    if (!integration_dll_softpc_win32_test_package_debug_execution(input, output)) return 0;
    if (!integration_dll_softpc_win32_test_package_send_text(input, "stop\r") ||
        !integration_dll_softpc_win32_test_package_wait_for_text(output, "Machine stopped.", 5000u) ||
        !integration_dll_softpc_win32_test_package_wait_window(pid, NULL)) return 0;
    if (!integration_dll_softpc_win32_test_package_send_text(input, "start\r") ||
        !integration_dll_softpc_win32_test_package_wait_for_text(output, "Machine started.", 10000u) ||
        !integration_dll_softpc_win32_test_package_wait_window(pid, "Running")) return 0;
    /* A fresh monitor command proves input has been rearmed after restart. */
    return integration_dll_softpc_win32_test_package_send_text(input, "pause\r") &&
        integration_dll_softpc_win32_test_package_wait_window(pid, "Paused") &&
        integration_dll_softpc_win32_test_package_send_text(input, "resume\r") &&
        integration_dll_softpc_win32_test_package_wait_window(pid, "Running") &&
        SendMessageTimeoutA(integration_dll_softpc_win32_test_package_window(pid), WM_CLOSE, 0, 0, SMTO_ABORTIFHUNG, 1000u, NULL) &&
        integration_dll_softpc_win32_test_package_wait_window(pid, NULL) &&
        integration_dll_softpc_win32_test_package_send_text(input, "resume\r") &&
        integration_dll_softpc_win32_test_package_wait_window(pid, "Running");
}

/* This drives the shipping executable through the same native Console route
 * as the reported failure.  It intentionally does not call the machine API
 * directly: monitor lines, raw CAP recognition, reconciler actions, broker
 * replacement, and the new cold run must all occur in the child package. */
static int integration_dll_softpc_win32_test_prepare_console(HANDLE output)
{
    /* This hidden test-owned Console needs room for an 80x25 raw surface.
     * Narrow desktops can make the inherited font too large. Change only
     * this child's fixture font, never the user's Console or product policy. */
    COORD maximum = GetLargestConsoleWindowSize(output);
    if (maximum.X < 80 || maximum.Y < 25) {
        CONSOLE_FONT_INFOEX font = {0};
        font.cbSize = sizeof(font);
        font.dwFontSize.Y = 8;
        font.FontFamily = FF_MODERN;
        font.FontWeight = FW_NORMAL;
        lib_memory_copy(font.FaceName, L"Consolas", sizeof(L"Consolas"));
        if (!SetCurrentConsoleFontEx(output, FALSE, &font)) return 21;
        maximum = GetLargestConsoleWindowSize(output);
        if (maximum.X < 80 || maximum.Y < 25) return 21;
    }
    if (integration_dll_softpc_win32_test_package_compact_console) {
        SMALL_RECT viewport = {0, 0, 29, 11};
        COORD extent = {30, 12};
        /* Only this test-owned child Console is resized, never the parent. */
        if (!SetConsoleWindowInfo(output, TRUE, &viewport) ||
            !SetConsoleScreenBufferSize(output, extent)) return 19;
    }
    return 0;
}

static int integration_dll_softpc_win32_test_start_monitor(PROCESS_INFORMATION *process, HANDLE input, HANDLE output)
{
    /* First launch includes native audio/host initialization; an online RDP
     * run took over ten seconds before this same child became ready. Give
     * startup its own fixture budget, retaining the exact prompt assertion
     * and the shorter budgets for subsequent machine/UI operations. */
    if (!integration_dll_softpc_win32_test_package_wait_monitor_prompt(output, process->hProcess, 30000u)) return 3;
    if (!integration_dll_softpc_win32_test_package_check_viewport()) return 22;
    /* Exercise the shipping CLI provider, not only the debug library link.
       Entering before start must leave the machine stopped and permit help. */
    if (!integration_dll_softpc_win32_test_package_compact_console && (!integration_dll_softpc_win32_test_package_send_text(input, "debug\r") ||
        !integration_dll_softpc_win32_test_package_wait_debug_prompt(output) ||
        !integration_dll_softpc_win32_test_package_send_text(input, "r\r") ||
        !integration_dll_softpc_win32_test_package_wait_for_text(output, "Machine must be paused", 5000u) ||
        !integration_dll_softpc_win32_test_package_send_text(input, "?\r") ||
        !integration_dll_softpc_win32_test_package_wait_for_text(output, "debug32", 5000u) ||
        !integration_dll_softpc_win32_test_package_send_text(input, "q\r"))) return 17;
    if (!integration_dll_softpc_win32_test_package_send_text(input, "start\r")) return 4;
    return 0;
}

static int integration_dll_softpc_win32_test_restart_console(PROCESS_INFORMATION *process, HANDLE input, HANDLE output)
{
    if (!integration_dll_softpc_win32_test_package_wait_for_dos_prompt(output, 10000u)) return 5;
    /* Guest text takeover requests Console focus. The test owns this
     * Console, so hide it again after that transition; all following input
     * and output assertions use its handles rather than visible pixels. */
    ShowWindow(GetConsoleWindow(), SW_HIDE);
    if (!integration_dll_softpc_win32_test_package_send_text(input, "ver\r") ||
        !integration_dll_softpc_win32_test_package_wait_for_buffer_text(output, "Version", 5000u)) return 14;
    if (!integration_dll_softpc_win32_test_package_send_text(input, "cls\r") ||
        !integration_dll_softpc_win32_test_package_wait_for_absent_buffer_text(output, "Version", 5000u)) return 15;
    if (!integration_dll_softpc_win32_test_package_send_key(input, 'P', 0x19u, 'p',
            LEFT_CTRL_PRESSED | LEFT_ALT_PRESSED)) return 6;
    /* The product attaches the monitor Console only after PAUSED completion;
       the visible proof is its rearmed cooked prompt, not text written while
       the former VM Console was still Current. */
    if (!integration_dll_softpc_win32_test_package_wait_monitor_prompt(output, process->hProcess, 5000u)) return 7;
    /* Debugger column-layout assertions belong to the normal-size route. */
    if (!integration_dll_softpc_win32_test_package_send_text(input, "stop\r")) return 8;
    if (!integration_dll_softpc_win32_test_package_wait_for_text(output, "Machine stopped.", 5000u)) return 9;
    if (!integration_dll_softpc_win32_test_package_send_text(input, "start\r")) return 10;
    /* The Console screen retains its last cells until the new raw renderer
       writes.  Require the former DOS prompt to disappear, then observe the
       fresh boot banner and a newly rendered prompt in that order: otherwise
       a stale first-run prompt would be a false green result. */
    if (!integration_dll_softpc_win32_test_package_wait_for_absent_dos_prompt(output, 5000u)) return 11;
    if (!integration_dll_softpc_win32_test_package_wait_for_buffer_text(output, "Starting MS-DOS", 10000u)) return 12;
    if (!integration_dll_softpc_win32_test_package_wait_for_dos_prompt(output, 10000u)) return 13;
    return 0;
}

static int integration_dll_softpc_win32_test_verify_package_monitor_restart(PROCESS_INFORMATION *process,
    int *out_stage, DWORD *out_error)
{
    HANDLE input = INVALID_HANDLE_VALUE;
    HANDLE output = INVALID_HANDLE_VALUE;
    lib_u64 deadline;
    int stage = 0;

    DWORD attach_error = ERROR_SUCCESS;
    (void)FreeConsole();
    deadline = dll_softpc_test_clock_milliseconds() + 5000u;
    do {
        if (AttachConsole(process->dwProcessId)) { attach_error = ERROR_SUCCESS; break; }
        attach_error = GetLastError();
        if (WaitForSingleObject(process->hProcess, 0u) == WAIT_OBJECT_0)
            break;
        dll_softpc_test_sleep_milliseconds(20u);
    } while (dll_softpc_test_clock_milliseconds() < deadline);
    if (GetConsoleCP() == 0u) {
        *out_error = GetLastError();
        fprintf(stderr, "console attach pid=%lu error=%lu wait=%lu\n", process->dwProcessId,
            attach_error, WaitForSingleObject(process->hProcess, 0u));
        stage = 1;
        goto done;
    }
    /* Hide only our Console, not the child's first KVM ShowWindow call. */
    ShowWindow(GetConsoleWindow(), SW_HIDE);
    input = CreateFileA("CONIN$", GENERIC_READ | GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0u, NULL);
    output = CreateFileA("CONOUT$", GENERIC_READ | GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0u, NULL);
    if (input == INVALID_HANDLE_VALUE || output == INVALID_HANDLE_VALUE) {
        stage = 2; goto done;
    }
    stage = integration_dll_softpc_win32_test_prepare_console(output);
    if (!stage) stage = integration_dll_softpc_win32_test_start_monitor(process, input, output);
    if (!stage) stage = integration_dll_softpc_win32_test_restart_console(process, input, output);
    if (!stage && !integration_dll_softpc_win32_test_package_compact_console) {
        if (!integration_dll_softpc_win32_test_package_window_restart(process, input, output)) stage = 16;
        remove(SOFTPC_PACKAGE_DIRECTORY "/ui-test.spcs");
    }
done:
    *out_stage = stage;
    if (stage) {
        if (stage != 1) *out_error = GetLastError();
        (void)integration_dll_softpc_win32_test_package_buffer_contains(output, "");
    }
    if (input != INVALID_HANDLE_VALUE) CloseHandle(input);
    if (output != INVALID_HANDLE_VALUE) CloseHandle(output);
    (void)FreeConsole();
    return stage == 0;
}

int main(int argc, char **argv)
{
    STARTUPINFOA startup = { sizeof(startup) };
    PROCESS_INFORMATION process = { 0 };
    DWORD wait_result;
    DWORD error = ERROR_SUCCESS;
    int stage = 0;

    integration_dll_softpc_win32_test_package_compact_console = argc == 2 && lib_text_compare(argv[1], "--compact-console") == 0;
    if (argc != 1 && !integration_dll_softpc_win32_test_package_compact_console) return 1;

    if (!integration_dll_softpc_win32_test_verify_fixed_ini()) {
        fputs("softpc-package-smoke: invalid fixed package configuration\n", stderr);
        return 1;
    }
    /* NULL command line is intentional: the package has no CLI surface. */
    /* STARTF_USESHOWWINDOW/SW_HIDE would also hide the first KVM Window.
       The attached test hides only its own Console instead. */
    if (!CreateProcessA(SOFTPC_PACKAGE_EXECUTABLE, NULL, NULL, NULL, FALSE,
            CREATE_NEW_CONSOLE, NULL, SOFTPC_PACKAGE_DIRECTORY, &startup,
            &process)) {
        fprintf(stderr, "softpc-package-smoke: CreateProcess failed: %lu\n",
            (unsigned long)GetLastError());
        return 1;
    }
    if (!integration_dll_softpc_win32_test_verify_package_monitor_restart(&process, &stage, &error)) {
        DWORD child_exit = STILL_ACTIVE;
        (void)GetExitCodeProcess(process.hProcess, &child_exit);
        fprintf(stderr, "softpc-package-smoke: configured monitor pause-stop-start route failed (stage=%d error=%lu)\n",
            stage, (unsigned long)error);
        fprintf(stderr, "softpc-package-smoke: child exit=0x%08lx (0x00000103 means still running)\n",
            (unsigned long)child_exit);
        integration_dll_softpc_win32_test_package_report_last_screen();
        TerminateProcess(process.hProcess, 1u);
        (void)WaitForSingleObject(process.hProcess, 5000u);
        CloseHandle(process.hThread);
        CloseHandle(process.hProcess);
        return 1;
    }
    TerminateProcess(process.hProcess, 0u);
    wait_result = WaitForSingleObject(process.hProcess, 5000u);
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    return wait_result == WAIT_OBJECT_0 ? 0 : 1;
}
