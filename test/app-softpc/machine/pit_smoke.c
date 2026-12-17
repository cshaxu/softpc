#include "machine/machine.h"
#include "compat/devices/snapshot_interface.h"
#include "../fixture_cleanup_interface.h"

#include <assert.h>
#include <stdio.h>
#include "insignia.h"
#include "host_def.h"
#include "ios.h"
#include "ica.h"
#include "timer.h"
#include "quick_ev.h"

extern void c_cpu_q_ev_set_count(IU32 count);

static unsigned int irq_requests;

static void count_irq(IU32 adapter, IU32 line, IS32 count)
{
    if (adapter == ICA_MASTER && line == CPU_TIMER_INT)
        irq_requests += (unsigned int)count;
}

static void verify_read_only_time(softpc_machine *machine,
    unsigned int divisor, unsigned int mode)
{
    softpc_device_pit_state before, after;
    void (*original_irq)(IU32, IU32, IS32);
    half_word value;
    unsigned int index;
    const int heavy_poll = mode == 0u && divisor == 1u;

    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    /* Speaker data alone cannot raise the channel 2 gate. */
    outb(0x61u, 2u);
    outb(0x43u, 0xb6u);
    outb(0x42u, 0x98u);
    outb(0x42u, 0x0au);
    softpc_device_snapshot_capture_pit(&before);
    assert(before.counter[2].gate == GATE_SIGNAL_LOW);
    assert(before.counter[2].waveform_low == 0 && before.counter[2].waveform_high == -1);
    outb(0x61u, 0u);
    original_irq = ica_hw_interrupt_func;
    ica_hw_interrupt_func = count_irq;
    irq_requests = 0u;
    outb(0x43u, (half_word)(0x30u | (mode << 1u)));
    outb(0x40u, (half_word)divisor);
    outb(0x40u, (half_word)(divisor >> 8u));
    softpc_device_snapshot_capture_pit(&before);

    /* No CPU execution consumes host ticks here. Reading a latched counter
       may interpolate its visible count, but cannot create elapsed time. */
    for (index = 0u; index < (heavy_poll ? 180000u : 1000u); ++index) {
        outb(0x43u, 0u);
        inb(0x40u, &value);
        inb(0x40u, &value);
    }
    softpc_device_snapshot_capture_pit(&after);
    assert(irq_requests == 0u);
    assert(!after.active_interrupt_event);
    assert(after.more_timer_multiple == 0u);
    assert(after.counter[0].activation_age_microseconds ==
        before.counter[0].activation_age_microseconds);

    /* Actual timer heartbeats still wrap and request interrupts. */
    time_tick();
    if (heavy_poll) {
        /* Heavy polling can reduce the interpolated increment to zero. */
        unsigned int requests = irq_requests;
        outb(0x43u, 0u);
        inb(0x40u, &value);
        inb(0x40u, &value);
        softpc_device_snapshot_capture_pit(&after);
        assert(after.counter[0].microtick == 0 && irq_requests == requests);
    }
    time_tick();
    assert(irq_requests != 0u);
    /* Dispatch the accepted backlog, not just the first immediate IRQ. */
    softpc_device_snapshot_capture_pit(&after);
    assert(divisor != 1u || mode == 0u || after.active_interrupt_event);
    if (after.active_interrupt_event) {
        unsigned int before_dispatch = irq_requests;
        before = after;
        before.active_interrupt_event = 0;
        before.more_timer_multiple = before.timer_multiple_delay = 0;
        assert(softpc_device_snapshot_restore_pit(&before));
        outb(0x43u, 0x80u);
        assert(softpc_device_snapshot_restore_pit(&after));
        softpc_device_snapshot_capture_pit(&before);
        assert(before.active_interrupt_event == after.active_interrupt_event);
        assert(before.more_timer_multiple == after.more_timer_multiple);
        assert(before.timer_multiple_delay == after.timer_multiple_delay);
        c_cpu_q_ev_set_count(0);
        dispatch_q_event();
        softpc_device_snapshot_capture_pit(&after);
        assert(irq_requests > before_dispatch);
        assert(!after.active_interrupt_event || after.timer_multiple_delay != 0u);
    }
    ica_hw_interrupt_func = original_irq;
}

static void verify_half_write(softpc_machine *machine)
{
    softpc_device_pit_state saved, expected, actual;
    unsigned mode;

    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    outb(0x61u, 0u);
    for (mode = 0; mode < 8; ++mode) {
        outb(0x43u, (half_word)(0xb0u | (mode << 1)));
        outb(0x42u, 0x34u);
        softpc_device_snapshot_capture_pit(&saved);
        outb(0x42u, 0x12u);
        softpc_device_snapshot_capture_pit(&expected);
        outb(0x43u, mode == 1 || mode == 5 ? 0xb6u : 0xb2u);
        assert(softpc_device_snapshot_restore_pit(&saved));
        outb(0x42u, 0x12u);
        softpc_device_snapshot_capture_pit(&actual);
        assert(actual.counter[2].initial_count == expected.counter[2].initial_count);
        assert(actual.counter[2].state == expected.counter[2].state);
        assert(actual.counter[2].action_on_gate_enabled == expected.counter[2].action_on_gate_enabled);
        if (mode == 1 || mode == 5) {
            softpc_device_snapshot_capture_pit(&saved);
            outb(0x61u, 1u);
            softpc_device_snapshot_capture_pit(&expected);
            outb(0x43u, mode == 1 ? 0xbau : 0xb2u);
            outb(0x61u, 0u);
            outb(0x42u, 0x34u);
            outb(0x42u, 0x12u);
            assert(softpc_device_snapshot_restore_pit(&saved));
            outb(0x61u, 1u);
            softpc_device_snapshot_capture_pit(&actual);
            assert(saved.counter[2].state != expected.counter[2].state);
            assert(actual.counter[2].state == expected.counter[2].state);
            outb(0x43u, 0xb6u);
            outb(0x61u, 0u);
        }
    }
}

int main(void)
{
    const char *path = "softpc-pit-smoke.img";
    unsigned char sector[512] = { 0 };
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;
    const unsigned int divisors[] = { 1u, 16384u, 65536u };
    const unsigned int modes[] = { 0u, 2u, 3u };
    FILE *file = fopen(path, "wb");
    unsigned int index, mode;

    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    for (mode = 0u; mode < sizeof(modes) / sizeof(modes[0]); ++mode)
        for (index = 0u; index < sizeof(divisors) / sizeof(divisors[0]); ++index)
            verify_read_only_time(machine, divisors[index], modes[mode]);
    verify_half_write(machine);
    softpc_machine_destroy(machine);
    assert(softpc_test_remove_image(path));
    return 0;
}
