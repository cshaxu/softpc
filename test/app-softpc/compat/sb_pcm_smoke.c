#include "lib/types/memory_interface.h"
#include "lib/types/test_interface.h"
#include "compat/sb_pcm_interface.h"

struct lib_audio_pcm_stream { lib_u32 token; };
static struct lib_audio_pcm_stream stream;
static lib_status create_status, gain_status, notify_status, write_status;
static lib_status clear_status, destroy_status, active_status, progress_status;
static lib_u32 creates, destroys, clears, writes, wakes, accept_limit = 512u;
static enum { IDLE, DETACHED, CLEARED, DESTROYED } cleanup_order;
static lib_u16 gain_value;
static lib_bool active_value;
static lib_audio_pcm_notify notify;
static void *notify_context;
static lib_audio_pcm_progress counters;
static lib_i16 output[512];

void softpc_platform_request_executor_wake(void) { ++wakes; }

lib_status lib_audio_pcm_stream_create(const lib_audio_pcm_stream_options *options,
    lib_audio_pcm_stream **out)
{
    lib_test_assert((options->sample_rate == 11025u || options->sample_rate == 22050u) && options->channel_count == 1u);
    ++creates;
    *out = create_status == LIB_STATUS_OK ? &stream : LIB_NULL;
    return create_status;
}
lib_status lib_audio_pcm_stream_destroy(lib_audio_pcm_stream **value)
{
    if (!*value) return LIB_STATUS_OK;
    lib_test_assert(*value == &stream && notify == LIB_NULL);
    lib_test_assert(cleanup_order == CLEARED || cleanup_order == DESTROYED);
    cleanup_order = DESTROYED;
    ++destroys;
    if (destroy_status == LIB_STATUS_OK) *value = LIB_NULL;
    return destroy_status;
}
lib_status lib_audio_pcm_stream_set_gain(lib_audio_pcm_stream *value,
    const lib_u16 *gains, lib_u32 channels)
{
    lib_test_assert(value == &stream && channels == 1u);
    gain_value = gains[0];
    return gain_status;
}
lib_status lib_audio_pcm_stream_set_notify(lib_audio_pcm_stream *value,
    lib_audio_pcm_notify callback, void *context)
{
    lib_test_assert(value == &stream);
    notify = callback; notify_context = context;
    if (callback == LIB_NULL) {
        cleanup_order = DETACHED;
        return LIB_STATUS_OK;
    }
    /* Lib installs the sink even if the stream already has a terminal fault. */
    if (notify_status != LIB_STATUS_OK) return notify_status;
    return callback(context);
}
lib_status lib_audio_pcm_stream_clear(lib_audio_pcm_stream *value)
{
    lib_test_assert(value == &stream);
    if (notify == LIB_NULL) {
        lib_test_assert(cleanup_order == DETACHED);
        cleanup_order = CLEARED;
    }
    ++clears;
    return clear_status;
}
lib_status lib_audio_pcm_stream_set_active(lib_audio_pcm_stream *value, lib_bool active)
{
    lib_test_assert(value == &stream);
    if (active_status == LIB_STATUS_OK) active_value = active;
    return active_status;
}
lib_status lib_audio_pcm_stream_pause(lib_audio_pcm_stream *value, lib_u32 *pending)
{
    lib_test_assert(*pending == 18u);
    if (active_status == LIB_STATUS_OK) *pending = 7u;
    return lib_audio_pcm_stream_set_active(value, LIB_FALSE);
}
lib_status lib_audio_pcm_stream_progress(lib_audio_pcm_stream *value,
    lib_audio_pcm_progress *progress)
{
    lib_test_assert(value == &stream);
    if (progress_status == LIB_STATUS_OK) *progress = counters;
    return progress_status;
}
lib_status lib_audio_pcm_stream_enqueue(lib_audio_pcm_stream *value,
    const lib_i16 *samples, lib_u32 count, lib_u32 *accepted)
{
    lib_test_assert(value == &stream && count <= 512u);
    ++writes;
    *accepted = write_status == LIB_STATUS_OK ?
        (count < accept_limit ? count : accept_limit) : 0u;
    lib_memory_copy(output, samples, *accepted * sizeof(output[0]));
    return write_status;
}

