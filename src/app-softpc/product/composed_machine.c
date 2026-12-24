#include "lib/types/scalar_interface.h"

#include "config_interface.h"
#include "composed_machine_interface.h"
#include "app-softpc/machine/vm_interface.h"

static lib_status softpc_product_bind(void *machine, emulator_machine *emulator);
static lib_status softpc_product_destroy(void *machine);

static const char *optional_path(const char *path)
{
    return *path ? path : LIB_NULL;
}

lib_status softpc_product_compose_machine(const app_startup_config *config,
    emulator_product_machine *out_machine)
{
    vm_driver *driver = LIB_NULL;
    lib_status status;

    if (config == LIB_NULL || out_machine == LIB_NULL)
        return LIB_STATUS_INVALID_ARGUMENT;
    *out_machine = (emulator_product_machine){0};
    status = vm_create(&(softpc_machine_options){
        .floppy_path = optional_path(config->floppy_path),
        .hard_disk_path = optional_path(config->hard_disk_path),
        .memory_bytes = config->memory_bytes,
        .floppy_mode = config->floppy_mode,
        .hard_disk_mode = config->hard_disk_mode,
        .serial_output_path = optional_path(config->serial_output_path),
        .printer_output_path = optional_path(config->printer_output_path),
        .sb_resources = config->sb_resources
    }, &driver);
    if (status != LIB_STATUS_OK) return status;
    out_machine->machine = driver;
    vm_driver_describe(driver, &out_machine->driver);
    out_machine->bind = softpc_product_bind;
    out_machine->destroy = softpc_product_destroy;
    return LIB_STATUS_OK;
}

static lib_status softpc_product_bind(void *machine, emulator_machine *emulator)
{
    (void)machine;
    (void)emulator;
    return LIB_STATUS_OK;
}

static lib_status softpc_product_destroy(void *machine)
{
    return vm_destroy((vm_driver *)machine);
}
