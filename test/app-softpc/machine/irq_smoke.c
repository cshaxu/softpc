#include "../fixture_execution_interface.h"
#include "lib/types/memory_interface.h"
#include "machine/machine.h"
#include "../fixture_cleanup_interface.h"
#include "../fixture_floppy_interface.h"

#include <assert.h>
#include <stdio.h>

#include "keyboard_fixture.h"
#include "ica.h"
#include "compat/ccpu/abi_interface.h"
#include "compat/ccpu/lifecycle_interface.h"
#include "compat/devices/snapshot_interface.h"
#include "app-softpc/softpc.new/base/ccpu386/c_intr.h"

extern void reboot(void);
extern void host_set_hw_int(void);

static void app_softpc_machine_test_verify_pic_delivery(app_softpc_machine *machine)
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
            assert(app_softpc_machine_write_physical(machine, 0x900 + i * 8,
                handler, sizeof(handler)) == APP_SOFTPC_MACHINE_OK);
            assert(app_softpc_machine_write_physical(machine, 4 * (0x65 + slave * 8 + i),
                vector, sizeof(vector)) == APP_SOFTPC_MACHINE_OK);
            outb(port, 0x11);
            outb(port + 1, i ? 0x68 : 0x60);
            outb(port + 1, i ? 2 : 4);
            outb(port + 1, automatic ? 3 : 1);
            outb(port + 1, i == slave ? 0x9f : i ? 0xff : 0xfb);
        }
        counts[0] = counts[1] = 0;
        assert(app_softpc_machine_write_physical(machine, 0x502, counts, 2) == APP_SOFTPC_MACHINE_OK);
        c_setEFLAGS(2);
        ica_hw_interrupt(slave, 5, 1);
        ica_hw_interrupt(slave, 5 + different, 1);
        for (unsigned step = 0; step < 4; ++step) {
            if (step == 1) c_setEFLAGS(0x202);
            assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 32) == APP_SOFTPC_MACHINE_OK);
            assert(app_softpc_machine_read_physical(machine, 0x502, counts, 2) == APP_SOFTPC_MACHINE_OK);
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
    assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 32) == APP_SOFTPC_MACHINE_OK);
    assert(!(cpu_interrupt_map & 1u));
    assert(c_getEIP() == ip && c_getESP() == sp);
}

static void app_softpc_machine_test_verify_rejected_interrupt(app_softpc_machine *machine)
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
    assert(app_softpc_machine_read_physical(machine, stack, before,
        sizeof(before)) == APP_SOFTPC_MACHINE_OK);

    /* A stale CPU request must survive the actual instruction loop.
       The boot program is parked on JMP $, with interrupts enabled. */
    assert((flags & 0x200u) != 0u);
    host_set_hw_int();
    assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 32u) == APP_SOFTPC_MACHINE_OK);
    assert((cpu_interrupt_map & 1u) == 0u);
    assert(c_getCS() == cs && c_getEIP() == ip);
    assert(c_getESP() == sp && c_getEFLAGS() == flags);
    assert(app_softpc_machine_read_physical(machine, stack, after,
        sizeof(after)) == APP_SOFTPC_MACHINE_OK);
    assert(lib_memory_compare(before, after, sizeof(before)) == 0);
    outb(0xa1u, slave_mask);
    outb(0x21u, master_mask);
}

static void app_softpc_machine_test_verify_keyboard_read_releases_irq(void)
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

static void app_softpc_machine_test_verify_keyboard_eoi_order(void)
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
        app_softpc_machine_test_keyboard_expect(0x9e);
        outb(0x20, 0x61);
        dispatch_q_event();
    }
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
    app_softpc_machine_options options = { path, NULL };
    app_softpc_machine *machine = NULL;

    lib_memory_copy(sector, program, sizeof(program));
    app_softpc_test_write_image(path, sector, sizeof(sector));

    assert(app_softpc_machine_create(&options, &machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    /* Break after the real ROM POST and fixture boot-completion store. */
    assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0x7c00u + sizeof(program) - 2u) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_read_physical(machine, 0x500u, &marker, 1u) == APP_SOFTPC_MACHINE_OK);
    assert(marker == 0x5au);
    /* Preserve the real BIOS IRQ0 handler. Its INT 1Ch callback proves actual
       delivery, whereas a nonzero BDA timestamp does not prove any interrupt. */
    assert(app_softpc_machine_read_physical(machine, 0x70u, prior_user_timer,
        sizeof(prior_user_timer)) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_write_physical(machine, 0x900u, user_timer,
        sizeof(user_timer)) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_write_physical(machine, 0x70u, user_timer_vector,
        sizeof(user_timer_vector)) == APP_SOFTPC_MACHINE_OK);
    /* Complete more interrupts than the original PIC's IRET-hook depth limit.
       CCPU completes the BIOS IRET without a separate host hook callback. */
    for (unsigned request = 0; request < 8; ++request) {
        unsigned char before;
        assert(app_softpc_machine_read_physical(machine, 0x501u, &before, 1u) == APP_SOFTPC_MACHINE_OK);
        ica_hw_interrupt(ICA_MASTER, 0u, 1);
        assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 256u) == APP_SOFTPC_MACHINE_OK);
        assert(app_softpc_machine_read_physical(machine, 0x501u, &marker, 1u) == APP_SOFTPC_MACHINE_OK);
        assert(marker != before);
    }
    assert(app_softpc_machine_write_physical(machine, 0x70u, prior_user_timer,
        sizeof(prior_user_timer)) == APP_SOFTPC_MACHINE_OK);
    app_softpc_machine_test_verify_rejected_interrupt(machine);
    app_softpc_machine_test_verify_keyboard_eoi_order();
    app_softpc_machine_test_verify_keyboard_read_releases_irq();

    app_softpc_machine_test_verify_pic_delivery(machine);

    /* The original 8042 output-port pulse requests a CPU reset through the
       original keyboard controller; it is not a standalone reset shortcut. */
    outb(0x64u, reset_command);
    assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0xffff0u) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_instruction_pointer(machine, &cs, &eip) ==
        APP_SOFTPC_MACHINE_OK);
    assert(cs == 0xf000u);
    assert(eip == 0xfff0u);

    /* Ctrl+Alt+Del is decoded by the original BIOS keyboard service, which
       calls the historical reboot host callback. The standalone callback
       must assert that same CCPU reset line; it must not merely set the
       soft-reset classification flag and leave execution in DOS. */
    c_setEIP(0xfff1u); /* Prove the reset request, not an already-matching PC. */
    reboot();
    assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0xffff0u) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_instruction_pointer(machine, &cs, &eip) ==
        APP_SOFTPC_MACHINE_OK);
    assert(cs == 0xf000u);
    assert(eip == 0xfff0u);

    app_softpc_machine_destroy(machine);
    assert(app_softpc_test_remove_image(path));
    return 0;
}
