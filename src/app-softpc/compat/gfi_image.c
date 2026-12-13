#include "lib/types/types_interface.h"
#include "mirror_types.h"
#include "host_def.h"
#include "platform.h"


#include "xt.h"
#include "bios.h"
#include "dma.h"
#include "fla.h"
#include "gfi.h"
#include "config.h"
#include "lib/storage/medium_interface.h"
#include "media_snapshot.h"
#include "devices/snapshot.h"

/*
 * This is a host media port, not an FDC implementation.  The original FLA,
 * GFI router and BIOS own command sequencing, ports, DMA programming and
 * result delivery.  This module supplies only the image-file surface behind
 * the original GFI function table.
 */

#define SOFTPC_GFI_SECTOR_BYTES 512u

typedef struct {
    lib_storage_medium *medium;
    char path[1024];
    lib_storage_medium_mode mode;
    unsigned int cylinders;
    unsigned int heads;
    unsigned int sectors;
    unsigned int drive_type;
    unsigned int cylinder;
    lib_bool changed;
} softpc_gfi_image_drive;

static softpc_gfi_image_drive softpc_gfi_drives[MAX_DISKETTES];
static char softpc_gfi_attached_config_value[] = "floppy";
static char softpc_gfi_empty_config_value[] = "";

static int softpc_gfi_geometry(long bytes, softpc_gfi_image_drive *drive)
{
    unsigned long sectors = (unsigned long)bytes / SOFTPC_GFI_SECTOR_BYTES;
    if ((unsigned long)bytes % SOFTPC_GFI_SECTOR_BYTES != 0u) return 0;
    if (sectors == 720ul) {
        drive->cylinders = 40u; drive->heads = 2u; drive->sectors = 9u;
    } else if (sectors == 1440ul) {
        drive->cylinders = 80u; drive->heads = 2u; drive->sectors = 9u;
    } else if (sectors == 2400ul) {
        drive->cylinders = 80u; drive->heads = 2u; drive->sectors = 15u;
    } else if (sectors == 2880ul) {
        drive->cylinders = 80u; drive->heads = 2u; drive->sectors = 18u;
    } else if (sectors == 5760ul) {
        drive->cylinders = 80u; drive->heads = 2u; drive->sectors = 36u;
    } else if (sectors >= 1ul) {
        /* Preserve the VM's long-standing permissive image contract for
           small boot fixtures; physical sector access beyond EOF still
           reports the original FDC no-data result. */
        drive->cylinders = 80u; drive->heads = 2u; drive->sectors = 18u;
    } else return 0;
    return 1;
}

