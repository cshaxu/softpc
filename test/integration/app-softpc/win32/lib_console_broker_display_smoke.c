#include "../../../lib/console-broker/display_interface.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
    DWORD pid;
    if (argc != 2 || strcmp(argv[1], "--private-console") != 0 ||
        !GetConsoleWindow() || GetConsoleProcessList(&pid, 1) != 1 || pid != GetCurrentProcessId()) {
        fprintf(stderr, "Broker display requires a private console from the desktop launcher.\n");
        return 125;
    }
    lib_console_broker_test_display_check();
    lib_console_test_display_shutdown();
    return 0;
}
