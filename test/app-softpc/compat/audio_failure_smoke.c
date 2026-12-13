#include "mirror_types.h"

#include <assert.h>

#include "lib/base/sync_interface.h"
#include "lib/audio/pcm/stream_interface.h"
#include "lib/types/file.h"

static unsigned reports;
static lib_status reported;
static lib_bool cancelled;
static int fault; /* 1: flush, 2: wait, 3: reset, 4: cancelled writable wait */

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

static lib_bool fake_task_cancelled(const base_sync_task *task)
{ (void)task; return cancelled; }

static lib_status fake_request_cancel(base_sync_task *task)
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
static int scenario;
static lib_u32 last_frame_count;
static lib_i16 first_sample[2];
static char event_storage[1];
static char task_storage;
static base_sync_event *created_events[1];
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

static lib_status fake_event_create(base_sync_event_mode mode,
    base_sync_event **event)
{
    assert(mode == BASE_SYNC_EVENT_MANUAL_RESET);
    assert(event != NULL);
    assert(event_create_count < 1u);
    *event = (base_sync_event *)&event_storage[event_create_count];
    created_events[event_create_count] = *event;
    ++event_create_count;
    return LIB_STATUS_OK;
}

static lib_status fake_mutex_create(base_sync_mutex **mutex)
{
    assert(mutex != NULL);
    *mutex = (base_sync_mutex *)1;
    return LIB_STATUS_OK;
}

static void fake_mutex_destroy(base_sync_mutex *mutex)
{
    assert(mutex == NULL || mutex == (base_sync_mutex *)1);
}

static void fake_mutex_lock(base_sync_mutex *mutex)
{
    assert(mutex == (base_sync_mutex *)1);
}

static void fake_mutex_unlock(base_sync_mutex *mutex)
{
    assert(mutex == (base_sync_mutex *)1);
}

static lib_status fake_task_create(base_sync_task_entry function, void *context,
    base_sync_task **task)
{
    assert(function != NULL && context == NULL && task != NULL);
    task_create_step = ++initialization_step;
    *task = (base_sync_task *)&task_storage;
    return LIB_STATUS_OK;
}

