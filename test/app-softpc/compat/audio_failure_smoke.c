#include "mirror_types_interface.h"

#include <assert.h>

#include "lib/types/text_interface.h"
#include "lib/base/sync_interface.h"
#include "lib/audio/pcm/stream_interface.h"
#include "lib/types/file_interface.h"

static unsigned app_softpc_compat_test_reports;
static lib_status app_softpc_compat_test_reported;
static lib_bool app_softpc_compat_test_cancelled;
static enum { APP_SOFTPC_COMPAT_TEST_NO_FAULT, APP_SOFTPC_COMPAT_TEST_FLUSH_ERROR, APP_SOFTPC_COMPAT_TEST_WAIT_ERROR, APP_SOFTPC_COMPAT_TEST_RESET_ERROR, APP_SOFTPC_COMPAT_TEST_INVALID_WRITABLE } app_softpc_compat_test_fault;
enum app_softpc_compat_test_enqueue_scenario {
    APP_SOFTPC_COMPAT_TEST_NORMAL, APP_SOFTPC_COMPAT_TEST_QUERY_ERROR, APP_SOFTPC_COMPAT_TEST_ENQUEUE_ERROR, APP_SOFTPC_COMPAT_TEST_PARTIAL_ERROR, APP_SOFTPC_COMPAT_TEST_STOP_ON_ENQUEUE, APP_SOFTPC_COMPAT_TEST_STOP_ON_WAIT, APP_SOFTPC_COMPAT_TEST_FINITE_ONSET
};
static enum app_softpc_compat_test_enqueue_scenario app_softpc_compat_test_scenario;

static int app_softpc_compat_test_fake_report(lib_c_file *file, const char *format, ...)
{
    lib_c_va_list arguments;
    assert(file == lib_c_stderr);
    assert(lib_text_compare(format, "SoftPC audio output failed: %d\n") == 0);
    lib_c_va_start(arguments, format);
    app_softpc_compat_test_reported = (lib_status)va_arg(arguments, int);
    lib_c_va_end(arguments);
    ++app_softpc_compat_test_reports;
    return 0;
}

static lib_bool app_softpc_compat_test_fake_task_cancelled(const lib_base_sync_task *task)
{ (void)task; return app_softpc_compat_test_cancelled; }

static lib_status app_softpc_compat_test_fake_request_cancel(lib_base_sync_task *task)
{
    assert(task != NULL && !app_softpc_compat_test_cancelled);
    app_softpc_compat_test_cancelled = LIB_TRUE;
    return LIB_STATUS_OK;
}

static unsigned app_softpc_compat_test_clears;
static unsigned app_softpc_compat_test_flushes;
static unsigned app_softpc_compat_test_enqueues;
static unsigned app_softpc_compat_test_waits;
static unsigned app_softpc_compat_test_writable_waits;
static unsigned app_softpc_compat_test_initialization_step;
static unsigned app_softpc_compat_test_event_create_count;
static unsigned app_softpc_compat_test_stream_create_step;
static unsigned app_softpc_compat_test_task_create_step;
static unsigned app_softpc_compat_test_signals;
static unsigned app_softpc_compat_test_cancel_waits;
static unsigned app_softpc_compat_test_task_reaps;
static unsigned app_softpc_compat_test_stream_destroys;
static lib_status app_softpc_compat_test_reap_status;
static lib_u32 app_softpc_compat_test_last_frame_count;
static lib_i16 app_softpc_compat_test_first_sample[2];
static char app_softpc_compat_test_event_storage;
static char app_softpc_compat_test_task_storage;
static lib_base_sync_event *app_softpc_compat_test_created_event;
static void app_softpc_compat_test_request_stop(void);

static lib_status app_softpc_compat_test_fake_stream_create(const lib_audio_pcm_stream_options *options,
    lib_audio_pcm_stream **stream)
{
    assert(options->sample_rate == 48000u && options->channel_count == 1u);
    assert(stream != NULL && *stream == NULL);
    app_softpc_compat_test_stream_create_step = ++app_softpc_compat_test_initialization_step;
    *stream = (lib_audio_pcm_stream *)1;
    return LIB_STATUS_OK;
}

