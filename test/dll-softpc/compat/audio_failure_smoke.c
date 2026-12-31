#include "mirror_types_interface.h"

#include <assert.h>

#include "lib/types/text_interface.h"
#include "lib/base/sync_interface.h"
#include "lib/audio/pcm/stream_interface.h"
#include "lib/types/file_interface.h"

static unsigned dll_softpc_compat_test_reports;
static lib_status dll_softpc_compat_test_reported;
static lib_bool dll_softpc_compat_test_cancelled;
static enum { DLL_SOFTPC_COMPAT_TEST_NO_FAULT, DLL_SOFTPC_COMPAT_TEST_FLUSH_ERROR, DLL_SOFTPC_COMPAT_TEST_WAIT_ERROR, DLL_SOFTPC_COMPAT_TEST_RESET_ERROR, DLL_SOFTPC_COMPAT_TEST_INVALID_WRITABLE } dll_softpc_compat_test_fault;
enum dll_softpc_compat_test_enqueue_scenario {
    DLL_SOFTPC_COMPAT_TEST_NORMAL, DLL_SOFTPC_COMPAT_TEST_QUERY_ERROR, DLL_SOFTPC_COMPAT_TEST_ENQUEUE_ERROR, DLL_SOFTPC_COMPAT_TEST_PARTIAL_ERROR, DLL_SOFTPC_COMPAT_TEST_STOP_ON_ENQUEUE, DLL_SOFTPC_COMPAT_TEST_STOP_ON_WAIT, DLL_SOFTPC_COMPAT_TEST_FINITE_ONSET
};
static enum dll_softpc_compat_test_enqueue_scenario dll_softpc_compat_test_scenario;

static int dll_softpc_compat_test_fake_report(lib_c_file *file, const char *format, ...)
{
    lib_c_va_list arguments;
    assert(file == lib_c_stderr);
    assert(lib_text_compare(format, "SoftPC audio output failed: %d\n") == 0);
    lib_c_va_start(arguments, format);
    dll_softpc_compat_test_reported = (lib_status)va_arg(arguments, int);
    lib_c_va_end(arguments);
    ++dll_softpc_compat_test_reports;
    return 0;
}

static lib_bool dll_softpc_compat_test_fake_task_cancelled(const lib_base_sync_task *task)
{ (void)task; return dll_softpc_compat_test_cancelled; }

static lib_status dll_softpc_compat_test_fake_request_cancel(lib_base_sync_task *task)
{ assert(task != NULL); dll_softpc_compat_test_cancelled = LIB_TRUE; return LIB_STATUS_OK; }

static unsigned dll_softpc_compat_test_clears;
static unsigned dll_softpc_compat_test_flushes;
static unsigned dll_softpc_compat_test_enqueues;
static unsigned dll_softpc_compat_test_waits;
static unsigned dll_softpc_compat_test_writable_waits;
static unsigned dll_softpc_compat_test_initialization_step;
static unsigned dll_softpc_compat_test_event_create_count;
static unsigned dll_softpc_compat_test_stream_create_step;
static unsigned dll_softpc_compat_test_task_create_step;
static unsigned dll_softpc_compat_test_signals;
static unsigned dll_softpc_compat_test_cancel_waits;
static unsigned dll_softpc_compat_test_task_destroys;
static unsigned dll_softpc_compat_test_stream_destroys;
static int dll_softpc_compat_test_shutdown_failure;
static lib_u32 dll_softpc_compat_test_last_frame_count;
static lib_i16 dll_softpc_compat_test_first_sample[2];
static char dll_softpc_compat_test_event_storage;
static char dll_softpc_compat_test_task_storage;
static lib_base_sync_event *dll_softpc_compat_test_created_event;
static void dll_softpc_compat_test_request_stop(void);

static lib_status dll_softpc_compat_test_fake_stream_create(const lib_audio_pcm_stream_options *options,
    lib_audio_pcm_stream **stream)
{
    assert(options->sample_rate == 48000u && options->channel_count == 1u);
    assert(stream != NULL && *stream == NULL);
    dll_softpc_compat_test_stream_create_step = ++dll_softpc_compat_test_initialization_step;
    *stream = (lib_audio_pcm_stream *)1;
    return LIB_STATUS_OK;
}

