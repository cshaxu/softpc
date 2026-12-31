#include "../fixture_execution_interface.h"
#include "lib/types/memory_interface.h"
#include "machine/machine.h"
#include "machine/driver_interface.h"
#include "machine/input.h"
#include "compat/devices/snapshot_interface.h"
#include "../fixture_cleanup_interface.h"
#include "../fixture_floppy_interface.h"

#include <assert.h>
#include <stdio.h>

static void dll_softpc_machine_test_smoke_note(const char *name)
{
    if (getenv("SOFTPC_MACHINE_SMOKE_PROGRESS") != NULL) {
        fprintf(stderr, "softpc-machine-smoke: %s\n", name);
        fflush(stderr);
    }
}
static void dll_softpc_machine_test_write_keyboard_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    /* in al,60h; mov [0500],al; jmp $ */
    sector[0] = 0xe4u; sector[1] = 0x60u; sector[2] = 0xa2u;
    sector[3] = 0x00u; sector[4] = 0x05u; sector[5] = 0xebu; sector[6] = 0xfeu;
    dll_softpc_test_write_image(path, sector, sizeof(sector));
}

static void dll_softpc_machine_test_write_int16_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    /* Set [0501] when firmware boot has completed, then wait for the test
       to release the probe into the original INT 16h service. */
    unsigned char program[] = {
        0xc6u, 0x06u, 0x01u, 0x05u, 0x55u, 0xebu, 0xfeu,
        0x30u, 0xe4u, 0xcdu, 0x16u, 0x88u, 0xe0u, 0xa2u,
        0x00u, 0x05u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    dll_softpc_test_write_image(path, sector, sizeof(sector));
}

static void dll_softpc_machine_test_write_int1d_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    /* A conventional boot sector is only the reset carrier for the IVT
       assertion below.  INT 1Dh itself is a Video Parameter Table pointer,
       not an executable service. */
    unsigned char program[] = {
        0xcdu, 0x1du, 0xc6u, 0x06u, 0x00u, 0x05u, 0x1du, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    dll_softpc_test_write_image(path, sector, sizeof(sector));
}

static void dll_softpc_machine_test_write_int75_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    /* The x87 IRQ vector is ROM BOP 75h followed by INT 02h cleanup. */
    unsigned char program[] = {
        0xcdu, 0x75u, 0xc6u, 0x06u, 0x00u, 0x05u, 0x75u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    dll_softpc_test_write_image(path, sector, sizeof(sector));
}

static void dll_softpc_machine_test_write_int15_memory_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    /* Exercise memory size and configuration through the original INT 15h ROM. */
    unsigned char program[] = {
        0xb4u, 0x88u, 0xcdu, 0x15u, 0xa3u, 0x00u, 0x05u,
        0xb4u, 0xc0u, 0xf9u, 0xcdu, 0x15u, /* AH=C0, CF set before call */
        0xa3u, 0x02u, 0x05u,             /* save AX */
        0x8cu, 0x06u, 0x04u, 0x05u,      /* save ES */
        0x89u, 0x1eu, 0x06u, 0x05u,      /* save BX */
        0x9cu, 0x58u, 0xa3u, 0x08u, 0x05u, /* save flags */
        0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    dll_softpc_test_write_image(path, sector, sizeof(sector));
}

static void dll_softpc_machine_test_write_int15_block_move_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    /* Use the physical PC/AT INT 15h/AH=87h interface exactly as HIMEM
       does: ES:SI points to a temporary GDT whose source descriptor names
       this boot sector and whose target descriptor names physical 1 MiB.
       Save the BIOS status and let the host-side assertion read the copied
       byte from high memory. */
    unsigned char program[] = {
        0x31u, 0xc0u, 0x8eu, 0xc0u, 0xbeu, 0xf0u, 0x7cu,
        0xb9u, 0x01u, 0x00u, 0x89u, 0x0eu, 0x03u, 0x05u,
        0xb4u, 0x87u, 0xcdu, 0x15u,
        0xa3u, 0x01u, 0x05u, 0x9fu, 0x88u, 0x26u, 0x00u,
        0x05u,
        /* Re-enable A20 through the original 8042, read the target through
           FFFF:0010, then publish it below 1 MiB.  The host probe must not
           read 1 MiB while the BIOS has restored A20 wrapping. */
        0xb0u, 0xd1u, 0xe6u, 0x64u, 0xb0u, 0xdfu, 0xe6u, 0x60u,
        0xb8u, 0xffu, 0xffu, 0x8eu, 0xd8u, 0xa0u, 0x10u, 0x00u,
        0x88u, 0xc3u, 0x31u, 0xc0u, 0x8eu, 0xd8u, 0x88u, 0x1eu,
        0x02u, 0x05u, 0xebu, 0xfeu
    };
    /* GDT at 7cf0h; descriptors are at +10h and +18h. Both are present
       read/write data with byte granularity and a 64 KiB limit. */
    unsigned char source_descriptor[] = {
        0xffu, 0xffu, 0x00u, 0x7cu, 0x00u, 0x92u, 0x00u, 0x00u
    };
    unsigned char target_descriptor[] = {
        0xffu, 0xffu, 0x00u, 0x00u, 0x10u, 0x92u, 0x00u, 0x00u
    };
    lib_memory_copy(sector, program, sizeof(program));
    lib_memory_copy(sector + 0x100u, source_descriptor, sizeof(source_descriptor));
    lib_memory_copy(sector + 0x108u, target_descriptor, sizeof(target_descriptor));
    dll_softpc_test_write_image(path, sector, sizeof(sector));
}