static lib_status app_softpc_compat_test_fake_event_create(lib_base_sync_event_mode mode,
    lib_base_sync_event **event)
{
    assert(mode == LIB_BASE_SYNC_EVENT_MANUAL_RESET);
    assert(event != NULL);
    assert(app_softpc_compat_test_event_create_count < 1u);
    *event = (lib_base_sync_event *)&app_softpc_compat_test_event_storage;
    app_softpc_compat_test_created_event = *event;
    ++app_softpc_compat_test_event_create_count;
    return LIB_STATUS_OK;
}

static lib_status app_softpc_compat_test_fake_mutex_create(lib_base_sync_mutex **mutex)
{
    assert(mutex != NULL);
    *mutex = (lib_base_sync_mutex *)1;
    return LIB_STATUS_OK;
}

static void app_softpc_compat_test_fake_mutex_destroy(lib_base_sync_mutex *mutex)
{
    assert(mutex == NULL || mutex == (lib_base_sync_mutex *)1);
}

static void app_softpc_compat_test_fake_mutex_lock(lib_base_sync_mutex *mutex)
{
    assert(mutex == (lib_base_sync_mutex *)1);
}

static void app_softpc_compat_test_fake_mutex_unlock(lib_base_sync_mutex *mutex)
{
    assert(mutex == (lib_base_sync_mutex *)1);
}

static lib_status app_softpc_compat_test_fake_task_create(lib_base_sync_task_entry function, void *context,
    lib_base_sync_task **task)
{
    assert(function != NULL && context == NULL && task != NULL);
    app_softpc_compat_test_task_create_step = ++app_softpc_compat_test_initialization_step;
    *task = (lib_base_sync_task *)&app_softpc_compat_test_task_storage;
    return LIB_STATUS_OK;
}

static lib_status app_softpc_compat_test_fake_task_reap(lib_base_sync_task *task, lib_bool wait)
{
    assert(wait && task == (lib_base_sync_task *)&app_softpc_compat_test_task_storage);
    assert(app_softpc_compat_test_cancelled && app_softpc_compat_test_cancel_waits == app_softpc_compat_test_task_reaps + 1u);
    app_softpc_compat_test_cancelled = LIB_FALSE;
    ++app_softpc_compat_test_task_reaps;
    return app_softpc_compat_test_reap_status;
}

static lib_status app_softpc_compat_test_fake_stream_destroy(lib_audio_pcm_stream **stream)
{
    assert(stream != NULL && *stream == (lib_audio_pcm_stream *)1);
    ++app_softpc_compat_test_stream_destroys;
    *stream = NULL;
    return LIB_STATUS_OK;
}

static void app_softpc_compat_test_fake_event_destroy(lib_base_sync_event *event)
{
    assert(event == NULL || event == app_softpc_compat_test_created_event);
}

static lib_status app_softpc_compat_test_fake_enqueue(lib_audio_pcm_stream *stream, const lib_i16 *samples,
    lib_u32 frames, lib_u32 *accepted)
{
    (void)stream;
    assert(samples != NULL && frames <= 512u);
    if (!frames) {
        assert(app_softpc_compat_test_scenario == APP_SOFTPC_COMPAT_TEST_STOP_ON_WAIT);
        *accepted = 0u;
        return LIB_STATUS_OK;
    }
    app_softpc_compat_test_last_frame_count = frames;
    ++app_softpc_compat_test_enqueues;
    if (app_softpc_compat_test_enqueues <= 2u) app_softpc_compat_test_first_sample[app_softpc_compat_test_enqueues - 1u] = samples[0];
    if (app_softpc_compat_test_scenario == APP_SOFTPC_COMPAT_TEST_STOP_ON_ENQUEUE && app_softpc_compat_test_enqueues == 1u) app_softpc_compat_test_request_stop();
    if (app_softpc_compat_test_scenario == APP_SOFTPC_COMPAT_TEST_FINITE_ONSET) {
        assert(frames == (app_softpc_compat_test_enqueues == 1u ? 48u : 512u));
        if (app_softpc_compat_test_enqueues == 2u) app_softpc_compat_test_request_stop();
    }
    if (app_softpc_compat_test_scenario == APP_SOFTPC_COMPAT_TEST_PARTIAL_ERROR && app_softpc_compat_test_enqueues == 1u) {
        assert(frames == 75u);
        *accepted = 60u;
        return LIB_STATUS_OK;
    }
    if (app_softpc_compat_test_scenario == APP_SOFTPC_COMPAT_TEST_ENQUEUE_ERROR || app_softpc_compat_test_scenario == APP_SOFTPC_COMPAT_TEST_PARTIAL_ERROR) {
        *accepted = 0u;
        return LIB_STATUS_IO_ERROR;
    }
    if (app_softpc_compat_test_enqueues > 4u) {
        *accepted = 0u;
        return LIB_STATUS_LIMIT_EXCEEDED;
    }
    *accepted = frames;
    return LIB_STATUS_OK;
}

