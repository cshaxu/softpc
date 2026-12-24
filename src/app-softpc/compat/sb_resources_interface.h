#ifndef APP_SOFTPC_COMPAT_SB_RESOURCES_H
#define APP_SOFTPC_COMPAT_SB_RESOURCES_H

#include "app-softpc/sb_config_interface.h"
#include "lib/types/scalar_interface.h"

/* The machine selects the cold-start or saved profile before hardware reset. */
int softpc_host_configure_sb(lib_u8 resources);

#endif
