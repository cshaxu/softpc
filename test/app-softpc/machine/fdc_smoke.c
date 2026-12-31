#include "lib/types/scalar_interface.h"
#include "machine/machine.h"
#include "compat/ccpu/abi_interface.h"
#include "compat/devices/snapshot_interface.h"
#include "../fixture_cleanup_interface.h"
#include "../fixture_floppy_interface.h"

#include <assert.h>
#include <stdio.h>

#include "insignia.h"
#include "host_def.h"
#include "xt.h"
#include "bios.h"
#include "ios.h"
#include "ica.h"
#include "fla.h"
#include "gfi.h"
#include "cmos.h"

extern void (*BIOS[256])(void);
static void app_softpc_machine_test_write_floppy(const char *path, unsigned char marker);

static void app_softpc_machine_test_check_identity(app_softpc_machine *machine, unsigned int type)
{
    half_word value = 0;
    unsigned char equipment[2];
    assert(gfi_drive_type(0) == type);
    assert(gfi_drive_type(1) == GFI_DRIVE_TYPE_NULL);
    assert(cmos_read_byte(CMOS_DISKETTE, &value) == SUCCESS);
    if (value != (type << 4))
        fprintf(stderr, "floppy type=%u CMOS=%02x\n", type, value);
    assert(value == (type << 4));
    assert(app_softpc_machine_read_physical(machine, 0x410u, equipment, 2u) ==
        APP_SOFTPC_MACHINE_OK);
    assert((equipment[0] & 0xc1u) == 1u);
    c_setEAX(0x0800u); c_setEDX(0u); c_setEBX(0u);
    BIOS[BIOS_DISKETTE_IO]();
    if (type == GFI_DRIVE_TYPE_144 && (c_getEBX() & 0xffu) != type)
        fprintf(stderr, "floppy type=%u BIOS AX=%04lx BX=%04lx CX=%04lx DX=%04lx\n",
            type, c_getEAX(), c_getEBX(), c_getECX(), c_getEDX());
    assert((c_getEFLAGS() & 1u) == 0u);
    /* Low-density BIOS identification also uses its media-detection status;
       this host-lifecycle test does not run that guest detection sequence. */
    if (type == GFI_DRIVE_TYPE_144) assert((c_getEBX() & 0xffu) == type);
    assert((c_getEDX() & 0xffu) == 1u);
}

static void app_softpc_machine_test_check_empty(void)
{
    FDC_CMD_BLOCK command[MAX_COMMAND_LEN] = {0};
    FDC_RESULT_BLOCK result[MAX_RESULT_LEN] = {0};
    put_c7_cmd(command, FDC_SENSE_DRIVE_STATUS);
    assert(gfi_fdc_command(command, result) == SUCCESS);
    assert(!get_r2_ST3_ready(result));
    assert(get_r2_ST3_two_sided(result));
    assert(!get_r2_ST3_write_protected(result));
    assert(gfi_function_table[0].change_fn(0) == FAILURE);
    put_c8_cmd(command, FDC_SEEK); put_c8_new_cyl(command, 2u);
    assert(gfi_fdc_command(command, result) == SUCCESS);
    assert(get_r3_PCN(result) == 2u);
    put_c6_cmd(command, FDC_RECALIBRATE);
    assert(gfi_fdc_command(command, result) == SUCCESS);
    assert(get_r3_PCN(result) == 0u);
    put_c4_cmd(command, FDC_READ_ID);
    assert(gfi_fdc_command(command, result) == SUCCESS);
    assert(get_r1_ST1_no_data(result));
    put_c0_cmd(command, FDC_READ_DATA); put_c0_N(command, 2u);
    assert(gfi_fdc_command(command, result) == SUCCESS);
    assert(get_r1_ST1_no_data(result));
    put_c0_cmd(command, FDC_WRITE_DATA);
    assert(gfi_fdc_command(command, result) == SUCCESS);
    assert(get_r1_ST1_no_data(result) && !get_r1_ST1_write_protected(result));
    put_c3_cmd(command, FDC_FORMAT_TRACK);
    assert(gfi_fdc_command(command, result) == SUCCESS);
    assert(get_r1_ST1_no_data(result) && !get_r1_ST1_write_protected(result));
}

