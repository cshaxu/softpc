#ifndef APP_SOFTPC_COMPAT_BIOS_RESET_HOST_DEF_H
#define APP_SOFTPC_COMPAT_BIOS_RESET_HOST_DEF_H

/* Keep original reset.c pristine: standalone excludes only the absent LIM
   product layer after importing the selected original host definition. */
#include "../../softpc.new/host/inc/host_def.h"
#undef LIM

#endif
