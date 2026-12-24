#include "mirror_types_interface.h"

#include <assert.h>

#include "lib/types/text_interface.h"
#include "lib/base/sync_interface.h"
#include "lib/audio/pcm/stream_interface.h"
#include "lib/types/file_interface.h"

static unsigned reports;
static lib_status reported;
static lib_bool cancelled;
static enum { NO_FAULT, FLUSH_ERROR, WAIT_ERROR, RESET_ERROR, INVALID_WRITABLE } fault;
enum enqueue_scenario {
    NORMAL, QUERY_ERROR, ENQUEUE_ERROR, PARTIAL_ERROR, STOP_ON_ENQUEUE, STOP_ON_WAIT, FINITE_ONSET
};
static enum enqueue_scenario scenario;

static int fake_report(lib_c_file *file, const char *format, ...)
{
    lib_c_va_list arguments;
    assert(file == lib_c_stderr);
    assert(lib_text_compare(format, "SoftPC audio output failed: %d\n") == 0);
    lib_c_va_start(arguments, format);
    reported = (lib_status)va_arg(arguments, int);
    lib_c_va_end(arguments);
    ++reports;
    return 0;
}

static lib_bool fake_task_cancelled(const lib_base_sync_task *task)
{ (void)task; return cancelled; }

static lib_status fake_request_cancel(lib_base_sync_task *task)
{ assert(task != NULL); cancelled = LIB_TRUE; return LIB_STATUS_OK; }

static unsigned clears;
static unsigned flushes;
static unsigned enqueues;
static unsigned waits;
static unsigned writable_waits;
static unsigned initialization_step;
static unsigned event_create_count;
static unsigned stream_create_step;
static unsigned task_create_step;
static unsigned signals;
static unsigned cancel_waits;
static unsigned task_destroys;
static unsigned stream_destroys;
static int shutdown_failure;
static lib_u32 last_frame_count;
static lib_i16 first_sample[2];
static char event_storage;
static char task_storage;
static lib_base_sync_event *created_event;
static void test_request_stop(void);

static lib_status fake_stream_create(const lib_audio_pcm_stream_options *options,
    lib_audio_pcm_stream **stream)
{
    assert(options->sample_rate == 48000u && options->channel_count == 1u);
    assert(stream != NULL && *stream == NULL);
    stream_create_step = ++initialization_step;
    *stream = (lib_audio_pcm_stream *)1;
    return LIB_STATUS_OK;
}

static lib_status fake_event_create(lib_base_sync_event_mode mode,
    lib_base_sync_event **event)
{
    assert(mode == LIB_BASE_SYNC_EVENT_MANUAL_RESET);
    assert(event != NULL);
    assert(event_create_count < 1u);
    *event = (lib_base_sync_event *)&event_storage;
    created_event = *event;
    ++event_create_count;
    return LIB_STATUS_OK;
}

static lib_status fake_mutex_create(lib_base_sync_mutex **mutex)
{
    assert(mutex != NULL);
    *mutex = (lib_base_sync_mutex *)1;
    return LIB_STATUS_OK;
}

static void fake_mutex_destroy(lib_base_sync_mutex *mutex)
{
    assert(mutex == NULL || mutex == (lib_base_sync_mutex *)1);
}

static void fake_mutex_lock(lib_base_sync_mutex *mutex)
{
    assert(mutex == (lib_base_sync_mutex *)1);
}

static void fake_mutex_unlock(lib_base_sync_mutex *mutex)
{
    assert(mutex == (lib_base_sync_mutex *)1);
}

static lib_status fake_task_create(lib_base_sync_task_entry function, void *context,
    lib_base_sync_task **task)
{
    assert(function != NULL && context == NULL && task != NULL);
    task_create_step = ++initialization_step;
    *task = (lib_base_sync_task *)&task_storage;
    return LIB_STATUS_OK;
}

static lib_status fake_task_destroy(lib_base_sync_task *task)
{
    assert(task == (lib_base_sync_task *)&task_storage);
    assert(cancelled && cancel_waits == task_destroys + 1u);
    ++task_destroys;
    return shutdown_failure ? LIB_STATUS_IO_ERROR : LIB_STATUS_OK;
}

static lib_status fake_stream_destroy(lib_audio_pcm_stream **stream)
{
    assert(stream != NULL && *stream == (lib_audio_pcm_stream *)1);
    ++stream_destroys;
    *stream = NULL;
    return LIB_STATUS_OK;
}

