#ifndef INTEGRATION_DLL_SOFTPC_TEST_MACHINE_FIXTURE_H
#define INTEGRATION_DLL_SOFTPC_TEST_MACHINE_FIXTURE_H

#include "kvm/base/publisher_interface.h"
#include "machine/driver_interface.h"
#include "../../dll-softpc/fixture_time_interface.h"

typedef struct integration_dll_softpc_test_machine_fixture {
    emulator_machine *machine;
    dll_softpc_machine_vm_driver *driver;
    kvm_base_publisher publisher;
} integration_dll_softpc_test_machine_fixture;

lib_bool integration_dll_softpc_test_machine_fixture_create(dll_softpc_machine *machine,
    integration_dll_softpc_test_machine_fixture *out_test);
void integration_dll_softpc_test_machine_fixture_destroy(integration_dll_softpc_test_machine_fixture *test);

static inline lib_bool integration_dll_softpc_test_copy_current_frame(integration_dll_softpc_test_machine_fixture *fixture,
    kvm_types_window_frame_storage *frame)
{
    return kvm_base_publisher_copy_published_frame(&fixture->publisher,
        emulator_machine_run_generation(fixture->machine), frame);
}

static inline lib_bool integration_dll_softpc_test_wait_state(emulator_machine *machine,
    emulator_machine_state expected, lib_u32 timeout_ms, lib_u32 poll_ms)
{
    lib_u64 deadline = dll_softpc_test_clock_milliseconds() + timeout_ms;
    do {
        if (emulator_machine_state_get(machine) == expected) return LIB_TRUE;
        dll_softpc_test_sleep_milliseconds(poll_ms);
    } while (dll_softpc_test_clock_milliseconds() < deadline);
    return LIB_FALSE;
}

#endif
