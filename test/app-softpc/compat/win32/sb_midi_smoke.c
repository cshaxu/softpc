#include <windows.h>
#include <mmsystem.h>
#include <assert.h>
#include "compat/sb_midi_interface.h"
#include "compat/ccpu/lifecycle_interface.h"

/* Link the real MIDI transport and scheduler. Only native device calls
 * and the blocking boundary are controlled, without opening a synthesizer. */
extern long simulate_level;
static DWORD app_softpc_compat_win32_test_volume;
static MMRESULT app_softpc_compat_win32_test_open_error, app_softpc_compat_win32_test_close_error, app_softpc_compat_win32_test_volume_error, app_softpc_compat_win32_test_send_error;
static unsigned app_softpc_compat_win32_test_notes, app_softpc_compat_win32_test_messages, app_softpc_compat_win32_test_closed;
static int app_softpc_compat_win32_test_hold, app_softpc_compat_win32_test_stop, app_softpc_compat_win32_test_fail_wait, app_softpc_compat_win32_test_fail_signal;
static MIDIHDR *app_softpc_compat_win32_test_headers[LIB_AUDIO_MIDI_SYSEX_CAPACITY];
static unsigned app_softpc_compat_win32_test_pending;

static MMRESULT WINAPI app_softpc_compat_win32_test_open(HMIDIOUT *out, UINT id, DWORD_PTR callback, DWORD_PTR context, DWORD flags)
{
    (void)id; (void)context;
    assert(callback && flags == CALLBACK_EVENT);
    if (!app_softpc_compat_win32_test_open_error) *out = (HMIDIOUT)&app_softpc_compat_win32_test_volume;
    return app_softpc_compat_win32_test_open_error;
}
static MMRESULT WINAPI app_softpc_compat_win32_test_close(HMIDIOUT out)
{
    assert(out && !app_softpc_compat_win32_test_pending);
    if (!app_softpc_compat_win32_test_close_error) ++app_softpc_compat_win32_test_closed;
    return app_softpc_compat_win32_test_close_error;
}
static MMRESULT WINAPI app_softpc_compat_win32_test_reset(HMIDIOUT out)
{
    assert(out);
    while (app_softpc_compat_win32_test_pending) app_softpc_compat_win32_test_headers[--app_softpc_compat_win32_test_pending]->dwFlags |= MHDR_DONE;
    return MMSYSERR_NOERROR;
}
static MMRESULT WINAPI app_softpc_compat_win32_test_short(HMIDIOUT out, DWORD packed)
{
    assert(out && packed == 0x7f3c90u);
    ++app_softpc_compat_win32_test_notes;
    return app_softpc_compat_win32_test_send_error;
}
static MMRESULT WINAPI app_softpc_compat_win32_test_prepare(HMIDIOUT out, MIDIHDR *header, UINT size)
{
    assert(out && size == sizeof(*header));
    header->dwFlags = MHDR_PREPARED;
    return MMSYSERR_NOERROR;
}
static MMRESULT WINAPI app_softpc_compat_win32_test_send(HMIDIOUT out, MIDIHDR *header, UINT size)
{
    assert(out && size == sizeof(*header) && header->dwFlags == MHDR_PREPARED);
    if (app_softpc_compat_win32_test_hold) {
        assert(app_softpc_compat_win32_test_pending < LIB_AUDIO_MIDI_SYSEX_CAPACITY);
        app_softpc_compat_win32_test_headers[app_softpc_compat_win32_test_pending++] = header;
        header->dwFlags |= MHDR_INQUEUE;
    } else header->dwFlags |= MHDR_DONE;
    ++app_softpc_compat_win32_test_messages;
    return MMSYSERR_NOERROR;
}
static MMRESULT WINAPI app_softpc_compat_win32_test_unprepare(HMIDIOUT out, MIDIHDR *header, UINT size)
{
    assert(out && size == sizeof(*header) && (header->dwFlags & MHDR_DONE));
    return MMSYSERR_NOERROR;
}
static MMRESULT WINAPI app_softpc_compat_win32_test_get(HMIDIOUT out, DWORD *value)
{
    assert(out);
    *value = app_softpc_compat_win32_test_volume;
    return app_softpc_compat_win32_test_volume_error;
}
static MMRESULT WINAPI app_softpc_compat_win32_test_set(HMIDIOUT out, DWORD value)
{
    assert(out);
    if (!app_softpc_compat_win32_test_volume_error) app_softpc_compat_win32_test_volume = value;
    return app_softpc_compat_win32_test_volume_error;
}

extern __typeof__(&SetEvent) app_softpc_compat_win32_test_real_signal __asm__("___real__imp__SetEvent@4");
static BOOL WINAPI app_softpc_compat_win32_test_signal(HANDLE event)
{ return !app_softpc_compat_win32_test_fail_signal && app_softpc_compat_win32_test_real_signal(event); }

