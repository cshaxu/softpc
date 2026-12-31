/* Run one registered desktop test without switching the user's input desktop. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

static int desktop_error(const char *operation)
{
    fprintf(stderr, "integration-desktop: %s failed (%lu)\n", operation, GetLastError());
    return 125;
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "usage: %s program [arguments...]\n", argv[0]);
        return 125;
    }

    /* The launcher is the only job handle owner. Let process exit close
       it so a CTest timeout also takes down descendants of the test. */
    HANDLE job = CreateJobObjectW(NULL, NULL);
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits = {0};
    limits.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
    if (!job || !SetInformationJobObject(job, JobObjectExtendedLimitInformation, &limits, sizeof(limits)) ||
        !AssignProcessToJobObject(job, GetCurrentProcess()))
        return desktop_error("test job");

    wchar_t name[48];
    swprintf(name, 48, L"SoftPC-test-%lu", GetCurrentProcessId());
    HDESK desktop = CreateDesktopW(name, NULL, NULL, 0, GENERIC_ALL, NULL);
    if (!desktop || !SetThreadDesktop(desktop)) return desktop_error("private desktop");

    /* The first focused thread owns desktop text-service activation.
       Keep it alive here so closing a guest window never waits for it. */
    HWND input = CreateWindowW(L"EDIT", L"", WS_POPUP, 0, 0, 0, 0, NULL, NULL, NULL, NULL);
    if (!input) return desktop_error("input window");
    SetFocus(input);

    /* Only remove our own image name. Preserve CTest's Unicode quoting. */
    const wchar_t *line = GetCommandLineW();
    line = *line == L'"' ? wcschr(line + 1, L'"') + 1 : line + wcscspn(line, L" \t");
    wchar_t *command = _wcsdup(line + wcsspn(line, L" \t"));
    if (!command) return 125;
    STARTUPINFOW startup = {0};
    startup.cb = sizeof(startup);
    startup.lpDesktop = name;
    startup.dwFlags = STARTF_USESTDHANDLES;
    DWORD flags = CREATE_NO_WINDOW;
    if (argc == 3 && strcmp(argv[2], "--private-console") == 0) {
        flags = CREATE_NEW_CONSOLE;
        startup.dwFlags |= STARTF_USESHOWWINDOW;
        startup.wShowWindow = SW_HIDE;
    }
    startup.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    startup.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    startup.hStdError = GetStdHandle(STD_ERROR_HANDLE);
    PROCESS_INFORMATION child;
    if (!CreateProcessW(NULL, command, NULL, NULL, TRUE, flags, NULL, NULL, &startup, &child))
        return desktop_error("CreateProcess");
    free(command);
    CloseHandle(child.hThread);
    DWORD wait, code;
    while ((wait = MsgWaitForMultipleObjects(1, &child.hProcess, FALSE, INFINITE,
            QS_ALLINPUT)) == WAIT_OBJECT_0 + 1) {
        MSG message;
        while (PeekMessageW(&message, NULL, 0, 0, PM_REMOVE)) DispatchMessageW(&message);
    }
    if (wait != WAIT_OBJECT_0 || !GetExitCodeProcess(child.hProcess, &code))
        return desktop_error("wait");
    CloseHandle(child.hProcess);
    /* The launcher owns the hidden window and desktop until process exit. */
    return (int)code;
}
