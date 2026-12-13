#include "../fixture_execution.h"
#include "lib/types/types_interface.h"
#include "machine/machine.h"
#include "machine/input.h"
#include "../fixture_cleanup.h"

#include <assert.h>
#include <stdio.h>

static void softpc_machine_smoke_note(const char *name)
{
    if (getenv("SOFTPC_MACHINE_SMOKE_PROGRESS") != NULL) {
        fprintf(stderr, "softpc-machine-smoke: %s\n", name);
        fflush(stderr);
    }
}
static void write_boot_image(const char *path, unsigned char marker)
{
    unsigned char sector[512] = { 0 };
    FILE *file;
    /* mov byte ptr [0500],42; jmp $ */
    sector[0] = 0xc6u; sector[1] = 0x06u; sector[2] = 0x00u;
    sector[3] = 0x05u; sector[4] = marker; sector[5] = 0xebu; sector[6] = 0xfeu;
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
}

static void write_keyboard_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    FILE *file;
    /* in al,60h; mov [0500],al; jmp $ */
    sector[0] = 0xe4u; sector[1] = 0x60u; sector[2] = 0xa2u;
    sector[3] = 0x00u; sector[4] = 0x05u; sector[5] = 0xebu; sector[6] = 0xfeu;
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
}

static void write_int16_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    FILE *file;
    /* Set [0501] when firmware boot has completed, then wait for the test
       to release the probe into the original INT 16h service. */
    unsigned char program[] = {
        0xc6u, 0x06u, 0x01u, 0x05u, 0x55u, 0xebu, 0xfeu,
        0x30u, 0xe4u, 0xcdu, 0x16u, 0x88u, 0xe0u, 0xa2u,
        0x00u, 0x05u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
}

static void write_int1d_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    FILE *file;
    /* A conventional boot sector is only the reset carrier for the IVT
       assertion below.  INT 1Dh itself is a Video Parameter Table pointer,
       not an executable service. */
    unsigned char program[] = {
        0xcdu, 0x1du, 0xc6u, 0x06u, 0x00u, 0x05u, 0x1du, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
}

static void write_int75_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    FILE *file;
    /* The x87 IRQ vector is ROM BOP 75h followed by INT 02h cleanup. */
    unsigned char program[] = {
        0xcdu, 0x75u, 0xc6u, 0x06u, 0x00u, 0x05u, 0x75u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
}

static void write_int15_memory_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    FILE *file;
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
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
}

static void write_int15_block_move_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    FILE *file;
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
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
}

static void write_a20_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    FILE *file;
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
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
}

static void write_int16_ascii_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    FILE *file;
    /* Pause after firmware boot; the test then injects a real host key. */
    unsigned char program[] = {
        0xc6u, 0x06u, 0x01u, 0x05u, 0x55u, 0xebu, 0xfeu,
        0x30u, 0xe4u, 0xcdu, 0x16u, 0xa2u, 0x00u, 0x05u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
}

static void write_irq1_int16_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    FILE *file;
    /* Pause after firmware boot; IRQ1 must return cleanly before INT 16h. */
    unsigned char program[] = {
        0xc6u, 0x06u, 0x01u, 0x05u, 0x55u, 0xebu, 0xfeu,
        0xfbu, 0x90u, 0x30u, 0xe4u, 0xcdu, 0x16u, 0x88u, 0xe0u,
        0xa2u, 0x00u, 0x05u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
}

static void write_int16_check_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    FILE *file;
    /* Pause after firmware boot, then check and consume the queued key. */
    unsigned char program[] = {
        0xc6u, 0x06u, 0x01u, 0x05u, 0x55u, 0xebu, 0xfeu,
        0xb4u, 0x01u, 0xcdu, 0x16u, 0x30u, 0xe4u, 0xcdu, 0x16u,
        0x88u, 0xe0u, 0xa2u, 0x00u, 0x05u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
}

static void write_timer_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    FILE *file;
    /* program PIT channel 0 with 1234h; read its low byte into [0500]. */
    unsigned char program[] = {
        0xb0u, 0x34u, 0xe6u, 0x43u, 0xb0u, 0x34u, 0xe6u, 0x40u,
        0xb0u, 0x12u, 0xe6u, 0x40u, 0xe4u, 0x40u, 0xa2u, 0x00u,
        0x05u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
}

static void write_cmos_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    FILE *file;
    /* Read original CMOS_DISKETTE (10h) and CMOS_EQUIP (14h). */
    unsigned char program[] = {
        0xb0u, 0x10u, 0xe6u, 0x70u, 0xe4u, 0x71u, 0xa2u,
        0x00u, 0x05u, 0xb0u, 0x14u, 0xe6u, 0x70u, 0xe4u,
        0x71u, 0xa2u, 0x01u, 0x05u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
}

