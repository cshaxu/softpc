#include "lib/types/test_interface.h"
#include "lib/base/sync_interface.h"
#include "compat/sb_midi_interface.h"

struct lib_base_sync_mutex { lib_bool held; };
struct lib_audio_midi_output { lib_u32 token; };
static lib_base_sync_mutex dll_softpc_compat_test_guard;
static lib_audio_midi_output dll_softpc_compat_test_output;
static lib_status dll_softpc_compat_test_create_status, dll_softpc_compat_test_volume_status, dll_softpc_compat_test_reset_status, dll_softpc_compat_test_destroy_status;
static lib_status dll_softpc_compat_test_send_status, dll_softpc_compat_test_wait_status, dll_softpc_compat_test_cancel_status;
static lib_u16 dll_softpc_compat_test_current_left = 12000, dll_softpc_compat_test_current_right = 23000;
static lib_u32 dll_softpc_compat_test_creates, dll_softpc_compat_test_destroys, dll_softpc_compat_test_resets, dll_softpc_compat_test_shorts, dll_softpc_compat_test_longs, dll_softpc_compat_test_waits, dll_softpc_compat_test_cancels, dll_softpc_compat_test_sets;
static lib_bool dll_softpc_compat_test_exit_requested, dll_softpc_compat_test_inject_cancel, dll_softpc_compat_test_stale_cancel;

int softpc_ccpu_lifecycle_exit_requested(void) { return dll_softpc_compat_test_exit_requested; }
lib_status lib_base_sync_mutex_create(lib_base_sync_mutex **value)
{ *value = &dll_softpc_compat_test_guard; return LIB_STATUS_OK; }
void lib_base_sync_mutex_destroy(lib_base_sync_mutex *value)
{ lib_test_assert(!value || (value == &dll_softpc_compat_test_guard && !dll_softpc_compat_test_guard.held)); }
void lib_base_sync_mutex_lock(lib_base_sync_mutex *value)
{ lib_test_assert(value == &dll_softpc_compat_test_guard && !dll_softpc_compat_test_guard.held); dll_softpc_compat_test_guard.held = LIB_TRUE; }
void lib_base_sync_mutex_unlock(lib_base_sync_mutex *value)
{ lib_test_assert(value == &dll_softpc_compat_test_guard && dll_softpc_compat_test_guard.held); dll_softpc_compat_test_guard.held = LIB_FALSE; }
lib_status lib_audio_midi_output_create(lib_audio_midi_output **value)
{ ++dll_softpc_compat_test_creates; *value = dll_softpc_compat_test_create_status == LIB_STATUS_OK ? &dll_softpc_compat_test_output : LIB_NULL; return dll_softpc_compat_test_create_status; }
lib_status lib_audio_midi_output_get_volume(lib_audio_midi_output *value,
    lib_u16 *left, lib_u16 *right)
{ lib_test_assert(value == &dll_softpc_compat_test_output); *left = dll_softpc_compat_test_current_left; *right = dll_softpc_compat_test_current_right; return dll_softpc_compat_test_volume_status; }
lib_status lib_audio_midi_output_set_volume(lib_audio_midi_output *value,
    lib_u16 left, lib_u16 right)
{
    lib_test_assert(value == &dll_softpc_compat_test_output); ++dll_softpc_compat_test_sets;
    if (dll_softpc_compat_test_volume_status == LIB_STATUS_OK) { dll_softpc_compat_test_current_left = left; dll_softpc_compat_test_current_right = right; }
    return dll_softpc_compat_test_volume_status;
}
lib_status lib_audio_midi_output_cancel_wait(lib_audio_midi_output *value)
{ lib_test_assert(value == &dll_softpc_compat_test_output && dll_softpc_compat_test_guard.held); ++dll_softpc_compat_test_cancels; return dll_softpc_compat_test_cancel_status; }
static lib_status dll_softpc_compat_test_after_cancel(lib_status status)
{
    if (!dll_softpc_compat_test_stale_cancel) return status;
    dll_softpc_compat_test_stale_cancel = LIB_FALSE;
    return LIB_STATUS_INVALID_STATE;
}

