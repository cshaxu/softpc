#ifndef DLL_SOFTPC_COMPAT_HDD_MEDIA_H
#define DLL_SOFTPC_COMPAT_HDD_MEDIA_H

#include "mirror_types_interface.h"

/* Private host-media configuration bridge.  Original CMOS/config callbacks
   ask the platform for the attached fixed-media path; the image backend owns
   that attachment state. */
const CHAR *dll_softpc_compat_hdd_media_config_path(unsigned int index);

#endif
