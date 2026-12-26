#include "keyboard_interface.h"
#include "lib/types/memory_interface.h"
#include "compat/devices/snapshot_interface.h"

#include <assert.h>
#include "insignia.h"
#include "host_def.h"
#include "ios.h"
#include "quick_ev.h"
#include "ica.h"

extern void host_key_down(int key);
extern void host_key_up(int key);

extern void continue_output(void);

int softpc_test_keyboard_output(void)
{
    half_word status, value;
    inb(0x64u, &status);
    if (!(status & 1u)) return -1;
    inb(0x60u, &value);
    return value;
}

void softpc_test_keyboard_pulse_reset(void)
{
    outb(0x64u, 0xfeu);
}

static half_word keyboard_read(void)
{
    /* Consecutive bytes can require the delayed-refill queue. */
    continue_output();
    int value = softpc_test_keyboard_output();
    for (unsigned events = 0; value < 0 && events != 64; ++events) {
        dispatch_q_event();
        value = softpc_test_keyboard_output();
    }
    assert(value >= 0);
    return (half_word)value;
}

static void keyboard_expect(half_word expected)
{
    assert(keyboard_read() == expected);
}

static void keyboard_command(half_word value)
{
    outb(0x60u, value);
    assert(softpc_test_keyboard_output() == 0xfau);
}

static void verify_keyboard_translation(void)
{
    softpc_device_keyboard_state saved, state;
    lib_u32 fingerprint = 2166136261u;
    unsigned code;
    softpc_device_snapshot_capture_keyboard(&saved);
    for (code = 0; code < 256; ++code) {
        state = saved;
        state.command_byte = 0x44u;
        state.interrupt_enabled = 0;
        state.output_full = state.waiting_for_upcode = 0;
        state.status &= ~1u;
        state.fifo_count = 1;
        state.fifo[0] = (lib_u8)code;
        assert(softpc_device_snapshot_restore_keyboard(&state));
        if (code == 0xf0u) {
            /* A split break prefix produces no byte until its successor. */
            continue_output();
            softpc_device_snapshot_capture_keyboard(&state);
            assert(state.waiting_for_upcode && !state.output_full);
            assert(state.fifo_count == 0 && !(state.status & 1u));
            state.fifo_count = 1;
            state.fifo[0] = 0x1cu; /* A: Set 2 -> Set 1 break 0x9e. */
            assert(softpc_device_snapshot_restore_keyboard(&state));
            keyboard_expect(0x9eu);
        } else {
            fingerprint = (fingerprint ^ keyboard_read()) * 16777619u;
        }
    }
    /* Fixed XP IBM-PC translation table, excluding the separately tested
       F0 control prefix. No production table is read to derive this value. */
    assert(fingerprint == 0x9bd36c6fu);
    assert(softpc_device_snapshot_restore_keyboard(&saved));
}

static void verify_keyboard_pending_break(void)
{
    static const int shift[] = { 0, 44, 57 };
    static const lib_u8 pending[][3] = {
        { 0xe0, 0xf0, 0x12 }, { 0xe0, 0x12, 0 }, { 0xe0, 0x59, 0 }
    };
    softpc_device_keyboard_state saved, state, restored;
    unsigned i;
    softpc_device_snapshot_capture_keyboard(&saved);
    assert(saved.num_lock_on && saved.scan_set == 2);
    for (i = 0; i < 3; ++i) {
        if (shift[i]) {
            host_key_down(90);
            host_key_up(90);
            host_key_down(shift[i]);
        }
        host_key_down(83);
        softpc_device_snapshot_capture_keyboard(&state);
        assert(state.anomalous_active && !lib_memory_compare(state.anomalous_bytes, pending[i], 3));
        assert(state.anomalous_size == (shift[i] ? 2 : 3));
        assert(softpc_device_snapshot_restore_keyboard(&saved));
        assert(softpc_device_snapshot_restore_keyboard(&state));
        softpc_device_snapshot_capture_keyboard(&restored);
        assert(restored.anomalous_active && !lib_memory_compare(restored.anomalous_bytes, pending[i], 3));
        assert(restored.anomalous_size == state.anomalous_size);
        state.anomalous_size = 4;
        assert(!softpc_device_snapshot_restore_keyboard(&state));
        assert(softpc_device_snapshot_restore_keyboard(&saved));
    }

    /* Immediate replies can use all 63 physical queue slots. */
    for (i = 1; i <= 64; ++i) {
        outb(0x60u, 0xeeu);
        if (i != 50 && i != 64) continue;
        softpc_device_snapshot_capture_keyboard(&state);
        assert(state.fifo_count == i - 1);
        assert(softpc_device_snapshot_restore_keyboard(&saved));
        assert(softpc_device_snapshot_restore_keyboard(&state));
        softpc_device_snapshot_capture_keyboard(&restored);
        assert(restored.fifo_count == i - 1);
        assert(!lib_memory_compare(state.fifo, restored.fifo, i - 1));
    }
    assert(softpc_device_snapshot_restore_keyboard(&saved));

    /* Set 2 still owes its Num Lock break after the guest selects Set 1. */
    host_key_down(83);
    for (i = 0; i < 4; ++i) keyboard_read();
    keyboard_command(0xf0u);
    keyboard_command(1u);
    softpc_device_snapshot_capture_keyboard(&state);
    assert(state.scan_set == 1 && state.anomalous_size == 3);
    assert(softpc_device_snapshot_restore_keyboard(&saved));
    assert(softpc_device_snapshot_restore_keyboard(&state));
    lib_memory_set(&state, 0, sizeof(state));
    host_key_down(30);
    keyboard_expect(0xe0u);
    keyboard_expect(0xaau);
    assert(softpc_device_snapshot_restore_keyboard(&saved));
}

