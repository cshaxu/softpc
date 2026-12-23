#include "lib/types/scalar_interface.h"

#include "config.h"
#include "composed_machine_interface.h"
#include "app-softpc/machine/vm_interface.h"

static lib_status softpc_product_bind(void *machine, emulator_machine *emulator);
static lib_status softpc_product_destroy(void *machine);

static emulator_session_machine_state softpc_product_map_state(void *context,
    emulator_machine_state state)
{
    static const emulator_session_machine_state states[] = {
        [EMULATOR_MACHINE_STOPPED] = EMULATOR_SESSION_MACHINE_STOPPED,
        [EMULATOR_MACHINE_STARTING] = EMULATOR_SESSION_MACHINE_INIT,
        [EMULATOR_MACHINE_RUNNING] = EMULATOR_SESSION_MACHINE_RUNNING,
        [EMULATOR_MACHINE_PAUSED] = EMULATOR_SESSION_MACHINE_PAUSED,
        [EMULATOR_MACHINE_ERROR] = EMULATOR_SESSION_MACHINE_ERROR,
        [EMULATOR_MACHINE_RESET_COMPLETED] = EMULATOR_SESSION_MACHINE_RESET_COMPLETED
    };
    (void)context;
    return states[state];
}

static const char *optional_path(const char *path)
{
    return *path ? path : LIB_NULL;
}

lib_status softpc_product_compose_machine(const app_startup_config *config,
    emulator_product_machine *out_machine)
{
    vm_options options = {0};
    vm_driver *driver = LIB_NULL;
    lib_status status;

    if (config == LIB_NULL || out_machine == LIB_NULL)
        return LIB_STATUS_INVALID_ARGUMENT;
    *out_machine = (emulator_product_machine){0};
    options.floppy_path = optional_path(config->floppy_path);
    options.hard_disk_path = optional_path(config->hard_disk_path);
    options.floppy_mode = config->floppy_mode;
    options.hard_disk_mode = config->hard_disk_mode;
    options.memory_bytes = config->memory_bytes;
    options.sb_resources = config->sb_resources;
    options.serial_output_path = optional_path(config->serial_output_path);
    options.printer_output_path = optional_path(config->printer_output_path);
    status = vm_create(&options, &driver);
    if (status != LIB_STATUS_OK) return status;
    out_machine->machine = driver;
    vm_driver_describe(driver, &out_machine->driver);
    out_machine->bind = softpc_product_bind;
    out_machine->destroy = softpc_product_destroy;
    out_machine->map_state = softpc_product_map_state;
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
