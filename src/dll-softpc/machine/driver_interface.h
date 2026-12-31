#ifndef DLL_SOFTPC_MACHINE_VM_DRIVER_H
#define DLL_SOFTPC_MACHINE_VM_DRIVER_H

#include "vm_interface.h"
#include "machine/machine_interface.h"

/* Internal non-owning wrapper for serialized low-level tests; production
 * acquires machine/audio ownership only through dll_softpc_machine_vm_create.
 * Both arguments are required. The caller owns the live machine. */
lib_status dll_softpc_machine_vm_driver_create(dll_softpc_machine_vm_driver **out_driver,
    dll_softpc_machine *machine);
void dll_softpc_machine_vm_driver_destroy(dll_softpc_machine_vm_driver *driver);

#endif
