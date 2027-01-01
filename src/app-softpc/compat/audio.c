#include "mirror_types_interface.h"
#include "host_def.h"
#include "audio_interface.h"
#include "speaker_port_interface.h"
#include "timer.h"
#include "lib/base/clock_interface.h"
#include "lib/base/sync_interface.h"
#include "lib/audio/pcm/stream_interface.h"
#include "lib/types/file_interface.h"
#include <stdio.h>

/* Standalone audio is only a presentation sink.  nt_sound.c owns the
   original PPI/Timer2 state transitions and requests a frequency here. */
ULONG GetPerfCounter(VOID)
{
    lib_u64 milliseconds = 0u;
    if (lib_base_clock_milliseconds(&milliseconds) != LIB_STATUS_OK) return 0u;
    return (ULONG)(milliseconds * 10u);
}

/* The original PPI callbacks enable the speaker route. PIT waveform
   notifications already express the timer gate and counting mode. */
void host_enable_timer2_sound(void)
{
    HostPpiState(3u);
}

void host_disable_timer2_sound(void)
{
    HostPpiState(0u);
}

#define APP_SOFTPC_COMPAT_SPEAKER_MIN_HZ 10ul
#define APP_SOFTPC_COMPAT_SPEAKER_MAX_HZ 20000ul
#define APP_SOFTPC_COMPAT_SPEAKER_SAMPLE_RATE 48000u
#define APP_SOFTPC_COMPAT_SPEAKER_BLOCK_FRAMES 512u

typedef struct app_softpc_compat_speaker_tone {
    ULONG frequency;
    ULONG duration;
    lib_u32 generation;
} app_softpc_compat_speaker_tone;

static struct {
    lib_base_sync_event *wake;
    lib_base_sync_task *task;
    lib_base_sync_mutex *lock;
    lib_audio_pcm_stream *stream;
    app_softpc_compat_speaker_tone request;
    app_softpc_compat_speaker_tone onset;
} app_softpc_compat_speaker;

/* Preserve one audible edge across a gate-off before the worker wakes.
 * Reset and shutdown, unlike ordinary gate-off, discard that edge. */
void softpc_standalone_audio_set_tone(ULONG frequency, ULONG duration)
{
    if (app_softpc_compat_speaker.lock == NULL) return;
    if (frequency < APP_SOFTPC_COMPAT_SPEAKER_MIN_HZ || frequency > APP_SOFTPC_COMPAT_SPEAKER_MAX_HZ)
        frequency = duration = 0u;
    lib_base_sync_mutex_lock(app_softpc_compat_speaker.lock);
    app_softpc_compat_speaker_tone next = {frequency, duration, app_softpc_compat_speaker.request.generation + 1u};
    if (frequency != 0u && app_softpc_compat_speaker.request.frequency == 0u)
        app_softpc_compat_speaker.onset = next;
    app_softpc_compat_speaker.request = next;
    lib_base_sync_mutex_unlock(app_softpc_compat_speaker.lock);
    lib_base_sync_event_signal(app_softpc_compat_speaker.wake);
}

static void app_softpc_compat_speaker_stop_request(void)
{
    lib_base_sync_mutex_lock(app_softpc_compat_speaker.lock);
    app_softpc_compat_speaker.request = (app_softpc_compat_speaker_tone){0u, 0u, app_softpc_compat_speaker.request.generation + 1u};
    app_softpc_compat_speaker.onset = (app_softpc_compat_speaker_tone){0};
    lib_base_sync_mutex_unlock(app_softpc_compat_speaker.lock);
}

void app_softpc_compat_platform_audio_reset(void)
{
    HostPpiState(0u);
    if (app_softpc_compat_speaker.lock != NULL) app_softpc_compat_speaker_stop_request();
}

