#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
#include "mirror_types_interface.h"
#include "host_def.h"
#include "platform_interface.h"


#include "xt.h"
#include "bios.h"
#include "dma.h"
#include "fla.h"
#include "gfi.h"
#include "config.h"
#include "lib/storage/medium_interface.h"
#include "media_snapshot_interface.h"
#include "devices/snapshot_interface.h"

/*
 * This is a host media port, not an FDC implementation.  The original FLA,
 * GFI router and BIOS own command sequencing, ports, DMA programming and
 * result delivery.  This module supplies only the image-file surface behind
 * the original GFI function table.
 */

typedef struct {
    lib_storage_medium *medium;
    char path[DLL_SOFTPC_COMPAT_MEDIA_ARCHIVE_PATH_MAX];
    lib_storage_medium_mode mode;
    unsigned int cylinders;
    unsigned int heads;
    unsigned int sectors;
    unsigned int drive_type;
    unsigned int cylinder;
    lib_bool changed;
} dll_softpc_compat_gfi_image_drive;

static dll_softpc_compat_gfi_image_drive dll_softpc_compat_gfi_drives[MAX_DISKETTES];
static char dll_softpc_compat_gfi_attached_config_value[] = "floppy";
static char dll_softpc_compat_gfi_empty_config_value[] = "";

/* The default also serves short boot fixtures. Physical access past EOF
 * still reports no data. Only initial insertion selects the drive type. */
static unsigned dll_softpc_compat_gfi_geometry(lib_size bytes, dll_softpc_compat_gfi_image_drive *drive)
{
    drive->cylinders = 80u;
    drive->heads = 2u;
    switch (bytes / DLL_SOFTPC_COMPAT_DISK_SECTOR_BYTES) {
    case 720: drive->cylinders = 40u; drive->sectors = 9u; return GFI_DRIVE_TYPE_360;
    case 1440: drive->sectors = 9u; return GFI_DRIVE_TYPE_720;
    case 2400: drive->sectors = 15u; return GFI_DRIVE_TYPE_12;
    case 5760: drive->sectors = 36u; return GFI_DRIVE_TYPE_288;
    default: drive->sectors = 18u; return GFI_DRIVE_TYPE_144;
    }
}

static unsigned long dll_softpc_compat_sector_offset(const dll_softpc_compat_gfi_image_drive *drive,
    unsigned cylinder, unsigned head, unsigned sector)
{
    return ((cylinder * drive->heads + head) * drive->sectors + sector - 1u) *
        DLL_SOFTPC_COMPAT_DISK_SECTOR_BYTES;
}

static void dll_softpc_compat_gfi_result(FDC_RESULT_BLOCK *result, UTINY drive,
    unsigned int cylinder, unsigned int head, unsigned int sector,
    unsigned int size, int failed, int write_protected)
{
    put_r0_ST0(result, (half_word)((head << 2u) | drive));
    put_r0_ST1(result, 0);
    put_r0_ST2(result, 0);
    if (failed) {
        put_r1_ST0_int_code(result, 1);
        if (write_protected) put_r1_ST1_write_protected(result, 1);
        else put_r1_ST1_no_data(result, 1);
    }
    put_r0_cyl(result, (half_word)cylinder);
    put_r0_head(result, (half_word)head);
    put_r0_sector(result, (half_word)sector);
    put_r0_N(result, (half_word)size);
}

/* dma_request returns FALSE on normal TC and TRUE on a masked channel.
   Only a memory-to-device transfer supplies bytes for writes and format. */
static unsigned int dll_softpc_compat_gfi_dma_bytes(int writing)
{
    const DMA_CNTRL *dma = &dmaGetAdaptor()->controller[dma_physical_controller(DMA_DISKETTE_CHANNEL)];
    const unsigned int channel = dma_physical_channel(DMA_DISKETTE_CHANNEL);
    const unsigned int mode = dma->mode[channel].bits.transfer_type;
    sys_addr address;
    word count;

    if (dma->command.bits.controller_disable || (dma->mask & (1u << channel)))
        return 0;
    if (writing ? mode != DMA_READ_TRANSFER :
        mode != DMA_WRITE_TRANSFER && mode != DMA_VERIFY_TRANSFER)
        return 0;
    dma_enquire(DMA_DISKETTE_CHANNEL, &address, &count);
    return (unsigned int)count + 1u;
}

