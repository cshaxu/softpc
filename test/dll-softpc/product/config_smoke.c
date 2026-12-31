#include "lib/types/file_interface.h"
#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
#include "dll-softpc/product/config_interface.h"
#include "dll-softpc/product/composed_machine_interface.h"
#include "dll-softpc/product/composed_ui_interface.h"
#include "lib/storage/file_interface.h"
#include "lib/base/process_interface.h"
#include "lib/ini/ini_interface.h"
#include <assert.h>

static const char *dll_softpc_product_test_input;
static lib_size dll_softpc_product_test_input_size;
static const char *dll_softpc_product_test_directory = "C:\\tools";
lib_status lib_base_process_executable_directory(char *output, lib_size capacity)
{
    lib_size size = lib_text_length(dll_softpc_product_test_directory) + 1u;
    if (size > capacity) return LIB_STATUS_IO_ERROR;
    lib_memory_copy(output, dll_softpc_product_test_directory, size);
    return LIB_STATUS_OK;
}
static int dll_softpc_product_test_load_input(dll_softpc_product_startup_config *config)
{
    const char *path = "config-test.ini";
    lib_size count = dll_softpc_product_test_input_size ? dll_softpc_product_test_input_size : lib_text_length(dll_softpc_product_test_input);
    assert(lib_storage_file_write_all(path, dll_softpc_product_test_input, count) == LIB_STATUS_OK);
    char *document;
    lib_status status = lib_storage_file_read_text(path, 64u * 1024u, &document);
    assert(lib_c_remove(path) == 0);
    if (status != LIB_STATUS_OK) return 0;
    char *cursor = document;
    const char *key, *value;
    nxvm_backend_pair pairs[16] = {{"other", "unknown", "ignored"}, {"softpc", NULL, NULL}};
    nxvm_backend_request request = {.pairs = pairs, .count = 2,
        .console_control = config->console_control, .initial_full_screen = config->initial_full_screen};
    lib_ini_kind kind;
    while ((kind = lib_ini_next(&cursor, &key, &value)) == LIB_INI_PAIR) {
        assert(request.count < 16);
        pairs[request.count++] = (nxvm_backend_pair){"softpc", key, value};
    }
    int valid = kind == LIB_INI_END && dll_softpc_product_load_startup_config(&request, config);
    lib_release(document);
    return valid;
}

