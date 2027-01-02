#include "lib/base/sync_interface.h"
#include "lib/types/test_interface.h"
#include "../../lib/audio/pcm/probe_interface.h"
#include "compat/sb_pcm.c"

const lib_u32 lib_audio_pcm_test_probe_rate = 11025u;
const lib_u32 lib_audio_pcm_test_probe_gain_rate = 22050u;
const lib_u32 lib_audio_pcm_test_probe_wait_ms = 0;
static lib_u32 app_softpc_compat_test_delivered, app_softpc_compat_test_wakes;
static lib_base_sync_event *app_softpc_compat_test_entered, *app_softpc_compat_test_release;

void app_softpc_compat_platform_request_executor_wake(void) { ++app_softpc_compat_test_wakes; }

void lib_audio_pcm_test_probe_samples(lib_u32 rate, const lib_i16 *samples, lib_u32 count)
{
    lib_u32 i;
    lib_test_assert(rate == 11025u);
    if (!app_softpc_compat_test_delivered) {
        lib_test_assert(lib_base_sync_event_signal(app_softpc_compat_test_entered) == LIB_STATUS_OK);
        lib_test_assert(lib_base_sync_event_wait(app_softpc_compat_test_release, 2000u) == LIB_BASE_SYNC_WAIT_SIGNALED);
    }
    for (i = 0; i < count; ++i)
        lib_test_assert(samples[i] == ((int)(lib_u8)app_softpc_compat_test_delivered++ - 128) * 256);
}

static lib_status app_softpc_compat_test_reject_progress(void *context)
{
    (void)context;
    return LIB_STATUS_IO_ERROR;
}

static void app_softpc_compat_test_failed_stream(void)
{
    lib_audio_pcm_progress progress;
    lib_u32 accepted = 1u, pending = 0u;
    lib_u8 sample = 128;
    lib_test_assert(lib_audio_pcm_stream_set_notify(app_softpc_compat_sb_pcm_stream,
        app_softpc_compat_test_reject_progress, LIB_NULL) == LIB_STATUS_IO_ERROR);
    lib_test_assert(softpc_sb_pcm_set_active(LIB_FALSE, &pending) == LIB_STATUS_IO_ERROR);
    lib_test_assert(softpc_sb_pcm_set_active(LIB_TRUE, LIB_NULL) == LIB_STATUS_IO_ERROR);
    lib_test_assert(softpc_sb_pcm_write(&sample, 1u, &accepted) == LIB_STATUS_IO_ERROR && !accepted);
    progress.epoch = 99u;
    lib_test_assert(softpc_sb_pcm_progress(&progress) == LIB_STATUS_IO_ERROR && !progress.epoch);
    lib_test_assert(softpc_sb_pcm_close() == LIB_STATUS_IO_ERROR);
    lib_test_assert(!app_softpc_compat_idle && !app_softpc_compat_sb_pcm_stream);
    lib_test_assert(softpc_sb_pcm_close() == LIB_STATUS_OK);
}

/* Hold one native delivery while the actual producer fills its queue. */
static void app_softpc_compat_test_partial_write(lib_u8 *samples)
{
    lib_u32 accepted, queued, room, total;
    lib_audio_pcm_progress progress;
    lib_test_assert(lib_base_sync_event_create(LIB_BASE_SYNC_EVENT_AUTO_RESET, &app_softpc_compat_test_entered) == LIB_STATUS_OK);
    lib_test_assert(lib_base_sync_event_create(LIB_BASE_SYNC_EVENT_AUTO_RESET, &app_softpc_compat_test_release) == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_pcm_write(samples, 512u, &accepted) == LIB_STATUS_OK && accepted == 512u);
    lib_test_assert(lib_base_sync_event_wait(app_softpc_compat_test_entered, 2000u) == LIB_BASE_SYNC_WAIT_SIGNALED);
    lib_test_assert(lib_audio_pcm_stream_query(app_softpc_compat_sb_pcm_stream, &queued, &room) == LIB_STATUS_OK);
    lib_test_assert(queued == 512u && room >= 3u);
    total = room + queued;
    while (room > 3u) {
        lib_u32 count = room - 3u > 512u ? 512u : room - 3u;
        lib_test_assert(softpc_sb_pcm_write(samples, count, &accepted) == LIB_STATUS_OK && accepted == count);
        room -= count;
    }
    for (lib_u32 i = 0; i < 3u; ++i) samples[i] = (lib_u8)(total - 3u + i);
    lib_test_assert(softpc_sb_pcm_write(samples, 9u, &accepted) == LIB_STATUS_OK && accepted == 3u);
    lib_test_assert(softpc_sb_pcm_write(samples, 9u, &accepted) == LIB_STATUS_LIMIT_EXCEEDED && !accepted);
    lib_test_assert(lib_base_sync_event_signal(app_softpc_compat_test_release) == LIB_STATUS_OK);
    lib_test_assert(lib_audio_pcm_stream_flush(app_softpc_compat_sb_pcm_stream) == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_pcm_progress(&progress) == LIB_STATUS_OK);
    lib_test_assert(progress.accepted_frames == total && progress.submitted_frames == total);
    lib_test_assert(app_softpc_compat_test_delivered == total && app_softpc_compat_test_wakes > 1u);
    lib_base_sync_event_destroy(app_softpc_compat_test_release);
    lib_base_sync_event_destroy(app_softpc_compat_test_entered);
    samples[0] = (lib_u8)total;
}

