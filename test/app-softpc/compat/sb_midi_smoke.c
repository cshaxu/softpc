#include "lib/types/test_interface.h"
#include "lib/base/sync_interface.h"
#include "compat/sb_midi_interface.h"

struct lib_base_sync_mutex { lib_bool held; };
struct lib_audio_midi_output { lib_u32 token; };
static lib_base_sync_mutex app_softpc_compat_test_guard;
static lib_audio_midi_output app_softpc_compat_test_output;
static lib_status app_softpc_compat_test_create_status, app_softpc_compat_test_volume_status, app_softpc_compat_test_reset_status, app_softpc_compat_test_destroy_status;
static lib_status app_softpc_compat_test_send_status, app_softpc_compat_test_wait_status, app_softpc_compat_test_cancel_status;
static lib_u16 app_softpc_compat_test_current_left = 12000, app_softpc_compat_test_current_right = 23000;
static lib_u32 app_softpc_compat_test_creates, app_softpc_compat_test_destroys, app_softpc_compat_test_resets, app_softpc_compat_test_shorts, app_softpc_compat_test_longs, app_softpc_compat_test_waits, app_softpc_compat_test_cancels, app_softpc_compat_test_sets;
static lib_bool app_softpc_compat_test_exit_requested, app_softpc_compat_test_inject_cancel, app_softpc_compat_test_stale_cancel;

int softpc_ccpu_lifecycle_exit_requested(void) { return app_softpc_compat_test_exit_requested; }
lib_status lib_base_sync_mutex_create(lib_base_sync_mutex **value)
{ *value = &app_softpc_compat_test_guard; return LIB_STATUS_OK; }
void lib_base_sync_mutex_destroy(lib_base_sync_mutex *value)
{ lib_test_assert(!value || (value == &app_softpc_compat_test_guard && !app_softpc_compat_test_guard.held)); }
void lib_base_sync_mutex_lock(lib_base_sync_mutex *value)
{ lib_test_assert(value == &app_softpc_compat_test_guard && !app_softpc_compat_test_guard.held); app_softpc_compat_test_guard.held = LIB_TRUE; }
void lib_base_sync_mutex_unlock(lib_base_sync_mutex *value)
{ lib_test_assert(value == &app_softpc_compat_test_guard && app_softpc_compat_test_guard.held); app_softpc_compat_test_guard.held = LIB_FALSE; }
lib_status lib_audio_midi_output_create(lib_audio_midi_output **value)
{ ++app_softpc_compat_test_creates; *value = app_softpc_compat_test_create_status == LIB_STATUS_OK ? &app_softpc_compat_test_output : LIB_NULL; return app_softpc_compat_test_create_status; }
lib_status lib_audio_midi_output_get_volume(lib_audio_midi_output *value,
    lib_u16 *left, lib_u16 *right)
{ lib_test_assert(value == &app_softpc_compat_test_output); *left = app_softpc_compat_test_current_left; *right = app_softpc_compat_test_current_right; return app_softpc_compat_test_volume_status; }
lib_status lib_audio_midi_output_set_volume(lib_audio_midi_output *value,
    lib_u16 left, lib_u16 right)
{
    lib_test_assert(value == &app_softpc_compat_test_output); ++app_softpc_compat_test_sets;
    if (app_softpc_compat_test_volume_status == LIB_STATUS_OK) { app_softpc_compat_test_current_left = left; app_softpc_compat_test_current_right = right; }
    return app_softpc_compat_test_volume_status;
}
lib_status lib_audio_midi_output_cancel_wait(lib_audio_midi_output *value)
{ lib_test_assert(value == &app_softpc_compat_test_output && app_softpc_compat_test_guard.held); ++app_softpc_compat_test_cancels; return app_softpc_compat_test_cancel_status; }
static lib_status app_softpc_compat_test_after_cancel(lib_status status)
{
    if (!app_softpc_compat_test_stale_cancel) return status;
    app_softpc_compat_test_stale_cancel = LIB_FALSE;
    return LIB_STATUS_INVALID_STATE;
}

