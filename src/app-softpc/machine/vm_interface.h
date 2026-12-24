#ifndef APP_SOFTPC_MACHINE_VM_INTERFACE_H
#define APP_SOFTPC_MACHINE_VM_INTERFACE_H

#include "emulator/machine/machine_interface.h"
#include "lib/storage/mode_interface.h"

typedef struct app_softpc_machine_vm_driver app_softpc_machine_vm_driver;
/* All configured file paths are UTF-8; contents remain binary. */
typedef struct app_softpc_machine_options {
    const char *floppy_path;
    const char *hard_disk_path;
    lib_u32 memory_bytes;
    lib_storage_medium_mode floppy_mode;
    lib_storage_medium_mode hard_disk_mode;
    /* Optional standalone host endpoints for the original COM1/LPT1 host
       contracts. NULL retains their bounded virtual sinks. */
    const char *serial_output_path;
    const char *printer_output_path;
    lib_u8 sb_resources;
} app_softpc_machine_options;

/* Composition creates the process's one concrete backend and injects its driver.
   A concurrent/live second create returns INVALID_STATE with a null output;
   admission is released only after cleanup succeeds, including on failed
   creation. Destroy must follow the executor join. */
lib_status app_softpc_machine_vm_create(const app_softpc_machine_options *options, app_softpc_machine_vm_driver **out_driver);
lib_status app_softpc_machine_vm_destroy(app_softpc_machine_vm_driver *driver);
void app_softpc_machine_vm_driver_describe(app_softpc_machine_vm_driver *driver, emulator_machine_driver *out_driver);

#endif
