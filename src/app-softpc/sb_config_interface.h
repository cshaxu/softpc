#ifndef APP_SOFTPC_SB_CONFIG_H
#define APP_SOFTPC_SB_CONFIG_H

/* Zero selects A220 I5 D1. Bit zero identifies the MPU in the device archive. */
enum {
    SOFTPC_SB_240 = 2,
    SOFTPC_SB_IRQ7 = 4,
    SOFTPC_SB_DMA3 = 8
};

#endif