static lib_status app_softpc_compat_test_fake_flush(lib_audio_pcm_stream *stream)
{
    assert(stream == (lib_audio_pcm_stream *)1);
    ++app_softpc_compat_test_flushes;
    return app_softpc_compat_test_fault == APP_SOFTPC_COMPAT_TEST_FLUSH_ERROR ? LIB_STATUS_IO_ERROR : LIB_STATUS_OK;
}

static lib_status app_softpc_compat_test_fake_clear(lib_audio_pcm_stream *stream)
{
    assert(stream == (lib_audio_pcm_stream *)1);
    ++app_softpc_compat_test_clears;
    return LIB_STATUS_OK;
}

static lib_status app_softpc_compat_test_fake_wait_writable(lib_audio_pcm_stream *stream)
{
    assert(stream == (lib_audio_pcm_stream *)1);
    ++app_softpc_compat_test_writable_waits;
    if (app_softpc_compat_test_fault == APP_SOFTPC_COMPAT_TEST_INVALID_WRITABLE) return LIB_STATUS_INVALID_STATE;
    if (app_softpc_compat_test_scenario == APP_SOFTPC_COMPAT_TEST_STOP_ON_WAIT && app_softpc_compat_test_writable_waits == 1u) {
        app_softpc_compat_test_request_stop();
        return LIB_STATUS_OK;
    }
    if (app_softpc_compat_test_scenario == APP_SOFTPC_COMPAT_TEST_PARTIAL_ERROR && app_softpc_compat_test_writable_waits == 1u) return LIB_STATUS_OK;
    return LIB_STATUS_IO_ERROR;
}

static lib_status app_softpc_compat_test_fake_cancel_wait(lib_audio_pcm_stream *stream)
{
    assert(stream == (lib_audio_pcm_stream *)1 && app_softpc_compat_test_cancelled);
    ++app_softpc_compat_test_cancel_waits;
    return LIB_STATUS_OK;
}

static lib_base_sync_wait_result app_softpc_compat_test_fake_wait(lib_base_sync_event *const *events,
    lib_u32 count, const lib_base_sync_task *task, lib_u32 timeout, lib_u32 *index)
{
    assert(events != NULL && events[0] == app_softpc_compat_test_created_event);
    (void)task;
    assert(count == 1u && index == NULL);
    ++app_softpc_compat_test_waits;
    if (app_softpc_compat_test_fault == APP_SOFTPC_COMPAT_TEST_WAIT_ERROR) return LIB_BASE_SYNC_WAIT_FAULT;
    assert(timeout == LIB_UINT32_MAX);
    return app_softpc_compat_test_waits == 1u ? LIB_BASE_SYNC_WAIT_SIGNALED : LIB_BASE_SYNC_WAIT_CANCELLED;
}

static lib_status app_softpc_compat_test_fake_reset(lib_base_sync_event *event)
{
    assert(event == app_softpc_compat_test_created_event);
    return app_softpc_compat_test_fault == APP_SOFTPC_COMPAT_TEST_RESET_ERROR ? LIB_STATUS_IO_ERROR : LIB_STATUS_OK;
}

