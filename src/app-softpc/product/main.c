#include "config.h"
#include "composed_ui_interface.h"
#include "extensions_interface.h"
#include "composed_machine_interface.h"
#include "ibmpc-product/entry_interface.h"

#include <stdio.h>

int main(int argc, char **argv)
{
    const char *product_name = "Insignia SoftPC";
    char config_path[APP_SOFTPC_PRODUCT_CONFIG_PATH_MAX];
    app_softpc_product_startup_config config = {
        .console_control = 1,
        .floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY,
        .hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY
    };
    ibmpc_product_definition definition = {
        .name = product_name,
        .banner = product_name,
        .build_timestamp = __DATE__ " " __TIME__,
        .configure_extensions = app_softpc_product_configure_extensions
    };
    (void)argv;

    if (argc != 1) {
        fprintf(stderr, "softpcvm: command-line arguments are not supported\n");
        return 2;
    }
    if (!app_softpc_product_get_config_path(config_path)) {
        fprintf(stderr, "softpcvm: cannot determine adjacent softpc.ini path\n");
        return 1;
    }
    if (!app_softpc_product_load_startup_config(config_path, &config)) {
        fprintf(stderr, "softpcvm: cannot read fixed-machine config '%s'\n",
            config_path);
        return 1;
    }
    if (!app_softpc_product_resolve_paths(&config, config_path)) {
        fprintf(stderr, "softpcvm: path in '%s' is too long\n", config_path);
        return 1;
    }
    definition.ui = app_softpc_product_compose_ui(&config);
    if (app_softpc_product_compose_machine(&config, &definition.machine) != LIB_STATUS_OK) {
        fprintf(stderr, "softpcvm: cannot compose machine\n");
        return 1;
    }
    return ibmpc_product_run(&definition);
}
