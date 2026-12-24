#include "../fixture_execution_interface.h"
#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
#include "../fixture_time_interface.h"
#include "machine/machine.h"
#include "compat/audio_interface.h"
#include "compat/devices/snapshot_interface.h"
#include "../fixture_cleanup_interface.h"
#include "../fixture_floppy_interface.h"

#include <assert.h>
#include <stdio.h>

#include "insignia.h"
#include "host_def.h"
#include "ios.h"
#include "timer.h"
#include "quick_ev.h"
#include "../../lib/audio/pcm/probe_interface.h"

#ifdef _WIN32
#include <windows.h>

extern BOOL PpiState;
extern ULONG FreqT2;
extern BOOL T2State;
extern ULONG BeepLastFreq;
extern ULONG BeepLastDuration;
/* This smoke links the real Core, Compat and Lib Audio worker.  Only the
   final platform leaf is replaced so it records actual Lib delivery for two
   complete AUDIO.COM-equivalent runs without opening a host audio device. */
const lib_u32 lib_audio_pcm_test_probe_rate = 48000u;
const lib_u32 lib_audio_pcm_test_probe_gain_rate = 11025u;
const lib_u32 lib_audio_pcm_test_probe_wait_ms = 20u; /* Pace the worker like a 1024-frame WaveOut block. */
static volatile LONG app_softpc_machine_test_audio_probe_phase;
typedef struct app_softpc_machine_test_tone_probe {
    volatile LONG frames;
    lib_bool positive, negative;
} app_softpc_machine_test_tone_probe;

static app_softpc_machine_test_tone_probe app_softpc_machine_test_tones[2];
static struct {
    volatile LONG delivery, frames;
} app_softpc_machine_test_programs[2];
static volatile LONG app_softpc_machine_test_audio_probe_program_fast_frames;
static volatile LONG app_softpc_machine_test_audio_probe_sb_frames;

void lib_audio_pcm_test_probe_samples(lib_u32 audio_probe_rate, const lib_i16 *samples, lib_u32 frame_count)
{
    lib_u32 index;
    lib_bool non_silent = LIB_FALSE;
    LONG phase;

    for (index = 0u; index < frame_count; ++index)
        if (samples[index] != 0) non_silent = LIB_TRUE;
    phase = InterlockedCompareExchange(&app_softpc_machine_test_audio_probe_phase, 0, 0);
    if (non_silent != LIB_FALSE && (phase == 1 || phase == 2)) {
        app_softpc_machine_test_tone_probe *tone = &app_softpc_machine_test_tones[phase - 1];
        LONG remaining = 512 - InterlockedCompareExchange(&tone->frames, 0, 0);
        lib_u32 count = frame_count < (lib_u32)remaining ? frame_count : (lib_u32)remaining;
        /* Compare a fixed sample prefix, independent of worker dequeue batches. */
        for (index = 0u; index < count; ++index) {
            assert(samples[index] == 12000 || samples[index] == -12000);
            tone->positive |= samples[index] > 0;
            tone->negative |= samples[index] < 0;
        }
        if (count != 0u) (void)InterlockedAdd(&tone->frames, (LONG)count);
    }
    if (non_silent && (phase == 3 || phase == 4)) {
        unsigned run = phase - 3;
        /* Compare three blocks per run, ignoring output during reset. */
        if (InterlockedCompareExchange(&app_softpc_machine_test_programs[run].delivery, 0, 0) < 3)
            (void)InterlockedAdd(&app_softpc_machine_test_programs[run].frames, (LONG)frame_count);
        (void)InterlockedIncrement(&app_softpc_machine_test_programs[run].delivery);
    }
    if (non_silent != LIB_FALSE && phase == 5)
        (void)InterlockedAdd(&app_softpc_machine_test_audio_probe_program_fast_frames, (LONG)frame_count);
    if (phase == 6) {
        LONG offset = InterlockedCompareExchange(&app_softpc_machine_test_audio_probe_sb_frames, 0, 0);
        assert(audio_probe_rate == 11025u && offset + frame_count <= 64u);
        for (index = 0u; index != frame_count; ++index)
            assert(samples[index] == ((lib_i32)(offset + index) * 4 - 128) * 256);
        (void)InterlockedAdd(&app_softpc_machine_test_audio_probe_sb_frames, (LONG)frame_count);
    }
}

