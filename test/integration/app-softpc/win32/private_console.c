#include "../private_console_interface.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

lib_bool integration_app_softpc_test_private_console(int argc, char **argv)
{
    DWORD pid, bytes;
    WCHAR desktop[48];
    HWND window = GetConsoleWindow();
    if (argc == 2 && strcmp(argv[1], "--private-console") == 0 &&
        GetUserObjectInformationW(GetThreadDesktop(GetCurrentThreadId()), UOI_NAME,
            desktop, sizeof(desktop), &bytes) &&
        wcsncmp(desktop, L"SoftPC-test-", 12) == 0 && window && !IsWindowVisible(window) &&
        GetConsoleProcessList(&pid, 1) == 1 && pid == GetCurrentProcessId())
        return LIB_TRUE;
    fprintf(stderr, "Expected an exclusive hidden console on the test desktop.\n");
    return LIB_FALSE;
}