lib_status lib_audio_midi_output_reset(lib_audio_midi_output *value)
{
    lib_test_assert(value == &app_softpc_compat_test_output && !app_softpc_compat_test_guard.held); ++app_softpc_compat_test_resets;
    return app_softpc_compat_test_after_cancel(app_softpc_compat_test_reset_status);
}
lib_status lib_audio_midi_output_prepare_destroy(lib_audio_midi_output *value)
{
    lib_test_assert(value == &app_softpc_compat_test_output && !app_softpc_compat_test_guard.held);
    if (app_softpc_compat_test_inject_cancel) {
        app_softpc_compat_test_inject_cancel = LIB_FALSE;
        lib_test_assert(app_softpc_compat_sb_midi_cancel() == LIB_STATUS_OK);
        return LIB_STATUS_INVALID_STATE;
    }
    return LIB_STATUS_OK;
}
lib_status lib_audio_midi_output_destroy_prepared(lib_audio_midi_output **value)
{
    lib_test_assert(*value == &app_softpc_compat_test_output && app_softpc_compat_test_guard.held); ++app_softpc_compat_test_destroys;
    if (app_softpc_compat_test_destroy_status == LIB_STATUS_OK) *value = LIB_NULL;
    return app_softpc_compat_test_destroy_status;
}
lib_status lib_audio_midi_output_send_short(lib_audio_midi_output *value,
    const lib_u8 *bytes, lib_u32 count)
{
    lib_test_assert(value == &app_softpc_compat_test_output && !app_softpc_compat_test_guard.held && count == 3 && bytes[0] == 0x90);
    ++app_softpc_compat_test_shorts;
    return app_softpc_compat_test_after_cancel(app_softpc_compat_test_send_status);
}
lib_status lib_audio_midi_output_send_sysex(lib_audio_midi_output *value,
    const lib_u8 *bytes, lib_u32 count)
{
    lib_test_assert(value == &app_softpc_compat_test_output && !app_softpc_compat_test_guard.held && count == 3 && bytes[0] == 0xf0);
    ++app_softpc_compat_test_longs; return app_softpc_compat_test_send_status;
}
lib_status lib_audio_midi_output_wait_writable(lib_audio_midi_output *value)
{
    lib_test_assert(value == &app_softpc_compat_test_output && !app_softpc_compat_test_guard.held); ++app_softpc_compat_test_waits;
    if (app_softpc_compat_test_inject_cancel) {
        app_softpc_compat_test_exit_requested = LIB_TRUE;
        lib_test_assert(app_softpc_compat_sb_midi_cancel() == LIB_STATUS_OK);
        return LIB_STATUS_INVALID_STATE;
    }
    app_softpc_compat_test_send_status = LIB_STATUS_OK;
    return app_softpc_compat_test_wait_status;
}

static void app_softpc_compat_test_verify_external_volume(lib_u16 left, lib_u16 right, lib_bool change_gain)
{
    lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_OK);
    app_softpc_compat_test_current_left = left;
    app_softpc_compat_test_current_right = right;
    if (change_gain) lib_test_assert(softpc_sb_midi_gain(16000) == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_midi_close() == LIB_STATUS_OK);
    lib_test_assert(app_softpc_compat_test_current_left == left && app_softpc_compat_test_current_right == right);
}

static const lib_u8 app_softpc_compat_test_note[] = {0x90, 60, 127}, app_softpc_compat_test_sysex[] = {0xf0, 1, 0xf7};

