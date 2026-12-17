#include "../fixture_execution_interface.h"
#include "lib/types/types_interface.h"
#include "machine/machine.h"
#include "../fixture_cleanup_interface.h"

#include <assert.h>
#include <stdio.h>

#include "insignia.h"
#include "host_def.h"
#include "ios.h"
#include "ica.h"
#include "quick_ev.h"
#include "compat/ccpu/abi_interface.h"
#include "compat/ccpu/lifecycle_interface.h"
#include "compat/platform_interface.h"
#include "compat/devices/snapshot_interface.h"
#include "app-softpc/softpc.new/base/ccpu386/c_intr.h"

extern void reboot(void);
extern void host_set_hw_int(void);
extern void host_key_down(int key);
extern void host_key_up(int key);
extern void continue_output(void);

static void verify_pic_delivery(softpc_machine *machine)
{
    /* Guest handlers count IRQ5/6 (or IRQ13/14) and return through IRET. */
    unsigned char handler[] = { 0x2e, 0xfe, 0x06, 0x02, 0x05, 0xcf };
    unsigned char counts[2];
    for (unsigned slave = 0; slave < 2; ++slave)
    for (unsigned automatic = 0; automatic < 2; ++automatic)
    for (unsigned different = 0; different < 2; ++different) {
        for (unsigned i = 0; i < 2; ++i) {
            unsigned port = i ? 0xa0 : 0x20;
            unsigned char vector[] = { (unsigned char)(i * 8), 9, 0, 0 };
            handler[3] = 2 + i;
            assert(softpc_machine_write_physical(machine, 0x900 + i * 8,
                handler, sizeof(handler)) == SOFTPC_MACHINE_OK);
            assert(softpc_machine_write_physical(machine, 4 * (0x65 + slave * 8 + i),
                vector, sizeof(vector)) == SOFTPC_MACHINE_OK);
            outb(port, 0x11);
            outb(port + 1, i ? 0x68 : 0x60);
            outb(port + 1, i ? 2 : 4);
            outb(port + 1, automatic ? 3 : 1);
            outb(port + 1, i == slave ? 0x9f : i ? 0xff : 0xfb);
        }
        counts[0] = counts[1] = 0;
        assert(softpc_machine_write_physical(machine, 0x502, counts, 2) == SOFTPC_MACHINE_OK);
        c_setEFLAGS(2);
        ica_hw_interrupt(slave, 5, 1);
        ica_hw_interrupt(slave, 5 + different, 1);
        for (unsigned step = 0; step < 4; ++step) {
            if (step == 1) c_setEFLAGS(0x202);
            assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 32) == SOFTPC_MACHINE_OK);
            assert(softpc_machine_read_physical(machine, 0x502, counts, 2) == SOFTPC_MACHINE_OK);
            unsigned expected = !step ? 0 : step == 1 && !automatic ? 1 : 2;
            if (counts[0] + counts[1] != expected)
                fprintf(stderr, "slave=%u auto=%u different=%u step=%u delivered=%u,%u expected=%u\n",
                    slave, automatic, different, step, counts[0], counts[1], expected);
            assert(counts[0] + counts[1] == expected);
            assert(counts[1] == (expected == 2 && different));
            if (!automatic && (step == 1 || step == 2)) {
                if (slave) outb(0xa0, 0x20);
                outb(0x20, 0x20);
            }
        }
        assert(!(cpu_interrupt_map & 1u));
    }
    unsigned long ip = c_getEIP(), sp = c_getESP();
    ica_hw_interrupt(ICA_MASTER, 2, 1); /* Empty slave cascade. */
    assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 32) == SOFTPC_MACHINE_OK);
    assert(!(cpu_interrupt_map & 1u));
    assert(c_getEIP() == ip && c_getESP() == sp);
}