static void dll_softpc_machine_test_write_a20_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    /* Exercise the original AT 8042 output port from guest code.  The three
       result bytes prove the CCPU path observes A20 wrapping while disabled,
       a distinct high-memory byte while enabled, and wrapping again after
       the controller disables it. */
    unsigned char program[] = {
        0xfau, 0x31u, 0xc0u, 0x8eu, 0xd8u,
        0xc6u, 0x06u, 0x00u, 0x05u, 0x11u,
        0xb8u, 0xffu, 0xffu, 0x8eu, 0xc0u,
        0xb0u, 0xd1u, 0xe6u, 0x64u, 0xb0u, 0xdfu, 0xe6u, 0x60u,
        0xb0u, 0x22u, 0x26u, 0xc6u, 0x06u, 0x10u, 0x05u, 0x22u,
        0xa0u, 0x00u, 0x05u, 0xa2u, 0x02u, 0x05u,
        0x26u, 0xa0u, 0x10u, 0x05u, 0xa2u, 0x03u, 0x05u,
        0xb0u, 0xd1u, 0xe6u, 0x64u, 0xb0u, 0xddu, 0xe6u, 0x60u,
        0xb0u, 0x33u, 0x26u, 0xc6u, 0x06u, 0x10u, 0x05u, 0x33u,
        0xa0u, 0x00u, 0x05u, 0xa2u, 0x04u, 0x05u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    dll_softpc_test_write_image(path, sector, sizeof(sector));
}

static void dll_softpc_machine_test_write_int16_ascii_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    /* Pause after firmware boot; the test then injects a real host key. */
    unsigned char program[] = {
        0xc6u, 0x06u, 0x01u, 0x05u, 0x55u, 0xebu, 0xfeu,
        0x30u, 0xe4u, 0xcdu, 0x16u, 0xa2u, 0x00u, 0x05u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    dll_softpc_test_write_image(path, sector, sizeof(sector));
}

static void dll_softpc_machine_test_write_irq1_int16_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    /* Pause after firmware boot; IRQ1 must return cleanly before INT 16h. */
    unsigned char program[] = {
        0xc6u, 0x06u, 0x01u, 0x05u, 0x55u, 0xebu, 0xfeu,
        0xfbu, 0x90u, 0x30u, 0xe4u, 0xcdu, 0x16u, 0x88u, 0xe0u,
        0xa2u, 0x00u, 0x05u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    dll_softpc_test_write_image(path, sector, sizeof(sector));
}

static void dll_softpc_machine_test_write_int16_check_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    /* Pause after firmware boot, then check and consume the queued key. */
    unsigned char program[] = {
        0xc6u, 0x06u, 0x01u, 0x05u, 0x55u, 0xebu, 0xfeu,
        0xb4u, 0x01u, 0xcdu, 0x16u, 0x30u, 0xe4u, 0xcdu, 0x16u,
        0x88u, 0xe0u, 0xa2u, 0x00u, 0x05u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    dll_softpc_test_write_image(path, sector, sizeof(sector));
}

static void dll_softpc_machine_test_write_timer_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    /* Program PIT0 with 1234h and read both bytes into [0500]. */
    unsigned char program[] = {
        0xc6u, 0x06u, 0x01u, 0x05u, 0x55u, 0xebu, 0xfeu,
        0xb0u, 0x34u, 0xe6u, 0x43u, 0xb0u, 0x34u, 0xe6u, 0x40u,
        0xb0u, 0x12u, 0xe6u, 0x40u, 0xe4u, 0x40u, 0xa2u, 0x00u,
        0x05u, 0xe4u, 0x40u, 0xa2u, 0x01u, 0x05u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    dll_softpc_test_write_image(path, sector, sizeof(sector));
}

static void dll_softpc_machine_test_write_cmos_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    /* Read original CMOS_DISKETTE (10h) and CMOS_EQUIP (14h). */
    unsigned char program[] = {
        0xb0u, 0x10u, 0xe6u, 0x70u, 0xe4u, 0x71u, 0xa2u,
        0x00u, 0x05u, 0xb0u, 0x14u, 0xe6u, 0x70u, 0xe4u,
        0x71u, 0xa2u, 0x01u, 0x05u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    dll_softpc_test_write_image(path, sector, sizeof(sector));
}

static void dll_softpc_machine_test_write_text_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    /* mov ax,b800; mov es,ax; mov word es:[0],0756; jmp $ */
    unsigned char program[] = {
        0xb8u, 0x00u, 0xb8u, 0x8eu, 0xc0u, 0x26u, 0xc7u, 0x06u,
        0x00u, 0x00u, 0x56u, 0x07u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    dll_softpc_test_write_image(path, sector, sizeof(sector));
}

static void dll_softpc_machine_test_write_int10_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    /* Use the original EGA/VGA INT 10h path to set the active-page cursor
       to 0:0, then emit 'V' through its teletype service.  POST legitimately
       leaves the cursor elsewhere, so the fixture must not assume that reset
       alone leaves B800:0000 as the current text cell. */
    unsigned char program[] = {
        0xb4u, 0x02u, 0xb7u, 0x00u, 0xb6u, 0x00u, 0xb2u, 0x00u,
        0xcdu, 0x10u,
        0xb4u, 0x0eu, 0xb0u, 0x56u, 0xcdu, 0x10u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    dll_softpc_test_write_image(path, sector, sizeof(sector));
}

