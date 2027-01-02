#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
#include "app-softpc/product/config_interface.h"
#include "app-softpc/product/composed_machine_interface.h"
#include <assert.h>

static int app_softpc_product_test_apply(app_softpc_product_startup_config *config,
    const nxvm_backend_pair *pairs, lib_size count)
{
    return app_softpc_product_load_startup_config(
        &(nxvm_backend_request){ .pairs = pairs, .count = count }, config);
}

int main(void)
{
    app_softpc_product_startup_config config = {
        .memory_bytes = 16u * 1024u * 1024u,
        .floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY,
        .hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY
    };
    const nxvm_backend_pair startup[] = {
        {"other", "unknown", "ignored"}, {"softpc", NULL, NULL},
        {"softpc", "floppy_disk0", "disk.img"}, {"softpc", "memory_kib", "32768"},
        {"softpc", "floppy_disk0_mode", "readonly"}, {"softpc", "fixed_disk0_mode", "readonly"}
    };
    assert(app_softpc_product_test_apply(&config, startup, 2));
    assert(config.hard_disk_mode == LIB_STORAGE_MEDIUM_OVERLAY);
    assert(app_softpc_product_test_apply(&config, startup, sizeof(startup) / sizeof(startup[0])));
    assert(lib_text_compare(config.floppy_path, "disk.img") == 0);
    assert(config.memory_bytes == 32u * 1024u * 1024u);
    assert(config.sb_resources == 0);
    assert(config.floppy_mode == LIB_STORAGE_MEDIUM_READONLY);
    assert(config.hard_disk_mode == LIB_STORAGE_MEDIUM_READONLY);

    static const char *const profiles[][3] = {
        {"220", "5", "1"}, {"240", "5", "1"}, {"220", "7", "1"}, {"240", "7", "1"},
        {"220", "5", "3"}, {"240", "5", "3"}, {"220", "7", "3"}, {"240", "7", "3"}
    };
    for (lib_size i = 0; i < sizeof(profiles) / sizeof(profiles[0]); ++i) {
        const nxvm_backend_pair sb[] = {
            {"softpc", "sb_port", profiles[i][0]}, {"softpc", "sb_irq", profiles[i][1]},
            {"softpc", "sb_dma", profiles[i][2]}
        };
        assert(app_softpc_product_test_apply(&config, sb, 3) && config.sb_resources == 2 * i);
    }
    emulator_product_machine machine = { .machine = &config };
    assert(app_softpc_product_compose_machine(&config, &machine) == LIB_STATUS_OK);
    assert(machine.machine && machine.driver.context == machine.machine);
    emulator_product_machine rejected = machine;
    assert(app_softpc_product_compose_machine(&config, &rejected) == LIB_STATUS_INVALID_STATE);
    assert(!rejected.machine && !rejected.driver.context && !rejected.destroy);
    assert(machine.destroy(machine.machine) == LIB_STATUS_OK);
    const nxvm_backend_pair reset[] = {
        {"softpc", "sb_port", "220"}, {"softpc", "sb_irq", "5"}, {"softpc", "sb_dma", "1"}
    };
    assert(app_softpc_product_test_apply(&config, reset, 1) && config.sb_resources == 12);
    assert(app_softpc_product_test_apply(&config, reset + 1, 2) && config.sb_resources == 0);

    static const nxvm_backend_pair invalid[] = {
        {"softpc", "sb_port", "260"}, {"softpc", "sb_irq", "9"}, {"softpc", "sb_dma", "2"},
        {"softpc", "# commented", "setting"}, {"softpc", "memory_kib", "16384 ; comment"},
        {"softpc", "console_control", "1"}, {"softpc", "initial_full_screen", "1"},
        {"softpc", "initial_full_screen", "10"}, {"softpc", "initial_full_screen", "2"},
        {"softpc", "floppy_disk0_mode", "READONLY"}, {"softpc", "fixed_disk0_mode", "invalid"},
        {"softpc", "media_mode", "overlay"}, {"softpc", "fixed_disk0_mode", "Direct"},
        {"softpc", "memory_kib", "16385"}, {"softpc", "memory_kib", "4194304"},
        {"softpc", "memory_kib", "-4294967280"}, {"softpc", "memory_kib", "0"},
        {"softpc", "display", "invalid"}, {"softpc", "unknown", "1"}
    };
    for (lib_size i = 0; i < sizeof(invalid) / sizeof(invalid[0]); ++i)
        assert(!app_softpc_product_test_apply(&config, &invalid[i], 1));

    const nxvm_backend_pair minimum[] = {
        {"softpc", "memory_kib", "1024"}, {"softpc", "fixed_disk0", "disk#one;two.img"},
        {"softpc", "floppy_disk0_mode", "direct"}, {"softpc", "fixed_disk0_mode", "readonly"}
    };
    assert(app_softpc_product_test_apply(&config, minimum, 4));
    assert(config.memory_bytes == 0x100000u);
    assert(lib_text_compare(config.hard_disk_path, "disk#one;two.img") == 0);
    assert(config.floppy_mode == LIB_STORAGE_MEDIUM_DIRECT);
    assert(config.hard_disk_mode == LIB_STORAGE_MEDIUM_READONLY);
    const nxvm_backend_pair maximum[] = {
        {"softpc", "memory_kib", "4193280"}, {"softpc", "fixed_disk0", "disk#2;three.img"},
        {"softpc", "floppy_disk0_mode", "overlay"}, {"softpc", "fixed_disk0_mode", "direct"}
    };
    assert(app_softpc_product_test_apply(&config, maximum, 4));
    assert(config.memory_bytes == 0xfff00000u);
    assert(lib_text_compare(config.hard_disk_path, "disk#2;three.img") == 0);
    assert(config.floppy_mode == LIB_STORAGE_MEDIUM_OVERLAY);
    assert(config.hard_disk_mode == LIB_STORAGE_MEDIUM_DIRECT);

    app_softpc_product_startup_config paths = { .floppy_path = "disk.img" };
    assert(app_softpc_product_resolve_paths(&paths, "C:/test/"));
    assert(lib_text_compare(paths.floppy_path, "C:/test/disk.img") == 0);
    assert(app_softpc_product_resolve_paths(&paths, "D:/else/"));
    assert(lib_text_compare(paths.floppy_path, "C:/test/disk.img") == 0);
    paths.floppy_path[0] = 0;
    assert(app_softpc_product_resolve_paths(&paths, "no-directory"));
    lib_memory_set(paths.printer_output_path, 'x', sizeof(paths.printer_output_path) - 1u);
    assert(!app_softpc_product_resolve_paths(&paths, "C:/config"));

    const nxvm_backend_pair unicode[] = {
        {"softpc", "floppy_disk0", "\xe6\xb5\x8b.img"}, {"softpc", "serial_output", "\xf0\x9f\x8e\xb5.bin"},
        {"softpc", "printer_output", "\xe6\xb5\x8b.bin"}
    };
    assert(app_softpc_product_test_apply(&config, unicode, 3));
    assert(lib_text_compare(config.floppy_path, "\xe6\xb5\x8b.img") == 0);
    assert(lib_text_compare(config.serial_output_path, "\xf0\x9f\x8e\xb5.bin") == 0);
    assert(lib_text_compare(config.printer_output_path, "\xe6\xb5\x8b.bin") == 0);
    assert(app_softpc_product_resolve_paths(&config, "C:/\xe6\xb5\x8b\\"));
    assert(lib_text_compare(config.floppy_path, "C:/\xe6\xb5\x8b\\\xe6\xb5\x8b.img") == 0);

    const nxvm_backend_pair devices[] = {
        {"softpc", "floppy_disk0", "a.img"}, {"softpc", "fixed_disk0", "b.img"},
        {"softpc", "serial_output", "c.log"}, {"softpc", "printer_output", "d.log"},
        {"softpc", "memory_kib", "65536"}, {"softpc", "fixed_disk0_mode", "readonly"}
    };
    assert(app_softpc_product_test_apply(&config, devices, sizeof(devices) / sizeof(devices[0])));
    assert(app_softpc_product_resolve_paths(&config, "C:/test\\disk/"));
    assert(lib_text_compare(config.floppy_path, "C:/test\\disk/a.img") == 0);
    assert(lib_text_compare(config.hard_disk_path, "C:/test\\disk/b.img") == 0);
    assert(lib_text_compare(config.serial_output_path, "C:/test\\disk/c.log") == 0);
    assert(lib_text_compare(config.printer_output_path, "C:/test\\disk/d.log") == 0);
    assert(config.memory_bytes == 64u * 1024u * 1024u);
    assert(config.hard_disk_mode == LIB_STORAGE_MEDIUM_READONLY);
    assert(config.floppy_mode == LIB_STORAGE_MEDIUM_OVERLAY);
    assert(app_softpc_product_compose_machine(&config, &machine) == LIB_STATUS_OK);
    assert(machine.destroy(machine.machine) == LIB_STATUS_OK);
    config.memory_bytes = 1u;
    assert(app_softpc_product_compose_machine(&config, &machine) == LIB_STATUS_INVALID_ARGUMENT);
    assert(!machine.driver.context && !machine.machine);
    return 0;
}
