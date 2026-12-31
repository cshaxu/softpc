#include <assert.h>
#include "machine/machine_interface.h"
#include "../fixture_floppy_interface.h"
#include "../compat/text_console_probe_interface.h"

int main(void)
{
    const char *path = "softpc-text-console-compat.img";
    app_softpc_machine_options options = { path, NULL };
    app_softpc_machine *machine = NULL;

    /* Binding requests the original full repaint, so use the actual Machine
       initialization owner rather than duplicating its C-VID setup here. */
    app_softpc_test_blank_image(path, 1474560L);
    assert(app_softpc_machine_create(&options, &machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    app_softpc_compat_test_probe_text_console();
    app_softpc_machine_destroy(machine);
    assert(remove(path) == 0);
    return 0;
}
