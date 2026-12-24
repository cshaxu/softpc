#ifndef SOFTPC_MACHINE_FIXTURE_H
#define SOFTPC_MACHINE_FIXTURE_H

#include "kvm/base/publisher_interface.h"
#include "machine/driver_interface.h"
#include "../../app-softpc/fixture_time_interface.h"

typedef struct softpc_machine_fixture {
    emulator_machine *machine;
    vm_driver *driver;
    kvm_base_publisher publisher;
} softpc_machine_fixture;

lib_bool softpc_machine_fixture_create(softpc_machine *machine,
    softpc_machine_fixture *out_test);
void softpc_machine_fixture_destroy(softpc_machine_fixture *test);

static inline lib_bool softpc_test_copy_current_frame(softpc_machine_fixture *fixture,
    kvm_types_window_frame_storage *frame)
{
    return kvm_base_publisher_copy_published_frame(&fixture->publisher,
        emulator_machine_run_generation(fixture->machine), frame);
}

static inline lib_bool softpc_test_wait_state(emulator_machine *machine,
    emulator_machine_state expected, lib_u32 timeout_ms, lib_u32 poll_ms)
{
    lib_u64 deadline = softpc_test_clock_milliseconds() + timeout_ms;
    do {
        if (emulator_machine_state_get(machine) == expected) return LIB_TRUE;
        softpc_test_sleep_milliseconds(poll_ms);
    } while (softpc_test_clock_milliseconds() < deadline);
    return LIB_FALSE;
}

#endif
