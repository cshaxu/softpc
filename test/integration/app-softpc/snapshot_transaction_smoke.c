#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
#include "machine_fixture.h"
#include "../../app-softpc/fixture_floppy_interface.h"
#include "machine/snapshot_interface.h"
#include "compat/ccpu/archive_interface.h"
#include "compat/ccpu/abi_interface.h"
#include "compat/media_snapshot_interface.h"
#include "compat/devices/snapshot_interface.h"
#include "compat/sb_resources_interface.h"

#include <assert.h>
#include <stdio.h>

#ifdef _WIN32
#include <windows.h>

typedef struct integration_app_softpc_test_snapshot_bytes {
    lib_u8 *bytes;
    lib_size count;
    lib_size capacity;
    lib_size offset;
} integration_app_softpc_test_snapshot_bytes;

static lib_status integration_app_softpc_test_snapshot_write(void *opaque, const lib_u8 *bytes,
    lib_size byte_count)
{
    integration_app_softpc_test_snapshot_bytes *stream = opaque;
    lib_u8 *replacement;
    lib_size required;
    if (!stream || byte_count > LIB_SIZE_MAX - stream->count)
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

static lib_status integration_app_softpc_test_snapshot_read(void *opaque, lib_u8 *bytes,
    lib_size byte_count)
{
    integration_app_softpc_test_snapshot_bytes *stream = opaque;
    if (stream->offset > stream->count || byte_count > stream->count - stream->offset)
        return LIB_STATUS_INVALID_ARGUMENT;
    if (byte_count != 0u) lib_memory_copy(bytes, stream->bytes + stream->offset, byte_count);
    stream->offset += byte_count;
    return LIB_STATUS_OK;
}

static void integration_app_softpc_test_snapshot_set_u64_le(lib_u8 *bytes, lib_u64 value)
{
    lib_size index;
    for (index = 0u; index < 8u; ++index)
        bytes[index] = (lib_u8)(value >> (index * 8u));
}

static lib_u64 integration_app_softpc_test_snapshot_get_u64_le(const lib_u8 *bytes)
{
    lib_u64 value = 0u;
    lib_size index;
    for (index = 0u; index < 8u; ++index)
        value |= (lib_u64)bytes[index] << (index * 8u);
    return value;
}

static lib_status integration_app_softpc_test_snapshot_file_write(void *opaque, const lib_u8 *bytes,
    lib_size byte_count)
{
    FILE *file = opaque;
    return byte_count == 0u || fwrite(bytes, 1u, byte_count, file) == byte_count ?
        LIB_STATUS_OK : LIB_STATUS_IO_ERROR;
}

static lib_status integration_app_softpc_test_snapshot_file_read(void *opaque, lib_u8 *bytes,
    lib_size byte_count)
{
    FILE *file = opaque;
    return byte_count == 0u || fread(bytes, 1u, byte_count, file) == byte_count ?
        LIB_STATUS_OK : LIB_STATUS_IO_ERROR;
}

static void integration_app_softpc_test_snapshot_write_media(const char *path)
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
    lib_memory_copy(sector, program, sizeof(program));
    app_softpc_test_write_image(path, sector, 17L * 512L);
}

static void integration_app_softpc_test_snapshot_options(app_softpc_machine_options *options, const char *path)
{
    *options = (app_softpc_machine_options) { 0 };
    options->floppy_path = path;
    options->hard_disk_path = path;
    options->floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    options->hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY;
}

/* The executor is parked for these direct host-media fixture operations. */
typedef enum integration_app_softpc_test_media_step {
    INTEGRATION_APP_SOFTPC_TEST_WRITE_ORIGINAL, INTEGRATION_APP_SOFTPC_TEST_WRITE_LATER, INTEGRATION_APP_SOFTPC_TEST_CHECK_RESTORED
} integration_app_softpc_test_media_step;