static DWORD WINAPI app_softpc_compat_win32_test_wait(DWORD count, const HANDLE *events, BOOL all, DWORD timeout)
{
    assert(count == 2 && !all && timeout == INFINITE);
    app_softpc_compat_win32_test_hold = 0;
    if (app_softpc_compat_win32_test_fail_wait) return WAIT_FAILED;
    if (app_softpc_compat_win32_test_stop) app_softpc_compat_ccpu_lifecycle_request_exit();
    while (app_softpc_compat_win32_test_pending) app_softpc_compat_win32_test_headers[--app_softpc_compat_win32_test_pending]->dwFlags |= MHDR_DONE;
    return WaitForSingleObject(events[0], 0) == WAIT_OBJECT_0 ? WAIT_OBJECT_0 : WAIT_OBJECT_0 + 1;
}

__typeof__(&midiOutOpen) app_softpc_compat_win32_test_open_import __asm__("___wrap__imp__midiOutOpen@20") = app_softpc_compat_win32_test_open;
__typeof__(&midiOutClose) app_softpc_compat_win32_test_close_import __asm__("___wrap__imp__midiOutClose@4") = app_softpc_compat_win32_test_close;
__typeof__(&midiOutReset) app_softpc_compat_win32_test_reset_import __asm__("___wrap__imp__midiOutReset@4") = app_softpc_compat_win32_test_reset;
__typeof__(&midiOutShortMsg) app_softpc_compat_win32_test_short_import __asm__("___wrap__imp__midiOutShortMsg@8") = app_softpc_compat_win32_test_short;
__typeof__(&midiOutLongMsg) app_softpc_compat_win32_test_send_import __asm__("___wrap__imp__midiOutLongMsg@12") = app_softpc_compat_win32_test_send;
__typeof__(&midiOutPrepareHeader) app_softpc_compat_win32_test_prepare_import __asm__("___wrap__imp__midiOutPrepareHeader@12") = app_softpc_compat_win32_test_prepare;
__typeof__(&midiOutUnprepareHeader) app_softpc_compat_win32_test_unprepare_import __asm__("___wrap__imp__midiOutUnprepareHeader@12") = app_softpc_compat_win32_test_unprepare;
__typeof__(&midiOutGetVolume) app_softpc_compat_win32_test_get_import __asm__("___wrap__imp__midiOutGetVolume@8") = app_softpc_compat_win32_test_get;
__typeof__(&midiOutSetVolume) app_softpc_compat_win32_test_set_import __asm__("___wrap__imp__midiOutSetVolume@8") = app_softpc_compat_win32_test_set;
__typeof__(&SetEvent) app_softpc_compat_win32_test_signal_import __asm__("___wrap__imp__SetEvent@4") = app_softpc_compat_win32_test_signal;
__typeof__(&WaitForMultipleObjects) app_softpc_compat_win32_test_wait_import __asm__("___wrap__imp__WaitForMultipleObjects@16") = app_softpc_compat_win32_test_wait;

static const lib_u8 app_softpc_compat_win32_test_note[] = {0x90, 60, 127}, app_softpc_compat_win32_test_sysex[] = {0xf0, 1, 0xf7};

static void app_softpc_compat_win32_test_fill(void)
{
    app_softpc_compat_win32_test_hold = 1;
    for (unsigned i = 0; i < LIB_AUDIO_MIDI_SYSEX_CAPACITY; ++i)
        assert(softpc_sb_midi_write(app_softpc_compat_win32_test_sysex, 3) == LIB_STATUS_OK);
}

static void app_softpc_compat_win32_test_playback(void)
{
    app_softpc_compat_win32_test_volume = MAKELONG(12000, 23000);
    assert(softpc_sb_midi_open(32000) == LIB_STATUS_OK);
    assert(softpc_sb_midi_open(32000) == LIB_STATUS_INVALID_STATE);
    assert(app_softpc_compat_win32_test_volume == MAKELONG(32000, 32000));
    app_softpc_compat_win32_test_fill();
    assert(app_softpc_compat_sb_midi_cancel() == LIB_STATUS_OK);
    assert(softpc_sb_midi_write(app_softpc_compat_win32_test_note, 3) == LIB_STATUS_OK && app_softpc_compat_win32_test_notes == 1);
    app_softpc_compat_win32_test_fill();
    assert(softpc_sb_midi_write(app_softpc_compat_win32_test_sysex, 3) == LIB_STATUS_OK);
    assert(app_softpc_compat_win32_test_messages == 2u * LIB_AUDIO_MIDI_SYSEX_CAPACITY + 1u);
    app_softpc_compat_win32_test_fill();
    simulate_level = 1; /* CCPU consumes exit only inside an active invocation. */
    app_softpc_compat_win32_test_stop = 1;
    assert(app_softpc_compat_sb_midi_cancel() == LIB_STATUS_OK);
    assert(softpc_sb_midi_write(app_softpc_compat_win32_test_sysex, 3) == LIB_STATUS_INVALID_STATE);
    assert(softpc_sb_midi_write(app_softpc_compat_win32_test_note, 3) == LIB_STATUS_INVALID_STATE && app_softpc_compat_win32_test_notes == 1);
    app_softpc_compat_win32_test_stop = 0;
    app_softpc_compat_ccpu_lifecycle_clear_exit();
    simulate_level = 0;
    assert(softpc_sb_midi_reset() == LIB_STATUS_OK);
    assert(softpc_sb_midi_gain(40000) == LIB_STATUS_OK);
    assert(softpc_sb_midi_close() == LIB_STATUS_OK && app_softpc_compat_win32_test_closed == 1);
    assert(app_softpc_compat_win32_test_volume == MAKELONG(12000, 23000));
    for (unsigned change = 0; change < 2; ++change) {
        assert(softpc_sb_midi_open(32000) == LIB_STATUS_OK);
        app_softpc_compat_win32_test_volume = MAKELONG(111, 222);
        if (change) assert(softpc_sb_midi_gain(16000) == LIB_STATUS_OK);
        assert(softpc_sb_midi_close() == LIB_STATUS_OK && app_softpc_compat_win32_test_volume == MAKELONG(111, 222));
    }
}

