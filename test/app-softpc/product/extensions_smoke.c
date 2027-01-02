#include <assert.h>
#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
#include "../../lib/storage/file_probe_interface.h"
#include "../../emulator/machine/input_probe_interface.h"
#include "lib/storage/file_interface.h"
#include "app-softpc/product/extensions.c"

static int app_softpc_product_test_capture;
static unsigned app_softpc_product_test_media_calls, app_softpc_product_test_snapshot_calls;
static lib_storage_medium_mode app_softpc_product_test_media_mode;
static const char *app_softpc_product_test_media_path = "Disk Image.img";

static lib_status app_softpc_product_test_read_state(void *machine,
    const emulator_machine_state_writer *writer)
{
    lib_status status;
    (void)machine;
    ++app_softpc_product_test_snapshot_calls;
    if (app_softpc_product_test_capture == 0) return LIB_STATUS_IO_ERROR;
    assert(writer->write(writer->context, LIB_NULL, 0u) == LIB_STATUS_OK);
    if (app_softpc_product_test_capture == 1) return LIB_STATUS_IO_ERROR;
    status = writer->write(writer->context, (const lib_u8 *)"new", 3u);
    if (status != LIB_STATUS_OK) return status;
    if (app_softpc_product_test_capture == 2) return LIB_STATUS_IO_ERROR;
    return writer->write(writer->context, (const lib_u8 *)" state", 6u);
}

static lib_bool app_softpc_product_test_state_ready(void *context, lib_status *status)
{
    (void)context;
    *status = LIB_STATUS_OK;
    return LIB_TRUE;
}

static lib_status app_softpc_product_test_write_state(void *machine,
    const emulator_machine_state_reader *reader)
{
    lib_u8 bytes[9];
    (void)machine;
    ++app_softpc_product_test_snapshot_calls;
    assert(reader->read(reader->context, bytes, sizeof(bytes)) == LIB_STATUS_OK);
    assert(lib_memory_compare(bytes, "new state", sizeof(bytes)) == 0);
    return LIB_STATUS_OK;
}

static lib_bool app_softpc_product_test_set_removable_media(void *machine,
    const char *path, lib_storage_medium_mode mode)
{
    (void)machine;
    assert(app_softpc_product_test_media_path == LIB_NULL ? path == LIB_NULL :
        path != LIB_NULL && lib_text_compare(path, app_softpc_product_test_media_path) == 0);
    ++app_softpc_product_test_media_calls;
    app_softpc_product_test_media_mode = mode;
    return LIB_TRUE;
}

static void app_softpc_product_test_contents(const char *path, const char *expected)
{
    void *bytes = LIB_NULL;
    lib_size size = 0u;
    assert(lib_storage_file_read_owned(path, 128u, &bytes, &size) == LIB_STATUS_OK);
    assert(size == lib_text_length(expected));
    assert(lib_memory_compare(bytes, expected, size) == 0);
    lib_release(bytes);
}

static lib_bool app_softpc_product_test_submit_fixed(void *machine, emulator_product_monitor_command command,
    emulator_session_machine_state state, const emulator_product_monitor_arguments *arguments,
    emulator_session_command_result *out_result)
{
    return app_softpc_product_extension_submit_snapshot(LIB_NULL, machine, command, state, arguments, out_result);
}

static lib_bool app_softpc_product_test_submit_extension(void *machine, emulator_session_machine_state state,
    const char *name, const emulator_product_monitor_arguments *arguments,
    emulator_session_command_result *out_result)
{
    ibmpc_product_extensions extensions = app_softpc_product_extensions();
    return extensions.command.submit(extensions.command.context, machine, state, name, arguments, out_result);
}