static void integration_app_softpc_test_snapshot_media_bytes(integration_app_softpc_test_media_step step)
{
    lib_bool later = step == INTEGRATION_APP_SOFTPC_TEST_WRITE_LATER;
    app_softpc_compat_devices_device_floppy_host_state drive;
    app_softpc_compat_media_view views[2];
    app_softpc_compat_floppy_media_view(0, &views[0]);
    app_softpc_compat_hdd_media_view(0, &views[1]);
    app_softpc_compat_devices_device_snapshot_capture_floppy_host(&drive);
    if (step != INTEGRATION_APP_SOFTPC_TEST_CHECK_RESTORED) {
        drive.cylinder = later ? 1u : 37u;
        drive.changed = !later;
        assert(app_softpc_compat_devices_device_snapshot_restore_floppy_host(&drive));
    } else {
        assert(drive.cylinder == 37u && drive.changed);
    }
    for (unsigned i = 0; i < 2; ++i) {
        lib_storage_medium *medium = views[i].medium;
        lib_u8 expected[512], actual[512];
        assert(medium && views[i].mode == LIB_STORAGE_MEDIUM_OVERLAY);
        lib_memory_set(expected, later ? 0x99 : 0x41u + i, sizeof(expected));
        if (step != INTEGRATION_APP_SOFTPC_TEST_CHECK_RESTORED) {
            assert(lib_storage_medium_write_at(medium, later ? 4096 : 8192,
                expected, sizeof(expected)) == LIB_STATUS_OK);
        } else {
            assert(lib_storage_medium_read_at(medium, 8192, sizeof(actual), actual) == LIB_STATUS_OK);
            assert(lib_memory_compare(actual, expected, sizeof(actual)) == 0);
            lib_memory_set(expected, 0, sizeof(expected));
            assert(lib_storage_medium_read_at(medium, 4096, sizeof(actual), actual) == LIB_STATUS_OK);
            assert(lib_memory_compare(actual, expected, sizeof(actual)) == 0);
        }
    }
}

static lib_bool integration_app_softpc_test_snapshot_has_pixels(integration_app_softpc_test_machine_fixture *fixture, lib_u32 colour)
{
    kvm_types_window_frame_storage *frame = lib_allocate_zero(1, sizeof(*frame));
    lib_bool found = LIB_FALSE;
    if (frame == NULL) return LIB_FALSE;
    if (integration_app_softpc_test_copy_current_frame(fixture, frame) && frame->frame.graphics) {
        lib_size i;
        found = LIB_TRUE;
        for (i = 0; i < frame->data.graphics->height * frame->data.graphics->stride; ++i)
            if (frame->data.graphics->pixels[i] != colour) { found = LIB_FALSE; break; }
    }
    kvm_base_window_frame_release(frame); lib_release(frame);
    return found;
}

static lib_bool integration_app_softpc_test_snapshot_wait_for_pixels(integration_app_softpc_test_machine_fixture *fixture, lib_u32 colour)
{
    lib_u64 deadline = app_softpc_test_clock_milliseconds() + 10000u;
    do {
        if (integration_app_softpc_test_snapshot_has_pixels(fixture, colour)) return LIB_TRUE;
        app_softpc_test_sleep_milliseconds(10u);
    } while (app_softpc_test_clock_milliseconds() < deadline);
    return LIB_FALSE;
}