static lib_status dll_softpc_compat_test_fake_event_create(lib_base_sync_event_mode mode,
    lib_base_sync_event **event)
{
    assert(mode == LIB_BASE_SYNC_EVENT_MANUAL_RESET);
    assert(event != NULL);
    assert(dll_softpc_compat_test_event_create_count < 1u);
    *event = (lib_base_sync_event *)&dll_softpc_compat_test_event_storage;
    dll_softpc_compat_test_created_event = *event;
    ++dll_softpc_compat_test_event_create_count;
    return LIB_STATUS_OK;
}

static lib_status dll_softpc_compat_test_fake_mutex_create(lib_base_sync_mutex **mutex)
{
    assert(mutex != NULL);
    *mutex = (lib_base_sync_mutex *)1;
    return LIB_STATUS_OK;
}

static void dll_softpc_compat_test_fake_mutex_destroy(lib_base_sync_mutex *mutex)
{
    assert(mutex == NULL || mutex == (lib_base_sync_mutex *)1);
}

static void dll_softpc_compat_test_fake_mutex_lock(lib_base_sync_mutex *mutex)
{
    assert(mutex == (lib_base_sync_mutex *)1);
}

static void dll_softpc_compat_test_fake_mutex_unlock(lib_base_sync_mutex *mutex)
{
    assert(mutex == (lib_base_sync_mutex *)1);
}

static lib_status dll_softpc_compat_test_fake_task_create(lib_base_sync_task_entry function, void *context,
    lib_base_sync_task **task)
{
    assert(function != NULL && context == NULL && task != NULL);
    dll_softpc_compat_test_task_create_step = ++dll_softpc_compat_test_initialization_step;
    *task = (lib_base_sync_task *)&dll_softpc_compat_test_task_storage;
    return LIB_STATUS_OK;
}

static lib_status dll_softpc_compat_test_fake_task_destroy(lib_base_sync_task *task)
{
    assert(task == (lib_base_sync_task *)&dll_softpc_compat_test_task_storage);
    assert(dll_softpc_compat_test_cancelled && dll_softpc_compat_test_cancel_waits == dll_softpc_compat_test_task_destroys + 1u);
    ++dll_softpc_compat_test_task_destroys;
    return dll_softpc_compat_test_shutdown_failure ? LIB_STATUS_IO_ERROR : LIB_STATUS_OK;
}

static lib_status dll_softpc_compat_test_fake_stream_destroy(lib_audio_pcm_stream **stream)
{
    assert(stream != NULL && *stream == (lib_audio_pcm_stream *)1);
    ++dll_softpc_compat_test_stream_destroys;
    *stream = NULL;
    return LIB_STATUS_OK;
}

static void dll_softpc_compat_test_fake_event_destroy(lib_base_sync_event *event)
{
    assert(event == NULL || event == dll_softpc_compat_test_created_event);
}

