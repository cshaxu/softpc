#include "lib/types/scalar_interface.h"

#include "config_interface.h"
#include "composed_machine_interface.h"
#include "dll-softpc/machine/vm_interface.h"

static lib_status dll_softpc_product_bind(void *machine, emulator_machine *emulator);
static lib_status dll_softpc_product_destroy(void *machine);

static const char *dll_softpc_product_optional_path(const char *path)
{
    return *path ? path : LIB_NULL;
}

lib_status dll_softpc_product_compose_machine(const dll_softpc_product_startup_config *config,
    dll_softpc_product_binding *binding, emulator_product_machine *out_machine)
{
    lib_status status;

    if (config == LIB_NULL || out_machine == LIB_NULL)
        return LIB_STATUS_INVALID_ARGUMENT;
    *out_machine = (emulator_product_machine){0};
    status = dll_softpc_machine_vm_create(&(dll_softpc_machine_options){
        .floppy_path = dll_softpc_product_optional_path(config->floppy_path),
        .hard_disk_path = dll_softpc_product_optional_path(config->hard_disk_path),
        .memory_bytes = config->memory_bytes,
        .floppy_mode = config->floppy_mode,
        .hard_disk_mode = config->hard_disk_mode,
        .serial_output_path = dll_softpc_product_optional_path(config->serial_output_path),
        .printer_output_path = dll_softpc_product_optional_path(config->printer_output_path),
        .sb_resources = config->sb_resources
    }, &binding->driver);
    if (status != LIB_STATUS_OK) return status;
    out_machine->machine = binding;
    dll_softpc_machine_vm_driver_describe(binding->driver, &out_machine->driver);
    out_machine->bind = dll_softpc_product_bind;
    out_machine->destroy = dll_softpc_product_destroy;
    return LIB_STATUS_OK;
}

static lib_status dll_softpc_product_bind(void *machine, emulator_machine *emulator)
{
    const dll_softpc_product_binding *binding = machine;
    if (emulator) binding->product->show_machine(binding->product->machine, LIB_FALSE);
    return LIB_STATUS_OK;
}

static lib_status dll_softpc_product_destroy(void *machine)
{
    dll_softpc_product_binding *binding = machine;
    return dll_softpc_machine_vm_destroy(binding->driver);
}
