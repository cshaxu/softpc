#include "lib/types/file_interface.h"
#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
#include "app-softpc/product/config.h"
#include "app-softpc/product/composed_machine_interface.h"
#include "app-softpc/product/composed_ui_interface.h"
#include "lib/storage/file_interface.h"
#include "lib/base/process_interface.h"
#include <assert.h>

static const char *app_softpc_product_test_input;
static lib_size app_softpc_product_test_input_size;
static const char *app_softpc_product_test_directory = "C:\\tools";
lib_status lib_base_process_executable_directory(char *output, lib_size capacity)
{
    lib_size size = lib_text_length(app_softpc_product_test_directory) + 1u;
    if (size > capacity) return LIB_STATUS_IO_ERROR;
    lib_memory_copy(output, app_softpc_product_test_directory, size);
    return LIB_STATUS_OK;
}
static int app_softpc_product_test_load_input(app_softpc_product_startup_config *config)
{
    const char *path = "config-test.ini";
    lib_size count = app_softpc_product_test_input_size ? app_softpc_product_test_input_size : lib_text_length(app_softpc_product_test_input);
    assert(lib_storage_file_write_all(path, app_softpc_product_test_input, count) == LIB_STATUS_OK);
    int valid = app_softpc_product_load_startup_config(path, config);
    assert(lib_c_remove(path) == 0);
    return valid;
}