static void verify_keyboard_sets(void)
{
    static const struct { unsigned key; half_word make[3]; } added[] = {
        { 14, { 0x7d, 0x6a, 0x5d } }, { 56, { 0x73, 0x51, 0x51 } },
        { 94, { 0x7c, 0x68, 0x68 } }, { 107, { 0x7e, 0x6d, 0x7b } }
    };
    softpc_device_keyboard_state saved, state, restored;
    unsigned set, item, type, key;
    lib_memory_set(&saved, 0, sizeof(saved));
    softpc_device_snapshot_capture_keyboard(&saved);
    /* Disable translation, leaving the physical controller and its normal
       command/response path in charge. Do not set scan_set through a fixture. */
    outb(0x64u, 0x60u);
    outb(0x60u, 0x01u);
    for (set = 1; set <= 3; ++set) {
        keyboard_command(0xf0u);
        keyboard_command((half_word)set);
        lib_memory_set(&state, 0, sizeof(state));
        softpc_device_snapshot_capture_keyboard(&state);
        assert(state.scan_set == (int)set);
        assert(softpc_device_snapshot_restore_keyboard(&state));
        lib_memory_set(&restored, 0, sizeof(restored));
        softpc_device_snapshot_capture_keyboard(&restored);
        assert(lib_memory_compare(&state, &restored, sizeof(state)) == 0);
        keyboard_command(0xfau); /* Enable make/break for every set-3 key. */
        for (item = 0; item < sizeof(added) / sizeof(added[0]); ++item) {
            half_word code = added[item].make[set - 1];
            host_key_down((int)added[item].key);
            /* XP retains key 14 as category 6 (not a physical key) even
               though its scan tables contain reserved values. */
            if (added[item].key == 14) {
                host_key_up((int)added[item].key);
                softpc_device_snapshot_capture_keyboard(&state);
                assert(state.fifo_count == 0 && !state.output_full);
                assert(state.key_down_count[14] == 0);
                continue;
            }
            keyboard_expect(code);
            host_key_up((int)added[item].key);
            if (set != 1) keyboard_expect(0xf0u);
            keyboard_expect(set == 1 ? (half_word)(code | 0x80u) : code);
        }
    }
    for (item = 1; item < sizeof(added) / sizeof(added[0]); ++item)
    for (type = 1; type <= 3; ++type) {
        /* First put every key in type 4; the per-key command must alter
           exactly its own physical key. Reserved key 14 has no inverse. */
        keyboard_command(0xfau);
        keyboard_command((half_word)(0xfau + type));
        keyboard_command(added[item].make[2]);
        softpc_device_snapshot_capture_keyboard(&state);
        for (key = 1; key < 127; ++key)
            assert(state.set_3_key_state[key] ==
                (key == added[item].key ? type : 4u));
    }
    keyboard_command(0xf6u);
    softpc_device_snapshot_capture_keyboard(&state);
    assert(state.waiting_for_next_code == 0);
    assert(state.keyboard_disabled == 0);
    assert(softpc_device_snapshot_restore_keyboard(&saved));
}

static void verify_keyboard_read_releases_irq(void)
{
    half_word irr = 0;
    half_word response = 0, mask;
    IU32 hook = 0;

    /* Controller command C0h reads the colour adapter input strap. */
    outb(0x64u, 0xc0u);
    assert(softpc_test_keyboard_output() == 0xbfu);

    /* A keyboard-device response raises IRQ1.  Reading its one-byte output
       buffer must lower the same line even if the guest polls the PIC while
       IRQ1 is masked instead of accepting the interrupt. */
    inb(0x21u, &mask);
    outb(0x21u, 0xffu);
    outb(0x20u, 0x0au);
    outb(0x60u, 0xf2u);
    inb(0x20u, &irr);
    assert((irr & 0x02u) != 0u);
    inb(0x60u, &response);
    assert(response == 0xfau);
    inb(0x20u, &irr);
    assert((irr & 0x02u) == 0u);
    outb(0x21u, 0xfdu);
    assert(ica_intack(&hook) == -1);
    outb(0x21u, mask);
}

static void verify_keyboard_eoi_order(void)
{
    softpc_device_keyboard_state saved, state;
    unsigned early, i;
    softpc_device_snapshot_capture_keyboard(&saved);
    for (early = 0; early < 2; ++early) {
        half_word status, value;
        IU32 hook = 0;
        ica0_post(); ica1_post(); outb(0x21, 0xfd);
        state = saved;
        state.command_byte = 0x05u;
        state.interrupt_enabled = 1; state.output_full = 0;
        state.status &= ~1u; state.fifo_count = 2;
        state.fifo[0] = 0x1e; state.fifo[1] = 0x9e;
        assert(softpc_device_snapshot_restore_keyboard(&state));
        continue_output(); dispatch_q_event();
        assert(ica_intack(&hook) == 9);
        if (early) outb(0x20, 0x61);
        for (i = 0; i < 4; ++i) {
            inb(0x64, &status); assert(status & 1);
            continue_output(); dispatch_q_event();
            softpc_device_snapshot_capture_keyboard(&state);
            assert(state.output_full && state.output_contents == 0x1e);
        }
        inb(0x60, &value); assert(value == 0x1e);
        if (!early) outb(0x20, 0x61);
        keyboard_expect(0x9e);
        outb(0x20, 0x61);
        dispatch_q_event();
    }
    assert(softpc_device_snapshot_restore_keyboard(&saved));
}

void softpc_test_verify_keyboard(void)
{
    verify_keyboard_pending_break();
    verify_keyboard_sets();
    verify_keyboard_translation();
}

void softpc_test_verify_keyboard_irq(void)
{
    verify_keyboard_eoi_order();
    verify_keyboard_read_releases_irq();
}
