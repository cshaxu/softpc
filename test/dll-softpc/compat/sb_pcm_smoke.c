#include "lib/types/memory_interface.h"
#include "lib/types/test_interface.h"
#include "compat/sb_pcm_interface.h"

struct lib_audio_pcm_stream { lib_u32 token; };
static struct lib_audio_pcm_stream dll_softpc_compat_test_stream;
static lib_status dll_softpc_compat_test_create_status, dll_softpc_compat_test_gain_status, dll_softpc_compat_test_notify_status, dll_softpc_compat_test_write_status;
static lib_status dll_softpc_compat_test_clear_status, dll_softpc_compat_test_destroy_status, dll_softpc_compat_test_active_status, dll_softpc_compat_test_progress_status;
static lib_u32 dll_softpc_compat_test_creates, dll_softpc_compat_test_destroys, dll_softpc_compat_test_clears, dll_softpc_compat_test_writes, dll_softpc_compat_test_wakes, dll_softpc_compat_test_accept_limit = 512u;
static enum { IDLE, DLL_SOFTPC_COMPAT_TEST_DETACHED, CLEARED, DLL_SOFTPC_COMPAT_TEST_DESTROYED } dll_softpc_compat_test_cleanup_order;
static lib_u16 dll_softpc_compat_test_gain_value;
static lib_bool dll_softpc_compat_test_active_value;
static lib_audio_pcm_notify dll_softpc_compat_test_notify;
static void *dll_softpc_compat_test_notify_context;
static lib_audio_pcm_progress dll_softpc_compat_test_counters;
static lib_i16 dll_softpc_compat_test_output[512];

void dll_softpc_compat_platform_request_executor_wake(void) { ++dll_softpc_compat_test_wakes; }

lib_status lib_audio_pcm_stream_create(const lib_audio_pcm_stream_options *options,
    lib_audio_pcm_stream **out)
{
    lib_test_assert((options->sample_rate == 11025u || options->sample_rate == 22050u) && options->channel_count == 1u);
    ++dll_softpc_compat_test_creates;
    *out = dll_softpc_compat_test_create_status == LIB_STATUS_OK ? &dll_softpc_compat_test_stream : LIB_NULL;
    return dll_softpc_compat_test_create_status;
}
lib_status lib_audio_pcm_stream_destroy(lib_audio_pcm_stream **value)
{
    if (!*value) return LIB_STATUS_OK;
    lib_test_assert(*value == &dll_softpc_compat_test_stream && dll_softpc_compat_test_notify == LIB_NULL);
    lib_test_assert(dll_softpc_compat_test_cleanup_order == CLEARED || dll_softpc_compat_test_cleanup_order == DLL_SOFTPC_COMPAT_TEST_DESTROYED);
    dll_softpc_compat_test_cleanup_order = DLL_SOFTPC_COMPAT_TEST_DESTROYED;
    ++dll_softpc_compat_test_destroys;
    if (dll_softpc_compat_test_destroy_status == LIB_STATUS_OK) *value = LIB_NULL;
    return dll_softpc_compat_test_destroy_status;
}
lib_status lib_audio_pcm_stream_set_gain(lib_audio_pcm_stream *value,
    const lib_u16 *gains, lib_u32 channels)
{
    lib_test_assert(value == &dll_softpc_compat_test_stream && channels == 1u);
    dll_softpc_compat_test_gain_value = gains[0];
    return dll_softpc_compat_test_gain_status;
}
lib_status lib_audio_pcm_stream_set_notify(lib_audio_pcm_stream *value,
    lib_audio_pcm_notify callback, void *context)
{
    lib_test_assert(value == &dll_softpc_compat_test_stream);
    dll_softpc_compat_test_notify = callback; dll_softpc_compat_test_notify_context = context;
    if (callback == LIB_NULL) {
        dll_softpc_compat_test_cleanup_order = DLL_SOFTPC_COMPAT_TEST_DETACHED;
        return LIB_STATUS_OK;
    }
    /* Lib installs the sink even if the stream already has a terminal fault. */
    if (dll_softpc_compat_test_notify_status != LIB_STATUS_OK) return dll_softpc_compat_test_notify_status;
    return callback(context);
}
lib_status lib_audio_pcm_stream_clear(lib_audio_pcm_stream *value)
{
    lib_test_assert(value == &dll_softpc_compat_test_stream);
    if (dll_softpc_compat_test_notify == LIB_NULL) {
        lib_test_assert(dll_softpc_compat_test_cleanup_order == DLL_SOFTPC_COMPAT_TEST_DETACHED);
        dll_softpc_compat_test_cleanup_order = CLEARED;
    }
    ++dll_softpc_compat_test_clears;
    return dll_softpc_compat_test_clear_status;
}
lib_status lib_audio_pcm_stream_set_active(lib_audio_pcm_stream *value, lib_bool active)
{
    lib_test_assert(value == &dll_softpc_compat_test_stream);
    if (dll_softpc_compat_test_active_status == LIB_STATUS_OK) dll_softpc_compat_test_active_value = active;
    return dll_softpc_compat_test_active_status;
}
lib_status lib_audio_pcm_stream_pause(lib_audio_pcm_stream *value, lib_u32 *pending)
{
    lib_test_assert(*pending == 18u);
    if (dll_softpc_compat_test_active_status == LIB_STATUS_OK) *pending = 7u;
    return lib_audio_pcm_stream_set_active(value, LIB_FALSE);
}
lib_status lib_audio_pcm_stream_progress(lib_audio_pcm_stream *value,
    lib_audio_pcm_progress *progress)
{
    lib_test_assert(value == &dll_softpc_compat_test_stream);
    if (dll_softpc_compat_test_progress_status == LIB_STATUS_OK) *progress = dll_softpc_compat_test_counters;
    return dll_softpc_compat_test_progress_status;
}
lib_status lib_audio_pcm_stream_enqueue(lib_audio_pcm_stream *value,
    const lib_i16 *samples, lib_u32 count, lib_u32 *accepted)
{
    lib_test_assert(value == &dll_softpc_compat_test_stream && count <= 512u);
    ++dll_softpc_compat_test_writes;
    *accepted = dll_softpc_compat_test_write_status == LIB_STATUS_OK ?
        (count < dll_softpc_compat_test_accept_limit ? count : dll_softpc_compat_test_accept_limit) : 0u;
    lib_memory_copy(dll_softpc_compat_test_output, samples, *accepted * sizeof(dll_softpc_compat_test_output[0]));
    return dll_softpc_compat_test_write_status;
}