static void app_softpc_machine_test_check_change_line(int changed)
{
    half_word value;
    inb(DISKETTE_DIR_REG, &value);
    assert(!!(value & DIR_DISKETTE_CHANGE) == changed);
}

static void app_softpc_machine_test_check_lifecycle(const char *path)
{
    static const long sizes[] = {368640L, 1228800L, 737280L, 1474560L, 2949120L};
    app_softpc_machine_options options = {0};
    app_softpc_machine *machine = NULL;
    unsigned int mode, profile;
    for (profile = 0; profile <= 5u; ++profile) {
        unsigned int type = profile == 0u ? GFI_DRIVE_TYPE_144 : profile;
        if (profile != 0u) app_softpc_test_blank_image(path, sizes[profile - 1u]);
        options.floppy_path = path;
        assert(app_softpc_machine_create(&options, &machine) == APP_SOFTPC_MACHINE_OK);
        if (profile == 0u)
            assert(app_softpc_machine_set_floppy(machine, NULL,
                LIB_STORAGE_MEDIUM_OVERLAY) == APP_SOFTPC_MACHINE_OK);
        assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
        app_softpc_machine_test_check_identity(machine, type);
        /* Replacing any startup profile with a 1.44M image must not change
           hardware. All media access modes keep the same empty-drive facts. */
        assert(app_softpc_machine_set_floppy(machine, NULL, LIB_STORAGE_MEDIUM_OVERLAY) == APP_SOFTPC_MACHINE_OK);
        app_softpc_machine_test_write_floppy(path, 0x5au);
        for (mode = 0; mode <= LIB_STORAGE_MEDIUM_OVERLAY; ++mode) {
            FDC_CMD_BLOCK command[MAX_COMMAND_LEN] = {0};
            FDC_RESULT_BLOCK result[MAX_RESULT_LEN] = {0};
            assert(app_softpc_machine_set_floppy(machine, path, mode) == APP_SOFTPC_MACHINE_OK);
            app_softpc_machine_test_check_identity(machine, type);
            outb(DISKETTE_DOR_REG, 0x1cu);
            app_softpc_machine_test_check_change_line(1);
            put_c8_cmd(command, FDC_SEEK);
            put_c8_new_cyl(command, 0u);
            assert(gfi_fdc_command(command, result) == SUCCESS);
            app_softpc_machine_test_check_change_line(1);
            put_c8_new_cyl(command, 1u);
            assert(gfi_fdc_command(command, result) == SUCCESS);
            app_softpc_machine_test_check_change_line(0);
            assert(app_softpc_machine_set_floppy(machine, path, mode) == APP_SOFTPC_MACHINE_OK);
            app_softpc_machine_test_check_change_line(0);
            put_c7_cmd(command, FDC_SENSE_DRIVE_STATUS);
            assert(gfi_fdc_command(command, result) == SUCCESS);
            assert(get_r2_ST3_ready(result));
            assert(get_r2_ST3_write_protected(result) ==
                (mode == LIB_STORAGE_MEDIUM_READONLY));
            assert(app_softpc_machine_set_floppy(machine, NULL, mode) == APP_SOFTPC_MACHINE_OK);
            app_softpc_machine_test_check_identity(machine, type);
            app_softpc_machine_test_check_empty();
            assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
            app_softpc_machine_test_check_identity(machine, type);
            app_softpc_machine_test_check_empty();
        }
        app_softpc_machine_destroy(machine);
        assert(gfi_drive_type(0) == GFI_DRIVE_TYPE_NULL);
    }
}

static void app_softpc_machine_test_write_floppy(const char *path, unsigned char marker)
{
    unsigned char sector[512] = { 0 };
    sector[0] = marker;
    app_softpc_test_write_floppy(path, sector);
}

static void app_softpc_machine_test_program_dma_read(void)
{
    /* Channel 2, 0600h, 512 bytes, device-to-memory single transfer. */
    outb(0x0au, 0x06u);
    outb(0x0cu, 0u);
    outb(0x04u, 0x00u);
    outb(0x04u, 0x06u);
    outb(0x81u, 0x00u);
    outb(0x0cu, 0u);
    outb(0x05u, 0xffu);
    outb(0x05u, 0x01u);
    outb(0x0bu, 0x46u);
    outb(0x0au, 0x02u);
}

