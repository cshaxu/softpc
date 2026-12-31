#ifndef SOFTPC_TEST_INSTRUCTION_INTERFACE_H
#define SOFTPC_TEST_INSTRUCTION_INTERFACE_H

/* The fixture owns the machine. The probe sets up the CPU after each
 * reset and inspects the guest result at the requested breakpoint. */
typedef struct {
    void (*reset)(void *context);
    void (*execute)(void *context, unsigned long address);
    void *context;
} softpc_test_cpu;

int softpc_test_x87_span(const softpc_test_cpu *cpu);
int softpc_test_x87_page(const softpc_test_cpu *cpu);
int softpc_test_bit_index(const softpc_test_cpu *cpu);

#endif
