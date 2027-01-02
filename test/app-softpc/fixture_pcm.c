#include "../lib/audio/pcm/probe_interface.h"
#include "lib/types/test_interface.h"

const lib_u32 lib_audio_pcm_test_probe_rate = 0;
const lib_u32 lib_audio_pcm_test_probe_gain_rate = 0;
const lib_u32 lib_audio_pcm_test_probe_wait_ms = 0;

void lib_audio_pcm_test_probe_samples(lib_u32 rate, const lib_i16 *samples, lib_u32 count)
{
    (void)rate; (void)samples; (void)count;
    lib_test_assert(0);
}