/* Advance the same CHRN used for the next access and the result phase.
   FLA consumes one sector at a time in non-DMA mode. */
static void dll_softpc_compat_gfi_update_chrn(unsigned int *cylinder, unsigned int *head,
    unsigned int *sector, unsigned int multi_track, unsigned int eot)
{
    if (*sector != eot) {
        ++*sector;
        return;
    }
    *sector = 1u;
    if (multi_track) *head ^= 1u;
    if (!multi_track || *head == 0u) ++*cylinder;
}

static int dll_softpc_compat_gfi_transfer(dll_softpc_compat_gfi_image_drive *drive,
    FDC_CMD_BLOCK *command, int writing, unsigned int *cylinder,
    unsigned int *head, unsigned int *sector)
{
    const unsigned int sector_bytes = DLL_SOFTPC_COMPAT_DISK_SECTOR_BYTES;
    const unsigned int eot = get_c0_EOT(command);
    unsigned int remaining;
    char buffer[DLL_SOFTPC_COMPAT_DISK_SECTOR_BYTES];

    /* Raw images have fixed 512-byte sectors. */
    if (get_c0_N(command) != 2u || drive->medium == NULL ||
        *cylinder >= drive->cylinders || *head >= drive->heads ||
        *sector == 0u || (writing && drive->mode == LIB_STORAGE_MEDIUM_READONLY))
        return 0;
    remaining = fla_ndma ? sector_bytes : dll_softpc_compat_gfi_dma_bytes(writing);
    if (!remaining) return 0;
    while (remaining) {
        unsigned int bytes = remaining < sector_bytes ? remaining : sector_bytes;
        unsigned long offset;
        if (*cylinder != get_c0_cyl(command) || *sector > drive->sectors) return 0;
        offset = dll_softpc_compat_sector_offset(drive, *cylinder, *head, *sector);
        if (writing) {
            if (fla_ndma) fla_ndma_req_rd(buffer, (int)bytes);
            else (void)dma_request(DMA_DISKETTE_CHANNEL, buffer, (word)bytes);
            /* TC within a data field pads its remainder with zeros. */
            if (bytes < sector_bytes) lib_memory_set(buffer + bytes, 0, sector_bytes - bytes);
            if (lib_storage_medium_write_at(drive->medium, offset, buffer,
                    sector_bytes) != LIB_STATUS_OK) return 0;
        } else {
            if (lib_storage_medium_read_at(drive->medium, offset, sector_bytes,
                    buffer) != LIB_STATUS_OK) return 0;
            if (fla_ndma) fla_ndma_req_wt(buffer, (int)bytes);
            else (void)dma_request(DMA_DISKETTE_CHANNEL, buffer, (word)bytes);
        }
        remaining -= bytes;
        dll_softpc_compat_gfi_update_chrn(cylinder, head, sector, get_c0_MT(command), eot);
    }
    drive->cylinder = get_c0_cyl(command);
    return 1;
}

/* A raw image has the ordinary IBM sequential sector map.  Formatting is
   therefore still a host-media operation: the original FLA owns command
   timing, DMA setup and FDC result delivery; this port consumes the CHRN
   list already placed in the original DMA channel and writes its filler. */