static lib_status app_softpc_compat_speaker_submit(lib_audio_pcm_stream *stream,
    ULONG frequency, lib_u32 frame_count, lib_u32 *phase,
    lib_u32 *out_accepted)
{
    lib_i16 samples[APP_SOFTPC_COMPAT_SPEAKER_BLOCK_FRAMES];
    lib_u32 queued, writable;
    lib_u32 index;
    lib_status status = lib_audio_pcm_stream_query(stream, &queued, &writable);
    if (status != LIB_STATUS_OK) return status;
    if (writable > frame_count) writable = frame_count;
    for (index = 0u; index < writable; ++index)
    {
        samples[index] = (*phase + index * frequency) % APP_SOFTPC_COMPAT_SPEAKER_SAMPLE_RATE <
            APP_SOFTPC_COMPAT_SPEAKER_SAMPLE_RATE / 2u ? 12000 : -12000;
    }
    status = lib_audio_pcm_stream_enqueue(stream, samples, writable, out_accepted);
    if (status != LIB_STATUS_OK && status != LIB_STATUS_LIMIT_EXCEEDED)
        return status;
    /* Advance only the prefix the stream owns, including partial writes. */
    *phase = (*phase + *out_accepted * frequency) % APP_SOFTPC_COMPAT_SPEAKER_SAMPLE_RATE;
    if (*out_accepted < frame_count)
        return lib_audio_pcm_stream_wait_writable(stream);
    return LIB_STATUS_OK;
}

/* Continuous tones yield after every block. Only a latched finite onset
 * plays to completion even if a newer request has already arrived. */
static lib_status app_softpc_compat_speaker_play(lib_u32 *phase)
{
    app_softpc_compat_speaker_tone tone;
    lib_u64 remaining = 0u;
    lib_bool onset;
    lib_base_sync_mutex_lock(app_softpc_compat_speaker.lock);
    for (;;) {
        if (remaining == 0u) {
            onset = app_softpc_compat_speaker.onset.frequency != 0u;
            tone = onset ? app_softpc_compat_speaker.onset : app_softpc_compat_speaker.request;
            app_softpc_compat_speaker.onset = (app_softpc_compat_speaker_tone){0};
            if (tone.frequency == 0u) break;
            remaining = tone.duration == INFINITE ? APP_SOFTPC_COMPAT_SPEAKER_BLOCK_FRAMES :
                (lib_u64)tone.duration * APP_SOFTPC_COMPAT_SPEAKER_SAMPLE_RATE / 1000u;
        }
        if (remaining != 0u) {
            lib_u32 count = remaining > APP_SOFTPC_COMPAT_SPEAKER_BLOCK_FRAMES ?
                APP_SOFTPC_COMPAT_SPEAKER_BLOCK_FRAMES : (lib_u32)remaining;
            lib_u32 accepted;
            lib_base_sync_mutex_unlock(app_softpc_compat_speaker.lock);
            lib_status status = app_softpc_compat_speaker_submit(app_softpc_compat_speaker.stream, tone.frequency,
                count, phase, &accepted);
            if (status != LIB_STATUS_OK) return status;
            lib_base_sync_mutex_lock(app_softpc_compat_speaker.lock);
            remaining -= accepted;
        }
        lib_bool changed = app_softpc_compat_speaker.request.generation != tone.generation;
        if (tone.duration == INFINITE) {
            remaining = 0u;
            if (app_softpc_compat_speaker.request.frequency == 0u) break;
            if (changed) *phase = 0u;
        } else if (changed) {
            if (!onset) remaining = 0u;
        } else if (remaining == 0u) {
            app_softpc_compat_speaker.request = (app_softpc_compat_speaker_tone){0u, 0u, tone.generation + 1u};
        }
    }
    lib_base_sync_mutex_unlock(app_softpc_compat_speaker.lock);
    return lib_audio_pcm_stream_flush(app_softpc_compat_speaker.stream);
}

