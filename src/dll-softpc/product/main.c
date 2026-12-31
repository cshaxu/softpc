#include "config_interface.h"
#include "composed_ui_interface.h"
#include "extensions_interface.h"
#include "composed_machine_interface.h"
#include "ibmpc-product/entry_interface.h"

#include <stdio.h>

static lib_i32 dll_softpc_product_launch(const nxvm_backend_request *request)
{
    const nxvm_backend_product *product = request->product;
    dll_softpc_product_binding binding = {.product = product};
    dll_softpc_product_startup_config config = {
        .floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY,
        .hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY
    };
    ibmpc_product_definition definition = {
        .name = product->name,
        .banner = product->banner,
        .build_timestamp = product->build_timestamp,
        .configure_extensions = dll_softpc_product_configure_extensions
    };
    if (request->argc != 1) {
        fprintf(stderr, "softpc: command-line arguments are not supported\n");
        return 2;
    }
    if (!dll_softpc_product_load_startup_config(request, &config) ||
        !dll_softpc_product_resolve_paths(&config, request->ini_path)) {
        fprintf(stderr, "softpc: invalid [softpc] settings in '%s'\n", request->ini_path);
        return 1;
    }
    definition.ui = dll_softpc_product_compose_ui(&config);
    if (dll_softpc_product_compose_machine(&config, &binding, &definition.machine) != LIB_STATUS_OK) {
        fprintf(stderr, "softpc: cannot compose machine\n");
        return 1;
    }
    return ibmpc_product_run(&definition);
}

NXVM_BACKEND_DEFINE("Insignia SoftPC", dll_softpc_product_launch)