static void app_softpc_machine_test_audio_probe_wait_for_count(volatile LONG *delivered, LONG required)
{
    lib_u64 deadline = app_softpc_test_clock_milliseconds() + 2000u;
    while (InterlockedCompareExchange(delivered, 0, 0) < required &&
        app_softpc_test_clock_milliseconds() < deadline)
        app_softpc_test_sleep_milliseconds(1u);
    assert(InterlockedCompareExchange(delivered, 0, 0) >= required);
}

static void app_softpc_machine_test_audio_probe_run_audio_com(void)
{
    outb(TIMER_MODE_REG, 0xb6u);
    outb(TIMER2_REG, 0x98u);
    outb(TIMER2_REG, 0x0au);
    outb(PPI_GENERAL, 0x03u);
}

static void app_softpc_machine_test_audio_probe_sb_blocks(app_softpc_machine *machine)
{
    unsigned iteration, i;
    /* Real ports -> DSP -> Compat -> Lib worker, without an explicit flush or
       a later producer burst to make the first short block reach the host. */
    for (iteration = 0; iteration != 2; ++iteration) {
        lib_u64 deadline;
        assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
        for (i = 0; i != 64; ++i) {
            lib_u8 value = (lib_u8)(i * 4);
            assert(app_softpc_machine_write_physical(machine, 0x21000 + i,
                &value, 1) == APP_SOFTPC_MACHINE_OK);
        }
        InterlockedExchange(&app_softpc_machine_test_audio_probe_sb_frames, 0);
        InterlockedExchange(&app_softpc_machine_test_audio_probe_phase, 6);
        outb(0x0c, 0); outb(2, 0); outb(2, 0x10);
        outb(3, 63); outb(3, 0); outb(0x83, 2);
        outb(0x0b, 0x49); outb(0x0a, 1);
        outb(0x22c, 0x14); outb(0x22c, 63); outb(0x22c, 0);
        deadline = app_softpc_test_clock_milliseconds() + 2000u;
        while (InterlockedCompareExchange(&app_softpc_machine_test_audio_probe_sb_frames, 0, 0) < 64 &&
            app_softpc_test_clock_milliseconds() < deadline)
            app_softpc_test_sleep_milliseconds(1u);
        assert(InterlockedCompareExchange(&app_softpc_machine_test_audio_probe_sb_frames, 0, 0) == 64);
        dispatch_q_event();
    }
}

/* Enable speaker data first, then run the AUDIO.COM timer/gate sequence.
   A separate gate-only transition must start the continuous tone. */
static void app_softpc_machine_test_audio_probe_execute_audio_com(app_softpc_machine *machine)
{
    assert(app_softpc_test_execute(machine, X86_DEBUG_EXECUTION_BREAK_LINEAR, 0x7c17u) == APP_SOFTPC_MACHINE_OK);
    assert(PpiState != FALSE);
}

#endif

extern void host_timer2_waveform(int delay, ULONG loclocks, ULONG hiclocks,
    int lohi, int repeat);

static void app_softpc_machine_test_make_boot_disk(const char *path)
{
    static const unsigned char program[] = {
        0xb0u,0x02u,0xe6u,0x61u,0xb0u,0xb6u,0xe6u,0x43u,0xb8u,0x98u,0x0au,0xe6u,
        0x42u,0x88u,0xe0u,0xe6u,0x42u,0xe4u,0x61u,0x0cu,
        0x03u,0xe6u,0x61u,0xebu,0xfeu
    };
    unsigned char sector[512] = { 0 };
    lib_memory_copy(sector, program, sizeof(program));
    app_softpc_test_write_floppy(path, sector);
}