static void verify_rejected_interrupt(softpc_machine *machine)
{
    IU8 master_mask, slave_mask;
    IS32 rejected;
    unsigned short cs = c_getCS();
    unsigned long ip = c_getEIP(), sp = c_getESP(), flags = c_getEFLAGS();
    unsigned long stack = c_getSS_BASE() + ((sp - 6u) & 0xffffu);
    unsigned char before[6], after[6];

    inb(0x21u, &master_mask);
    inb(0xa1u, &slave_mask);
    outb(0x21u, 0xffu);
    outb(0xa1u, 0xffu);
    outb(0x21u, 0xdfu);
    ica_hw_interrupt(ICA_MASTER, 5, 1);
    assert((cpu_interrupt_map & 1u) != 0);
    outb(0x21u, 0xffu);
    assert((cpu_interrupt_map & 1u) == 0);
    ica_clear_int(ICA_MASTER, 5);
    rejected = ica_intack();
    assert(rejected == -1);
    assert(softpc_machine_read_physical(machine, stack, before,
        sizeof(before)) == SOFTPC_MACHINE_OK);

    /* A stale CPU request must survive the actual instruction loop.
       The boot program is parked on JMP $, with interrupts enabled. */
    assert((flags & 0x200u) != 0u);
    host_set_hw_int();
    assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 32u) == SOFTPC_MACHINE_OK);
    assert((cpu_interrupt_map & 1u) == 0u);
    assert(c_getCS() == cs && c_getEIP() == ip);
    assert(c_getESP() == sp && c_getEFLAGS() == flags);
    assert(softpc_machine_read_physical(machine, stack, after,
        sizeof(after)) == SOFTPC_MACHINE_OK);
    assert(lib_memory_compare(before, after, sizeof(before)) == 0);
    outb(0xa1u, slave_mask);
    outb(0x21u, master_mask);
}

