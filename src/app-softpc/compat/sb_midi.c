#include "sb_midi_interface.h"
#include "ccpu/lifecycle_interface.h"
#include "lib/base/sync_interface.h"
#include "lib/types/file_interface.h"

void softpc_sb_midi_report_oversize(void)
{
    lib_c_fprintf(lib_c_stderr, "SoftPC MIDI: discarded SysEx larger than %u bytes\n",
        (unsigned)LIB_AUDIO_MIDI_SYSEX_MAX_BYTES);
}

/* The guard protects publication/destruction against cancellation only.
 * Host waits run outside it. Guest state remains with nt_sbmid.c. */
static lib_base_sync_mutex *app_softpc_compat_sb_midi_guard;
static lib_audio_midi_output *app_softpc_compat_sb_midi_output;
static lib_status app_softpc_compat_sb_midi_cancel_failure;
static struct {
    lib_u16 left, right, last_gain;
    lib_bool saved, changed;
} app_softpc_compat_volume;

lib_status app_softpc_compat_sb_midi_prepare(void)
{
    if (app_softpc_compat_sb_midi_guard != LIB_NULL) return LIB_STATUS_OK;
    return lib_base_sync_mutex_create(&app_softpc_compat_sb_midi_guard);
}

/* The last successful gain identifies our setting. A newer external
 * setting becomes the baseline and must survive close. */
static lib_status app_softpc_compat_observe_volume(void)
{
    lib_u16 left, right;
    lib_status status = lib_audio_midi_output_get_volume(app_softpc_compat_sb_midi_output,
        &left, &right);
    if (status == LIB_STATUS_OK && (!app_softpc_compat_volume.changed ||
        left != app_softpc_compat_volume.last_gain || right != app_softpc_compat_volume.last_gain)) {
        app_softpc_compat_volume.left = left;
        app_softpc_compat_volume.right = right;
        app_softpc_compat_volume.saved = LIB_TRUE;
        app_softpc_compat_volume.changed = LIB_FALSE;
    }
    return status;
}

lib_status softpc_sb_midi_gain(lib_u16 gain)
{
    lib_status status;
    if (app_softpc_compat_sb_midi_output == LIB_NULL) return LIB_STATUS_INVALID_STATE;
    if (app_softpc_compat_volume.changed) {
        status = app_softpc_compat_observe_volume();
        if (status != LIB_STATUS_OK && status != LIB_STATUS_UNSUPPORTED) return status;
    }
    status = lib_audio_midi_output_set_volume(app_softpc_compat_sb_midi_output, gain, gain);
    if (status == LIB_STATUS_OK) {
        app_softpc_compat_volume.last_gain = gain;
        app_softpc_compat_volume.changed = app_softpc_compat_volume.saved;
    }
    return status;
}

lib_status softpc_sb_midi_open(lib_u16 gain)
{
    lib_audio_midi_output *output = LIB_NULL;
    lib_status status;
    if (app_softpc_compat_sb_midi_guard == LIB_NULL || app_softpc_compat_sb_midi_output != LIB_NULL)
        return LIB_STATUS_INVALID_STATE;
    status = lib_audio_midi_output_create(&output);
    if (status != LIB_STATUS_OK) return status;
    lib_base_sync_mutex_lock(app_softpc_compat_sb_midi_guard);
    app_softpc_compat_sb_midi_output = output;
    app_softpc_compat_sb_midi_cancel_failure = LIB_STATUS_OK;
    lib_base_sync_mutex_unlock(app_softpc_compat_sb_midi_guard);
    app_softpc_compat_volume.saved = app_softpc_compat_volume.changed = LIB_FALSE;
    status = app_softpc_compat_observe_volume();
    if (status == LIB_STATUS_OK || status == LIB_STATUS_UNSUPPORTED)
        status = softpc_sb_midi_gain(gain);
    if (status == LIB_STATUS_UNSUPPORTED) return LIB_STATUS_OK;
    if (status != LIB_STATUS_OK) {
        lib_status cleanup = softpc_sb_midi_close();
        if (cleanup != LIB_STATUS_OK) return cleanup;
    }
    return status;
}

lib_status app_softpc_compat_sb_midi_cancel(void)
{
    lib_status status = LIB_STATUS_OK;
    /* The owner must quiesce cancellation before disposing the guard. */
    if (app_softpc_compat_sb_midi_guard == LIB_NULL) return LIB_STATUS_OK;
    lib_base_sync_mutex_lock(app_softpc_compat_sb_midi_guard);
    if (app_softpc_compat_sb_midi_output != LIB_NULL)
        status = lib_audio_midi_output_cancel_wait(app_softpc_compat_sb_midi_output);
    if (status != LIB_STATUS_OK && app_softpc_compat_sb_midi_cancel_failure == LIB_STATUS_OK)
        app_softpc_compat_sb_midi_cancel_failure = status;
    lib_base_sync_mutex_unlock(app_softpc_compat_sb_midi_guard);
    return status;
}