static void app_softpc_machine_test_program_dma_read_multi(void)
{
    /* Channel 2, 0600h, 1024 bytes, device-to-memory single transfer. */
    outb(0x0au, 0x06u);
    outb(0x0cu, 0u);
    outb(0x04u, 0x00u);
    outb(0x04u, 0x06u);
    outb(0x81u, 0x00u);
    outb(0x0cu, 0u);
    outb(0x05u, 0xffu);
    outb(0x05u, 0x03u);
    outb(0x0bu, 0x46u);
    outb(0x0au, 0x02u);
}

static void app_softpc_machine_test_program_dma_write(unsigned short address, unsigned short count)
{
    outb(0x0au, 0x06u);
    outb(0x0cu, 0u);
    outb(0x04u, (unsigned char)(address & 0xffu));
    outb(0x04u, (unsigned char)(address >> 8));
    outb(0x81u, 0x00u);
    outb(0x0cu, 0u);
    outb(0x05u, (unsigned char)(count & 0xffu));
    outb(0x05u, (unsigned char)(count >> 8));
    outb(0x0bu, 0x4au);
    outb(0x0au, 0x02u);
}

static void app_softpc_machine_test_fdc_wait(unsigned char direction)
{
    unsigned char status;
    for (unsigned attempt = 0; attempt < 4; ++attempt) {
        inb(DISKETTE_STATUS_REG, &status);
        if ((status & (FDC_RQM | FDC_DIO)) == direction) return;
    }
    assert(0 && "FDC did not enter the expected direction");
}

static unsigned char app_softpc_machine_test_fdc_result(void)
{
    unsigned char value;
    app_softpc_machine_test_fdc_wait(FDC_RQM | FDC_DIO);
    inb(DISKETTE_DATA_REG, &value);
    return value;
}

static void app_softpc_machine_test_fdc_write(unsigned char value)
{
    app_softpc_machine_test_fdc_wait(FDC_RQM);
    outb(DISKETTE_DATA_REG, value);
}

static void app_softpc_machine_test_check_reset_recalibrate(void)
{
    IU32 hook = 0;
    half_word mask;
    inb(0x21u, &mask);
    ica0_post();
    outb(0x21u, 0xbfu);
    outb(DISKETTE_DOR_REG, 0x18u);
    outb(DISKETTE_DOR_REG, 0x1cu);
    assert(ica_intack(&hook) == 14);
    outb(0x20u, 0x66u);
    /* WinME skips Sense Interrupt Status between reset and recalibration. */
    app_softpc_machine_test_fdc_write(FDC_RECALIBRATE);
    app_softpc_machine_test_fdc_write(0u);
    assert(ica_intack(&hook) == 14);
    outb(0x20u, 0x66u);
    outb(0x21u, mask);
}

static void app_softpc_machine_test_fdc_drain_data_result(void)
{
    unsigned int index;
    /* READ/WRITE/FORMAT complete with a seven-byte result phase.  The
       original FLA cannot accept the next command until every byte is read. */
    for (index = 0u; index < 6u; ++index) {
        (void)app_softpc_machine_test_fdc_result();
    }
}

static unsigned char app_softpc_machine_test_fdc_read(unsigned char phase)
{
    half_word status, value;
    inb(DISKETTE_STATUS_REG, &status);
    inb(DISKETTE_STATUS_REG, &status);
    assert((status & (FDC_RQM | FDC_DIO | FDC_NDMA)) ==
        (FDC_RQM | FDC_DIO | phase));
    inb(DISKETTE_DATA_REG, &value);
    return value;
}

static void app_softpc_machine_test_sector_command(unsigned char op, unsigned char head, unsigned char start, unsigned char end)
{
    const unsigned char bytes[] = { op, (unsigned char)(head << 2),
        0, head, start, 2, end, 0x1b, 0xff };
    for (unsigned i = 0; i < sizeof(bytes); ++i) app_softpc_machine_test_fdc_write(bytes[i]);
}