int main(void)
{
    lib_u8 samples[512];
    lib_u32 accepted = 99u, i, pending = 18u;
    lib_audio_pcm_progress progress;
    lib_audio_pcm_stream *first;
    for (i = 0; i < 512u; ++i) samples[i] = (lib_u8)i;
    lib_test_assert(softpc_sb_pcm_write(samples, 1u, &accepted) == LIB_STATUS_INVALID_STATE && accepted == 0u);
    lib_test_assert(softpc_sb_pcm_close() == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_pcm_open(0u, 42u) == LIB_STATUS_UNSUPPORTED);
    lib_test_assert(softpc_sb_pcm_open(11025u, 65535u) == LIB_STATUS_OK);
    first = app_softpc_compat_sb_pcm_stream;
    lib_test_assert(app_softpc_compat_test_wakes == 1u);
    lib_test_assert(softpc_sb_pcm_open(11025u, 99u) == LIB_STATUS_INVALID_STATE);
    app_softpc_compat_test_partial_write(samples);
    lib_test_assert(softpc_sb_pcm_write(LIB_NULL, 1u, &accepted) == LIB_STATUS_INVALID_ARGUMENT);
    lib_test_assert(softpc_sb_pcm_write(samples, 513u, &accepted) == LIB_STATUS_LIMIT_EXCEEDED);
    lib_test_assert(softpc_sb_pcm_write(samples, 1u, LIB_NULL) == LIB_STATUS_INVALID_ARGUMENT);
    lib_test_assert(softpc_sb_pcm_write(LIB_NULL, 0u, &accepted) == LIB_STATUS_OK && !accepted);
    lib_test_assert(softpc_sb_pcm_set_gain(0u) == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_pcm_set_active(LIB_FALSE, &pending) == LIB_STATUS_OK && !pending);
    lib_test_assert(softpc_sb_pcm_write(samples, 1u, &accepted) == LIB_STATUS_INVALID_STATE && !accepted);
    lib_test_assert(softpc_sb_pcm_clear() == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_pcm_close() == LIB_STATUS_OK && app_softpc_compat_idle == first);
    lib_test_assert(softpc_sb_pcm_progress(&progress) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(softpc_sb_pcm_open(11025u, 65535u) == LIB_STATUS_OK && app_softpc_compat_sb_pcm_stream == first);
    lib_test_assert(softpc_sb_pcm_write(samples, 1u, &accepted) == LIB_STATUS_OK && accepted == 1u);
    lib_test_assert(softpc_sb_pcm_close() == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_pcm_open(22050u, 42u) == LIB_STATUS_OK && app_softpc_compat_stream_rate == 22050u);
    app_softpc_compat_test_failed_stream();
    lib_test_assert(softpc_sb_pcm_open(11025u, 42u) == LIB_STATUS_OK);
    lib_test_assert(app_softpc_compat_finish_output(LIB_STATUS_IO_ERROR) == LIB_STATUS_IO_ERROR);
    lib_test_assert(!app_softpc_compat_idle && !app_softpc_compat_sb_pcm_stream);
    lib_test_assert(softpc_sb_pcm_open(22050u, 0u) == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_pcm_close() == LIB_STATUS_OK);
    lib_test_assert(app_softpc_compat_sb_pcm_dispose() == LIB_STATUS_OK && !app_softpc_compat_idle);
    lib_test_assert(softpc_sb_pcm_progress(&progress) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(softpc_sb_pcm_set_gain(0u) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(softpc_sb_pcm_set_active(LIB_TRUE, LIB_NULL) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(softpc_sb_pcm_clear() == LIB_STATUS_INVALID_STATE);
    return 0;
}
