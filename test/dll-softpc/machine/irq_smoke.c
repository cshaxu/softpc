#include "../fixture_execution_interface.h"
#include "lib/types/memory_interface.h"
#include "machine/machine.h"
#include "../fixture_cleanup_interface.h"
#include "../fixture_floppy_interface.h"

#include <assert.h>
#include <stdio.h>

#include "../softpc.new/base/keymouse/keyboard_interface.h"
#include "../softpc.new/base/system/irq_probe_interface.h"
#include "compat/ccpu/abi_interface.h"
#include "compat/ccpu/lifecycle_interface.h"

extern void reboot(void);
extern void host_set_hw_int(void);

static unsigned dll_softpc_machine_test_poll(dll_softpc_machine *machine, unsigned char port)
{
    /* OCW3 poll through the guest OUT/IN instructions, then park on JMP $. */
    unsigned char code[] = { 0xb0, 0x0c, 0xe6, port, 0xe4, port, 0xeb, 0xfe };
    assert(dll_softpc_machine_write_physical(machine, 0x7e00, code, sizeof(code)) == DLL_SOFTPC_MACHINE_OK);
    c_setEIP(0x7e00 - 16 * c_getCS());
    assert(dll_softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 32) == DLL_SOFTPC_MACHINE_OK);
    return c_getEAX() & 0xff;
}

static void dll_softpc_machine_test_verify_poll(dll_softpc_machine *machine)
{
    for (unsigned slave = 0; slave < 2; ++slave)
    for (unsigned automatic = 0; automatic < 2; ++automatic) {
        unsigned char counts[2] = { 0 };
        c_setEFLAGS(2);
        /* Mask the cascade so slave polling cannot consume the separate master IRQ6. */
        softpc_test_irq_configure(0, 0, automatic);
        softpc_test_irq_configure(1, slave, automatic);
        assert(dll_softpc_machine_write_physical(machine, 0x502, counts, 2) == DLL_SOFTPC_MACHINE_OK);
        assert(!(dll_softpc_machine_test_poll(machine, 0x20) & 0x80));
        softpc_test_irq_raise(slave, 5);
        softpc_test_irq_raise(0, 6);
        assert(dll_softpc_machine_test_poll(machine, slave ? 0xa0 : 0x20) == 0x85);
        if (!automatic && !slave) {
            assert(!(cpu_interrupt_map & 1u));
            softpc_test_irq_eoi(0);
        }
        c_setEFLAGS(0x202);
        assert(dll_softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 64) == DLL_SOFTPC_MACHINE_OK);
        assert(dll_softpc_machine_read_physical(machine, 0x502, counts, 2) == DLL_SOFTPC_MACHINE_OK);
        if (counts[0] || counts[1] != 1)
            fprintf(stderr, "poll slave=%u auto=%u IRQ5=%u IRQ6=%u\\n", slave, automatic, counts[0], counts[1]);
        assert(!counts[0] && counts[1] == 1);
        assert(!(cpu_interrupt_map & 1u));
        if (!automatic) softpc_test_irq_eoi(slave);
    }
}

static void dll_softpc_machine_test_verify_pic_delivery(dll_softpc_machine *machine)
{
    /* Guest handlers count IRQ5/6 (or IRQ13/14) and return through IRET. */
    unsigned char handler[] = { 0x2e, 0xfe, 0x06, 0x02, 0x05, 0xcf };
    unsigned char counts[2];
    for (unsigned slave = 0; slave < 2; ++slave)
    for (unsigned automatic = 0; automatic < 2; ++automatic)
    for (unsigned different = 0; different < 2; ++different) {
        for (unsigned i = 0; i < 2; ++i) {
            unsigned char vector[] = { (unsigned char)(i * 8), 9, 0, 0 };
            handler[3] = 2 + i;
            assert(dll_softpc_machine_write_physical(machine, 0x900 + i * 8,
                handler, sizeof(handler)) == DLL_SOFTPC_MACHINE_OK);
            assert(dll_softpc_machine_write_physical(machine, 4 * (0x65 + slave * 8 + i),
                vector, sizeof(vector)) == DLL_SOFTPC_MACHINE_OK);
            softpc_test_irq_configure(i, slave, automatic);
        }
        counts[0] = counts[1] = 0;
        assert(dll_softpc_machine_write_physical(machine, 0x502, counts, 2) == DLL_SOFTPC_MACHINE_OK);
        c_setEFLAGS(2);
        softpc_test_irq_raise(slave, 5);
        softpc_test_irq_raise(slave, 5 + different);
        for (unsigned step = 0; step < 4; ++step) {
            if (step == 1) c_setEFLAGS(0x202);
            assert(dll_softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 32) == DLL_SOFTPC_MACHINE_OK);
            assert(dll_softpc_machine_read_physical(machine, 0x502, counts, 2) == DLL_SOFTPC_MACHINE_OK);
            unsigned expected = !step ? 0 : step == 1 && !automatic ? 1 : 2;
            if (counts[0] + counts[1] != expected)
                fprintf(stderr, "slave=%u auto=%u different=%u step=%u delivered=%u,%u expected=%u\n",
                    slave, automatic, different, step, counts[0], counts[1], expected);
            assert(counts[0] + counts[1] == expected);
            assert(counts[1] == (expected == 2 && different));
            if (!automatic && (step == 1 || step == 2)) softpc_test_irq_eoi(slave);
        }
        assert(!(cpu_interrupt_map & 1u));
    }
    unsigned long ip = c_getEIP(), sp = c_getESP();
    softpc_test_irq_raise(0, 2); /* Empty slave cascade. */
    assert(dll_softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 32) == DLL_SOFTPC_MACHINE_OK);
    assert(!(cpu_interrupt_map & 1u));
    assert(c_getEIP() == ip && c_getESP() == sp);
}