static void softpc_gfi_result(FDC_RESULT_BLOCK *result, UTINY drive,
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

/* Directly preserve nt_rflop.c::update_chrn() at the raw-image boundary.
   FLA owns the command/result phases, but the GFI server owns the CHRN which
   it returns after a multi-sector DMA transfer. */
static void softpc_gfi_update_chrn(unsigned int *cylinder, unsigned int *head,
    unsigned int *sector, unsigned int multi_track, unsigned int eot,
    unsigned int sector_count)
{
    unsigned int new_sector = *sector + sector_count - 1u;

    if (new_sector > eot && multi_track != 0u) {
        *head = 1u;
        new_sector >>= 1u;
    }
    *sector = new_sector == eot ? 1u : new_sector + 1u;
    if (multi_track != 0u && new_sector == eot) {
        if (*head == 1u) ++*cylinder;
        *head ^= 1u;
    } else if (new_sector == eot) {
        ++*cylinder;
    }
}

static int softpc_gfi_transfer(softpc_gfi_image_drive *drive,
    FDC_CMD_BLOCK *command, int writing, unsigned int *result_cylinder,
    unsigned int *result_head, unsigned int *result_sector)
{
    sys_addr ignored_address;
    word dma_count;
    unsigned int cylinder = get_c0_cyl(command);
    unsigned int head = get_c0_hd(command);
    unsigned int sector = get_c0_sector(command);
    unsigned int size_code = get_c0_N(command);
    const unsigned int sector_bytes = SOFTPC_GFI_SECTOR_BYTES;
    unsigned int count;
    unsigned int index;
    char buffer[SOFTPC_GFI_SECTOR_BYTES];

    /* A raw .img medium is an IBM 512-byte sector stream.  Unlike a
       controller image, it has no per-sector size metadata, so accepting a
       different N here would misaddress the file. */
    if (size_code != 2u) return 0;
    if (drive->medium == NULL ||
        cylinder >= drive->cylinders || head >= drive->heads ||
        sector == 0u || sector > drive->sectors) return 0;
    if (fla_ndma) count = 1u;
    else {
        dma_enquire(DMA_DISKETTE_CHANNEL, &ignored_address, &dma_count);
        count = ((unsigned int)dma_count + 1u + sector_bytes - 1u) / sector_bytes;
    }
    for (index = 0u; index < count; ++index) {
        unsigned int current_sector = sector + index;
        unsigned long offset;
        if (current_sector > drive->sectors) return 0;
        offset = (((unsigned long)cylinder * drive->heads + head) *
            drive->sectors + (current_sector - 1u)) * sector_bytes;
        if (writing) {
            if (drive->mode == LIB_STORAGE_MEDIUM_READONLY) return 0;
            if (fla_ndma) fla_ndma_req_rd(buffer, (int)sector_bytes);
            else (void)dma_request(DMA_DISKETTE_CHANNEL, buffer, (word)sector_bytes);
            if (lib_storage_medium_write_at(drive->medium, offset, buffer,
                    sector_bytes) != LIB_STATUS_OK) return 0;
        } else {
            if (lib_storage_medium_read_at(drive->medium, offset, buffer,
                    sector_bytes) != LIB_STATUS_OK) return 0;
            if (fla_ndma) fla_ndma_req_wt(buffer, (int)sector_bytes);
            else (void)dma_request(DMA_DISKETTE_CHANNEL, buffer, (word)sector_bytes);
        }
    }
    drive->cylinder = cylinder;
    *result_cylinder = cylinder;
    *result_head = head;
    *result_sector = sector;
    softpc_gfi_update_chrn(result_cylinder, result_head, result_sector,
        get_c0_MT(command), get_c0_EOT(command), count);
    return 1;
}

/* A raw image has the ordinary IBM sequential sector map.  Formatting is
   therefore still a host-media operation: the original FLA owns command
   timing, DMA setup and FDC result delivery; this port consumes the CHRN
   list already placed in the original DMA channel and writes its filler. */
static int softpc_gfi_format(softpc_gfi_image_drive *drive,
    FDC_CMD_BLOCK *command)
{
    unsigned int cylinder = drive->cylinder;
    unsigned int head = get_c3_head(command);
    const unsigned int sector_bytes = SOFTPC_GFI_SECTOR_BYTES;
    unsigned int count = get_c3_SC(command);
    unsigned int index;
    char id[4];
    char filler[SOFTPC_GFI_SECTOR_BYTES];

    if (drive->medium == NULL ||
        drive->mode == LIB_STORAGE_MEDIUM_READONLY || get_c3_N(command) != 2u)
        return 0;
    if (count == 0u ||
        count > drive->sectors || cylinder >= drive->cylinders ||
        head >= drive->heads)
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
        offset = (((unsigned long)cylinder * drive->heads + head) *
            drive->sectors + (sector - 1u)) * sector_bytes;
        if (lib_storage_medium_write_at(drive->medium, offset, filler,
                sector_bytes) != LIB_STATUS_OK)
            return 0;
    }
    return 1;
}

static SHORT softpc_gfi_command(FDC_CMD_BLOCK *command,
    FDC_RESULT_BLOCK *result)
{
    UTINY unit = (UTINY)get_type_drive(command);
    softpc_gfi_image_drive *drive;
    unsigned int cylinder;
    unsigned int head;
    unsigned int sector;
    unsigned int size;
    int writing;
    int okay;

    if (unit >= MAX_DISKETTES) return FAILURE;
    drive = &softpc_gfi_drives[unit];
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
        softpc_gfi_result(result, unit, drive->cylinder, get_c4_head(command),
            1u, 2u, drive->medium == NULL, 0);
        return SUCCESS;
    case FDC_READ_DATA:
    case FDC_WRITE_DATA:
        writing = get_type_cmd(command) == FDC_WRITE_DATA;
        okay = softpc_gfi_transfer(drive, command, writing, &cylinder, &head,
            &sector);
        softpc_gfi_result(result, unit, cylinder, head, sector, size, !okay,
            writing && drive->medium != NULL &&
                drive->mode == LIB_STORAGE_MEDIUM_READONLY);
        return SUCCESS;
    case FDC_FORMAT_TRACK:
        okay = softpc_gfi_format(drive, command);
        softpc_gfi_result(result, unit, drive->cylinder, get_c3_head(command),
            get_c3_SC(command), get_c3_N(command), !okay,
            drive->medium != NULL && drive->mode == LIB_STORAGE_MEDIUM_READONLY);
        return SUCCESS;
    default:
        return FAILURE;
    }
}