static lib_status fake_task_destroy(base_sync_task *task)
{
    assert(task == (base_sync_task *)&task_storage);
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

static void fake_event_destroy(base_sync_event *event)
{
    assert(event == NULL || event == (base_sync_event *)1 ||
        event == (base_sync_event *)2);
}

static lib_status fake_enqueue(lib_audio_pcm_stream *stream, const lib_i16 *samples,
    lib_u32 frames, lib_u32 *accepted)
{
    (void)stream;
    assert(samples != NULL && frames != 0u && frames <= 512u);
    last_frame_count = frames;
    ++enqueues;
    if (enqueues <= 2u) first_sample[enqueues - 1u] = samples[0];
    if (scenario == 3 && enqueues == 1u) test_request_stop();
    if (scenario == 5) {
        assert(frames == (enqueues == 1u ? 48u : 512u));
        if (enqueues == 2u) test_request_stop();
    }
    if (scenario == 1) {
        *accepted = 0u;
        return LIB_STATUS_IO_ERROR;
    }
    if (scenario == 2) {
        *accepted = enqueues == 1u ? 60u : 0u;
        return enqueues == 1u ? LIB_STATUS_OK : LIB_STATUS_IO_ERROR;
    }
    *accepted = enqueues > 4u ? 0u : frames;
    return enqueues > 4u ? LIB_STATUS_LIMIT_EXCEEDED : LIB_STATUS_OK;
}

static lib_status fake_flush(lib_audio_pcm_stream *stream)
{
    assert(stream == (lib_audio_pcm_stream *)1);
    ++flushes;
    return fault == 1 ? LIB_STATUS_IO_ERROR : LIB_STATUS_OK;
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
    if (fault == 4) return LIB_STATUS_INVALID_STATE;
    if (scenario == 4 && writable_waits == 1u) {
        test_request_stop();
        return LIB_STATUS_OK;
    }
    if (scenario == 2 && writable_waits == 1u) return LIB_STATUS_OK;
    return LIB_STATUS_IO_ERROR;
}

static lib_status fake_cancel_wait(lib_audio_pcm_stream *stream)
{
    assert(stream == (lib_audio_pcm_stream *)1 && cancelled);
    ++cancel_waits;
    return LIB_STATUS_OK;
}

static base_sync_wait_result fake_wait(base_sync_event *const *events,
    lib_u32 count, const base_sync_task *task, lib_u32 timeout, lib_u32 *index)
{
    assert(events != NULL && events[0] == (base_sync_event *)2);
    (void)task;
    assert(count == 1u && index == NULL);
    ++waits;
    if (fault == 2) return BASE_SYNC_WAIT_FAULT;
    if (waits == 1u) {
        assert(timeout == LIB_UINT32_MAX);
        return BASE_SYNC_WAIT_SIGNALED;
    }
    assert(timeout == LIB_UINT32_MAX);
    return BASE_SYNC_WAIT_CANCELLED;
}

static lib_status fake_reset(base_sync_event *event)
{
    assert(event == (base_sync_event *)2);
    return fault == 3 ? LIB_STATUS_IO_ERROR : LIB_STATUS_OK;
}

static lib_status fake_signal(base_sync_event *event)
{
    assert(event == created_events[0] ||
        event == (base_sync_event *)1 || event == (base_sync_event *)2);
    ++signals;
    return LIB_STATUS_OK;
}

#define lib_audio_pcm_stream_enqueue fake_enqueue
#define lib_audio_pcm_stream_create fake_stream_create
#define lib_audio_pcm_stream_clear fake_clear
#define lib_audio_pcm_stream_flush fake_flush
#define lib_audio_pcm_stream_wait_writable fake_wait_writable
#define lib_audio_pcm_stream_cancel_wait fake_cancel_wait
#define lib_audio_pcm_stream_destroy fake_stream_destroy
#define base_sync_mutex_create fake_mutex_create
#define base_sync_mutex_destroy fake_mutex_destroy
#define base_sync_mutex_lock fake_mutex_lock
#define base_sync_mutex_unlock fake_mutex_unlock
#define base_sync_event_create fake_event_create
#define base_sync_task_create fake_task_create
#define base_sync_task_destroy fake_task_destroy
#define base_sync_wait_any fake_wait
#define base_sync_event_reset fake_reset
#define base_sync_event_signal fake_signal
#define base_sync_event_destroy fake_event_destroy
#define base_sync_task_cancelled fake_task_cancelled
#define base_sync_task_request_cancel fake_request_cancel
#undef lib_c_fprintf
#define lib_c_fprintf fake_report
#include "compat/audio.c"
#undef lib_c_fprintf
#undef base_sync_task_request_cancel
#undef base_sync_task_cancelled
#undef base_sync_event_destroy
#undef base_sync_event_signal
#undef base_sync_event_reset
#undef base_sync_wait_any
#undef base_sync_task_create
#undef base_sync_task_destroy
#undef base_sync_event_create
#undef lib_audio_pcm_stream_clear
#undef lib_audio_pcm_stream_flush
#undef lib_audio_pcm_stream_wait_writable
#undef lib_audio_pcm_stream_cancel_wait
#undef lib_audio_pcm_stream_destroy
#undef lib_audio_pcm_stream_create
#undef lib_audio_pcm_stream_enqueue
#undef base_sync_mutex_unlock
#undef base_sync_mutex_lock
#undef base_sync_mutex_destroy
#undef base_sync_mutex_create

static void test_request_stop(void)
{ softpc_speaker_write_request(0u, 0u); }

int main(void)
{
    unsigned finite;
    initialization_step = stream_create_step = task_create_step = 0u;
    event_create_count = 0u;
    scenario = 0;
    clears = flushes = enqueues = waits = writable_waits = 0u;
    assert(softpc_platform_audio_start() == LIB_STATUS_OK);
    assert(stream_create_step != 0u && stream_create_step < task_create_step);
    assert(enqueues == 0u && flushes == 0u);
    softpc_speaker_task = NULL;
    softpc_speaker_wake = NULL;
    softpc_speaker_request_lock = NULL;
    softpc_speaker_stream = NULL;

    softpc_speaker_wake = (base_sync_event *)2;
    softpc_speaker_request_lock = (base_sync_mutex *)1;
    softpc_speaker_stream = (lib_audio_pcm_stream *)1;
    softpc_speaker_request.frequency = 440u;
    softpc_speaker_request.duration = INFINITE;
    softpc_speaker_request.generation = 1u;

    scenario = 0;
    clears = flushes = enqueues = waits = writable_waits = 0u;
    last_frame_count = 0u;
    softpc_speaker_worker(NULL, NULL);
    assert(enqueues == 5u && clears == 0u && flushes == 0u && waits == 1u);
    assert(reports == 1u && reported == LIB_STATUS_IO_ERROR);

    scenario = 1;
    clears = flushes = enqueues = waits = writable_waits = 0u;
    last_frame_count = 0u;
    softpc_speaker_request.frequency = 440u;
    softpc_speaker_request.duration = INFINITE;
    ++softpc_speaker_request.generation;
    softpc_speaker_worker(NULL, NULL);
    assert(enqueues == 1u && clears == 0u && flushes == 0u && waits == 1u);
    assert(reports == 2u && reported == LIB_STATUS_IO_ERROR);

    scenario = 2;
    clears = flushes = enqueues = waits = writable_waits = 0u;
    last_frame_count = 0u;
    softpc_speaker_request.frequency = 440u;
    softpc_speaker_request.duration = INFINITE;
    ++softpc_speaker_request.generation;
    softpc_speaker_worker(NULL, NULL);
    assert(enqueues == 2u && clears == 0u && flushes == 0u && waits == 1u &&
        first_sample[0] == 12000 && first_sample[1] == -12000);
    assert(reports == 3u && reported == LIB_STATUS_IO_ERROR);

    scenario = 0;
    clears = flushes = enqueues = waits = writable_waits = 0u;
    last_frame_count = 0u;
    signals = 0u;
    softpc_standalone_audio_set_tone(100u, 1u);
    assert(softpc_speaker_request.frequency == 100u &&
        softpc_speaker_request.duration == 1u && signals == 1u);
    softpc_speaker_worker(NULL, NULL);
    assert(enqueues == 1u && last_frame_count == 48u && clears == 0u &&
        flushes == 1u && waits == 2u);

    scenario = 3;
    clears = flushes = enqueues = waits = writable_waits = 0u;
    softpc_speaker_request.frequency = 440u;
    softpc_speaker_request.duration = INFINITE;
    ++softpc_speaker_request.generation;
    softpc_speaker_worker(NULL, NULL);
    assert(enqueues == 1u && clears == 0u && flushes == 1u && waits == 2u);

    /* A PPI start and its following gate-off can occur before a new worker
       has run.  The onset must still reach the existing PCM producer once. */
    scenario = 0;
    clears = flushes = enqueues = waits = writable_waits = 0u;
    softpc_speaker_request.frequency = 0u;
    softpc_speaker_request.duration = 0u;
    softpc_speaker_onset_pending = LIB_FALSE;
    softpc_standalone_audio_set_tone(220u, INFINITE);
    softpc_standalone_audio_set_tone(0u, 0u);
    softpc_standalone_audio_set_tone(440u, INFINITE);
    assert(softpc_speaker_onset.frequency == 440u);
    softpc_standalone_audio_set_tone(0u, 0u);
    softpc_speaker_worker(NULL, NULL);
    assert(enqueues == 1u && clears == 0u && flushes == 1u && waits == 2u);

    /* A PPI gate-off can arrive while the producer is waiting for an Audio
       FIFO slot.  It must end the current continuous tone rather than let
       the stale request synthesize another block after that wait. */
    scenario = 4;
    clears = flushes = enqueues = waits = writable_waits = 0u;
    softpc_speaker_request.frequency = 440u;
    softpc_speaker_request.duration = INFINITE;
    ++softpc_speaker_request.generation;
    softpc_speaker_onset_pending = LIB_FALSE;
    softpc_speaker_worker(NULL, NULL);
    assert(enqueues == 5u && clears == 0u && flushes == 1u &&
        writable_waits == 1u && waits == 2u);

    /* A finite onset must drain the already queued continuous request. */
    scenario = 5;
    clears = flushes = enqueues = waits = writable_waits = 0u;
    softpc_speaker_request.frequency = 0u;
    softpc_speaker_request.duration = 0u;
    softpc_speaker_onset_pending = LIB_FALSE;
    softpc_standalone_audio_set_tone(220u, 1u);
    softpc_standalone_audio_set_tone(440u, INFINITE);
    softpc_speaker_worker(NULL, NULL);
    assert(enqueues == 2u && flushes == 1u && clears == 0u && waits == 2u);

    /* Ordinary guest speaker-off must not erase an unheard onset. */
    scenario = 0;
    clears = flushes = enqueues = waits = writable_waits = 0u;
    softpc_speaker_request.frequency = 0u;
    softpc_speaker_onset_pending = LIB_FALSE;
    host_timer2_waveform(0, 1360u, 1360u, 0, 1);
    host_enable_timer2_sound();
    host_disable_timer2_sound();
    softpc_speaker_worker(NULL, NULL);
    assert(enqueues == 1u && flushes == 1u && waits == 2u);

    /* Cold/guest reset discards presentation requests from the old run. */
    clears = flushes = enqueues = waits = writable_waits = 0u;
    softpc_standalone_audio_set_tone(440u, INFINITE);
    softpc_platform_audio_reset();
    softpc_speaker_worker(NULL, NULL);
    assert(enqueues == 0u && flushes == 1u && waits == 2u);

    assert(reports == 3u); /* Successful tones and normal cancellation are quiet. */
    for (fault = 1; fault <= 4; ++fault) {
        for (finite = 0u; finite < 2u; ++finite) {
            clears = flushes = enqueues = waits = writable_waits = reports = 0u;
            scenario = 0;
            cancelled = fault == 4;
            softpc_speaker_request = (softpc_speaker_tone){440u,
                finite ? 1000u : INFINITE, 1u};
            if (fault == 1) {
                /* Both a finite tail and continuous gate-off must check flush. */
                if (finite) softpc_speaker_request.duration = 1u;
                else scenario = 3;
            }
            softpc_speaker_onset_pending = LIB_FALSE;
            softpc_speaker_worker(NULL, NULL);
            assert(reports == (fault == 4 ? 0u : 1u));
            if (reports) assert(reported == LIB_STATUS_IO_ERROR);
            assert(waits == 1u && softpc_speaker_request.frequency == 0u);
        }
    }
    /* A silent gate-off has the same checked flush path. */
    fault = 1;
    reports = waits = 0u;
    softpc_speaker_worker(NULL, NULL);
    assert(reports == 1u && waits == 1u);
    /* INVALID_STATE without cancellation is a real failure, not a shutdown. */
    fault = 4;
    cancelled = LIB_FALSE;
    reports = waits = enqueues = 0u;
    softpc_speaker_request = (softpc_speaker_tone){440u, INFINITE, 1u};
    softpc_speaker_worker(NULL, NULL);
    assert(reports == 1u && reported == LIB_STATUS_INVALID_STATE);
    fault = 0;

    softpc_speaker_task = (base_sync_task *)&task_storage;
    softpc_speaker_wake = (base_sync_event *)2;
    softpc_speaker_request_lock = (base_sync_mutex *)1;
    softpc_speaker_stream = (lib_audio_pcm_stream *)1;
    shutdown_failure = 1;
    cancel_waits = task_destroys = stream_destroys = signals = 0u;
    assert(softpc_platform_audio_shutdown() == LIB_STATUS_IO_ERROR);
    assert(softpc_speaker_task != NULL && softpc_speaker_stream != NULL &&
        task_destroys == 1u && stream_destroys == 0u);
    shutdown_failure = 0;
    assert(softpc_platform_audio_shutdown() == LIB_STATUS_OK);
    assert(softpc_speaker_task == NULL && softpc_speaker_stream == NULL &&
        task_destroys == 2u && stream_destroys == 1u && signals == 0u);
    return 0;
}