static lib_status dll_softpc_compat_test_fake_enqueue(lib_audio_pcm_stream *stream, const lib_i16 *samples,
    lib_u32 frames, lib_u32 *accepted)
{
    (void)stream;
    assert(samples != NULL && frames <= 512u);
    if (!frames) {
        assert(dll_softpc_compat_test_scenario == DLL_SOFTPC_COMPAT_TEST_STOP_ON_WAIT);
        *accepted = 0u;
        return LIB_STATUS_OK;
    }
    dll_softpc_compat_test_last_frame_count = frames;
    ++dll_softpc_compat_test_enqueues;
    if (dll_softpc_compat_test_enqueues <= 2u) dll_softpc_compat_test_first_sample[dll_softpc_compat_test_enqueues - 1u] = samples[0];
    if (dll_softpc_compat_test_scenario == DLL_SOFTPC_COMPAT_TEST_STOP_ON_ENQUEUE && dll_softpc_compat_test_enqueues == 1u) dll_softpc_compat_test_request_stop();
    if (dll_softpc_compat_test_scenario == DLL_SOFTPC_COMPAT_TEST_FINITE_ONSET) {
        assert(frames == (dll_softpc_compat_test_enqueues == 1u ? 48u : 512u));
        if (dll_softpc_compat_test_enqueues == 2u) dll_softpc_compat_test_request_stop();
    }
    if (dll_softpc_compat_test_scenario == DLL_SOFTPC_COMPAT_TEST_PARTIAL_ERROR && dll_softpc_compat_test_enqueues == 1u) {
        assert(frames == 75u);
        *accepted = 60u;
        return LIB_STATUS_OK;
    }
    if (dll_softpc_compat_test_scenario == DLL_SOFTPC_COMPAT_TEST_ENQUEUE_ERROR || dll_softpc_compat_test_scenario == DLL_SOFTPC_COMPAT_TEST_PARTIAL_ERROR) {
        *accepted = 0u;
        return LIB_STATUS_IO_ERROR;
    }
    if (dll_softpc_compat_test_enqueues > 4u) {
        *accepted = 0u;
        return LIB_STATUS_LIMIT_EXCEEDED;
    }
    *accepted = frames;
    return LIB_STATUS_OK;
}

static lib_status dll_softpc_compat_test_fake_flush(lib_audio_pcm_stream *stream)
{
    assert(stream == (lib_audio_pcm_stream *)1);
    ++dll_softpc_compat_test_flushes;
    return dll_softpc_compat_test_fault == DLL_SOFTPC_COMPAT_TEST_FLUSH_ERROR ? LIB_STATUS_IO_ERROR : LIB_STATUS_OK;
}

static lib_status dll_softpc_compat_test_fake_clear(lib_audio_pcm_stream *stream)
{
    assert(stream == (lib_audio_pcm_stream *)1);
    ++dll_softpc_compat_test_clears;
    return LIB_STATUS_OK;
}

static lib_status dll_softpc_compat_test_fake_wait_writable(lib_audio_pcm_stream *stream)
{
    assert(stream == (lib_audio_pcm_stream *)1);
    ++dll_softpc_compat_test_writable_waits;
    if (dll_softpc_compat_test_fault == DLL_SOFTPC_COMPAT_TEST_INVALID_WRITABLE) return LIB_STATUS_INVALID_STATE;
    if (dll_softpc_compat_test_scenario == DLL_SOFTPC_COMPAT_TEST_STOP_ON_WAIT && dll_softpc_compat_test_writable_waits == 1u) {
        dll_softpc_compat_test_request_stop();
        return LIB_STATUS_OK;
    }
    if (dll_softpc_compat_test_scenario == DLL_SOFTPC_COMPAT_TEST_PARTIAL_ERROR && dll_softpc_compat_test_writable_waits == 1u) return LIB_STATUS_OK;
    return LIB_STATUS_IO_ERROR;
}

static lib_status dll_softpc_compat_test_fake_cancel_wait(lib_audio_pcm_stream *stream)
{
    assert(stream == (lib_audio_pcm_stream *)1 && dll_softpc_compat_test_cancelled);
    ++dll_softpc_compat_test_cancel_waits;
    return LIB_STATUS_OK;
}

static lib_base_sync_wait_result dll_softpc_compat_test_fake_wait(lib_base_sync_event *const *events,
    lib_u32 count, const lib_base_sync_task *task, lib_u32 timeout, lib_u32 *index)
{
    assert(events != NULL && events[0] == dll_softpc_compat_test_created_event);
    (void)task;
    assert(count == 1u && index == NULL);
    ++dll_softpc_compat_test_waits;
    if (dll_softpc_compat_test_fault == DLL_SOFTPC_COMPAT_TEST_WAIT_ERROR) return LIB_BASE_SYNC_WAIT_FAULT;
    assert(timeout == LIB_UINT32_MAX);
    return dll_softpc_compat_test_waits == 1u ? LIB_BASE_SYNC_WAIT_SIGNALED : LIB_BASE_SYNC_WAIT_CANCELLED;
}

