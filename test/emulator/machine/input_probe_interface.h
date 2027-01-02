#ifndef EMULATOR_MACHINE_TEST_INPUT_PROBE_H
#define EMULATOR_MACHINE_TEST_INPUT_PROBE_H

#include "emulator/machine/machine_interface.h"

emulator_machine *emulator_machine_test_stopped(emulator_machine_driver driver);
void emulator_machine_test_reset_paused(emulator_machine *machine);
void emulator_machine_test_admit(emulator_machine *machine, lib_size count, lib_status rejection);
lib_size emulator_machine_test_attempts(void);
lib_bool emulator_machine_test_take(emulator_machine *machine, kvm_types_input_event *event);

#endif