static void write_text_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    FILE *file;
    /* mov ax,b800; mov es,ax; mov word es:[0],0756; jmp $ */
    unsigned char program[] = {
        0xb8u, 0x00u, 0xb8u, 0x8eu, 0xc0u, 0x26u, 0xc7u, 0x06u,
        0x00u, 0x00u, 0x56u, 0x07u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
}

static void write_int10_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    FILE *file;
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
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
}

static void write_int10_mode_cursor_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    FILE *file;
    /* Query mode, set cursor to 2:3, query it, and expose all results. */
    unsigned char program[] = {
        0xb4u, 0x0fu, 0xcdu, 0x10u, 0xa3u, 0x00u, 0x05u,
        0xb4u, 0x02u, 0xb6u, 0x02u, 0xb2u, 0x03u, 0xcdu, 0x10u,
        0xb4u, 0x03u, 0xcdu, 0x10u, 0x88u, 0xf0u, 0xa2u, 0x02u,
        0x05u, 0x88u, 0xd0u, 0xa2u, 0x03u, 0x05u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
}

static void write_int12_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    FILE *file;
    /* int 12h; mov [0500],ax; jmp $ */
    unsigned char program[] = {
        0xcdu, 0x12u, 0xa3u, 0x00u, 0x05u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
}

static void write_int11_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    FILE *file;
    /* INT 11h; store equipment word at 0500h; jmp $. */
    unsigned char program[] = {
        0xcdu, 0x11u, 0xa3u, 0x00u, 0x05u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
}

static void write_int1a_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    FILE *file;
    /* Keep IRQ updates out of this INT 1Ah result/BDA comparison. Store the
       complete tuple and a completion marker; a legitimate zero is valid. */
    unsigned char program[] = {
        0xfau, 0xc7u, 0x06u, 0x6cu, 0x04u, 0x34u, 0x12u,
        0xc7u, 0x06u, 0x6eu, 0x04u, 0x00u, 0x00u, 0xb4u, 0x00u,
        0xcdu, 0x1au, 0x89u, 0x16u, 0x00u, 0x05u, 0x89u, 0x0eu,
        0x02u, 0x05u, 0xc6u, 0x06u, 0x04u, 0x05u, 0x55u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
}

static void write_hdd_pio_boot_image(const char *path)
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

static void write_int13_boot_image(const char *path, unsigned char drive,
    unsigned char head, unsigned char sector, unsigned char marker)
{
    unsigned char image[64u * 512u] = { 0 };
    FILE *file;
    unsigned int lba;
    unsigned int bytes;
    unsigned char program[] = {
        0xb4u, 0x02u, 0xb0u, 0x01u, 0xb5u, 0x00u, 0xb1u, 0x02u,
        0xb6u, 0x00u, 0xb2u, 0x00u, 0xbbu, 0x00u, 0x06u, 0xcdu,
        0x13u, 0xa0u, 0x00u, 0x06u, 0xa2u, 0x00u, 0x05u, 0xebu, 0xfeu
    };
    program[7] = sector;
    program[9] = head;
    program[11] = drive;
    lba = (unsigned int)head * (drive < 0x80u ? 18u : 63u) +
        (unsigned int)sector - 1u;
    lib_memory_copy(image, program, sizeof(program));
    image[510] = 0x55u; image[511] = 0xaau;
    image[lba * 512u] = marker;
    bytes = (lba + 1u) * 512u;
    if (bytes < 1024u) bytes = 1024u;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(image, 1u, bytes, file) == bytes);
    assert(fclose(file) == 0);
}

static void write_hdd_pio_write_boot_image(const char *path)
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

static void write_hdd_identify_boot_image(const char *path)
{
    unsigned char image[1024] = { 0 };
    FILE *file;
    /* IDENTIFY DEVICE; copy word 0 and LBA sector-count word 60 to RAM. */
    unsigned char program[] = {
        0xbau, 0xf7u, 0x01u, 0xb0u, 0xecu, 0xeeu, 0xbau, 0xf0u,
        0x01u, 0xedu, 0xa3u, 0x00u, 0x05u, 0xb9u, 0x3bu, 0x00u,
        0xedu, 0xe2u, 0xfdu, 0xedu, 0xa3u, 0x02u, 0x05u, 0xebu,
        0xfeu
    };
    lib_memory_copy(image, program, sizeof(program));
    image[510] = 0x55u; image[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(image, 1u, sizeof(image), file) == sizeof(image));
    assert(fclose(file) == 0);
}

