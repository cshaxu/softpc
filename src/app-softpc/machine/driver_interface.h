#ifndef APP_SOFTPC_MACHINE_VM_DRIVER_H
#define APP_SOFTPC_MACHINE_VM_DRIVER_H

#include "vm_interface.h"
#include "machine/machine_interface.h"

/* Internal non-owning wrapper for serialized low-level tests; production
 * acquires machine/audio ownership only through app_softpc_machine_vm_create.
 * Both arguments are required. The caller owns the live machine. */
lib_status app_softpc_machine_vm_driver_create(app_softpc_machine_vm_driver **out_driver,
    app_softpc_machine *machine);
void app_softpc_machine_vm_driver_destroy(app_softpc_machine_vm_driver *driver);

#endif