static void dll_softpc_machine_test_verify_rejected_interrupt(dll_softpc_machine *machine)
{
    unsigned short cs = c_getCS();
    unsigned long ip = c_getEIP(), sp = c_getESP(), flags = c_getEFLAGS();
    unsigned long stack = c_getSS_BASE() + ((sp - 6u) & 0xffffu);
    unsigned char before[6], after[6];

    softpc_test_irq_masks masks = softpc_test_irq_reject();
    assert(dll_softpc_machine_read_physical(machine, stack, before,
        sizeof(before)) == DLL_SOFTPC_MACHINE_OK);

    /* A stale CPU request must survive the actual instruction loop.
       The boot program is parked on JMP $, with interrupts enabled. */
    assert((flags & 0x200u) != 0u);
    host_set_hw_int();
    assert(dll_softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 32u) == DLL_SOFTPC_MACHINE_OK);
    assert((cpu_interrupt_map & 1u) == 0u);
    assert(c_getCS() == cs && c_getEIP() == ip);
    assert(c_getESP() == sp && c_getEFLAGS() == flags);
    assert(dll_softpc_machine_read_physical(machine, stack, after,
        sizeof(after)) == DLL_SOFTPC_MACHINE_OK);
    assert(lib_memory_compare(before, after, sizeof(before)) == 0);
    softpc_test_irq_restore(masks);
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
    dll_softpc_machine_options options = { path, NULL };
    dll_softpc_machine *machine = NULL;

    lib_memory_copy(sector, program, sizeof(program));
    dll_softpc_test_write_image(path, sector, sizeof(sector));

    assert(dll_softpc_machine_create(&options, &machine) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_reset(machine) == DLL_SOFTPC_MACHINE_OK);
    /* Break after the real ROM POST and fixture boot-completion store. */
    assert(dll_softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0x7c00u + sizeof(program) - 2u) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_read_physical(machine, 0x500u, &marker, 1u) == DLL_SOFTPC_MACHINE_OK);
    assert(marker == 0x5au);
    /* Preserve the real BIOS IRQ0 handler. Its INT 1Ch callback proves actual
       delivery, whereas a nonzero BDA timestamp does not prove any interrupt. */
    assert(dll_softpc_machine_read_physical(machine, 0x70u, prior_user_timer,
        sizeof(prior_user_timer)) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_write_physical(machine, 0x900u, user_timer,
        sizeof(user_timer)) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_write_physical(machine, 0x70u, user_timer_vector,
        sizeof(user_timer_vector)) == DLL_SOFTPC_MACHINE_OK);
    /* Complete more interrupts than the original PIC's IRET-hook depth limit.
       CCPU completes the BIOS IRET without a separate host hook callback. */
    for (unsigned request = 0; request < 8; ++request) {
        unsigned char before;
        assert(dll_softpc_machine_read_physical(machine, 0x501u, &before, 1u) == DLL_SOFTPC_MACHINE_OK);
        softpc_test_irq_raise(0, 0);
        assert(dll_softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 256u) == DLL_SOFTPC_MACHINE_OK);
        assert(dll_softpc_machine_read_physical(machine, 0x501u, &marker, 1u) == DLL_SOFTPC_MACHINE_OK);
        assert(marker != before);
    }
    assert(dll_softpc_machine_write_physical(machine, 0x70u, prior_user_timer,
        sizeof(prior_user_timer)) == DLL_SOFTPC_MACHINE_OK);
    dll_softpc_machine_test_verify_rejected_interrupt(machine);
    softpc_test_verify_keyboard_irq();

    dll_softpc_machine_test_verify_pic_delivery(machine);
    /* Reuse the installed IRQ5/6 counters and IRET handlers. */
    dll_softpc_machine_test_verify_poll(machine);

    /* The original 8042 output-port pulse requests a CPU reset through the
       original keyboard controller; it is not a standalone reset shortcut. */
    softpc_test_keyboard_pulse_reset();
    assert(dll_softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0xffff0u) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_instruction_pointer(machine, &cs, &eip) ==
        DLL_SOFTPC_MACHINE_OK);
    assert(cs == 0xf000u);
    assert(eip == 0xfff0u);

    /* Ctrl+Alt+Del is decoded by the original BIOS keyboard service, which
       calls the historical reboot host callback. The standalone callback
       must assert that same CCPU reset line; it must not merely set the
       soft-reset classification flag and leave execution in DOS. */
    c_setEIP(0xfff1u); /* Prove the reset request, not an already-matching PC. */
    reboot();
    assert(dll_softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0xffff0u) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_instruction_pointer(machine, &cs, &eip) ==
        DLL_SOFTPC_MACHINE_OK);
    assert(cs == 0xf000u);
    assert(eip == 0xfff0u);

    dll_softpc_machine_destroy(machine);
    assert(dll_softpc_test_remove_image(path));
    return 0;
}
