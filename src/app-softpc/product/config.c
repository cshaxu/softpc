#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
#include "config.h"
#include "app-softpc/sb_config_interface.h"
#include "lib/base/process_interface.h"
#include "lib/storage/file_interface.h"

#include <ctype.h>
#include <stdio.h>

static char *app_trim(char *text)
{
    char *end;
    while (isspace((unsigned char)*text)) ++text;
    end = text + lib_text_length(text);
    while (end != text && isspace((unsigned char)end[-1])) --end;
    *end = '\0';
    if (*text == '"' && end > text + 1 && end[-1] == '"') {
        end[-1] = '\0';
        ++text;
    }
    return text;
}

static int app_copy_value(char *target, const char *value)
{
    lib_size length = lib_text_length(value);
    if (length >= SOFTPC_CONFIG_PATH_MAX) return 0;
    lib_memory_copy(target, value, length + 1u);
    return 1;
}

static char *app_find_comment(char *text)
{
    int quoted = 0;

    for (; *text != '\0'; ++text) {
        if (*text == '"') quoted = !quoted;
        else if (!quoted && (*text == '#' || *text == ';')) return text;
    }
    return NULL;
}

static int app_parse_media_mode(const char *value, lib_storage_medium_mode *out)
{
    if (lib_text_compare(value, "readonly") == 0)
        *out = LIB_STORAGE_MEDIUM_READONLY;
    else if (lib_text_compare(value, "direct") == 0)
        *out = LIB_STORAGE_MEDIUM_DIRECT;
    else if (lib_text_compare(value, "overlay") == 0)
        *out = LIB_STORAGE_MEDIUM_OVERLAY;
    else return 0;
    return 1;
}

int app_get_config_path(char *path)
{
    lib_size length;
    const char *suffix;

    if (lib_base_process_executable_directory(path, SOFTPC_CONFIG_PATH_MAX) !=
        LIB_STATUS_OK) return 0;
    length = lib_text_length(path);
    suffix = length != 0u && (path[length - 1u] == '/' || path[length - 1u] == '\\') ?
        "softpc.ini" : "\\softpc.ini";
    if (length + lib_text_length(suffix) + 1u > SOFTPC_CONFIG_PATH_MAX) return 0;
    lib_memory_copy(path + length, suffix, lib_text_length(suffix) + 1u);
    return 1;
}

static int app_path_is_absolute(const char *path)
{
    return path[0] == '/' || path[0] == '\\' ||
        (isalpha((unsigned char)path[0]) && path[1] == ':' &&
            (path[2] == '/' || path[2] == '\\'));
}

int app_resolve_image_path(char *path, const char *config_path)
{
    lib_size prefix, length;
    if (path[0] == '\0' || app_path_is_absolute(path)) return 1;
    prefix = lib_text_length(config_path);
    while (prefix && config_path[prefix - 1] != '\\' && config_path[prefix - 1] != '/')
        --prefix;
    length = lib_text_length(path);
    if (!prefix || prefix + length >= SOFTPC_CONFIG_PATH_MAX) return 0;
    lib_memory_move(path + prefix, path, length + 1u);
    lib_memory_copy(path, config_path, prefix);
    return 1;
}

static int app_sb_setting(lib_u8 *resources, const char *value, const char *standard,
    const char *alternate, lib_u8 flag)
{
    if (lib_text_compare(value, standard) == 0) *resources &= (lib_u8)~flag;
    else if (lib_text_compare(value, alternate) == 0) *resources |= flag;
    else return 0;
    return 1;
}

static int app_parse_flag(const char *value, lib_bool *out)
{
    if ((*value != '0' && *value != '1') || value[1]) return 0;
    *out = *value == '1';
    return 1;
}

static int app_apply_setting(app_startup_config *config, char *line)
{
    char *comment = app_find_comment(line);
    char *key, *value;
    if (comment) *comment = '\0';
    value = lib_text_find_character(line, '=');
    if (!value) return 1;
    *value++ = '\0';
    key = app_trim(line);
    value = app_trim(value);
    if (!*key) return 1;
    if (lib_text_compare(key, "floppy") == 0)
        return app_copy_value(config->floppy_path, value);
    if (lib_text_compare(key, "hard_disk") == 0)
        return app_copy_value(config->hard_disk_path, value);
    if (lib_text_compare(key, "serial_output") == 0)
        return app_copy_value(config->serial_output_path, value);
    if (lib_text_compare(key, "printer_output") == 0)
        return app_copy_value(config->printer_output_path, value);
    if (lib_text_compare(key, "floppy_mode") == 0)
        return app_parse_media_mode(value, &config->floppy_mode);
    if (lib_text_compare(key, "hard_disk_mode") == 0)
        return app_parse_media_mode(value, &config->hard_disk_mode);
    if (lib_text_compare(key, "sb_port") == 0)
        return app_sb_setting(&config->sb_resources, value, "220", "240", SOFTPC_SB_240);
    if (lib_text_compare(key, "sb_irq") == 0)
        return app_sb_setting(&config->sb_resources, value, "5", "7", SOFTPC_SB_IRQ7);
    if (lib_text_compare(key, "sb_dma") == 0)
        return app_sb_setting(&config->sb_resources, value, "1", "3", SOFTPC_SB_DMA3);
    if (lib_text_compare(key, "memory_mb") == 0) {
        char *end;
        long mib = strtol(value, &end, 10);
        if (*end || mib < 1 || mib > 4095) return 0;
        config->memory_bytes = (lib_u32)mib * 1024u * 1024u;
    } else if (lib_text_compare(key, "display") == 0) {
        return lib_text_compare(value, "console") == 0 ||
            lib_text_compare(value, "window") == 0;
    } else if (lib_text_compare(key, "console_control") == 0) {
        return app_parse_flag(value, &config->console_control);
    } else if (lib_text_compare(key, "initial_full_screen") == 0) {
        return app_parse_flag(value, &config->initial_full_screen);
    } else return 0;
    return 1;
}

int app_load_startup_config(const char *path, app_startup_config *config)
{
    void *owned;
    lib_size size;
    char *contents;
    int valid;
    if (lib_storage_file_read_owned(path, 64u * 1024u, &owned, &size) != LIB_STATUS_OK)
        return 0;
    contents = lib_reallocate(owned, size + 1u);
    if (!contents) {
        lib_release(owned);
        return 0;
    }
    valid = lib_memory_find(contents, '\0', size) == NULL;
    contents[size] = '\0';
    /* Split before scanning comments so an '=' never crosses records. */
    for (char *line = contents; valid && line; ) {
        char *next = strpbrk(line, "\r\n");
        if (next) *next++ = '\0';
        valid = app_apply_setting(config, line);
        line = next;
    }
    lib_release(contents);
    return valid;
}

int app_resolve_paths(app_startup_config *config, const char *path)
{
    return app_resolve_image_path(config->floppy_path, path) &&
        app_resolve_image_path(config->hard_disk_path, path) &&
        app_resolve_image_path(config->serial_output_path, path) &&
        app_resolve_image_path(config->printer_output_path, path);
}

lib_status app_startup_compose_ui(const app_startup_config *config,
    ibmpc_product_ui_options *out_ui)
{
    if (config == NULL || out_ui == NULL)
        return LIB_STATUS_INVALID_ARGUMENT;
    *out_ui = (ibmpc_product_ui_options){
        .console_control = config->console_control,
        .kvm.display = config->initial_full_screen ? KVM_TYPES_SESSION_WINDOW : KVM_TYPES_SESSION_CONSOLE,
        .kvm.full_screen = config->initial_full_screen
    };
    return LIB_STATUS_OK;
}
