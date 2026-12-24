#ifndef X86_IBMPC_PRODUCT_COMMAND_H
#define X86_IBMPC_PRODUCT_COMMAND_H

#include "emulator/product/monitor_interface.h"
#include "emulator/session/session_interface.h"
#include "emulator/machine/machine_interface.h"

/* Emulator lexes Monitor commands once; Apps own their parameter meanings.
 * Session owns monitor admission, prompt timing and lifecycle dispatch; an
 * App extension can only recognize and complete its own command through the
 * copied Emulator result. */
typedef lib_bool (*x86_ibmpc_product_command_extension_submit)(void *context,
    emulator_machine *machine, emulator_session_machine_state state,
    const char *name, const emulator_product_monitor_arguments *arguments,
    emulator_session_command_result *out);

/* Emulator Product recognizes the shared snapshot grammar. The selected App
 * owns the machine image and supplies its already-parsed SAVE/LOAD operation. */
typedef lib_bool (*x86_ibmpc_product_command_snapshot_submit)(void *context,
    emulator_machine *machine, emulator_product_monitor_command command,
    emulator_session_machine_state state, const emulator_product_monitor_arguments *arguments,
    emulator_session_command_result *out);

#endif