static int dll_softpc_compat_gfi_format(dll_softpc_compat_gfi_image_drive *drive,
    FDC_CMD_BLOCK *command)
{
    unsigned int cylinder = drive->cylinder;
    unsigned int head = get_c3_head(command);
    const unsigned int sector_bytes = DLL_SOFTPC_COMPAT_DISK_SECTOR_BYTES;
    unsigned int count = get_c3_SC(command);
    unsigned int index;
    char id[4];
    char filler[DLL_SOFTPC_COMPAT_DISK_SECTOR_BYTES];

    if (drive->medium == NULL ||
        drive->mode == LIB_STORAGE_MEDIUM_READONLY || get_c3_N(command) != 2u)
        return 0;
    if (count == 0u ||
        count > drive->sectors || cylinder >= drive->cylinders ||
        head >= drive->heads || dll_softpc_compat_gfi_dma_bytes(TRUE) < count * sizeof(id))
        return 0;
    lib_memory_set(filler, get_c3_filler(command), sector_bytes);
    for (index = 0u; index < count; ++index) {
        unsigned int sector;
        unsigned long offset;
        /* dma_request returns FALSE when this request reaches terminal
           count, which is the normal final transfer for a format CHRN list. */
        (void)dma_request(DMA_DISKETTE_CHANNEL, id, (word)sizeof(id));
        sector = (unsigned char)id[2];
        if ((unsigned char)id[0] != cylinder || (unsigned char)id[1] != head ||
            (unsigned char)id[3] != get_c3_N(command) || sector == 0u ||
            sector > drive->sectors)
            return 0;
        offset = dll_softpc_compat_sector_offset(drive, cylinder, head, sector);
        if (lib_storage_medium_write_at(drive->medium, offset, filler,
                sector_bytes) != LIB_STATUS_OK)
            return 0;
    }
    return 1;
}

static SHORT dll_softpc_compat_gfi_command(FDC_CMD_BLOCK *command,
    FDC_RESULT_BLOCK *result)
{
    UTINY unit = (UTINY)get_type_drive(command);
    dll_softpc_compat_gfi_image_drive *drive;
    unsigned int cylinder;
    unsigned int head;
    unsigned int sector;
    unsigned int size;
    int writing;
    int okay;

    if (unit >= MAX_DISKETTES) return FAILURE;
    drive = &dll_softpc_compat_gfi_drives[unit];
    cylinder = get_c0_cyl(command);
    head = get_c0_hd(command);
    sector = get_c0_sector(command);
    size = get_c0_N(command);
    switch (get_type_cmd(command)) {
    case FDC_SPECIFY:
        return SUCCESS;
    case FDC_RECALIBRATE:
    case FDC_SEEK:
        cylinder = get_type_cmd(command) == FDC_SEEK ? get_c8_new_cyl(command) : 0u;
        if (cylinder != drive->cylinder) drive->changed = LIB_FALSE;
        drive->cylinder = cylinder;
        put_r3_ST0(result, (half_word)(0x20u | unit));
        put_r3_PCN(result, (half_word)drive->cylinder);
        return SUCCESS;
    case FDC_SENSE_DRIVE_STATUS:
        put_r2_ST3_fault(result, 0);
        put_r2_ST3_write_protected(result, (drive->medium != NULL &&
            drive->mode == LIB_STORAGE_MEDIUM_READONLY));
        put_r2_ST3_ready(result, (drive->medium != NULL));
        put_r2_ST3_track_0(result, (drive->cylinder == 0u));
        put_r2_ST3_two_sided(result, (drive->drive_type != GFI_DRIVE_TYPE_NULL));
        put_r2_ST3_head_address(result, get_c7_head(command));
        put_r2_ST3_unit(result, unit);
        return SUCCESS;
    case FDC_READ_ID:
        dll_softpc_compat_gfi_result(result, unit, drive->cylinder, get_c4_head(command),
            1u, 2u, drive->medium == NULL, 0);
        return SUCCESS;
    case FDC_READ_DATA:
    case FDC_WRITE_DATA:
        writing = get_type_cmd(command) == FDC_WRITE_DATA;
        okay = dll_softpc_compat_gfi_transfer(drive, command, writing, &cylinder, &head,
            &sector);
        dll_softpc_compat_gfi_result(result, unit, cylinder, head, sector, size, !okay,
            writing && drive->medium != NULL &&
                drive->mode == LIB_STORAGE_MEDIUM_READONLY);
        return SUCCESS;
    case FDC_FORMAT_TRACK:
        okay = dll_softpc_compat_gfi_format(drive, command);
        dll_softpc_compat_gfi_result(result, unit, drive->cylinder, get_c3_head(command),
            get_c3_SC(command), get_c3_N(command), !okay,
            drive->medium != NULL && drive->mode == LIB_STORAGE_MEDIUM_READONLY);
        return SUCCESS;
    default:
        return FAILURE;
    }
}

