#ifndef APP_SOFTPC_TEST_FIXTURE_CLEANUP_H
#define APP_SOFTPC_TEST_FIXTURE_CLEANUP_H

/* App tests may remove an image only after their machine/runtime has been
 * destroyed. Windows filters can retain a closed handle briefly. */
#include "fixture_time_interface.h"
#include "lib/types/file_interface.h"

static lib_i32 app_softpc_test_remove_image(const char *path)
{
    lib_u64 deadline = app_softpc_test_clock_milliseconds() + 1000u;
    do {
        if (lib_c_remove(path) == 0) return 1;
        app_softpc_test_sleep_milliseconds(10u);
    } while (app_softpc_test_clock_milliseconds() < deadline);
    return 0;
}

#endif
