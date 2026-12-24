#include "../fixture_execution_interface.h"
#include "machine/machine.h"
#include "../fixture_cleanup_interface.h"
#include "../fixture_floppy_interface.h"

#include <assert.h>
#include <stdio.h>

#include "insignia.h"
#include "host_def.h"
#include "bios.h"
#include "ios.h"
#include "mouse.h"
#include "quick_ev.h"
#include "compat/devices/quick_snapshot_interface.h"
#include "compat/devices/snapshot_interface.h"
#include "compat/devices/archive_interface.h"

extern void com_outb IPT2(io_addr, port, half_word, value);

static void app_softpc_machine_test_make_boot_disk(const char *path)
{
    unsigned char sector[512] = {
        /* Install an IRQ9 (slave PIC line 1 / vector 71h) handler, unmask
           its cascade path, then wait.  This proves the public standalone
           mouse ingress reaches an actual guest interrupt, not merely the
           controller's readable register latch. */
        0xfau, 0x31u, 0xc0u, 0x8eu, 0xd8u,
        0xb8u, 0x22u, 0x7cu, 0xa3u, 0xc4u, 0x01u,
        0x0eu, 0x58u, 0xa3u, 0xc6u, 0x01u,
        0xe4u, 0x21u, 0x24u, 0xfbu, 0xe6u, 0x21u,
        0xe4u, 0xa1u, 0x24u, 0xfdu, 0xe6u, 0xa1u,
        0xfbu, 0xf4u, 0xebu, 0xfdu,
        /* 7c22: acknowledge slave and master PIC, record delivery, IRET. */
        0xb0u, 0x20u, 0xe6u, 0xa0u, 0xe6u, 0x20u,
        0xc6u, 0x06u, 0x00u, 0x05u, 0xa5u, 0xcfu
    };
    app_softpc_test_write_floppy(path, sector);
}