static lib_status app_softpc_compat_test_fake_signal(lib_base_sync_event *event)
{
    assert(event == app_softpc_compat_test_created_event);
    ++app_softpc_compat_test_signals;
    return LIB_STATUS_OK;
}

static lib_status app_softpc_compat_test_fake_query(lib_audio_pcm_stream *stream, lib_u32 *queued, lib_u32 *writable)
{
    assert(stream == (lib_audio_pcm_stream *)1);
    if (app_softpc_compat_test_scenario == APP_SOFTPC_COMPAT_TEST_QUERY_ERROR) return LIB_STATUS_IO_ERROR;
    *writable = app_softpc_compat_test_scenario == APP_SOFTPC_COMPAT_TEST_PARTIAL_ERROR && !app_softpc_compat_test_enqueues ? 75u : 4096u;
    if (app_softpc_compat_test_scenario == APP_SOFTPC_COMPAT_TEST_STOP_ON_WAIT && app_softpc_compat_test_enqueues == 4u) *writable = 0u;
    *queued = 4096u - *writable;
    return LIB_STATUS_OK;
}

#define lib_audio_pcm_stream_query app_softpc_compat_test_fake_query
#define lib_audio_pcm_stream_enqueue app_softpc_compat_test_fake_enqueue
#define lib_audio_pcm_stream_create app_softpc_compat_test_fake_stream_create
#define lib_audio_pcm_stream_clear app_softpc_compat_test_fake_clear
#define lib_audio_pcm_stream_flush app_softpc_compat_test_fake_flush
#define lib_audio_pcm_stream_wait_writable app_softpc_compat_test_fake_wait_writable
#define lib_audio_pcm_stream_cancel_wait app_softpc_compat_test_fake_cancel_wait
#define lib_audio_pcm_stream_destroy app_softpc_compat_test_fake_stream_destroy
#define lib_base_sync_mutex_create app_softpc_compat_test_fake_mutex_create
#define lib_base_sync_mutex_destroy app_softpc_compat_test_fake_mutex_destroy
#define lib_base_sync_mutex_lock app_softpc_compat_test_fake_mutex_lock
#define lib_base_sync_mutex_unlock app_softpc_compat_test_fake_mutex_unlock
#define lib_base_sync_event_create app_softpc_compat_test_fake_event_create
#define lib_base_sync_task_create app_softpc_compat_test_fake_task_create
#define lib_base_sync_task_reap app_softpc_compat_test_fake_task_reap
#define lib_base_sync_wait_any app_softpc_compat_test_fake_wait
#define lib_base_sync_event_reset app_softpc_compat_test_fake_reset
#define lib_base_sync_event_signal app_softpc_compat_test_fake_signal
#define lib_base_sync_event_destroy app_softpc_compat_test_fake_event_destroy
#define lib_base_sync_task_cancelled app_softpc_compat_test_fake_task_cancelled
#define lib_base_sync_task_request_cancel app_softpc_compat_test_fake_request_cancel
#undef lib_c_fprintf
#define lib_c_fprintf app_softpc_compat_test_fake_report
#include "compat/audio.c"
#undef lib_c_fprintf
#undef lib_base_sync_task_request_cancel
#undef lib_base_sync_task_cancelled
#undef lib_base_sync_event_destroy
#undef lib_base_sync_event_signal
#undef lib_base_sync_event_reset
#undef lib_base_sync_wait_any
#undef lib_base_sync_task_create
#undef lib_base_sync_task_reap
#undef lib_base_sync_event_create
#undef lib_audio_pcm_stream_clear
#undef lib_audio_pcm_stream_flush
#undef lib_audio_pcm_stream_wait_writable
#undef lib_audio_pcm_stream_cancel_wait
#undef lib_audio_pcm_stream_destroy
#undef lib_audio_pcm_stream_create
#undef lib_audio_pcm_stream_enqueue
#undef lib_audio_pcm_stream_query
#undef lib_base_sync_mutex_unlock
#undef lib_base_sync_mutex_lock
#undef lib_base_sync_mutex_destroy
#undef lib_base_sync_mutex_create

#include "xt.h"
#include "config.h"

SHORT host_runtime_inquire(int what)
{
    assert(what == C_SOUND_ON);
    return TRUE;
}

