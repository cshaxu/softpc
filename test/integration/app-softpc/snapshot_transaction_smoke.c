#include "../../app-softpc/fixture_time.h"
#include "lib/types/types_interface.h"
#include "machine/driver.h"
#include "machine/snapshot.h"
#include "compat/ccpu/archive.h"
#include "compat/media_snapshot.h"
#include "compat/devices/snapshot.h"

#include <assert.h>
#include <stdio.h>

#ifdef _WIN32
#include <windows.h>

typedef struct snapshot_bytes {
    lib_u8 *bytes;
    lib_size count;
    lib_size capacity;
    lib_size offset;
} snapshot_bytes;

static lib_status snapshot_write(void *opaque, const lib_u8 *bytes,
    lib_size byte_count)
{
    snapshot_bytes *stream = opaque;
    lib_u8 *replacement;
    lib_size required;
    if (stream == NULL || (bytes == NULL && byte_count != 0u) ||
        byte_count > (lib_size)-1 - stream->count)
        return LIB_STATUS_INVALID_ARGUMENT;
    required = stream->count + byte_count;
    if (required > stream->capacity) {
        replacement = lib_reallocate(stream->bytes, required);
        if (replacement == NULL) return LIB_STATUS_NO_MEMORY;
        stream->bytes = replacement;
        stream->capacity = required;
    }
    if (byte_count != 0u) lib_memory_copy(stream->bytes + stream->count, bytes, byte_count);
    stream->count = required;
    return LIB_STATUS_OK;
}

static lib_status snapshot_read(void *opaque, lib_u8 *bytes,
    lib_size byte_count)
{
    snapshot_bytes *stream = opaque;
    if (stream == NULL || (bytes == NULL && byte_count != 0u) ||
        stream->offset > stream->count || byte_count > stream->count - stream->offset)
        return LIB_STATUS_INVALID_ARGUMENT;
    if (byte_count != 0u) lib_memory_copy(bytes, stream->bytes + stream->offset, byte_count);
    stream->offset += byte_count;
    return LIB_STATUS_OK;
}

static void snapshot_set_u64_le(lib_u8 *bytes, lib_u64 value)
{
    lib_size index;
    for (index = 0u; index < 8u; ++index)
        bytes[index] = (lib_u8)(value >> (index * 8u));
}

static lib_u64 snapshot_get_u64_le(const lib_u8 *bytes)
{
    lib_u64 value = 0u;
    lib_size index;
    for (index = 0u; index < 8u; ++index)
        value |= (lib_u64)bytes[index] << (index * 8u);
    return value;
}

static lib_status snapshot_file_write(void *opaque, const lib_u8 *bytes,
    lib_size byte_count)
{
    FILE *file = opaque;
    if (file == NULL || (bytes == NULL && byte_count != 0u))
        return LIB_STATUS_INVALID_ARGUMENT;
    return byte_count == 0u || fwrite(bytes, 1u, byte_count, file) == byte_count ?
        LIB_STATUS_OK : LIB_STATUS_IO_ERROR;
}

static lib_status snapshot_file_read(void *opaque, lib_u8 *bytes,
    lib_size byte_count)
{
    FILE *file = opaque;
    if (file == NULL || (bytes == NULL && byte_count != 0u))
        return LIB_STATUS_INVALID_ARGUMENT;
    return byte_count == 0u || fread(bytes, 1u, byte_count, file) == byte_count ?
        LIB_STATUS_OK : LIB_STATUS_IO_ERROR;
}

static lib_bool wait_for_state(emulator_machine *machine,
    emulator_machine_state expected)
{
    lib_u64 deadline = softpc_test_clock_milliseconds() + 5000u;
    do {
        if (emulator_machine_state_get(machine) == expected) return LIB_TRUE;
        softpc_test_sleep_milliseconds(10u);
    } while (softpc_test_clock_milliseconds() < deadline);
    return LIB_FALSE;
}

