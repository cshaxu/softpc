#include "lib/types/scalar_interface.h"

#include "config_interface.h"
#include "composed_machine_interface.h"
#include "app-softpc/machine/vm_interface.h"

static lib_status app_softpc_product_bind(void *machine, emulator_machine *emulator);
static lib_status app_softpc_product_destroy(void *machine);

static const char *app_softpc_product_optional_path(const char *path)
{
    return *path ? path : LIB_NULL;
}

lib_status app_softpc_product_compose_machine(const app_softpc_product_startup_config *config,
    emulator_product_machine *out_machine)
{
    app_softpc_machine_vm_driver *driver = LIB_NULL;
    lib_status status;

    if (config == LIB_NULL || out_machine == LIB_NULL)
        return LIB_STATUS_INVALID_ARGUMENT;
    *out_machine = (emulator_product_machine){0};
    status = app_softpc_machine_vm_create(&(app_softpc_machine_options){
        .floppy_path = app_softpc_product_optional_path(config->floppy_path),
        .hard_disk_path = app_softpc_product_optional_path(config->hard_disk_path),
        .memory_bytes = config->memory_bytes,
        .floppy_mode = config->floppy_mode,
        .hard_disk_mode = config->hard_disk_mode,
        .serial_output_path = app_softpc_product_optional_path(config->serial_output_path),
        .printer_output_path = app_softpc_product_optional_path(config->printer_output_path),
        .sb_resources = config->sb_resources
    }, &driver);
    if (status != LIB_STATUS_OK) return status;
    out_machine->machine = driver;
    app_softpc_machine_vm_driver_describe(driver, &out_machine->driver);
    out_machine->bind = app_softpc_product_bind;
    out_machine->destroy = app_softpc_product_destroy;
    return LIB_STATUS_OK;
}

static lib_status app_softpc_product_bind(void *machine, emulator_machine *emulator)
{
    (void)machine;
    (void)emulator;
    return LIB_STATUS_OK;
}

static lib_status app_softpc_product_destroy(void *machine)
{
    return app_softpc_machine_vm_destroy((app_softpc_machine_vm_driver *)machine);
}
