#ifndef DLL_SOFTPC_PRODUCT_COMPOSED_MACHINE_H
#define DLL_SOFTPC_PRODUCT_COMPOSED_MACHINE_H

#include "emulator/product/machine_interface.h"

typedef struct dll_softpc_product_startup_config dll_softpc_product_startup_config;

/* The App keeps its immutable configuration and composes this concrete
 * machine value before Product takes ownership of it. */
lib_status dll_softpc_product_compose_machine(const dll_softpc_product_startup_config *config,
    emulator_product_machine *out_machine);

#endif
