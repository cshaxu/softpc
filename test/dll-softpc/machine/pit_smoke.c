#include "machine/machine.h"
#include "compat/devices/archive_interface.h"
#include "compat/platform_interface.h"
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

static unsigned int dll_softpc_machine_test_irq_requests;

static void dll_softpc_machine_test_count_irq(IU32 adapter, IU32 line, IS32 count)
{
    if (adapter == ICA_MASTER && line == CPU_TIMER_INT)
        dll_softpc_machine_test_irq_requests += (unsigned int)count;
}

static void dll_softpc_machine_test_start_counter(dll_softpc_machine *machine, unsigned divisor, unsigned mode)
{
    assert(dll_softpc_machine_reset(machine) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_compat_platform_set_clock_running(0));
    dll_softpc_compat_platform_reset_boot_clock();
    outb(0x43u, (half_word)(0x30u | (mode << 1u)));
    outb(0x40u, (half_word)divisor);
    outb(0x40u, (half_word)(divisor >> 8u));
}

static unsigned dll_softpc_machine_test_latched_count(void)
{
    half_word lo, hi;
    outb(0x43, 0);
    inb(0x40, &lo);
    inb(0x40, &hi);
    return lo | (hi << 8);
}

static void dll_softpc_machine_test_verify_read_only_time(dll_softpc_machine *machine,
    unsigned int divisor, unsigned int mode)
{
    softpc_device_pit_state before, after;
    void (*original_irq)(IU32, IU32, IS32);
    unsigned int index;
    const int heavy_poll = mode == 0u && divisor == 1u;

    dll_softpc_machine_test_start_counter(machine, divisor, mode);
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
    ica_hw_interrupt_func = dll_softpc_machine_test_count_irq;
    dll_softpc_machine_test_irq_requests = 0u;
    softpc_device_snapshot_capture_pit(&before);
    for (index = 0u; index < (heavy_poll ? 180000u : 1000u); ++index)
        assert(dll_softpc_machine_test_latched_count() == (divisor & 0xffffu));
    softpc_device_snapshot_capture_pit(&after);
    assert(dll_softpc_machine_test_irq_requests == 0u);
    assert(!after.active_interrupt_event);
    assert(after.more_timer_multiple == 0u);
    assert(after.counter[0].activation_age_microseconds ==
        before.counter[0].activation_age_microseconds);

    /* Actual timer heartbeats still wrap and request interrupts. */
    time_tick();
    if (heavy_poll) {
        unsigned requests = dll_softpc_machine_test_irq_requests;
        dll_softpc_machine_test_latched_count();
        softpc_device_snapshot_capture_pit(&after);
        assert(after.counter[0].microtick == 0 && dll_softpc_machine_test_irq_requests == requests);
    }
    time_tick();
    assert(dll_softpc_machine_test_irq_requests == 1u);
    /* Dispatch the accepted backlog, not just the first immediate IRQ. */
    softpc_device_snapshot_capture_pit(&after);
    assert(!!after.active_interrupt_event == (mode && divisor < 65536u));
    if (after.active_interrupt_event) {
        unsigned int before_dispatch = dll_softpc_machine_test_irq_requests;
        assert(after.timer_multiple_delay <= (divisor == 1 ? 1 : 6867));
        assert(after.more_timer_multiple == 109850u * 1193u / 1000u / divisor -
            54925u * 1193u / 1000u / divisor);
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
        assert(dll_softpc_machine_test_irq_requests > before_dispatch);
        assert(!after.active_interrupt_event || after.timer_multiple_delay != 0u);
    }
    ica_hw_interrupt_func = original_irq;
}

static void dll_softpc_machine_test_verify_phase(dll_softpc_machine *machine)
{
    softpc_device_pit_state state;
    half_word lo, hi;
    dll_softpc_machine_test_start_counter(machine, 16384, 2);
    softpc_device_snapshot_capture_pit(&state);
    state.counter[0].activation_age_microseconds = 37000;
    assert(softpc_device_snapshot_restore_pit(&state));
    assert(dll_softpc_machine_test_latched_count() == 5011);
    outb(0x43, 0);
    inb(0x40, &lo);
    softpc_device_snapshot_capture_pit(&state);
    assert(softpc_device_snapshot_restore_pit(&state));
    time_tick();
    inb(0x40, &hi);
    assert((lo | (hi << 8)) == 5011);

    /* A shorter reload must not inherit the old phase. */
    dll_softpc_machine_test_start_counter(machine, 65536, 2);
    softpc_device_snapshot_capture_pit(&state);
    state.counter[0].activation_age_microseconds = 37000;
    assert(softpc_device_snapshot_restore_pit(&state));
    assert(dll_softpc_machine_test_latched_count() == 21395);
    outb(0x40, 0);
    outb(0x40, 0x40);
    assert(dll_softpc_machine_test_latched_count() == 16384);

    /* A reload after a wrap must start at the divisor with no fractional carry. */
    time_tick();
    outb(0x40, 0);
    outb(0x40, 0x40);
    assert(dll_softpc_machine_test_latched_count() == 16384);
    time_tick();
    assert(dll_softpc_machine_test_latched_count() == 16384 - (54925u * 1193u / 1000u) % 16384);

    /* Cross the 32-bit tick boundary with both IRQ and queue pending. */
    dll_softpc_machine_test_start_counter(machine, 16384, 2);
    for (int i = 0; i < 70000; ++i) time_tick();
    assert(dll_softpc_machine_test_latched_count() == 16384 - (70000ULL * 54925 * 1193 / 1000) % 16384);

    /* Ideal time is now far ahead of host time, so repeated reads of the
       other channels must not commit an estimated terminal count. */
    outb(0x61, 1);
    for (unsigned ch = 1; ch <= 2; ++ch) {
        outb(0x43, (ch << 6) | 0x30);
        outb(0x40 + ch, 64);
        outb(0x40 + ch, 0);
        for (int i = 0; i < 2; ++i) {
            outb(0x43, ch << 6);
            inb(0x40 + ch, &lo);
            inb(0x40 + ch, &hi);
        }
        softpc_device_snapshot_capture_pit(&state);
        assert(!state.counter[ch].terminal_count);
        assert(!state.counter[ch].activation_age_microseconds);
    }
}