int main(void)
{
    dll_softpc_product_startup_config config = {
        .memory_bytes = 16u * 1024u * 1024u,
        .console_control = 0,
        .floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY,
        .hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY
    };
    char path[DLL_SOFTPC_PRODUCT_CONFIG_PATH_MAX] = "disk.img";
    static const char truncated[] = "fixed_disk0_mode=direct\0\nfixed_disk0_mode=readonly";
    static char boundary[64u * 1024u + 1u];
    dll_softpc_product_test_input = "";
    assert(dll_softpc_product_test_load_input(&config));
    dll_softpc_product_test_input = truncated;
    dll_softpc_product_test_input_size = sizeof(truncated) - 1u;
    assert(!dll_softpc_product_test_load_input(&config));
    assert(config.hard_disk_mode == LIB_STORAGE_MEDIUM_OVERLAY);
    lib_memory_set(boundary, ';', sizeof(boundary));
    dll_softpc_product_test_input = boundary;
    dll_softpc_product_test_input_size = sizeof(boundary);
    assert(!dll_softpc_product_test_load_input(&config));
    --dll_softpc_product_test_input_size;
    assert(dll_softpc_product_test_load_input(&config));
    boundary[dll_softpc_product_test_input_size - 1u] = '\0';
    assert(!dll_softpc_product_test_load_input(&config));
    dll_softpc_product_test_input_size = 0;
    dll_softpc_product_test_input = "; comment\r\nfloppy_disk0 = \"disk.img\"\r\n"
        "memory_kib=32768\n"
        "floppy_disk0_mode=readonly\nfixed_disk0_mode=readonly\n";
    assert(dll_softpc_product_test_load_input(&config));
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
        dll_softpc_product_test_input = profiles[i];
        assert(dll_softpc_product_test_load_input(&config) && config.sb_resources == 2 * i);
    }
    dll_softpc_product_binding binding = {0};
    emulator_product_machine machine = { .machine = &config };
    assert(dll_softpc_product_compose_machine(&config, &binding, &machine) == LIB_STATUS_IO_ERROR);
    assert(machine.machine == NULL);
    dll_softpc_product_test_input = "sb_port=220\n";
    assert(dll_softpc_product_test_load_input(&config) && config.sb_resources == 12);
    dll_softpc_product_test_input = "sb_irq=5\nsb_dma=1\n";
    assert(dll_softpc_product_test_load_input(&config) && config.sb_resources == 0);
    dll_softpc_product_test_input = "sb_port=260\n";
    assert(!dll_softpc_product_test_load_input(&config));
    dll_softpc_product_test_input = "sb_irq=9\n";
    assert(!dll_softpc_product_test_load_input(&config));
    dll_softpc_product_test_input = "sb_dma=2\n";
    assert(!dll_softpc_product_test_load_input(&config));
    ibmpc_product_ui_options ui;
    assert(config.console_control == 0);
    ui = dll_softpc_product_compose_ui(&config);
    assert(ui.kvm.display == KVM_TYPES_SESSION_CONSOLE && !ui.kvm.window.full_screen && !ui.console_control);
    assert(config.floppy_mode == LIB_STORAGE_MEDIUM_READONLY);
    assert(config.hard_disk_mode == LIB_STORAGE_MEDIUM_READONLY);
    dll_softpc_product_test_input = "fixed_disk0=\"disk#one;two.img\"\n";
    assert(dll_softpc_product_test_load_input(&config));
    assert(lib_text_compare(config.hard_disk_path, "disk#one;two.img") == 0);
    dll_softpc_product_test_input = "; another=setting\nfixed_disk0=disk#2;three.img\n";
    assert(dll_softpc_product_test_load_input(&config));
    assert(lib_text_compare(config.hard_disk_path, "disk#2;three.img") == 0);
    static const char *const invalid[] = {
        "# comment\n", "# commented=setting\n", "fixed_disk0=\"disk.img\" # comment\n",
        "memory_kib=16384 ; comment\n", "[media", "[ ]", "floppy", "=value", "floppy_disk0=\"open"
    };
    for (lib_size i = 0; i < sizeof(invalid) / sizeof(invalid[0]); ++i) {
        dll_softpc_product_test_input = invalid[i];
        assert(!dll_softpc_product_test_load_input(&config));
    }
    dll_softpc_product_test_input = "floppy_disk0_mode=direct\nfixed_disk0_mode=readonly\n";
    assert(dll_softpc_product_test_load_input(&config));
    assert(config.floppy_mode == LIB_STORAGE_MEDIUM_DIRECT);
    assert(config.hard_disk_mode == LIB_STORAGE_MEDIUM_READONLY);
    nxvm_backend_request request = {.console_control = 1, .initial_full_screen = 1};
    assert(dll_softpc_product_load_startup_config(&request, &config));
    ui = dll_softpc_product_compose_ui(&config);
    assert(ui.kvm.display == KVM_TYPES_SESSION_WINDOW && ui.kvm.window.full_screen && ui.console_control);
    request.initial_full_screen = 0;
    assert(dll_softpc_product_load_startup_config(&request, &config));
    ui = dll_softpc_product_compose_ui(&config);
    assert(ui.kvm.display == KVM_TYPES_SESSION_CONSOLE && !ui.kvm.window.full_screen && ui.console_control);
    request.initial_full_screen = 1;
    request.console_control = 0;
    assert(dll_softpc_product_load_startup_config(&request, &config));
    ui = dll_softpc_product_compose_ui(&config);
    assert(ui.kvm.display == KVM_TYPES_SESSION_WINDOW && ui.kvm.window.full_screen && !ui.console_control);
    dll_softpc_product_test_input = "memory_kib=16385";
    assert(!dll_softpc_product_test_load_input(&config));
    dll_softpc_product_test_input = "initial_full_screen=10";
    assert(!dll_softpc_product_test_load_input(&config));
    dll_softpc_product_test_input = "initial_full_screen=2";
    assert(!dll_softpc_product_test_load_input(&config));
    dll_softpc_product_test_input = "floppy_disk0_mode=overlay\nfixed_disk0_mode=direct\n";
    assert(dll_softpc_product_test_load_input(&config));
    assert(config.floppy_mode == LIB_STORAGE_MEDIUM_OVERLAY);
    assert(config.hard_disk_mode == LIB_STORAGE_MEDIUM_DIRECT);
    dll_softpc_product_test_input = "floppy_disk0_mode=READONLY\n";
    assert(!dll_softpc_product_test_load_input(&config));
    dll_softpc_product_test_input = "fixed_disk0_mode=invalid\n";
    assert(!dll_softpc_product_test_load_input(&config));
    dll_softpc_product_test_input = "media_mode=overlay\n";
    assert(!dll_softpc_product_test_load_input(&config));
    dll_softpc_product_test_input = "memory_kib=1024";
    assert(dll_softpc_product_test_load_input(&config) && config.memory_bytes == 0x100000u);
    dll_softpc_product_test_input = "memory_kib=4193280";
    assert(dll_softpc_product_test_load_input(&config) && config.memory_bytes == 0xfff00000u);
    dll_softpc_product_test_input = "memory_kib=4194304";
    assert(!dll_softpc_product_test_load_input(&config));
    dll_softpc_product_test_input = "memory_kib=-4294967280";
    assert(!dll_softpc_product_test_load_input(&config));
    dll_softpc_product_test_input = "memory_kib=0";
    assert(!dll_softpc_product_test_load_input(&config));
    dll_softpc_product_test_input = "display=invalid";
    assert(!dll_softpc_product_test_load_input(&config));
    dll_softpc_product_test_input = "fixed_disk0_mode=Direct";
    assert(!dll_softpc_product_test_load_input(&config));
    dll_softpc_product_test_input = "unknown=1";
    assert(!dll_softpc_product_test_load_input(&config));
    dll_softpc_product_startup_config paths = { .floppy_path = "disk.img" };
    assert(dll_softpc_product_resolve_paths(&paths, "C:/test/nxvm.ini"));
    assert(lib_text_compare(paths.floppy_path, "C:/test/disk.img") == 0);
    assert(dll_softpc_product_resolve_paths(&paths, "D:/else/nxvm.ini"));
    assert(lib_text_compare(paths.floppy_path, "C:/test/disk.img") == 0);
    paths.floppy_path[0] = 0;
    assert(dll_softpc_product_resolve_paths(&paths, "no-directory"));
    lib_memory_set(paths.printer_output_path, 'x', sizeof(paths.printer_output_path) - 1u);
    assert(!dll_softpc_product_resolve_paths(&paths, "C:/config"));
    assert(lib_base_process_adjacent(path, sizeof(path), "nxvm.ini") == LIB_STATUS_OK);
    assert(lib_text_compare(path, "C:\\tools\\nxvm.ini") == 0);
    dll_softpc_product_test_directory = "C:\\";
    assert(lib_base_process_adjacent(path, sizeof(path), "nxvm.ini") == LIB_STATUS_OK);
    assert(lib_text_compare(path, "C:\\nxvm.ini") == 0);
    dll_softpc_product_test_directory = "/";
    assert(lib_base_process_adjacent(path, sizeof(path), "nxvm.ini") == LIB_STATUS_OK);
    assert(lib_text_compare(path, "/nxvm.ini") == 0);
    dll_softpc_product_test_directory = "\\\\server\\share\\";
    assert(lib_base_process_adjacent(path, sizeof(path), "nxvm.ini") == LIB_STATUS_OK);
    assert(lib_text_compare(path, "\\\\server\\share\\nxvm.ini") == 0);
    dll_softpc_product_test_directory = "C:/\xe6\xb5\x8b";
    assert(lib_base_process_adjacent(path, sizeof(path), "nxvm.ini") == LIB_STATUS_OK);
    assert(lib_text_compare(path, "C:/\xe6\xb5\x8b\\nxvm.ini") == 0);
    dll_softpc_product_test_input = "floppy_disk0=\xe6\xb5\x8b.img\nserial_output=\xf0\x9f\x8e\xb5.bin\n"
        "printer_output=\xe6\xb5\x8b.bin\n";
    assert(dll_softpc_product_test_load_input(&config));
    assert(lib_text_compare(config.floppy_path, "\xe6\xb5\x8b.img") == 0);
    assert(lib_text_compare(config.serial_output_path, "\xf0\x9f\x8e\xb5.bin") == 0);
    assert(lib_text_compare(config.printer_output_path, "\xe6\xb5\x8b.bin") == 0);
    assert(dll_softpc_product_resolve_paths(&config, path));
    assert(lib_text_compare(config.floppy_path, "C:/\xe6\xb5\x8b\\\xe6\xb5\x8b.img") == 0);
    dll_softpc_product_test_input = "floppy_disk0=a.img\r\nfixed_disk0=b.img\nserial_output=c.log\rprinter_output=d.log";
    assert(dll_softpc_product_test_load_input(&config));
    assert(dll_softpc_product_resolve_paths(&config, "C:/test\\disk/nxvm.ini"));
    assert(lib_text_compare(config.floppy_path, "C:/test\\disk/a.img") == 0);
    assert(lib_text_compare(config.hard_disk_path, "C:/test\\disk/b.img") == 0);
    assert(lib_text_compare(config.serial_output_path, "C:/test\\disk/c.log") == 0);
    assert(lib_text_compare(config.printer_output_path, "C:/test\\disk/d.log") == 0);
    dll_softpc_product_test_input = "memory_kib=65536\nfixed_disk0_mode=readonly\n";
    assert(dll_softpc_product_test_load_input(&config));
    machine.driver.context = &config;
    assert(dll_softpc_product_compose_machine(&config, &binding, &machine) == LIB_STATUS_NO_MEMORY);
    assert(machine.driver.context == NULL);
    return 0;
}