static void app_softpc_machine_test_ppi_snapshot_matrix(void)
{
    unsigned mode, value, other;
    softpc_device_pit_state saved_pit;
    softpc_device_ppi_state saved_ppi, actual;
    for (mode = 0; mode < 6; ++mode)
        for (value = 0; value < 4; ++value)
            for (other = 0; other < 4; ++other) {
                outb(PPI_GENERAL, 0);
                outb(TIMER_MODE_REG, (half_word)(0xb0u | (mode << 1)));
                outb(TIMER2_REG, 0x98);
                outb(TIMER2_REG, 0x0a);
                outb(PPI_GENERAL, (half_word)value);
                softpc_device_snapshot_capture_pit(&saved_pit);
                softpc_device_snapshot_capture_ppi(&saved_ppi);
                outb(PPI_GENERAL, (half_word)other);
                assert(softpc_device_snapshot_restore_pit(&saved_pit));
                softpc_device_snapshot_restore_ppi(&saved_ppi);
                softpc_device_snapshot_capture_ppi(&actual);
                assert(actual.register_value == saved_ppi.register_value);
                assert((PpiState != FALSE) == ((value & 2u) != 0));
                if ((mode == 2 || mode == 3) && value == 3) {
                    assert(FreqT2 > 10u);
                    assert(BeepLastFreq == FreqT2);
                }
                if (mode == 3 && (value & 1u)) {
                    outb(PPI_GENERAL, (half_word)(value ^ 1u));
                    softpc_device_snapshot_capture_pit(&saved_pit);
                    assert(saved_pit.counter[2].gate == GATE_SIGNAL_LOW);
                }
                outb(PPI_GENERAL, (half_word)(value ^ 2u));
                assert((PpiState != FALSE) == ((value & 2u) == 0));
                outb(PPI_GENERAL, (half_word)value);
                assert((PpiState != FALSE) == ((value & 2u) != 0));
            }
    outb(PPI_GENERAL, 0);
}

