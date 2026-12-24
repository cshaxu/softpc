#ifndef VM_INTERFACE_H
#define VM_INTERFACE_H

#include "emulator/machine/machine_interface.h"
#include "lib/storage/medium_interface.h"

typedef struct vm_driver vm_driver;
/* All configured file paths are UTF-8; contents remain binary. */
typedef struct softpc_machine_options {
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
} softpc_machine_options;

/* Composition creates the process's one concrete backend and injects its driver.
   A concurrent/live second create returns INVALID_STATE with a null output;
   admission is released only after cleanup succeeds, including on failed
   creation. Destroy must follow the executor join. */
lib_status vm_create(const softpc_machine_options *options, vm_driver **out_driver);
lib_status vm_destroy(vm_driver *driver);
void vm_driver_describe(vm_driver *driver, emulator_machine_driver *out_driver);

#endif