static lib_bool snapshot_write_media(const char *path)
{
    lib_u8 sector[512] = { 0 };
    static const lib_u8 program[] = {
        0xb8, 0x13, 0x00, 0xcd, 0x10, /* BIOS mode 13h */
        0xb8, 0x00, 0xa0, 0x8e, 0xc0, /* ES = video memory */
        0xfa, 0xb0, 0x0c,             /* poll directly, without BIOS IRQ1 */
        0x31, 0xff, 0xb9, 0x00, 0xfa, /* 64000 pixels */
        0xfc, 0xf3, 0xaa,
        0xe4, 0x64, 0xa8, 0x01, 0x74, 0xfa, /* poll keyboard status */
        0xe4, 0x60, 0xb0, 0x0a, 0xeb, 0xec /* consume key; repaint */
    };
    FILE *file;

    if (path == NULL) return LIB_FALSE;
    lib_memory_copy(sector, program, sizeof(program));
    sector[510] = 0x55u; sector[511] = 0xaau;
    file = fopen(path, "wb");
    if (file == NULL) return LIB_FALSE;
    if (fwrite(sector, 1u, sizeof(sector), file) != sizeof(sector)) {
        fclose(file);
        return LIB_FALSE;
    }
    lib_memory_set(sector, 0, sizeof(sector));
    for (unsigned i = 1; i < 17; ++i)
        if (fwrite(sector, 1u, sizeof(sector), file) != sizeof(sector)) {
            fclose(file); return LIB_FALSE;
        }
    return fclose(file) == 0 ? LIB_TRUE : LIB_FALSE;
}

static void snapshot_options(softpc_machine_options *options, const char *path)
{
    *options = (softpc_machine_options) { 0 };
    options->floppy_path = path;
    options->hard_disk_path = path;
    options->floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    options->hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY;
}

/* The executor is parked for these direct host-media fixture operations. */
static lib_bool snapshot_media_bytes(lib_bool write, lib_bool later)
{
    unsigned i;
    for (i = 0; i < 2; ++i) {
        softpc_media_view view;
        lib_u8 bytes[512];
        lib_u8 value = (lib_u8)(0x41u + i);
        if (i == 0) softpc_floppy_media_view(0, &view);
        else softpc_hdd_media_view(0, &view);
        if (view.medium == NULL || view.mode != LIB_STORAGE_MEDIUM_OVERLAY)
            return LIB_FALSE;
        if (i == 0) {
            softpc_device_floppy_host_state drive;
            softpc_device_snapshot_capture_floppy_host(&drive);
            if (write) {
                drive.cylinder = later ? 1u : 37u;
                drive.changed = !later;
                if (!softpc_device_snapshot_restore_floppy_host(&drive)) return LIB_FALSE;
            } else if (drive.cylinder != 37u || !drive.changed) return LIB_FALSE;
        }
        lib_memory_set(bytes, later ? 0x99 : value, sizeof(bytes));
        if (write) {
            if (lib_storage_medium_write_at(view.medium, later ? 4096 : 8192,
                    bytes, sizeof(bytes)) != LIB_STATUS_OK) return LIB_FALSE;
        } else {
            if (lib_storage_medium_read_at(view.medium, 8192, bytes,
                    sizeof(bytes)) != LIB_STATUS_OK) return LIB_FALSE;
            for (unsigned n = 0; n < sizeof(bytes); ++n)
                if (bytes[n] != value) return LIB_FALSE;
            if (lib_storage_medium_read_at(view.medium, 4096, bytes,
                    sizeof(bytes)) != LIB_STATUS_OK) return LIB_FALSE;
            for (unsigned n = 0; n < sizeof(bytes); ++n)
                if (bytes[n] != 0) return LIB_FALSE;
        }
    }
    return LIB_TRUE;
}

