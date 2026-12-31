#include "machine_fixture.h"

lib_bool integration_app_softpc_test_machine_fixture_create(app_softpc_machine *machine,
    integration_app_softpc_test_machine_fixture *out_test)
{
    emulator_machine_driver driver;
    if (out_test == NULL) return LIB_FALSE;
    *out_test = (integration_app_softpc_test_machine_fixture) { 0 };
    if (app_softpc_machine_vm_driver_create(&out_test->driver, machine) != LIB_STATUS_OK)
        return LIB_FALSE;
    app_softpc_machine_vm_driver_describe(out_test->driver, &driver);
    if (kvm_base_publisher_initialize(&out_test->publisher) == LIB_STATUS_OK) {
        if (emulator_machine_create(&driver, kvm_base_publisher_output(&out_test->publisher),
                &out_test->machine) == LIB_STATUS_OK)
            return LIB_TRUE;
        kvm_base_publisher_dispose(&out_test->publisher);
    }
    app_softpc_machine_vm_driver_destroy(out_test->driver);
    *out_test = (integration_app_softpc_test_machine_fixture) { 0 };
    return LIB_FALSE;
}

void integration_app_softpc_test_machine_fixture_destroy(integration_app_softpc_test_machine_fixture *test)
{
    if (test == NULL) return;
    emulator_machine_destroy(test->machine);
    kvm_base_publisher_dispose(&test->publisher);
    app_softpc_machine_vm_driver_destroy(test->driver);
    *test = (integration_app_softpc_test_machine_fixture) { 0 };
}
