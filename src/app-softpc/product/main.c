#include "config_interface.h"
#include "extensions_interface.h"
#include "composed_machine_interface.h"
#include "ibmpc-product/entry_interface.h"
#include "lib/types/file_interface.h"

static lib_status app_softpc_product_configure(void *context, emulator_machine *machine,
    emulator_session_command_provider *command, kvm_base_hotkey_registry *hotkeys)
{
    ibmpc_product_context *product = context;
    ibmpc_product_extensions extensions = app_softpc_product_extensions();
    lib_status status = ibmpc_product_initialize(product, machine, &extensions, command);
    if (status == LIB_STATUS_OK) *hotkeys = product->hotkey.registry;
    return status;
}

static void app_softpc_product_unconfigure(void *context)
{
    ibmpc_product_dispose(context);
}

static lib_i32 app_softpc_product_launch(const nxvm_backend_request *request)
{
    const nxvm_backend_product *product = request->product;
    ibmpc_product_context context = {0};
    emulator_product_machine machine;
    app_softpc_product_startup_config config = {
        .floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY,
        .hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY
    };
    if (request->argc != 1) {
        lib_c_fprintf(lib_c_stderr, "softpc: command-line arguments are not supported\n");
        return 2;
    }
    if (!app_softpc_product_load_startup_config(request, &config) ||
        !app_softpc_product_resolve_paths(&config, request->directory)) {
        lib_c_fprintf(lib_c_stderr, "softpc: invalid [softpc] settings in '%snxvm.ini'\n", request->directory);
        return 1;
    }
    if (app_softpc_product_compose_machine(&config, &machine) != LIB_STATUS_OK) {
        lib_c_fprintf(lib_c_stderr, "softpc: cannot compose machine\n");
        return 1;
    }
    return product->run(product->host, &(nxvm_backend_definition){
        .machine = &machine, .context = &context,
        .configure = app_softpc_product_configure,
        .unconfigure = app_softpc_product_unconfigure
    });
}

NXVM_BACKEND_DEFINE("Insignia SoftPC", app_softpc_product_launch)
