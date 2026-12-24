#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
#include "app-softpc/product/config.h"
#include "app-softpc/product/composed_machine_interface.h"
#include "lib/storage/file_interface.h"
#include "lib/base/process_interface.h"
#include <assert.h>

static const char *input;
static lib_size input_size;
static const char *directory = "C:\\tools";
lib_status lib_base_process_executable_directory(char *output, lib_size capacity)
{
    lib_size size = lib_text_length(directory) + 1u;
    if (size > capacity) return LIB_STATUS_IO_ERROR;
    lib_memory_copy(output, directory, size);
    return LIB_STATUS_OK;
}
lib_status lib_storage_file_read_owned(const char *path, lib_size limit,
    void **bytes, lib_size *count)
{
    (void)path;
    *count = input_size ? input_size : lib_text_length(input);
    if (*count > limit) return LIB_STATUS_LIMIT_EXCEEDED;
    *bytes = lib_allocate(*count ? *count : 1u);
    assert(*bytes != NULL);
    lib_memory_copy(*bytes, input, *count);
    return LIB_STATUS_OK;
}

int main(void)
{
    app_startup_config config = { {0}, {0}, {0}, {0}, 16u * 1024u * 1024u,
        1, LIB_STORAGE_MEDIUM_OVERLAY,
        LIB_STORAGE_MEDIUM_OVERLAY };
    char path[SOFTPC_CONFIG_PATH_MAX] = "disk.img";
    static const char truncated[] = "hard_disk_mode=direct\0\nhard_disk_mode=readonly";
    static char boundary[64u * 1024u + 1u];
    input = "";
    assert(app_load_startup_config(path, &config));
    input = truncated;
    input_size = sizeof(truncated) - 1u;
    assert(!app_load_startup_config(path, &config));
    assert(config.hard_disk_mode == LIB_STORAGE_MEDIUM_OVERLAY);
    lib_memory_set(boundary, '#', sizeof(boundary));
    input = boundary;
    input_size = sizeof(boundary);
    assert(!app_load_startup_config(path, &config));
    --input_size;
    assert(app_load_startup_config(path, &config));
    boundary[input_size - 1u] = '\0';
    assert(!app_load_startup_config(path, &config));
    input_size = 0;
    input = "# comment\r\n; comment\r\nfloppy = \"disk.img\"\r\n"
        "memory_mb=32\ndisplay=window\nconsole_control=0\n"
        "floppy_mode=readonly\nhard_disk_mode=readonly\n";
    assert(app_load_startup_config("unused", &config));
    assert(lib_text_compare(config.floppy_path, "disk.img") == 0);
    assert(config.memory_bytes == 32u * 1024u * 1024u);
    assert(config.sb_resources == 0);
    static const char *const profiles[] = {
        "sb_port=220\nsb_irq=5\nsb_dma=1\n", "sb_port=240\nsb_irq=5\nsb_dma=1\n",
        "sb_port=220\nsb_irq=7\nsb_dma=1\n", "sb_port=240\nsb_irq=7\nsb_dma=1\n",
        "sb_port=220\nsb_irq=5\nsb_dma=3\n", "sb_port=240\nsb_irq=5\nsb_dma=3\n",
        "sb_port=220\nsb_irq=7\nsb_dma=3\n", "sb_port=240\nsb_irq=7\nsb_dma=3\n"
    };
    for (unsigned i = 0; i < 8; ++i) {
        input = profiles[i];
        assert(app_load_startup_config(path, &config) && config.sb_resources == 2 * i);
    }
    emulator_product_machine machine = { .machine = &config };
    assert(softpc_product_compose_machine(&config, &machine) == LIB_STATUS_IO_ERROR);
    assert(machine.machine == NULL);
    input = "sb_port=220\n";
    assert(app_load_startup_config(path, &config) && config.sb_resources == 12);
    input = "sb_irq=5\nsb_dma=1\n";
    assert(app_load_startup_config(path, &config) && config.sb_resources == 0);
    input = "sb_port=260\n";
    assert(!app_load_startup_config(path, &config));
    input = "sb_irq=9\n";
    assert(!app_load_startup_config(path, &config));
    input = "sb_dma=2\n";
    assert(!app_load_startup_config(path, &config));
    ibmpc_product_ui_options ui;
    assert(config.console_control == 0);
    assert(app_startup_compose_ui(&config, &ui) == LIB_STATUS_OK);
    assert(ui.kvm.display == KVM_TYPES_SESSION_CONSOLE && !ui.kvm.full_screen && !ui.console_control);
    assert(config.floppy_mode == LIB_STORAGE_MEDIUM_READONLY);
    assert(config.hard_disk_mode == LIB_STORAGE_MEDIUM_READONLY);
    input = "hard_disk=\"disk#one;two.img\" # comment\n";
    assert(app_load_startup_config("unused", &config));
    assert(lib_text_compare(config.hard_disk_path, "disk#one;two.img") == 0);
    input = "# commented=setting\n; another=setting\n";
    assert(app_load_startup_config("unused", &config));
    input = "floppy_mode=direct\nhard_disk_mode=readonly\ndisplay=console\nconsole_control=1\n";
    assert(app_load_startup_config("unused", &config));
    assert(config.floppy_mode == LIB_STORAGE_MEDIUM_DIRECT);
    assert(config.hard_disk_mode == LIB_STORAGE_MEDIUM_READONLY);
    assert(config.console_control == 1);
    input = "initial_full_screen=1\ndisplay=console\n";
    assert(app_load_startup_config(path, &config));
    assert(app_startup_compose_ui(&config, &ui) == LIB_STATUS_OK);
    assert(ui.kvm.display == KVM_TYPES_SESSION_WINDOW && ui.kvm.full_screen && ui.console_control);
    input = "initial_full_screen=0\n";
    assert(app_load_startup_config(path, &config));
    assert(app_startup_compose_ui(&config, &ui) == LIB_STATUS_OK);
    assert(ui.kvm.display == KVM_TYPES_SESSION_CONSOLE && !ui.kvm.full_screen && ui.console_control);
    input = "initial_full_screen=1\nconsole_control=0\n";
    assert(app_load_startup_config(path, &config));
    assert(app_startup_compose_ui(&config, &ui) == LIB_STATUS_OK);
    assert(ui.kvm.display == KVM_TYPES_SESSION_WINDOW && ui.kvm.full_screen && !ui.console_control);
    input = "initial_full_screen=10";
    assert(!app_load_startup_config(path, &config));
    input = "initial_full_screen=2";
    assert(!app_load_startup_config(path, &config));
    input = "floppy_mode=overlay\nhard_disk_mode=direct\n";
    assert(app_load_startup_config("unused", &config));
    assert(config.floppy_mode == LIB_STORAGE_MEDIUM_OVERLAY);
    assert(config.hard_disk_mode == LIB_STORAGE_MEDIUM_DIRECT);
    input = "floppy_mode=READONLY\n";
    assert(!app_load_startup_config("unused", &config));
    input = "hard_disk_mode=invalid\n";
    assert(!app_load_startup_config("unused", &config));
    input = "media_mode=overlay\n";
    assert(!app_load_startup_config("unused", &config));
    input = "memory_mb=1";
    assert(app_load_startup_config(path, &config) && config.memory_bytes == 0x100000u);
    input = "memory_mb=4095";
    assert(app_load_startup_config(path, &config) && config.memory_bytes == 0xfff00000u);
    input = "memory_mb=4096";
    assert(!app_load_startup_config(path, &config));
    input = "memory_mb=-4294967280";
    assert(!app_load_startup_config(path, &config));
    input = "memory_mb=0";
    assert(!app_load_startup_config("unused", &config));
    input = "display=invalid";
    assert(!app_load_startup_config("unused", &config));
    input = "unknown=1";
    assert(!app_load_startup_config("unused", &config));
    assert(app_resolve_image_path(path, "C:/test/softpc.ini"));
    assert(lib_text_compare(path, "C:/test/disk.img") == 0);
    assert(app_resolve_image_path(path, "D:/else/softpc.ini"));
    assert(lib_text_compare(path, "C:/test/disk.img") == 0);
    path[0] = '\0';
    assert(app_resolve_image_path(path, "no-directory"));
    assert(app_get_config_path(path));
    assert(lib_text_compare(path, "C:\\tools\\softpc.ini") == 0);
    directory = "C:\\";
    assert(app_get_config_path(path));
    assert(lib_text_compare(path, "C:\\softpc.ini") == 0);
    directory = "/";
    assert(app_get_config_path(path));
    assert(lib_text_compare(path, "/softpc.ini") == 0);
    directory = "\\\\server\\share\\";
    assert(app_get_config_path(path));
    assert(lib_text_compare(path, "\\\\server\\share\\softpc.ini") == 0);
    directory = "C:/\xe6\xb5\x8b";
    assert(app_get_config_path(path));
    assert(lib_text_compare(path, "C:/\xe6\xb5\x8b\\softpc.ini") == 0);
    input = "floppy=\xe6\xb5\x8b.img\nserial_output=\xf0\x9f\x8e\xb5.bin\n"
        "printer_output=\xe6\xb5\x8b.bin\n";
    assert(app_load_startup_config(path, &config));
    assert(lib_text_compare(config.floppy_path, "\xe6\xb5\x8b.img") == 0);
    assert(lib_text_compare(config.serial_output_path, "\xf0\x9f\x8e\xb5.bin") == 0);
    assert(lib_text_compare(config.printer_output_path, "\xe6\xb5\x8b.bin") == 0);
    assert(app_resolve_image_path(config.floppy_path, path));
    assert(lib_text_compare(config.floppy_path, "C:/\xe6\xb5\x8b\\\xe6\xb5\x8b.img") == 0);
    input = "floppy=a.img\r\nhard_disk=b.img\nserial_output=c.log\rprinter_output=d.log";
    assert(app_load_startup_config(path, &config));
    assert(app_resolve_paths(&config, "C:/test\\disk/softpc.ini"));
    assert(lib_text_compare(config.floppy_path, "C:/test\\disk/a.img") == 0);
    assert(lib_text_compare(config.hard_disk_path, "C:/test\\disk/b.img") == 0);
    assert(lib_text_compare(config.serial_output_path, "C:/test\\disk/c.log") == 0);
    assert(lib_text_compare(config.printer_output_path, "C:/test\\disk/d.log") == 0);
    input = "memory_mb=64\nhard_disk_mode=readonly\n";
    assert(app_load_startup_config(path, &config));
    machine.driver.context = &config;
    assert(softpc_product_compose_machine(&config, &machine) == LIB_STATUS_NO_MEMORY);
    assert(machine.driver.context == NULL);
    return 0;
}