static void app_softpc_machine_test_verify_delivery(app_softpc_machine *machine)
{
    softpc_device_pit_state pit;
    softpc_device_snapshot_capture_pit(&pit);
#ifdef _WIN32
    /* Both executions are the actual DOS fixture program, not direct calls
       to the presentation boundary. */
    for (unsigned run = 0; run < 2; ++run) {
        InterlockedExchange(&app_softpc_machine_test_audio_probe_phase, 3 + run);
        app_softpc_machine_test_audio_probe_execute_audio_com(machine);
        app_softpc_machine_test_audio_probe_wait_for_count(&app_softpc_machine_test_programs[run].delivery, 3);
        assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    }
    assert(InterlockedCompareExchange(&app_softpc_machine_test_programs[0].frames, 0, 0) * 4 >=
        InterlockedCompareExchange(&app_softpc_machine_test_programs[1].frames, 0, 0) * 3);
    assert(InterlockedCompareExchange(&app_softpc_machine_test_programs[1].frames, 0, 0) * 4 >=
        InterlockedCompareExchange(&app_softpc_machine_test_programs[0].frames, 0, 0) * 3);

    /* Continuous guest execution to the breakpoint requires no host yield.
       The existing Audio producer must then sustain the programmed tone. */
    InterlockedExchange(&app_softpc_machine_test_audio_probe_phase, 5);
    app_softpc_machine_test_audio_probe_execute_audio_com(machine);
    app_softpc_test_sleep_milliseconds(250u);
    assert(InterlockedCompareExchange(&app_softpc_machine_test_audio_probe_program_fast_frames, 0, 0) >= 2048);
#endif

    /* These are AUDIO.COM's PIT writes: channel 2, square wave, divisor
       0x0a98. The later PPI write is therefore its first guest-visible gate
       transition, not a test-only direct host callback. */
#ifdef _WIN32
    InterlockedExchange(&app_softpc_machine_test_audio_probe_phase, 1);
    app_softpc_machine_test_audio_probe_run_audio_com();
    app_softpc_machine_test_audio_probe_wait_for_count(&app_softpc_machine_test_tones[0].frames, 512);
#else
    outb(TIMER_MODE_REG, 0xb6u);
    outb(TIMER2_REG, 0x98u);
    outb(TIMER2_REG, 0x0au);
    outb(PPI_GENERAL, 0x03u);
#endif
    softpc_device_snapshot_capture_pit(&pit);
    assert(pit.counter[2].gate == GATE_SIGNAL_RISE);
    assert(PpiState == TRUE);
    assert(T2State == TRUE);
    assert(FreqT2 > 10u && FreqT2 < 20000u);
    assert(BeepLastFreq == FreqT2);
    assert(BeepLastDuration == INFINITE);

    /* A second original PIT waveform changes only the requested playback
       tone; the host worker remains a presentation sink and never feeds a
       synthesized timing event back into the guest. */
    host_timer2_waveform(0, 298u, 299u, 0, 1);
    assert(FreqT2 > 10u && FreqT2 < 20000u);
    assert(BeepLastFreq == FreqT2);
    assert(BeepLastDuration == INFINITE);

    /* Clearing both original PPI bits stops the same state machine. */
    outb(PPI_GENERAL, 0x00u);
    assert(PpiState == FALSE);
    assert(T2State == FALSE);
    assert(BeepLastFreq == 0u);
    assert(BeepLastDuration == 0u);

#ifdef _WIN32
    /* A second guest invocation must reach the same Lib delivery boundary.
       Repeat the full original port sequence rather than calling the Compat
       sink directly. */
    InterlockedExchange(&app_softpc_machine_test_audio_probe_phase, 2);
    app_softpc_machine_test_audio_probe_run_audio_com();
    app_softpc_machine_test_audio_probe_wait_for_count(&app_softpc_machine_test_tones[1].frames, 512);
    outb(PPI_GENERAL, 0x00u);
    assert(PpiState == FALSE);
    assert(T2State == FALSE);
    assert(BeepLastFreq == 0u);
    assert(BeepLastDuration == 0u);
    assert(InterlockedCompareExchange(&app_softpc_machine_test_tones[0].frames, 0, 0) == 512);
    assert(InterlockedCompareExchange(&app_softpc_machine_test_tones[1].frames, 0, 0) == 512);
    assert(app_softpc_machine_test_tones[0].positive != LIB_FALSE && app_softpc_machine_test_tones[0].negative != LIB_FALSE);
    assert(app_softpc_machine_test_tones[1].positive != LIB_FALSE && app_softpc_machine_test_tones[1].negative != LIB_FALSE);
#endif
}

int main(int argc, char **argv)
{
    const char *path = "softpc-sound-smoke.img";
    app_softpc_machine_options options = { path, NULL };
    app_softpc_machine *machine = NULL;
    softpc_device_ppi_state ppi;
    int delivery;

    assert(argc == 2);
    delivery = lib_text_compare(argv[1], "delivery") == 0;
    assert(delivery || lib_text_compare(argv[1], "ppi") == 0);
    app_softpc_machine_test_make_boot_disk(path);
    /* The production VM starts Compat's host-audio sink around the recovered
       machine.  This direct machine smoke must do the same before it can
       observe the real PPI -> Compat -> Lib handoff. */
    assert(app_softpc_compat_platform_audio_start() == LIB_STATUS_OK);
    assert(app_softpc_machine_create(&options, &machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    softpc_device_snapshot_capture_ppi(&ppi);
    assert(ppi.register_value == 0u);

    if (delivery)
        app_softpc_machine_test_verify_delivery(machine);
    else
        app_softpc_machine_test_ppi_snapshot_matrix();

    /* Original reset.c clears the same Timer-2/PPI path. A standalone audio
       worker must therefore have no tone or guest state to retain across a
       cold reset. */
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    assert(BeepLastFreq == 0u);
    assert(BeepLastDuration == 0u);

    assert(app_softpc_compat_platform_audio_shutdown() == LIB_STATUS_OK);
#ifdef _WIN32
    if (delivery) app_softpc_machine_test_audio_probe_sb_blocks(machine);
#endif
    assert(app_softpc_machine_destroy(machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_test_remove_image(path));
    return 0;
}
