#include "sb_pcm_interface.h"
#include "platform_interface.h"

/* Exactly one of the active DSP and the idle host endpoint owns the stream. */
static lib_audio_pcm_stream *app_softpc_compat_sb_pcm_stream;
static lib_audio_pcm_stream *app_softpc_compat_idle;
static lib_u32 app_softpc_compat_stream_rate;

static lib_status app_softpc_compat_sb_pcm_wake(void *context)
{
    (void)context;
    app_softpc_compat_platform_request_executor_wake();
    return LIB_STATUS_OK;
}

lib_status app_softpc_compat_sb_pcm_dispose(void)
{
    app_softpc_compat_stream_rate = 0;
    return lib_audio_pcm_stream_destroy(&app_softpc_compat_idle);
}

static lib_status app_softpc_compat_finish_output(lib_status status)
{
    if (!app_softpc_compat_sb_pcm_stream) return LIB_STATUS_OK;
    /* A failed destroy retains ownership for retry only. */
    if (!app_softpc_compat_stream_rate) return lib_audio_pcm_stream_destroy(&app_softpc_compat_sb_pcm_stream);
    lib_audio_pcm_stream_set_notify(app_softpc_compat_sb_pcm_stream, LIB_NULL, LIB_NULL);
    lib_status clear = lib_audio_pcm_stream_clear(app_softpc_compat_sb_pcm_stream);
    if (status == LIB_STATUS_OK) status = clear;
    if (status == LIB_STATUS_OK) {
        app_softpc_compat_idle = app_softpc_compat_sb_pcm_stream;
        app_softpc_compat_sb_pcm_stream = LIB_NULL;
        return LIB_STATUS_OK;
    }
    app_softpc_compat_stream_rate = 0;
    lib_status cleanup = lib_audio_pcm_stream_destroy(&app_softpc_compat_sb_pcm_stream);
    return cleanup == LIB_STATUS_OK ? status : cleanup;
}

lib_status softpc_sb_pcm_close(void)
{
    return app_softpc_compat_finish_output(LIB_STATUS_OK);
}

lib_status softpc_sb_pcm_open(lib_u32 rate, lib_u16 gain)
{
    lib_audio_pcm_stream_options options = { rate, 1u };
    lib_status status;
    if (app_softpc_compat_sb_pcm_stream) return LIB_STATUS_INVALID_STATE;
    if (app_softpc_compat_idle && (app_softpc_compat_stream_rate != rate ||
            lib_audio_pcm_stream_set_active(app_softpc_compat_idle, LIB_TRUE) != LIB_STATUS_OK)) {
        status = app_softpc_compat_sb_pcm_dispose();
        if (status != LIB_STATUS_OK) return status;
    }
    app_softpc_compat_sb_pcm_stream = app_softpc_compat_idle;
    app_softpc_compat_idle = LIB_NULL;
    if (!app_softpc_compat_sb_pcm_stream) {
        status = lib_audio_pcm_stream_create(&options, &app_softpc_compat_sb_pcm_stream);
        if (status != LIB_STATUS_OK) return status;
    }
    app_softpc_compat_stream_rate = rate;
    status = lib_audio_pcm_stream_set_gain(app_softpc_compat_sb_pcm_stream, &gain, 1u);
    if (status == LIB_STATUS_OK)
        status = lib_audio_pcm_stream_set_notify(app_softpc_compat_sb_pcm_stream,
            app_softpc_compat_sb_pcm_wake, LIB_NULL);
    return status == LIB_STATUS_OK ? status : app_softpc_compat_finish_output(status);
}

lib_status softpc_sb_pcm_write(const lib_u8 *samples, lib_u32 count,
    lib_u32 *accepted)
{
    lib_i16 converted[LIB_AUDIO_PCM_STREAM_MAX_FRAMES_PER_SUBMISSION];
    lib_u32 i;
    if (accepted == LIB_NULL) return LIB_STATUS_INVALID_ARGUMENT;
    *accepted = 0u;
    if (samples == LIB_NULL && count != 0u) return LIB_STATUS_INVALID_ARGUMENT;
    if (count > LIB_AUDIO_PCM_STREAM_MAX_FRAMES_PER_SUBMISSION)
        return LIB_STATUS_LIMIT_EXCEEDED;
    if (app_softpc_compat_sb_pcm_stream == LIB_NULL) return LIB_STATUS_INVALID_STATE;
    for (i = 0u; i < count; ++i)
        converted[i] = (lib_i16)(((lib_i32)samples[i] - 128) * 256);
    return lib_audio_pcm_stream_enqueue(app_softpc_compat_sb_pcm_stream, converted,
        count, accepted);
}

lib_status softpc_sb_pcm_progress(lib_audio_pcm_progress *progress)
{
    if (app_softpc_compat_sb_pcm_stream == LIB_NULL) return LIB_STATUS_INVALID_STATE;
    return lib_audio_pcm_stream_progress(app_softpc_compat_sb_pcm_stream, progress);
}

lib_status softpc_sb_pcm_set_gain(lib_u16 gain)
{
    if (app_softpc_compat_sb_pcm_stream == LIB_NULL) return LIB_STATUS_INVALID_STATE;
    return lib_audio_pcm_stream_set_gain(app_softpc_compat_sb_pcm_stream, &gain, 1u);
}

lib_status softpc_sb_pcm_set_active(lib_bool active, lib_u32 *pending)
{
    if (app_softpc_compat_sb_pcm_stream == LIB_NULL) return LIB_STATUS_INVALID_STATE;
    return active ? lib_audio_pcm_stream_set_active(app_softpc_compat_sb_pcm_stream, LIB_TRUE) :
        lib_audio_pcm_stream_pause(app_softpc_compat_sb_pcm_stream, pending);
}

lib_status softpc_sb_pcm_clear(void)
{
    if (app_softpc_compat_sb_pcm_stream == LIB_NULL) return LIB_STATUS_INVALID_STATE;
    return lib_audio_pcm_stream_clear(app_softpc_compat_sb_pcm_stream);
}