static int integration_app_softpc_test_snapshot_run_transaction(void)
{
    const char *path = "softpc-snapshot-transaction-smoke.img";
    app_softpc_machine_options options = { 0 };
    integration_app_softpc_test_machine_fixture fixture;
    app_softpc_machine *product = NULL;
    emulator_machine *machine = NULL;
    integration_app_softpc_test_snapshot_bytes stream = { 0 };
    integration_app_softpc_test_snapshot_bytes retained = { 0 };
    app_softpc_machine_snapshot_image expected = { 0 };
    integration_app_softpc_test_snapshot_write_media(path);
    integration_app_softpc_test_snapshot_options(&options, path);
    assert(app_softpc_machine_create(&options, &product) == APP_SOFTPC_MACHINE_OK);
    assert(integration_app_softpc_test_machine_fixture_create(product, &fixture));
    machine = fixture.machine;

    assert(emulator_machine_start(machine));
    assert(integration_app_softpc_test_wait_state(machine, EMULATOR_MACHINE_RUNNING, 5000u, 10u));
    assert(integration_app_softpc_test_snapshot_wait_for_pixels(&fixture, 0xfc5454u)); /* BIOS DAC 3Fh/15h/15h, scaled by four. */
    assert(emulator_machine_pause(machine));
    assert(integration_app_softpc_test_wait_state(machine, EMULATOR_MACHINE_PAUSED, 5000u, 10u));
    integration_app_softpc_test_snapshot_media_bytes(INTEGRATION_APP_SOFTPC_TEST_WRITE_ORIGINAL);
    /* A failed capture must release its observer before a new paused request. */
    assert(emulator_machine_read_state(machine,
        &(emulator_machine_state_writer) { integration_app_softpc_test_snapshot_write, NULL }) ==
        LIB_STATUS_INVALID_ARGUMENT);
    assert(emulator_machine_state_get(machine) == EMULATOR_MACHINE_PAUSED);
    /* Ordinary pause is not assumed to be a CCPU archive boundary. The
       existing state-read request privately advances to VM's checkpoint. */
    assert(emulator_machine_read_state(machine,
        &(emulator_machine_state_writer) { integration_app_softpc_test_snapshot_write, &stream }) ==
        LIB_STATUS_OK);
    assert(stream.count != 0u);
    assert(emulator_machine_state_get(machine) == EMULATOR_MACHINE_PAUSED);
    assert(integration_app_softpc_test_snapshot_has_pixels(&fixture, 0xfc5454u));
    /* The writer owns its bytes. A second paused save can capture afresh. */
    assert(emulator_machine_read_state(machine,
        &(emulator_machine_state_writer) { integration_app_softpc_test_snapshot_write, &retained }) ==
        LIB_STATUS_OK);
    assert(retained.count == stream.count && emulator_machine_state_get(machine) ==
        EMULATOR_MACHINE_PAUSED);
    integration_app_softpc_test_snapshot_media_bytes(INTEGRATION_APP_SOFTPC_TEST_WRITE_LATER);
    assert(emulator_machine_stop(machine));
    assert(integration_app_softpc_test_wait_state(machine, EMULATOR_MACHINE_STOPPED, 5000u, 10u));

    /* Fixed-width format identity rejects incompatible raw video layouts. */
    assert(stream.count >= 16u);
    stream.offset = 4u; /* A truncated header must not decode as an image. */
    assert(app_softpc_machine_snapshot_image_read(&expected,
        integration_app_softpc_test_snapshot_read, &stream) ==
        LIB_STATUS_INVALID_ARGUMENT);
    stream.offset = 0u;
    assert(app_softpc_machine_snapshot_image_read(&expected,
        integration_app_softpc_test_snapshot_read, &stream) ==
        LIB_STATUS_OK);
    stream.offset = 0u;
    assert(emulator_machine_write_state(machine,
        &(emulator_machine_state_reader) { integration_app_softpc_test_snapshot_read, &stream }) ==
        LIB_STATUS_OK);
    assert(emulator_machine_state_get(machine) == EMULATOR_MACHINE_PAUSED);
    {
        app_softpc_compat_ccpu_archive observed = { 0 };
        assert(app_softpc_compat_ccpu_archive_capture(&observed));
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
        app_softpc_compat_ccpu_archive_dispose(&observed);
    }
    integration_app_softpc_test_snapshot_media_bytes(INTEGRATION_APP_SOFTPC_TEST_CHECK_RESTORED);
    /* A rejected writer at the restore rendezvous must allow another save. */
    assert(emulator_machine_read_state(machine,
        &(emulator_machine_state_writer) { integration_app_softpc_test_snapshot_write, NULL }) ==
        LIB_STATUS_INVALID_ARGUMENT);
    assert(emulator_machine_state_get(machine) == EMULATOR_MACHINE_PAUSED);
    /* Save while parked inside the restore rendezvous, then rearm once more. */
    for (unsigned capture = 0; capture < 2; ++capture) {
        retained.count = 0;
        assert(emulator_machine_read_state(machine,
            &(emulator_machine_state_writer) { integration_app_softpc_test_snapshot_write, &retained }) ==
            LIB_STATUS_OK);
        assert(retained.count != 0 &&
            emulator_machine_state_get(machine) == EMULATOR_MACHINE_PAUSED);
    }
    assert(emulator_machine_stop(machine));
    assert(integration_app_softpc_test_wait_state(machine, EMULATOR_MACHINE_STOPPED, 5000u, 10u));

    /* A declared payload boundary must be consumed exactly, never ignored. */
    {
        lib_u64 core_bytes = integration_app_softpc_test_snapshot_get_u64_le(stream.bytes + 8u);
        assert(core_bytes != UINT64_MAX);
        integration_app_softpc_test_snapshot_set_u64_le(stream.bytes + 8u, core_bytes + 1u);
    }
    stream.offset = 0u;
    assert(emulator_machine_write_state(machine,
        &(emulator_machine_state_reader) { integration_app_softpc_test_snapshot_read, &stream }) !=
        LIB_STATUS_OK);
    assert(emulator_machine_state_get(machine) == EMULATOR_MACHINE_STOPPED);
    integration_app_softpc_test_snapshot_set_u64_le(stream.bytes + 8u,
        integration_app_softpc_test_snapshot_get_u64_le(stream.bytes + 8u) - 1u);

    stream.bytes[0] ^= 0xffu;
    stream.offset = 0u;
    assert(emulator_machine_write_state(machine,
        &(emulator_machine_state_reader) { integration_app_softpc_test_snapshot_read, &stream }) !=
        LIB_STATUS_OK);
    assert(emulator_machine_state_get(machine) == EMULATOR_MACHINE_STOPPED);
    stream.bytes[0] ^= 0xffu;
    stream.offset = 0u;
    assert(emulator_machine_write_state(machine,
        &(emulator_machine_state_reader) { integration_app_softpc_test_snapshot_read, &stream }) ==
        LIB_STATUS_OK);
    assert(emulator_machine_state_get(machine) == EMULATOR_MACHINE_PAUSED);
    {
        kvm_types_window_frame_storage frame = {0};
        assert(integration_app_softpc_test_copy_current_frame(&fixture, &frame));
        assert(frame.frame.text != LIB_NULL || frame.frame.graphics != LIB_NULL);
        kvm_base_window_frame_release(&frame);
    }
    assert(emulator_machine_resume(machine));
    assert(integration_app_softpc_test_wait_state(machine, EMULATOR_MACHINE_RUNNING, 5000u, 10u));
    assert(emulator_machine_stop(machine));
    assert(integration_app_softpc_test_wait_state(machine, EMULATOR_MACHINE_STOPPED, 5000u, 10u));

    integration_app_softpc_test_machine_fixture_destroy(&fixture);
    assert(app_softpc_machine_destroy(product) == APP_SOFTPC_MACHINE_OK);
    app_softpc_machine_snapshot_image_dispose(&expected);
    lib_release(stream.bytes);
    lib_release(retained.bytes);
    assert(remove(path) == 0);
    return 0;
}

