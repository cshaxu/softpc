#include "lib/types/memory_interface.h"
#include "archive_interface.h"
#include "abi_interface.h"
#include "lifecycle_interface.h"
#include "mirror_types_interface.h"
#include "host_def.h"
#include "cfpu_def.h"
#include "host_gen.h"
#include "sas.h"
#include "ccpusas4.h"
#include "c_reg.h"
#include "c_debug.h"

extern IU8 *memory_type;
extern IU32 NpxLastSel, NpxLastOff, NpxFEA, NpxFDS, NpxFIP, NpxFOP, NpxFCS, NpxExceptionEIP;
extern BOOL POPST, DOUBLEPOP, UNORDERED, REVERSE;
extern BOOL NPX_ADDRESS_SIZE_32, NPX_PROT_MODE, NpxException;
extern IBOOL NpxIntrNeeded;
extern IU32 getNpxControlReg(void), getNpxStatusReg(void);
extern void setNpxControlReg(IU32), setNpxStatusReg(IU32);
extern void getNpxStackRegs(FPSTACKENTRY *), setNpxStackRegs(FPSTACKENTRY *);

static lib_u32 app_softpc_compat_ccpu_page_type_bytes_for(lib_u32 memory_bytes)
{
    return (memory_bytes + NOWRAP_PROTECTION) >> 12;
}

/* The wire format already stores these three byte arrays consecutively. */
static lib_u64 app_softpc_compat_ccpu_sas_bytes(const app_softpc_compat_ccpu_sas_state *sas)
{
    return (lib_u64)sas->memory_bytes + sas->page_type_bytes +
        APP_SOFTPC_COMPAT_CCPU_FAST_TLB_PAGE_COUNT;
}

void app_softpc_compat_ccpu_archive_dispose(app_softpc_compat_ccpu_archive *archive)
{
    lib_release(archive->memory);
    *archive = (app_softpc_compat_ccpu_archive){0};
}

static int app_softpc_compat_ccpu_archive_allocate(app_softpc_compat_ccpu_archive *archive,
    app_softpc_compat_ccpu_sas_state sas)
{
    if (archive->sas.memory_bytes != sas.memory_bytes) {
        app_softpc_compat_ccpu_archive_dispose(archive);
        if (app_softpc_compat_ccpu_sas_bytes(&sas) > SIZE_MAX) return 0;
        archive->memory = lib_allocate((lib_size)app_softpc_compat_ccpu_sas_bytes(&sas));
        if (archive->memory == NULL) return 0;
        archive->page_types = archive->memory + sas.memory_bytes;
        archive->tlb_page_index = archive->page_types + sas.page_type_bytes;
    }
    archive->sas = sas;
    return 1;
}

