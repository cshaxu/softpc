#ifndef DLL_SOFTPC_PRODUCT_COMPOSED_UI_H
#define DLL_SOFTPC_PRODUCT_COMPOSED_UI_H

#include "dll-softpc/product/config_interface.h"
#include "ibmpc-product/ui_interface.h"

static inline ibmpc_product_ui_options dll_softpc_product_compose_ui(const dll_softpc_product_startup_config *config)
{
    return (ibmpc_product_ui_options){
        .console_control = config->console_control,
        .kvm = {
            .display = config->initial_full_screen ? KVM_TYPES_SESSION_WINDOW : KVM_TYPES_SESSION_CONSOLE,
            .window.full_screen = config->initial_full_screen
        }
    };
}

#endif
