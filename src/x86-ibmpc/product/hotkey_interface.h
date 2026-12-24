#ifndef X86_IBMPC_PRODUCT_HOTKEY_H
#define X86_IBMPC_PRODUCT_HOTKEY_H

#include "emulator/machine/machine_interface.h"
#include "emulator/session/session_interface.h"
#include "emulator/product/monitor_interface.h"
#include "kvm/base/hotkey_interface.h"

typedef struct x86_ibmpc_product_hotkey {
    emulator_product_help_row help;
    /* A zero key describes an existing App-owned input path. */
    kvm_hotkey_registration registration;
} x86_ibmpc_product_hotkey;

typedef lib_bool (*x86_ibmpc_product_hotkey_submit)(void *context,
    emulator_machine *machine, emulator_session_machine_state state,
    const char *identifier, emulator_session_command_result *out);

/* Standalone PC key sequences. The caller owns Pause and its own extensions. */
lib_bool x86_ibmpc_product_hotkey_handle(emulator_machine *machine,
    emulator_session_machine_state state, const lib_u8 *identifier,
    emulator_session_command_result *out_result);

#endif