static int integration_app_softpc_test_snapshot_run_save(const char *media_path, const char *snapshot_path,
    lib_bool empty)
{
    app_softpc_machine_options options;
    integration_app_softpc_test_machine_fixture fixture;
    app_softpc_machine *product = NULL;
    emulator_machine *machine = NULL;
    FILE *file;

    integration_app_softpc_test_snapshot_write_media(media_path);
    integration_app_softpc_test_snapshot_options(&options, media_path);
    if (empty) options.sb_resources = SOFTPC_SB_240 | SOFTPC_SB_IRQ7 | SOFTPC_SB_DMA3;
    assert(app_softpc_machine_create(&options, &product) == APP_SOFTPC_MACHINE_OK);
    assert(integration_app_softpc_test_machine_fixture_create(product, &fixture));
    machine = fixture.machine;
    file = fopen(snapshot_path, "wb");
    assert(file != NULL);
    assert(emulator_machine_start(machine));
    assert(integration_app_softpc_test_wait_state(machine, EMULATOR_MACHINE_RUNNING, 5000u, 10u));
    assert(integration_app_softpc_test_snapshot_wait_for_pixels(&fixture, 0xfc5454u));
    assert(emulator_machine_pause(machine));
    assert(integration_app_softpc_test_wait_state(machine, EMULATOR_MACHINE_PAUSED, 5000u, 10u));
    integration_app_softpc_test_snapshot_media_bytes(INTEGRATION_APP_SOFTPC_TEST_WRITE_ORIGINAL);
    if (empty)
        assert(app_softpc_machine_set_floppy(product, NULL,
            LIB_STORAGE_MEDIUM_OVERLAY) == APP_SOFTPC_MACHINE_OK);
    /* A non-default hardware profile must survive both a different media
       format and an empty media slot, including cross-process/width load. */
    assert(app_softpc_compat_devices_device_snapshot_restore_floppy_host(
        &(app_softpc_compat_devices_device_floppy_host_state){{3u, 0u}, 37u, !empty}));
    assert(emulator_machine_resume(machine));
    assert(integration_app_softpc_test_wait_state(machine, EMULATOR_MACHINE_RUNNING, 5000u, 10u));
    assert(emulator_machine_read_state(machine,
        &(emulator_machine_state_writer) { integration_app_softpc_test_snapshot_file_write, file }) ==
        LIB_STATUS_OK);
    assert(fclose(file) == 0);
    assert(emulator_machine_state_get(machine) == EMULATOR_MACHINE_PAUSED);
    integration_app_softpc_test_machine_fixture_destroy(&fixture);
    assert(app_softpc_machine_destroy(product) == APP_SOFTPC_MACHINE_OK);
    return 0;
}