static void app_softpc_compat_test_request_stop(void)
{ softpc_standalone_audio_set_tone(0u, 0u); }

static void app_softpc_compat_test_begin_scenario(enum app_softpc_compat_test_enqueue_scenario mode)
{
    app_softpc_compat_test_scenario = mode;
    app_softpc_compat_speaker.request = app_softpc_compat_speaker.onset = (app_softpc_compat_speaker_tone){0};
    app_softpc_compat_test_clears = app_softpc_compat_test_flushes = app_softpc_compat_test_enqueues = app_softpc_compat_test_waits = app_softpc_compat_test_writable_waits = app_softpc_compat_test_last_frame_count = 0u;
}

static void app_softpc_compat_test_continuous_tone(enum app_softpc_compat_test_enqueue_scenario mode)
{
    app_softpc_compat_test_begin_scenario(mode);
    app_softpc_compat_speaker.request.frequency = 440u;
    app_softpc_compat_speaker.request.duration = INFINITE;
    ++app_softpc_compat_speaker.request.generation;
    app_softpc_compat_speaker_worker(NULL, NULL);
}

static void app_softpc_compat_test_check_stream_failures(void)
{
    lib_u32 phase = 1u, accepted;
    app_softpc_compat_test_begin_scenario(APP_SOFTPC_COMPAT_TEST_QUERY_ERROR);
    assert(app_softpc_compat_speaker_submit(app_softpc_compat_speaker.stream, 440u, 512u, &phase, &accepted) == LIB_STATUS_IO_ERROR);
    assert(!app_softpc_compat_test_enqueues && phase == 1u);
    app_softpc_compat_test_continuous_tone(APP_SOFTPC_COMPAT_TEST_NORMAL);
    assert(app_softpc_compat_test_enqueues == 5u && app_softpc_compat_test_clears == 0u && app_softpc_compat_test_flushes == 0u && app_softpc_compat_test_waits == 1u);
    assert(app_softpc_compat_test_reports == 1u && app_softpc_compat_test_reported == LIB_STATUS_IO_ERROR);

    app_softpc_compat_test_continuous_tone(APP_SOFTPC_COMPAT_TEST_ENQUEUE_ERROR);
    assert(app_softpc_compat_test_enqueues == 1u && app_softpc_compat_test_clears == 0u && app_softpc_compat_test_flushes == 0u && app_softpc_compat_test_waits == 1u);
    assert(app_softpc_compat_test_reports == 2u && app_softpc_compat_test_reported == LIB_STATUS_IO_ERROR);

    app_softpc_compat_test_continuous_tone(APP_SOFTPC_COMPAT_TEST_PARTIAL_ERROR);
    assert(app_softpc_compat_test_enqueues == 2u && app_softpc_compat_test_clears == 0u && app_softpc_compat_test_flushes == 0u && app_softpc_compat_test_waits == 1u &&
        app_softpc_compat_test_first_sample[0] == 12000 && app_softpc_compat_test_first_sample[1] == -12000);
    assert(app_softpc_compat_test_reports == 3u && app_softpc_compat_test_reported == LIB_STATUS_IO_ERROR);
}

static void app_softpc_compat_test_check_pending_onset(void)
{
    /* A PPI start and its following gate-off can occur before a new worker
       has run.  The onset must still reach the existing PCM producer once. */
    app_softpc_compat_test_begin_scenario(APP_SOFTPC_COMPAT_TEST_NORMAL);
    softpc_standalone_audio_set_tone(220u, INFINITE);
    softpc_standalone_audio_set_tone(0u, 0u);
    softpc_standalone_audio_set_tone(440u, INFINITE);
    assert(app_softpc_compat_speaker.onset.frequency == 440u);
    softpc_standalone_audio_set_tone(0u, 0u);
    app_softpc_compat_speaker_worker(NULL, NULL);
    assert(app_softpc_compat_test_enqueues == 1u && app_softpc_compat_test_clears == 0u && app_softpc_compat_test_flushes == 1u && app_softpc_compat_test_waits == 2u);
}

