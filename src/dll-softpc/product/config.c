#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
#include "config_interface.h"
#include "dll-softpc/sb_config_interface.h"
#include "lib/base/process_interface.h"

static int dll_softpc_product_copy_value(char *target, const char *value)
{
    lib_size length = lib_text_length(value);
    if (length >= DLL_SOFTPC_PRODUCT_CONFIG_PATH_MAX) return 0;
    lib_memory_copy(target, value, length + 1u);
    return 1;
}

static int dll_softpc_product_sb_setting(lib_u8 *resources, const char *value, const char *standard,
    const char *alternate, lib_u8 flag)
{
    if (lib_text_compare(value, standard) == 0) *resources &= (lib_u8)~flag;
    else if (lib_text_compare(value, alternate) == 0) *resources |= flag;
    else return 0;
    return 1;
}

static int dll_softpc_product_apply_setting(dll_softpc_product_startup_config *config, const char *key, const char *value)
{
    if (lib_text_compare(key, "floppy_disk0") == 0)
        return dll_softpc_product_copy_value(config->floppy_path, value);
    if (lib_text_compare(key, "fixed_disk0") == 0)
        return dll_softpc_product_copy_value(config->hard_disk_path, value);
    if (lib_text_compare(key, "serial_output") == 0)
        return dll_softpc_product_copy_value(config->serial_output_path, value);
    if (lib_text_compare(key, "printer_output") == 0)
        return dll_softpc_product_copy_value(config->printer_output_path, value);
    if (lib_text_compare(key, "floppy_disk0_mode") == 0)
        return lib_storage_mode_parse(value, LIB_FALSE, &config->floppy_mode);
    if (lib_text_compare(key, "fixed_disk0_mode") == 0)
        return lib_storage_mode_parse(value, LIB_FALSE, &config->hard_disk_mode);
    if (lib_text_compare(key, "sb_port") == 0)
        return dll_softpc_product_sb_setting(&config->sb_resources, value, "220", "240", SOFTPC_SB_240);
    if (lib_text_compare(key, "sb_irq") == 0)
        return dll_softpc_product_sb_setting(&config->sb_resources, value, "5", "7", SOFTPC_SB_IRQ7);
    if (lib_text_compare(key, "sb_dma") == 0)
        return dll_softpc_product_sb_setting(&config->sb_resources, value, "1", "3", SOFTPC_SB_DMA3);
    if (lib_text_compare(key, "memory_kib") == 0) {
        char *end;
        long kib = strtol(value, &end, 10);
        if (*end || kib < 1024 || kib > 4095 * 1024 || kib % 1024) return 0;
        config->memory_bytes = (lib_u32)kib * 1024u;
        return 1;
    }
    return 0;
}

int dll_softpc_product_load_startup_config(const nxvm_backend_request *request,
    dll_softpc_product_startup_config *config)
{
    config->console_control = request->console_control == 1;
    config->initial_full_screen = request->initial_full_screen == 1;
    for (lib_size i = 0; i < request->count; ++i) {
        const nxvm_backend_pair *pair = &request->pairs[i];
        if (pair->key && !lib_text_compare(pair->section, "softpc") &&
            !dll_softpc_product_apply_setting(config, pair->key, pair->value))
            return 0;
    }
    return 1;
}

int dll_softpc_product_resolve_paths(dll_softpc_product_startup_config *config, const char *path)
{
    char *paths[] = { config->floppy_path, config->hard_disk_path,
        config->serial_output_path, config->printer_output_path };
    for (lib_size i = 0; i < sizeof(paths) / sizeof(paths[0]); ++i) {
        if (!lib_base_process_resolve(paths[i], DLL_SOFTPC_PRODUCT_CONFIG_PATH_MAX, path)) return 0;
    }
    return 1;
}