static SHORT dll_softpc_compat_gfi_drive_idle IFN1(UTINY, drive)
{ UNUSED(drive); return SUCCESS; }
static SHORT dll_softpc_compat_gfi_high IFN2(UTINY, drive, half_word, rate)
{ UNUSED(drive); UNUSED(rate); return SUCCESS; }
static SHORT dll_softpc_compat_gfi_drive_type IFN1(UTINY, drive)
{ return drive < MAX_DISKETTES ? (SHORT)dll_softpc_compat_gfi_drives[drive].drive_type : GFI_DRIVE_TYPE_NULL; }
static SHORT dll_softpc_compat_gfi_change IFN1(UTINY, drive)
{
    /* DIR bit 7 stays asserted until a step with media present. */
    return drive < MAX_DISKETTES &&
        dll_softpc_compat_gfi_drives[drive].medium != NULL && !dll_softpc_compat_gfi_drives[drive].changed ?
        SUCCESS : FAILURE;
}
static SHORT dll_softpc_compat_gfi_reset IFN2(FDC_RESULT_BLOCK *, result, UTINY, drive)
{
    if (drive >= MAX_DISKETTES) return FAILURE;
    dll_softpc_compat_gfi_drives[drive].cylinder = 0u;
    put_r3_ST0(result, 0);
    put_r3_PCN(result, 0);
    return SUCCESS;
}

static void dll_softpc_compat_gfi_install(UTINY drive)
{
    gfi_function_table[drive].command_fn = dll_softpc_compat_gfi_command;
    gfi_function_table[drive].drive_on_fn = dll_softpc_compat_gfi_drive_idle;
    gfi_function_table[drive].drive_off_fn = dll_softpc_compat_gfi_drive_idle;
    gfi_function_table[drive].reset_fn = dll_softpc_compat_gfi_reset;
    gfi_function_table[drive].high_fn = dll_softpc_compat_gfi_high;
    gfi_function_table[drive].drive_type_fn = dll_softpc_compat_gfi_drive_type;
    gfi_function_table[drive].change_fn = dll_softpc_compat_gfi_change;
}

lib_status dll_softpc_compat_floppy_media_install(unsigned slot, const char *path,
    lib_storage_medium_mode mode, lib_storage_medium **replacement)
{
    dll_softpc_compat_gfi_image_drive *drive = &dll_softpc_compat_gfi_drives[0];
    dll_softpc_compat_gfi_image_drive next = {0};
    lib_storage_medium *retired = NULL;
    unsigned type = GFI_DRIVE_TYPE_144;
    lib_status status;

    /* The four-slot archive has an empty B position. */
    if (slot != 0u) return path == NULL ? LIB_STATUS_OK : LIB_STATUS_INVALID_ARGUMENT;
    if (path != NULL) {
        lib_size bytes = lib_storage_medium_byte_count(*replacement);
        if (!dll_softpc_compat_floppy_size_supported(bytes))
            return LIB_STATUS_INVALID_ARGUMENT;
        type = dll_softpc_compat_gfi_geometry(bytes, &next);
        next.mode = mode;
        lib_memory_copy(next.path, path, lib_text_length(path) + 1u);
    }
    next.drive_type = drive->drive_type == GFI_DRIVE_TYPE_NULL ? type : drive->drive_type;
    next.cylinder = drive->cylinder;
    next.changed = drive->drive_type != GFI_DRIVE_TYPE_NULL && path != NULL;
    status = lib_storage_medium_replace(&drive->medium, *replacement, &retired);
    if (status != LIB_STATUS_OK) return status;
    *replacement = NULL;
    next.medium = drive->medium;
    *drive = next;
    dll_softpc_compat_gfi_install(0);
    return lib_storage_medium_destroy(&retired);
}

