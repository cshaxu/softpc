#ifndef APP_SOFTPC_MACHINE_VM_INPUT_H
#define APP_SOFTPC_MACHINE_VM_INPUT_H
#include "machine/machine.h"
#include "kvm/types/event_interface.h"
int app_softpc_machine_vm_keyboard_inject_machine_event(app_softpc_machine *machine,
    const kvm_types_input_event *event);
#endif
