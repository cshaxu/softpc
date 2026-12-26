#include "../process_interface.h"
#include <windows.h>

lib_bool integration_app_softpc_test_process_cpu_100ns(lib_u64 *ticks)
{
    FILETIME created, exited, kernel, user;

    if (!GetProcessTimes(GetCurrentProcess(), &created, &exited, &kernel, &user))
        return LIB_FALSE;
    *ticks = (((lib_u64)kernel.dwHighDateTime << 32) | kernel.dwLowDateTime) +
        (((lib_u64)user.dwHighDateTime << 32) | user.dwLowDateTime);
    return LIB_TRUE;
}