static void write_int13_multi_boot_image(const char *path, unsigned char drive,
    unsigned char first_marker, unsigned char second_marker)
{
    unsigned char image[64u * 512u] = { 0 };
    FILE *file;
    /* Read CHS 0/0/sectors 2-3 into 0000:0600, then expose both bytes. */
    unsigned char program[] = {
        0xb4u, 0x02u, 0xb0u, 0x02u, 0xb5u, 0x00u, 0xb1u, 0x02u,
        0xb6u, 0x00u, 0xb2u, 0x00u, 0xbbu, 0x00u, 0x06u, 0xcdu,
        0x13u, 0xa0u, 0x00u, 0x06u, 0xa2u, 0x00u, 0x05u, 0xa0u,
        0x00u, 0x08u, 0xa2u, 0x01u, 0x05u, 0xebu, 0xfeu
    };
    program[11] = drive;
    lib_memory_copy(image, program, sizeof(program));
    image[510] = 0x55u; image[511] = 0xaau;
    image[1u * 512u] = first_marker;
    image[2u * 512u] = second_marker;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(image, 1u, sizeof(image), file) == sizeof(image));
    assert(fclose(file) == 0);
}

static void write_int13_360k_boot_image(const char *path)
{
    unsigned char *image = lib_allocate_zero(1u, 368640u);
    FILE *file;
    /* Read CHS 0/1/1.  On 360 KiB media this is LBA 9, not LBA 18. */
    unsigned char program[] = {
        0xb4u, 0x02u, 0xb0u, 0x01u, 0xb5u, 0x00u, 0xb1u, 0x01u,
        0xb6u, 0x01u, 0xb2u, 0x00u, 0xbbu, 0x00u, 0x06u, 0xcdu,
        0x13u, 0xa0u, 0x00u, 0x06u, 0xa2u, 0x00u, 0x05u, 0xebu, 0xfeu
    };
    assert(image != NULL);
    lib_memory_copy(image, program, sizeof(program));
    image[510] = 0x55u; image[511] = 0xaau;
    image[9u * 512u] = 0x74u;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(image, 1u, 368640u, file) == 368640u);
    assert(fclose(file) == 0);
    lib_release(image);
}

static void write_int13_bpb_hdd_boot_image(const char *path)
{
    unsigned char image[64u * 512u] = { 0 };
    FILE *file;
    /* Read CHS 0/1/1.  The partition BPB declares 17 sectors/track. */
    unsigned char program[] = {
        0xb4u, 0x02u, 0xb0u, 0x01u, 0xb5u, 0x00u, 0xb1u, 0x01u,
        0xb6u, 0x01u, 0xb2u, 0x80u, 0xbbu, 0x00u, 0x06u, 0xcdu,
        0x13u, 0xa0u, 0x00u, 0x06u, 0xa2u, 0x00u, 0x05u, 0xebu, 0xfeu
    };
    lib_memory_copy(image, program, sizeof(program));
    image[446u + 4u] = 0x06u;
    image[446u + 8u] = 1u;
    image[446u + 12u] = 63u;
    image[510] = 0x55u; image[511] = 0xaau;
    image[512u + 24u] = 17u;
    image[512u + 26u] = 4u;
    image[17u * 512u] = 0x75u;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(image, 1u, sizeof(image), file) == sizeof(image));
    assert(fclose(file) == 0);
}

static void write_int13_high_segment_hdd_boot_image(const char *path)
{
    enum { target_lba = 308, target_offset = 0x1f9 };
    unsigned char *image = lib_allocate_zero(1u, (target_lba + 1u) * 512u);
    FILE *file;
    /* Read a high LBA to 0070:125a and expose the byte at +01f9h. */
    unsigned char program[] = {
        0xfau, 0x31u, 0xc0u, 0x8eu, 0xd8u, 0xb8u, 0x70u, 0x00u,
        0x8eu, 0xc0u, 0xb4u, 0x02u, 0xb0u, 0x01u, 0xb5u, 0x00u,
        0xb1u, 0x39u, 0xb6u, 0x04u, 0xb2u, 0x80u, 0xbbu, 0x5au,
        0x12u, 0xcdu, 0x13u, 0x26u, 0xa0u, 0x53u, 0x14u, 0xa2u,
        0x00u, 0x05u, 0xebu, 0xfeu
    };
    assert(image != NULL);
    lib_memory_copy(image, program, sizeof(program));
    image[510u] = 0x55u; image[511u] = 0xaau;
    image[target_lba * 512u + target_offset] = 0x5au;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(image, 1u, (target_lba + 1u) * 512u, file) ==
        (target_lba + 1u) * 512u);
    assert(fclose(file) == 0);
    lib_release(image);
}

static void write_int13_reset_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    FILE *file;
    /* xor ah,ah; int 13h; mov byte ptr [0500],76h; jmp $ */
    unsigned char program[] = {
        0x30u, 0xe4u, 0xcdu, 0x13u, 0xc6u, 0x06u, 0x00u,
        0x05u, 0x76u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
}

static void write_int13_write_boot_image(const char *path)
{
    unsigned char image[1024] = { 0 };
    FILE *file;
    /* Write byte 5Ah at 0000:0600 through INT 13h CHS 0/0/2. */
    unsigned char program[] = {
        0xfau, 0x31u, 0xc0u, 0x8eu, 0xd8u, 0x8eu, 0xc0u,
        0xc6u, 0x06u, 0x00u, 0x06u, 0x5au, 0xb4u, 0x03u,
        0xb0u, 0x01u, 0xb5u, 0x00u, 0xb1u, 0x02u, 0xb6u,
        0x00u, 0xb2u, 0x00u, 0xbbu, 0x00u, 0x06u, 0xcdu,
        0x13u, 0xebu, 0xfeu
    };
    lib_memory_copy(image, program, sizeof(program));
    image[510] = 0x55u; image[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(image, 1u, sizeof(image), file) == sizeof(image));
    assert(fclose(file) == 0);
}