static SHORT softpc_gfi_drive_idle IFN1(UTINY, drive)
{ UNUSED(drive); return SUCCESS; }
static SHORT softpc_gfi_high IFN2(UTINY, drive, half_word, rate)
{ UNUSED(drive); UNUSED(rate); return SUCCESS; }
static SHORT softpc_gfi_drive_type IFN1(UTINY, drive)
{ return drive < MAX_DISKETTES ? (SHORT)softpc_gfi_drives[drive].drive_type : GFI_DRIVE_TYPE_NULL; }
static SHORT softpc_gfi_change IFN1(UTINY, drive)
{
    /* DIR bit 7 stays asserted until a step with media present. */
    return drive < MAX_DISKETTES &&
        softpc_gfi_drives[drive].medium != NULL && !softpc_gfi_drives[drive].changed ?
        SUCCESS : FAILURE;
}
static SHORT softpc_gfi_reset IFN2(FDC_RESULT_BLOCK *, result, UTINY, drive)
{
    if (drive >= MAX_DISKETTES) return FAILURE;
    softpc_gfi_drives[drive].cylinder = 0u;
    put_r3_ST0(result, 0);
    put_r3_PCN(result, 0);
    return SUCCESS;
}

static void softpc_gfi_install(UTINY drive)
{
    gfi_function_table[drive].command_fn = softpc_gfi_command;
    gfi_function_table[drive].drive_on_fn = softpc_gfi_drive_idle;
    gfi_function_table[drive].drive_off_fn = softpc_gfi_drive_idle;
    gfi_function_table[drive].reset_fn = softpc_gfi_reset;
    gfi_function_table[drive].high_fn = softpc_gfi_high;
    gfi_function_table[drive].drive_type_fn = softpc_gfi_drive_type;
    gfi_function_table[drive].change_fn = softpc_gfi_change;
}

int softpc_platform_floppy_attach(const char *path, lib_storage_medium_mode mode)
{
    softpc_gfi_image_drive *drive = &softpc_gfi_drives[0];
    softpc_gfi_image_drive candidate = {0};
    softpc_gfi_image_drive retired;
    lib_size bytes;
    if (mode > LIB_STORAGE_MEDIUM_OVERLAY) return 0;
    /* A request can name the current attachment.  Keep it in place: Windows
       need not permit a second open of the same file, and there is no
       replacement to commit.  The original GFI vectors still need their
       normal installation. */
    if (path != NULL && drive->medium != NULL && drive->mode == mode &&
        lib_text_compare(drive->path, path) == 0) {
        softpc_gfi_install(0);
        return 1;
    }
    if (path != NULL && lib_text_length(path) >= sizeof(candidate.path)) return 0;
    if (path != NULL && (lib_storage_medium_open(path, mode, &candidate.medium) !=
            LIB_STATUS_OK ||
        (bytes = lib_storage_medium_byte_count(candidate.medium)) > LONG_MAX ||
        !softpc_gfi_geometry((long)bytes, &candidate))) {
        lib_storage_medium_destroy(&candidate.medium);
        return 0;
    }
    if (path != NULL) {
        candidate.mode = mode;
        lib_memory_copy(candidate.path, path, lib_text_length(path) + 1u);
    }
    /* Initial media selects the physical profile once. Eject and later
       images change media geometry, never the installed drive capability. */
    candidate.drive_type = drive->drive_type;
    candidate.cylinder = drive->cylinder;
    candidate.changed = drive->drive_type != GFI_DRIVE_TYPE_NULL && path != NULL;
    if (candidate.drive_type == GFI_DRIVE_TYPE_NULL) {
        if (candidate.cylinders == 40u) candidate.drive_type = GFI_DRIVE_TYPE_360;
        else if (candidate.sectors == 9u) candidate.drive_type = GFI_DRIVE_TYPE_720;
        else if (candidate.sectors == 15u) candidate.drive_type = GFI_DRIVE_TYPE_12;
        else if (candidate.sectors == 36u) candidate.drive_type = GFI_DRIVE_TYPE_288;
        else candidate.drive_type = GFI_DRIVE_TYPE_144;
    }
    retired = *drive;
    *drive = candidate;
    softpc_gfi_install(0);
    return lib_storage_medium_destroy(&retired.medium) == LIB_STATUS_OK;
}