static void dll_softpc_compat_test_verify_playback_controls(void)
{
    lib_u32 pending = 18u;
    lib_audio_pcm_progress progress;
    dll_softpc_compat_test_counters.epoch = 7u; dll_softpc_compat_test_counters.accepted_frames = 20u;
    dll_softpc_compat_test_counters.submitted_frames = 10u; dll_softpc_compat_test_counters.consumed_frames = 2u;
    lib_test_assert(softpc_sb_pcm_progress(&progress) == LIB_STATUS_OK);
    lib_test_assert(progress.epoch == 7u && progress.accepted_frames == 20u &&
        progress.submitted_frames == 10u && progress.consumed_frames == 2u);
    lib_test_assert(dll_softpc_compat_test_notify(dll_softpc_compat_test_notify_context) == LIB_STATUS_OK && dll_softpc_compat_test_wakes == 2u);
    lib_test_assert(softpc_sb_pcm_set_gain(0u) == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_test_gain_value == 0u);
    lib_test_assert(softpc_sb_pcm_set_active(LIB_FALSE, &pending) == LIB_STATUS_OK);
    lib_test_assert(!dll_softpc_compat_test_active_value && pending == 7u);
    pending = 18u;
    lib_test_assert(softpc_sb_pcm_set_active(LIB_TRUE, LIB_NULL) == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_test_active_value);
    dll_softpc_compat_test_active_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(softpc_sb_pcm_set_active(LIB_FALSE, &pending) == LIB_STATUS_IO_ERROR);
    lib_test_assert(dll_softpc_compat_test_active_value);
    dll_softpc_compat_test_active_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_pcm_set_active(LIB_FALSE, &pending) == LIB_STATUS_OK);
    lib_test_assert(!dll_softpc_compat_test_active_value);
    dll_softpc_compat_test_active_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(softpc_sb_pcm_set_active(LIB_TRUE, LIB_NULL) == LIB_STATUS_IO_ERROR);
    lib_test_assert(!dll_softpc_compat_test_active_value);
    dll_softpc_compat_test_active_status = LIB_STATUS_OK;
    dll_softpc_compat_test_progress_status = LIB_STATUS_IO_ERROR;
    progress.epoch = 99u;
    lib_test_assert(softpc_sb_pcm_progress(&progress) == LIB_STATUS_IO_ERROR);
    lib_test_assert(progress.epoch == 99u);
    dll_softpc_compat_test_progress_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_pcm_progress(&progress) == LIB_STATUS_OK);
    lib_test_assert(progress.epoch == 7u);
    lib_test_assert(softpc_sb_pcm_clear() == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_test_clears == 1u);
}