static void app_softpc_machine_test_check_dma_sectors(app_softpc_machine *machine)
{
    unsigned char data[1024];

    /* TC in the middle of a field pads that sector only. */
    for (unsigned length = 511u; length <= 514u; ++length) {
        for (unsigned i = 0; i < sizeof(data); ++i)
            data[i] = i < 512u ? 0x51u : 0xa1u;
        assert(app_softpc_machine_write_physical(machine, 0x600u, data, sizeof(data)) ==
            APP_SOFTPC_MACHINE_OK);
        app_softpc_machine_test_program_dma_write(0x600u, (unsigned short)(length - 1u));
        app_softpc_machine_test_sector_command(FDC_WRITE_DATA, 0u, 1u, 2u);
        assert(app_softpc_machine_test_fdc_read(0u) == 0u);
        app_softpc_machine_test_fdc_drain_data_result();
        app_softpc_machine_test_program_dma_read_multi();
        app_softpc_machine_test_sector_command(FDC_READ_DATA, 0u, 1u, 2u);
        assert(app_softpc_machine_test_fdc_read(0u) == 0u);
        app_softpc_machine_test_fdc_drain_data_result();
        assert(app_softpc_machine_read_physical(machine, 0x600u, data, sizeof(data)) ==
            APP_SOFTPC_MACHINE_OK);
        for (unsigned i = 0; i < length; ++i)
            assert(data[i] == (i < 512u ? 0x51u : 0xa1u));
        for (unsigned i = length; i < (length <= 512u ? 512u : 1024u); ++i)
            assert(data[i] == 0u);
    }

    /* The second field belongs to H1/R1 even when EOT shortens the track. */
    static const unsigned char tracks[][8] = {
        { 1u,  0, 0, 0, 1, 0, 1, 2 },
        { 18u, 4, 0, 0, 0, 1, 2, 2 }
    };
    for (unsigned i = 0; i < sizeof(tracks) / sizeof(tracks[0]); ++i) {
        unsigned end = tracks[i][0];
        app_softpc_machine_test_program_dma_read_multi();
        app_softpc_machine_test_sector_command(FDC_READ_DATA | 0x80u, 0u, end, end);
        for (unsigned j = 1; j < sizeof(tracks[i]); ++j)
            assert(app_softpc_machine_test_fdc_read(0u) == tracks[i][j]);
        assert(app_softpc_machine_read_physical(machine, 0x600u, data, sizeof(data)) ==
            APP_SOFTPC_MACHINE_OK);
        for (unsigned i = 512u; i < sizeof(data); ++i) assert(data[i] == 0x9bu);
    }
    data[512] = 0x3cu;
    assert(app_softpc_machine_write_physical(machine, 0x600u, data, sizeof(data)) ==
        APP_SOFTPC_MACHINE_OK);
    app_softpc_machine_test_program_dma_write(0x600u, 1023u);
    app_softpc_machine_test_sector_command(FDC_WRITE_DATA | 0x80u, 0u, 18u, 18u);
    assert(app_softpc_machine_test_fdc_read(0u) == 4u);
    app_softpc_machine_test_fdc_drain_data_result();
    app_softpc_machine_test_program_dma_read();
    app_softpc_machine_test_sector_command(FDC_READ_DATA, 1u, 1u, 1u);
    assert(app_softpc_machine_test_fdc_read(0u) == 4u);
    app_softpc_machine_test_fdc_drain_data_result();
    assert(app_softpc_machine_read_physical(machine, 0x600u, data, 512u) ==
        APP_SOFTPC_MACHINE_OK && data[0] == 0x3cu);

    app_softpc_machine_test_program_dma_write(0x600u, 511u);
    outb(0x0au, 0x06u);
    app_softpc_machine_test_sector_command(FDC_WRITE_DATA, 0u, 1u, 1u);
    assert(app_softpc_machine_test_fdc_read(0u) == 0x40u);
    app_softpc_machine_test_fdc_drain_data_result();
}

