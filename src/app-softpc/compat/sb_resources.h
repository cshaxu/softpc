#ifndef SOFTPC_SB_RESOURCES_H
#define SOFTPC_SB_RESOURCES_H

#include "lib/types/types_interface.h"

/* Zero selects A220 I5 D1. Bit zero identifies the MPU in the device archive. */
enum {
    SOFTPC_SB_240 = 2,
    SOFTPC_SB_IRQ7 = 4,
    SOFTPC_SB_DMA3 = 8
};

/* The machine selects the cold-start or saved profile before hardware reset. */
int softpc_host_configure_sb(lib_u8 resources);

#endif
