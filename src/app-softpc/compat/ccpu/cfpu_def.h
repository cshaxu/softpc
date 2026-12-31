#ifndef APP_SOFTPC_COMPAT_CCPU_CFPU_DEF_H
#define APP_SOFTPC_COMPAT_CCPU_CFPU_DEF_H

#include "../../softpc.new/host/inc/cfpu_def.h"
#include <fenv.h>

/* Keep original FPU types; Compat owns the host floating-point environment. */
#define FP_X_OFL FE_OVERFLOW
#define FP_X_UFL FE_UNDERFLOW
#define FP_X_IMP FE_INEXACT
#define fpgetsticky() fetestexcept(FE_ALL_EXCEPT)

#undef HostClearExceptions
#undef HostSetRoundToNearest
#undef HostSetRoundDown
#undef HostSetRoundUp
#undef HostSetRoundToZero

#define HostClearExceptions()           ((VOID)feclearexcept(FE_ALL_EXCEPT))
#define HostSetRoundToNearest()         ((VOID)fesetround(FE_TONEAREST))
#define HostSetRoundDown()              ((VOID)fesetround(FE_DOWNWARD))
#define HostSetRoundUp()                ((VOID)fesetround(FE_UPWARD))
#define HostSetRoundToZero()            ((VOID)fesetround(FE_TOWARDZERO))

#endif
