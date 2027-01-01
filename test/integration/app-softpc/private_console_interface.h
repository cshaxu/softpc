#ifndef INTEGRATION_APP_SOFTPC_TEST_PRIVATE_CONSOLE_INTERFACE_H
#define INTEGRATION_APP_SOFTPC_TEST_PRIVATE_CONSOLE_INTERFACE_H

#include "lib/types/scalar_interface.h"

/* Check launcher isolation before touching any console state. */
lib_bool integration_app_softpc_test_private_console(int argc, char **argv);

#endif
