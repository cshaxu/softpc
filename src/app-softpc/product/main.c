#include "config.h"
#include "extensions_interface.h"
#include "composed_machine_interface.h"
#include "x86-ibmpc/product/entry_interface.h"

#include <stdio.h>

int main(int argc, char **argv)
{
    const char *product_name = "Insignia SoftPC";
    char config_path[SOFTPC_CONFIG_PATH_MAX];
    app_startup_config config = {
        .console_control = 1,
        .floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY,
        .hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY
    };
    x86_ibmpc_product_definition definition = {
        .name = product_name,
        .banner = product_name,
        .build_timestamp = __DATE__ " " __TIME__,
        .configure_extensions = softpc_product_configure_extensions
    };
    (void)argv;

    if (argc != 1) {
        fprintf(stderr, "softpcvm: command-line arguments are not supported\n");
        return 2;
    }
    if (!app_get_config_path(config_path)) {
        fprintf(stderr, "softpcvm: cannot determine adjacent softpc.ini path\n");
        return 1;
    }
    if (!app_load_startup_config(config_path, &config)) {
        fprintf(stderr, "softpcvm: cannot read fixed-machine config '%s'\n",
            config_path);
        return 1;
    }
    if (!app_resolve_paths(&config, config_path)) {
        fprintf(stderr, "softpcvm: path in '%s' is too long\n", config_path);
        return 1;
    }
    if (app_startup_compose_ui(&config, &definition.ui) != LIB_STATUS_OK ||
        softpc_product_compose_machine(&config, &definition.machine) != LIB_STATUS_OK) {
        fprintf(stderr, "softpcvm: cannot compose machine\n");
        return 1;
    }
    return x86_ibmpc_product_run(&definition);
}
