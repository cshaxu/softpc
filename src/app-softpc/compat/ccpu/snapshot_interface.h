#ifndef APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_H
#define APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_H

#include <stdint.h>

/*
 * This is the narrow standalone port ABI for copied CCPU state.  It is not
 * the on-disk snapshot format: VM owns that later encoding.  No field here
 * may be a host pointer, function address, native handle, or C stack value.
 */

enum {
    APP_SOFTPC_COMPAT_CCPU_SEGMENT_COUNT = 6,
    APP_SOFTPC_COMPAT_CCPU_DEBUG_REGISTER_COUNT = 8,
    APP_SOFTPC_COMPAT_CCPU_TEST_REGISTER_COUNT = 8,
    APP_SOFTPC_COMPAT_CCPU_TLB_SET_COUNT = 4,
    APP_SOFTPC_COMPAT_CCPU_TLB_ENTRY_COUNT = 8,
    APP_SOFTPC_COMPAT_CCPU_FAST_TLB_PAGE_COUNT = 1048576,
    APP_SOFTPC_COMPAT_CCPU_FAST_TLB_ADDRESS_COUNT = 128,
    APP_SOFTPC_COMPAT_CCPU_FPU_STACK_COUNT = 8
};

typedef struct app_softpc_compat_ccpu_segment_state {
    uint32_t base;
    uint32_t limit;
    uint16_t selector;
    uint16_t access_rights;
} app_softpc_compat_ccpu_segment_state;

typedef struct app_softpc_compat_ccpu_register_state {
    uint32_t eax, ecx, edx, ebx, esp, ebp, esi, edi;
    uint32_t eip, eflags;
    uint32_t cr0, cr2, cr3, cpl;
    uint32_t gdt_base, idt_base, ldt_base, tr_base;
    uint32_t ldt_limit, tr_limit;
    uint16_t gdt_limit, idt_limit, ldt_selector, tr_selector, tr_access_rights;
    app_softpc_compat_ccpu_segment_state segments[APP_SOFTPC_COMPAT_CCPU_SEGMENT_COUNT];
} app_softpc_compat_ccpu_register_state;

typedef struct app_softpc_compat_ccpu_execution_state {
    uint32_t debug_registers[APP_SOFTPC_COMPAT_CCPU_DEBUG_REGISTER_COUNT];
    uint32_t test_registers[APP_SOFTPC_COMPAT_CCPU_TEST_REGISTER_COUNT];
    uint32_t interrupt_map;
    uint32_t debug_exception_pending;
} app_softpc_compat_ccpu_execution_state;

/* Copied fields follow the original x86 TLB slot; disk encoding is explicit. */
typedef struct app_softpc_compat_ccpu_tlb_entry_state {
    uint32_t linear_page;
    uint32_t physical_page;
    uint32_t valid;
    uint32_t dirty;
    uint32_t mode;
} app_softpc_compat_ccpu_tlb_entry_state;

typedef struct softpc_ccpu_tlb_state {
    app_softpc_compat_ccpu_tlb_entry_state entries[APP_SOFTPC_COMPAT_CCPU_TLB_SET_COUNT]
        [APP_SOFTPC_COMPAT_CCPU_TLB_ENTRY_COUNT];
    uint32_t next_set[APP_SOFTPC_COMPAT_CCPU_TLB_ENTRY_COUNT];
    uint32_t page_address[APP_SOFTPC_COMPAT_CCPU_FAST_TLB_ADDRESS_COUNT];
} softpc_ccpu_tlb_state;

typedef struct app_softpc_compat_ccpu_fpu_stack_state {
    uint64_t value_bits;
    uint32_t tag;
} app_softpc_compat_ccpu_fpu_stack_state;

typedef struct app_softpc_compat_ccpu_fpu_state {
    uint32_t control, status;
    uint32_t last_selector, last_offset, fea, fds, fip, fop, fcs;
    uint32_t pop_stack, double_pop, unordered, reverse;
    uint32_t address_size_32, protected_mode, exception_pending;
    uint32_t delayed_interrupt, delayed_exception_eip;
    app_softpc_compat_ccpu_fpu_stack_state stack[APP_SOFTPC_COMPAT_CCPU_FPU_STACK_COUNT];
} app_softpc_compat_ccpu_fpu_state;

typedef struct app_softpc_compat_ccpu_sas_state {
    uint32_t memory_bytes;
    uint32_t page_type_bytes;
    uint32_t wrap_mask;
} app_softpc_compat_ccpu_sas_state;

/* TLB buffers use the archive-owned SOFTPC_CCPU_FAST_TLB_PAGE_COUNT allocation. */
void softpc_ccpu_snapshot_capture_tlb(softpc_ccpu_tlb_state *state,
    uint8_t *page_index);
void softpc_ccpu_snapshot_restore_tlb(const softpc_ccpu_tlb_state *state,
    const uint8_t *page_index);

#endif