lib_status lib_audio_midi_output_reset(lib_audio_midi_output *value)
{
    lib_test_assert(value == &dll_softpc_compat_test_output && !dll_softpc_compat_test_guard.held); ++dll_softpc_compat_test_resets;
    return dll_softpc_compat_test_after_cancel(dll_softpc_compat_test_reset_status);
}
lib_status lib_audio_midi_output_prepare_destroy(lib_audio_midi_output *value)
{
    lib_test_assert(value == &dll_softpc_compat_test_output && !dll_softpc_compat_test_guard.held);
    if (dll_softpc_compat_test_inject_cancel) {
        dll_softpc_compat_test_inject_cancel = LIB_FALSE;
        lib_test_assert(dll_softpc_compat_sb_midi_cancel() == LIB_STATUS_OK);
        return LIB_STATUS_INVALID_STATE;
    }
    return LIB_STATUS_OK;
}
lib_status lib_audio_midi_output_destroy_prepared(lib_audio_midi_output **value)
{
    lib_test_assert(*value == &dll_softpc_compat_test_output && dll_softpc_compat_test_guard.held); ++dll_softpc_compat_test_destroys;
    if (dll_softpc_compat_test_destroy_status == LIB_STATUS_OK) *value = LIB_NULL;
    return dll_softpc_compat_test_destroy_status;
}
lib_status lib_audio_midi_output_send_short(lib_audio_midi_output *value,
    const lib_u8 *bytes, lib_u32 count)
{
    lib_test_assert(value == &dll_softpc_compat_test_output && !dll_softpc_compat_test_guard.held && count == 3 && bytes[0] == 0x90);
    ++dll_softpc_compat_test_shorts;
    return dll_softpc_compat_test_after_cancel(dll_softpc_compat_test_send_status);
}
lib_status lib_audio_midi_output_send_sysex(lib_audio_midi_output *value,
    const lib_u8 *bytes, lib_u32 count)
{
    lib_test_assert(value == &dll_softpc_compat_test_output && !dll_softpc_compat_test_guard.held && count == 3 && bytes[0] == 0xf0);
    ++dll_softpc_compat_test_longs; return dll_softpc_compat_test_send_status;
}
lib_status lib_audio_midi_output_wait_writable(lib_audio_midi_output *value)
{
    lib_test_assert(value == &dll_softpc_compat_test_output && !dll_softpc_compat_test_guard.held); ++dll_softpc_compat_test_waits;
    if (dll_softpc_compat_test_inject_cancel) {
        dll_softpc_compat_test_exit_requested = LIB_TRUE;
        lib_test_assert(dll_softpc_compat_sb_midi_cancel() == LIB_STATUS_OK);
        return LIB_STATUS_INVALID_STATE;
    }
    dll_softpc_compat_test_send_status = LIB_STATUS_OK;
    return dll_softpc_compat_test_wait_status;
}

static void dll_softpc_compat_test_verify_external_volume(lib_u16 left, lib_u16 right, lib_bool change_gain)
{
    lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_OK);
    dll_softpc_compat_test_current_left = left;
    dll_softpc_compat_test_current_right = right;
    if (change_gain) lib_test_assert(softpc_sb_midi_gain(16000) == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_midi_close() == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_test_current_left == left && dll_softpc_compat_test_current_right == right);
}

static const lib_u8 dll_softpc_compat_test_note[] = {0x90, 60, 127}, dll_softpc_compat_test_sysex[] = {0xf0, 1, 0xf7};

