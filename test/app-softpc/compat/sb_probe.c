#include "sb_probe_interface.h"
#include "compat/sb_pcm_interface.h"
#include "compat/sb_midi_interface.h"
#include "lib/types/memory_interface.h"
#include <assert.h>

app_softpc_compat_test_sb_port app_softpc_compat_test_sb = {
    .pcm_epoch = 1, .output_active = LIB_TRUE
};

/* Intercept only the XP device outputs. Machine still acquires, cancels
 * and disposes the real Compat instances. */
void __wrap_softpc_sb_midi_report_oversize(void) { ++app_softpc_compat_test_sb.midi_oversize_reports; }
lib_status __wrap_softpc_sb_midi_open(lib_u16 gain)
{
    app_softpc_compat_test_sb.midi_gain = gain; assert(!app_softpc_compat_test_sb.midi_opened);
    if (app_softpc_compat_test_sb.midi_open_status == LIB_STATUS_OK) app_softpc_compat_test_sb.midi_opened = LIB_TRUE;
    return app_softpc_compat_test_sb.midi_open_status;
}
lib_status __wrap_softpc_sb_midi_close(void) { app_softpc_compat_test_sb.midi_opened = LIB_FALSE; return LIB_STATUS_OK; }
lib_status __wrap_softpc_sb_midi_reset(void) { ++app_softpc_compat_test_sb.midi_resets; return LIB_STATUS_OK; }
lib_status __wrap_softpc_sb_midi_status(void) { return app_softpc_compat_test_sb.midi_cancel_failure; }
lib_status __wrap_softpc_sb_midi_gain(lib_u16 gain)
{
    assert(app_softpc_compat_test_sb.midi_opened);
    ++app_softpc_compat_test_sb.midi_gain_calls;
    app_softpc_compat_test_sb.midi_gain = gain;
    return LIB_STATUS_OK;
}
lib_status __wrap_softpc_sb_midi_write(const lib_u8 *bytes, lib_u32 count)
{
    assert(app_softpc_compat_test_sb.midi_opened && count <= sizeof(app_softpc_compat_test_sb.midi_message));
    if (app_softpc_compat_test_sb.midi_write_status != LIB_STATUS_OK) return app_softpc_compat_test_sb.midi_write_status;
    lib_memory_copy(app_softpc_compat_test_sb.midi_message, bytes, count);
    app_softpc_compat_test_sb.midi_length = count; ++app_softpc_compat_test_sb.midi_writes;
    return LIB_STATUS_OK;
}
lib_status __wrap_softpc_sb_pcm_open(lib_u32 rate, lib_u16 gain)
{
    assert(app_softpc_compat_test_sb.output_rate == 0);
    ++app_softpc_compat_test_sb.open_calls;
    if (app_softpc_compat_test_sb.open_status != LIB_STATUS_OK) return app_softpc_compat_test_sb.open_status;
    app_softpc_compat_test_sb.output_rate = rate; app_softpc_compat_test_sb.output_gain = gain; app_softpc_compat_test_sb.output_active = LIB_TRUE;
    return LIB_STATUS_OK;
}
lib_status __wrap_softpc_sb_pcm_close(void)
{
    ++app_softpc_compat_test_sb.close_calls;
    if (app_softpc_compat_test_sb.close_status != LIB_STATUS_OK) return app_softpc_compat_test_sb.close_status;
    app_softpc_compat_test_sb.output_rate = 0;
    return LIB_STATUS_OK;
}
lib_status __wrap_softpc_sb_pcm_clear(void)
{
    if (app_softpc_compat_test_sb.output_rate == 0) return LIB_STATUS_INVALID_STATE;
    app_softpc_compat_test_sb.pcm_count = 0; app_softpc_compat_test_sb.pcm_prior = app_softpc_compat_test_sb.pcm_consumed = 0; ++app_softpc_compat_test_sb.pcm_epoch;
    return LIB_STATUS_OK;
}
lib_status __wrap_softpc_sb_pcm_set_active(lib_bool active, lib_u32 *pending)
{
    if (app_softpc_compat_test_sb.active_status != LIB_STATUS_OK) return app_softpc_compat_test_sb.active_status;
    if (!active && app_softpc_compat_test_sb.output_active) {
        lib_u64 left = app_softpc_compat_test_sb.pcm_prior + app_softpc_compat_test_sb.pcm_count - app_softpc_compat_test_sb.pcm_consumed;
        if (left < *pending) *pending = (lib_u32)left;
        __wrap_softpc_sb_pcm_clear();
    }
    app_softpc_compat_test_sb.output_active = active;
    return LIB_STATUS_OK;
}
lib_status __wrap_softpc_sb_pcm_set_gain(lib_u16 gain)
{
    assert(app_softpc_compat_test_sb.output_rate != 0);
    ++app_softpc_compat_test_sb.gain_calls;
    if (app_softpc_compat_test_sb.gain_status != LIB_STATUS_OK) return app_softpc_compat_test_sb.gain_status;
    app_softpc_compat_test_sb.output_gain = gain;
    return LIB_STATUS_OK;
}
lib_status __wrap_softpc_sb_pcm_progress(lib_audio_pcm_progress *progress)
{
    progress->epoch = app_softpc_compat_test_sb.pcm_epoch;
    progress->accepted_frames = progress->submitted_frames = app_softpc_compat_test_sb.pcm_prior + app_softpc_compat_test_sb.pcm_count;
    progress->consumed_frames = app_softpc_compat_test_sb.pcm_consumed;
    return app_softpc_compat_test_sb.progress_status;
}
lib_status __wrap_softpc_sb_pcm_write(const lib_u8 *samples, lib_u32 count, lib_u32 *accepted)
{
    assert(count != 0 && count <= LIB_AUDIO_PCM_STREAM_MAX_FRAMES_PER_SUBMISSION);
    *accepted = 0;
    if (app_softpc_compat_test_sb.pcm_status != LIB_STATUS_OK) return app_softpc_compat_test_sb.pcm_status;
    if (app_softpc_compat_test_sb.pcm_budget == 0) return LIB_STATUS_LIMIT_EXCEEDED;
    *accepted = count < app_softpc_compat_test_sb.pcm_budget ? count : app_softpc_compat_test_sb.pcm_budget;
    assert(app_softpc_compat_test_sb.pcm_count + *accepted <= sizeof(app_softpc_compat_test_sb.pcm_bytes));
    lib_memory_copy(app_softpc_compat_test_sb.pcm_bytes + app_softpc_compat_test_sb.pcm_count, samples, *accepted);
    app_softpc_compat_test_sb.pcm_count += *accepted;
    app_softpc_compat_test_sb.pcm_budget -= *accepted;
    return LIB_STATUS_OK;
}
