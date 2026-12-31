#ifndef DLL_SOFTPC_COMPAT_AUDIO_H
#define DLL_SOFTPC_COMPAT_AUDIO_H

#include "lib/types/scalar_interface.h"

/* The application creates and joins this product presentation worker. The
 * original device callback only updates its tone request. */
lib_status dll_softpc_compat_platform_audio_start(void);
/* Discard requests from the previous guest run at the original host reset. */
void dll_softpc_compat_platform_audio_reset(void);
/* Failure retains unreleased resources; the VM owner must keep process-wide
 * admission closed until shutdown succeeds. */
lib_status dll_softpc_compat_platform_audio_shutdown(void);

#endif