static lib_bool snapshot_has_pixels(emulator_machine *machine, lib_u32 colour)
{
    kvm_window_frame_storage *frame = lib_allocate_zero(1, sizeof(*frame));
    lib_bool found = LIB_FALSE;
    if (frame == NULL) return LIB_FALSE;
    if (emulator_machine_copy_published_frame(machine, frame,
            emulator_machine_run_generation(machine)) && frame->frame.graphics) {
        lib_size i;
        found = LIB_TRUE;
        for (i = 0; i < frame->data.graphics->height * frame->data.graphics->stride; ++i)
            if (frame->data.graphics->pixels[i] != colour) { found = LIB_FALSE; break; }
    }
    kvm_window_frame_release(frame); lib_release(frame);
    return found;
}

static lib_bool snapshot_wait_for_pixels(emulator_machine *machine, lib_u32 colour)
{
    lib_u64 deadline = softpc_test_clock_milliseconds() + 10000u;
    do {
        if (snapshot_has_pixels(machine, colour)) return LIB_TRUE;
        softpc_test_sleep_milliseconds(10u);
    } while (softpc_test_clock_milliseconds() < deadline);
    return LIB_FALSE;
}

static int snapshot_run_transaction(void)
{
    const char *path = "softpc-snapshot-transaction-smoke.img";
    softpc_machine_options options = { 0 };
    emulator_machine_driver description = { 0 };
    softpc_machine *product = NULL;
    vm_driver *driver = NULL;
    emulator_machine *machine = NULL;
    snapshot_bytes stream = { 0 };
    snapshot_bytes retained = { 0 };
    softpc_snapshot_image expected = { 0 };
    assert(snapshot_write_media(path));
    snapshot_options(&options, path);
    assert(softpc_machine_create(&options, &product) == SOFTPC_MACHINE_OK);
    assert(vm_driver_create(&driver, product) == LIB_STATUS_OK);
    vm_driver_describe(driver, &description);
    assert(emulator_machine_create(&machine, &description) == LIB_STATUS_OK);

    assert(emulator_machine_start(machine));
    assert(wait_for_state(machine, EMULATOR_MACHINE_RUNNING));
    assert(snapshot_wait_for_pixels(machine, 0xfc5454u)); /* BIOS DAC 3Fh/15h/15h, scaled by four. */
    assert(emulator_machine_pause(machine));
    assert(wait_for_state(machine, EMULATOR_MACHINE_PAUSED));
    assert(snapshot_media_bytes(LIB_TRUE, LIB_FALSE));
    /* A failed capture must release its observer before a new paused request. */
    assert(emulator_machine_read_state(machine,
        &(emulator_machine_state_writer) { snapshot_write, NULL }) ==
        LIB_STATUS_INVALID_ARGUMENT);
    assert(emulator_machine_state_get(machine) == EMULATOR_MACHINE_PAUSED);
    /* Ordinary pause is not assumed to be a CCPU archive boundary. The
       existing state-read request privately advances to VM's checkpoint. */
    assert(emulator_machine_read_state(machine,
        &(emulator_machine_state_writer) { snapshot_write, &stream }) ==
        LIB_STATUS_OK);
    assert(stream.count != 0u);
    assert(emulator_machine_state_get(machine) == EMULATOR_MACHINE_PAUSED);
    assert(snapshot_has_pixels(machine, 0xfc5454u));
    /* The just-completed archive keeps its VM-owned checkpoint image alive
       until resume, so this second paused save must not run the guest again. */
    assert(emulator_machine_read_state(machine,
        &(emulator_machine_state_writer) { snapshot_write, &retained }) ==
        LIB_STATUS_OK);
    assert(retained.count == stream.count && emulator_machine_state_get(machine) ==
        EMULATOR_MACHINE_PAUSED);
    assert(snapshot_media_bytes(LIB_TRUE, LIB_TRUE));
    assert(emulator_machine_stop(machine));
    assert(wait_for_state(machine, EMULATOR_MACHINE_STOPPED));

    /* Fixed-width format identity rejects incompatible raw video layouts. */
    assert(stream.count >= 16u);
    stream.offset = 4u; /* A truncated header must not decode as an image. */
    assert(softpc_snapshot_image_read(&expected,
        softpc_machine_memory_bytes(product), snapshot_read, &stream) ==
        LIB_STATUS_INVALID_ARGUMENT);
    stream.offset = 0u;
    assert(softpc_snapshot_image_read(&expected,
        softpc_machine_memory_bytes(product), snapshot_read, &stream) ==
        LIB_STATUS_OK);
    stream.offset = 0u;
    assert(emulator_machine_write_state(machine,
        &(emulator_machine_state_reader) { snapshot_read, &stream }) ==
        LIB_STATUS_OK);
    assert(emulator_machine_state_get(machine) == EMULATOR_MACHINE_PAUSED);
    {
        softpc_ccpu_archive observed = { 0 };
        assert(softpc_ccpu_archive_capture(&observed));
        /* A restored image must reach Emulator's pause rendezvous before an
           executor tick can advance guest state. */
        assert(lib_memory_compare(&expected.ccpu.registers, &observed.registers,
            sizeof(observed.registers)) == 0);
        assert(lib_memory_compare(&expected.ccpu.execution, &observed.execution,
            sizeof(observed.execution)) == 0);
        assert(lib_memory_compare(expected.ccpu.memory, observed.memory,
            observed.sas.memory_bytes) == 0);
        assert(lib_memory_compare(expected.ccpu.page_types, observed.page_types,
            observed.sas.page_type_bytes) == 0);
        softpc_ccpu_archive_dispose(&observed);
    }
    assert(snapshot_media_bytes(LIB_FALSE, LIB_FALSE));
    /* Save while parked inside the restore rendezvous, then rearm once more. */
    for (unsigned capture = 0; capture < 2; ++capture) {
        retained.count = 0;
        assert(emulator_machine_read_state(machine,
            &(emulator_machine_state_writer) { snapshot_write, &retained }) ==
            LIB_STATUS_OK);
        assert(retained.count != 0 &&
            emulator_machine_state_get(machine) == EMULATOR_MACHINE_PAUSED);
    }
    assert(emulator_machine_stop(machine));
    assert(wait_for_state(machine, EMULATOR_MACHINE_STOPPED));

    /* A declared payload boundary must be consumed exactly, never ignored. */
    {
        lib_u64 core_bytes = snapshot_get_u64_le(stream.bytes + 8u);
        assert(core_bytes != UINT64_MAX);
        snapshot_set_u64_le(stream.bytes + 8u, core_bytes + 1u);
    }
    stream.offset = 0u;
    assert(emulator_machine_write_state(machine,
        &(emulator_machine_state_reader) { snapshot_read, &stream }) !=
        LIB_STATUS_OK);
    assert(emulator_machine_state_get(machine) == EMULATOR_MACHINE_STOPPED);
    snapshot_set_u64_le(stream.bytes + 8u,
        snapshot_get_u64_le(stream.bytes + 8u) - 1u);

    stream.bytes[0] ^= 0xffu;
    stream.offset = 0u;
    assert(emulator_machine_write_state(machine,
        &(emulator_machine_state_reader) { snapshot_read, &stream }) !=
        LIB_STATUS_OK);
    assert(emulator_machine_state_get(machine) == EMULATOR_MACHINE_STOPPED);
    stream.bytes[0] ^= 0xffu;
    stream.offset = 0u;
    assert(emulator_machine_write_state(machine,
        &(emulator_machine_state_reader) { snapshot_read, &stream }) ==
        LIB_STATUS_OK);
    assert(emulator_machine_state_get(machine) == EMULATOR_MACHINE_PAUSED);
    {
        static kvm_window_frame_storage frame;
        assert(emulator_machine_copy_published_frame(machine, &frame,
            emulator_machine_run_generation(machine)));
        assert(frame.frame.text != LIB_NULL || frame.frame.graphics != LIB_NULL);
    }
    assert(emulator_machine_resume(machine));
    assert(wait_for_state(machine, EMULATOR_MACHINE_RUNNING));
    assert(emulator_machine_stop(machine));
    assert(wait_for_state(machine, EMULATOR_MACHINE_STOPPED));

    emulator_machine_destroy(machine);
    vm_driver_destroy(driver);
    softpc_machine_destroy(product);
    softpc_snapshot_image_dispose(&expected);
    lib_release(stream.bytes);
    lib_release(retained.bytes);
    assert(remove(path) == 0);
    return 0;
}