int main(void)
{
    const char *path = "softpc-mouse-smoke.img";
    app_softpc_machine_options options = { path, NULL };
    app_softpc_machine *machine = NULL;
    half_word value = 0u;

    app_softpc_machine_test_make_boot_disk(path);
    assert(app_softpc_machine_create(&options, &machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    /* Let the guest install the hardware IRQ handler before injecting an
       input transition. */
    assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0x7c1du) == APP_SOFTPC_MACHINE_OK);

    /* The original InPort mouse occupies only 23Ch--23Fh.  Keep this
       explicit: an accidental adapter-table overwrite makes virtual-8086
       I/O appear to work until a protected-mode guest probes COM1. */
    assert((unsigned char)Ios_in_adapter_table[MOUSE_PORT_0] ==
        MOUSE_ADAPTOR);
    assert((unsigned char)Ios_out_adapter_table[MOUSE_PORT_0] ==
        MOUSE_ADAPTOR);
    assert((unsigned char)Ios_in_adapter_table[0x3f8u] == COM1_ADAPTOR);
    assert((unsigned char)Ios_out_adapter_table[0x3f8u] == COM1_ADAPTOR);
    assert(Ios_outb_function[MOUSE_ADAPTOR] == mouse_outb);
    assert(Ios_outb_function[COM1_ADAPTOR] == com_outb);

    for (unsigned reg = 3; reg <= 6; ++reg) {
        outb(MOUSE_PORT_0, (half_word)reg);
        value = 0xa5u;
        inb(MOUSE_PORT_1, &value);
        assert(value == 0xffu);
    }
    /* These are the original InPort adapter's alternating ID bytes. */
    inb(MOUSE_PORT_2, &value);
    assert(value == 0xdeu);
    inb(MOUSE_PORT_2, &value);
    assert(value == 0x10u);

    /* 8255 Bus Mouse probing must not make an InPort falsely identify as
       the other adapter. Its +2 ID and +3 unused port are not writable. */
    outb(MOUSE_PORT_0, 0x80u);
    outb(MOUSE_PORT_3, 0x91u);
    outb(MOUSE_PORT_1, 0xa5u);
    outb(MOUSE_PORT_2, 0x10u);
    inb(MOUSE_PORT_1, &value);
    assert(value != 0xa5u);
    outb(MOUSE_PORT_0, 0x07u);
    outb(MOUSE_PORT_1, 0x09u);
    inb(MOUSE_PORT_1, &value);
    assert(value == 0x09u);
    outb(MOUSE_PORT_0, 0x80u);

    /* Original mode writes and HOLD latch incoming movement. */
    outb(MOUSE_PORT_0, 0x87u);
    outb(MOUSE_PORT_1, 0x09u);
    inb(MOUSE_PORT_1, &value);
    assert(value == 0x09u);
    assert(app_softpc_machine_mouse_input(machine, 5, -3, 1u, 0u) ==
        APP_SOFTPC_MACHINE_OK);
    outb(MOUSE_PORT_1, 0x29u);
    inb(MOUSE_PORT_1, &value);
    assert(value == 0x29u);

    /* The public port reaches the original adapter; its hold transition
       latches relative movement and button state in the original registers. */
    outb(MOUSE_PORT_0, INTERNAL_MOUSE_STAT_REG);
    inb(MOUSE_PORT_1, &value);
    assert(value == (LEFT_BUTTON_DOWN | LEFT_BUTTON_CHANGE | MOVEMENT));
    outb(MOUSE_PORT_0, INTERNAL_DATA1_REG);
    inb(MOUSE_PORT_1, &value);
    assert(value == 5u);
    outb(MOUSE_PORT_0, INTERNAL_DATA2_REG);
    inb(MOUSE_PORT_1, &value);
    assert(value == 0xfdu);

    /* The InPort itself—not the app FIFO—accumulates host movement until
       the guest raises HOLD.  Preserve this original device fact explicitly:
       two ingress calls before one HOLD become one latched relative record. */
    outb(MOUSE_PORT_0, 0x87u);
    outb(MOUSE_PORT_1, 0x09u);
    assert(app_softpc_machine_mouse_input(machine, 3, 4, 1u, 0u) ==
        APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_mouse_input(machine, 5, 6, 1u, 0u) ==
        APP_SOFTPC_MACHINE_OK);
    outb(MOUSE_PORT_1, 0x29u);
    outb(MOUSE_PORT_0, INTERNAL_DATA1_REG);
    inb(MOUSE_PORT_1, &value);
    assert(value == 8u);
    outb(MOUSE_PORT_0, INTERNAL_DATA2_REG);
    inb(MOUSE_PORT_1, &value);
    assert(value == 10u);

    /* A second event must travel through the original InPort, slave PIC,
       CCPU interrupt delivery and guest handler.  Windows' Microsoft
       MOUSE.DRV uses this exact machine path to draw and update its own
       cursor. */
    assert(app_softpc_machine_mouse_input(machine, 1, 0, 1u, 0u) ==
        APP_SOFTPC_MACHINE_OK);
    outb(MOUSE_PORT_0, 7u);
    outb(MOUSE_PORT_1, 0x09u);
    assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0x7c2bu) == APP_SOFTPC_MACHINE_OK);
    {
        unsigned char marker = 0u;
        assert(app_softpc_machine_read_physical(machine, 0x500u, &marker,
            sizeof(marker)) == APP_SOFTPC_MACHINE_OK);
        assert(marker == 0xa5u);
    }

    /* Original rate selections issue at most five bursts, not recurring events.
       Preserve the remaining burst count through the actual device archive. */
    {
        softpc_device_inport_mouse_state state;
        softpc_device_pic_state pic;
        Q_EVENT_SNAPSHOT_STATE queue;
        app_softpc_compat_devices_device_archive *archive = NULL;
        q_event_init();
        tic_event_init();
        mouse_init();
        for (unsigned rate = 1; rate <= 4; ++rate) {
            outb(MOUSE_PORT_0, 0x87u);
            for (unsigned n = 0; n < 6; ++n) {
                softpc_device_snapshot_capture_pic(&pic);
                int pending = pic.adapter[1].count[1];
                outb(MOUSE_PORT_1, 0x10u | rate);
                softpc_device_snapshot_capture_inport_mouse(&state);
                assert(state.startup_interrupt_bursts == (n < 5 ? 4 - n : 0));
                softpc_device_snapshot_capture_pic(&pic);
                assert(pic.adapter[1].count[1] == pending + (n < 5 ? 100 : 0));
                outb(MOUSE_PORT_1, 0u);
            }
        }
        q_event_snapshot_measure(&queue);
        assert(queue.quick_entries == 0);
        outb(MOUSE_PORT_0, 0x87u);
        outb(MOUSE_PORT_1, 0x11u);
        assert(app_softpc_compat_devices_device_archive_capture(&archive));
        outb(MOUSE_PORT_0, 0x87u);
        assert(app_softpc_compat_devices_device_archive_restore(archive));
        softpc_device_snapshot_capture_inport_mouse(&state);
        assert(state.startup_interrupt_bursts == 4);
        app_softpc_compat_devices_device_archive_dispose(archive);
    }
    /* HOLD latches the previous buttons while new input accumulates. */
    for (unsigned held = 0; held != 4; ++held) {
        softpc_device_inport_mouse_state saved;
        unsigned left = held >> 1, right = held & 1;
        mouse_init();
        outb(MOUSE_PORT_0, 7u);
        assert(app_softpc_machine_mouse_input(machine, 0, 0, left, right) == APP_SOFTPC_MACHINE_OK);
        outb(MOUSE_PORT_1, 0x20u);
        assert(app_softpc_machine_mouse_input(machine, -128, 127, !left, !right) == APP_SOFTPC_MACHINE_OK);
        softpc_device_snapshot_capture_inport_mouse(&saved);
        mouse_init();
        assert(softpc_device_snapshot_restore_inport_mouse(&saved));
        outb(MOUSE_PORT_1, 0u);
        outb(MOUSE_PORT_1, 0x20u);
        outb(MOUSE_PORT_0, INTERNAL_MOUSE_STAT_REG);
        inb(MOUSE_PORT_1, &value);
        assert(value == (MOVEMENT | LEFT_BUTTON_CHANGE | RIGHT_BUTTON_CHANGE |
            (!left << 2) | !right));
        outb(MOUSE_PORT_0, INTERNAL_DATA1_REG);
        inb(MOUSE_PORT_1, &value);
        assert(value == 0x80u);
        outb(MOUSE_PORT_0, INTERNAL_DATA2_REG);
        inb(MOUSE_PORT_1, &value);
        assert(value == 0x7fu);
    }
    /* Device reset retains XP data semantics; a new cold run must not inherit
       the previous run's pending movement, latches or button transitions. */
    mouse_init();
    outb(MOUSE_PORT_0, 7u);
    assert(app_softpc_machine_mouse_input(machine, 11, -7, 1u, 0u) ==
        APP_SOFTPC_MACHINE_OK);
    outb(MOUSE_PORT_1, 0x20u);
    assert(app_softpc_machine_mouse_input(machine, 9, 4, 0u, 1u) ==
        APP_SOFTPC_MACHINE_OK);
    outb(MOUSE_PORT_0, 0x80u);
    outb(MOUSE_PORT_0, INTERNAL_DATA1_REG);
    inb(MOUSE_PORT_1, &value);
    assert(value == 11u);
    outb(MOUSE_PORT_0, 7u);
    outb(MOUSE_PORT_1, 0x20u);
    outb(MOUSE_PORT_0, INTERNAL_DATA1_REG);
    inb(MOUSE_PORT_1, &value);
    assert(value == 9u);
    assert(app_softpc_machine_mouse_input(machine, 5, 6, 1u, 0u) ==
        APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    for (unsigned hold = 0; hold < 2; ++hold) {
        for (unsigned reg = 0; reg < 3; ++reg) {
            outb(MOUSE_PORT_0, reg);
            inb(MOUSE_PORT_1, &value);
            assert(value == 0u);
        }
        outb(MOUSE_PORT_0, 7u);
        outb(MOUSE_PORT_1, 0x20u);
    }
    app_softpc_machine_destroy(machine);
    assert(app_softpc_test_remove_image(path));
    return 0;
}