static void write_int13_parameters_boot_image(const char *path)
{
    unsigned char sector[512] = { 0 };
    FILE *file;
    /* AH=08h; store CL(sectors/track) and DH(max head). */
    unsigned char program[] = {
        0xb4u, 0x08u, 0xcdu, 0x13u, 0x88u, 0xc8u, 0xa2u, 0x00u,
        0x05u, 0x88u, 0xf0u, 0xa2u, 0x01u, 0x05u, 0xebu, 0xfeu
    };
    lib_memory_copy(sector, program, sizeof(program));
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
}

static void boot_machine(softpc_machine *machine)
{
    /* Execute through the real DEBUG counter, then inspect the fixture's
       completed guest work. No independent host-boundary counter. */
    assert(softpc_test_execute(machine, X86_DEBUG_EXECUTION_TRACE, 96000u) == SOFTPC_MACHINE_OK);
}

static void release_boot_probe(softpc_machine *machine)
{
    unsigned char release[] = { 0xebu, 0x00u };
    assert(softpc_machine_write_physical(machine, 0x7c05u, release,
        sizeof(release)) == SOFTPC_MACHINE_OK);
}

static void await_boot_probe(softpc_machine *machine)
{
    unsigned char ready = 0u;
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0x501u, &ready, 1u) ==
        SOFTPC_MACHINE_OK);
    assert(ready == 0x55u);
}

static void check_watch_combinations(softpc_machine *machine)
{
    softpc_debug_state state = { 0 };
    lib_bool enabled[3] = { 0 };
    lib_u32 addresses[3] = { 0 };
    x86_debug_response result;
    /* All combinations, repeated set/clear, address replacement and isolation. */
    for (unsigned combination = 0u; combination < 8u; ++combination) {
        for (unsigned kind = 0u; kind < 3u; ++kind) {
            enabled[kind] = (combination & (1u << kind)) != 0u;
            if (enabled[kind]) addresses[kind] = 0x100u + combination * 3u + kind;
            const x86_debug_request request = {
                .operation = enabled[kind] ? X86_DEBUG_SET_WATCH : X86_DEBUG_CLEAR_WATCH,
                .watch_kind = kind, .address = addresses[kind] };
            for (unsigned repeat = 0u; repeat < 2u; ++repeat) {
                assert(softpc_machine_debug(machine, &state, &request, &result) == LIB_STATUS_OK);
                assert(result.enabled == enabled[kind] && result.value == addresses[kind]);
                for (unsigned other = 0u; other < 3u; ++other) {
                    const x86_debug_request query = {
                        .operation = X86_DEBUG_GET_WATCH, .watch_kind = other };
                    assert(softpc_machine_debug(machine, &state, &query, &result) == LIB_STATUS_OK);
                    assert(result.enabled == enabled[other] && result.value == addresses[other]);
                }
            }
        }
    }
    for (int invalid = -1; invalid <= 3; invalid += 4) {
        const x86_debug_request request = {
            .operation = X86_DEBUG_SET_WATCH, .watch_kind = (x86_debug_watch_kind)invalid };
        assert(softpc_machine_debug(machine, &state, &request, &result) == LIB_STATUS_INVALID_ARGUMENT);
    }
}

static void run_boot_image(const char *path, int floppy, unsigned char expected)
{
    softpc_machine_smoke_note(__func__);
    unsigned char marker = 0;
    softpc_machine_options options = { NULL, NULL };
    softpc_machine *machine = NULL;
    if (floppy) options.floppy_path = path;
    else options.hard_disk_path = path;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    check_watch_combinations(machine);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0x500u, &marker, 1u) == SOFTPC_MACHINE_OK);
    assert(marker == expected);
    softpc_machine_destroy(machine);
}

static void run_keyboard_boot_image(const char *path)
{
    softpc_machine_smoke_note(__func__);
    unsigned char marker = 0;
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_key_scancode(machine, 0x1eu) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0x500u, &marker, 1u) == SOFTPC_MACHINE_OK);
    assert(marker == 0x1eu);
    /* Exercise the public-key -> private adapter -> original keycode path. */
    kvm_input_event event = { 0 };
    event.type = KVM_EVENT_KEY;
    event.data.key.key = BASE_KEY_BREAK;
    event.data.key.pressed = LIB_TRUE;
    event.data.key.scan_code = 133u;
    assert(!vm_keyboard_inject_machine_event(machine, &event));
    event.data.key.flags = BASE_KEY_FLAG_EXTENDED;
    event.data.key.scan_code = 84u;
    assert(!vm_keyboard_inject_machine_event(machine, &event));
    event.data.key.scan_code = 0x46u;
    assert(vm_keyboard_inject_machine_event(machine, &event));
    event.data.key.pressed = LIB_FALSE;
    assert(vm_keyboard_inject_machine_event(machine, &event));
    softpc_machine_destroy(machine);
}