static void app_softpc_compat_test_check_tone_transitions(void)
{
    app_softpc_compat_test_begin_scenario(APP_SOFTPC_COMPAT_TEST_NORMAL);
    app_softpc_compat_test_signals = 0u;
    softpc_standalone_audio_set_tone(100u, 1u);
    assert(app_softpc_compat_speaker.request.frequency == 100u &&
        app_softpc_compat_speaker.request.duration == 1u && app_softpc_compat_test_signals == 1u);
    app_softpc_compat_speaker_worker(NULL, NULL);
    assert(app_softpc_compat_test_enqueues == 1u && app_softpc_compat_test_last_frame_count == 48u && app_softpc_compat_test_clears == 0u &&
        app_softpc_compat_test_flushes == 1u && app_softpc_compat_test_waits == 2u);

    app_softpc_compat_test_continuous_tone(APP_SOFTPC_COMPAT_TEST_STOP_ON_ENQUEUE);
    assert(app_softpc_compat_test_enqueues == 1u && app_softpc_compat_test_clears == 0u && app_softpc_compat_test_flushes == 1u && app_softpc_compat_test_waits == 2u);

    app_softpc_compat_test_check_pending_onset();

    /* A PPI gate-off can arrive while the producer is waiting for an Audio
       FIFO slot.  It must end the current continuous tone rather than let
       the stale request synthesize another block after that wait. */
    app_softpc_compat_test_continuous_tone(APP_SOFTPC_COMPAT_TEST_STOP_ON_WAIT);
    assert(app_softpc_compat_test_enqueues == 4u && app_softpc_compat_test_clears == 0u && app_softpc_compat_test_flushes == 1u &&
        app_softpc_compat_test_writable_waits == 1u && app_softpc_compat_test_waits == 2u);

    /* A finite onset must drain the already queued continuous request. */
    app_softpc_compat_test_begin_scenario(APP_SOFTPC_COMPAT_TEST_FINITE_ONSET);
    softpc_standalone_audio_set_tone(220u, 1u);
    softpc_standalone_audio_set_tone(440u, INFINITE);
    app_softpc_compat_speaker_worker(NULL, NULL);
    assert(app_softpc_compat_test_enqueues == 2u && app_softpc_compat_test_flushes == 1u && app_softpc_compat_test_clears == 0u && app_softpc_compat_test_waits == 2u);

    /* Ordinary guest speaker-off must not erase an unheard onset. */
    app_softpc_compat_test_begin_scenario(APP_SOFTPC_COMPAT_TEST_NORMAL);
    host_timer2_waveform(0, 1360u, 1360u, 0, 1);
    host_enable_timer2_sound();
    host_disable_timer2_sound();
    app_softpc_compat_speaker_worker(NULL, NULL);
    assert(app_softpc_compat_test_enqueues == 1u && app_softpc_compat_test_flushes == 1u && app_softpc_compat_test_waits == 2u);

    /* Cold/guest reset discards presentation requests from the old run. */
    app_softpc_compat_test_begin_scenario(APP_SOFTPC_COMPAT_TEST_NORMAL);
    softpc_standalone_audio_set_tone(440u, INFINITE);
    app_softpc_compat_platform_audio_reset();
    app_softpc_compat_speaker_worker(NULL, NULL);
    assert(app_softpc_compat_test_enqueues == 0u && app_softpc_compat_test_flushes == 1u && app_softpc_compat_test_waits == 2u);

    assert(app_softpc_compat_test_reports == 3u); /* Successful tones and normal cancellation are quiet. */
}

