#include "../../app-softpc/fixture_time.h"
#include "lib/types/types_interface.h"
#include "machine_fixture.h"
#include "../../app-softpc/fixture_cleanup.h"

#include <assert.h>
#include <stdio.h>

#ifdef _WIN32
#include <windows.h>

static int runtime_input_wait_for_byte(softpc_machine *machine,
    lib_u32 address, lib_u8 expected, lib_u64 deadline, lib_u8 *observed)
{
    lib_u8 value = 0u;

    do {
        if (softpc_machine_read_physical(machine, address, &value,
                sizeof(value)) == SOFTPC_MACHINE_OK && value >= expected)
            return 1;
        softpc_test_sleep_milliseconds(1u);
    } while (softpc_test_clock_milliseconds() < deadline);
    if (observed != NULL) *observed = value;
    return 0;
}

static int runtime_input_wait_for_state(emulator_machine *runtime,
    emulator_machine_state expected, lib_u64 deadline)
{
    do {
        if (emulator_machine_state_get(runtime) == expected) return 1;
        softpc_test_sleep_milliseconds(1u);
    } while (softpc_test_clock_milliseconds() < deadline);
    return 0;
}

static int runtime_input_enqueue_key(emulator_machine *runtime, lib_u16 scan,
    lib_u32 key, lib_u8 pressed)
{
    kvm_input_event event = { 0 };

    event.type = KVM_EVENT_KEY;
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
    softpc_machine_options options = { image_path, NULL };
    softpc_machine *machine = NULL;
    softpc_machine_fixture fixture = { 0 };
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
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_fixture_create(machine, &fixture));
    runtime = fixture.machine;
    assert(emulator_machine_start(runtime));
    assert(runtime_input_wait_for_byte(machine, 0x501u, 0x55u,
        softpc_test_clock_milliseconds() + 5000u, NULL));
    softpc_test_sleep_milliseconds(250u);
    assert(softpc_machine_read_physical(machine, 0x500u, &delivered,
        sizeof(delivered)) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_read_physical(machine, 0x502u, &stale_input,
        sizeof(stale_input)) == SOFTPC_MACHINE_OK);
    assert(stale_input == 0u);

    assert(runtime_input_enqueue_key(runtime, 0x1du, BASE_KEY_CONTROL, 1u));
    assert(runtime_input_enqueue_key(runtime, 0x1du, BASE_KEY_CONTROL, 0u));
    deadline = softpc_test_clock_milliseconds() + 1000u;
    assert(runtime_input_wait_for_byte(machine, 0x502u, 0x01u, deadline,
        &delivered));
    assert(emulator_machine_state_get(runtime) == EMULATOR_MACHINE_RUNNING);

    /* Paused is a monitor/control state, not a second guest-input mode.  A
       release is as much a guest record as a make: it must be rejected here.
       Clear the exact-scan marker while stopped; after the next cold run, it
       must remain clear. Unlike a total IRQ count, ordinary boot-controller
       records cannot make this assertion flaky. */
    assert(emulator_machine_pause(runtime));
    assert(runtime_input_wait_for_state(runtime, EMULATOR_MACHINE_PAUSED,
        softpc_test_clock_milliseconds() + 5000u));
    assert(!runtime_input_enqueue_key(runtime, 0x1du, BASE_KEY_CONTROL, 0u));
    assert(emulator_machine_stop(runtime));
    assert(runtime_input_wait_for_state(runtime, EMULATOR_MACHINE_STOPPED,
        softpc_test_clock_milliseconds() + 5000u));
    /* Guest RAM survives a reset. Clear the boot marker while stopped, so
       the next wait proves that the next cold run reached this boot sector
       rather than observing the prior run's retained 55h. */
    delivered = 0u;
    assert(softpc_machine_write_physical(machine, 0x501u, &delivered,
        sizeof(delivered)) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_write_physical(machine, 0x502u, &stale_input,
        sizeof(stale_input)) == SOFTPC_MACHINE_OK);
    assert(emulator_machine_start(runtime));
    assert(runtime_input_wait_for_byte(machine, 0x501u, 0x55u,
        softpc_test_clock_milliseconds() + 5000u, NULL));
    softpc_test_sleep_milliseconds(250u);
    assert(softpc_machine_read_physical(machine, 0x502u, &stale_input,
        sizeof(stale_input)) == SOFTPC_MACHINE_OK);
    assert(stale_input == 0u);

    assert(emulator_machine_stop(runtime));
    softpc_machine_fixture_destroy(&fixture);
    softpc_machine_destroy(machine);
    assert(softpc_test_remove_image(image_path));
    return 0;
}
#else
int main(void)
{
    return 0;
}
#endif