static void run_int16_boot_image(const char *path)
{
    softpc_machine_smoke_note(__func__);
    unsigned char marker = 0;
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    await_boot_probe(machine);
    assert(softpc_machine_key_scancode(machine, 0x1eu) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    release_boot_probe(machine);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0x500u, &marker, 1u) == SOFTPC_MACHINE_OK);
    assert(marker == 0x1eu);
    softpc_machine_destroy(machine);
}

static void run_int1d_boot_image(const char *path)
{
    softpc_machine_smoke_note(__func__);
    unsigned char vector[4] = { 0u };
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    /* Original reset.c exposes the Video Parameter Table through INT 1Dh.
       It intentionally does not install an IRET/BOP handler at that vector. */
    assert(softpc_machine_read_physical(machine, 0x1du * 4u, vector,
        sizeof(vector)) ==
        SOFTPC_MACHINE_OK);
    assert(vector[0] == 0xa4u && vector[1] == 0xf0u &&
        vector[2] == 0x00u && vector[3] == 0xf0u);
    softpc_machine_destroy(machine);
}

static void run_int75_boot_image(const char *path)
{
    softpc_machine_smoke_note(__func__);
    unsigned char marker = 0u;
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0x500u, &marker, 1u) ==
        SOFTPC_MACHINE_OK);
    assert(marker == 0x75u);
    softpc_machine_destroy(machine);
}

static void run_int15_memory_boot_image(const char *path)
{
    softpc_machine_smoke_note(__func__);
    unsigned char memory_kib[10] = { 0 };
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0x500u, memory_kib,
        sizeof(memory_kib)) == SOFTPC_MACHINE_OK);
    assert(memory_kib[0] == 0u && memory_kib[1] == 0x3cu);
    assert(memory_kib[3] == 0u); /* AH success */
    assert(memory_kib[4] == 0u && memory_kib[5] == 0xf0u); /* ES */
    assert(memory_kib[6] == 0xf5u && memory_kib[7] == 0xe6u); /* BX */
    assert((memory_kib[8] & 1u) == 0u); /* CF clear */
    softpc_machine_destroy(machine);
}

static void run_int15_block_move_boot_image(const char *path)
{
    unsigned char status[5] = { 0xffu, 0xffu, 0xffu, 0xffu, 0xffu };
    unsigned char copied = 0u;
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;
    softpc_machine_smoke_note(__func__);
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0x500u, status,
        sizeof(status)) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_read_physical(machine, 0x502u, &copied, 1u) ==
        SOFTPC_MACHINE_OK);
    assert((status[0] & 0x01u) == 0u && status[1] == 0u);
    if (copied != 0x31u)
        fprintf(stderr,
            "INT 15h/AH=87h copied %02x, flags %02x AX %02x%02x CX %02x%02x\n",
            copied, status[0], status[2], status[1], status[4], status[3]);
    assert(copied == 0x31u);
    softpc_machine_destroy(machine);
}

static void run_a20_boot_image(const char *path)
{
    unsigned char values[3] = { 0u, 0u, 0u };
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;
    softpc_machine_smoke_note(__func__);
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0x502u, values,
        sizeof(values)) == SOFTPC_MACHINE_OK);
    assert(values[0] == 0x11u && values[1] == 0x22u && values[2] == 0x33u);
    softpc_machine_destroy(machine);
}

static void run_int16_ascii_boot_image(const char *path)
{
    softpc_machine_smoke_note(__func__);
    unsigned char marker = 0;
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    await_boot_probe(machine);
    assert(softpc_machine_key_scancode(machine, 0x1eu) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_key_scancode(machine, 0x9eu) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    release_boot_probe(machine);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0x500u, &marker, 1u) == SOFTPC_MACHINE_OK);
    assert(marker == 'a');
    softpc_machine_destroy(machine);
}

static void run_irq1_int16_boot_image(const char *path)
{
    softpc_machine_smoke_note(__func__);
    unsigned char marker = 0;
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    await_boot_probe(machine);
    assert(softpc_machine_key_scancode(machine, 0x1eu) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    release_boot_probe(machine);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0x500u, &marker,
        1u) == SOFTPC_MACHINE_OK);
    assert(marker == 0x1eu);
    softpc_machine_destroy(machine);
}

static void run_int16_check_boot_image(const char *path)
{
    softpc_machine_smoke_note(__func__);
    unsigned char marker = 0;
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    await_boot_probe(machine);
    assert(softpc_machine_key_scancode(machine, 0x1eu) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_key_scancode(machine, 0x9eu) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    release_boot_probe(machine);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0x500u, &marker, 1u) == SOFTPC_MACHINE_OK);
    assert(marker == 0x1eu);
    softpc_machine_destroy(machine);
}