static void verify_playback_controls(void)
{
    lib_u32 pending = 18u;
    lib_audio_pcm_progress progress;
    counters.epoch = 7u; counters.accepted_frames = 20u;
    counters.submitted_frames = 10u; counters.consumed_frames = 2u;
    lib_test_assert(softpc_sb_pcm_progress(&progress) == LIB_STATUS_OK);
    lib_test_assert(progress.epoch == 7u && progress.accepted_frames == 20u &&
        progress.submitted_frames == 10u && progress.consumed_frames == 2u);
    lib_test_assert(notify(notify_context) == LIB_STATUS_OK && wakes == 2u);
    lib_test_assert(softpc_sb_pcm_set_gain(0u) == LIB_STATUS_OK);
    lib_test_assert(gain_value == 0u);
    lib_test_assert(softpc_sb_pcm_set_active(LIB_FALSE, &pending) == LIB_STATUS_OK);
    lib_test_assert(!active_value && pending == 7u);
    pending = 18u;
    lib_test_assert(softpc_sb_pcm_set_active(LIB_TRUE, LIB_NULL) == LIB_STATUS_OK);
    lib_test_assert(active_value);
    active_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(softpc_sb_pcm_set_active(LIB_FALSE, &pending) == LIB_STATUS_IO_ERROR);
    lib_test_assert(active_value);
    active_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_pcm_set_active(LIB_FALSE, &pending) == LIB_STATUS_OK);
    lib_test_assert(!active_value);
    active_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(softpc_sb_pcm_set_active(LIB_TRUE, LIB_NULL) == LIB_STATUS_IO_ERROR);
    lib_test_assert(!active_value);
    active_status = LIB_STATUS_OK;
    progress_status = LIB_STATUS_IO_ERROR;
    progress.epoch = 99u;
    lib_test_assert(softpc_sb_pcm_progress(&progress) == LIB_STATUS_IO_ERROR);
    lib_test_assert(progress.epoch == 99u);
    progress_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_pcm_progress(&progress) == LIB_STATUS_OK);
    lib_test_assert(progress.epoch == 7u);
    lib_test_assert(softpc_sb_pcm_clear() == LIB_STATUS_OK);
    lib_test_assert(clears == 1u);
}

static void verify_startup_recovery(void)
{
    lib_u32 attempts;
    const lib_u32 prior = destroys;
    gain_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(softpc_sb_pcm_open(11025u, 42u) == LIB_STATUS_IO_ERROR);
    lib_test_assert(destroys == prior + 1u);
    gain_status = LIB_STATUS_OK; notify_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(softpc_sb_pcm_open(11025u, 42u) == LIB_STATUS_IO_ERROR);
    lib_test_assert(destroys == prior + 2u);
    notify_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_pcm_open(11025u, 42u) == LIB_STATUS_OK);
    clear_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(softpc_sb_pcm_close() == LIB_STATUS_IO_ERROR);
    lib_test_assert(destroys == prior + 3u);
    lib_test_assert(softpc_sb_pcm_close() == LIB_STATUS_OK);
    clear_status = LIB_STATUS_OK;
    notify_status = LIB_STATUS_IO_ERROR;
    destroy_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(softpc_sb_pcm_open(11025u, 42u) == LIB_STATUS_IO_ERROR);
    lib_test_assert(destroys == prior + 4u && notify == LIB_NULL && cleanup_order == DESTROYED);
    /* Failed startup cleanup still owns the stream: a new open must not replace it. */
    attempts = creates;
    lib_test_assert(softpc_sb_pcm_open(11025u, 42u) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(creates == attempts);
    destroy_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_pcm_close() == LIB_STATUS_OK);
    lib_test_assert(destroys == prior + 5u);
    notify_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_pcm_open(11025u, 42u) == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_pcm_close() == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_pcm_dispose() == LIB_STATUS_OK);
    lib_test_assert(destroys == prior + 6u);
}