static void dll_softpc_compat_test_verify_playback(void)
{
    lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(dll_softpc_compat_sb_midi_prepare() == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_sb_midi_prepare() == LIB_STATUS_OK);
    dll_softpc_compat_test_create_status = LIB_STATUS_UNSUPPORTED;
    lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_UNSUPPORTED);
    lib_test_assert(dll_softpc_compat_test_creates == 1);
    dll_softpc_compat_test_create_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_test_sets == 1);
    lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(dll_softpc_compat_test_creates == 2);
    lib_test_assert(softpc_sb_midi_write(dll_softpc_compat_test_note, 3) == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_test_shorts == 1);
    dll_softpc_compat_test_stale_cancel = LIB_TRUE;
    lib_test_assert(softpc_sb_midi_write(dll_softpc_compat_test_note, 3) == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_test_shorts == 3);
    dll_softpc_compat_test_send_status = LIB_STATUS_LIMIT_EXCEEDED;
    lib_test_assert(softpc_sb_midi_write(dll_softpc_compat_test_sysex, 3) == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_test_longs == 2 && dll_softpc_compat_test_waits == 1);
    dll_softpc_compat_test_send_status = LIB_STATUS_LIMIT_EXCEEDED; dll_softpc_compat_test_inject_cancel = LIB_TRUE;
    lib_test_assert(softpc_sb_midi_write(dll_softpc_compat_test_sysex, 3) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(dll_softpc_compat_test_cancels == 1 && dll_softpc_compat_test_longs == 3 && dll_softpc_compat_test_waits == 2);
    lib_test_assert(softpc_sb_midi_write(dll_softpc_compat_test_note, 3) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(dll_softpc_compat_test_shorts == 3);
    dll_softpc_compat_test_exit_requested = dll_softpc_compat_test_inject_cancel = LIB_FALSE; dll_softpc_compat_test_send_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_midi_write(dll_softpc_compat_test_sysex, 3) == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_test_longs == 4);
    dll_softpc_compat_test_stale_cancel = LIB_TRUE;
    lib_test_assert(softpc_sb_midi_reset() == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_test_resets == 2);
    lib_test_assert(softpc_sb_midi_gain(40000) == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_midi_close() == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_test_destroys == 1);
    lib_test_assert(dll_softpc_compat_test_current_left == 12000 && dll_softpc_compat_test_current_right == 23000);
    lib_test_assert(dll_softpc_compat_sb_midi_cancel() == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_test_cancels == 1);

    dll_softpc_compat_test_verify_external_volume(111, 222, LIB_FALSE);
    dll_softpc_compat_test_verify_external_volume(333, 444, LIB_TRUE);
    dll_softpc_compat_test_volume_status = LIB_STATUS_UNSUPPORTED;
    lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_midi_write(dll_softpc_compat_test_note, 3) == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_midi_gain(16000) == LIB_STATUS_UNSUPPORTED);
    dll_softpc_compat_test_destroy_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(dll_softpc_compat_sb_midi_dispose() == LIB_STATUS_IO_ERROR);
    lib_test_assert(dll_softpc_compat_sb_midi_cancel() == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_test_cancels == 2);
    dll_softpc_compat_test_destroy_status = LIB_STATUS_OK;
    lib_test_assert(dll_softpc_compat_sb_midi_dispose() == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_INVALID_STATE);
}

static void dll_softpc_compat_test_verify_terminal_cancel(void)
{
    lib_u32 destroys = dll_softpc_compat_test_destroys;
    dll_softpc_compat_test_reset_status = LIB_STATUS_IO_ERROR;
    dll_softpc_compat_test_exit_requested = dll_softpc_compat_test_inject_cancel = LIB_TRUE;
    lib_test_assert(softpc_sb_midi_close() == LIB_STATUS_INVALID_STATE);
    lib_test_assert(dll_softpc_compat_test_destroys == destroys);
    lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_INVALID_STATE);
    dll_softpc_compat_test_exit_requested = LIB_FALSE;
    dll_softpc_compat_test_inject_cancel = LIB_TRUE;
    lib_test_assert(softpc_sb_midi_close() == LIB_STATUS_IO_ERROR);
    lib_test_assert(dll_softpc_compat_test_destroys == destroys + 1);
    dll_softpc_compat_test_reset_status = LIB_STATUS_OK;
}