static void run_int13_parameters_boot_image(const char *path)
{
    softpc_machine_smoke_note(__func__);
    unsigned char values[2] = { 0, 0 };
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0x500u, values, sizeof(values)) == SOFTPC_MACHINE_OK);
    assert(values[0] == 18u && values[1] == 1u);
    softpc_machine_destroy(machine);
}

static void run_timer_boot_image(const char *path)
{
    softpc_machine_smoke_note(__func__);
    unsigned char marker = 0;
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0x500u, &marker, 1u) == SOFTPC_MACHINE_OK);
    /* The original 8253 advances between the guest's load and read I/O
       instructions; the old standalone PIT incorrectly returned 34h. */
    assert(marker == 0x71u);
    softpc_machine_destroy(machine);
}

static void run_cmos_boot_image(const char *path)
{
    softpc_machine_smoke_note(__func__);
    unsigned char markers[2] = { 0u, 0u };
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0x500u, markers,
        sizeof(markers)) == SOFTPC_MACHINE_OK);
    /* The original CMOS POST derives drive A's type from the GFI image
       backend.  The small fixture is intentionally presented as 1.44 MiB. */
    assert(markers[0] == 0x40u);
    /* The original POST also sees the attached drive through the fixed
       machine's configuration port and publishes DISKETTE_PRESENT. */
    assert(markers[1] == 0x01u);
    softpc_machine_destroy(machine);
}

static void run_text_boot_image(const char *path)
{
    softpc_machine_smoke_note(__func__);
    unsigned char cell[2] = { 0, 0 };
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0xb8000u, cell,
        sizeof(cell)) == SOFTPC_MACHINE_OK);
    assert(cell[0] == 'V');
    assert(cell[1] == 0x07u);
    softpc_machine_destroy(machine);
}

static void run_int10_boot_image(const char *path)
{
    softpc_machine_smoke_note(__func__);
    unsigned char cell[2] = { 0, 0 };
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0xb8000u, cell,
        sizeof(cell)) == SOFTPC_MACHINE_OK);
    assert(cell[0] == 'V');
    assert(cell[1] == 0x07u);
    softpc_machine_destroy(machine);
}

static void run_int10_mode_cursor_boot_image(const char *path)
{
    softpc_machine_smoke_note(__func__);
    unsigned char values[4] = { 0, 0, 0, 0 };
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0x500u, values,
        sizeof(values)) == SOFTPC_MACHINE_OK);
    assert(values[0] == 0x03u && values[1] == 0x50u);
    assert(values[2] == 2u && values[3] == 3u);
    softpc_machine_destroy(machine);
}

static void run_int12_boot_image(const char *path)
{
    softpc_machine_smoke_note(__func__);
    unsigned char memory_kib[2] = { 0, 0 };
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0x500u, memory_kib,
        sizeof(memory_kib)) == SOFTPC_MACHINE_OK);
    assert(memory_kib[0] == 0x80u && memory_kib[1] == 0x02u);
    softpc_machine_destroy(machine);
}

static void run_int11_boot_image(const char *path, int floppy,
    unsigned short expected)
{
    softpc_machine_smoke_note(__func__);
    unsigned char equipment[2] = { 0, 0 };
    softpc_machine_options options = { NULL, NULL };
    softpc_machine *machine = NULL;
    if (floppy) options.floppy_path = path;
    else options.hard_disk_path = path;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0x500u, equipment,
        sizeof(equipment)) == SOFTPC_MACHINE_OK);
    assert(((unsigned short)equipment[0] |
        ((unsigned short)equipment[1] << 8)) == expected);
    softpc_machine_destroy(machine);
}

static void run_bda_configuration_image(const char *path, int floppy,
    unsigned short expected_equipment)
{
    softpc_machine_smoke_note(__func__);
    unsigned char configuration[6] = { 0, 0, 0, 0, 0, 0 };
    unsigned char fixed_disk_count = 0xffu;
    softpc_machine_options options = { NULL, NULL };
    softpc_machine *machine = NULL;
    if (floppy) options.floppy_path = path;
    else options.hard_disk_path = path;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_read_physical(machine, 0x410u, configuration,
        sizeof(configuration)) == SOFTPC_MACHINE_OK);
    assert(((unsigned short)configuration[0] |
        ((unsigned short)configuration[1] << 8)) == expected_equipment);
    assert(configuration[2] == 0u);
    assert(configuration[3] == 0x80u && configuration[4] == 0x02u);
    assert(configuration[5] == 0u);
    assert(softpc_machine_read_physical(machine, 0x475u, &fixed_disk_count,
        sizeof(fixed_disk_count)) == SOFTPC_MACHINE_OK);
    assert(fixed_disk_count == (floppy ? 0u : 1u));
    softpc_machine_destroy(machine);
}

