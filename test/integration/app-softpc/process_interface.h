#ifndef INTEGRATION_APP_SOFTPC_TEST_PROCESS_INTERFACE_H
#define INTEGRATION_APP_SOFTPC_TEST_PROCESS_INTERFACE_H

#include "lib/types/scalar_interface.h"

/* Cumulative process CPU time, including both kernel and user execution. */
lib_bool integration_app_softpc_test_process_cpu_100ns(lib_u64 *ticks);

#endif