static void app_softpc_machine_test_check_non_dma_errors(app_softpc_machine *machine)
{
    half_word status;
    unsigned char invalid[] = { FDC_READ_DATA, 0, 0, 0, 1, 7, 1, 0x1b, 0xff };
    app_softpc_machine_test_fdc_write(FDC_SPECIFY); app_softpc_machine_test_fdc_write(0xdfu); app_softpc_machine_test_fdc_write(3u);
    for (unsigned i = 0; i < sizeof(invalid); ++i) app_softpc_machine_test_fdc_write(invalid[i]);
    assert(app_softpc_machine_test_fdc_read(0u) == 0x40u);
    assert(app_softpc_machine_test_fdc_read(0u) == 4u);
    for (unsigned i = 0; i < 5; ++i) (void)app_softpc_machine_test_fdc_read(0u);
    invalid[0] = FDC_WRITE_DATA;
    for (unsigned i = 0; i < sizeof(invalid); ++i) app_softpc_machine_test_fdc_write(invalid[i]);
    app_softpc_machine_test_fdc_write(0x55u);
    assert(app_softpc_machine_test_fdc_read(0u) == 0x40u);
    app_softpc_machine_test_fdc_drain_data_result();
    assert(app_softpc_machine_set_floppy(machine, NULL, LIB_STORAGE_MEDIUM_OVERLAY) ==
        APP_SOFTPC_MACHINE_OK);
    app_softpc_machine_test_sector_command(FDC_READ_DATA, 0u, 1u, 1u);
    assert(app_softpc_machine_test_fdc_read(0u) == 0x40u);
    app_softpc_machine_test_fdc_drain_data_result();
    app_softpc_machine_test_sector_command(FDC_WRITE_DATA, 0u, 1u, 1u);
    app_softpc_machine_test_fdc_write(0x55u);
    assert(app_softpc_machine_test_fdc_read(0u) == 0x40u);
    app_softpc_machine_test_fdc_drain_data_result();
    invalid[1] = 1u; /* An absent drive times out without a result phase. */
    invalid[5] = 2u;
    for (unsigned i = 0; i < sizeof(invalid); ++i) app_softpc_machine_test_fdc_write(invalid[i]);
    app_softpc_machine_test_fdc_write(0x55u);
    inb(DISKETTE_STATUS_REG, &status);
    assert(!(status & (FDC_BUSY | FDC_DIO | FDC_NDMA)));
}

