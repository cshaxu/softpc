#ifndef X86_IBMPC_PRODUCT_H
#define X86_IBMPC_PRODUCT_H

#include "x86-ibmpc/product/entry_interface.h"

lib_status x86_ibmpc_product_command_initialize(x86_ibmpc_product_context *product,
    emulator_session_command_provider *provider);
lib_status x86_ibmpc_product_hotkey_configure(x86_ibmpc_product_context *product);
lib_bool x86_ibmpc_product_hotkey_dispatch(void *context, emulator_session_machine_state state,
    const lib_u8 *identifier, emulator_session_command_result *out);

#endif
