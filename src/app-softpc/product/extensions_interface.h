#ifndef SOFTPC_PRODUCT_EXTENSIONS_H
#define SOFTPC_PRODUCT_EXTENSIONS_H

#include "emulator/product/machine_interface.h"
#include "ibmpc-product/extensions_interface.h"

lib_status softpc_product_configure_extensions(const emulator_product_machine *machine,
    ibmpc_product_extensions *out_extensions);

#endif
