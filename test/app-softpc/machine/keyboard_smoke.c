#include "processor_fixture.h"
#include "lib/types/memory_interface.h"
#include "compat/platform_interface.h"
#include "keyboard_fixture.h"
#include "compat/devices/snapshot_interface.h"

extern void host_key_down(int key);
extern void host_key_up(int key);

static void app_softpc_machine_test_verify_scan_input(void)
{
    half_word status, value;
    unsigned released;
    /* Actual Compat ingress through the original keyboard controller. The
       ROM has selected translated Scan-1 output; make/break must survive. */
    for (released = 0; released < 2; ++released) {
        unsigned char scan = (unsigned char)(0x1eu | (released << 7));
        assert(app_softpc_compat_platform_keyboard_scancode(scan));
        inb(0x64u, &status);
        assert((status & 1u) != 0u);
        inb(0x60u, &value);
        assert(value == scan);
    }
    assert(!app_softpc_compat_platform_keyboard_scancode(0x54u));
    assert(!app_softpc_compat_platform_keyboard_scancode(0xd4u));
    inb(0x64u, &status);
    assert((status & 1u) == 0u);
}

static void app_softpc_machine_test_keyboard_command(half_word value)
{
    half_word status, reply;
    outb(0x60u, value);
    inb(0x64u, &status);
    assert((status & 1u) != 0u);
    inb(0x60u, &reply);
    assert(reply == 0xfau);
}

static void app_softpc_machine_test_verify_keyboard_translation(void)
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
            app_softpc_machine_test_keyboard_expect(0x9eu);
        } else {
            fingerprint = (fingerprint ^ app_softpc_machine_test_keyboard_read()) * 16777619u;
        }
    }
    /* Fixed XP IBM-PC translation table, excluding the separately tested
       F0 control prefix. No production table is read to derive this value. */
    assert(fingerprint == 0x9bd36c6fu);
    assert(softpc_device_snapshot_restore_keyboard(&saved));
}

static void app_softpc_machine_test_verify_keyboard_pending_break(void)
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
    for (i = 0; i < 4; ++i) app_softpc_machine_test_keyboard_read();
    app_softpc_machine_test_keyboard_command(0xf0u);
    app_softpc_machine_test_keyboard_command(1u);
    softpc_device_snapshot_capture_keyboard(&state);
    assert(state.scan_set == 1 && state.anomalous_size == 3);
    assert(softpc_device_snapshot_restore_keyboard(&saved));
    assert(softpc_device_snapshot_restore_keyboard(&state));
    lib_memory_set(&state, 0, sizeof(state));
    host_key_down(30);
    app_softpc_machine_test_keyboard_expect(0xe0u);
    app_softpc_machine_test_keyboard_expect(0xaau);
    assert(softpc_device_snapshot_restore_keyboard(&saved));
}

static void app_softpc_machine_test_verify_keyboard_sets(void)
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
        app_softpc_machine_test_keyboard_command(0xf0u);
        app_softpc_machine_test_keyboard_command((half_word)set);
        lib_memory_set(&state, 0, sizeof(state));
        softpc_device_snapshot_capture_keyboard(&state);
        assert(state.scan_set == (int)set);
        assert(softpc_device_snapshot_restore_keyboard(&state));
        lib_memory_set(&restored, 0, sizeof(restored));
        softpc_device_snapshot_capture_keyboard(&restored);
        assert(lib_memory_compare(&state, &restored, sizeof(state)) == 0);
        app_softpc_machine_test_keyboard_command(0xfau); /* Enable make/break for every set-3 key. */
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
            app_softpc_machine_test_keyboard_expect(code);
            host_key_up((int)added[item].key);
            if (set != 1) app_softpc_machine_test_keyboard_expect(0xf0u);
            app_softpc_machine_test_keyboard_expect(set == 1 ? (half_word)(code | 0x80u) : code);
        }
    }
    for (item = 1; item < sizeof(added) / sizeof(added[0]); ++item)
    for (type = 1; type <= 3; ++type) {
        /* First put every key in type 4; the per-key command must alter
           exactly its own physical key. Reserved key 14 has no inverse. */
        app_softpc_machine_test_keyboard_command(0xfau);
        app_softpc_machine_test_keyboard_command((half_word)(0xfau + type));
        app_softpc_machine_test_keyboard_command(added[item].make[2]);
        softpc_device_snapshot_capture_keyboard(&state);
        for (key = 1; key < 127; ++key)
            assert(state.set_3_key_state[key] ==
                (key == added[item].key ? type : 4u));
    }
    app_softpc_machine_test_keyboard_command(0xf6u);
    softpc_device_snapshot_capture_keyboard(&state);
    assert(state.waiting_for_next_code == 0);
    assert(state.keyboard_disabled == 0);
    assert(softpc_device_snapshot_restore_keyboard(&saved));
}

static int app_softpc_machine_test_verify(app_softpc_machine *machine)
{
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    /* Let ROM POST configure translation, Num Lock and scan set 2. */
    assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR,
        0x7c00u) == APP_SOFTPC_MACHINE_OK);
    app_softpc_machine_test_verify_scan_input();
    app_softpc_machine_test_verify_keyboard_pending_break();
    app_softpc_machine_test_verify_keyboard_sets();
    app_softpc_machine_test_verify_keyboard_translation();
    return 0;
}

int main(void)
{
    return app_softpc_machine_test_run_processor_probe("softpc-keyboard.img", 0, app_softpc_machine_test_verify);
}