static int snapshot_run_save(const char *media_path, const char *snapshot_path,
    lib_bool empty)
{
    softpc_machine_options options;
    emulator_machine_driver description = { 0 };
    softpc_machine *product = NULL;
    vm_driver *driver = NULL;
    emulator_machine *machine = NULL;
    FILE *file;

    assert(snapshot_write_media(media_path));
    snapshot_options(&options, media_path);
    assert(softpc_machine_create(&options, &product) == SOFTPC_MACHINE_OK);
    assert(vm_driver_create(&driver, product) == LIB_STATUS_OK);
    vm_driver_describe(driver, &description);
    assert(emulator_machine_create(&machine, &description) == LIB_STATUS_OK);
    file = fopen(snapshot_path, "wb");
    assert(file != NULL);
    assert(emulator_machine_start(machine));
    assert(wait_for_state(machine, EMULATOR_MACHINE_RUNNING));
    assert(snapshot_wait_for_pixels(machine, 0xfc5454u));
    assert(emulator_machine_pause(machine));
    assert(wait_for_state(machine, EMULATOR_MACHINE_PAUSED));
    assert(snapshot_media_bytes(LIB_TRUE, LIB_FALSE));
    if (empty)
        assert(softpc_machine_set_floppy(product, NULL,
            LIB_STORAGE_MEDIUM_OVERLAY) == SOFTPC_MACHINE_OK);
    /* A non-default hardware profile must survive both a different media
       format and an empty media slot, including cross-process/width load. */
    assert(softpc_device_snapshot_restore_floppy_host(
        &(softpc_device_floppy_host_state){{3u, 0u}, 37u, !empty}));
    assert(emulator_machine_resume(machine));
    assert(wait_for_state(machine, EMULATOR_MACHINE_RUNNING));
    assert(emulator_machine_read_state(machine,
        &(emulator_machine_state_writer) { snapshot_file_write, file }) ==
        LIB_STATUS_OK);
    assert(fclose(file) == 0);
    assert(emulator_machine_state_get(machine) == EMULATOR_MACHINE_PAUSED);
    emulator_machine_destroy(machine);
    vm_driver_destroy(driver);
    softpc_machine_destroy(product);
    return 0;
}