static void app_softpc_compat_test_verify_playback(void)
{
    lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(app_softpc_compat_sb_midi_prepare() == LIB_STATUS_OK);
    lib_test_assert(app_softpc_compat_sb_midi_prepare() == LIB_STATUS_OK);
    app_softpc_compat_test_create_status = LIB_STATUS_UNSUPPORTED;
    lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_UNSUPPORTED);
    lib_test_assert(app_softpc_compat_test_creates == 1);
    app_softpc_compat_test_create_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_OK);
    lib_test_assert(app_softpc_compat_test_sets == 1);
    lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(app_softpc_compat_test_creates == 2);
    lib_test_assert(softpc_sb_midi_write(app_softpc_compat_test_note, 3) == LIB_STATUS_OK);
    lib_test_assert(app_softpc_compat_test_shorts == 1);
    app_softpc_compat_test_stale_cancel = LIB_TRUE;
    lib_test_assert(softpc_sb_midi_write(app_softpc_compat_test_note, 3) == LIB_STATUS_OK);
    lib_test_assert(app_softpc_compat_test_shorts == 3);
    app_softpc_compat_test_send_status = LIB_STATUS_LIMIT_EXCEEDED;
    lib_test_assert(softpc_sb_midi_write(app_softpc_compat_test_sysex, 3) == LIB_STATUS_OK);
    lib_test_assert(app_softpc_compat_test_longs == 2 && app_softpc_compat_test_waits == 1);
    app_softpc_compat_test_send_status = LIB_STATUS_LIMIT_EXCEEDED; app_softpc_compat_test_inject_cancel = LIB_TRUE;
    lib_test_assert(softpc_sb_midi_write(app_softpc_compat_test_sysex, 3) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(app_softpc_compat_test_cancels == 1 && app_softpc_compat_test_longs == 3 && app_softpc_compat_test_waits == 2);
    lib_test_assert(softpc_sb_midi_write(app_softpc_compat_test_note, 3) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(app_softpc_compat_test_shorts == 3);
    app_softpc_compat_test_exit_requested = app_softpc_compat_test_inject_cancel = LIB_FALSE; app_softpc_compat_test_send_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_midi_write(app_softpc_compat_test_sysex, 3) == LIB_STATUS_OK);
    lib_test_assert(app_softpc_compat_test_longs == 4);
    app_softpc_compat_test_stale_cancel = LIB_TRUE;
    lib_test_assert(softpc_sb_midi_reset() == LIB_STATUS_OK);
    lib_test_assert(app_softpc_compat_test_resets == 2);
    lib_test_assert(softpc_sb_midi_gain(40000) == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_midi_close() == LIB_STATUS_OK);
    lib_test_assert(app_softpc_compat_test_destroys == 1);
    lib_test_assert(app_softpc_compat_test_current_left == 12000 && app_softpc_compat_test_current_right == 23000);
    lib_test_assert(app_softpc_compat_sb_midi_cancel() == LIB_STATUS_OK);
    lib_test_assert(app_softpc_compat_test_cancels == 1);

    app_softpc_compat_test_verify_external_volume(111, 222, LIB_FALSE);
    app_softpc_compat_test_verify_external_volume(333, 444, LIB_TRUE);
    app_softpc_compat_test_volume_status = LIB_STATUS_UNSUPPORTED;
    lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_midi_write(app_softpc_compat_test_note, 3) == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_midi_gain(16000) == LIB_STATUS_UNSUPPORTED);
    app_softpc_compat_test_destroy_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(app_softpc_compat_sb_midi_dispose() == LIB_STATUS_IO_ERROR);
    lib_test_assert(app_softpc_compat_sb_midi_cancel() == LIB_STATUS_OK);
    lib_test_assert(app_softpc_compat_test_cancels == 2);
    app_softpc_compat_test_destroy_status = LIB_STATUS_OK;
    lib_test_assert(app_softpc_compat_sb_midi_dispose() == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_INVALID_STATE);
}

static void app_softpc_compat_test_verify_terminal_cancel(void)
{
    lib_u32 destroys = app_softpc_compat_test_destroys;
    app_softpc_compat_test_reset_status = LIB_STATUS_IO_ERROR;
    app_softpc_compat_test_exit_requested = app_softpc_compat_test_inject_cancel = LIB_TRUE;
    lib_test_assert(softpc_sb_midi_close() == LIB_STATUS_INVALID_STATE);
    lib_test_assert(app_softpc_compat_test_destroys == destroys);
    lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_INVALID_STATE);
    app_softpc_compat_test_exit_requested = LIB_FALSE;
    app_softpc_compat_test_inject_cancel = LIB_TRUE;
    lib_test_assert(softpc_sb_midi_close() == LIB_STATUS_IO_ERROR);
    lib_test_assert(app_softpc_compat_test_destroys == destroys + 1);
    app_softpc_compat_test_reset_status = LIB_STATUS_OK;
}