static void app_softpc_machine_test_check_non_dma(app_softpc_machine *machine)
{
    softpc_device_fdc_state saved;
    IU32 hook = 0;
    half_word mask;
    inb(0x21u, &mask);
    outb(0x21u, 0xbfu);
    unsigned char data[1024];
    for (unsigned i = 0; i < sizeof(data); ++i) data[i] = 0x33u;
    assert(app_softpc_machine_write_physical(machine, 0x600u, data, sizeof(data)) ==
        APP_SOFTPC_MACHINE_OK);
    app_softpc_machine_test_program_dma_write(0x600u, 1023u);
    app_softpc_machine_test_fdc_write(FDC_SPECIFY); app_softpc_machine_test_fdc_write(0xdfu); app_softpc_machine_test_fdc_write(3u);
    app_softpc_machine_test_sector_command(FDC_WRITE_DATA, 0u, 1u, 2u);
    for (unsigned i = 0; i < sizeof(data); ++i) {
        assert(ica_intack(&hook) == 14);
        outb(0x20u, 0x66u);
        if (i == 117u) {
            softpc_device_snapshot_capture_fdc(&saved);
            assert(saved.ndma_count == 117 && saved.command[4] == 1u);
            for (unsigned j = i; j < 513u; ++j) app_softpc_machine_test_fdc_write(0u);
            assert(softpc_device_snapshot_restore_fdc(&saved));
        }
        app_softpc_machine_test_fdc_write((unsigned char)(i + i / 512u));
    }
    assert(app_softpc_machine_test_fdc_read(0u) == 0u);
    app_softpc_machine_test_fdc_drain_data_result();
    app_softpc_machine_test_program_dma_read_multi();
    app_softpc_machine_test_sector_command(FDC_READ_DATA, 0u, 1u, 2u);
    for (unsigned i = 0; i < sizeof(data); ++i) {
        assert(ica_intack(&hook) == 14);
        outb(0x20u, 0x66u);
        if (i == 123u) {
            softpc_device_snapshot_capture_fdc(&saved);
            for (unsigned j = i; j < 513u; ++j) (void)app_softpc_machine_test_fdc_read(FDC_NDMA);
            assert(softpc_device_snapshot_restore_fdc(&saved));
        }
        assert(app_softpc_machine_test_fdc_read(FDC_NDMA) == (unsigned char)(i + i / 512u));
    }
    assert(app_softpc_machine_test_fdc_read(0u) == 0u);
    app_softpc_machine_test_fdc_drain_data_result();
    assert(app_softpc_machine_read_physical(machine, 0x600u, data, sizeof(data)) ==
        APP_SOFTPC_MACHINE_OK);
    for (unsigned i = 0; i < sizeof(data); ++i) assert(data[i] == 0x33u);

    outb(0x21u, mask);
    app_softpc_machine_test_sector_command(FDC_WRITE_DATA | 0x80u, 0u, 1u, 1u);
    for (unsigned i = 0; i < sizeof(data); ++i)
        app_softpc_machine_test_fdc_write(i < 512u ? (unsigned char)i : 0x9bu);
    assert(app_softpc_machine_test_fdc_read(0u) == 0u);
    app_softpc_machine_test_fdc_drain_data_result();
    app_softpc_machine_test_sector_command(FDC_READ_DATA | 0x80u, 0u, 1u, 1u);
    for (unsigned i = 0; i < sizeof(data); ++i)
        assert(app_softpc_machine_test_fdc_read(FDC_NDMA) == (i < 512u ? (unsigned char)i : 0x9bu));
    assert(app_softpc_machine_test_fdc_read(0u) == 0u);
    app_softpc_machine_test_fdc_drain_data_result();
    /* The untouched channel must still transfer both sectors in DMA mode. */
    app_softpc_machine_test_fdc_write(FDC_SPECIFY); app_softpc_machine_test_fdc_write(0xdfu); app_softpc_machine_test_fdc_write(2u);
    app_softpc_machine_test_sector_command(FDC_READ_DATA, 0u, 1u, 2u);
    assert(app_softpc_machine_test_fdc_read(0u) == 0u);
    app_softpc_machine_test_fdc_drain_data_result();
    assert(app_softpc_machine_read_physical(machine, 0x600u, data, sizeof(data)) ==
        APP_SOFTPC_MACHINE_OK);
    for (unsigned i = 0; i < sizeof(data); ++i)
        assert(data[i] == (unsigned char)(i + i / 512u));
    app_softpc_machine_test_program_dma_read();
    app_softpc_machine_test_sector_command(FDC_READ_DATA, 1u, 1u, 1u);
    assert(app_softpc_machine_test_fdc_read(0u) == 4u);
    app_softpc_machine_test_fdc_drain_data_result();
    assert(app_softpc_machine_read_physical(machine, 0x600u, data, 512u) ==
        APP_SOFTPC_MACHINE_OK);
    for (unsigned i = 0; i < 512u; ++i) assert(data[i] == 0x9bu);
}