static void dll_softpc_machine_test_write_int10_mode_cursor_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    /* Query mode, set cursor to 2:3, query it, and expose all results. */
    unsigned char program[] = {
        0xb4u, 0x0fu, 0xcdu, 0x10u, 0xa3u, 0x00u, 0x05u,
        0xb4u, 0x02u, 0xb6u, 0x02u, 0xb2u, 0x03u, 0xcdu, 0x10u,
        0xb4u, 0x03u, 0xcdu, 0x10u, 0x88u, 0xf0u, 0xa2u, 0x02u,
        0x05u, 0x88u, 0xd0u, 0xa2u, 0x03u, 0x05u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    dll_softpc_test_write_image(path, sector, sizeof(sector));
}

static void dll_softpc_machine_test_write_int12_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    /* int 12h; mov [0500],ax; jmp $ */
    unsigned char program[] = {
        0xcdu, 0x12u, 0xa3u, 0x00u, 0x05u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    dll_softpc_test_write_image(path, sector, sizeof(sector));
}

static void dll_softpc_machine_test_write_int11_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    /* INT 11h; store equipment word at 0500h; jmp $. */
    unsigned char program[] = {
        0xcdu, 0x11u, 0xa3u, 0x00u, 0x05u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    dll_softpc_test_write_image(path, sector, sizeof(sector));
}

static void dll_softpc_machine_test_write_int1a_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    /* Keep IRQ updates out of this INT 1Ah result/BDA comparison. Store the
       complete tuple and a completion marker; a legitimate zero is valid. */
    unsigned char program[] = {
        0xfau, 0xc7u, 0x06u, 0x6cu, 0x04u, 0x34u, 0x12u,
        0xc7u, 0x06u, 0x6eu, 0x04u, 0x00u, 0x00u, 0xb4u, 0x00u,
        0xcdu, 0x1au, 0x89u, 0x16u, 0x00u, 0x05u, 0x89u, 0x0eu,
        0x02u, 0x05u, 0xc6u, 0x06u, 0x04u, 0x05u, 0x55u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    dll_softpc_test_write_image(path, sector, sizeof(sector));
}

static void dll_softpc_machine_test_write_hdd_pio_boot_image(const char *path)
{
    unsigned char image[1024] = { 0 };
    FILE *file;
    unsigned char program[] = {
        0xbau, 0xf2u, 0x01u, 0xb0u, 0x01u, 0xeeu,
        0x42u, 0xb0u, 0x02u, 0xeeu, 0x42u, 0x30u, 0xc0u, 0xeeu,
        0x42u, 0xeeu, 0x42u, 0xb0u, 0xe0u, 0xeeu,
        0x42u, 0xb0u, 0x20u, 0xeeu, 0xbau, 0xf0u, 0x01u,
        0xedu, 0xa3u, 0x00u, 0x05u, 0xebu, 0xfeu
    };
    lib_memory_copy(image, program, sizeof(program));
    image[510] = 0x55u; image[511] = 0xaau;
    image[512] = 0x5au;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(image, 1u, sizeof(image), file) == sizeof(image));
    assert(fclose(file) == 0);
}

static void dll_softpc_machine_test_write_hdd_pio_write_boot_image(const char *path)
{
    unsigned char image[1024] = { 0 };
    FILE *file;
    /* Select LBA 1 and write the boot sector's 512 bytes through REP OUTSW. */
    unsigned char program[] = {
        0xfau, 0x31u, 0xc0u, 0x8eu, 0xd8u,
        0xbau, 0xf2u, 0x01u, 0xb0u, 0x01u, 0xeeu,
        0x42u, 0xb0u, 0x02u, 0xeeu, 0x42u, 0x30u, 0xc0u, 0xeeu,
        0x42u, 0xeeu, 0x42u, 0xb0u, 0xe0u, 0xeeu,
        0x42u, 0xb0u, 0x30u, 0xeeu, 0xbau, 0xf0u, 0x01u,
        0xbeu, 0x00u, 0x7du, 0xb9u, 0x00u, 0x01u, 0xfcu, 0xf3u,
        0x6fu, 0xebu, 0xfeu
    };
    lib_memory_copy(image, program, sizeof(program));
    image[0x100u] = 0x5au;
    image[0x101u] = 0xa5u;
    image[510] = 0x55u; image[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(image, 1u, sizeof(image), file) == sizeof(image));
    assert(fclose(file) == 0);
}

