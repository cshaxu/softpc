#include "lib/types/memory_interface.h"
#include "machine_fixture.h"
#include "../../app-softpc/fixture_cleanup_interface.h"

#include <assert.h>
#include <stdio.h>

#ifdef _WIN32
#include <windows.h>

static int integration_app_softpc_test_runtime_input_wait_for_byte(app_softpc_machine *machine,
    lib_u32 address, lib_u8 expected, lib_u64 deadline)
{
    lib_u8 value = 0u;

    do {
        if (app_softpc_machine_read_physical(machine, address, &value,
                sizeof(value)) == APP_SOFTPC_MACHINE_OK && value >= expected)
            return 1;
        app_softpc_test_sleep_milliseconds(1u);
    } while (app_softpc_test_clock_milliseconds() < deadline);
    return 0;
}

static int integration_app_softpc_test_runtime_input_enqueue_key(emulator_machine *runtime, lib_u16 scan,
    lib_u32 key, lib_u8 pressed)
{
    kvm_types_input_event event = { 0 };

    event.type = KVM_TYPES_EVENT_KEY;
    event.data.key.scan_code = scan;
    event.data.key.key = key;
    event.data.key.pressed = pressed;
    return emulator_machine_enqueue_input(runtime, &event) == LIB_STATUS_OK;
}

int main(void)
{
    static const char image_path[] = "softpc-runtime-input-smoke.img";
    /* The boot code halts after installing an IRQ1 handler. The handler drains
       port 60h, records the non-repeating Ctrl-break scan at 0502h,
       increments 0500h, acknowledges the original PIC, and returns. This
       observes input across the standalone queue -> original controller ->
       PIC -> CCPU path without mistaking typematic output for stale input. */
    static const lib_u8 boot_code[] = {
        0xfau, 0x31u, 0xc0u, 0x8eu, 0xd8u,
        0xc6u, 0x06u, 0x01u, 0x05u, 0x55u,
        0xb8u, 0x1au, 0x7cu, 0xa3u, 0x24u, 0x00u,
        0x0eu, 0x58u, 0xa3u, 0x26u, 0x00u,
        0xfbu, 0x90u, 0xf4u, 0xebu, 0xfdu,
        0xe4u, 0x60u, 0x3cu, 0x9du, 0x75u, 0x05u,
        0xc6u, 0x06u, 0x02u, 0x05u, 0x01u,
        0xfeu, 0x06u, 0x00u, 0x05u,
        0xb0u, 0x20u, 0xe6u, 0x20u, 0xcfu
    };
    lib_u8 sector[512] = { 0 };
    FILE *image = NULL;
    app_softpc_machine_options options = { image_path, NULL };
    app_softpc_machine *machine = NULL;
    integration_app_softpc_test_machine_fixture fixture = { 0 };
    emulator_machine *runtime;
    lib_u64 deadline;
    lib_u8 delivered = 0u;
    lib_u8 stale_input = 0u;

    lib_memory_copy(sector, boot_code, sizeof(boot_code));
    sector[510] = 0x55u;
    sector[511] = 0xaau;
    image = fopen(image_path, "wb");
    assert(image != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), image) == sizeof(sector));
    assert(fclose(image) == 0);
    image = NULL;

    options.floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    options.hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    assert(app_softpc_machine_create(&options, &machine) == APP_SOFTPC_MACHINE_OK);
    assert(integration_app_softpc_test_machine_fixture_create(machine, &fixture));
    runtime = fixture.machine;
    assert(emulator_machine_start(runtime));
    assert(integration_app_softpc_test_runtime_input_wait_for_byte(machine, 0x501u, 0x55u,
        app_softpc_test_clock_milliseconds() + 5000u));
    app_softpc_test_sleep_milliseconds(250u);
    assert(app_softpc_machine_read_physical(machine, 0x500u, &delivered,
        sizeof(delivered)) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_read_physical(machine, 0x502u, &stale_input,
        sizeof(stale_input)) == APP_SOFTPC_MACHINE_OK);
    assert(stale_input == 0u);

    assert(integration_app_softpc_test_runtime_input_enqueue_key(runtime, 0x1du, LIB_KEY_CONTROL, 1u));
    assert(integration_app_softpc_test_runtime_input_enqueue_key(runtime, 0x1du, LIB_KEY_CONTROL, 0u));
    deadline = app_softpc_test_clock_milliseconds() + 1000u;
    assert(integration_app_softpc_test_runtime_input_wait_for_byte(machine, 0x502u, 0x01u, deadline));
    assert(emulator_machine_state_get(runtime) == EMULATOR_MACHINE_RUNNING);

    /* Paused is a monitor/control state, not a second guest-input mode.  A
       release is as much a guest record as a make: it must be rejected here.
       Clear the exact-scan marker while stopped; after the next cold run, it
       must remain clear. Unlike a total IRQ count, ordinary boot-controller
       records cannot make this assertion flaky. */
    assert(emulator_machine_pause(runtime));
    assert(integration_app_softpc_test_wait_state(runtime, EMULATOR_MACHINE_PAUSED, 5000u, 1u));
    assert(!integration_app_softpc_test_runtime_input_enqueue_key(runtime, 0x1du, LIB_KEY_CONTROL, 0u));
    assert(emulator_machine_stop(runtime));
    assert(integration_app_softpc_test_wait_state(runtime, EMULATOR_MACHINE_STOPPED, 5000u, 1u));
    /* Guest RAM survives a reset. Clear the boot marker while stopped, so
       the next wait proves that the next cold run reached this boot sector
       rather than observing the prior run's retained 55h. */
    delivered = 0u;
    assert(app_softpc_machine_write_physical(machine, 0x501u, &delivered,
        sizeof(delivered)) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_write_physical(machine, 0x502u, &stale_input,
        sizeof(stale_input)) == APP_SOFTPC_MACHINE_OK);
    assert(emulator_machine_start(runtime));
    assert(integration_app_softpc_test_runtime_input_wait_for_byte(machine, 0x501u, 0x55u,
        app_softpc_test_clock_milliseconds() + 5000u));
    app_softpc_test_sleep_milliseconds(250u);
    assert(app_softpc_machine_read_physical(machine, 0x502u, &stale_input,
        sizeof(stale_input)) == APP_SOFTPC_MACHINE_OK);
    assert(stale_input == 0u);

    assert(emulator_machine_stop(runtime));
    integration_app_softpc_test_machine_fixture_destroy(&fixture);
    app_softpc_machine_destroy(machine);
    assert(app_softpc_test_remove_image(image_path));
    return 0;
}
#else
int main(void)
{
    return 0;
}
#endif
