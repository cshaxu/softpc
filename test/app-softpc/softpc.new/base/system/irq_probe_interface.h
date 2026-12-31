#ifndef SOFTPC_TEST_IRQ_PROBE_INTERFACE_H
#define SOFTPC_TEST_IRQ_PROBE_INTERFACE_H

typedef struct {
    unsigned char master, slave;
} softpc_test_irq_masks;

void softpc_test_irq_configure(unsigned controller, unsigned slave, unsigned automatic);
void softpc_test_irq_raise(unsigned controller, unsigned line);
void softpc_test_irq_eoi(unsigned slave);
/* Leave both PICs masked until the caller verifies CPU rejection. */
softpc_test_irq_masks softpc_test_irq_reject(void);
void softpc_test_irq_restore(softpc_test_irq_masks masks);

#endif