void softpc_platform_floppy_detach(void)
{
    lib_storage_medium_destroy(&softpc_gfi_drives[0].medium);
    lib_memory_set(softpc_gfi_drives, 0, sizeof(softpc_gfi_drives));
    (void)gfi_empty_active(C_FLOPPY_A_DEVICE, TRUE, NULL);
}

/* The original CMOS POST asks the product configuration layer whether drive
 * A exists.  Expose only that fixed-machine fact; image paths remain private
 * to this host media backend. */
char *softpc_platform_floppy_config_value(void)
{
    return softpc_gfi_drives[0].drive_type != GFI_DRIVE_TYPE_NULL ?
        softpc_gfi_attached_config_value : softpc_gfi_empty_config_value;
}

void softpc_device_snapshot_capture_floppy_host(softpc_device_floppy_host_state *state)
{
    state->drive_type[0] = softpc_gfi_drives[0].drive_type;
    state->drive_type[1] = softpc_gfi_drives[1].drive_type;
    state->cylinder = (lib_u8)softpc_gfi_drives[0].cylinder;
    state->changed = softpc_gfi_drives[0].changed;
}

int softpc_device_snapshot_restore_floppy_host(const softpc_device_floppy_host_state *state)
{
    /* The fixed machine has A only. Reject unsupported physical topology. */
    if (state->drive_type[0] < GFI_DRIVE_TYPE_360 ||
        state->drive_type[0] > GFI_DRIVE_TYPE_288 ||
        state->drive_type[1] != GFI_DRIVE_TYPE_NULL) return 0;
    softpc_gfi_drives[0].drive_type = state->drive_type[0];
    softpc_gfi_drives[0].cylinder = state->cylinder;
    softpc_gfi_drives[0].changed = state->changed != 0;
    softpc_gfi_install(0);
    return 1;
}

void softpc_floppy_media_view(unsigned slot, softpc_media_view *view)
{
    *view = (softpc_media_view){0};
    if (slot >= MAX_DISKETTES) return;
    view->medium = softpc_gfi_drives[slot].medium;
    view->path = softpc_gfi_drives[slot].path;
    view->mode = softpc_gfi_drives[slot].mode;
}

lib_status softpc_floppy_media_restore(unsigned slot, const char *path,
    lib_storage_medium_mode mode, lib_storage_medium **replacement)
{
    softpc_gfi_image_drive *drive;
    lib_storage_medium *retired = NULL;
    lib_status status = LIB_STATUS_OK;
    if (slot >= MAX_DISKETTES || replacement == NULL ||
        mode > LIB_STORAGE_MEDIUM_OVERLAY ||
        (path != NULL && lib_text_length(path) >= sizeof(softpc_gfi_drives[slot].path)))
        return LIB_STATUS_INVALID_ARGUMENT;
    /* This product exposes only drive A through the GFI attach route. An
       absent archive slot for any other controller position is a no-op; it
       must not detach drive A while replaying the fixed four-slot archive. */
    if (slot != 0u)
        return path == NULL && *replacement == NULL ? LIB_STATUS_OK :
            LIB_STATUS_INVALID_ARGUMENT;
    drive = &softpc_gfi_drives[slot];
    if (path == NULL) {
        if (*replacement != NULL) return LIB_STATUS_INVALID_ARGUMENT;
        return softpc_platform_floppy_attach(NULL, mode) ? LIB_STATUS_OK :
            LIB_STATUS_IO_ERROR;
    }
    if (*replacement != NULL) {
        if (lib_storage_medium_byte_count(*replacement) > LONG_MAX)
            return LIB_STATUS_INVALID_ARGUMENT;
        status = lib_storage_medium_replace(&drive->medium, *replacement, &retired);
        if (status != LIB_STATUS_OK) return status;
        *replacement = NULL;
        status = lib_storage_medium_destroy(&retired);
        drive->mode = mode;
        lib_memory_copy(drive->path, path, lib_text_length(path) + 1u);
        if (drive->medium == NULL || !softpc_gfi_geometry(
            (long)lib_storage_medium_byte_count(drive->medium), drive))
            return LIB_STATUS_INVALID_ARGUMENT;
        softpc_gfi_install((UTINY)slot);
    } else if (drive->medium == NULL || drive->mode != mode ||
        lib_text_compare(drive->path, path) != 0) {
        return LIB_STATUS_INVALID_ARGUMENT;
    }
    return status;
}