static void run_int1a_boot_image(const char *path)
{
    softpc_machine_smoke_note(__func__);
    unsigned char ticks[4] = { 0xffu, 0xffu, 0xffu, 0xffu };
    unsigned char bda_ticks[4] = { 0xffu, 0xffu, 0xffu, 0xffu };
    unsigned char complete = 0u;
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0x504u, &complete,
        sizeof(complete)) == SOFTPC_MACHINE_OK);
    assert(complete == 0x55u);
    assert(softpc_machine_read_physical(machine, 0x500u, ticks,
        sizeof(ticks)) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_read_physical(machine, 0x46cu, bda_ticks,
        sizeof(bda_ticks)) == SOFTPC_MACHINE_OK);
    /* The original time_of_day BOP derives the response from the host clock
       and refreshes the BDA; it does not return the test's earlier 1234h. */
    assert(lib_memory_compare(ticks, bda_ticks, sizeof(ticks)) == 0);
    softpc_machine_destroy(machine);
}

static void run_hdd_pio_boot_image(const char *path)
{
    softpc_machine_smoke_note(__func__);
    unsigned char marker = 0;
    softpc_machine_options options = { NULL, path };
    softpc_machine *machine = NULL;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0x500u, &marker, 1u) == SOFTPC_MACHINE_OK);
    assert(marker == 0x5au);
    softpc_machine_destroy(machine);
}

static void run_int13_boot_image(const char *path, int floppy, unsigned char expected)
{
    softpc_machine_smoke_note(__func__);
    unsigned char marker = 0;
    softpc_machine_options options = { NULL, NULL };
    softpc_machine *machine = NULL;
    if (floppy) options.floppy_path = path;
    else options.hard_disk_path = path;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0x500u, &marker, 1u) == SOFTPC_MACHINE_OK);
    assert(marker == expected);
    softpc_machine_destroy(machine);
}

static void run_hdd_pio_write_boot_image(const char *path)
{
    softpc_machine_smoke_note(__func__);
    unsigned char written[2] = { 0, 0 };
    softpc_machine_options options = { NULL, path };
    softpc_machine *machine = NULL;
    FILE *file;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    softpc_machine_destroy(machine);
    file = fopen(path, "rb");
    assert(file != NULL);
    assert(fseek(file, 512L, SEEK_SET) == 0);
    assert(fread(written, 1u, sizeof(written), file) == sizeof(written));
    assert(fclose(file) == 0);
    assert(written[0] == 0x5au && written[1] == 0xa5u);
}

static void run_hdd_identify_boot_image(const char *path)
{
    softpc_machine_smoke_note(__func__);
    unsigned char identify[4] = { 0, 0, 0, 0 };
    softpc_machine_options options = { NULL, path };
    softpc_machine *machine = NULL;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0x500u, identify,
        sizeof(identify)) == SOFTPC_MACHINE_OK);
    assert(identify[0] == 0x40u && identify[1] == 0u);
    assert(identify[2] == 2u && identify[3] == 0u);
    softpc_machine_destroy(machine);
}

static void run_int13_multi_boot_image(const char *path, int floppy,
    unsigned char first_expected, unsigned char second_expected)
{
    softpc_machine_smoke_note(__func__);
    unsigned char markers[2] = { 0, 0 };
    softpc_machine_options options = { NULL, NULL };
    softpc_machine *machine = NULL;
    if (floppy) options.floppy_path = path;
    else options.hard_disk_path = path;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    assert(softpc_machine_read_physical(machine, 0x500u, markers,
        sizeof(markers)) == SOFTPC_MACHINE_OK);
    assert(markers[0] == first_expected);
    assert(markers[1] == second_expected);
    softpc_machine_destroy(machine);
}