int main(void)
{
    lib_u8 samples[512];
    lib_u32 accepted = 99u, i;
    lib_audio_pcm_progress progress;
    for (i = 0; i != 512u; ++i) samples[i] = (lib_u8)i;
    lib_test_assert(softpc_sb_pcm_write(samples, 1u, &accepted) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(accepted == 0u && softpc_sb_pcm_close() == LIB_STATUS_OK);
    create_status = LIB_STATUS_UNSUPPORTED;
    lib_test_assert(softpc_sb_pcm_open(11025u, 42u) == LIB_STATUS_UNSUPPORTED);
    lib_test_assert(destroys == 0u);
    create_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_pcm_open(11025u, 42u) == LIB_STATUS_OK);
    lib_test_assert(wakes == 1u && gain_value == 42u);
    lib_test_assert(softpc_sb_pcm_open(11025u, 99u) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(creates == 2u);
    lib_test_assert(softpc_sb_pcm_write(samples, 512u, &accepted) == LIB_STATUS_OK);
    lib_test_assert(accepted == 512u);
    for (i = 0; i != 512u; ++i)
        lib_test_assert(output[i] == ((int)samples[i] - 128) * 256);
    accept_limit = 3u;
    lib_test_assert(softpc_sb_pcm_write(samples, 9u, &accepted) == LIB_STATUS_OK);
    lib_test_assert(accepted == 3u);
    lib_test_assert(writes == 2u); /* Never retries a partial prefix internally. */
    write_status = LIB_STATUS_LIMIT_EXCEEDED;
    lib_test_assert(softpc_sb_pcm_write(samples, 9u, &accepted) == LIB_STATUS_LIMIT_EXCEEDED);
    lib_test_assert(accepted == 0u);
    write_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(softpc_sb_pcm_write(samples, 9u, &accepted) == LIB_STATUS_IO_ERROR);
    lib_test_assert(accepted == 0u);
    write_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_pcm_write(LIB_NULL, 1u, &accepted) == LIB_STATUS_INVALID_ARGUMENT);
    lib_test_assert(softpc_sb_pcm_write(samples, 513u, &accepted) == LIB_STATUS_LIMIT_EXCEEDED);
    lib_test_assert(softpc_sb_pcm_write(samples, 1u, LIB_NULL) == LIB_STATUS_INVALID_ARGUMENT);
    lib_test_assert(writes == 4u);
    lib_test_assert(softpc_sb_pcm_write(LIB_NULL, 0u, &accepted) == LIB_STATUS_OK);
    lib_test_assert(accepted == 0u);
    verify_playback_controls(); /* Leaves playback suspended. */
    lib_test_assert(softpc_sb_pcm_close() == LIB_STATUS_OK);
    lib_test_assert(!notify && !destroys && clears == 2u);
    lib_test_assert(softpc_sb_pcm_progress(&progress) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(softpc_sb_pcm_open(11025u, 99u) == LIB_STATUS_OK);
    lib_test_assert(creates == 2u && gain_value == 99u && active_value && notify);
    lib_test_assert(softpc_sb_pcm_close() == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_pcm_open(22050u, 1u) == LIB_STATUS_OK);
    lib_test_assert(creates == 3u && destroys == 1u);
    lib_test_assert(softpc_sb_pcm_close() == LIB_STATUS_OK);
    active_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(softpc_sb_pcm_open(22050u, 0u) == LIB_STATUS_OK);
    lib_test_assert(creates == 4u && destroys == 2u && !gain_value);
    active_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_pcm_close() == LIB_STATUS_OK);
    destroy_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(softpc_sb_pcm_dispose() == LIB_STATUS_IO_ERROR);
    lib_test_assert(softpc_sb_pcm_open(22050u, 1u) == LIB_STATUS_IO_ERROR);
    lib_test_assert(creates == 4u);
    destroy_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_pcm_dispose() == LIB_STATUS_OK);
    lib_test_assert(destroys == 5u);
    verify_startup_recovery();
    lib_test_assert(softpc_sb_pcm_progress(&progress) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(softpc_sb_pcm_set_gain(0u) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(softpc_sb_pcm_set_active(LIB_TRUE, LIB_NULL) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(softpc_sb_pcm_clear() == LIB_STATUS_INVALID_STATE);
    return 0;
}