static void fake_event_destroy(lib_base_sync_event *event)
{
    assert(event == NULL || event == created_event);
}

static lib_status fake_enqueue(lib_audio_pcm_stream *stream, const lib_i16 *samples,
    lib_u32 frames, lib_u32 *accepted)
{
    (void)stream;
    assert(samples != NULL && frames <= 512u);
    if (!frames) {
        assert(scenario == STOP_ON_WAIT);
        *accepted = 0u;
        return LIB_STATUS_OK;
    }
    last_frame_count = frames;
    ++enqueues;
    if (enqueues <= 2u) first_sample[enqueues - 1u] = samples[0];
    if (scenario == STOP_ON_ENQUEUE && enqueues == 1u) test_request_stop();
    if (scenario == FINITE_ONSET) {
        assert(frames == (enqueues == 1u ? 48u : 512u));
        if (enqueues == 2u) test_request_stop();
    }
    if (scenario == PARTIAL_ERROR && enqueues == 1u) {
        assert(frames == 75u);
        *accepted = 60u;
        return LIB_STATUS_OK;
    }
    if (scenario == ENQUEUE_ERROR || scenario == PARTIAL_ERROR) {
        *accepted = 0u;
        return LIB_STATUS_IO_ERROR;
    }
    if (enqueues > 4u) {
        *accepted = 0u;
        return LIB_STATUS_LIMIT_EXCEEDED;
    }
    *accepted = frames;
    return LIB_STATUS_OK;
}

static lib_status fake_flush(lib_audio_pcm_stream *stream)
{
    assert(stream == (lib_audio_pcm_stream *)1);
    ++flushes;
    return fault == FLUSH_ERROR ? LIB_STATUS_IO_ERROR : LIB_STATUS_OK;
}

static lib_status fake_clear(lib_audio_pcm_stream *stream)
{
    assert(stream == (lib_audio_pcm_stream *)1);
    ++clears;
    return LIB_STATUS_OK;
}

static lib_status fake_wait_writable(lib_audio_pcm_stream *stream)
{
    assert(stream == (lib_audio_pcm_stream *)1);
    ++writable_waits;
    if (fault == INVALID_WRITABLE) return LIB_STATUS_INVALID_STATE;
    if (scenario == STOP_ON_WAIT && writable_waits == 1u) {
        test_request_stop();
        return LIB_STATUS_OK;
    }
    if (scenario == PARTIAL_ERROR && writable_waits == 1u) return LIB_STATUS_OK;
    return LIB_STATUS_IO_ERROR;
}

static lib_status fake_cancel_wait(lib_audio_pcm_stream *stream)
{
    assert(stream == (lib_audio_pcm_stream *)1 && cancelled);
    ++cancel_waits;
    return LIB_STATUS_OK;
}

static lib_base_sync_wait_result fake_wait(lib_base_sync_event *const *events,
    lib_u32 count, const lib_base_sync_task *task, lib_u32 timeout, lib_u32 *index)
{
    assert(events != NULL && events[0] == created_event);
    (void)task;
    assert(count == 1u && index == NULL);
    ++waits;
    if (fault == WAIT_ERROR) return LIB_BASE_SYNC_WAIT_FAULT;
    assert(timeout == LIB_UINT32_MAX);
    return waits == 1u ? LIB_BASE_SYNC_WAIT_SIGNALED : LIB_BASE_SYNC_WAIT_CANCELLED;
}

static lib_status fake_reset(lib_base_sync_event *event)
{
    assert(event == created_event);
    return fault == RESET_ERROR ? LIB_STATUS_IO_ERROR : LIB_STATUS_OK;
}

static lib_status fake_signal(lib_base_sync_event *event)
{
    assert(event == created_event);
    ++signals;
    return LIB_STATUS_OK;
}

static lib_status fake_query(lib_audio_pcm_stream *stream, lib_u32 *queued, lib_u32 *writable)
{
    assert(stream == (lib_audio_pcm_stream *)1);
    if (scenario == QUERY_ERROR) return LIB_STATUS_IO_ERROR;
    *writable = scenario == PARTIAL_ERROR && !enqueues ? 75u : 4096u;
    if (scenario == STOP_ON_WAIT && enqueues == 4u) *writable = 0u;
    *queued = 4096u - *writable;
    return LIB_STATUS_OK;
}