static void dll_softpc_compat_test_verify_startup_recovery(void)
{
    lib_u32 attempts;
    const lib_u32 prior = dll_softpc_compat_test_destroys;
    dll_softpc_compat_test_gain_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(softpc_sb_pcm_open(11025u, 42u) == LIB_STATUS_IO_ERROR);
    lib_test_assert(dll_softpc_compat_test_destroys == prior + 1u);
    dll_softpc_compat_test_gain_status = LIB_STATUS_OK; dll_softpc_compat_test_notify_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(softpc_sb_pcm_open(11025u, 42u) == LIB_STATUS_IO_ERROR);
    lib_test_assert(dll_softpc_compat_test_destroys == prior + 2u);
    dll_softpc_compat_test_notify_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_pcm_open(11025u, 42u) == LIB_STATUS_OK);
    dll_softpc_compat_test_clear_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(softpc_sb_pcm_close() == LIB_STATUS_IO_ERROR);
    lib_test_assert(dll_softpc_compat_test_destroys == prior + 3u);
    lib_test_assert(softpc_sb_pcm_close() == LIB_STATUS_OK);
    dll_softpc_compat_test_clear_status = LIB_STATUS_OK;
    dll_softpc_compat_test_notify_status = LIB_STATUS_IO_ERROR;
    dll_softpc_compat_test_destroy_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(softpc_sb_pcm_open(11025u, 42u) == LIB_STATUS_IO_ERROR);
    lib_test_assert(dll_softpc_compat_test_destroys == prior + 4u && dll_softpc_compat_test_notify == LIB_NULL && dll_softpc_compat_test_cleanup_order == DLL_SOFTPC_COMPAT_TEST_DESTROYED);
    /* Failed startup cleanup still owns the stream: a new open must not replace it. */
    attempts = dll_softpc_compat_test_creates;
    lib_test_assert(softpc_sb_pcm_open(11025u, 42u) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(dll_softpc_compat_test_creates == attempts);
    dll_softpc_compat_test_destroy_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_pcm_close() == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_test_destroys == prior + 5u);
    dll_softpc_compat_test_notify_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_pcm_open(11025u, 42u) == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_pcm_close() == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_sb_pcm_dispose() == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_test_destroys == prior + 6u);
}

