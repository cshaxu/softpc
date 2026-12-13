#include "../../softpc.new/base/inc/cpu4.h"

#include "../ccpu/lifecycle.h"

/* CPU_40's selected CCPU representation reserves bit 14 for reset. */
#define CPU_RESET_EXCEPTION_MASK (1u << 14)