static int snapshot_run_load(const char *startup_media_path, const char *snapshot_path,
    lib_bool expect_success, lib_bool empty)
{
    softpc_machine_options options;
    emulator_machine_driver description = { 0 };
    softpc_machine *product = NULL;
    vm_driver *driver = NULL;
    emulator_machine *machine = NULL;
    FILE *file = fopen(snapshot_path, "rb");

    assert(file != NULL);
    /* A new process starts with deliberately different INI media. Preparation
       must replace those private VM attachments before the first reset, not
       let startup configuration leak into the restored image. */
    assert(snapshot_write_media(startup_media_path));
    snapshot_options(&options, startup_media_path);
    options.floppy_mode = LIB_STORAGE_MEDIUM_READONLY;
    options.hard_disk_mode = LIB_STORAGE_MEDIUM_DIRECT;
    if (!expect_success) options.memory_bytes = 1024u * 1024u;
    assert(softpc_machine_create(&options, &product) == SOFTPC_MACHINE_OK);
    assert(vm_driver_create(&driver, product) == LIB_STATUS_OK);
    vm_driver_describe(driver, &description);
    assert(emulator_machine_create(&machine, &description) == LIB_STATUS_OK);
    if (!expect_success) {
        assert(emulator_machine_write_state(machine,
            &(emulator_machine_state_reader) { snapshot_file_read, file }) !=
            LIB_STATUS_OK);
        assert(emulator_machine_state_get(machine) == EMULATOR_MACHINE_STOPPED);
        assert(fclose(file) == 0);
        emulator_machine_destroy(machine);
        vm_driver_destroy(driver);
        softpc_machine_destroy(product);
        assert(remove(startup_media_path) == 0);
        return 0;
    }
    assert(emulator_machine_write_state(machine,
        &(emulator_machine_state_reader) { snapshot_file_read, file }) ==
        LIB_STATUS_OK);
    assert(fclose(file) == 0);
    assert(emulator_machine_state_get(machine) == EMULATOR_MACHINE_PAUSED);
    {
        static kvm_window_frame_storage frame;
        assert(emulator_machine_copy_published_frame(machine, &frame,
            emulator_machine_run_generation(machine)));
        assert(frame.frame.text != LIB_NULL || frame.frame.graphics != LIB_NULL);
    }
    assert(snapshot_has_pixels(machine, 0xfc5454u));
    {
        softpc_device_floppy_host_state floppy;
        softpc_media_view media;
        softpc_device_snapshot_capture_floppy_host(&floppy);
        assert(floppy.drive_type[0] == 3u && floppy.drive_type[1] == 0u);
        softpc_floppy_media_view(0, &media);
        assert(floppy.cylinder == 37u && floppy.changed == !empty);
        if (empty) assert(media.medium == NULL);
        else assert(snapshot_media_bytes(LIB_FALSE, LIB_FALSE));
    }
    assert(emulator_machine_resume(machine));
    assert(wait_for_state(machine, EMULATOR_MACHINE_RUNNING));
    {
        kvm_input_event event = { 0 };
        event.type = KVM_EVENT_KEY;
        event.data.key.key = BASE_KEY_ENTER;
        event.data.key.scan_code = 0x1c;
        event.data.key.pressed = 1;
        assert(emulator_machine_enqueue_input(machine, &event) == LIB_STATUS_OK);
        event.data.key.pressed = 0;
        assert(emulator_machine_enqueue_input(machine, &event) == LIB_STATUS_OK);
        /* The restored CPU must redraw every pixel through its actual video
           write rules, not merely retain the first reconstructed frame. */
        assert(snapshot_wait_for_pixels(machine, 0x54fc54u)); /* BIOS DAC 15h/3Fh/15h. */
    }
    assert(emulator_machine_stop(machine));
    assert(wait_for_state(machine, EMULATOR_MACHINE_STOPPED));
    emulator_machine_destroy(machine);
    vm_driver_destroy(driver);
    softpc_machine_destroy(product);
    assert(remove(startup_media_path) == 0);
    return 0;
}

int main(int argc, char **argv)
{
    if (argc == 1) return snapshot_run_transaction();
    if (argc == 4 && lib_text_compare(argv[1], "save") == 0)
        return snapshot_run_save(argv[2], argv[3], LIB_FALSE);
    if (argc == 4 && lib_text_compare(argv[1], "save-empty") == 0)
        return snapshot_run_save(argv[2], argv[3], LIB_TRUE);
    if (argc == 4 && lib_text_compare(argv[1], "load") == 0)
        return snapshot_run_load(argv[2], argv[3], LIB_TRUE, LIB_FALSE);
    if (argc == 4 && lib_text_compare(argv[1], "load-empty") == 0)
        return snapshot_run_load(argv[2], argv[3], LIB_TRUE, LIB_TRUE);
    if (argc == 4 && lib_text_compare(argv[1], "load-mismatch") == 0)
        return snapshot_run_load(argv[2], argv[3], LIB_FALSE, LIB_FALSE);
    fprintf(stderr, "usage: %s [save|load media snapshot]\n", argv[0]);
    return 1;
}
#else
int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    return 0;
}
#endif
