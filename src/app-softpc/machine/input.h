#ifndef VM_INPUT_H
#define VM_INPUT_H
#include "machine/machine.h"
#include "kvm/types/event_interface.h"
int vm_keyboard_inject_machine_event(softpc_machine *machine,
    const kvm_types_input_event *event);
#endif
