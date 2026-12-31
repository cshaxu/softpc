#ifndef DLL_SOFTPC_PRODUCT_COMPOSED_MACHINE_H
#define DLL_SOFTPC_PRODUCT_COMPOSED_MACHINE_H

#include "emulator/product/machine_interface.h"
#include "nxvm_backend_interface.h"

typedef struct dll_softpc_product_binding {
    const nxvm_backend_product *product;
    struct dll_softpc_machine_vm_driver *driver;
} dll_softpc_product_binding;

typedef struct dll_softpc_product_startup_config dll_softpc_product_startup_config;

/* The App keeps its immutable configuration and composes this concrete
 * machine value before Product takes ownership of it. */
lib_status dll_softpc_product_compose_machine(const dll_softpc_product_startup_config *config,
    dll_softpc_product_binding *binding, emulator_product_machine *out_machine);

#endif
