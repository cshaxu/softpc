#ifndef SOFTPC_PRODUCT_EXTENSIONS_H
#define SOFTPC_PRODUCT_EXTENSIONS_H

#include "ibmpc-product/entry_interface.h"

lib_status softpc_product_configure_extensions(emulator_product_machine *machine,
    ibmpc_product_extensions *out_extensions);

#endif