static void app_softpc_compat_win32_test_failures(void)
{
    app_softpc_compat_win32_test_volume_error = MMSYSERR_NOTSUPPORTED;
    assert(softpc_sb_midi_open(32000) == LIB_STATUS_OK);
    assert(softpc_sb_midi_write(app_softpc_compat_win32_test_note, 3) == LIB_STATUS_OK);
    assert(softpc_sb_midi_gain(16000) == LIB_STATUS_UNSUPPORTED);
    app_softpc_compat_win32_test_close_error = MMSYSERR_ERROR;
    assert(app_softpc_compat_sb_midi_dispose() == LIB_STATUS_IO_ERROR);
    assert(softpc_sb_midi_open(32000) == LIB_STATUS_INVALID_STATE);
    app_softpc_compat_win32_test_close_error = app_softpc_compat_win32_test_volume_error = 0;
    /* A successful retry consumes the output but reports its latched failure. */
    assert(softpc_sb_midi_close() == LIB_STATUS_IO_ERROR);
    app_softpc_compat_win32_test_volume_error = MMSYSERR_ERROR;
    assert(softpc_sb_midi_open(32000) == LIB_STATUS_IO_ERROR);
    app_softpc_compat_win32_test_volume_error = 0;
    assert(softpc_sb_midi_open(32000) == LIB_STATUS_OK);
    app_softpc_compat_win32_test_send_error = MMSYSERR_NOTSUPPORTED;
    assert(softpc_sb_midi_write(app_softpc_compat_win32_test_note, 3) == LIB_STATUS_IO_ERROR);
    assert(softpc_sb_midi_close() == LIB_STATUS_UNSUPPORTED);
    app_softpc_compat_win32_test_send_error = 0;
    assert(softpc_sb_midi_open(32000) == LIB_STATUS_OK);
    app_softpc_compat_win32_test_fill();
    app_softpc_compat_win32_test_fail_wait = 1;
    assert(softpc_sb_midi_write(app_softpc_compat_win32_test_sysex, 3) == LIB_STATUS_IO_ERROR);
    app_softpc_compat_win32_test_fail_wait = 0;
    assert(softpc_sb_midi_close() == LIB_STATUS_IO_ERROR);
    assert(softpc_sb_midi_open(32000) == LIB_STATUS_OK);
    app_softpc_compat_win32_test_fail_signal = 1;
    assert(app_softpc_compat_sb_midi_cancel() == LIB_STATUS_IO_ERROR);
    app_softpc_compat_win32_test_fail_signal = 0;
    assert(app_softpc_compat_sb_midi_cancel() == LIB_STATUS_OK && softpc_sb_midi_status() == LIB_STATUS_IO_ERROR);
    assert(app_softpc_compat_sb_midi_dispose() == LIB_STATUS_OK && softpc_sb_midi_status() == LIB_STATUS_OK);
}

int main(void)
{
    assert(softpc_sb_midi_open(32000) == LIB_STATUS_INVALID_STATE);
    assert(app_softpc_compat_sb_midi_prepare() == LIB_STATUS_OK);
    assert(app_softpc_compat_sb_midi_prepare() == LIB_STATUS_OK);
    app_softpc_compat_win32_test_open_error = MMSYSERR_BADDEVICEID;
    assert(softpc_sb_midi_open(32000) == LIB_STATUS_UNSUPPORTED);
    app_softpc_compat_win32_test_open_error = 0;
    app_softpc_compat_win32_test_playback();
    app_softpc_compat_win32_test_failures();
    assert(app_softpc_compat_sb_midi_dispose() == LIB_STATUS_OK);
    return 0;
}