static void app_softpc_compat_test_verify_terminal_failures(void)
{
    lib_test_assert(app_softpc_compat_sb_midi_prepare() == LIB_STATUS_OK);
    app_softpc_compat_test_volume_status = LIB_STATUS_IO_ERROR; app_softpc_compat_test_reset_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_IO_ERROR);
    /* A terminal Lib failure must not prevent its explicit destruction path. */
    app_softpc_compat_test_volume_status = app_softpc_compat_test_reset_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_OK);
    app_softpc_compat_test_send_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(softpc_sb_midi_write(app_softpc_compat_test_note, 3) == LIB_STATUS_IO_ERROR);
    app_softpc_compat_test_send_status = LIB_STATUS_UNSUPPORTED;
    lib_test_assert(softpc_sb_midi_write(app_softpc_compat_test_note, 3) == LIB_STATUS_IO_ERROR);
    app_softpc_compat_test_send_status = LIB_STATUS_LIMIT_EXCEEDED; app_softpc_compat_test_wait_status = LIB_STATUS_IO_ERROR;
    {
        lib_u32 before_waits = app_softpc_compat_test_waits, before_longs = app_softpc_compat_test_longs;
        lib_test_assert(softpc_sb_midi_write(app_softpc_compat_test_sysex, 3) == LIB_STATUS_IO_ERROR);
        lib_test_assert(app_softpc_compat_test_waits == before_waits + 1 && app_softpc_compat_test_longs == before_longs + 1);
    }
    app_softpc_compat_test_wait_status = LIB_STATUS_OK; app_softpc_compat_test_send_status = LIB_STATUS_OK;
    app_softpc_compat_test_verify_terminal_cancel();
    lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_OK);
    /* Cancellation during teardown must not release the output or its guard.
     * Once the executor resumes, the same owner finishes cleanup. */
    app_softpc_compat_test_exit_requested = LIB_TRUE; app_softpc_compat_test_reset_status = LIB_STATUS_INVALID_STATE;
    {
        lib_u32 before_destroys = app_softpc_compat_test_destroys, before_cancels = app_softpc_compat_test_cancels;
        lib_test_assert(app_softpc_compat_sb_midi_dispose() == LIB_STATUS_INVALID_STATE);
        lib_test_assert(app_softpc_compat_test_destroys == before_destroys);
        lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_INVALID_STATE);
        lib_test_assert(app_softpc_compat_sb_midi_cancel() == LIB_STATUS_OK);
        lib_test_assert(app_softpc_compat_test_cancels == before_cancels + 1);
    }
    app_softpc_compat_test_exit_requested = LIB_FALSE; app_softpc_compat_test_reset_status = LIB_STATUS_OK;
    app_softpc_compat_test_cancel_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(app_softpc_compat_sb_midi_cancel() == LIB_STATUS_IO_ERROR);
    lib_test_assert(softpc_sb_midi_status() == LIB_STATUS_IO_ERROR);
    app_softpc_compat_test_cancel_status = LIB_STATUS_OK;
    lib_test_assert(app_softpc_compat_sb_midi_cancel() == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_midi_status() == LIB_STATUS_IO_ERROR);
    lib_test_assert(app_softpc_compat_sb_midi_dispose() == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_midi_status() == LIB_STATUS_OK);
    lib_test_assert(app_softpc_compat_sb_midi_dispose() == LIB_STATUS_OK);
}

int main(void)
{
    app_softpc_compat_test_verify_playback();
    app_softpc_compat_test_verify_terminal_failures();
    return 0;
}