static void verify_keyboard_read_releases_irq(void)
{
    half_word irr = 0;
    half_word response = 0, mask;
    IU32 hook = 0;

    /* Controller command C0h reads the colour adapter input strap. */
    outb(0x64u, 0xc0u);
    inb(0x64u, &response);
    assert(response & 1u);
    inb(0x60u, &response);
    assert(response == 0xbfu);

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

static void verify_scan_input(void)
{
    half_word status, value;
    unsigned released;
    /* Actual Compat ingress through the original keyboard controller. The
       ROM has selected translated Scan-1 output; make/break must survive. */
    for (released = 0; released < 2; ++released) {
        unsigned char scan = (unsigned char)(0x1eu | (released << 7));
        assert(softpc_platform_keyboard_scancode(scan));
        inb(0x64u, &status);
        assert((status & 1u) != 0u);
        inb(0x60u, &value);
        assert(value == scan);
    }
    assert(!softpc_platform_keyboard_scancode(0x54u));
    assert(!softpc_platform_keyboard_scancode(0xd4u));
    inb(0x64u, &status);
    assert((status & 1u) == 0u);
}

static void keyboard_command(half_word value)
{
    half_word status, reply;
    outb(0x60u, value);
    inb(0x64u, &status);
    assert((status & 1u) != 0u);
    inb(0x60u, &reply);
    assert(reply == 0xfau);
}

static half_word keyboard_read(void)
{
    half_word status, value;
    unsigned events;
    continue_output();
    inb(0x64u, &status);
    /* Consecutive bytes use the original delayed-refill/interrupt queue,
       unlike a single controller command's immediate acknowledgement. */
    for (events = 0; !(status & 1u) && events != 64; ++events) {
        dispatch_q_event();
        inb(0x64u, &status);
    }
    assert((status & 1u) != 0u);
    inb(0x60u, &value);
    return value;
}

static void keyboard_expect(half_word expected)
{
    assert(keyboard_read() == expected);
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

int main(void)
{
    const char *path = "softpc-machine-irq-smoke.img";
    unsigned char sector[512] = { 0 };
    unsigned char marker = 0;
    unsigned char prior_user_timer[4];
    const unsigned char user_timer_vector[] = {0x00u, 0x09u, 0x00u, 0x00u};
    /* CS is zero even when the original BIOS invokes INT 1Ch with another DS. */
    const unsigned char user_timer[] = {0x2eu, 0xfeu, 0x06u, 0x01u, 0x05u, 0xcfu};
    half_word reset_command = 0xfeu;
    lib_u16 cs = 0u;
    lib_u32 eip = 0u;
    unsigned char program[] = {
        /* Re-enter the same boot sector through a nonzero CS. */
        0xeau, 0x10u, 0x00u, 0xc0u, 0x07u,
        0x90u, 0x90u, 0x90u, 0x90u, 0x90u, 0x90u, 0x90u, 0x90u,
        0x90u, 0x90u, 0x90u,
        /* Program the PIT with one instruction per tick while IF is clear. */
        0xfau, 0x31u, 0xc0u, 0x8eu, 0xd8u,
        /* Exercise the nonzero, odd stack shape used by the real loader. */
        0xb8u, 0x84u, 0x9fu, 0x8eu, 0xd0u, 0xbcu, 0xe3u, 0x00u,
        0xb0u, 0x34u, 0xe6u, 0x43u, 0xb0u, 0x01u, 0xe6u, 0x40u,
        0xb0u, 0x00u, 0xe6u, 0x40u,
        /* Enable interrupts and mark boot completion. The high byte at 0501h
           starts the following IRQ proof at zero, independently of host time. */
        0xfbu, 0xb8u, 0x5au, 0x00u, 0xa3u, 0x00u, 0x05u, 0xebu, 0xfeu
    };
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;
    FILE *file;

    lib_memory_copy(sector, program, sizeof(program));
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);

    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    /* Break after the real ROM POST and fixture boot-completion store. */
    assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0x7c00u + sizeof(program) - 2u) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_read_physical(machine, 0x500u, &marker, 1u) == SOFTPC_MACHINE_OK);
    assert(marker == 0x5au);
    /* Preserve the real BIOS IRQ0 handler. Its INT 1Ch callback proves actual
       delivery, whereas a nonzero BDA timestamp does not prove any interrupt. */
    assert(softpc_machine_read_physical(machine, 0x70u, prior_user_timer,
        sizeof(prior_user_timer)) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_write_physical(machine, 0x900u, user_timer,
        sizeof(user_timer)) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_write_physical(machine, 0x70u, user_timer_vector,
        sizeof(user_timer_vector)) == SOFTPC_MACHINE_OK);
    /* Complete more interrupts than the original PIC's IRET-hook depth limit.
       CCPU completes the BIOS IRET without a separate host hook callback. */
    for (unsigned request = 0; request < 8; ++request) {
        unsigned char before;
        assert(softpc_machine_read_physical(machine, 0x501u, &before, 1u) == SOFTPC_MACHINE_OK);
        ica_hw_interrupt(ICA_MASTER, 0u, 1);
        assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 256u) == SOFTPC_MACHINE_OK);
        assert(softpc_machine_read_physical(machine, 0x501u, &marker, 1u) == SOFTPC_MACHINE_OK);
        assert(marker != before);
    }
    assert(softpc_machine_write_physical(machine, 0x70u, prior_user_timer,
        sizeof(prior_user_timer)) == SOFTPC_MACHINE_OK);
    verify_rejected_interrupt(machine);
    verify_scan_input();
    verify_keyboard_pending_break();
    verify_keyboard_sets();
    verify_keyboard_eoi_order();
    verify_keyboard_translation();
    verify_keyboard_read_releases_irq();

    verify_pic_delivery(machine);

    /* The original 8042 output-port pulse requests a CPU reset through the
       original keyboard controller; it is not a standalone reset shortcut. */
    outb(0x64u, reset_command);
    assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0xffff0u) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_instruction_pointer(machine, &cs, &eip) ==
        SOFTPC_MACHINE_OK);
    assert(cs == 0xf000u);
    assert(eip == 0xfff0u);

    /* Ctrl+Alt+Del is decoded by the original BIOS keyboard service, which
       calls the historical reboot host callback. The standalone callback
       must assert that same CCPU reset line; it must not merely set the
       soft-reset classification flag and leave execution in DOS. */
    c_setEIP(0xfff1u); /* Prove the reset request, not an already-matching PC. */
    reboot();
    assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0xffff0u) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_instruction_pointer(machine, &cs, &eip) ==
        SOFTPC_MACHINE_OK);
    assert(cs == 0xf000u);
    assert(eip == 0xfff0u);

    softpc_machine_destroy(machine);
    assert(softpc_test_remove_image(path));
    return 0;
}
