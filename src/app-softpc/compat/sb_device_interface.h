#ifndef APP_SOFTPC_COMPAT_SB_DEVICE_H
#define APP_SOFTPC_COMPAT_SB_DEVICE_H

#include "insignia.h"
#include "sb_midi_interface.h"

void ResetMidiParser(void);
lib_status SbGetStatus(void);
lib_status SbService(void);
void MidiApplyMixer(void);

void SbApplyMixer(void);
IU16 MixerGetVoiceGain(void);
IU16 MixerGetMidiGain(void);

lib_status DspServiceTransfer(void);
lib_status DspGetStatus(void);
void DspSetRunning(IBOOL running);
void SbSetRunning(IBOOL running);
lib_status MidiSetRunning(IBOOL running);
lib_status DspCloseOutput(void);
void StopDspTransfer(IBOOL reset);

#endif