int app_softpc_compat_ccpu_archive_capture(app_softpc_compat_ccpu_archive *archive)
{
    app_softpc_compat_ccpu_sas_state sas;
    FPSTACKENTRY fpu_stack[APP_SOFTPC_COMPAT_CCPU_FPU_STACK_COUNT];
    lib_u32 index;

    sas.memory_bytes = Length_of_M_area;
    sas.page_type_bytes = app_softpc_compat_ccpu_page_type_bytes_for(sas.memory_bytes);
    sas.wrap_mask = SasWrapMask;
    if (sas.memory_bytes == 0u || !app_softpc_compat_ccpu_archive_allocate(archive, sas))
        return 0;
    lib_memory_copy(archive->memory, Start_of_M_area, sas.memory_bytes);
    lib_memory_copy(archive->page_types, memory_type, sas.page_type_bytes);
    archive->registers.eax = c_getEAX(); archive->registers.ecx = c_getECX();
    archive->registers.edx = c_getEDX(); archive->registers.ebx = c_getEBX();
    archive->registers.esp = c_getESP(); archive->registers.ebp = c_getEBP();
    archive->registers.esi = c_getESI(); archive->registers.edi = c_getEDI();
    archive->registers.eip = c_getEIP(); archive->registers.eflags = c_getEFLAGS();
    archive->registers.cr0 = c_getCR0(); archive->registers.cr2 = c_getCR2(); archive->registers.cr3 = c_getCR3();
    archive->registers.cpl = c_getCPL();
    archive->registers.gdt_base = c_getGDT_BASE(); archive->registers.gdt_limit = c_getGDT_LIMIT();
    archive->registers.idt_base = c_getIDT_BASE(); archive->registers.idt_limit = c_getIDT_LIMIT();
    archive->registers.ldt_selector = c_getLDT_SELECTOR();
    archive->registers.ldt_base = c_getLDT_BASE(); archive->registers.ldt_limit = c_getLDT_LIMIT();
    archive->registers.tr_selector = c_getTR_SELECTOR();
    archive->registers.tr_base = c_getTR_BASE(); archive->registers.tr_limit = c_getTR_LIMIT();
    archive->registers.tr_access_rights = c_getTR_AR();
#define APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_SEGMENT(slot, name) \
    archive->registers.segments[slot].selector = c_get##name##_SELECTOR(); \
    archive->registers.segments[slot].base = c_get##name##_BASE(); \
    archive->registers.segments[slot].limit = c_get##name##_LIMIT(); \
    archive->registers.segments[slot].access_rights = c_get##name##_AR()
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_SEGMENT(0, ES); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_SEGMENT(1, CS);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_SEGMENT(2, SS); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_SEGMENT(3, DS);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_SEGMENT(4, FS); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_SEGMENT(5, GS);
#undef APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_SEGMENT
    lib_memory_copy(archive->execution.debug_registers, CCPU_DR,
        sizeof(archive->execution.debug_registers));
    lib_memory_copy(archive->execution.test_registers, CCPU_TR,
        sizeof(archive->execution.test_registers));
    archive->execution.interrupt_map = cpu_interrupt_map;
    archive->execution.debug_exception_pending = debug_exception_pending;
    softpc_ccpu_snapshot_capture_tlb(&archive->tlb, archive->tlb_page_index);

    archive->fpu.control = getNpxControlReg();
    archive->fpu.status = getNpxStatusReg();
    archive->fpu.last_selector = NpxLastSel;
    archive->fpu.last_offset = NpxLastOff;
    archive->fpu.fea = NpxFEA;
    archive->fpu.fds = NpxFDS;
    archive->fpu.fip = NpxFIP;
    archive->fpu.fop = NpxFOP;
    archive->fpu.fcs = NpxFCS;
    archive->fpu.pop_stack = POPST;
    archive->fpu.double_pop = DOUBLEPOP;
    archive->fpu.unordered = UNORDERED;
    archive->fpu.reverse = REVERSE;
    archive->fpu.address_size_32 = NPX_ADDRESS_SIZE_32;
    archive->fpu.protected_mode = NPX_PROT_MODE;
    archive->fpu.exception_pending = NpxException;
    archive->fpu.delayed_interrupt = NpxIntrNeeded;
    archive->fpu.delayed_exception_eip = NpxExceptionEIP;
    getNpxStackRegs(fpu_stack);
    for (index = 0; index < APP_SOFTPC_COMPAT_CCPU_FPU_STACK_COUNT; index++) {
        lib_memory_copy(&archive->fpu.stack[index].value_bits, &fpu_stack[index].fpvalue,
            sizeof(archive->fpu.stack[index].value_bits));
        archive->fpu.stack[index].tag = fpu_stack[index].tagvalue;
    }
    return 1;
}