static lib_status dll_softpc_compat_test_fake_reset(lib_base_sync_event *event)
{
    assert(event == dll_softpc_compat_test_created_event);
    return dll_softpc_compat_test_fault == DLL_SOFTPC_COMPAT_TEST_RESET_ERROR ? LIB_STATUS_IO_ERROR : LIB_STATUS_OK;
}

static lib_status dll_softpc_compat_test_fake_signal(lib_base_sync_event *event)
{
    assert(event == dll_softpc_compat_test_created_event);
    ++dll_softpc_compat_test_signals;
    return LIB_STATUS_OK;
}

static lib_status dll_softpc_compat_test_fake_query(lib_audio_pcm_stream *stream, lib_u32 *queued, lib_u32 *writable)
{
    assert(stream == (lib_audio_pcm_stream *)1);
    if (dll_softpc_compat_test_scenario == DLL_SOFTPC_COMPAT_TEST_QUERY_ERROR) return LIB_STATUS_IO_ERROR;
    *writable = dll_softpc_compat_test_scenario == DLL_SOFTPC_COMPAT_TEST_PARTIAL_ERROR && !dll_softpc_compat_test_enqueues ? 75u : 4096u;
    if (dll_softpc_compat_test_scenario == DLL_SOFTPC_COMPAT_TEST_STOP_ON_WAIT && dll_softpc_compat_test_enqueues == 4u) *writable = 0u;
    *queued = 4096u - *writable;
    return LIB_STATUS_OK;
}

#define lib_audio_pcm_stream_query dll_softpc_compat_test_fake_query
#define lib_audio_pcm_stream_enqueue dll_softpc_compat_test_fake_enqueue
#define lib_audio_pcm_stream_create dll_softpc_compat_test_fake_stream_create
#define lib_audio_pcm_stream_clear dll_softpc_compat_test_fake_clear
#define lib_audio_pcm_stream_flush dll_softpc_compat_test_fake_flush
#define lib_audio_pcm_stream_wait_writable dll_softpc_compat_test_fake_wait_writable
#define lib_audio_pcm_stream_cancel_wait dll_softpc_compat_test_fake_cancel_wait
#define lib_audio_pcm_stream_destroy dll_softpc_compat_test_fake_stream_destroy
#define lib_base_sync_mutex_create dll_softpc_compat_test_fake_mutex_create
#define lib_base_sync_mutex_destroy dll_softpc_compat_test_fake_mutex_destroy
#define lib_base_sync_mutex_lock dll_softpc_compat_test_fake_mutex_lock
#define lib_base_sync_mutex_unlock dll_softpc_compat_test_fake_mutex_unlock
#define lib_base_sync_event_create dll_softpc_compat_test_fake_event_create
#define lib_base_sync_task_create dll_softpc_compat_test_fake_task_create
#define lib_base_sync_task_destroy dll_softpc_compat_test_fake_task_destroy
#define lib_base_sync_wait_any dll_softpc_compat_test_fake_wait
#define lib_base_sync_event_reset dll_softpc_compat_test_fake_reset
#define lib_base_sync_event_signal dll_softpc_compat_test_fake_signal
#define lib_base_sync_event_destroy dll_softpc_compat_test_fake_event_destroy
#define lib_base_sync_task_cancelled dll_softpc_compat_test_fake_task_cancelled
#define lib_base_sync_task_request_cancel dll_softpc_compat_test_fake_request_cancel
#undef lib_c_fprintf
#define lib_c_fprintf dll_softpc_compat_test_fake_report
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

static void dll_softpc_compat_test_request_stop(void)
{ softpc_standalone_audio_set_tone(0u, 0u); }

static void dll_softpc_compat_test_begin_scenario(enum dll_softpc_compat_test_enqueue_scenario mode)
{
    dll_softpc_compat_test_scenario = mode;
    dll_softpc_compat_speaker.request = dll_softpc_compat_speaker.onset = (dll_softpc_compat_speaker_tone){0};
    dll_softpc_compat_test_clears = dll_softpc_compat_test_flushes = dll_softpc_compat_test_enqueues = dll_softpc_compat_test_waits = dll_softpc_compat_test_writable_waits = dll_softpc_compat_test_last_frame_count = 0u;
}