int main(void)
{
    const char *path = "softpc-fdc-smoke.img";
    const char *replacement = "softpc-fdc-swap.img";
    app_softpc_machine_options options = { path, NULL };
    app_softpc_machine *machine = NULL;
    unsigned char byte = 0u;
    unsigned char result;
    unsigned char cmos_disk = 0u;
    unsigned char cmos_diskette = 0u;
    FDC_CMD_BLOCK format_command[MAX_COMMAND_LEN] = { 0 };
    FDC_RESULT_BLOCK format_result[MAX_RESULT_LEN] = { 0 };
    unsigned char format_ids[4] = { 0u, 0u, 2u, 2u };

    app_softpc_machine_test_write_floppy(path, 0x5au);
    assert(app_softpc_machine_create(&options, &machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    assert(gfi_drive_type(0) == GFI_DRIVE_TYPE_144);
    /* The original CMOS POST must receive the drive capability supplied by
       the standalone image GFI port: A: is a 1.44M drive (high nibble 4). */
    cmos_post();
    assert(cmos_read_byte(CMOS_DISK, &cmos_disk) == SUCCESS);
    assert(cmos_disk == 0u);
    assert(cmos_read_byte(CMOS_DISKETTE, &cmos_diskette) == SUCCESS);
    assert(cmos_diskette == 0x40u);
    app_softpc_machine_test_program_dma_read();
    outb(DISKETTE_DOR_REG, 0x1cu);
    app_softpc_machine_test_check_change_line(0);
    /* An absent drive still answers a controller status query. */
    for (unsigned unit = 1u; unit < MAX_DISKETTES; ++unit) {
        assert(gfi_drive_type(unit) == GFI_DRIVE_TYPE_NULL);
        for (unsigned selection = unit; selection < 256u; selection += 4u) {
            app_softpc_machine_test_fdc_write(FDC_SENSE_DRIVE_STATUS);
            app_softpc_machine_test_fdc_write((unsigned char)selection);
            result = app_softpc_machine_test_fdc_result();
            assert(result == (selection & 7u));
            inb(DISKETTE_STATUS_REG, &result);
            assert((result & (FDC_BUSY | FDC_DIO)) == 0u);
        }
    }
    app_softpc_machine_test_fdc_write(FDC_READ_DATA);
    app_softpc_machine_test_fdc_write(0x00u);
    app_softpc_machine_test_fdc_write(0x00u);
    app_softpc_machine_test_fdc_write(0x00u);
    app_softpc_machine_test_fdc_write(0x01u);
    app_softpc_machine_test_fdc_write(0x02u);
    app_softpc_machine_test_fdc_write(0x01u);
    app_softpc_machine_test_fdc_write(0x1bu);
    app_softpc_machine_test_fdc_write(0xffu);
    result = app_softpc_machine_test_fdc_result();
    assert(result == 0u);
    app_softpc_machine_test_fdc_drain_data_result();
    assert(app_softpc_machine_read_physical(machine, 0x600u, &byte, 1u) ==
        APP_SOFTPC_MACHINE_OK);
    assert(byte == 0x5au);

    app_softpc_machine_test_check_reset_recalibrate();

    /* Swap without ejecting. The head stays on track 1 across the swap. */
    put_c8_cmd(format_command, FDC_SEEK);
    put_c8_new_cyl(format_command, 1u);
    assert(gfi_fdc_command(format_command, format_result) == SUCCESS);
    app_softpc_machine_test_write_floppy(replacement, 0xa5u);
    assert(app_softpc_machine_set_floppy(machine, replacement,
        LIB_STORAGE_MEDIUM_OVERLAY) == APP_SOFTPC_MACHINE_OK);
    app_softpc_machine_test_check_change_line(1);
    put_c6_cmd(format_command, FDC_RECALIBRATE);
    assert(gfi_fdc_command(format_command, format_result) == SUCCESS);
    app_softpc_machine_test_check_change_line(0);

    /* Original nt_rflop advances the result CHRN after a multi-sector DMA
       command.  The raw-image port must preserve that GFI-server contract
       rather than reporting the input CHRN after every successful read. */
    {
        FDC_CMD_BLOCK command[MAX_COMMAND_LEN] = { 0 };
        FDC_RESULT_BLOCK command_result[MAX_RESULT_LEN] = { 0 };
        app_softpc_machine_test_program_dma_read_multi();
        put_c0_cmd(command, FDC_READ_DATA);
        put_c0_drive(command, 0u);
        put_c0_cyl(command, 0u);
        put_c0_hd(command, 0u);
        put_c0_sector(command, 1u);
        put_c0_N(command, 2u);
        put_c0_EOT(command, 18u);
        assert(gfi_fdc_command(command, command_result) == SUCCESS);
        assert(get_r0_ST0(command_result) == 0u);
        assert(get_r0_cyl(command_result) == 0u);
        assert(get_r0_head(command_result) == 0u);
        assert(get_r0_sector(command_result) == 3u);
        assert(app_softpc_machine_read_physical(machine, 0x600u, &byte, 1u) ==
            APP_SOFTPC_MACHINE_OK && byte == 0xa5u);
        assert(get_r0_N(command_result) == 2u);

        /* Raw IBM images have fixed 512-byte sectors.  A mismatched N must
           take the original FDC no-data path, rather than reinterpreting
           the image with a new standalone geometry. */
        put_c0_N(command, 1u);
        assert(gfi_fdc_command(command, command_result) == SUCCESS);
        assert(get_r1_ST1_no_data(command_result) != 0u);

        /* A raw sector stream has no deleted-data marks or track records.
           Do not manufacture those controller formats in the host port. */
        put_c0_N(command, 2u);
        put_c0_cmd(command, FDC_READ_DELETED_DATA);
        assert(gfi_fdc_command(command, command_result) == FAILURE);
        put_c0_cmd(command, FDC_READ_TRACK);
        assert(gfi_fdc_command(command, command_result) == FAILURE);
    }

    /* The raw-image port consumes the original FDC format DMA CHRN list;
       no replacement floppy controller participates. */
    assert(app_softpc_machine_write_physical(machine, 0x700u, format_ids,
        sizeof(format_ids)) == APP_SOFTPC_MACHINE_OK);
    put_c3_cmd(format_command, FDC_FORMAT_TRACK);
    put_c3_drive(format_command, 0u);
    put_c3_head(format_command, 0u);
    put_c3_N(format_command, 2u);
    put_c3_SC(format_command, 1u);
    put_c3_filler(format_command, 0xe5u);
    app_softpc_machine_test_program_dma_write(0x700u, 2u);
    assert(gfi_fdc_command(format_command, format_result) == SUCCESS);
    assert(get_r1_ST1_no_data(format_result) != 0u);
    app_softpc_machine_test_program_dma_write(0x700u, 3u);
    for (unsigned n = 0u; n <= 255u; ++n) {
        if (n == 2u) continue;
        put_c3_N(format_command, n);
        assert(gfi_fdc_command(format_command, format_result) == SUCCESS);
        assert(get_r1_ST1_no_data(format_result) != 0u);
    }
    put_c3_N(format_command, 2u);
    assert(gfi_fdc_command(format_command, format_result) == SUCCESS);
    assert(get_r0_ST0(format_result) == 0u);
    assert(get_r0_ST1(format_result) == 0u);
    assert(get_r0_ST2(format_result) == 0u);
    /* Decrement through offset zero on channel 2. The final CHRN byte
       wraps to ffff within the same DMA page. */
    {
        const unsigned char reversed[] = { 1u, 0u, 0u };
        assert(app_softpc_machine_write_physical(machine, 0x40000u, reversed,
            sizeof(reversed)) == APP_SOFTPC_MACHINE_OK);
        assert(app_softpc_machine_write_physical(machine, 0x4ffffu, &format_ids[3],
            1u) == APP_SOFTPC_MACHINE_OK);
        app_softpc_machine_test_program_dma_write(2u, 3u);
        outb(0x81u, 4u);
        outb(0x0bu, 0x6au);
        assert(gfi_fdc_command(format_command, format_result) == SUCCESS);
        assert(get_r0_ST0(format_result) == 0u);
    }
    app_softpc_machine_test_program_dma_read_multi();
    app_softpc_machine_test_fdc_write(FDC_READ_DATA);
    app_softpc_machine_test_fdc_write(0x00u);
    app_softpc_machine_test_fdc_write(0x00u);
    app_softpc_machine_test_fdc_write(0x00u);
    app_softpc_machine_test_fdc_write(0x01u);
    app_softpc_machine_test_fdc_write(0x02u);
    app_softpc_machine_test_fdc_write(0x02u);
    app_softpc_machine_test_fdc_write(0x1bu);
    app_softpc_machine_test_fdc_write(0xffu);
    result = app_softpc_machine_test_fdc_result();
    assert(result == 0u);
    app_softpc_machine_test_fdc_drain_data_result();
    assert(app_softpc_machine_read_physical(machine, 0x600u, &byte, 1u) ==
        APP_SOFTPC_MACHINE_OK);
    assert(byte == 0xe5u);
    assert(app_softpc_machine_read_physical(machine, 0x800u, &byte, 1u) ==
        APP_SOFTPC_MACHINE_OK);
    assert(byte == 0xe5u);
    app_softpc_machine_test_check_non_dma(machine);
    app_softpc_machine_test_check_dma_sectors(machine);
    app_softpc_machine_test_check_non_dma_errors(machine);
    app_softpc_machine_destroy(machine);
    /* Detaching the raw-image port must restore the original gfi_mpty
       empty-drive server, just as the original real-floppy backend does. */
    assert(gfi_drive_type(0) == GFI_DRIVE_TYPE_NULL);
    app_softpc_machine_test_check_lifecycle(path);
    assert(app_softpc_test_remove_image(replacement));
    assert(app_softpc_test_remove_image(path));
    return 0;
}
