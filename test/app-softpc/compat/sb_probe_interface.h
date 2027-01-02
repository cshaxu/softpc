#ifndef APP_SOFTPC_COMPAT_TEST_SB_PROBE_INTERFACE_H
#define APP_SOFTPC_COMPAT_TEST_SB_PROBE_INTERFACE_H

#include "lib/types/scalar_interface.h"

/* Device-side observations and acceptance limits for the XP host ports.
 * No driver or Lib Audio implementation state is exposed. */
typedef struct app_softpc_compat_test_sb_port {
    lib_u8 pcm_bytes[65536];
    lib_u32 pcm_count, pcm_budget;
    lib_status pcm_status;
    lib_u64 pcm_epoch, pcm_consumed, pcm_prior;
    lib_status progress_status;
    lib_u32 output_rate, gain_calls, open_calls;
    lib_u16 output_gain;
    lib_status gain_status;
    lib_status open_status, close_status;
    lib_status active_status;
    lib_bool output_active;
    lib_bool midi_opened;
    lib_status midi_open_status;
    unsigned close_calls;
    lib_status midi_cancel_failure;
    lib_status midi_write_status;
    lib_u32 midi_writes;
    lib_u32 midi_resets;
    lib_u32 midi_oversize_reports;
    lib_u8 midi_message[4096];
    lib_u32 midi_length;
    lib_u16 midi_gain;
    lib_u32 midi_gain_calls;
} app_softpc_compat_test_sb_port;

extern app_softpc_compat_test_sb_port app_softpc_compat_test_sb;

#endif