static void app_softpc_compat_speaker_worker(void *unused, const lib_base_sync_task *task)
{
    lib_u32 phase = 0u;
    lib_status status;
    UNUSED(unused);
    do {
        lib_base_sync_wait_result waited = lib_base_sync_wait_any(&app_softpc_compat_speaker.wake, 1u, task,
            UINT32_MAX, NULL);
        if (waited == LIB_BASE_SYNC_WAIT_CANCELLED) return;
        status = waited == LIB_BASE_SYNC_WAIT_SIGNALED ?
            lib_base_sync_event_reset(app_softpc_compat_speaker.wake) : LIB_STATUS_IO_ERROR;
        if (status == LIB_STATUS_OK) status = app_softpc_compat_speaker_play(&phase);
    } while (status == LIB_STATUS_OK);
    app_softpc_compat_speaker_stop_request();
    if (status != LIB_STATUS_INVALID_STATE || !lib_base_sync_task_cancelled(task))
        lib_c_fprintf(lib_c_stderr, "SoftPC audio output failed: %d\n", (int)status);
}

lib_status app_softpc_compat_platform_audio_start(void)
{
    lib_audio_pcm_stream_options options;
    lib_status status;

    if (app_softpc_compat_speaker.task != NULL) return LIB_STATUS_OK;
    if (app_softpc_compat_speaker.stream != NULL) return LIB_STATUS_IO_ERROR;
    options.sample_rate = APP_SOFTPC_COMPAT_SPEAKER_SAMPLE_RATE;
    options.channel_count = 1u;
    status = lib_audio_pcm_stream_create(&options, &app_softpc_compat_speaker.stream);
    if (status == LIB_STATUS_OK) status = lib_base_sync_mutex_create(&app_softpc_compat_speaker.lock);
    if (status == LIB_STATUS_OK)
        status = lib_base_sync_event_create(LIB_BASE_SYNC_EVENT_MANUAL_RESET, &app_softpc_compat_speaker.wake);
    if (status == LIB_STATUS_OK)
        status = lib_base_sync_task_create(app_softpc_compat_speaker_worker, NULL, &app_softpc_compat_speaker.task);
    if (status != LIB_STATUS_OK) (void)app_softpc_compat_platform_audio_shutdown();
    return status;
}

lib_status app_softpc_compat_platform_audio_shutdown(void)
{
    lib_status status;

    if (app_softpc_compat_speaker.task != NULL)
    {
        status = lib_base_sync_task_request_cancel(app_softpc_compat_speaker.task);
        if (status != LIB_STATUS_OK) return status;
        /* wait_writable blocks on native completion, not the task cancel
           event; clear the producer request before joining it. */
        app_softpc_compat_speaker_stop_request();
        (void)lib_audio_pcm_stream_cancel_wait(app_softpc_compat_speaker.stream);
        if (lib_base_sync_task_reap(app_softpc_compat_speaker.task, LIB_TRUE) == LIB_STATUS_INTERNAL_ERROR) {
            fputs("softpcvm: cannot join audio worker\n", stderr);
            return LIB_STATUS_IO_ERROR; /* Retain global resources until a successful join. */
        }
        app_softpc_compat_speaker.task = NULL;
    }
    if (app_softpc_compat_speaker.stream != NULL) {
        status = lib_audio_pcm_stream_destroy(&app_softpc_compat_speaker.stream);
        if (status != LIB_STATUS_OK) {
            fputs("softpcvm: cannot close audio stream\n", stderr);
            return status; /* The stream documents retryable ownership. */
        }
    }
    lib_base_sync_event_destroy(app_softpc_compat_speaker.wake);
    lib_base_sync_mutex_destroy(app_softpc_compat_speaker.lock);
    app_softpc_compat_speaker.wake = NULL;
    app_softpc_compat_speaker.lock = NULL;
    app_softpc_compat_speaker.request = (app_softpc_compat_speaker_tone){0};
    app_softpc_compat_speaker.onset = (app_softpc_compat_speaker_tone){0};
    return LIB_STATUS_OK;
}