#define lib_audio_pcm_stream_query fake_query
#define lib_audio_pcm_stream_enqueue fake_enqueue
#define lib_audio_pcm_stream_create fake_stream_create
#define lib_audio_pcm_stream_clear fake_clear
#define lib_audio_pcm_stream_flush fake_flush
#define lib_audio_pcm_stream_wait_writable fake_wait_writable
#define lib_audio_pcm_stream_cancel_wait fake_cancel_wait
#define lib_audio_pcm_stream_destroy fake_stream_destroy
#define lib_base_sync_mutex_create fake_mutex_create
#define lib_base_sync_mutex_destroy fake_mutex_destroy
#define lib_base_sync_mutex_lock fake_mutex_lock
#define lib_base_sync_mutex_unlock fake_mutex_unlock
#define lib_base_sync_event_create fake_event_create
#define lib_base_sync_task_create fake_task_create
#define lib_base_sync_task_destroy fake_task_destroy
#define lib_base_sync_wait_any fake_wait
#define lib_base_sync_event_reset fake_reset
#define lib_base_sync_event_signal fake_signal
#define lib_base_sync_event_destroy fake_event_destroy
#define lib_base_sync_task_cancelled fake_task_cancelled
#define lib_base_sync_task_request_cancel fake_request_cancel
#undef lib_c_fprintf
#define lib_c_fprintf fake_report
#include "compat/audio.c"
#undef lib_c_fprintf
#undef lib_base_sync_task_request_cancel
#undef lib_base_sync_task_cancelled
#undef lib_base_sync_event_destroy
#undef lib_base_sync_event_signal
#undef lib_base_sync_event_reset
#undef lib_base_sync_wait_any
#undef lib_base_sync_task_create
#undef lib_base_sync_task_destroy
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

static void test_request_stop(void)
{ softpc_standalone_audio_set_tone(0u, 0u); }

static void begin_scenario(enum enqueue_scenario mode)
{
    scenario = mode;
    speaker.request = speaker.onset = (softpc_speaker_tone){0};
    clears = flushes = enqueues = waits = writable_waits = last_frame_count = 0u;
}

static void continuous_tone(enum enqueue_scenario mode)
{
    begin_scenario(mode);
    speaker.request.frequency = 440u;
    speaker.request.duration = INFINITE;
    ++speaker.request.generation;
    softpc_speaker_worker(NULL, NULL);
}

static void check_stream_failures(void)
{
    lib_u32 phase = 1u, accepted;
    begin_scenario(QUERY_ERROR);
    assert(softpc_speaker_submit(speaker.stream, 440u, 512u, &phase, &accepted) == LIB_STATUS_IO_ERROR);
    assert(!enqueues && phase == 1u);
    continuous_tone(NORMAL);
    assert(enqueues == 5u && clears == 0u && flushes == 0u && waits == 1u);
    assert(reports == 1u && reported == LIB_STATUS_IO_ERROR);

    continuous_tone(ENQUEUE_ERROR);
    assert(enqueues == 1u && clears == 0u && flushes == 0u && waits == 1u);
    assert(reports == 2u && reported == LIB_STATUS_IO_ERROR);

    continuous_tone(PARTIAL_ERROR);
    assert(enqueues == 2u && clears == 0u && flushes == 0u && waits == 1u &&
        first_sample[0] == 12000 && first_sample[1] == -12000);
    assert(reports == 3u && reported == LIB_STATUS_IO_ERROR);
}

static void check_pending_onset(void)
{
    /* A PPI start and its following gate-off can occur before a new worker
       has run.  The onset must still reach the existing PCM producer once. */
    begin_scenario(NORMAL);
    softpc_standalone_audio_set_tone(220u, INFINITE);
    softpc_standalone_audio_set_tone(0u, 0u);
    softpc_standalone_audio_set_tone(440u, INFINITE);
    assert(speaker.onset.frequency == 440u);
    softpc_standalone_audio_set_tone(0u, 0u);
    softpc_speaker_worker(NULL, NULL);
    assert(enqueues == 1u && clears == 0u && flushes == 1u && waits == 2u);
}

