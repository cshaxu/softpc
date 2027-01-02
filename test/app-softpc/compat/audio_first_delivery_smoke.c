#include "mirror_types_interface.h"
#include "../../lib/audio/pcm/probe_interface.h"
#include "lib/base/sync_interface.h"
#include "lib/audio/pcm/stream_interface.h"

#include <assert.h>

const lib_u32 lib_audio_pcm_test_probe_rate = 48000u;
const lib_u32 lib_audio_pcm_test_probe_gain_rate = 0;
const lib_u32 lib_audio_pcm_test_probe_wait_ms = 0;
static lib_base_sync_event *app_softpc_compat_test_first_delivery;

void HostPpiState(IU8 value);

void lib_audio_pcm_test_probe_samples(lib_u32 rate, const lib_i16 *samples, lib_u32 frame_count)
{
    lib_bool saw_positive = LIB_FALSE;
    lib_bool saw_negative = LIB_FALSE;
    lib_u32 index;

    assert(rate == lib_audio_pcm_test_probe_rate);
    for (index = 0u; index < frame_count; ++index) {
        saw_positive |= samples[index] > 0;
        saw_negative |= samples[index] < 0;
    }
    assert(saw_positive == saw_negative);
    if (saw_positive) assert(lib_base_sync_event_signal(app_softpc_compat_test_first_delivery) == LIB_STATUS_OK);
}

#include "compat/audio.c"

void HostPpiState(IU8 value) { (void)value; }

int main(void)
{
    assert(lib_base_sync_event_create(LIB_BASE_SYNC_EVENT_AUTO_RESET,
        &app_softpc_compat_test_first_delivery) == LIB_STATUS_OK);
    assert(app_softpc_compat_platform_audio_start() == LIB_STATUS_OK);
    softpc_standalone_audio_set_tone(439u, INFINITE);
    assert(lib_base_sync_event_wait(app_softpc_compat_test_first_delivery, 1000u) ==
        LIB_BASE_SYNC_WAIT_SIGNALED);
    assert(app_softpc_compat_platform_audio_shutdown() == LIB_STATUS_OK);
    /* Idle shutdown has no first block to wake the worker. */
    assert(app_softpc_compat_platform_audio_start() == LIB_STATUS_OK);
    assert(app_softpc_compat_platform_audio_shutdown() == LIB_STATUS_OK);
    lib_base_sync_event_destroy(app_softpc_compat_test_first_delivery);
    return 0;
}
