#ifndef APP_SOFTPC_PRODUCT_EXTENSIONS_H
#define APP_SOFTPC_PRODUCT_EXTENSIONS_H

#include "emulator/product/machine_interface.h"
#include "ibmpc-product/extensions_interface.h"

/* Entry supplies writable extension storage. */
lib_status app_softpc_product_configure_extensions(const emulator_product_machine *machine,
    ibmpc_product_extensions *out_extensions);

#endif