lib_status softpc_sb_midi_status(void)
{
    lib_status status;
    if (app_softpc_compat_sb_midi_guard == LIB_NULL) return LIB_STATUS_OK;
    lib_base_sync_mutex_lock(app_softpc_compat_sb_midi_guard);
    status = app_softpc_compat_sb_midi_cancel_failure;
    lib_base_sync_mutex_unlock(app_softpc_compat_sb_midi_guard);
    return status;
}

lib_status softpc_sb_midi_write(const lib_u8 *bytes, lib_u32 count)
{
    if (bytes == LIB_NULL || count == 0u) return LIB_STATUS_INVALID_ARGUMENT;
    if (app_softpc_compat_sb_midi_output == LIB_NULL) return LIB_STATUS_INVALID_STATE;
    for (;;) {
        lib_status status;
        if (softpc_ccpu_lifecycle_exit_requested()) return LIB_STATUS_INVALID_STATE;
        if (bytes[0] == 0xf0) {
            status = lib_audio_midi_output_send_sysex(app_softpc_compat_sb_midi_output, bytes, count);
            if (status == LIB_STATUS_LIMIT_EXCEEDED) {
                status = lib_audio_midi_output_wait_writable(app_softpc_compat_sb_midi_output);
                if (status == LIB_STATUS_OK) continue;
            }
        } else {
            status = lib_audio_midi_output_send_short(app_softpc_compat_sb_midi_output, bytes, count);
        }
        /* An auto-reset cancellation signal may survive the previous run.
         * The existing CCPU exit request, not another flag, is authoritative. */
        if (status == LIB_STATUS_INVALID_STATE && !softpc_ccpu_lifecycle_exit_requested())
            continue;
        /* Capability admission already succeeded. Rejection of a valid
         * complete message is a host failure, not an oversized guest SysEx. */
        if (status == LIB_STATUS_UNSUPPORTED) return LIB_STATUS_IO_ERROR;
        return status;
    }
}

static lib_status app_softpc_compat_reset(lib_status (*reset)(lib_audio_midi_output *))
{
    lib_status status;
    if (app_softpc_compat_sb_midi_output == LIB_NULL) return LIB_STATUS_OK;
    do {
        status = reset(app_softpc_compat_sb_midi_output);
    } while (status == LIB_STATUS_INVALID_STATE && !softpc_ccpu_lifecycle_exit_requested());
    return status;
}

lib_status softpc_sb_midi_reset(void)
{ return app_softpc_compat_reset(lib_audio_midi_output_reset); }

lib_status softpc_sb_midi_close(void)
{
    lib_status status, reset_status, volume_status = LIB_STATUS_OK;
    if (app_softpc_compat_sb_midi_output == LIB_NULL) return LIB_STATUS_OK;
    /* Even a terminal output must drain outside the cancellation guard. */
    reset_status = softpc_sb_midi_reset();
    if (reset_status == LIB_STATUS_INVALID_STATE) return reset_status;
    if (reset_status != LIB_STATUS_OK) {
        status = app_softpc_compat_reset(lib_audio_midi_output_prepare_destroy);
        if (status != LIB_STATUS_OK) return status;
    } else if (app_softpc_compat_volume.changed) {
        volume_status = app_softpc_compat_observe_volume();
        if (volume_status == LIB_STATUS_OK && app_softpc_compat_volume.changed)
            volume_status = lib_audio_midi_output_set_volume(app_softpc_compat_sb_midi_output,
                app_softpc_compat_volume.left, app_softpc_compat_volume.right);
        if (volume_status == LIB_STATUS_UNSUPPORTED) volume_status = LIB_STATUS_OK;
    }
    lib_base_sync_mutex_lock(app_softpc_compat_sb_midi_guard);
    status = lib_audio_midi_output_destroy_prepared(&app_softpc_compat_sb_midi_output);
    lib_base_sync_mutex_unlock(app_softpc_compat_sb_midi_guard);
    if (status != LIB_STATUS_OK) return status;
    return reset_status != LIB_STATUS_OK ? reset_status : volume_status;
}

lib_status app_softpc_compat_sb_midi_dispose(void)
{
    lib_status status = softpc_sb_midi_close();
    if (status != LIB_STATUS_OK) return status;
    lib_base_sync_mutex_destroy(app_softpc_compat_sb_midi_guard);
    app_softpc_compat_sb_midi_guard = LIB_NULL;
    app_softpc_compat_sb_midi_cancel_failure = LIB_STATUS_OK;
    return LIB_STATUS_OK;
}
