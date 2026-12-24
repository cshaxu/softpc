#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
#include "config.h"
#include "app-softpc/sb_config_interface.h"
#include "lib/base/process_interface.h"
#include "lib/storage/file_interface.h"
#include "lib/ini/ini_interface.h"
#include <stdio.h>

static int app_softpc_product_copy_value(char *target, const char *value)
{
    lib_size length = lib_text_length(value);
    if (length >= APP_SOFTPC_PRODUCT_CONFIG_PATH_MAX) return 0;
    lib_memory_copy(target, value, length + 1u);
    return 1;
}

int app_softpc_product_get_config_path(char *path)
{
    return lib_base_process_adjacent(path, APP_SOFTPC_PRODUCT_CONFIG_PATH_MAX, "softpc.ini") == LIB_STATUS_OK;
}

static int app_softpc_product_sb_setting(lib_u8 *resources, const char *value, const char *standard,
    const char *alternate, lib_u8 flag)
{
    if (lib_text_compare(value, standard) == 0) *resources &= (lib_u8)~flag;
    else if (lib_text_compare(value, alternate) == 0) *resources |= flag;
    else return 0;
    return 1;
}

static int app_softpc_product_parse_flag(const char *value, lib_bool *out)
{
    if ((*value != '0' && *value != '1') || value[1]) return 0;
    *out = *value == '1';
    return 1;
}

static int app_softpc_product_apply_setting(app_softpc_product_startup_config *config, const char *key, const char *value)
{
    if (lib_text_compare(key, "floppy") == 0)
        return app_softpc_product_copy_value(config->floppy_path, value);
    if (lib_text_compare(key, "hard_disk") == 0)
        return app_softpc_product_copy_value(config->hard_disk_path, value);
    if (lib_text_compare(key, "serial_output") == 0)
        return app_softpc_product_copy_value(config->serial_output_path, value);
    if (lib_text_compare(key, "printer_output") == 0)
        return app_softpc_product_copy_value(config->printer_output_path, value);
    if (lib_text_compare(key, "floppy_mode") == 0)
        return lib_storage_mode_parse(value, LIB_FALSE, &config->floppy_mode);
    if (lib_text_compare(key, "hard_disk_mode") == 0)
        return lib_storage_mode_parse(value, LIB_FALSE, &config->hard_disk_mode);
    if (lib_text_compare(key, "sb_port") == 0)
        return app_softpc_product_sb_setting(&config->sb_resources, value, "220", "240", SOFTPC_SB_240);
    if (lib_text_compare(key, "sb_irq") == 0)
        return app_softpc_product_sb_setting(&config->sb_resources, value, "5", "7", SOFTPC_SB_IRQ7);
    if (lib_text_compare(key, "sb_dma") == 0)
        return app_softpc_product_sb_setting(&config->sb_resources, value, "1", "3", SOFTPC_SB_DMA3);
    if (lib_text_compare(key, "memory_mb") == 0) {
        char *end;
        long mib = strtol(value, &end, 10);
        if (*end || mib < 1 || mib > 4095) return 0;
        config->memory_bytes = (lib_u32)mib * 1024u * 1024u;
    } else if (lib_text_compare(key, "display") == 0) {
        return lib_text_compare(value, "console") == 0 ||
            lib_text_compare(value, "window") == 0;
    } else if (lib_text_compare(key, "console_control") == 0) {
        return app_softpc_product_parse_flag(value, &config->console_control);
    } else if (lib_text_compare(key, "initial_full_screen") == 0) {
        return app_softpc_product_parse_flag(value, &config->initial_full_screen);
    } else return 0;
    return 1;
}

int app_softpc_product_load_startup_config(const char *path, app_softpc_product_startup_config *config)
{
    char *contents;
    const char *key, *value;
    int valid = 1;
    if (lib_storage_file_read_text(path, 64u * 1024u, &contents) != LIB_STATUS_OK)
        return 0;
    char *cursor = contents;
    lib_ini_kind kind;
    while (valid && (kind = lib_ini_next(&cursor, &key, &value)) != LIB_INI_END) {
        if (kind != LIB_INI_SECTION)
            valid = kind == LIB_INI_PAIR && app_softpc_product_apply_setting(config, key, value);
    }
    lib_release(contents);
    return valid;
}

int app_softpc_product_resolve_paths(app_softpc_product_startup_config *config, const char *path)
{
    char *paths[] = { config->floppy_path, config->hard_disk_path,
        config->serial_output_path, config->printer_output_path };
    for (lib_size i = 0; i < sizeof(paths) / sizeof(paths[0]); ++i) {
        if (!lib_base_process_resolve(paths[i], APP_SOFTPC_PRODUCT_CONFIG_PATH_MAX, path)) return 0;
    }
    return 1;
}