static void dll_softpc_machine_test_boot_machine(dll_softpc_machine *machine)
{
    /* Execute through the real DEBUG counter, then inspect the fixture's
       completed guest work. No independent host-boundary counter. */
    assert(dll_softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 96000u) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_release_boot_probe(dll_softpc_machine *machine)
{
    unsigned char release[] = { 0xebu, 0x00u };
    assert(dll_softpc_machine_write_physical(machine, 0x7c05u, release,
        sizeof(release)) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_await_boot_probe(dll_softpc_machine *machine)
{
    unsigned char ready = 0u;
    dll_softpc_machine_test_boot_machine(machine);
    assert(dll_softpc_machine_read_physical(machine, 0x501u, &ready, 1u) ==
        DLL_SOFTPC_MACHINE_OK);
    assert(ready == 0x55u);
}

static dll_softpc_machine *dll_softpc_machine_test_reset_boot_machine(const char *path, int floppy)
{
    dll_softpc_machine_options options = {0};
    dll_softpc_machine *machine;
    if (floppy) options.floppy_path = path;
    else options.hard_disk_path = path;
    assert(dll_softpc_machine_create(&options, &machine) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_memory_bytes(machine) == 16u * 1024u * 1024u);
    assert(dll_softpc_machine_reset(machine) == DLL_SOFTPC_MACHINE_OK);
    return machine;
}

static void dll_softpc_machine_test_run_boot_image(const char *path, int floppy, unsigned char expected)
{
    dll_softpc_machine_test_smoke_note(__func__);
    unsigned char marker = 0;
    dll_softpc_machine *machine = dll_softpc_machine_test_reset_boot_machine(path, floppy);
    dll_softpc_machine_test_boot_machine(machine);
    assert(dll_softpc_machine_read_physical(machine, 0x500u, &marker, 1u) == DLL_SOFTPC_MACHINE_OK);
    assert(marker == expected);
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_run_keyboard_boot_image(const char *path)
{
    dll_softpc_machine_test_smoke_note(__func__);
    unsigned char marker = 0;
    dll_softpc_machine *machine = dll_softpc_machine_test_reset_boot_machine(path, 1);
    assert(dll_softpc_machine_key_scancode(machine, 0x1eu) == DLL_SOFTPC_MACHINE_OK);
    dll_softpc_machine_test_boot_machine(machine);
    assert(dll_softpc_machine_read_physical(machine, 0x500u, &marker, 1u) == DLL_SOFTPC_MACHINE_OK);
    assert(marker == 0x1eu);
    /* Exercise the public-key -> private adapter -> original keycode path. */
    kvm_types_input_event event = { 0 };
    event.type = KVM_TYPES_EVENT_KEY;
    static const struct { lib_key key; lib_u16 scan; lib_u8 flags, number; } cases[] = {
        { 'C', 0x2eu, 0u, 48u }, { LIB_KEY_NUM_LOCK, 0x45u, 0u, 90u },
        { LIB_KEY_PAUSE, 0x45u, 0u, 126u }, { LIB_KEY_CONTROL, 0x1du, 0u, 58u },
        { LIB_KEY_CONTROL, 0x1du, LIB_KEY_FLAG_EXTENDED, 64u },
        { LIB_KEY_CONTROL, 0x11du, LIB_KEY_FLAG_EXTENDED, 64u }
    };
    event.data.key.scan_code = 0x2eu;
    event.data.key.pressed = LIB_TRUE;
    assert(!dll_softpc_machine_vm_keyboard_inject_machine_event(machine, &event));
    event.data.key.key = LIB_KEY_F24 + 1u;
    assert(!dll_softpc_machine_vm_keyboard_inject_machine_event(machine, &event));
    for (lib_size i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
        softpc_device_keyboard_state state;
        event.data.key.key = cases[i].key;
        event.data.key.scan_code = cases[i].scan;
        event.data.key.flags = cases[i].flags;
        for (int down = 1; down >= 0; --down) {
            event.data.key.pressed = down;
            assert(dll_softpc_machine_vm_keyboard_inject_machine_event(machine, &event));
            softpc_device_snapshot_capture_keyboard(&state);
            assert(state.key_down_count[cases[i].number] == down);
        }
    }
    event.data.key.key = LIB_KEY_BREAK;
    event.data.key.flags = 0u;
    event.data.key.pressed = LIB_TRUE;
    event.data.key.scan_code = 133u;
    assert(!dll_softpc_machine_vm_keyboard_inject_machine_event(machine, &event));
    event.data.key.flags = LIB_KEY_FLAG_EXTENDED;
    event.data.key.scan_code = 84u;
    assert(!dll_softpc_machine_vm_keyboard_inject_machine_event(machine, &event));
    event.data.key.scan_code = 0x46u;
    assert(dll_softpc_machine_vm_keyboard_inject_machine_event(machine, &event));
    event.data.key.pressed = LIB_FALSE;
    assert(dll_softpc_machine_vm_keyboard_inject_machine_event(machine, &event));
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_run_int16_boot_image(const char *path)
{
    dll_softpc_machine_test_smoke_note(path);
    unsigned char marker = 0;
    dll_softpc_machine *machine = dll_softpc_machine_test_reset_boot_machine(path, 1);
    dll_softpc_machine_test_await_boot_probe(machine);
    assert(dll_softpc_machine_key_scancode(machine, 0x1eu) == DLL_SOFTPC_MACHINE_OK);
    dll_softpc_machine_test_boot_machine(machine);
    dll_softpc_machine_test_release_boot_probe(machine);
    dll_softpc_machine_test_boot_machine(machine);
    assert(dll_softpc_machine_read_physical(machine, 0x500u, &marker, 1u) == DLL_SOFTPC_MACHINE_OK);
    assert(marker == 0x1eu);
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_run_int1d_boot_image(const char *path)
{
    dll_softpc_machine_test_smoke_note(__func__);
    unsigned char vector[4] = { 0u };
    dll_softpc_machine *machine = dll_softpc_machine_test_reset_boot_machine(path, 1);
    /* Original reset.c exposes the Video Parameter Table through INT 1Dh.
       It intentionally does not install an IRET/BOP handler at that vector. */
    assert(dll_softpc_machine_read_physical(machine, 0x1du * 4u, vector,
        sizeof(vector)) ==
        DLL_SOFTPC_MACHINE_OK);
    assert(vector[0] == 0xa4u && vector[1] == 0xf0u &&
        vector[2] == 0x00u && vector[3] == 0xf0u);
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_run_int75_boot_image(const char *path)
{
    dll_softpc_machine_test_smoke_note(__func__);
    unsigned char marker = 0u;
    dll_softpc_machine *machine = dll_softpc_machine_test_reset_boot_machine(path, 1);
    dll_softpc_machine_test_boot_machine(machine);
    assert(dll_softpc_machine_read_physical(machine, 0x500u, &marker, 1u) ==
        DLL_SOFTPC_MACHINE_OK);
    assert(marker == 0x75u);
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_run_int15_memory_boot_image(const char *path)
{
    dll_softpc_machine_test_smoke_note(__func__);
    unsigned char memory_kib[10] = { 0 };
    dll_softpc_machine *machine = dll_softpc_machine_test_reset_boot_machine(path, 1);
    dll_softpc_machine_test_boot_machine(machine);
    assert(dll_softpc_machine_read_physical(machine, 0x500u, memory_kib,
        sizeof(memory_kib)) == DLL_SOFTPC_MACHINE_OK);
    assert(memory_kib[0] == 0u && memory_kib[1] == 0x3cu);
    assert(memory_kib[3] == 0u); /* AH success */
    assert(memory_kib[4] == 0u && memory_kib[5] == 0xf0u); /* ES */
    assert(memory_kib[6] == 0xf5u && memory_kib[7] == 0xe6u); /* BX */
    assert((memory_kib[8] & 1u) == 0u); /* CF clear */
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_run_int15_block_move_boot_image(const char *path)
{
    unsigned char status[5] = { 0xffu, 0xffu, 0xffu, 0xffu, 0xffu };
    unsigned char copied = 0u;
    dll_softpc_machine_test_smoke_note(__func__);
    dll_softpc_machine *machine = dll_softpc_machine_test_reset_boot_machine(path, 1);
    dll_softpc_machine_test_boot_machine(machine);
    assert(dll_softpc_machine_read_physical(machine, 0x500u, status,
        sizeof(status)) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_read_physical(machine, 0x502u, &copied, 1u) ==
        DLL_SOFTPC_MACHINE_OK);
    assert((status[0] & 0x01u) == 0u && status[1] == 0u);
    if (copied != 0x31u)
        fprintf(stderr,
            "INT 15h/AH=87h copied %02x, flags %02x AX %02x%02x CX %02x%02x\n",
            copied, status[0], status[2], status[1], status[4], status[3]);
    assert(copied == 0x31u);
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_run_a20_boot_image(const char *path)
{
    unsigned char values[3] = { 0u, 0u, 0u };
    dll_softpc_machine_test_smoke_note(__func__);
    dll_softpc_machine *machine = dll_softpc_machine_test_reset_boot_machine(path, 1);
    dll_softpc_machine_test_boot_machine(machine);
    assert(dll_softpc_machine_read_physical(machine, 0x502u, values,
        sizeof(values)) == DLL_SOFTPC_MACHINE_OK);
    assert(values[0] == 0x11u && values[1] == 0x22u && values[2] == 0x33u);
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_run_int16_ascii_boot_image(const char *path)
{
    dll_softpc_machine_test_smoke_note(__func__);
    unsigned char marker = 0;
    dll_softpc_machine *machine = dll_softpc_machine_test_reset_boot_machine(path, 1);
    dll_softpc_machine_test_await_boot_probe(machine);
    assert(dll_softpc_machine_key_scancode(machine, 0x1eu) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_key_scancode(machine, 0x9eu) == DLL_SOFTPC_MACHINE_OK);
    dll_softpc_machine_test_boot_machine(machine);
    dll_softpc_machine_test_release_boot_probe(machine);
    dll_softpc_machine_test_boot_machine(machine);
    assert(dll_softpc_machine_read_physical(machine, 0x500u, &marker, 1u) == DLL_SOFTPC_MACHINE_OK);
    assert(marker == 'a');
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_run_int16_check_boot_image(const char *path)
{
    dll_softpc_machine_test_smoke_note(__func__);
    unsigned char marker = 0;
    dll_softpc_machine *machine = dll_softpc_machine_test_reset_boot_machine(path, 1);
    dll_softpc_machine_test_await_boot_probe(machine);
    assert(dll_softpc_machine_key_scancode(machine, 0x1eu) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_key_scancode(machine, 0x9eu) == DLL_SOFTPC_MACHINE_OK);
    dll_softpc_machine_test_boot_machine(machine);
    dll_softpc_machine_test_release_boot_probe(machine);
    dll_softpc_machine_test_boot_machine(machine);
    assert(dll_softpc_machine_read_physical(machine, 0x500u, &marker, 1u) == DLL_SOFTPC_MACHINE_OK);
    assert(marker == 0x1eu);
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_run_timer_boot_image(const char *path)
{
    dll_softpc_machine_test_smoke_note(__func__);
    unsigned char count[2] = { 0 };
    dll_softpc_machine *machine = dll_softpc_machine_test_reset_boot_machine(path, 1);
    dll_softpc_machine_test_await_boot_probe(machine);
    dll_softpc_machine_set_heartbeat(machine, 0);
    dll_softpc_machine_test_release_boot_probe(machine);
    dll_softpc_machine_test_boot_machine(machine);
    assert(dll_softpc_machine_read_physical(machine, 0x500u, count, sizeof(count)) == DLL_SOFTPC_MACHINE_OK);
    /* Instructions alone cannot consume PIT clocks while the heartbeat is stopped. */
    assert(count[0] == 0x34u && count[1] == 0x12u);
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_run_cmos_boot_image(const char *path)
{
    dll_softpc_machine_test_smoke_note(__func__);
    unsigned char markers[2] = { 0u, 0u };
    dll_softpc_machine *machine = dll_softpc_machine_test_reset_boot_machine(path, 1);
    dll_softpc_machine_test_boot_machine(machine);
    assert(dll_softpc_machine_read_physical(machine, 0x500u, markers,
        sizeof(markers)) == DLL_SOFTPC_MACHINE_OK);
    /* The original CMOS POST derives drive A's type from the GFI image
       backend.  The small fixture is intentionally presented as 1.44 MiB. */
    assert(markers[0] == 0x40u);
    /* The original POST also sees the attached drive through the fixed
       machine's configuration port and publishes DISKETTE_PRESENT. */
    assert(markers[1] == 0x01u);
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_run_text_boot_image(const char *path)
{
    dll_softpc_machine_test_smoke_note(path);
    unsigned char cell[2] = { 0, 0 };
    dll_softpc_machine *machine = dll_softpc_machine_test_reset_boot_machine(path, 1);
    dll_softpc_machine_test_boot_machine(machine);
    assert(dll_softpc_machine_read_physical(machine, 0xb8000u, cell,
        sizeof(cell)) == DLL_SOFTPC_MACHINE_OK);
    assert(cell[0] == 'V');
    assert(cell[1] == 0x07u);
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_run_int10_mode_cursor_boot_image(const char *path)
{
    dll_softpc_machine_test_smoke_note(__func__);
    unsigned char values[4] = { 0, 0, 0, 0 };
    dll_softpc_machine *machine = dll_softpc_machine_test_reset_boot_machine(path, 1);
    dll_softpc_machine_test_boot_machine(machine);
    assert(dll_softpc_machine_read_physical(machine, 0x500u, values,
        sizeof(values)) == DLL_SOFTPC_MACHINE_OK);
    assert(values[0] == 0x03u && values[1] == 0x50u);
    assert(values[2] == 2u && values[3] == 3u);
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_run_int12_boot_image(const char *path)
{
    dll_softpc_machine_test_smoke_note(__func__);
    unsigned char memory_kib[2] = { 0, 0 };
    dll_softpc_machine *machine = dll_softpc_machine_test_reset_boot_machine(path, 1);
    dll_softpc_machine_test_boot_machine(machine);
    assert(dll_softpc_machine_read_physical(machine, 0x500u, memory_kib,
        sizeof(memory_kib)) == DLL_SOFTPC_MACHINE_OK);
    assert(memory_kib[0] == 0x80u && memory_kib[1] == 0x02u);
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_run_int11_boot_image(const char *path, int floppy,
    unsigned short expected)
{
    dll_softpc_machine_test_smoke_note(__func__);
    unsigned char equipment[2] = { 0, 0 };
    dll_softpc_machine *machine = dll_softpc_machine_test_reset_boot_machine(path, floppy);
    dll_softpc_machine_test_boot_machine(machine);
    assert(dll_softpc_machine_read_physical(machine, 0x500u, equipment,
        sizeof(equipment)) == DLL_SOFTPC_MACHINE_OK);
    assert(((unsigned short)equipment[0] |
        ((unsigned short)equipment[1] << 8)) == expected);
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_run_bda_configuration_image(const char *path, int floppy,
    unsigned short expected_equipment)
{
    dll_softpc_machine_test_smoke_note(__func__);
    unsigned char configuration[6] = { 0, 0, 0, 0, 0, 0 };
    unsigned char fixed_disk_count = 0xffu;
    dll_softpc_machine *machine = dll_softpc_machine_test_reset_boot_machine(path, floppy);
    assert(dll_softpc_machine_read_physical(machine, 0x410u, configuration,
        sizeof(configuration)) == DLL_SOFTPC_MACHINE_OK);
    assert(((unsigned short)configuration[0] |
        ((unsigned short)configuration[1] << 8)) == expected_equipment);
    assert(configuration[2] == 0u);
    assert(configuration[3] == 0x80u && configuration[4] == 0x02u);
    assert(configuration[5] == 0u);
    assert(dll_softpc_machine_read_physical(machine, 0x475u, &fixed_disk_count,
        sizeof(fixed_disk_count)) == DLL_SOFTPC_MACHINE_OK);
    assert(fixed_disk_count == (floppy ? 0u : 1u));
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_run_int1a_boot_image(const char *path)
{
    dll_softpc_machine_test_smoke_note(__func__);
    unsigned char ticks[4] = { 0xffu, 0xffu, 0xffu, 0xffu };
    unsigned char bda_ticks[4] = { 0xffu, 0xffu, 0xffu, 0xffu };
    unsigned char complete = 0u;
    dll_softpc_machine *machine = dll_softpc_machine_test_reset_boot_machine(path, 1);
    dll_softpc_machine_test_boot_machine(machine);
    assert(dll_softpc_machine_read_physical(machine, 0x504u, &complete,
        sizeof(complete)) == DLL_SOFTPC_MACHINE_OK);
    assert(complete == 0x55u);
    assert(dll_softpc_machine_read_physical(machine, 0x500u, ticks,
        sizeof(ticks)) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_read_physical(machine, 0x46cu, bda_ticks,
        sizeof(bda_ticks)) == DLL_SOFTPC_MACHINE_OK);
    /* The original time_of_day BOP derives the response from the host clock
       and refreshes the BDA; it does not return the test's earlier 1234h. */
    assert(lib_memory_compare(ticks, bda_ticks, sizeof(ticks)) == 0);
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_run_hdd_pio_boot_image(const char *path)
{
    dll_softpc_machine_test_smoke_note(__func__);
    unsigned char marker = 0;
    dll_softpc_machine *machine = dll_softpc_machine_test_reset_boot_machine(path, 0);
    dll_softpc_machine_test_boot_machine(machine);
    assert(dll_softpc_machine_read_physical(machine, 0x500u, &marker, 1u) == DLL_SOFTPC_MACHINE_OK);
    assert(marker == 0x5au);
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_run_hdd_pio_write_boot_image(const char *path)
{
    dll_softpc_machine_test_smoke_note(__func__);
    unsigned char written[2] = { 0, 0 };
    FILE *file;
    dll_softpc_machine *machine = dll_softpc_machine_test_reset_boot_machine(path, 0);
    dll_softpc_machine_test_boot_machine(machine);
    assert(dll_softpc_machine_destroy(machine) == DLL_SOFTPC_MACHINE_OK);
    file = fopen(path, "rb");
    assert(file != NULL);
    assert(fseek(file, 512L, SEEK_SET) == 0);
    assert(fread(written, 1u, sizeof(written), file) == sizeof(written));
    assert(fclose(file) == 0);
    assert(written[0] == 0x5au && written[1] == 0xa5u);
}

static void dll_softpc_machine_test_debug_requests(dll_softpc_machine *machine)
{
    dll_softpc_machine_vm_driver *adapter;
    emulator_machine_driver driver;
    x86_debug_request request = { .operation = X86_DEBUG_READ_REGISTER, .register_id = X86_DEBUG_EIP };
    x86_debug_response result;
    lib_size size;
    const struct { lib_size length, capacity; lib_u8 bytes; } invalid[] = {
        {0, sizeof(result), 0}, {sizeof(request) - 1u, sizeof(result), 0},
        {sizeof(request), 0, 0}, {sizeof(request), sizeof(result) - 1u, 0},
        {sizeof(request), sizeof(result), X86_DEBUG_BYTES + 1u}
    };
    assert(dll_softpc_machine_vm_driver_create(&adapter, machine) == LIB_STATUS_OK);
    dll_softpc_machine_vm_driver_describe(adapter, &driver);
    for (lib_size i = 0; i < sizeof(invalid) / sizeof(invalid[0]); ++i) {
        request.bytes = invalid[i].bytes;
        size = 99u;
        result.value = 0x55u;
        assert(driver.execute_debug(driver.context, &request, invalid[i].length,
            &result, invalid[i].capacity, &size) == LIB_STATUS_INVALID_ARGUMENT);
        assert(size == 0u && result.value == 0x55u);
    }
    request.bytes = 0u;
    assert(driver.execute_debug(driver.context, &request, sizeof(request),
        &result, sizeof(result), &size) == LIB_STATUS_OK && size == sizeof(result));
    dll_softpc_machine_vm_driver_destroy(adapter);
}

int main(void)
{
    const char *floppy = "softpc-machine-floppy-smoke.img";
    const char *hdd = "softpc-machine-hdd-smoke.img";
    const char *keyboard = "softpc-machine-keyboard-smoke.img";
    const char *int16 = "softpc-machine-int16-smoke.img";
    const char *int1d = "softpc-machine-int1d-smoke.img";
    const char *int75 = "softpc-machine-int75-smoke.img";
    const char *int15_memory = "softpc-machine-int15-memory-smoke.img";
    const char *int15_block_move = "softpc-machine-int15-block-move-smoke.img";
    const char *a20 = "softpc-machine-a20-smoke.img";
    const char *int16_ascii = "softpc-machine-int16-ascii-smoke.img";
    const char *irq1_int16 = "softpc-machine-irq1-int16-smoke.img";
    const char *int16_check = "softpc-machine-int16-check-smoke.img";
    const char *timer = "softpc-machine-timer-smoke.img";
    const char *text = "softpc-machine-text-smoke.img";
    const char *int10 = "softpc-machine-int10-smoke.img";
    const char *int10_mode_cursor = "softpc-machine-int10-mode-cursor-smoke.img";
    const char *int12 = "softpc-machine-int12-smoke.img";
    const char *int11 = "softpc-machine-int11-smoke.img";
    const char *int1a = "softpc-machine-int1a-smoke.img";
    const char *hdd_pio = "softpc-machine-hdd-pio-smoke.img";
    const char *hdd_pio_write = "softpc-machine-hdd-pio-write-smoke.img";
    dll_softpc_machine_options dual_media = { floppy, hdd };
    dll_softpc_machine *dual_machine = NULL;
    dll_softpc_test_write_marker_sector(floppy, 0x42u);
    dll_softpc_test_write_marker_sector(hdd, 0x77u);
    dll_softpc_machine_test_write_keyboard_boot_image(keyboard);
    dll_softpc_machine_test_write_int16_boot_image(int16);
    dll_softpc_machine_test_write_int1d_boot_image(int1d);
    dll_softpc_machine_test_write_int75_boot_image(int75);
    dll_softpc_machine_test_write_int15_memory_boot_image(int15_memory);
    dll_softpc_machine_test_write_int15_block_move_boot_image(int15_block_move);
    dll_softpc_machine_test_write_a20_boot_image(a20);
    dll_softpc_machine_test_write_int16_ascii_boot_image(int16_ascii);
    dll_softpc_machine_test_write_irq1_int16_boot_image(irq1_int16);
    dll_softpc_machine_test_write_int16_check_boot_image(int16_check);
    dll_softpc_machine_test_write_timer_boot_image(timer);
    dll_softpc_machine_test_write_cmos_boot_image("softpc-smoke-cmos.img");
    dll_softpc_machine_test_write_text_boot_image(text);
    dll_softpc_machine_test_write_int10_boot_image(int10);
    dll_softpc_machine_test_write_int10_mode_cursor_boot_image(int10_mode_cursor);
    dll_softpc_machine_test_write_int12_boot_image(int12);
    dll_softpc_machine_test_write_int11_boot_image(int11);
    dll_softpc_machine_test_write_int1a_boot_image(int1a);
    dll_softpc_machine_test_write_hdd_pio_boot_image(hdd_pio);
    dll_softpc_machine_test_write_hdd_pio_write_boot_image(hdd_pio_write);
    assert(dll_softpc_machine_create(&dual_media, &dual_machine) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_reset(dual_machine) == DLL_SOFTPC_MACHINE_OK);
    dll_softpc_machine_test_debug_requests(dual_machine);
    assert(dll_softpc_test_execute(dual_machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0x7c05u) == DLL_SOFTPC_MACHINE_OK);
    {
        unsigned char marker = 0u;
        unsigned char fixed_disk_count = 0u;
        assert(dll_softpc_machine_read_physical(dual_machine, 0x500u, &marker, 1u) ==
            DLL_SOFTPC_MACHINE_OK);
        assert(dll_softpc_machine_read_physical(dual_machine, 0x475u,
            &fixed_disk_count, 1u) == DLL_SOFTPC_MACHINE_OK);
        assert(marker == 0x42u && fixed_disk_count == 1u);
    }
    dll_softpc_machine_destroy(dual_machine);
    dll_softpc_machine_test_run_boot_image(floppy, 1, 0x42u);
    dll_softpc_machine_test_run_boot_image(hdd, 0, 0x77u);
    dll_softpc_machine_test_run_keyboard_boot_image(keyboard);
    dll_softpc_machine_test_run_int16_boot_image(int16);
    dll_softpc_machine_test_run_int1d_boot_image(int1d);
    dll_softpc_machine_test_run_int75_boot_image(int75);
    dll_softpc_machine_test_run_int15_memory_boot_image(int15_memory);
    dll_softpc_machine_test_run_int15_block_move_boot_image(int15_block_move);
    dll_softpc_machine_test_run_a20_boot_image(a20);
    dll_softpc_machine_test_run_int16_ascii_boot_image(int16_ascii);
    dll_softpc_machine_test_run_int16_boot_image(irq1_int16);
    dll_softpc_machine_test_run_int16_check_boot_image(int16_check);
    dll_softpc_machine_test_run_timer_boot_image(timer);
    dll_softpc_machine_test_run_cmos_boot_image("softpc-smoke-cmos.img");
    dll_softpc_machine_test_run_text_boot_image(text);
    dll_softpc_machine_test_run_text_boot_image(int10);
    dll_softpc_machine_test_run_int10_mode_cursor_boot_image(int10_mode_cursor);
    dll_softpc_machine_test_run_int12_boot_image(int12);
    dll_softpc_machine_test_run_int11_boot_image(int11, 1, 0xc821u);
    dll_softpc_machine_test_run_int11_boot_image(int11, 0, 0xc821u);
    dll_softpc_machine_test_run_bda_configuration_image(floppy, 1, 0xc821u);
    dll_softpc_machine_test_run_bda_configuration_image(hdd, 0, 0xc821u);
    dll_softpc_machine_test_run_int1a_boot_image(int1a);
    dll_softpc_machine_test_run_hdd_pio_boot_image(hdd_pio);
    dll_softpc_machine_test_run_hdd_pio_write_boot_image(hdd_pio_write);
    assert(dll_softpc_test_remove_image(floppy));
    assert(dll_softpc_test_remove_image(hdd));
    assert(dll_softpc_test_remove_image(keyboard));
    assert(dll_softpc_test_remove_image(int16));
    assert(dll_softpc_test_remove_image(int1d));
    assert(dll_softpc_test_remove_image(int75));
    assert(dll_softpc_test_remove_image(int15_memory));
    assert(dll_softpc_test_remove_image(int15_block_move));
    assert(dll_softpc_test_remove_image(a20));
    assert(dll_softpc_test_remove_image(int16_ascii));
    assert(dll_softpc_test_remove_image(irq1_int16));
    assert(dll_softpc_test_remove_image(int16_check));
    assert(dll_softpc_test_remove_image(timer));
    assert(dll_softpc_test_remove_image("softpc-smoke-cmos.img"));
    assert(dll_softpc_test_remove_image(text));
    assert(dll_softpc_test_remove_image(int10));
    assert(dll_softpc_test_remove_image(int10_mode_cursor));
    assert(dll_softpc_test_remove_image(int12));
    assert(dll_softpc_test_remove_image(int11));
    assert(dll_softpc_test_remove_image(int1a));
    assert(dll_softpc_test_remove_image(hdd_pio));
    assert(dll_softpc_test_remove_image(hdd_pio_write));
    return 0;
}
