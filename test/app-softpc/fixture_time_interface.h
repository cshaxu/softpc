#ifndef APP_SOFTPC_TEST_FIXTURE_TIME_H
#define APP_SOFTPC_TEST_FIXTURE_TIME_H

#include "lib/types/test_interface.h"
#include "lib/base/clock_interface.h"
#include "lib/base/sync_interface.h"

static lib_u64 app_softpc_test_clock_milliseconds(void)
{
    lib_u64 milliseconds = 0u;
    lib_status status = lib_base_clock_milliseconds(&milliseconds);
    lib_test_assert(status == LIB_STATUS_OK);
    return milliseconds;
}

static void app_softpc_test_sleep_milliseconds(lib_u32 milliseconds)
{
    lib_base_sync_sleep_milliseconds(milliseconds);
}

#endif