static void check_tone_transitions(void)
{
    begin_scenario(NORMAL);
    signals = 0u;
    softpc_standalone_audio_set_tone(100u, 1u);
    assert(speaker.request.frequency == 100u &&
        speaker.request.duration == 1u && signals == 1u);
    softpc_speaker_worker(NULL, NULL);
    assert(enqueues == 1u && last_frame_count == 48u && clears == 0u &&
        flushes == 1u && waits == 2u);

    continuous_tone(STOP_ON_ENQUEUE);
    assert(enqueues == 1u && clears == 0u && flushes == 1u && waits == 2u);

    check_pending_onset();

    /* A PPI gate-off can arrive while the producer is waiting for an Audio
       FIFO slot.  It must end the current continuous tone rather than let
       the stale request synthesize another block after that wait. */
    continuous_tone(STOP_ON_WAIT);
    assert(enqueues == 4u && clears == 0u && flushes == 1u &&
        writable_waits == 1u && waits == 2u);

    /* A finite onset must drain the already queued continuous request. */
    begin_scenario(FINITE_ONSET);
    softpc_standalone_audio_set_tone(220u, 1u);
    softpc_standalone_audio_set_tone(440u, INFINITE);
    softpc_speaker_worker(NULL, NULL);
    assert(enqueues == 2u && flushes == 1u && clears == 0u && waits == 2u);

    /* Ordinary guest speaker-off must not erase an unheard onset. */
    begin_scenario(NORMAL);
    host_timer2_waveform(0, 1360u, 1360u, 0, 1);
    host_enable_timer2_sound();
    host_disable_timer2_sound();
    softpc_speaker_worker(NULL, NULL);
    assert(enqueues == 1u && flushes == 1u && waits == 2u);

    /* Cold/guest reset discards presentation requests from the old run. */
    begin_scenario(NORMAL);
    softpc_standalone_audio_set_tone(440u, INFINITE);
    softpc_platform_audio_reset();
    softpc_speaker_worker(NULL, NULL);
    assert(enqueues == 0u && flushes == 1u && waits == 2u);

    assert(reports == 3u); /* Successful tones and normal cancellation are quiet. */
}

static void check_worker_faults(void)
{
    unsigned finite;
    for (fault = FLUSH_ERROR; fault <= INVALID_WRITABLE; ++fault) {
        for (finite = 0u; finite < 2u; ++finite) {
            begin_scenario(NORMAL);
            reports = 0u;
            cancelled = fault == INVALID_WRITABLE;
            speaker.request = (softpc_speaker_tone){440u,
                finite ? 1000u : INFINITE, 1u};
            if (fault == FLUSH_ERROR) {
                /* Both a finite tail and continuous gate-off must check flush. */
                if (finite) speaker.request.duration = 1u;
                else scenario = STOP_ON_ENQUEUE;
            }
            softpc_speaker_worker(NULL, NULL);
            assert(reports == (fault == INVALID_WRITABLE ? 0u : 1u));
            if (reports) assert(reported == LIB_STATUS_IO_ERROR);
            assert(waits == 1u && speaker.request.frequency == 0u);
        }
    }
    /* A silent gate-off has the same checked flush path. */
    fault = FLUSH_ERROR;
    reports = waits = 0u;
    softpc_speaker_worker(NULL, NULL);
    assert(reports == 1u && waits == 1u);
    /* INVALID_STATE without cancellation is a real failure, not a shutdown. */
    fault = INVALID_WRITABLE;
    cancelled = LIB_FALSE;
    reports = waits = enqueues = 0u;
    speaker.request = (softpc_speaker_tone){440u, INFINITE, 1u};
    softpc_speaker_worker(NULL, NULL);
    assert(reports == 1u && reported == LIB_STATUS_INVALID_STATE);
    fault = NO_FAULT;
}

int main(void)
{
    assert(softpc_platform_audio_start() == LIB_STATUS_OK);
    assert(stream_create_step != 0u && stream_create_step < task_create_step);
    assert(enqueues == 0u && flushes == 0u);
    check_stream_failures();
    check_tone_transitions();
    check_worker_faults();

    shutdown_failure = 1;
    cancel_waits = task_destroys = stream_destroys = signals = 0u;
    assert(softpc_platform_audio_shutdown() == LIB_STATUS_IO_ERROR);
    assert(speaker.task != NULL && speaker.stream != NULL &&
        task_destroys == 1u && stream_destroys == 0u);
    shutdown_failure = 0;
    assert(softpc_platform_audio_shutdown() == LIB_STATUS_OK);
    assert(speaker.task == NULL && speaker.stream == NULL &&
        task_destroys == 2u && stream_destroys == 1u && signals == 0u);
    return 0;
}