int main(void)
{
    app_softpc_product_startup_config config = {
        .memory_bytes = 16u * 1024u * 1024u,
        .console_control = 1,
        .floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY,
        .hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY
    };
    char path[APP_SOFTPC_PRODUCT_CONFIG_PATH_MAX] = "disk.img";
    static const char truncated[] = "hard_disk_mode=direct\0\nhard_disk_mode=readonly";
    static char boundary[64u * 1024u + 1u];
    app_softpc_product_test_input = "";
    assert(app_softpc_product_test_load_input(&config));
    app_softpc_product_test_input = truncated;
    app_softpc_product_test_input_size = sizeof(truncated) - 1u;
    assert(!app_softpc_product_test_load_input(&config));
    assert(config.hard_disk_mode == LIB_STORAGE_MEDIUM_OVERLAY);
    lib_memory_set(boundary, ';', sizeof(boundary));
    app_softpc_product_test_input = boundary;
    app_softpc_product_test_input_size = sizeof(boundary);
    assert(!app_softpc_product_test_load_input(&config));
    --app_softpc_product_test_input_size;
    assert(app_softpc_product_test_load_input(&config));
    boundary[app_softpc_product_test_input_size - 1u] = '\0';
    assert(!app_softpc_product_test_load_input(&config));
    app_softpc_product_test_input_size = 0;
    app_softpc_product_test_input = "; comment\r\n[ media ]\r\nfloppy = \"disk.img\"\r\n"
        "memory_mb=32\ndisplay=window\nconsole_control=0\n"
        "floppy_mode=readonly\nhard_disk_mode=readonly\n";
    assert(app_softpc_product_test_load_input(&config));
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
        app_softpc_product_test_input = profiles[i];
        assert(app_softpc_product_test_load_input(&config) && config.sb_resources == 2 * i);
    }
    emulator_product_machine machine = { .machine = &config };
    assert(app_softpc_product_compose_machine(&config, &machine) == LIB_STATUS_IO_ERROR);
    assert(machine.machine == NULL);
    app_softpc_product_test_input = "sb_port=220\n";
    assert(app_softpc_product_test_load_input(&config) && config.sb_resources == 12);
    app_softpc_product_test_input = "sb_irq=5\nsb_dma=1\n";
    assert(app_softpc_product_test_load_input(&config) && config.sb_resources == 0);
    app_softpc_product_test_input = "sb_port=260\n";
    assert(!app_softpc_product_test_load_input(&config));
    app_softpc_product_test_input = "sb_irq=9\n";
    assert(!app_softpc_product_test_load_input(&config));
    app_softpc_product_test_input = "sb_dma=2\n";
    assert(!app_softpc_product_test_load_input(&config));
    ibmpc_product_ui_options ui;
    assert(config.console_control == 0);
    ui = app_softpc_product_compose_ui(&config);
    assert(ui.kvm.display == KVM_TYPES_SESSION_CONSOLE && !ui.kvm.window.full_screen && !ui.console_control);
    assert(config.floppy_mode == LIB_STORAGE_MEDIUM_READONLY);
    assert(config.hard_disk_mode == LIB_STORAGE_MEDIUM_READONLY);
    app_softpc_product_test_input = "hard_disk=\"disk#one;two.img\"\n";
    assert(app_softpc_product_test_load_input(&config));
    assert(lib_text_compare(config.hard_disk_path, "disk#one;two.img") == 0);
    app_softpc_product_test_input = "; another=setting\nhard_disk=disk#2;three.img\n";
    assert(app_softpc_product_test_load_input(&config));
    assert(lib_text_compare(config.hard_disk_path, "disk#2;three.img") == 0);
    static const char *const invalid[] = {
        "# comment\n", "# commented=setting\n", "hard_disk=\"disk.img\" # comment\n",
        "memory_mb=16 ; comment\n", "[media", "[ ]", "floppy", "=value", "floppy=\"open"
    };
    for (lib_size i = 0; i < sizeof(invalid) / sizeof(invalid[0]); ++i) {
        app_softpc_product_test_input = invalid[i];
        assert(!app_softpc_product_test_load_input(&config));
    }
    app_softpc_product_test_input = "floppy_mode=direct\nhard_disk_mode=readonly\ndisplay=console\nconsole_control=1\n";
    assert(app_softpc_product_test_load_input(&config));
    assert(config.floppy_mode == LIB_STORAGE_MEDIUM_DIRECT);
    assert(config.hard_disk_mode == LIB_STORAGE_MEDIUM_READONLY);
    assert(config.console_control == 1);
    app_softpc_product_test_input = "initial_full_screen=1\ndisplay=console\n";
    assert(app_softpc_product_test_load_input(&config));
    ui = app_softpc_product_compose_ui(&config);
    assert(ui.kvm.display == KVM_TYPES_SESSION_WINDOW && ui.kvm.window.full_screen && ui.console_control);
    app_softpc_product_test_input = "initial_full_screen=0\n";
    assert(app_softpc_product_test_load_input(&config));
    ui = app_softpc_product_compose_ui(&config);
    assert(ui.kvm.display == KVM_TYPES_SESSION_CONSOLE && !ui.kvm.window.full_screen && ui.console_control);
    app_softpc_product_test_input = "initial_full_screen=1\nconsole_control=0\n";
    assert(app_softpc_product_test_load_input(&config));
    ui = app_softpc_product_compose_ui(&config);
    assert(ui.kvm.display == KVM_TYPES_SESSION_WINDOW && ui.kvm.window.full_screen && !ui.console_control);
    app_softpc_product_test_input = "initial_full_screen=10";
    assert(!app_softpc_product_test_load_input(&config));
    app_softpc_product_test_input = "initial_full_screen=2";
    assert(!app_softpc_product_test_load_input(&config));
    app_softpc_product_test_input = "floppy_mode=overlay\nhard_disk_mode=direct\n";
    assert(app_softpc_product_test_load_input(&config));
    assert(config.floppy_mode == LIB_STORAGE_MEDIUM_OVERLAY);
    assert(config.hard_disk_mode == LIB_STORAGE_MEDIUM_DIRECT);
    app_softpc_product_test_input = "floppy_mode=READONLY\n";
    assert(!app_softpc_product_test_load_input(&config));
    app_softpc_product_test_input = "hard_disk_mode=invalid\n";
    assert(!app_softpc_product_test_load_input(&config));
    app_softpc_product_test_input = "media_mode=overlay\n";
    assert(!app_softpc_product_test_load_input(&config));
    app_softpc_product_test_input = "memory_mb=1";
    assert(app_softpc_product_test_load_input(&config) && config.memory_bytes == 0x100000u);
    app_softpc_product_test_input = "memory_mb=4095";
    assert(app_softpc_product_test_load_input(&config) && config.memory_bytes == 0xfff00000u);
    app_softpc_product_test_input = "memory_mb=4096";
    assert(!app_softpc_product_test_load_input(&config));
    app_softpc_product_test_input = "memory_mb=-4294967280";
    assert(!app_softpc_product_test_load_input(&config));
    app_softpc_product_test_input = "memory_mb=0";
    assert(!app_softpc_product_test_load_input(&config));
    app_softpc_product_test_input = "display=invalid";
    assert(!app_softpc_product_test_load_input(&config));
    app_softpc_product_test_input = "hard_disk_mode=Direct";
    assert(!app_softpc_product_test_load_input(&config));
    app_softpc_product_test_input = "unknown=1";
    assert(!app_softpc_product_test_load_input(&config));
    app_softpc_product_startup_config paths = { .floppy_path = "disk.img" };
    assert(app_softpc_product_resolve_paths(&paths, "C:/test/softpc.ini"));
    assert(lib_text_compare(paths.floppy_path, "C:/test/disk.img") == 0);
    assert(app_softpc_product_resolve_paths(&paths, "D:/else/softpc.ini"));
    assert(lib_text_compare(paths.floppy_path, "C:/test/disk.img") == 0);
    paths.floppy_path[0] = 0;
    assert(app_softpc_product_resolve_paths(&paths, "no-directory"));
    lib_memory_set(paths.printer_output_path, 'x', sizeof(paths.printer_output_path) - 1u);
    assert(!app_softpc_product_resolve_paths(&paths, "C:/config"));
    assert(app_softpc_product_get_config_path(path));
    assert(lib_text_compare(path, "C:\\tools\\softpc.ini") == 0);
    app_softpc_product_test_directory = "C:\\";
    assert(app_softpc_product_get_config_path(path));
    assert(lib_text_compare(path, "C:\\softpc.ini") == 0);
    app_softpc_product_test_directory = "/";
    assert(app_softpc_product_get_config_path(path));
    assert(lib_text_compare(path, "/softpc.ini") == 0);
    app_softpc_product_test_directory = "\\\\server\\share\\";
    assert(app_softpc_product_get_config_path(path));
    assert(lib_text_compare(path, "\\\\server\\share\\softpc.ini") == 0);
    app_softpc_product_test_directory = "C:/\xe6\xb5\x8b";
    assert(app_softpc_product_get_config_path(path));
    assert(lib_text_compare(path, "C:/\xe6\xb5\x8b\\softpc.ini") == 0);
    app_softpc_product_test_input = "floppy=\xe6\xb5\x8b.img\nserial_output=\xf0\x9f\x8e\xb5.bin\n"
        "printer_output=\xe6\xb5\x8b.bin\n";
    assert(app_softpc_product_test_load_input(&config));
    assert(lib_text_compare(config.floppy_path, "\xe6\xb5\x8b.img") == 0);
    assert(lib_text_compare(config.serial_output_path, "\xf0\x9f\x8e\xb5.bin") == 0);
    assert(lib_text_compare(config.printer_output_path, "\xe6\xb5\x8b.bin") == 0);
    assert(app_softpc_product_resolve_paths(&config, path));
    assert(lib_text_compare(config.floppy_path, "C:/\xe6\xb5\x8b\\\xe6\xb5\x8b.img") == 0);
    app_softpc_product_test_input = "floppy=a.img\r\nhard_disk=b.img\nserial_output=c.log\rprinter_output=d.log";
    assert(app_softpc_product_test_load_input(&config));
    assert(app_softpc_product_resolve_paths(&config, "C:/test\\disk/softpc.ini"));
    assert(lib_text_compare(config.floppy_path, "C:/test\\disk/a.img") == 0);
    assert(lib_text_compare(config.hard_disk_path, "C:/test\\disk/b.img") == 0);
    assert(lib_text_compare(config.serial_output_path, "C:/test\\disk/c.log") == 0);
    assert(lib_text_compare(config.printer_output_path, "C:/test\\disk/d.log") == 0);
    app_softpc_product_test_input = "memory_mb=64\nhard_disk_mode=readonly\n";
    assert(app_softpc_product_test_load_input(&config));
    machine.driver.context = &config;
    assert(app_softpc_product_compose_machine(&config, &machine) == LIB_STATUS_NO_MEMORY);
    assert(machine.driver.context == NULL);
    return 0;
}