int dll_softpc_compat_platform_floppy_attach(const char *path, lib_storage_medium_mode mode)
{
    dll_softpc_compat_gfi_image_drive *drive = &dll_softpc_compat_gfi_drives[0];
    lib_storage_medium *medium = NULL;
    lib_status status;

    if (mode > LIB_STORAGE_MEDIUM_OVERLAY) return 0;
    if (path != NULL) {
        /* Exclusive files cannot be reopened just to reinstall GFI vectors. */
        if (drive->medium != NULL && drive->mode == mode &&
            lib_text_compare(drive->path, path) == 0) {
            dll_softpc_compat_gfi_install(0);
            return 1;
        }
        if (lib_text_length(path) >= sizeof(drive->path)) return 0;
        if (lib_storage_medium_open(path, mode, &medium) != LIB_STATUS_OK) return 0;
    }
    status = dll_softpc_compat_floppy_media_install(0, path, mode, &medium);
    lib_storage_medium_destroy(&medium);
    return status == LIB_STATUS_OK;
}

void dll_softpc_compat_platform_floppy_detach(void)
{
    lib_storage_medium_destroy(&dll_softpc_compat_gfi_drives[0].medium);
    lib_memory_set(dll_softpc_compat_gfi_drives, 0, sizeof(dll_softpc_compat_gfi_drives));
    (void)gfi_empty_active(C_FLOPPY_A_DEVICE, TRUE, NULL);
}

/* The original CMOS POST asks the product configuration layer whether drive
 * A exists.  Expose only that fixed-machine fact; image paths remain private
 * to this host media backend. */
char *dll_softpc_compat_platform_floppy_config_value(void)
{
    return dll_softpc_compat_gfi_drives[0].drive_type != GFI_DRIVE_TYPE_NULL ?
        dll_softpc_compat_gfi_attached_config_value : dll_softpc_compat_gfi_empty_config_value;
}

void dll_softpc_compat_devices_device_snapshot_capture_floppy_host(dll_softpc_compat_devices_device_floppy_host_state *state)
{
    state->drive_type[0] = dll_softpc_compat_gfi_drives[0].drive_type;
    state->drive_type[1] = dll_softpc_compat_gfi_drives[1].drive_type;
    state->cylinder = (lib_u8)dll_softpc_compat_gfi_drives[0].cylinder;
    state->changed = dll_softpc_compat_gfi_drives[0].changed;
}

int dll_softpc_compat_devices_device_snapshot_restore_floppy_host(const dll_softpc_compat_devices_device_floppy_host_state *state)
{
    /* The fixed machine has A only. Reject unsupported physical topology. */
    if (state->drive_type[0] < GFI_DRIVE_TYPE_360 ||
        state->drive_type[0] > GFI_DRIVE_TYPE_288 ||
        state->drive_type[1] != GFI_DRIVE_TYPE_NULL) return 0;
    dll_softpc_compat_gfi_drives[0].drive_type = state->drive_type[0];
    dll_softpc_compat_gfi_drives[0].cylinder = state->cylinder;
    dll_softpc_compat_gfi_drives[0].changed = state->changed != 0;
    dll_softpc_compat_gfi_install(0);
    return 1;
}

void dll_softpc_compat_floppy_media_view(unsigned slot, dll_softpc_compat_media_view *view)
{
    *view = (dll_softpc_compat_media_view){0};
    if (slot >= MAX_DISKETTES) return;
    view->medium = dll_softpc_compat_gfi_drives[slot].medium;
    view->path = dll_softpc_compat_gfi_drives[slot].path;
    view->mode = dll_softpc_compat_gfi_drives[slot].mode;
}