int app_softpc_compat_ccpu_archive_restore(const app_softpc_compat_ccpu_archive *archive)
{
    FPSTACKENTRY fpu_stack[APP_SOFTPC_COMPAT_CCPU_FPU_STACK_COUNT];
    lib_u32 index;

    if (archive->memory == NULL || archive->sas.memory_bytes != Length_of_M_area) return 0;
    lib_memory_copy(Start_of_M_area, archive->memory, archive->sas.memory_bytes);
    lib_memory_copy(memory_type, archive->page_types, archive->sas.page_type_bytes);
    SasWrapMask = archive->sas.wrap_mask;
    c_setCPL(0);
    c_setCR0(archive->registers.cr0); c_setCR2(archive->registers.cr2); c_setCR3(archive->registers.cr3);
    c_setEAX(archive->registers.eax); c_setECX(archive->registers.ecx);
    c_setEDX(archive->registers.edx); c_setEBX(archive->registers.ebx);
    c_setESP(archive->registers.esp); c_setEBP(archive->registers.ebp);
    c_setESI(archive->registers.esi); c_setEDI(archive->registers.edi);
    c_setEIP(archive->registers.eip); c_setEFLAGS(archive->registers.eflags);
    c_setGDT_BASE_LIMIT(archive->registers.gdt_base, archive->registers.gdt_limit);
    c_setIDT_BASE_LIMIT(archive->registers.idt_base, archive->registers.idt_limit);
    c_setLDT_SELECTOR(archive->registers.ldt_selector);
    c_setLDT_BASE_LIMIT(archive->registers.ldt_base, archive->registers.ldt_limit);
    c_setTR_SELECTOR(archive->registers.tr_selector);
    c_setTR_BASE_LIMIT_AR(archive->registers.tr_base, archive->registers.tr_limit,
        archive->registers.tr_access_rights);
#define APP_SOFTPC_COMPAT_CCPU_RESTORE_SNAPSHOT_SEGMENT(slot, name) \
    c_set##name##_SELECTOR(archive->registers.segments[slot].selector); \
    c_set##name##_BASE_LIMIT_AR(archive->registers.segments[slot].base, \
        archive->registers.segments[slot].limit, archive->registers.segments[slot].access_rights)
    APP_SOFTPC_COMPAT_CCPU_RESTORE_SNAPSHOT_SEGMENT(0, ES); APP_SOFTPC_COMPAT_CCPU_RESTORE_SNAPSHOT_SEGMENT(1, CS);
    APP_SOFTPC_COMPAT_CCPU_RESTORE_SNAPSHOT_SEGMENT(2, SS); APP_SOFTPC_COMPAT_CCPU_RESTORE_SNAPSHOT_SEGMENT(3, DS);
    APP_SOFTPC_COMPAT_CCPU_RESTORE_SNAPSHOT_SEGMENT(4, FS); APP_SOFTPC_COMPAT_CCPU_RESTORE_SNAPSHOT_SEGMENT(5, GS);
#undef APP_SOFTPC_COMPAT_CCPU_RESTORE_SNAPSHOT_SEGMENT
    c_setCPL(archive->registers.cpl);
    lib_memory_copy(CCPU_DR, archive->execution.debug_registers,
        sizeof(archive->execution.debug_registers));
    lib_memory_copy(CCPU_TR, archive->execution.test_registers,
        sizeof(archive->execution.test_registers));
    cpu_interrupt_map = archive->execution.interrupt_map;
    debug_exception_pending = archive->execution.debug_exception_pending;
    setup_breakpoints();
    softpc_ccpu_snapshot_restore_tlb(&archive->tlb, archive->tlb_page_index);
    /* Preserve native padding outside the serialized value/tag fields. */
    getNpxStackRegs(fpu_stack);
    for (index = 0; index < APP_SOFTPC_COMPAT_CCPU_FPU_STACK_COUNT; index++) {
        lib_memory_copy(&fpu_stack[index].fpvalue, &archive->fpu.stack[index].value_bits,
            sizeof(archive->fpu.stack[index].value_bits));
        fpu_stack[index].tagvalue = archive->fpu.stack[index].tag;
    }
    setNpxStackRegs(fpu_stack);
    setNpxControlReg(archive->fpu.control);
    setNpxStatusReg(archive->fpu.status);
    NpxLastSel = archive->fpu.last_selector;
    NpxLastOff = archive->fpu.last_offset;
    NpxFEA = archive->fpu.fea;
    NpxFDS = archive->fpu.fds;
    NpxFIP = archive->fpu.fip;
    NpxFOP = archive->fpu.fop;
    NpxFCS = archive->fpu.fcs;
    POPST = archive->fpu.pop_stack != 0;
    DOUBLEPOP = archive->fpu.double_pop != 0;
    UNORDERED = archive->fpu.unordered != 0;
    REVERSE = archive->fpu.reverse != 0;
    NPX_ADDRESS_SIZE_32 = archive->fpu.address_size_32 != 0;
    NPX_PROT_MODE = archive->fpu.protected_mode != 0;
    NpxException = archive->fpu.exception_pending != 0;
    NpxIntrNeeded = archive->fpu.delayed_interrupt != 0;
    NpxExceptionEIP = archive->fpu.delayed_exception_eip;
    return 1;
}

#define APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(value) do { \
    if ((status = app_softpc_compat_snapshot_stream_write_u32(write, context, \
            (lib_u32)(value))) != LIB_STATUS_OK) return status; \
} while (0)
#define APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(value) do { \
    if ((status = app_softpc_compat_snapshot_stream_read_u32(read, context, \
            &(value))) != LIB_STATUS_OK) return status; \
} while (0)

