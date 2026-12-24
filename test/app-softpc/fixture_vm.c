#include "app-softpc/machine/vm_interface.h"
#include "lib/types/text_interface.h"
#include "app-softpc/sb_config_interface.h"
#include <assert.h>

/* Observe Product's VM handoff before any device or file can be opened. */
lib_status app_softpc_machine_vm_create(const app_softpc_machine_options *options, app_softpc_machine_vm_driver **driver)
{
    *driver = LIB_NULL;
    assert(options->hard_disk_mode == LIB_STORAGE_MEDIUM_READONLY);
    if (!options->hard_disk_path) {
        assert(!options->serial_output_path && !options->printer_output_path);
        assert(lib_text_compare(options->floppy_path, "disk.img") == 0);
        assert(options->floppy_mode == LIB_STORAGE_MEDIUM_READONLY);
        assert(options->memory_bytes == 32u * 1024u * 1024u);
        assert(options->sb_resources == (SOFTPC_SB_240 | SOFTPC_SB_IRQ7 | SOFTPC_SB_DMA3));
        return LIB_STATUS_IO_ERROR;
    }
    assert(options->floppy_mode == LIB_STORAGE_MEDIUM_OVERLAY);
    assert(options->memory_bytes == 64u * 1024u * 1024u);
    assert(lib_text_compare(options->floppy_path, "C:/test\\disk/a.img") == 0);
    assert(lib_text_compare(options->hard_disk_path, "C:/test\\disk/b.img") == 0);
    assert(lib_text_compare(options->serial_output_path, "C:/test\\disk/c.log") == 0);
    assert(lib_text_compare(options->printer_output_path, "C:/test\\disk/d.log") == 0);
    return LIB_STATUS_NO_MEMORY;
}

void app_softpc_machine_vm_driver_describe(app_softpc_machine_vm_driver *driver, emulator_machine_driver *out)
{ (void)driver; (void)out; assert(0); }

lib_status app_softpc_machine_vm_destroy(app_softpc_machine_vm_driver *driver)
{ (void)driver; assert(0); return LIB_STATUS_INTERNAL_ERROR; }