static void dll_softpc_compat_test_continuous_tone(enum dll_softpc_compat_test_enqueue_scenario mode)
{
    dll_softpc_compat_test_begin_scenario(mode);
    dll_softpc_compat_speaker.request.frequency = 440u;
    dll_softpc_compat_speaker.request.duration = INFINITE;
    ++dll_softpc_compat_speaker.request.generation;
    dll_softpc_compat_speaker_worker(NULL, NULL);
}

static void dll_softpc_compat_test_check_stream_failures(void)
{
    lib_u32 phase = 1u, accepted;
    dll_softpc_compat_test_begin_scenario(DLL_SOFTPC_COMPAT_TEST_QUERY_ERROR);
    assert(dll_softpc_compat_speaker_submit(dll_softpc_compat_speaker.stream, 440u, 512u, &phase, &accepted) == LIB_STATUS_IO_ERROR);
    assert(!dll_softpc_compat_test_enqueues && phase == 1u);
    dll_softpc_compat_test_continuous_tone(DLL_SOFTPC_COMPAT_TEST_NORMAL);
    assert(dll_softpc_compat_test_enqueues == 5u && dll_softpc_compat_test_clears == 0u && dll_softpc_compat_test_flushes == 0u && dll_softpc_compat_test_waits == 1u);
    assert(dll_softpc_compat_test_reports == 1u && dll_softpc_compat_test_reported == LIB_STATUS_IO_ERROR);

    dll_softpc_compat_test_continuous_tone(DLL_SOFTPC_COMPAT_TEST_ENQUEUE_ERROR);
    assert(dll_softpc_compat_test_enqueues == 1u && dll_softpc_compat_test_clears == 0u && dll_softpc_compat_test_flushes == 0u && dll_softpc_compat_test_waits == 1u);
    assert(dll_softpc_compat_test_reports == 2u && dll_softpc_compat_test_reported == LIB_STATUS_IO_ERROR);

    dll_softpc_compat_test_continuous_tone(DLL_SOFTPC_COMPAT_TEST_PARTIAL_ERROR);
    assert(dll_softpc_compat_test_enqueues == 2u && dll_softpc_compat_test_clears == 0u && dll_softpc_compat_test_flushes == 0u && dll_softpc_compat_test_waits == 1u &&
        dll_softpc_compat_test_first_sample[0] == 12000 && dll_softpc_compat_test_first_sample[1] == -12000);
    assert(dll_softpc_compat_test_reports == 3u && dll_softpc_compat_test_reported == LIB_STATUS_IO_ERROR);
}

static void dll_softpc_compat_test_check_pending_onset(void)
{
    /* A PPI start and its following gate-off can occur before a new worker
       has run.  The onset must still reach the existing PCM producer once. */
    dll_softpc_compat_test_begin_scenario(DLL_SOFTPC_COMPAT_TEST_NORMAL);
    softpc_standalone_audio_set_tone(220u, INFINITE);
    softpc_standalone_audio_set_tone(0u, 0u);
    softpc_standalone_audio_set_tone(440u, INFINITE);
    assert(dll_softpc_compat_speaker.onset.frequency == 440u);
    softpc_standalone_audio_set_tone(0u, 0u);
    dll_softpc_compat_speaker_worker(NULL, NULL);
    assert(dll_softpc_compat_test_enqueues == 1u && dll_softpc_compat_test_clears == 0u && dll_softpc_compat_test_flushes == 1u && dll_softpc_compat_test_waits == 2u);
}