static void dll_softpc_machine_test_verify_delivery(dll_softpc_machine *machine, int reload, int supplement)
{
    dll_softpc_compat_devices_device_archive *image = NULL;
    softpc_device_pit_state pit;
    softpc_device_pic_state pic;
    IU32 hook = 0;
    /* The first heartbeat earns three periods, the second four more. */
    const int periods = supplement ? 7 : 3;
    dll_softpc_machine_test_start_counter(machine, 16384, 2);
    ica0_post();
    ica1_post();
    ica_outb(0x21, 0xff);
    time_tick();
    if (supplement) time_tick();
    assert(dll_softpc_compat_devices_device_archive_capture(&image));
    assert(dll_softpc_compat_devices_device_archive_restore(image));
    dll_softpc_compat_devices_device_archive_dispose(image);
    if (reload) {
        outb(0x43, 0x34);
        outb(0x40, 0);
        outb(0x40, 0);
        assert(dll_softpc_machine_test_latched_count() == 0);
    }
    /* Service next to the queued callback, without advancing PIT time. */
    softpc_pit_service();
    softpc_device_snapshot_capture_pit(&pit);
    assert(!!pit.active_interrupt_event == !reload);
    assert(pit.more_timer_multiple == (supplement && !reload ? 3u : 0u));
    softpc_device_snapshot_capture_pic(&pic);
    assert(pic.adapter[ICA_MASTER].count[CPU_TIMER_INT] == (reload ? 0 : 1 + supplement));
    for (int i = 1 + supplement; i < periods; ++i) {
        c_cpu_q_ev_set_count(0);
        dispatch_q_event();
    }
    softpc_pit_service();
    softpc_device_snapshot_capture_pit(&pit);
    assert(!pit.active_interrupt_event && !pit.more_timer_multiple);
    ica_outb(0x21, 0xfe);
    for (int i = 0; i < (reload ? 0 : periods); ++i) {
        assert(ica_intack(&hook) == 8);
        ica_outb(0x20, 0x60);
    }
    assert(ica_intack(&hook) == -1);
}

static void dll_softpc_machine_test_mark_event(long value)
{
    dll_softpc_machine_test_irq_requests += value;
}

static void dll_softpc_machine_test_verify_reused_handle(dll_softpc_machine *machine)
{
    dll_softpc_machine_test_start_counter(machine, 16384, 2);
    q_event_init();
    dll_softpc_machine_test_irq_requests = 0;
    assert(add_q_event_t(dll_softpc_machine_test_mark_event, 1000000, 1) == 1);
    for (int i = 2; i <= 0xfffe; ++i)
        delete_q_event(add_q_event_i(dll_softpc_machine_test_mark_event, 100, 0));
    time_tick();
    outb(0x43, 0x34);
    outb(0x40, 0);
    outb(0x40, 0);
    c_cpu_q_ev_set_count(0);
    dispatch_q_event();
    assert(dll_softpc_machine_test_irq_requests == 1);
}

static void dll_softpc_machine_test_verify_half_write(dll_softpc_machine *machine)
{
    softpc_device_pit_state saved, expected, actual;
    unsigned mode;

    assert(dll_softpc_machine_reset(machine) == DLL_SOFTPC_MACHINE_OK);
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
    dll_softpc_machine_options options = { path, NULL };
    dll_softpc_machine *machine = NULL;
    const unsigned int divisors[] = { 1u, 16384u, 65536u };
    const unsigned int modes[] = { 0u, 2u, 3u };
    FILE *file = fopen(path, "wb");
    unsigned int index, mode;

    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
    assert(dll_softpc_machine_create(&options, &machine) == DLL_SOFTPC_MACHINE_OK);
    for (mode = 0u; mode < sizeof(modes) / sizeof(modes[0]); ++mode)
        for (index = 0u; index < sizeof(divisors) / sizeof(divisors[0]); ++index)
            dll_softpc_machine_test_verify_read_only_time(machine, divisors[index], modes[mode]);
    dll_softpc_machine_test_verify_phase(machine);
    for (int reload = 0; reload <= 1; ++reload) {
        dll_softpc_machine_test_verify_delivery(machine, reload, 0);
        dll_softpc_machine_test_verify_delivery(machine, reload, 1);
    }
    dll_softpc_machine_test_verify_reused_handle(machine);
    dll_softpc_machine_test_verify_half_write(machine);
    dll_softpc_machine_destroy(machine);
    assert(dll_softpc_test_remove_image(path));
    return 0;
}