static int integration_app_softpc_test_snapshot_run_load(const char *startup_media_path, const char *snapshot_path,
    lib_bool empty)
{
    app_softpc_machine_options options;
    integration_app_softpc_test_machine_fixture fixture;
    app_softpc_machine *product = NULL;
    emulator_machine *machine = NULL;
    FILE *file = fopen(snapshot_path, "rb");

    assert(file != NULL);
    /* A new process starts with deliberately different INI media. Preparation
       must replace those private VM attachments before the first reset, not
       let startup configuration leak into the restored image. */
    integration_app_softpc_test_snapshot_options(&options, startup_media_path);
    options.floppy_mode = LIB_STORAGE_MEDIUM_READONLY;
    options.hard_disk_path = NULL;
    options.memory_bytes = 32u * 1024u * 1024u;
    const lib_u8 alternate = SOFTPC_SB_240 | SOFTPC_SB_IRQ7 | SOFTPC_SB_DMA3;
    softpc_device_sb_state sound;
    options.sb_resources = empty ? 0 : alternate;
    assert(app_softpc_machine_create(&options, &product) == APP_SOFTPC_MACHINE_OK);
    assert(integration_app_softpc_test_machine_fixture_create(product, &fixture));
    machine = fixture.machine;
    lib_status status = emulator_machine_write_state(machine,
        &(emulator_machine_state_reader) { integration_app_softpc_test_snapshot_file_read, file });
    assert(fclose(file) == 0);
    assert(app_softpc_machine_memory_bytes(product) == 16u * 1024u * 1024u);
    assert(status == LIB_STATUS_OK);
    assert(emulator_machine_state_get(machine) == EMULATOR_MACHINE_PAUSED);
    assert(integration_app_softpc_test_snapshot_has_pixels(&fixture, 0xfc5454u));
    assert(softpc_device_snapshot_capture_sb(&sound));
    assert((sound.resources & alternate) == (empty ? alternate : 0));
    {
        app_softpc_compat_devices_device_floppy_host_state floppy;
        app_softpc_compat_media_view media;
        app_softpc_compat_devices_device_snapshot_capture_floppy_host(&floppy);
        assert(floppy.drive_type[0] == 3u && floppy.drive_type[1] == 0u);
        app_softpc_compat_floppy_media_view(0, &media);
        assert(floppy.cylinder == 37u && floppy.changed == !empty);
        if (empty) assert(media.medium == NULL);
        else integration_app_softpc_test_snapshot_media_bytes(INTEGRATION_APP_SOFTPC_TEST_CHECK_RESTORED);
    }
    assert(emulator_machine_resume(machine));
    assert(integration_app_softpc_test_wait_state(machine, EMULATOR_MACHINE_RUNNING, 5000u, 10u));
    {
        kvm_types_input_event event = { 0 };
        event.type = KVM_TYPES_EVENT_KEY;
        event.data.key.key = LIB_KEY_ENTER;
        event.data.key.scan_code = 0x1c;
        event.data.key.pressed = 1;
        assert(emulator_machine_enqueue_input(machine, &event) == LIB_STATUS_OK);
        event.data.key.pressed = 0;
        assert(emulator_machine_enqueue_input(machine, &event) == LIB_STATUS_OK);
        /* The restored CPU must redraw every pixel through its actual video
           write rules, not merely retain the first reconstructed frame. */
        assert(integration_app_softpc_test_snapshot_wait_for_pixels(&fixture, 0x54fc54u)); /* BIOS DAC 15h/3Fh/15h. */
    }
    assert(emulator_machine_stop(machine));
    assert(integration_app_softpc_test_wait_state(machine, EMULATOR_MACHINE_STOPPED, 5000u, 10u));
    integration_app_softpc_test_snapshot_write_media(startup_media_path);
    /* A stopped Windows guest can leave paging enabled. POST must load
       the new ROM without consulting the previous page tables. */
    c_setCR3(0);
    c_setCR0(0x80000001u);
    assert(emulator_machine_start(machine));
    assert(integration_app_softpc_test_wait_state(machine, EMULATOR_MACHINE_RUNNING, 5000u, 10u));
    assert(emulator_machine_pause(machine));
    assert(integration_app_softpc_test_wait_state(machine, EMULATOR_MACHINE_PAUSED, 5000u, 10u));
    assert(app_softpc_machine_memory_bytes(product) == options.memory_bytes);
    assert(softpc_device_snapshot_capture_sb(&sound));
    assert((sound.resources & alternate) == options.sb_resources);
    app_softpc_compat_media_view startup;
    app_softpc_compat_floppy_media_view(0, &startup);
    assert(startup.mode == options.floppy_mode && lib_text_compare(startup.path, startup_media_path) == 0);
    assert(emulator_machine_stop(machine));
    assert(integration_app_softpc_test_wait_state(machine, EMULATOR_MACHINE_STOPPED, 5000u, 10u));
    integration_app_softpc_test_machine_fixture_destroy(&fixture);
    assert(app_softpc_machine_destroy(product) == APP_SOFTPC_MACHINE_OK);
    assert(remove(startup_media_path) == 0);
    return 0;
}

int main(int argc, char **argv)
{
    if (argc == 1) return integration_app_softpc_test_snapshot_run_transaction();
    if (argc != 4) goto usage;
    if (lib_text_compare(argv[1], "save") == 0)
        return integration_app_softpc_test_snapshot_run_save(argv[2], argv[3], LIB_FALSE);
    if (lib_text_compare(argv[1], "save-empty") == 0)
        return integration_app_softpc_test_snapshot_run_save(argv[2], argv[3], LIB_TRUE);
    if (lib_text_compare(argv[1], "load") == 0)
        return integration_app_softpc_test_snapshot_run_load(argv[2], argv[3], LIB_FALSE);
    if (lib_text_compare(argv[1], "load-empty") == 0)
        return integration_app_softpc_test_snapshot_run_load(argv[2], argv[3], LIB_TRUE);
usage:
    fprintf(stderr, "usage: %s [save|save-empty|load|load-empty media snapshot]\n", argv[0]);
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