static lib_status app_softpc_compat_ccpu_snapshot_write_registers(const app_softpc_compat_ccpu_register_state *state,
    app_softpc_compat_snapshot_bytes_write write, void *context)
{
    lib_status status; unsigned index;
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->eax); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->ecx); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->edx); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->ebx);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->esp); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->ebp); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->esi); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->edi);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->eip); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->eflags); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->cr0); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->cr2);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->cr3); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->cpl); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->gdt_base); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->idt_base);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->ldt_base); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->tr_base); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->ldt_limit); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->tr_limit);
    if ((status = app_softpc_compat_snapshot_stream_write_u16(write, context, state->gdt_limit)) != LIB_STATUS_OK) return status;
    if ((status = app_softpc_compat_snapshot_stream_write_u16(write, context, state->idt_limit)) != LIB_STATUS_OK) return status;
    if ((status = app_softpc_compat_snapshot_stream_write_u16(write, context, state->ldt_selector)) != LIB_STATUS_OK) return status;
    if ((status = app_softpc_compat_snapshot_stream_write_u16(write, context, state->tr_selector)) != LIB_STATUS_OK) return status;
    if ((status = app_softpc_compat_snapshot_stream_write_u16(write, context, state->tr_access_rights)) != LIB_STATUS_OK) return status;
    for (index = 0u; index < APP_SOFTPC_COMPAT_CCPU_SEGMENT_COUNT; ++index) {
        APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->segments[index].base); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->segments[index].limit);
        if ((status = app_softpc_compat_snapshot_stream_write_u16(write, context, state->segments[index].selector)) != LIB_STATUS_OK) return status;
        if ((status = app_softpc_compat_snapshot_stream_write_u16(write, context, state->segments[index].access_rights)) != LIB_STATUS_OK) return status;
    }
    return LIB_STATUS_OK;
}

static lib_status app_softpc_compat_ccpu_snapshot_read_registers(app_softpc_compat_ccpu_register_state *state,
    app_softpc_compat_snapshot_bytes_read read, void *context)
{
    lib_status status; unsigned index;
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->eax); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->ecx); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->edx); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->ebx);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->esp); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->ebp); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->esi); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->edi);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->eip); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->eflags); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->cr0); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->cr2);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->cr3); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->cpl); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->gdt_base); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->idt_base);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->ldt_base); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->tr_base); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->ldt_limit); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->tr_limit);
    if ((status = app_softpc_compat_snapshot_stream_read_u16(read, context, &state->gdt_limit)) != LIB_STATUS_OK) return status;
    if ((status = app_softpc_compat_snapshot_stream_read_u16(read, context, &state->idt_limit)) != LIB_STATUS_OK) return status;
    if ((status = app_softpc_compat_snapshot_stream_read_u16(read, context, &state->ldt_selector)) != LIB_STATUS_OK) return status;
    if ((status = app_softpc_compat_snapshot_stream_read_u16(read, context, &state->tr_selector)) != LIB_STATUS_OK) return status;
    if ((status = app_softpc_compat_snapshot_stream_read_u16(read, context, &state->tr_access_rights)) != LIB_STATUS_OK) return status;
    for (index = 0u; index < APP_SOFTPC_COMPAT_CCPU_SEGMENT_COUNT; ++index) {
        APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->segments[index].base); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->segments[index].limit);
        if ((status = app_softpc_compat_snapshot_stream_read_u16(read, context, &state->segments[index].selector)) != LIB_STATUS_OK) return status;
        if ((status = app_softpc_compat_snapshot_stream_read_u16(read, context, &state->segments[index].access_rights)) != LIB_STATUS_OK) return status;
    }
    return LIB_STATUS_OK;
}

static lib_status app_softpc_compat_ccpu_snapshot_write_execution(const app_softpc_compat_ccpu_execution_state *state,
    app_softpc_compat_snapshot_bytes_write write, void *context)
{
    lib_status status;
    status = app_softpc_compat_snapshot_stream_write_bytes(write, context,
        (const lib_u8 *)state->debug_registers, sizeof(state->debug_registers));
    if (status != LIB_STATUS_OK) return status;
    status = app_softpc_compat_snapshot_stream_write_bytes(write, context,
        (const lib_u8 *)state->test_registers, sizeof(state->test_registers));
    if (status != LIB_STATUS_OK) return status;
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->interrupt_map);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->debug_exception_pending);
    return LIB_STATUS_OK;
}

