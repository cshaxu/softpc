#include "lib/types/test_interface.h"
#include "lib/types/scalar_interface.h"
#include "insignia.h"
#include "sndblst.h"
#include "nt_sb.h"

HWAVEOUT HWaveOut;
HMIDIOUT HFM, HMidiOut;
SETVOLUMEPROC SetVolumeProc;
SETMIDIVOLUMEPROC SetMidiVolumeProc;

static lib_u32 applied;
static IU16 voice_gain, midi_gain;

void SbApplyMixer(void)
{
    ++applied;
    voice_gain = MixerGetVoiceGain();
}

void MidiApplyMixer(void)
{
    ++applied;
    midi_gain = MixerGetMidiGain();
}

static void write_register(IU8 index, IU8 value)
{
    MixerAddrWrite(index);
    MixerDataWrite(value);
}

static IU8 read_register(IU8 index)
{
    IU8 value = 0xff;
    MixerAddrWrite(index);
    MixerDataRead(&value);
    return value;
}

int main(void)
{
    static const lib_u32 master_levels[8] = {
        0u, 8191u, 16383u, 24575u, 32767u, 40959u, 49151u, 57343u
    };
    static const lib_u32 voice_levels[4] = { 0u, 16383u, 32767u, 49151u };
    lib_u32 master, channel, before;
    softpc_device_sb_mixer_state saved, restored;

    ResetMixer();
    lib_test_assert(applied == 4u);
    lib_test_assert(read_register(MIXER_MASTER_VOLUME) == 8u);
    lib_test_assert(read_register(MIXER_VOICE_VOLUME) == 4u);
    lib_test_assert(read_register(MIXER_FM_VOLUME) == 8u);
    lib_test_assert(read_register(MIXER_CD_VOLUME) == 0u);
    for (master = 0u; master < 256u; ++master) {
        lib_u32 gain = master_levels[(master >> 1) & 7u];
        write_register(MIXER_MASTER_VOLUME, (IU8)master);
        lib_test_assert(read_register(MIXER_MASTER_VOLUME) == master);
        for (channel = 0u; channel < 256u; ++channel) {
            lib_u32 v = voice_levels[(channel >> 1) & 3u];
            lib_u32 m = master_levels[(channel >> 1) & 7u];
            write_register(MIXER_VOICE_VOLUME, (IU8)channel);
            lib_test_assert(read_register(MIXER_VOICE_VOLUME) == channel);
            lib_test_assert(voice_gain == gain * v / 65535u);
            write_register(MIXER_FM_VOLUME, (IU8)channel);
            lib_test_assert(read_register(MIXER_FM_VOLUME) == channel);
            lib_test_assert(midi_gain == gain * m / 65535u);
            write_register(MIXER_MASTER_VOLUME, 0u);
            lib_test_assert(voice_gain == 0u && midi_gain == 0u);
            write_register(MIXER_MASTER_VOLUME, (IU8)master);
            lib_test_assert(voice_gain == gain * v / 65535u);
            lib_test_assert(midi_gain == gain * m / 65535u);
        }
    }
    for (master = 0; master < 8; ++master) {
        write_register(MIXER_MASTER_VOLUME, (IU8)(master << 1));
        for (channel = 0; channel < 32; ++channel) {
            unsigned voice = channel / 8, midi = channel % 8;
            write_register(MIXER_VOICE_VOLUME, (IU8)(voice << 1));
            write_register(MIXER_FM_VOLUME, (IU8)(midi << 1));
            lib_test_assert(voice_gain == master_levels[master] * voice_levels[voice] / 65535u);
            lib_test_assert(midi_gain == master_levels[master] * master_levels[midi] / 65535u);
        }
    }
    before = applied;
    write_register(MIXER_CD_VOLUME, 0xa5u);
    lib_test_assert(applied == before && read_register(MIXER_CD_VOLUME) == 0xa5u);
    /* XP ignores unknown indices and retains the selected register. */
    MixerAddrWrite(0xffu);
    MixerDataWrite(0x5au);
    lib_test_assert(read_register(MIXER_CD_VOLUME) == 0x5au);
    before = applied;
    lib_test_assert(read_register(MIXER_RESET) == 0xffu);
    lib_test_assert(applied == before + 4u);
    lib_test_assert(read_register(MIXER_MASTER_VOLUME) == 8u);
    lib_test_assert(read_register(MIXER_VOICE_VOLUME) == 4u);
    write_register(MIXER_RESET, 0xffu);
    lib_test_assert(read_register(MIXER_FM_VOLUME) == 8u);
    lib_test_assert(read_register(MIXER_CD_VOLUME) == 0u);
    /* Save with a selected register and preserve every reserved volume bit. */
    write_register(MIXER_MASTER_VOLUME, 0xf3);
    write_register(MIXER_FM_VOLUME, 0xe7);
    write_register(MIXER_VOICE_VOLUME, 0xbd);
    write_register(MIXER_CD_VOLUME, 0xa5);
    softpc_device_snapshot_capture_sb_mixer(&saved);
    ResetMixer();
    before = applied;
    softpc_device_snapshot_restore_sb_mixer(&saved);
    lib_test_assert(applied == before); /* Host recreation owns gain application. */
    softpc_device_snapshot_capture_sb_mixer(&restored);
    lib_test_assert(restored.selected == saved.selected && restored.master == 0xf3 &&
        restored.fm == 0xe7 && restored.voice == 0xbd && restored.cd == 0xa5);
    MixerDataWrite(0x12); /* Must still select CD, without another address write. */
    lib_test_assert(read_register(MIXER_CD_VOLUME) == 0x12);
    return 0;
}
