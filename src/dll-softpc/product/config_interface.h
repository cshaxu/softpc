#ifndef DLL_SOFTPC_PRODUCT_CONFIG_INTERFACE_H
#define DLL_SOFTPC_PRODUCT_CONFIG_INTERFACE_H

#include "lib/storage/mode_interface.h"
#include "nxvm_backend_interface.h"

#define DLL_SOFTPC_PRODUCT_CONFIG_PATH_MAX 1024u

typedef struct dll_softpc_product_startup_config {
    char floppy_path[DLL_SOFTPC_PRODUCT_CONFIG_PATH_MAX];
    char hard_disk_path[DLL_SOFTPC_PRODUCT_CONFIG_PATH_MAX];
    char serial_output_path[DLL_SOFTPC_PRODUCT_CONFIG_PATH_MAX];
    char printer_output_path[DLL_SOFTPC_PRODUCT_CONFIG_PATH_MAX];
    lib_u32 memory_bytes;
    lib_bool console_control;
    lib_storage_medium_mode floppy_mode;
    lib_storage_medium_mode hard_disk_mode;
    lib_u8 sb_resources;
    lib_bool initial_full_screen;
} dll_softpc_product_startup_config;

int dll_softpc_product_resolve_paths(dll_softpc_product_startup_config *config, const char *path);
int dll_softpc_product_load_startup_config(const nxvm_backend_request *request, dll_softpc_product_startup_config *config);

#endif