static void app_softpc_compat_test_check_worker_faults(void)
{
    unsigned finite;
    for (app_softpc_compat_test_fault = APP_SOFTPC_COMPAT_TEST_FLUSH_ERROR; app_softpc_compat_test_fault <= APP_SOFTPC_COMPAT_TEST_INVALID_WRITABLE; ++app_softpc_compat_test_fault) {
        for (finite = 0u; finite < 2u; ++finite) {
            app_softpc_compat_test_begin_scenario(APP_SOFTPC_COMPAT_TEST_NORMAL);
            app_softpc_compat_test_reports = 0u;
            app_softpc_compat_test_cancelled = app_softpc_compat_test_fault == APP_SOFTPC_COMPAT_TEST_INVALID_WRITABLE;
            app_softpc_compat_speaker.request = (app_softpc_compat_speaker_tone){440u,
                finite ? 1000u : INFINITE, 1u};
            if (app_softpc_compat_test_fault == APP_SOFTPC_COMPAT_TEST_FLUSH_ERROR) {
                /* Both a finite tail and continuous gate-off must check flush. */
                if (finite) app_softpc_compat_speaker.request.duration = 1u;
                else app_softpc_compat_test_scenario = APP_SOFTPC_COMPAT_TEST_STOP_ON_ENQUEUE;
            }
            app_softpc_compat_speaker_worker(NULL, NULL);
            assert(app_softpc_compat_test_reports == (app_softpc_compat_test_fault == APP_SOFTPC_COMPAT_TEST_INVALID_WRITABLE ? 0u : 1u));
            if (app_softpc_compat_test_reports) assert(app_softpc_compat_test_reported == LIB_STATUS_IO_ERROR);
            assert(app_softpc_compat_test_waits == 1u && app_softpc_compat_speaker.request.frequency == 0u);
        }
    }
    /* A silent gate-off has the same checked flush path. */
    app_softpc_compat_test_fault = APP_SOFTPC_COMPAT_TEST_FLUSH_ERROR;
    app_softpc_compat_test_reports = app_softpc_compat_test_waits = 0u;
    app_softpc_compat_speaker_worker(NULL, NULL);
    assert(app_softpc_compat_test_reports == 1u && app_softpc_compat_test_waits == 1u);
    /* INVALID_STATE without cancellation is a real failure, not a shutdown. */
    app_softpc_compat_test_fault = APP_SOFTPC_COMPAT_TEST_INVALID_WRITABLE;
    app_softpc_compat_test_cancelled = LIB_FALSE;
    app_softpc_compat_test_reports = app_softpc_compat_test_waits = app_softpc_compat_test_enqueues = 0u;
    app_softpc_compat_speaker.request = (app_softpc_compat_speaker_tone){440u, INFINITE, 1u};
    app_softpc_compat_speaker_worker(NULL, NULL);
    assert(app_softpc_compat_test_reports == 1u && app_softpc_compat_test_reported == LIB_STATUS_INVALID_STATE);
    app_softpc_compat_test_fault = APP_SOFTPC_COMPAT_TEST_NO_FAULT;
}

int main(void)
{
    assert(app_softpc_compat_platform_audio_start() == LIB_STATUS_OK);
    assert(app_softpc_compat_test_stream_create_step != 0u && app_softpc_compat_test_stream_create_step < app_softpc_compat_test_task_create_step);
    assert(app_softpc_compat_test_enqueues == 0u && app_softpc_compat_test_flushes == 0u);
    app_softpc_compat_test_check_stream_failures();
    app_softpc_compat_test_check_tone_transitions();
    app_softpc_compat_test_check_worker_faults();

    app_softpc_compat_test_reap_status = LIB_STATUS_INTERNAL_ERROR;
    app_softpc_compat_test_cancel_waits = app_softpc_compat_test_task_reaps = app_softpc_compat_test_stream_destroys = app_softpc_compat_test_signals = 0u;
    assert(app_softpc_compat_platform_audio_shutdown() == LIB_STATUS_IO_ERROR);
    assert(app_softpc_compat_speaker.task != NULL && app_softpc_compat_speaker.stream != NULL &&
        app_softpc_compat_test_task_reaps == 1u && app_softpc_compat_test_stream_destroys == 0u);
    app_softpc_compat_test_reap_status = LIB_STATUS_IO_ERROR;
    assert(app_softpc_compat_platform_audio_shutdown() == LIB_STATUS_OK);
    assert(app_softpc_compat_speaker.task == NULL && app_softpc_compat_speaker.stream == NULL &&
        app_softpc_compat_test_task_reaps == 2u && app_softpc_compat_test_stream_destroys == 1u && app_softpc_compat_test_signals == 0u);
    return 0;
}
