#ifndef DLL_SOFTPC_MACHINE_VM_INPUT_H
#define DLL_SOFTPC_MACHINE_VM_INPUT_H
#include "machine/machine.h"
#include "kvm/types/event_interface.h"
int dll_softpc_machine_vm_keyboard_inject_machine_event(dll_softpc_machine *machine,
    const kvm_types_input_event *event);
#endif
