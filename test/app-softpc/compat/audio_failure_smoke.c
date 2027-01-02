#include "mirror_types_interface.h"
#include "../../lib/base/sync_probe_interface.h"
#include <assert.h>
#include "compat/audio.c"

#include "xt.h"
#include "config.h"

SHORT host_runtime_inquire(int what)
{
    assert(what == C_SOUND_ON);
    return TRUE;
}

static void app_softpc_compat_test_check_released(void)
{
    assert(!app_softpc_compat_speaker.task && !app_softpc_compat_speaker.stream &&
        !app_softpc_compat_speaker.lock && !app_softpc_compat_speaker.wake);
}

static void app_softpc_compat_test_check_startup(void)
{
    lib_base_test_sync.fail_mutex_at = 1u;
    lib_base_test_sync.mutex_failure = LIB_STATUS_NO_MEMORY;
    assert(app_softpc_compat_platform_audio_start() == LIB_STATUS_NO_MEMORY);
    app_softpc_compat_test_check_released();
    lib_base_test_sync.event_failure = LIB_STATUS_IO_ERROR;
    assert(app_softpc_compat_platform_audio_start() == LIB_STATUS_IO_ERROR);
    app_softpc_compat_test_check_released();
    lib_base_test_sync.event_failure = LIB_STATUS_OK;
    lib_base_test_sync.start_failure = LIB_STATUS_IO_ERROR;
    assert(app_softpc_compat_platform_audio_start() == LIB_STATUS_IO_ERROR);
    app_softpc_compat_test_check_released();
    lib_base_test_sync.start_failure = LIB_STATUS_OK;
}

static void app_softpc_compat_test_play(lib_u32 frames)
{
    lib_audio_pcm_progress before, after;
    lib_u32 phase = 0;
    assert(lib_audio_pcm_stream_progress(app_softpc_compat_speaker.stream, &before) == LIB_STATUS_OK);
    assert(app_softpc_compat_speaker_play(&phase) == LIB_STATUS_OK);
    assert(lib_audio_pcm_stream_progress(app_softpc_compat_speaker.stream, &after) == LIB_STATUS_OK);
    assert(before.epoch == after.epoch && after.submitted_frames == before.accepted_frames + frames);
    assert(!app_softpc_compat_speaker.request.frequency && !app_softpc_compat_speaker.onset.frequency);
}

static void app_softpc_compat_test_end_tone(void)
{
    lib_base_test_sync.before_lock = NULL;
    softpc_standalone_audio_set_tone(0u, 0u);
}

static void app_softpc_compat_test_stop_after_block(void)
{
    lib_base_test_sync.before_lock = app_softpc_compat_test_end_tone;
}

static lib_status app_softpc_compat_test_fault(void *context)
{
    (void)context;
    return LIB_STATUS_IO_ERROR;
}

static lib_bool app_softpc_compat_test_reject_wait(void) { return LIB_TRUE; }

static void app_softpc_compat_test_worker_fault(lib_bool wait)
{
    softpc_standalone_audio_set_tone(440u, INFINITE);
    if (wait) lib_base_test_sync.fail_wait = app_softpc_compat_test_reject_wait;
    else lib_base_test_sync.reject_reset = app_softpc_compat_speaker.wake;
    app_softpc_compat_speaker_worker(NULL, NULL);
    assert(!app_softpc_compat_speaker.request.frequency && !app_softpc_compat_speaker.onset.frequency);
    lib_base_test_sync.fail_wait = NULL;
    lib_base_test_sync.reject_reset = NULL;
}

static void app_softpc_compat_test_check_tones(void)
{
    lib_u32 phase = 1u, accepted;
    /* Drive the producer synchronously. PCM still runs its own worker. */
    lib_base_test_sync.manual = LIB_TRUE;
    assert(app_softpc_compat_platform_audio_start() == LIB_STATUS_OK);
    softpc_standalone_audio_set_tone(100u, 1u);
    assert(lib_base_sync_event_wait(app_softpc_compat_speaker.wake, 0u) == LIB_BASE_SYNC_WAIT_SIGNALED);
    app_softpc_compat_test_play(48u);
    softpc_standalone_audio_set_tone(220u, INFINITE);
    softpc_standalone_audio_set_tone(0u, 0u);
    softpc_standalone_audio_set_tone(440u, INFINITE);
    assert(app_softpc_compat_speaker.onset.frequency == 440u);
    softpc_standalone_audio_set_tone(0u, 0u);
    app_softpc_compat_test_play(512u);
    softpc_standalone_audio_set_tone(440u, INFINITE);
    lib_base_test_sync.before_lock = app_softpc_compat_test_stop_after_block;
    app_softpc_compat_test_play(512u);
    softpc_standalone_audio_set_tone(220u, 1u);
    softpc_standalone_audio_set_tone(440u, INFINITE);
    lib_base_test_sync.before_lock = app_softpc_compat_test_stop_after_block;
    app_softpc_compat_test_play(48u);
    host_timer2_waveform(0, 1360u, 1360u, 0, 1);
    host_enable_timer2_sound();
    host_disable_timer2_sound();
    app_softpc_compat_test_play(512u);
    softpc_standalone_audio_set_tone(440u, INFINITE);
    app_softpc_compat_platform_audio_reset();
    app_softpc_compat_test_play(0u);
    app_softpc_compat_test_worker_fault(LIB_TRUE);
    app_softpc_compat_test_worker_fault(LIB_FALSE);
    assert(lib_audio_pcm_stream_set_notify(app_softpc_compat_speaker.stream, app_softpc_compat_test_fault, NULL) == LIB_STATUS_IO_ERROR);
    assert(app_softpc_compat_speaker_submit(app_softpc_compat_speaker.stream, 440u, 512u, &phase, &accepted) == LIB_STATUS_IO_ERROR);
    assert(phase == 1u);
    assert(app_softpc_compat_speaker_play(&phase) == LIB_STATUS_IO_ERROR);
    assert(app_softpc_compat_platform_audio_shutdown() == LIB_STATUS_OK);
    lib_base_test_sync.manual = LIB_FALSE;
}

int main(void)
{
    app_softpc_compat_test_check_startup();
    app_softpc_compat_test_check_tones();
    assert(app_softpc_compat_platform_audio_start() == LIB_STATUS_OK);
    lib_base_test_sync.require_cancel = LIB_TRUE;
    lib_base_test_sync.fail_cancel = LIB_TRUE;
    assert(app_softpc_compat_platform_audio_shutdown() == LIB_STATUS_IO_ERROR && !lib_base_test_sync.reaps);
    lib_base_test_sync.fail_cancel = LIB_FALSE;
    lib_base_test_sync.fail_join = LIB_TRUE;
    assert(app_softpc_compat_platform_audio_shutdown() == LIB_STATUS_IO_ERROR);
    assert(app_softpc_compat_speaker.task && app_softpc_compat_speaker.stream &&
        app_softpc_compat_speaker.lock && app_softpc_compat_speaker.wake);
    lib_base_test_sync.fail_join = LIB_FALSE;
    assert(app_softpc_compat_platform_audio_shutdown() == LIB_STATUS_OK && lib_base_test_sync.reaps == 2u);
    app_softpc_compat_test_check_released();
    return 0;
}