static void run_int13_write_boot_image(const char *path)
{
    softpc_machine_smoke_note(__func__);
    unsigned char marker = 0u;
    softpc_machine_options options = { path, NULL };
    softpc_machine *machine = NULL;
    FILE *file;
    assert(softpc_machine_create(&options, &machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    boot_machine(machine);
    softpc_machine_destroy(machine);
    file = fopen(path, "rb");
    assert(file != NULL);
    assert(fseek(file, 512L, SEEK_SET) == 0);
    assert(fread(&marker, 1u, 1u, file) == 1u);
    assert(fclose(file) == 0);
    assert(marker == 0x5au);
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
    const char *hdd_int13 = "softpc-machine-hdd-int13-smoke.img";
    const char *floppy_int13 = "softpc-machine-floppy-int13-smoke.img";
    const char *hdd_int13_head = "softpc-machine-hdd-int13-head-smoke.img";
    const char *floppy_int13_multi = "softpc-machine-floppy-int13-multi-smoke.img";
    const char *hdd_int13_multi = "softpc-machine-hdd-int13-multi-smoke.img";
    const char *floppy_int13_360k = "softpc-machine-floppy-int13-360k-smoke.img";
    const char *hdd_int13_bpb = "softpc-machine-hdd-int13-bpb-smoke.img";
    const char *hdd_int13_high = "softpc-machine-hdd-int13-high-smoke.img";
    const char *int13_reset = "softpc-machine-int13-reset-smoke.img";
    const char *int13_write = "softpc-machine-int13-write-smoke.img";
    const char *int13_parameters = "softpc-machine-int13-parameters-smoke.img";
    softpc_machine_options dual_media = { floppy, hdd };
    softpc_machine *dual_machine = NULL;
    write_boot_image(floppy, 0x42u);
    write_boot_image(hdd, 0x77u);
    write_keyboard_boot_image(keyboard);
    write_int16_boot_image(int16);
    write_int1d_boot_image(int1d);
    write_int75_boot_image(int75);
    write_int15_memory_boot_image(int15_memory);
    write_int15_block_move_boot_image(int15_block_move);
    write_a20_boot_image(a20);
    write_int16_ascii_boot_image(int16_ascii);
    write_irq1_int16_boot_image(irq1_int16);
    write_int16_check_boot_image(int16_check);
    write_timer_boot_image(timer);
    write_cmos_boot_image("softpc-smoke-cmos.img");
    write_text_boot_image(text);
    write_int10_boot_image(int10);
    write_int10_mode_cursor_boot_image(int10_mode_cursor);
    write_int12_boot_image(int12);
    write_int11_boot_image(int11);
    write_int1a_boot_image(int1a);
    write_hdd_pio_boot_image(hdd_pio);
    write_hdd_pio_write_boot_image(hdd_pio_write);
    assert(softpc_machine_create(&dual_media, &dual_machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(dual_machine) == SOFTPC_MACHINE_OK);
    assert(softpc_test_execute(dual_machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0x7c05u) == SOFTPC_MACHINE_OK);
    {
        unsigned char marker = 0u;
        unsigned char fixed_disk_count = 0u;
        assert(softpc_machine_read_physical(dual_machine, 0x500u, &marker, 1u) ==
            SOFTPC_MACHINE_OK);
        assert(softpc_machine_read_physical(dual_machine, 0x475u,
            &fixed_disk_count, 1u) == SOFTPC_MACHINE_OK);
        assert(marker == 0x42u && fixed_disk_count == 1u);
    }
    softpc_machine_destroy(dual_machine);
    run_boot_image(floppy, 1, 0x42u);
    run_boot_image(hdd, 0, 0x77u);
    run_keyboard_boot_image(keyboard);
    run_int16_boot_image(int16);
    run_int1d_boot_image(int1d);
    run_int75_boot_image(int75);
    run_int15_memory_boot_image(int15_memory);
    run_int15_block_move_boot_image(int15_block_move);
    run_a20_boot_image(a20);
    run_int16_ascii_boot_image(int16_ascii);
    run_irq1_int16_boot_image(irq1_int16);
    run_int16_check_boot_image(int16_check);
    run_timer_boot_image(timer);
    run_cmos_boot_image("softpc-smoke-cmos.img");
    run_text_boot_image(text);
    run_int10_boot_image(int10);
    run_int10_mode_cursor_boot_image(int10_mode_cursor);
    run_int12_boot_image(int12);
    run_int11_boot_image(int11, 1, 0xc821u);
    run_int11_boot_image(int11, 0, 0xc821u);
    run_bda_configuration_image(floppy, 1, 0xc821u);
    run_bda_configuration_image(hdd, 0, 0xc821u);
    run_int1a_boot_image(int1a);
    run_hdd_pio_boot_image(hdd_pio);
    run_hdd_pio_write_boot_image(hdd_pio_write);
    assert(softpc_test_remove_image(floppy));
    assert(softpc_test_remove_image(hdd));
    assert(softpc_test_remove_image(keyboard));
    assert(softpc_test_remove_image(int16));
    assert(softpc_test_remove_image(int1d));
    assert(softpc_test_remove_image(int75));
    assert(softpc_test_remove_image(int15_memory));
    assert(softpc_test_remove_image(int15_block_move));
    assert(softpc_test_remove_image(a20));
    assert(softpc_test_remove_image(int16_ascii));
    assert(softpc_test_remove_image(irq1_int16));
    assert(softpc_test_remove_image(int16_check));
    assert(softpc_test_remove_image(timer));
    assert(softpc_test_remove_image("softpc-smoke-cmos.img"));
    assert(softpc_test_remove_image(text));
    assert(softpc_test_remove_image(int10));
    assert(softpc_test_remove_image(int10_mode_cursor));
    assert(softpc_test_remove_image(int12));
    assert(softpc_test_remove_image(int11));
    assert(softpc_test_remove_image(int1a));
    assert(softpc_test_remove_image(hdd_pio));
    assert(softpc_test_remove_image(hdd_pio_write));
    return 0;
}
