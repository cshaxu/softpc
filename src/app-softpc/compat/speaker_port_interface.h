#ifndef APP_SOFTPC_COMPAT_SPEAKER_PORT_H
#define APP_SOFTPC_COMPAT_SPEAKER_PORT_H

/* Only the machine executor enters the original speaker controller. */
#define host_ica_lock()
#define host_ica_unlock()
void softpc_standalone_audio_set_tone(ULONG frequency, ULONG duration);

#endif
