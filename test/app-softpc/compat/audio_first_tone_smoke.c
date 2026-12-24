#include "mirror_types_interface.h"
#include "lib/base/sync_interface.h"
#include "lib/audio/pcm/stream_interface.h"

#include <assert.h>

static lib_base_sync_event *app_softpc_compat_test_first_submission;
static unsigned app_softpc_compat_test_enqueue_count;

static lib_status app_softpc_compat_test_fake_audio_create(const lib_audio_pcm_stream_options *options,
    lib_audio_pcm_stream **out_stream)
{
    assert(options != LIB_NULL && options->sample_rate == 48000u);
    assert(options->channel_count == 1u && out_stream != LIB_NULL);
    *out_stream = (lib_audio_pcm_stream *)1;
    return LIB_STATUS_OK;
}

static lib_status app_softpc_compat_test_fake_audio_enqueue(lib_audio_pcm_stream *stream,
    const lib_i16 *samples, lib_u32 frame_count, lib_u32 *out_accepted)
{
    lib_u32 index;
    lib_bool saw_positive = LIB_FALSE;
    lib_bool saw_negative = LIB_FALSE;

    assert(stream == (lib_audio_pcm_stream *)1 && samples != LIB_NULL);
    assert(frame_count == 512u && out_accepted != LIB_NULL);
    for (index = 0u; index < frame_count; ++index) {
        saw_positive |= samples[index] > 0;
        saw_negative |= samples[index] < 0;
    }
    assert(saw_positive != LIB_FALSE && saw_negative != LIB_FALSE);
    ++app_softpc_compat_test_enqueue_count;
    if (app_softpc_compat_test_enqueue_count == 1u) {
        *out_accepted = frame_count;
        assert(lib_base_sync_event_signal(app_softpc_compat_test_first_submission) == LIB_STATUS_OK);
        return LIB_STATUS_OK;
    }
    *out_accepted = 0u;
    return LIB_STATUS_IO_ERROR;
}

static lib_status app_softpc_compat_test_fake_audio_success(lib_audio_pcm_stream *stream)
{ assert(stream == (lib_audio_pcm_stream *)1); return LIB_STATUS_OK; }

static lib_status app_softpc_compat_test_fake_audio_wait_writable(lib_audio_pcm_stream *stream)
{ assert(stream == (lib_audio_pcm_stream *)1); return LIB_STATUS_IO_ERROR; }

void app_softpc_compat_test_fake_host_ppi_state(IU8 value);

static lib_status app_softpc_compat_test_fake_audio_destroy(lib_audio_pcm_stream **stream)
{
    assert(stream != LIB_NULL && *stream == (lib_audio_pcm_stream *)1);
    *stream = LIB_NULL;
    return LIB_STATUS_OK;
}

static lib_status app_softpc_compat_test_fake_query(lib_audio_pcm_stream *stream, lib_u32 *queued, lib_u32 *writable)
{
    assert(stream == (lib_audio_pcm_stream *)1);
    *writable = 4096u;
    *queued = 0u;
    return LIB_STATUS_OK;
}

#define lib_audio_pcm_stream_create app_softpc_compat_test_fake_audio_create
#define lib_audio_pcm_stream_query app_softpc_compat_test_fake_query
#define lib_audio_pcm_stream_enqueue app_softpc_compat_test_fake_audio_enqueue
#define lib_audio_pcm_stream_clear app_softpc_compat_test_fake_audio_success
#define lib_audio_pcm_stream_flush app_softpc_compat_test_fake_audio_success
#define lib_audio_pcm_stream_wait_writable app_softpc_compat_test_fake_audio_wait_writable
#define lib_audio_pcm_stream_cancel_wait app_softpc_compat_test_fake_audio_success
#define lib_audio_pcm_stream_destroy app_softpc_compat_test_fake_audio_destroy
#define HostPpiState app_softpc_compat_test_fake_host_ppi_state
#include "compat/audio.c"
#undef HostPpiState
#undef lib_audio_pcm_stream_cancel_wait
#undef lib_audio_pcm_stream_destroy
#undef lib_audio_pcm_stream_wait_writable
#undef lib_audio_pcm_stream_flush
#undef lib_audio_pcm_stream_clear
#undef lib_audio_pcm_stream_enqueue
#undef lib_audio_pcm_stream_query
#undef lib_audio_pcm_stream_create

void app_softpc_compat_test_fake_host_ppi_state(IU8 value) { (void)value; }

int main(void)
{
    assert(lib_base_sync_event_create(LIB_BASE_SYNC_EVENT_AUTO_RESET,
        &app_softpc_compat_test_first_submission) == LIB_STATUS_OK);
    assert(app_softpc_compat_platform_audio_start() == LIB_STATUS_OK);
    softpc_standalone_audio_set_tone(439u, INFINITE);
    assert(lib_base_sync_event_wait(app_softpc_compat_test_first_submission, 1000u) ==
        LIB_BASE_SYNC_WAIT_SIGNALED);
    assert(app_softpc_compat_platform_audio_shutdown() == LIB_STATUS_OK);
    /* An idle worker must join using task cancellation alone. */
    assert(app_softpc_compat_platform_audio_start() == LIB_STATUS_OK);
    assert(app_softpc_compat_platform_audio_shutdown() == LIB_STATUS_OK);
    lib_base_sync_event_destroy(app_softpc_compat_test_first_submission);
    return 0;
}