static void dll_softpc_compat_test_verify_terminal_failures(void)
{
    lib_test_assert(dll_softpc_compat_sb_midi_prepare() == LIB_STATUS_OK);
    dll_softpc_compat_test_volume_status = LIB_STATUS_IO_ERROR; dll_softpc_compat_test_reset_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_IO_ERROR);
    /* A terminal Lib failure must not prevent its explicit destruction path. */
    dll_softpc_compat_test_volume_status = dll_softpc_compat_test_reset_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_OK);
    dll_softpc_compat_test_send_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(softpc_sb_midi_write(dll_softpc_compat_test_note, 3) == LIB_STATUS_IO_ERROR);
    dll_softpc_compat_test_send_status = LIB_STATUS_UNSUPPORTED;
    lib_test_assert(softpc_sb_midi_write(dll_softpc_compat_test_note, 3) == LIB_STATUS_IO_ERROR);
    dll_softpc_compat_test_send_status = LIB_STATUS_LIMIT_EXCEEDED; dll_softpc_compat_test_wait_status = LIB_STATUS_IO_ERROR;
    {
        lib_u32 before_waits = dll_softpc_compat_test_waits, before_longs = dll_softpc_compat_test_longs;
        lib_test_assert(softpc_sb_midi_write(dll_softpc_compat_test_sysex, 3) == LIB_STATUS_IO_ERROR);
        lib_test_assert(dll_softpc_compat_test_waits == before_waits + 1 && dll_softpc_compat_test_longs == before_longs + 1);
    }
    dll_softpc_compat_test_wait_status = LIB_STATUS_OK; dll_softpc_compat_test_send_status = LIB_STATUS_OK;
    dll_softpc_compat_test_verify_terminal_cancel();
    lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_OK);
    /* Cancellation during teardown must not release the output or its guard.
     * Once the executor resumes, the same owner finishes cleanup. */
    dll_softpc_compat_test_exit_requested = LIB_TRUE; dll_softpc_compat_test_reset_status = LIB_STATUS_INVALID_STATE;
    {
        lib_u32 before_destroys = dll_softpc_compat_test_destroys, before_cancels = dll_softpc_compat_test_cancels;
        lib_test_assert(dll_softpc_compat_sb_midi_dispose() == LIB_STATUS_INVALID_STATE);
        lib_test_assert(dll_softpc_compat_test_destroys == before_destroys);
        lib_test_assert(softpc_sb_midi_open(32000) == LIB_STATUS_INVALID_STATE);
        lib_test_assert(dll_softpc_compat_sb_midi_cancel() == LIB_STATUS_OK);
        lib_test_assert(dll_softpc_compat_test_cancels == before_cancels + 1);
    }
    dll_softpc_compat_test_exit_requested = LIB_FALSE; dll_softpc_compat_test_reset_status = LIB_STATUS_OK;
    dll_softpc_compat_test_cancel_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(dll_softpc_compat_sb_midi_cancel() == LIB_STATUS_IO_ERROR);
    lib_test_assert(softpc_sb_midi_status() == LIB_STATUS_IO_ERROR);
    dll_softpc_compat_test_cancel_status = LIB_STATUS_OK;
    lib_test_assert(dll_softpc_compat_sb_midi_cancel() == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_midi_status() == LIB_STATUS_IO_ERROR);
    lib_test_assert(dll_softpc_compat_sb_midi_dispose() == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_midi_status() == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_sb_midi_dispose() == LIB_STATUS_OK);
}

int main(void)
{
    dll_softpc_compat_test_verify_playback();
    dll_softpc_compat_test_verify_terminal_failures();
    return 0;
}