int main(void)
{
    const char *path = "snapshot space-\xe6\xb5\x8b-\xf0\x9f\x8e\xb5.spcs";
    const char *modes[] = { "READONLY", "direct", "overlay" };
    const lib_storage_medium_mode mode_values[] = {
        LIB_STORAGE_MEDIUM_READONLY, LIB_STORAGE_MEDIUM_DIRECT, LIB_STORAGE_MEDIUM_OVERLAY};
    const char *invalid[] = {
        "save",
        "save \"\"",
        "save unquoted space",
        "load \"\"",
        "load unquoted space",
        "floppy insert readonly \"\"",
        "floppy insert readonly Disk Image.img",
        "floppy insert invalid disk.img",
        "floppy eject extra",
        "save \"open",
        "load \"file\"tail",
        "floppy insert readonly \"open"};
    char line[1024];
    const emulator_machine_driver driver = {
        .set_removable_media = app_softpc_product_test_set_removable_media,
        .begin_state_read = app_softpc_product_test_read_state,
        .take_state_read_result = app_softpc_product_test_state_ready,
        .write_state = app_softpc_product_test_write_state };
    emulator_product_monitor_provider provider = {
        .context = emulator_machine_test_stopped(driver), .submit_fixed = app_softpc_product_test_submit_fixed, .submit_extension = app_softpc_product_test_submit_extension};
    emulator_session_command_result result;
    lib_storage_file_writer *file = LIB_NULL;

    emulator_machine_test_reset_paused(provider.context);
    assert(lib_storage_file_writer_open(path, LIB_STORAGE_FILE_WRITER_TRUNCATE,
        &file) == LIB_STATUS_OK);
    assert(lib_storage_file_writer_write(file, "original snapshot", 17u) == LIB_STATUS_OK);
    assert(lib_storage_file_writer_close(&file) == LIB_STATUS_OK);
    lib_c_snprintf(line, sizeof(line), "save \"%s\"", path);
    for (app_softpc_product_test_capture = 0; app_softpc_product_test_capture < 4; ++app_softpc_product_test_capture) {
        emulator_product_monitor_provider_submit_line((void *)&provider,
            EMULATOR_SESSION_MACHINE_PAUSED, line, &result);
        app_softpc_product_test_contents(path, app_softpc_product_test_capture < 2 ? "original snapshot" : app_softpc_product_test_capture == 2 ? "new" : "new state");
        assert(lib_text_find_substring(result.text, app_softpc_product_test_capture == 3 ?
            "Machine saved and paused." : "Cannot save machine state.") != LIB_NULL);
    }
    assert(emulator_machine_destroy(provider.context) == LIB_STATUS_OK);
    provider.context = emulator_machine_test_stopped(driver);
    lib_c_snprintf(line, sizeof(line), "load \"%s\"", path);
    emulator_product_monitor_provider_submit_line((void *)&provider,
        EMULATOR_SESSION_MACHINE_INIT, line, &result);
    assert(lib_text_find_substring(result.text, "Machine loaded and paused.") != LIB_NULL);
    assert(lib_storage_test_remove_file(path));
    emulator_product_monitor_provider_submit_line((void *)&provider,
        EMULATOR_SESSION_MACHINE_PAUSED, "save .", &result);
    assert(lib_text_find_substring(result.text, "Cannot save machine state.") != LIB_NULL);
    app_softpc_product_test_capture = 0;
    lib_c_snprintf(line, sizeof(line), "save \"%s\"", path);
    emulator_product_monitor_provider_submit_line((void *)&provider,
        EMULATOR_SESSION_MACHINE_RUNNING, line, &result);
    {
        lib_storage_file_reader *reader = LIB_NULL;
        assert(lib_storage_file_reader_open(path, &reader) != LIB_STATUS_OK && reader == LIB_NULL);
    }
    for (unsigned i = 0; i < 3u; ++i) {
        lib_c_snprintf(line, sizeof(line), "FlOpPy  insert\t%s \"%s\"", modes[i], app_softpc_product_test_media_path);
        emulator_product_monitor_provider_submit_line((void *)&provider,
            EMULATOR_SESSION_MACHINE_PAUSED, line, &result);
        assert(app_softpc_product_test_media_calls == i + 1u && app_softpc_product_test_media_mode == mode_values[i]);
    }
    app_softpc_product_test_media_path = "O:\\Disk Images\\\xe6\xb5\x8b\xe8\xaf\x95.img";
    lib_c_snprintf(line, sizeof(line), "floppy insert readonly \"%s\"", app_softpc_product_test_media_path);
    const char *changes[] = { line, "floppy eject" };
    for (unsigned i = 0; i < sizeof(changes) / sizeof(changes[0]); ++i) {
        emulator_product_monitor_provider_submit_line((void *)&provider,
            EMULATOR_SESSION_MACHINE_ERROR, changes[i], &result);
        assert(app_softpc_product_test_media_calls == 3u && result.arm_prompt &&
            lib_text_compare(result.text, "Machine has failed; exit and restart the program.\r\n") == 0);
        emulator_product_monitor_provider_submit_line((void *)&provider,
            EMULATOR_SESSION_MACHINE_RUNNING, changes[i], &result);
        assert(app_softpc_product_test_media_calls == 3u && result.arm_prompt &&
            lib_text_compare(result.text, "Cannot change floppy media now.\r\n") == 0);
    }
    emulator_product_monitor_provider_submit_line((void *)&provider,
        EMULATOR_SESSION_MACHINE_PAUSED, line, &result);
    assert(app_softpc_product_test_media_calls == 4u);
    unsigned before = app_softpc_product_test_snapshot_calls;
    for (unsigned i = 0; i < sizeof(invalid) / sizeof(invalid[0]); ++i) {
        emulator_product_monitor_provider_submit_line((void *)&provider,
            EMULATOR_SESSION_MACHINE_PAUSED, invalid[i], &result);
        assert(app_softpc_product_test_media_calls == 4u && app_softpc_product_test_snapshot_calls == before);
        assert(lib_text_find_substring(result.text, i < 9u ? "Usage:" : "Invalid command syntax.") != LIB_NULL);
    }
    app_softpc_product_test_media_path = LIB_NULL;
    emulator_product_monitor_provider_submit_line((void *)&provider,
        EMULATOR_SESSION_MACHINE_PAUSED, "FLOPPY EJECT", &result);
    assert(app_softpc_product_test_media_calls == 5u && app_softpc_product_test_media_mode == LIB_STORAGE_MEDIUM_OVERLAY);
    assert(lib_text_find_substring(result.text, "Floppy ejected.") != LIB_NULL);
    assert(emulator_machine_destroy(provider.context) == LIB_STATUS_OK);
    lib_c_printf("SoftPC extensions: Monitor arguments, deferred output and media modes OK\n");
    return 0;
}