int main(void)
{
    lib_u8 samples[512];
    lib_u32 accepted = 99u, i;
    lib_audio_pcm_progress progress;
    for (i = 0; i != 512u; ++i) samples[i] = (lib_u8)i;
    lib_test_assert(softpc_sb_pcm_write(samples, 1u, &accepted) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(accepted == 0u && softpc_sb_pcm_close() == LIB_STATUS_OK);
    dll_softpc_compat_test_create_status = LIB_STATUS_UNSUPPORTED;
    lib_test_assert(softpc_sb_pcm_open(11025u, 42u) == LIB_STATUS_UNSUPPORTED);
    lib_test_assert(dll_softpc_compat_test_destroys == 0u);
    dll_softpc_compat_test_create_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_pcm_open(11025u, 42u) == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_test_wakes == 1u && dll_softpc_compat_test_gain_value == 42u);
    lib_test_assert(softpc_sb_pcm_open(11025u, 99u) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(dll_softpc_compat_test_creates == 2u);
    lib_test_assert(softpc_sb_pcm_write(samples, 512u, &accepted) == LIB_STATUS_OK);
    lib_test_assert(accepted == 512u);
    for (i = 0; i != 512u; ++i)
        lib_test_assert(dll_softpc_compat_test_output[i] == ((int)samples[i] - 128) * 256);
    dll_softpc_compat_test_accept_limit = 3u;
    lib_test_assert(softpc_sb_pcm_write(samples, 9u, &accepted) == LIB_STATUS_OK);
    lib_test_assert(accepted == 3u);
    lib_test_assert(dll_softpc_compat_test_writes == 2u); /* Never retries a partial prefix internally. */
    dll_softpc_compat_test_write_status = LIB_STATUS_LIMIT_EXCEEDED;
    lib_test_assert(softpc_sb_pcm_write(samples, 9u, &accepted) == LIB_STATUS_LIMIT_EXCEEDED);
    lib_test_assert(accepted == 0u);
    dll_softpc_compat_test_write_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(softpc_sb_pcm_write(samples, 9u, &accepted) == LIB_STATUS_IO_ERROR);
    lib_test_assert(accepted == 0u);
    dll_softpc_compat_test_write_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_pcm_write(LIB_NULL, 1u, &accepted) == LIB_STATUS_INVALID_ARGUMENT);
    lib_test_assert(softpc_sb_pcm_write(samples, 513u, &accepted) == LIB_STATUS_LIMIT_EXCEEDED);
    lib_test_assert(softpc_sb_pcm_write(samples, 1u, LIB_NULL) == LIB_STATUS_INVALID_ARGUMENT);
    lib_test_assert(dll_softpc_compat_test_writes == 4u);
    lib_test_assert(softpc_sb_pcm_write(LIB_NULL, 0u, &accepted) == LIB_STATUS_OK);
    lib_test_assert(accepted == 0u);
    dll_softpc_compat_test_verify_playback_controls(); /* Leaves playback suspended. */
    lib_test_assert(softpc_sb_pcm_close() == LIB_STATUS_OK);
    lib_test_assert(!dll_softpc_compat_test_notify && !dll_softpc_compat_test_destroys && dll_softpc_compat_test_clears == 2u);
    lib_test_assert(softpc_sb_pcm_progress(&progress) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(softpc_sb_pcm_open(11025u, 99u) == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_test_creates == 2u && dll_softpc_compat_test_gain_value == 99u && dll_softpc_compat_test_active_value && dll_softpc_compat_test_notify);
    lib_test_assert(softpc_sb_pcm_close() == LIB_STATUS_OK);
    lib_test_assert(softpc_sb_pcm_open(22050u, 1u) == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_test_creates == 3u && dll_softpc_compat_test_destroys == 1u);
    lib_test_assert(softpc_sb_pcm_close() == LIB_STATUS_OK);
    dll_softpc_compat_test_active_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(softpc_sb_pcm_open(22050u, 0u) == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_test_creates == 4u && dll_softpc_compat_test_destroys == 2u && !dll_softpc_compat_test_gain_value);
    dll_softpc_compat_test_active_status = LIB_STATUS_OK;
    lib_test_assert(softpc_sb_pcm_close() == LIB_STATUS_OK);
    dll_softpc_compat_test_destroy_status = LIB_STATUS_IO_ERROR;
    lib_test_assert(dll_softpc_compat_sb_pcm_dispose() == LIB_STATUS_IO_ERROR);
    lib_test_assert(softpc_sb_pcm_open(22050u, 1u) == LIB_STATUS_IO_ERROR);
    lib_test_assert(dll_softpc_compat_test_creates == 4u);
    dll_softpc_compat_test_destroy_status = LIB_STATUS_OK;
    lib_test_assert(dll_softpc_compat_sb_pcm_dispose() == LIB_STATUS_OK);
    lib_test_assert(dll_softpc_compat_test_destroys == 5u);
    dll_softpc_compat_test_verify_startup_recovery();
    lib_test_assert(softpc_sb_pcm_progress(&progress) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(softpc_sb_pcm_set_gain(0u) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(softpc_sb_pcm_set_active(LIB_TRUE, LIB_NULL) == LIB_STATUS_INVALID_STATE);
    lib_test_assert(softpc_sb_pcm_clear() == LIB_STATUS_INVALID_STATE);
    return 0;
}
