#ifndef IBMPC_PRODUCT_H
#define IBMPC_PRODUCT_H

#include "ibmpc-product/entry_interface.h"

lib_status ibmpc_product_command_initialize(ibmpc_product_context *product,
    emulator_session_command_provider *provider);
lib_status ibmpc_product_hotkey_configure(ibmpc_product_context *product);
lib_bool ibmpc_product_hotkey_dispatch(void *context, emulator_session_machine_state state,
    const lib_u8 *identifier, emulator_session_command_result *out);

#endif
