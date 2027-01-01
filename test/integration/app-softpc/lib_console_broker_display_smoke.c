#include "private_console_interface.h"
#include "../../lib/console-broker/display_interface.h"

int main(int argc, char **argv)
{
    if (!integration_app_softpc_test_private_console(argc, argv)) return 125;
    lib_console_broker_test_display_check();
    lib_console_test_display_shutdown();
    return 0;
}