static lib_status app_softpc_compat_ccpu_snapshot_read_execution(app_softpc_compat_ccpu_execution_state *state,
    app_softpc_compat_snapshot_bytes_read read, void *context)
{
    lib_status status;
    status = app_softpc_compat_snapshot_stream_read_bytes(read, context,
        (lib_u8 *)state->debug_registers, sizeof(state->debug_registers));
    if (status != LIB_STATUS_OK) return status;
    status = app_softpc_compat_snapshot_stream_read_bytes(read, context,
        (lib_u8 *)state->test_registers, sizeof(state->test_registers));
    if (status != LIB_STATUS_OK) return status;
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->interrupt_map);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->debug_exception_pending);
    if (state->debug_exception_pending > 1u) return LIB_STATUS_INVALID_ARGUMENT;
    return LIB_STATUS_OK;
}

static lib_status app_softpc_compat_ccpu_snapshot_write_tlb(const softpc_ccpu_tlb_state *state,
    app_softpc_compat_snapshot_bytes_write write, void *context)
{
    lib_status status; unsigned set, entry;
    for (set = 0u; set < APP_SOFTPC_COMPAT_CCPU_TLB_SET_COUNT; ++set)
        for (entry = 0u; entry < APP_SOFTPC_COMPAT_CCPU_TLB_ENTRY_COUNT; ++entry) {
            const app_softpc_compat_ccpu_tlb_entry_state *item = &state->entries[set][entry];
            APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(item->linear_page); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(item->physical_page);
            APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(item->mode); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(item->valid); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(item->dirty);
        }
    status = app_softpc_compat_snapshot_stream_write_bytes(write, context,
        (const lib_u8 *)state->next_set, sizeof(state->next_set));
    if (status != LIB_STATUS_OK) return status;
    return app_softpc_compat_snapshot_stream_write_bytes(write, context,
        (const lib_u8 *)state->page_address, sizeof(state->page_address));
}

static lib_status app_softpc_compat_ccpu_snapshot_read_tlb(softpc_ccpu_tlb_state *state,
    app_softpc_compat_snapshot_bytes_read read, void *context)
{
    lib_status status; unsigned set, entry;
    for (set = 0u; set < APP_SOFTPC_COMPAT_CCPU_TLB_SET_COUNT; ++set)
        for (entry = 0u; entry < APP_SOFTPC_COMPAT_CCPU_TLB_ENTRY_COUNT; ++entry) {
            app_softpc_compat_ccpu_tlb_entry_state *item = &state->entries[set][entry];
            APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(item->linear_page); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(item->physical_page);
            APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(item->mode); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(item->valid); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(item->dirty);
            if (item->valid > 1u || item->dirty > 1u) return LIB_STATUS_INVALID_ARGUMENT;
        }
    for (entry = 0u; entry < APP_SOFTPC_COMPAT_CCPU_TLB_ENTRY_COUNT; ++entry) {
        APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->next_set[entry]);
        if (state->next_set[entry] >= APP_SOFTPC_COMPAT_CCPU_TLB_SET_COUNT)
            return LIB_STATUS_INVALID_ARGUMENT;
    }
    return app_softpc_compat_snapshot_stream_read_bytes(read, context,
        (lib_u8 *)state->page_address, sizeof(state->page_address));
}

static lib_status app_softpc_compat_ccpu_snapshot_write_fpu(const app_softpc_compat_ccpu_fpu_state *state,
    app_softpc_compat_snapshot_bytes_write write, void *context)
{
    lib_status status; unsigned index;
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->control); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->status);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->last_selector); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->last_offset);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->fea); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->fds); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->fip);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->fop); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->fcs); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->pop_stack);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->double_pop); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->unordered); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->reverse);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->address_size_32); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->protected_mode);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->exception_pending); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->delayed_interrupt);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->delayed_exception_eip);
    for (index = 0u; index < APP_SOFTPC_COMPAT_CCPU_FPU_STACK_COUNT; ++index) {
        if ((status = app_softpc_compat_snapshot_stream_write_u64(write, context, state->stack[index].value_bits)) != LIB_STATUS_OK) return status;
        APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(state->stack[index].tag);
    }
    return LIB_STATUS_OK;
}

static lib_status app_softpc_compat_ccpu_snapshot_read_fpu(app_softpc_compat_ccpu_fpu_state *state,
    app_softpc_compat_snapshot_bytes_read read, void *context)
{
    lib_status status; unsigned index;
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->control); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->status);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->last_selector); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->last_offset);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->fea); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->fds); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->fip);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->fop); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->fcs); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->pop_stack);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->double_pop); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->unordered); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->reverse);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->address_size_32); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->protected_mode);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->exception_pending); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->delayed_interrupt);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->delayed_exception_eip);
    for (index = 0u; index < APP_SOFTPC_COMPAT_CCPU_FPU_STACK_COUNT; ++index) {
        if ((status = app_softpc_compat_snapshot_stream_read_u64(read, context, &state->stack[index].value_bits)) != LIB_STATUS_OK) return status;
        APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(state->stack[index].tag);
    }
    return LIB_STATUS_OK;
}