static void dll_softpc_compat_test_check_tone_transitions(void)
{
    dll_softpc_compat_test_begin_scenario(DLL_SOFTPC_COMPAT_TEST_NORMAL);
    dll_softpc_compat_test_signals = 0u;
    softpc_standalone_audio_set_tone(100u, 1u);
    assert(dll_softpc_compat_speaker.request.frequency == 100u &&
        dll_softpc_compat_speaker.request.duration == 1u && dll_softpc_compat_test_signals == 1u);
    dll_softpc_compat_speaker_worker(NULL, NULL);
    assert(dll_softpc_compat_test_enqueues == 1u && dll_softpc_compat_test_last_frame_count == 48u && dll_softpc_compat_test_clears == 0u &&
        dll_softpc_compat_test_flushes == 1u && dll_softpc_compat_test_waits == 2u);

    dll_softpc_compat_test_continuous_tone(DLL_SOFTPC_COMPAT_TEST_STOP_ON_ENQUEUE);
    assert(dll_softpc_compat_test_enqueues == 1u && dll_softpc_compat_test_clears == 0u && dll_softpc_compat_test_flushes == 1u && dll_softpc_compat_test_waits == 2u);

    dll_softpc_compat_test_check_pending_onset();

    /* A PPI gate-off can arrive while the producer is waiting for an Audio
       FIFO slot.  It must end the current continuous tone rather than let
       the stale request synthesize another block after that wait. */
    dll_softpc_compat_test_continuous_tone(DLL_SOFTPC_COMPAT_TEST_STOP_ON_WAIT);
    assert(dll_softpc_compat_test_enqueues == 4u && dll_softpc_compat_test_clears == 0u && dll_softpc_compat_test_flushes == 1u &&
        dll_softpc_compat_test_writable_waits == 1u && dll_softpc_compat_test_waits == 2u);

    /* A finite onset must drain the already queued continuous request. */
    dll_softpc_compat_test_begin_scenario(DLL_SOFTPC_COMPAT_TEST_FINITE_ONSET);
    softpc_standalone_audio_set_tone(220u, 1u);
    softpc_standalone_audio_set_tone(440u, INFINITE);
    dll_softpc_compat_speaker_worker(NULL, NULL);
    assert(dll_softpc_compat_test_enqueues == 2u && dll_softpc_compat_test_flushes == 1u && dll_softpc_compat_test_clears == 0u && dll_softpc_compat_test_waits == 2u);

    /* Ordinary guest speaker-off must not erase an unheard onset. */
    dll_softpc_compat_test_begin_scenario(DLL_SOFTPC_COMPAT_TEST_NORMAL);
    host_timer2_waveform(0, 1360u, 1360u, 0, 1);
    host_enable_timer2_sound();
    host_disable_timer2_sound();
    dll_softpc_compat_speaker_worker(NULL, NULL);
    assert(dll_softpc_compat_test_enqueues == 1u && dll_softpc_compat_test_flushes == 1u && dll_softpc_compat_test_waits == 2u);

    /* Cold/guest reset discards presentation requests from the old run. */
    dll_softpc_compat_test_begin_scenario(DLL_SOFTPC_COMPAT_TEST_NORMAL);
    softpc_standalone_audio_set_tone(440u, INFINITE);
    dll_softpc_compat_platform_audio_reset();
    dll_softpc_compat_speaker_worker(NULL, NULL);
    assert(dll_softpc_compat_test_enqueues == 0u && dll_softpc_compat_test_flushes == 1u && dll_softpc_compat_test_waits == 2u);

    assert(dll_softpc_compat_test_reports == 3u); /* Successful tones and normal cancellation are quiet. */
}