static lib_status app_softpc_compat_ccpu_snapshot_write_sas(const app_softpc_compat_ccpu_archive *archive,
    app_softpc_compat_snapshot_bytes_write write, void *context)
{
    lib_status status;
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(archive->sas.memory_bytes); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(archive->sas.page_type_bytes);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE(archive->sas.wrap_mask);
    return app_softpc_compat_snapshot_stream_write_bytes(write, context, archive->memory,
        (lib_size)app_softpc_compat_ccpu_sas_bytes(&archive->sas));
}

static lib_status app_softpc_compat_ccpu_snapshot_read_sas(app_softpc_compat_ccpu_archive *archive,
    lib_u32 expected_memory_bytes, app_softpc_compat_snapshot_bytes_read read,
    void *context)
{
    app_softpc_compat_ccpu_sas_state sas = {0};
    lib_status status;
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(sas.memory_bytes); APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(sas.page_type_bytes);
    APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ(sas.wrap_mask);
    /* The decoder can run before the target CCPU has been reset, so it must
       validate against the image's already checked machine configuration,
       never against the uninitialized live SAS globals.  This is the same
       page-type length the original SAS implementation derives. */
    if (expected_memory_bytes > UINT32_MAX - NOWRAP_PROTECTION ||
        sas.memory_bytes != expected_memory_bytes ||
        sas.page_type_bytes != app_softpc_compat_ccpu_page_type_bytes_for(expected_memory_bytes))
        return LIB_STATUS_INVALID_ARGUMENT;
    if (!app_softpc_compat_ccpu_archive_allocate(archive, sas)) return LIB_STATUS_NO_MEMORY;
    return app_softpc_compat_snapshot_stream_read_bytes(read, context, archive->memory,
        (lib_size)app_softpc_compat_ccpu_sas_bytes(&sas));
}

lib_status app_softpc_compat_ccpu_archive_write_core(const app_softpc_compat_ccpu_archive *archive,
    app_softpc_compat_snapshot_bytes_write write, void *context)
{
    lib_status status;
    if (archive->memory == NULL || write == NULL) return LIB_STATUS_INVALID_ARGUMENT;
    status = app_softpc_compat_ccpu_snapshot_write_sas(archive, write, context);
    if (status == LIB_STATUS_OK) status = app_softpc_compat_ccpu_snapshot_write_registers(&archive->registers, write, context);
    if (status == LIB_STATUS_OK) status = app_softpc_compat_ccpu_snapshot_write_execution(&archive->execution, write, context);
    if (status == LIB_STATUS_OK) status = app_softpc_compat_ccpu_snapshot_write_tlb(&archive->tlb, write, context);
    if (status == LIB_STATUS_OK) status = app_softpc_compat_ccpu_snapshot_write_fpu(&archive->fpu, write, context);
    return status;
}

lib_status app_softpc_compat_ccpu_archive_read_core(app_softpc_compat_ccpu_archive *archive,
    lib_u32 expected_memory_bytes, app_softpc_compat_snapshot_bytes_read read,
    void *context)
{
    lib_status status;
    if (expected_memory_bytes == 0u || read == NULL)
        return LIB_STATUS_INVALID_ARGUMENT;
    status = app_softpc_compat_ccpu_snapshot_read_sas(archive, expected_memory_bytes, read, context);
    if (status == LIB_STATUS_OK) status = app_softpc_compat_ccpu_snapshot_read_registers(&archive->registers, read, context);
    if (status == LIB_STATUS_OK) status = app_softpc_compat_ccpu_snapshot_read_execution(&archive->execution, read, context);
    if (status == LIB_STATUS_OK) status = app_softpc_compat_ccpu_snapshot_read_tlb(&archive->tlb, read, context);
    if (status == LIB_STATUS_OK) status = app_softpc_compat_ccpu_snapshot_read_fpu(&archive->fpu, read, context);
    if (status != LIB_STATUS_OK) app_softpc_compat_ccpu_archive_dispose(archive);
    return status;
}

#undef APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_WRITE
#undef APP_SOFTPC_COMPAT_CCPU_SNAPSHOT_READ