static void dll_softpc_compat_test_check_worker_faults(void)
{
    unsigned finite;
    for (dll_softpc_compat_test_fault = DLL_SOFTPC_COMPAT_TEST_FLUSH_ERROR; dll_softpc_compat_test_fault <= DLL_SOFTPC_COMPAT_TEST_INVALID_WRITABLE; ++dll_softpc_compat_test_fault) {
        for (finite = 0u; finite < 2u; ++finite) {
            dll_softpc_compat_test_begin_scenario(DLL_SOFTPC_COMPAT_TEST_NORMAL);
            dll_softpc_compat_test_reports = 0u;
            dll_softpc_compat_test_cancelled = dll_softpc_compat_test_fault == DLL_SOFTPC_COMPAT_TEST_INVALID_WRITABLE;
            dll_softpc_compat_speaker.request = (dll_softpc_compat_speaker_tone){440u,
                finite ? 1000u : INFINITE, 1u};
            if (dll_softpc_compat_test_fault == DLL_SOFTPC_COMPAT_TEST_FLUSH_ERROR) {
                /* Both a finite tail and continuous gate-off must check flush. */
                if (finite) dll_softpc_compat_speaker.request.duration = 1u;
                else dll_softpc_compat_test_scenario = DLL_SOFTPC_COMPAT_TEST_STOP_ON_ENQUEUE;
            }
            dll_softpc_compat_speaker_worker(NULL, NULL);
            assert(dll_softpc_compat_test_reports == (dll_softpc_compat_test_fault == DLL_SOFTPC_COMPAT_TEST_INVALID_WRITABLE ? 0u : 1u));
            if (dll_softpc_compat_test_reports) assert(dll_softpc_compat_test_reported == LIB_STATUS_IO_ERROR);
            assert(dll_softpc_compat_test_waits == 1u && dll_softpc_compat_speaker.request.frequency == 0u);
        }
    }
    /* A silent gate-off has the same checked flush path. */
    dll_softpc_compat_test_fault = DLL_SOFTPC_COMPAT_TEST_FLUSH_ERROR;
    dll_softpc_compat_test_reports = dll_softpc_compat_test_waits = 0u;
    dll_softpc_compat_speaker_worker(NULL, NULL);
    assert(dll_softpc_compat_test_reports == 1u && dll_softpc_compat_test_waits == 1u);
    /* INVALID_STATE without cancellation is a real failure, not a shutdown. */
    dll_softpc_compat_test_fault = DLL_SOFTPC_COMPAT_TEST_INVALID_WRITABLE;
    dll_softpc_compat_test_cancelled = LIB_FALSE;
    dll_softpc_compat_test_reports = dll_softpc_compat_test_waits = dll_softpc_compat_test_enqueues = 0u;
    dll_softpc_compat_speaker.request = (dll_softpc_compat_speaker_tone){440u, INFINITE, 1u};
    dll_softpc_compat_speaker_worker(NULL, NULL);
    assert(dll_softpc_compat_test_reports == 1u && dll_softpc_compat_test_reported == LIB_STATUS_INVALID_STATE);
    dll_softpc_compat_test_fault = DLL_SOFTPC_COMPAT_TEST_NO_FAULT;
}

int main(void)
{
    assert(dll_softpc_compat_platform_audio_start() == LIB_STATUS_OK);
    assert(dll_softpc_compat_test_stream_create_step != 0u && dll_softpc_compat_test_stream_create_step < dll_softpc_compat_test_task_create_step);
    assert(dll_softpc_compat_test_enqueues == 0u && dll_softpc_compat_test_flushes == 0u);
    dll_softpc_compat_test_check_stream_failures();
    dll_softpc_compat_test_check_tone_transitions();
    dll_softpc_compat_test_check_worker_faults();

    dll_softpc_compat_test_shutdown_failure = 1;
    dll_softpc_compat_test_cancel_waits = dll_softpc_compat_test_task_destroys = dll_softpc_compat_test_stream_destroys = dll_softpc_compat_test_signals = 0u;
    assert(dll_softpc_compat_platform_audio_shutdown() == LIB_STATUS_IO_ERROR);
    assert(dll_softpc_compat_speaker.task != NULL && dll_softpc_compat_speaker.stream != NULL &&
        dll_softpc_compat_test_task_destroys == 1u && dll_softpc_compat_test_stream_destroys == 0u);
    dll_softpc_compat_test_shutdown_failure = 0;
    assert(dll_softpc_compat_platform_audio_shutdown() == LIB_STATUS_OK);
    assert(dll_softpc_compat_speaker.task == NULL && dll_softpc_compat_speaker.stream == NULL &&
        dll_softpc_compat_test_task_destroys == 2u && dll_softpc_compat_test_stream_destroys == 1u && dll_softpc_compat_test_signals == 0u);
    return 0;
}
