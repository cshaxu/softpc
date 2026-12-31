#include "../fixture_execution_interface.h"
#include "lib/types/memory_interface.h"
#include "machine/machine.h"
#include "compat/ccpu/abi_interface.h"
#include "compat/ccpu/lifecycle_interface.h"
#include "compat/devices/archive_interface.h"
#include "compat/devices/snapshot_interface.h"
#include "machine/snapshot.h"
#include "compat/platform_interface.h"
#include "../fixture_cleanup_interface.h"

#include <assert.h>
#include <stdio.h>

#include "insignia.h"
#include "host_def.h"
#include "ios.h"
#include "ica.h"
#include "cmos.h"
#include "sas.h"
#include "c_tlb.h"
#include "c_debug.h"
#include "quick_ev.h"
#include "compat/devices/quick_snapshot_interface.h"
#include "mouse.h"
#include "host_com.h"
#include "host_lpt.h"
#include "c_stack.h"
#include "softpc.new/host/inc/cfpu_def.h"

extern void insert_code_into_6805_buf(half_word code);
extern void host_key_down(int key);
/* base_def.h's non-ANSI compatibility macro must not alter this C17 test. */
#undef const

/* The production boundary maps PC_palette explicitly to three IU8 values.
   Keep this test probe narrow rather than importing the whole video header
   graph merely to alter one DAC entry. */
typedef struct dll_softpc_machine_test_checkpoint_dac_entry {
    unsigned char red, green, blue;
} dll_softpc_machine_test_checkpoint_dac_entry;
extern unsigned char *EGA_planes;
extern dll_softpc_machine_test_checkpoint_dac_entry *DAC;

extern void (*BIOS[256])(void);
extern void c_setSS_BASE_LIMIT_AR(IU32 base, IU32 limit, IU16 ar);
extern unsigned long c_cpu_q_ev_get_count(void);
extern void c_cpu_q_ev_set_count(unsigned long count);
extern IU32 CCPU_DR[8];
extern IU32 NpxFIP;
extern IBOOL NpxIntrNeeded;
extern void DoNpxException(void);
extern void TakeNpxExceptionInt(void);
extern IU32 getNpxControlReg(void);
extern void setNpxControlReg(IU32 value);
extern IU32 getNpxStatusReg(void);
extern void setNpxStatusReg(IU32 value);
extern void getNpxStackRegs(FPSTACKENTRY *stack);
extern void setNpxStackRegs(FPSTACKENTRY *stack);

typedef struct dll_softpc_machine_test_checkpoint_probe {
    dll_softpc_machine *machine;
    unsigned calls, nested, halted;
    int nested_returned;
    softpc_ccpu_entry entry;
    unsigned long counter;
    dll_softpc_machine_snapshot snapshot;
    unsigned captures;
    unsigned timeouts, wakes;
} dll_softpc_machine_test_checkpoint_probe;

static dll_softpc_machine_test_checkpoint_probe dll_softpc_machine_test_probe;

typedef struct dll_softpc_machine_test_checkpoint_byte_stream {
    unsigned char *bytes;
    lib_size byte_count;
    lib_size capacity;
    lib_size offset;
} dll_softpc_machine_test_checkpoint_byte_stream;

static lib_status dll_softpc_machine_test_checkpoint_write_bytes(void *context,
    const lib_u8 *bytes, lib_size byte_count)
{
    dll_softpc_machine_test_checkpoint_byte_stream *stream = context;
    lib_size required;
    unsigned char *replacement;

    if (stream == NULL || (byte_count != 0u && bytes == NULL) ||
        byte_count > (lib_size)-1 - stream->byte_count)
        return LIB_STATUS_INVALID_ARGUMENT;
    required = stream->byte_count + byte_count;
    if (required > stream->capacity) {
        replacement = lib_reallocate(stream->bytes, required);
        if (replacement == NULL) return LIB_STATUS_NO_MEMORY;
        stream->bytes = replacement;
        stream->capacity = required;
    }
    if (byte_count != 0u)
        lib_memory_copy(stream->bytes + stream->byte_count, bytes, byte_count);
    stream->byte_count = required;
    return LIB_STATUS_OK;
}

static lib_status dll_softpc_machine_test_checkpoint_read_bytes(void *context, lib_u8 *bytes,
    lib_size byte_count)
{
    dll_softpc_machine_test_checkpoint_byte_stream *stream = context;

    if (stream == NULL || (byte_count != 0u && bytes == NULL) ||
        stream->offset > stream->byte_count ||
        byte_count > stream->byte_count - stream->offset)
        return LIB_STATUS_INVALID_ARGUMENT;
    if (byte_count != 0u)
        lib_memory_copy(bytes, stream->bytes + stream->offset, byte_count);
    stream->offset += byte_count;
    return LIB_STATUS_OK;
}

static void dll_softpc_machine_test_nested_bios(void)
{
    /* Deliberately keep return state on a real C stack, exactly like the
       original keyboard/video BIOS callbacks. BOP FE must return here. */
    unsigned long saved_ip = c_getEIP();
    assert(dll_softpc_machine_snapshot_begin(&dll_softpc_machine_test_probe.snapshot) == LIB_STATUS_OK);
    c_setEIP(0x600u);
    assert(dll_softpc_compat_ccpu_lifecycle_depth() == 1);
    c_cpu_simulate();
    assert(dll_softpc_compat_ccpu_lifecycle_depth() == 1);
    assert(c_getEIP() == 0x604u);
    c_setEIP(saved_ip);
    dll_softpc_machine_test_probe.nested_returned = 1;
}

static void dll_softpc_machine_test_observe(void *context, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    dll_softpc_machine_test_checkpoint_probe *state = context;
    unsigned long ip = c_getEIP();
    assert(state == &dll_softpc_machine_test_probe);
    assert(++state->calls < 100u);
    assert(depth == 1u || depth == 2u);
    assert(dll_softpc_compat_ccpu_lifecycle_depth() == (long)depth);
    if (dll_softpc_machine_snapshot_checkpoint(&state->snapshot, depth)) {
        assert(depth == 1u && state->nested_returned);
        assert(state->snapshot.phase == DLL_SOFTPC_MACHINE_SNAPSHOT_READY);
        ++state->captures;
        dll_softpc_machine_snapshot_finish(&state->snapshot);
    }
    if (depth == 2u) {
        assert(!state->nested_returned && !entry->halted);
        assert(ip >= 0x600u && ip < 0x604u);
        ++state->nested;
        assert(state->snapshot.phase == DLL_SOFTPC_MACHINE_SNAPSHOT_WAITING);
        return; /* An inner CPU entry is not an outer capture boundary. */
    }
    if (entry->halted) {
        assert(state->nested_returned && state->nested != 0u);
        assert(ip == 0x505u); /* HLT has already advanced IP. */
        ++state->halted;
        state->entry = *entry;
        state->counter = c_cpu_q_ev_get_count();
        dll_softpc_machine_request_stop(state->machine);
    }
}

static void dll_softpc_machine_test_reentered_halt(void *context, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    dll_softpc_machine_test_checkpoint_probe *state = context;
    assert(depth == 1u && entry->halted && entry->trap == state->entry.trap);
    assert(c_getEIP() == 0x505u && c_getEAX() == 0x1234u);
    assert(c_cpu_q_ev_get_count() == state->counter);
    assert(++state->calls == 1u);
    /* Resume while an existing invocation is live must not nest the CPU. */
    assert(!dll_softpc_compat_ccpu_lifecycle_resume(entry));
    dll_softpc_machine_request_stop(state->machine);
}

static void dll_softpc_machine_test_capture_shadow(void *context, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    dll_softpc_machine_test_checkpoint_probe *state = context;
    assert(depth == 1u && !entry->halted && ++state->calls < 10u);
    if (c_getEIP() != 0x702u) return;
    assert((c_getEFLAGS() & 0x200u) != 0u && c_getEAX() == 0x10u);
    state->entry = *entry;
    state->counter = c_cpu_q_ev_get_count();
    dll_softpc_machine_request_stop(state->machine);
}

static void dll_softpc_machine_test_resumed_wake(void *context)
{
    dll_softpc_machine_test_checkpoint_probe *state = context;
    /* The first restored checkpoint must precede queued host work. */
    assert(state->calls != 0u);
    ++state->wakes;
}

static void dll_softpc_machine_test_finish_shadow(void *context, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    dll_softpc_machine_test_checkpoint_probe *state = context;
    assert(depth == 1u && ++state->calls < 100u);
    if (state->calls == 1u) {
        assert(c_getEIP() == 0x702u && !entry->halted);
        assert(c_cpu_q_ev_get_count() == state->counter);
    }
    if (entry->halted) {
        unsigned char marker[2];
        assert(dll_softpc_machine_read_physical(state->machine, 0xa00u,
            marker, sizeof(marker)) == DLL_SOFTPC_MACHINE_OK);
        /* IRQ handler must observe the INC after STI, never the prior AX. */
        assert(marker[0] == 0x11u && marker[1] == 0u);
        if (++state->halted == 1u) {
            assert(c_getEIP() == 0x704u && c_getEAX() == 0x11u);
            outb(0x20u, 0x20u);
            ica_hw_interrupt(ICA_MASTER, 0u, 1);
            return;
        }
        /* IRET must land on the INC immediately following HLT. */
        assert(c_getEIP() == 0x707u && c_getEAX() == 0x12u);
        dll_softpc_machine_request_stop(state->machine);
    }
}

static void dll_softpc_machine_test_cancelled_halt(void *context, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    dll_softpc_machine_test_checkpoint_probe *state = context;
    assert(depth == 1u && entry->halted && c_getEIP() == 0x505u);
    if (++state->calls == 1u) {
        ica_hw_interrupt(ICA_MASTER, 5, 1);
        ica_clear_int(ICA_MASTER, 5);
    } else {
        dll_softpc_machine_request_stop(state->machine);
    }
}

static void dll_softpc_machine_test_verify_reentry(void)
{
    const unsigned char program[] = { 0xfa, 0xfb, 0x40, 0xf4, 0x40, 0xfa, 0xf4 };
    const unsigned char handler[] = { 0xa3, 0x00, 0x0a, 0xcf };
    const unsigned char vector[] = { 0x00, 0x09, 0x00, 0x00 };
    softpc_ccpu_entry invalid = { 2, 0u };
    unsigned long flags = c_getEFLAGS();
    unsigned repeat;
    assert(!dll_softpc_compat_ccpu_lifecycle_resume(NULL));
    assert(!dll_softpc_compat_ccpu_lifecycle_resume(&invalid));
    invalid = (softpc_ccpu_entry){ 0, 1u };
    assert(!dll_softpc_compat_ccpu_lifecycle_resume(&invalid));
    invalid = (softpc_ccpu_entry){ 1, 2u };
    assert(!dll_softpc_compat_ccpu_lifecycle_resume(&invalid));
    dll_softpc_compat_ccpu_lifecycle_observe(dll_softpc_machine_test_reentered_halt, &dll_softpc_machine_test_probe);
    /* Debug may have changed TF while a previous HLT was paused. Its pending
       trap remains the one captured on instruction entry, not the new TF. */
    c_setEFLAGS(flags | 0x100u);
    for (repeat = 0; repeat < 4u; ++repeat) {
        dll_softpc_machine_test_probe.entry.trap = repeat & 1u;
        c_setEFLAGS((flags & ~0x100u) | (dll_softpc_machine_test_probe.entry.trap ? 0u : 0x100u));
        dll_softpc_machine_test_probe.calls = 0u;
        assert(dll_softpc_compat_ccpu_lifecycle_resume(&dll_softpc_machine_test_probe.entry));
        assert(dll_softpc_compat_ccpu_lifecycle_depth() == 0);
        dll_softpc_compat_ccpu_lifecycle_clear_exit();
        assert(dll_softpc_machine_test_probe.calls == 1u);
        assert(((c_getEFLAGS() >> 8) & 1u) == !dll_softpc_machine_test_probe.entry.trap);
    }
    /* With INTR withdrawn before the next sample, HLT must keep waiting. */
    ica0_post(); ica1_post();
    ica_outb(0x21u, 0xdfu);
    c_setEFLAGS(0x202u);
    dll_softpc_machine_test_probe.calls = dll_softpc_machine_test_probe.entry.trap = 0u;
    dll_softpc_compat_ccpu_lifecycle_observe(dll_softpc_machine_test_cancelled_halt, &dll_softpc_machine_test_probe);
    assert(dll_softpc_compat_ccpu_lifecycle_resume(&dll_softpc_machine_test_probe.entry));
    dll_softpc_compat_ccpu_lifecycle_clear_exit();
    dll_softpc_compat_ccpu_lifecycle_observe(NULL, NULL);
    assert(dll_softpc_machine_test_probe.calls == 2u);
    c_setEFLAGS(2u);
    assert(dll_softpc_machine_write_physical(dll_softpc_machine_test_probe.machine, 0x700u,
        program, sizeof(program)) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_write_physical(dll_softpc_machine_test_probe.machine, 0x900u,
        handler, sizeof(handler)) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_write_physical(dll_softpc_machine_test_probe.machine, 0x20u,
        vector, sizeof(vector)) == DLL_SOFTPC_MACHINE_OK);
    assert(c_setSS(0u) == 0 && c_setDS(0u) == 0);
    c_setESP(0x2000u);
    c_setEIP(0x700u);
    c_setEAX(0x10u);
    /* Configure the real master PIC for IRQ0 -> vector 8. */
    outb(0x20u, 0x11u); outb(0x21u, 0x08u);
    outb(0x21u, 0x04u); outb(0x21u, 0x01u);
    outb(0x21u, 0xfeu); outb(0xa1u, 0xffu);
    dll_softpc_machine_test_probe.calls = 0u;
    dll_softpc_compat_ccpu_lifecycle_observe(dll_softpc_machine_test_capture_shadow, &dll_softpc_machine_test_probe);
    assert(dll_softpc_machine_run(dll_softpc_machine_test_probe.machine) == DLL_SOFTPC_MACHINE_OK);
    assert(c_getEIP() == 0x702u && !dll_softpc_machine_test_probe.entry.halted);
    ica_hw_interrupt(ICA_MASTER, 0u, 1);
    dll_softpc_machine_test_probe.calls = dll_softpc_machine_test_probe.halted = 0u;
    dll_softpc_compat_ccpu_lifecycle_observe(dll_softpc_machine_test_finish_shadow, &dll_softpc_machine_test_probe);
    dll_softpc_machine_set_executor_callback(dll_softpc_machine_test_probe.machine, dll_softpc_machine_test_resumed_wake, &dll_softpc_machine_test_probe);
    dll_softpc_machine_request_wake(dll_softpc_machine_test_probe.machine);
    assert(dll_softpc_compat_ccpu_lifecycle_resume(&dll_softpc_machine_test_probe.entry));
    dll_softpc_compat_ccpu_lifecycle_clear_exit();
    dll_softpc_machine_set_executor_callback(dll_softpc_machine_test_probe.machine, NULL, NULL);
    assert(dll_softpc_machine_test_probe.halted == 2u && dll_softpc_machine_test_probe.wakes != 0u);
    dll_softpc_compat_ccpu_lifecycle_observe(NULL, NULL);
}

static void dll_softpc_machine_test_observe_timeout(void *context, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    dll_softpc_machine_test_checkpoint_probe *state = context;
    ++state->calls; /* No instruction/iteration budget: only the host deadline. */
    if (!dll_softpc_machine_snapshot_checkpoint(&state->snapshot, depth)) return;
    assert(depth == 2u && entry->halted && !state->nested_returned);
    assert(state->snapshot.phase == DLL_SOFTPC_MACHINE_SNAPSHOT_FAILED);
    assert(state->snapshot.status == LIB_STATUS_LIMIT_EXCEEDED);
    ++state->timeouts;
    /* The failed capture does not unwind. The test explicitly stops the CPU
       for cleanup; no saved continuation is claimed for this inner stack. */
    dll_softpc_machine_request_stop(state->machine);
}

static void dll_softpc_machine_test_verify_timeout(void)
{
    const unsigned char outer[] = { 0xc4, 0xc4, 0xf0, 0xf4 };
    const unsigned char inner[] = { 0xfa, 0xf4 };
    void (*prior_bop)(void);
    assert(dll_softpc_machine_reset(dll_softpc_machine_test_probe.machine) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_write_physical(dll_softpc_machine_test_probe.machine, 0x500u, outer,
        sizeof(outer)) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_write_physical(dll_softpc_machine_test_probe.machine, 0x600u, inner,
        sizeof(inner)) == DLL_SOFTPC_MACHINE_OK);
    assert(c_setCS(0u) == 0);
    c_setEIP(0x500u);
    dll_softpc_machine_test_probe.calls = dll_softpc_machine_test_probe.timeouts = 0u;
    dll_softpc_machine_test_probe.nested_returned = 0;
    prior_bop = BIOS[0xf0];
    BIOS[0xf0] = dll_softpc_machine_test_nested_bios;
    dll_softpc_compat_ccpu_lifecycle_observe(dll_softpc_machine_test_observe_timeout, &dll_softpc_machine_test_probe);
    assert(dll_softpc_machine_run(dll_softpc_machine_test_probe.machine) == DLL_SOFTPC_MACHINE_OK);
    dll_softpc_compat_ccpu_lifecycle_observe(NULL, NULL);
    BIOS[0xf0] = prior_bop;
    assert(dll_softpc_machine_test_probe.timeouts == 1u && !dll_softpc_machine_test_probe.nested_returned);
    assert(dll_softpc_compat_ccpu_lifecycle_depth() == 0);
    dll_softpc_machine_snapshot_finish(&dll_softpc_machine_test_probe.snapshot);
}

static void dll_softpc_machine_test_verify_translation(void)
{
    const unsigned char directory[] = {0x03, 0x20, 0, 0};
    const unsigned char old_page[] = {0x03, 0x30, 0, 0};
    const unsigned char new_page[] = {0x03, 0x40, 0, 0};
    assert(dll_softpc_machine_reset(dll_softpc_machine_test_probe.machine) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_write_physical(dll_softpc_machine_test_probe.machine, 0x1004u, directory,
        sizeof(directory)) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_write_physical(dll_softpc_machine_test_probe.machine, 0x2000u, old_page,
        sizeof(old_page)) == DLL_SOFTPC_MACHINE_OK);
    c_setCR3(0x1000u);
    /* The original translation entry point is intentionally exercised without
       running instructions: page-table writes do not invalidate its TLB. */
    assert(lin2phy(0x400123u, 0) == 0x3123u);
    assert(dll_softpc_machine_write_physical(dll_softpc_machine_test_probe.machine, 0x2000u, new_page,
        sizeof(new_page)) == DLL_SOFTPC_MACHINE_OK);
    assert(lin2phy(0x400123u, 0) == 0x3123u);
    flush_tlb();
    assert(lin2phy(0x400123u, 0) == 0x4123u);
    /* A load that merely flushed TLB would therefore not restore this state. */
    flush_tlb();
}

static void dll_softpc_machine_test_verify_stack_address_width(void)
{
    /* Ordinary stack-pointer updates use SS.B. This helper test does not
       establish the separate contract for loading a new pointer from TSS. */
    c_setSS_BASE_LIMIT_AR(0u, 0xffffffffu, 0x4093u);
    c_setESP(0x80010df0u);
    set_current_SP(0x80010e00u);
    assert(c_getESP() == 0x80010e00u);
}

static void dll_softpc_machine_test_verify_cpu_side_state(void)
{
    assert(dll_softpc_machine_reset(dll_softpc_machine_test_probe.machine) == DLL_SOFTPC_MACHINE_OK);
    CCPU_DR[0] = 0x1234u;
    CCPU_DR[7] = 1u; /* Local instruction breakpoint 0. */
    setup_breakpoints();
    assert(nr_inst_break == 1u && nr_data_break == 0u);
    CCPU_DR[6] = 0u;
    check_for_inst_exception(0x1234u);
    assert(CCPU_DR[6] == 1u && nr_inst_break == 1u);
    assert(debug_exception_pending);
    assert(dll_softpc_machine_reset(dll_softpc_machine_test_probe.machine) == DLL_SOFTPC_MACHINE_OK);
    assert(!debug_exception_pending);

    c_setEFLAGS(2u); /* Observe deferred NPX delivery without entering an ISR. */
    NpxFIP = 0x12345678u;
    DoNpxException();
    assert(NpxIntrNeeded);
    NpxFIP = 0xabcdefu;
    TakeNpxExceptionInt();
    assert(!NpxIntrNeeded && NpxFIP == 0x12345678u);
    /* The pending exception has its own saved IP, distinct from current FIP. */
}

static void dll_softpc_machine_test_verify_pic_initialization_archive(void)
{
    unsigned adapter, step, i;
    softpc_device_pic_state saved, actual;

    assert(dll_softpc_machine_reset(dll_softpc_machine_test_probe.machine) == DLL_SOFTPC_MACHINE_OK);
    for (adapter = 0; adapter < 2; ++adapter) {
        const unsigned port = adapter ? 0xa0u : 0x20u;
        const unsigned char icw[] = {0x11u, adapter ? 0x70u : 0x38u,
            adapter ? 2u : 4u, 1u};
        for (step = 1; step <= 4; ++step) {
            dll_softpc_compat_devices_device_archive *archive = NULL;
            dll_softpc_compat_devices_device_archive *decoded = NULL;
            dll_softpc_machine_test_checkpoint_byte_stream stream = {0};
            ica0_post(); ica1_post();
            for (i = 0; i < step; ++i) ica_outb(port + (i != 0), icw[i]);
            assert(dll_softpc_compat_devices_device_archive_capture(&archive));
            assert(dll_softpc_compat_devices_device_archive_write(archive, dll_softpc_machine_test_checkpoint_write_bytes,
                &stream) == LIB_STATUS_OK);
            for (i = step; i < 4; ++i) ica_outb(port + 1u, icw[i]);
            softpc_device_snapshot_capture_pic(&saved);
            assert(saved.adapter[adapter].base == icw[1]);
            assert(saved.adapter[adapter].imr == 0u && saved.adapter[adapter].mode == 0x11u);
            ica0_post(); ica1_post();
            assert(dll_softpc_compat_devices_device_archive_read(&decoded, dll_softpc_machine_test_checkpoint_read_bytes,
                &stream) == LIB_STATUS_OK);
            assert(stream.offset == stream.byte_count);
            assert(dll_softpc_compat_devices_device_archive_restore(decoded));
            softpc_device_snapshot_capture_pic(&actual);
            assert(actual.adapter[adapter].sequence == (step == 4 ? 0 : (int)step + 1));
            for (i = step; i < 4; ++i) ica_outb(port + 1u, icw[i]);
            softpc_device_snapshot_capture_pic(&actual);
            assert(actual.adapter[adapter].base == saved.adapter[adapter].base);
            assert(actual.adapter[adapter].imr == saved.adapter[adapter].imr);
            assert(actual.adapter[adapter].mode == saved.adapter[adapter].mode);
            assert(actual.adapter[adapter].sequence == 0);
            dll_softpc_compat_devices_device_archive_dispose(decoded);
            dll_softpc_compat_devices_device_archive_dispose(archive);
            lib_release(stream.bytes);
        }
        saved = actual;
        saved.adapter[adapter].sequence = -1;
        softpc_device_snapshot_restore_pic(&saved);
        ica_outb(port + 1u, 0xffu); /* Power-on ignores data until ICW1. */
        softpc_device_snapshot_capture_pic(&actual);
        assert(actual.adapter[adapter].sequence == -1);
        assert(actual.adapter[adapter].imr == saved.adapter[adapter].imr);
    }
    assert(dll_softpc_machine_reset(dll_softpc_machine_test_probe.machine) == DLL_SOFTPC_MACHINE_OK);
}

static void dll_softpc_machine_test_verify_sas_archive(dll_softpc_machine *machine)
{
    dll_softpc_compat_ccpu_archive archive = {0};
    assert(dll_softpc_machine_reset(machine) == DLL_SOFTPC_MACHINE_OK);
    for (unsigned wrap = 0; wrap < 2; ++wrap) {
        sas_connect_memory(0x40000, 0x40fff, SAS_RAM);
        sas_store(0x40000, 0x42 + wrap);
        sas_connect_memory(0x40000, 0x40fff, SAS_ROM);
        if (wrap) sas_enable_20_bit_wrapping();
        else sas_disable_20_bit_wrapping();
        assert(dll_softpc_compat_ccpu_archive_capture(&archive));
        sas_connect_memory(0x40000, 0x40fff, SAS_RAM);
        sas_store(0x40000, 0);
        if (wrap) sas_disable_20_bit_wrapping();
        else sas_enable_20_bit_wrapping();
        assert(dll_softpc_compat_ccpu_archive_restore(&archive));
        assert(sas_hw_at(0x40000) == 0x42 + wrap);
        assert(sas_memory_type(0x40000) == SAS_ROM);
        assert(!!sas_twenty_bit_wrapping_enabled() == wrap);
    }
    dll_softpc_compat_ccpu_archive_dispose(&archive);
}

static void dll_softpc_machine_test_verify_snapshot_archive(void)
{
    const unsigned char directory[] = {0x03, 0x20, 0, 0};
    const unsigned char old_page[] = {0x03, 0x30, 0, 0};
    const unsigned char new_page[] = {0x03, 0x40, 0, 0};
    const unsigned char marker[] = {0x5a, 0xa5};
    const unsigned char altered[] = {0, 0};
    dll_softpc_machine_snapshot_image image = {0};
    dll_softpc_machine_snapshot_image decoded_image = {0};
    dll_softpc_compat_ccpu_archive decoded = {0};
    dll_softpc_compat_devices_device_archive *decoded_devices = NULL;
    softpc_ccpu_entry entry = {1, 0u};
    dll_softpc_machine_test_checkpoint_byte_stream stream = {0};
    dll_softpc_machine_test_checkpoint_byte_stream device_stream = {0};
    dll_softpc_machine_test_checkpoint_byte_stream device_round_trip = {0};
    dll_softpc_machine_test_checkpoint_byte_stream image_stream = {0};
    unsigned char readback[2];
    half_word cmos_value;
    softpc_device_inport_mouse_state mouse_before, mouse_after;
    softpc_device_pic_state mouse_pic, saved_mouse_pic;
    FPSTACKENTRY fpu_stack[8] = {0};
    unsigned index;

    assert(dll_softpc_machine_reset(dll_softpc_machine_test_probe.machine) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_write_physical(dll_softpc_machine_test_probe.machine, 0x1004u, directory,
        sizeof(directory)) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_write_physical(dll_softpc_machine_test_probe.machine, 0x2000u, old_page,
        sizeof(old_page)) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_write_physical(dll_softpc_machine_test_probe.machine, 0x5000u, marker,
        sizeof(marker)) == DLL_SOFTPC_MACHINE_OK);
    c_setEAX(0x12345678u);
    c_setEIP(0x7654u);
    c_setCR3(0x1000u);
    assert(lin2phy(0x400123u, 0) == 0x3123u);
    CCPU_DR[0] = 0x1234u;
    CCPU_DR[7] = 1u;
    setup_breakpoints();
    check_for_inst_exception(0x1234u);
    assert(debug_exception_pending);
    for (index = 0; index < 8u; ++index) {
        fpu_stack[index].fpvalue = (index & 1u ? -1.25 : 1.25) * (index + 1u);
        fpu_stack[index].tagvalue = index & 1u;
    }
    setNpxStackRegs(fpu_stack);
    setNpxControlReg(0x027fu);
    setNpxStatusReg(0x2800u);
    c_setEFLAGS(2u);
    NpxFIP = 0x11223344u;
    DoNpxException();
    NpxFIP = 0x55667788u;
    cmos_outb(CMOS_PORT, CMOS_SHUT_DOWN);
    cmos_outb(CMOS_DATA, 0x5au);
    outb(MOUSE_PORT_0, 0x87u);
    outb(MOUSE_PORT_1, 0x11u);
    softpc_device_snapshot_capture_inport_mouse(&mouse_before);
    assert(mouse_before.startup_interrupt_bursts == 4u);
    softpc_device_snapshot_capture_pic(&saved_mouse_pic);
    /* Host drive identity is independent of the empty media archive. CMOS
       is intentionally not its source: this simulates a non-default empty A. */
    assert(dll_softpc_machine_set_floppy(dll_softpc_machine_test_probe.machine, NULL, LIB_STORAGE_MEDIUM_OVERLAY) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_compat_devices_device_snapshot_restore_floppy_host(
        &(dll_softpc_compat_devices_device_floppy_host_state){.drive_type = {3u, 0u}}));
    assert(dll_softpc_machine_snapshot_image_capture(&image, &entry) == LIB_STATUS_OK);
    assert(dll_softpc_compat_ccpu_archive_write_core(&image.ccpu,
        dll_softpc_machine_test_checkpoint_write_bytes, &stream) == LIB_STATUS_OK);
    assert(stream.byte_count != 0u);
    for (index = 0; index <= 4; index += 4) {
        stream.offset = 0u; stream.bytes[index] ^= 1u;
        assert(dll_softpc_compat_ccpu_archive_read_core(&decoded, image.ccpu.sas.memory_bytes,
            dll_softpc_machine_test_checkpoint_read_bytes, &stream) == LIB_STATUS_INVALID_ARGUMENT);
        assert(decoded.memory == NULL && decoded.page_types == NULL &&
            decoded.tlb_page_index == NULL);
        stream.bytes[index] ^= 1u;
    }
    stream.offset = 0u;
    assert(dll_softpc_compat_ccpu_archive_read_core(&decoded, image.ccpu.sas.memory_bytes,
        dll_softpc_machine_test_checkpoint_read_bytes,
        &stream) == LIB_STATUS_OK);
    assert(stream.offset == stream.byte_count);
    /* A complete core alone cannot be installed as a machine image. */
    decoded_image.ccpu = decoded;
    assert(dll_softpc_machine_snapshot_image_restore(&decoded_image) == LIB_STATUS_INVALID_ARGUMENT);
    decoded_image.ccpu = (dll_softpc_compat_ccpu_archive){0};
    assert(decoded.registers.eax == image.ccpu.registers.eax);
    assert(decoded.execution.interrupt_map == image.ccpu.execution.interrupt_map);
    assert(decoded.execution.debug_exception_pending == 1u);
    assert(lib_memory_compare(decoded.execution.debug_registers, image.ccpu.execution.debug_registers,
        sizeof(decoded.execution.debug_registers)) == 0);
    assert(lib_memory_compare(decoded.execution.test_registers, image.ccpu.execution.test_registers,
        sizeof(decoded.execution.test_registers)) == 0);
    assert(lib_memory_compare(decoded.tlb.page_address, image.ccpu.tlb.page_address,
        sizeof(decoded.tlb.page_address)) == 0);
    assert(lib_memory_compare(decoded.tlb.entries, image.ccpu.tlb.entries,
        sizeof(decoded.tlb.entries)) == 0);
    assert(decoded.fpu.control == image.ccpu.fpu.control);
    assert(decoded.sas.memory_bytes == image.ccpu.sas.memory_bytes);
    assert(lib_memory_compare(decoded.memory, image.ccpu.memory,
        image.ccpu.sas.memory_bytes) == 0);
    assert(lib_memory_compare(decoded.page_types, image.ccpu.page_types,
        image.ccpu.sas.page_type_bytes) == 0);
    assert(lib_memory_compare(decoded.tlb_page_index, image.ccpu.tlb_page_index,
        DLL_SOFTPC_COMPAT_CCPU_FAST_TLB_PAGE_COUNT) == 0);
    assert(lib_memory_compare(decoded.tlb.next_set, image.ccpu.tlb.next_set,
        sizeof(decoded.tlb.next_set)) == 0);
    /* The final cursor is checked before the decoded image can be applied. */
    {
        lib_u32 *last = &image.ccpu.tlb.next_set[DLL_SOFTPC_COMPAT_CCPU_TLB_ENTRY_COUNT - 1];
        lib_u32 saved = *last;
        *last = DLL_SOFTPC_COMPAT_CCPU_TLB_SET_COUNT;
        stream.byte_count = stream.offset = 0;
        assert(dll_softpc_compat_ccpu_archive_write_core(&image.ccpu,
            dll_softpc_machine_test_checkpoint_write_bytes, &stream) == LIB_STATUS_OK);
        *last = saved;
        assert(dll_softpc_compat_ccpu_archive_read_core(&decoded, image.ccpu.sas.memory_bytes,
            dll_softpc_machine_test_checkpoint_read_bytes, &stream) == LIB_STATUS_INVALID_ARGUMENT);
        assert(!dll_softpc_compat_ccpu_archive_restore(&decoded));
    }
    dll_softpc_compat_ccpu_archive_dispose(&decoded);
    lib_release(stream.bytes);

    assert(dll_softpc_compat_devices_device_archive_write(image.devices,
        dll_softpc_machine_test_checkpoint_write_bytes, &device_stream) == LIB_STATUS_OK);
    assert(device_stream.byte_count != 0u);
    /* The eight canonical identity bytes are mandatory; a truncated stream
       must fail cleanly. */
    device_stream.byte_count -= 8u;
    assert(dll_softpc_compat_devices_device_archive_read(&decoded_devices,
        dll_softpc_machine_test_checkpoint_read_bytes, &device_stream) != LIB_STATUS_OK);
    assert(decoded_devices == NULL);
    device_stream.byte_count += 8u;
    device_stream.offset = 0u;
    assert(dll_softpc_compat_devices_device_archive_read(&decoded_devices,
        dll_softpc_machine_test_checkpoint_read_bytes, &device_stream) == LIB_STATUS_OK);
    assert(device_stream.offset == device_stream.byte_count);
    assert(dll_softpc_compat_devices_device_archive_write(decoded_devices,
        dll_softpc_machine_test_checkpoint_write_bytes, &device_round_trip) == LIB_STATUS_OK);
    assert(device_round_trip.byte_count == device_stream.byte_count);
    assert(lib_memory_compare(device_round_trip.bytes, device_stream.bytes,
        device_stream.byte_count) == 0);
    outb(MOUSE_PORT_0, 0x87u);
    assert(dll_softpc_compat_devices_device_archive_restore(decoded_devices));
    softpc_device_snapshot_capture_inport_mouse(&mouse_after);
    assert(mouse_after.startup_interrupt_bursts == mouse_before.startup_interrupt_bursts);
    assert(mouse_after.mode == 0x11u);
    softpc_device_snapshot_capture_pic(&mouse_pic);
    assert(mouse_pic.adapter[1].count[1] == saved_mouse_pic.adapter[1].count[1]);
    outb(MOUSE_PORT_0, 0x87u);
    dll_softpc_compat_devices_device_archive_dispose(decoded_devices);
    lib_release(device_round_trip.bytes);
    lib_release(device_stream.bytes);

    assert(dll_softpc_machine_snapshot_image_write(&image, dll_softpc_machine_test_checkpoint_write_bytes,
        &image_stream) == LIB_STATUS_OK);
    assert(image_stream.byte_count >= 16u);
    dll_softpc_machine_test_checkpoint_byte_stream header = image_stream;
    header.byte_count = 3u; /* Short read of the four-byte format. */
    assert(dll_softpc_machine_snapshot_image_read(&decoded_image,
        dll_softpc_machine_test_checkpoint_read_bytes, &header) == LIB_STATUS_INVALID_ARGUMENT);
    assert(header.offset == 0u);
    header = image_stream;
    header.offset = 4u; /* The RAM size cannot serve as a format identifier. */
    assert(dll_softpc_machine_snapshot_image_read(&decoded_image,
        dll_softpc_machine_test_checkpoint_read_bytes, &header) == LIB_STATUS_INVALID_ARGUMENT);
    assert(header.offset == 8u);
    assert(image_stream.bytes[3] == 'W');
    image_stream.bytes[3] = 'V';
    assert(dll_softpc_machine_snapshot_image_read(&decoded_image,
        dll_softpc_machine_test_checkpoint_read_bytes,
        &image_stream) == LIB_STATUS_INVALID_ARGUMENT);
    assert(image_stream.offset == 4u);
    image_stream.bytes[3] = 'W';
    image_stream.offset = 0u;
    image_stream.bytes[5] ^= 0x10u; /* Header and SAS sizes must agree. */
    assert(dll_softpc_machine_snapshot_image_read(&decoded_image, dll_softpc_machine_test_checkpoint_read_bytes,
        &image_stream) == LIB_STATUS_INVALID_ARGUMENT);
    image_stream.bytes[5] ^= 0x10u;
    image_stream.offset = 0u;
    assert(dll_softpc_machine_snapshot_image_read(&decoded_image,
        dll_softpc_machine_test_checkpoint_read_bytes,
        &image_stream) == LIB_STATUS_OK);
    assert(image_stream.offset == image_stream.byte_count);
    assert(decoded_image.ccpu.memory && decoded_image.devices && decoded_image.media);
    assert(decoded_image.ccpu.execution.debug_exception_pending == 1u);
    assert(decoded_image.entry.halted == image.entry.halted);
    assert(decoded_image.entry.trap == image.entry.trap);
    assert(lib_memory_compare(decoded_image.ccpu.memory, image.ccpu.memory,
        image.ccpu.sas.memory_bytes) == 0);
    dll_softpc_machine_snapshot_image_dispose(&decoded_image);
    lib_release(image_stream.bytes);

    NpxFIP = 0x99aabbccu;
    DoNpxException();
    NpxIntrNeeded = FALSE;
    c_setEAX(0u);
    c_setEIP(0u);
    debug_exception_pending = FALSE;
    CCPU_DR[0] = CCPU_DR[7] = 0u;
    setup_breakpoints();
    lib_memory_set(fpu_stack, 0, sizeof(fpu_stack));
    setNpxStackRegs(fpu_stack);
    setNpxControlReg(0x037fu);
    setNpxStatusReg(0u);
    cmos_outb(CMOS_PORT, CMOS_SHUT_DOWN);
    cmos_outb(CMOS_DATA, 0x42u);
    assert(dll_softpc_machine_write_physical(dll_softpc_machine_test_probe.machine, 0x5000u, altered,
        sizeof(altered)) == DLL_SOFTPC_MACHINE_OK);
    flush_tlb();
    assert(dll_softpc_compat_media_archive_prepare(image.media) == LIB_STATUS_OK);
    assert(dll_softpc_compat_media_archive_restore(image.media) == LIB_STATUS_OK);
    assert(dll_softpc_compat_devices_device_snapshot_restore_floppy_host(
        &(dll_softpc_compat_devices_device_floppy_host_state){.drive_type = {4u, 0u}}));
    assert(dll_softpc_machine_snapshot_image_restore(&image) == LIB_STATUS_OK);
    assert(debug_exception_pending);
    {
        dll_softpc_compat_devices_device_floppy_host_state floppy;
        dll_softpc_compat_devices_device_snapshot_capture_floppy_host(&floppy);
        assert(floppy.drive_type[0] == 3u && floppy.drive_type[1] == 0u);
        assert(!dll_softpc_compat_devices_device_snapshot_restore_floppy_host(
            &(dll_softpc_compat_devices_device_floppy_host_state){.drive_type = {6u, 0u}}));
        assert(!dll_softpc_compat_devices_device_snapshot_restore_floppy_host(
            &(dll_softpc_compat_devices_device_floppy_host_state){.drive_type = {4u, 4u}}));
    }
    assert(NpxIntrNeeded && NpxFIP == 0x55667788u);
    TakeNpxExceptionInt();
    assert(!NpxIntrNeeded && NpxFIP == 0x11223344u);
    assert(image.entry.halted && image.entry.trap == 0u);
    assert(c_getEAX() == 0x12345678u && c_getEIP() == 0x7654u);
    assert(CCPU_DR[0] == 0x1234u && CCPU_DR[7] == 1u);
    assert(nr_inst_break == 1u && nr_data_break == 0u);
    CCPU_DR[6] = 0u;
    check_for_inst_exception(0x1234u);
    assert((CCPU_DR[6] & 1u) != 0u);
    assert(getNpxControlReg() == 0x027fu && getNpxStatusReg() == 0x2800u);
    getNpxStackRegs(fpu_stack);
    for (index = 0; index < 8u; ++index) {
        assert(fpu_stack[index].fpvalue == (index & 1u ? -1.25 : 1.25) * (index + 1u));
        assert(fpu_stack[index].tagvalue == (index & 1u));
    }
    cmos_outb(CMOS_PORT, CMOS_SHUT_DOWN);
    cmos_inb(CMOS_DATA, &cmos_value);
    assert(cmos_value == 0x5au);
    assert(dll_softpc_machine_read_physical(dll_softpc_machine_test_probe.machine, 0x5000u, readback,
        sizeof(readback)) == DLL_SOFTPC_MACHINE_OK);
    assert(readback[0] == marker[0] && readback[1] == marker[1]);
    /* The restored TLB must remain live even after the restored page table is
       changed; rebuilding or flushing it would instead produce 0x4123. */
    assert(dll_softpc_machine_write_physical(dll_softpc_machine_test_probe.machine, 0x2000u, new_page,
        sizeof(new_page)) == DLL_SOFTPC_MACHINE_OK);
    assert(lin2phy(0x400123u, 0) == 0x3123u);
    dll_softpc_machine_snapshot_image_dispose(&image);
}

static void dll_softpc_machine_test_verify_pit_archive(void)
{
    softpc_device_pit_state saved, restored;

    assert(dll_softpc_machine_reset(dll_softpc_machine_test_probe.machine) == DLL_SOFTPC_MACHINE_OK);
    /* Program channel zero into a non-default active state, then prove that
       a later incompatible reprogram is replaced by the semantic archive. */
    outb(0x43u, 0x36u);
    outb(0x40u, 0x34u);
    outb(0x40u, 0x12u);
    softpc_device_snapshot_capture_pit(&saved);
    outb(0x43u, 0x30u);
    outb(0x40u, 0x78u);
    outb(0x40u, 0x56u);
    assert(softpc_device_snapshot_restore_pit(&saved));
    softpc_device_snapshot_capture_pit(&restored);
    assert(restored.counter[0].mode == saved.counter[0].mode);
    assert(restored.counter[0].read_load == saved.counter[0].read_load);
    assert(restored.counter[0].initial_count == saved.counter[0].initial_count);
    assert(restored.counter[0].state == saved.counter[0].state);
    assert(restored.counter[0].action_on_wait_complete ==
        saved.counter[0].action_on_wait_complete);
    restored = saved;
    restored.counter[0].state = 0xffffffffu;
    assert(!softpc_device_snapshot_restore_pit(&restored));
    /* The saved action IDs have distinct wait and gate domains. */
    restored = saved;
    restored.counter[0].action_on_wait_complete = 5; /* Counting0 on gate */
    assert(!softpc_device_snapshot_restore_pit(&restored));
    restored = saved;
    restored.counter[0].action_on_gate_enabled = 4; /* Counting0 on write */
    assert(!softpc_device_snapshot_restore_pit(&restored));
    restored.counter[0].action_on_wait_complete = 4;
    restored.counter[0].action_on_gate_enabled = 5;
    assert(softpc_device_snapshot_restore_pit(&restored));
    softpc_device_snapshot_capture_pit(&restored);
    assert(restored.counter[0].action_on_wait_complete == 4);
    assert(restored.counter[0].action_on_gate_enabled == 5);
    assert(softpc_device_snapshot_restore_pit(&saved));
}

static void dll_softpc_machine_test_verify_controller_archives(void)
{
    dll_softpc_compat_devices_device_dma_state dma_saved, dma_restored;
    softpc_device_pic_state pic_saved, pic_restored;
    softpc_device_fdc_state fdc_saved, fdc_restored;
    softpc_device_hdd_state hdd_saved, hdd_restored;
    softpc_device_ppi_state ppi_saved, ppi_restored;
    softpc_device_inport_mouse_state mouse_saved, mouse_restored;
    softpc_device_keyboard_state keyboard_saved, keyboard_restored;
    static dll_softpc_compat_devices_device_video_memory_state video_memory_saved,
        video_memory_restored;
    softpc_device_video_controller_state video_controller_saved = {0},
        video_controller_restored = {0};
    softpc_device_serial_controller_state serial_saved, serial_restored;
    dll_softpc_compat_devices_device_serial_host_state serial_host_saved, serial_host_restored;
    softpc_device_parallel_controller_state parallel_saved = {0}, parallel_restored = {0};
    dll_softpc_compat_devices_device_parallel_host_state parallel_host_saved, parallel_host_restored;
    dll_softpc_compat_devices_device_archive *keyboard_archive, *parallel_archive;
    half_word value;
    int command;

    assert(dll_softpc_machine_reset(dll_softpc_machine_test_probe.machine) == DLL_SOFTPC_MACHINE_OK);

    /* Drive each controller through its normal port interface before taking
       the archive.  The subsequent capture proves restore reinstalled the
       semantic registers rather than merely retaining the saved C object. */
    outb(0x21u, 0x5au);
    ica_hw_interrupt(ICA_MASTER, 1u, 1);
    softpc_device_snapshot_capture_pic(&pic_saved);
    outb(0x21u, 0xffu);
    softpc_device_snapshot_restore_pic(&pic_saved);
    softpc_device_snapshot_capture_pic(&pic_restored);
    assert(pic_restored.adapter[0].imr == pic_saved.adapter[0].imr);
    assert(pic_restored.adapter[0].irr == pic_saved.adapter[0].irr);

    outb(DMA_CLEAR_FLIP_FLOP, 0u);
    outb(DMA_CH2_ADDRESS, 0x34u);
    outb(DMA_CH2_ADDRESS, 0x12u);
    outb(DMA_CLEAR_FLIP_FLOP, 0u);
    outb(DMA_CH2_COUNT, 0x78u);
    outb(DMA_CH2_COUNT, 0x56u);
    outb(DMA_FLA_PAGE_REG, 0x9au);
    dll_softpc_compat_devices_device_snapshot_capture_dma(&dma_saved);
    outb(DMA_CLEAR_FLIP_FLOP, 0u);
    outb(DMA_CH2_ADDRESS, 0u);
    outb(DMA_CH2_ADDRESS, 0u);
    outb(DMA_FLA_PAGE_REG, 0u);
    dma_restored = dma_saved;
    dma_restored.first_last[1] = 2u;
    assert(!dll_softpc_compat_devices_device_snapshot_restore_dma(&dma_restored));
    dll_softpc_compat_devices_device_snapshot_capture_dma(&dma_restored);
    assert(dma_restored.base_address[0][2][0] == 0u);
    assert(dll_softpc_compat_devices_device_snapshot_restore_dma(&dma_saved));
    dll_softpc_compat_devices_device_snapshot_capture_dma(&dma_restored);
    assert(lib_memory_compare(dma_restored.base_address[0][2],
        dma_saved.base_address[0][2], 2u) == 0);
    assert(lib_memory_compare(dma_restored.base_count[0][2],
        dma_saved.base_count[0][2], 2u) == 0);
    assert(dma_restored.page[1] == dma_saved.page[1]);

    outb(DISKETTE_DOR_REG, 0x1cu);
    outb(DISKETTE_DATA_REG, 0x03u); /* FDC SPECIFY */
    inb(DISKETTE_STATUS_REG, &value);
    outb(DISKETTE_DATA_REG, 0xdfu);
    softpc_device_snapshot_capture_fdc(&fdc_saved);
    /* Sense Interrupt Status consumes a separate two-byte result per
       drive. Exhaust all reset slots, then replay the same guest reads. */
    outb(DISKETTE_DOR_REG, 0u);
    outb(DISKETTE_DOR_REG, 0x1cu);
    softpc_device_snapshot_capture_fdc(&fdc_restored);
    for (unsigned pass = 0; pass != 2; ++pass) {
        if (pass) assert(softpc_device_snapshot_restore_fdc(&fdc_restored));
        for (unsigned drive = 0; drive != 4; ++drive) {
            inb(DISKETTE_STATUS_REG, &value);
            outb(DISKETTE_DATA_REG, 0x08u);
            inb(DISKETTE_STATUS_REG, &value);
            inb(DISKETTE_DATA_REG, &value);
            assert(value == 0xc0u + drive);
            inb(DISKETTE_STATUS_REG, &value);
            inb(DISKETTE_DATA_REG, &value);
            assert(value == 0u);
        }
    }
    outb(DISKETTE_DOR_REG, 0u);
    assert(softpc_device_snapshot_restore_fdc(&fdc_saved));
    softpc_device_snapshot_capture_fdc(&fdc_restored);
    assert(fdc_restored.dor == fdc_saved.dor);
    assert(fdc_restored.current_command == fdc_saved.current_command);
    assert(fdc_restored.command_count == 2u);
    inb(DISKETTE_STATUS_REG, &value);
    outb(DISKETTE_DATA_REG, 0x03u); /* Complete SPECIFY with ND set. */
    softpc_device_snapshot_capture_fdc(&fdc_restored);
    assert(fdc_restored.ndma_enabled);

    outb(0x1f2u, 0x03u);
    outb(0x1f3u, 0x05u);
    outb(0x1f4u, 0x07u);
    softpc_device_snapshot_capture_hdd(&hdd_saved);
    outb(0x1f2u, 0u);
    outb(0x1f3u, 0u);
    assert(softpc_device_snapshot_restore_hdd(&hdd_saved));
    softpc_device_snapshot_capture_hdd(&hdd_restored);
    assert(lib_memory_compare(hdd_restored.taskfile, hdd_saved.taskfile,
        sizeof(hdd_saved.taskfile)) == 0);
    /* CHS 1/2/3 with four heads and five sectors maps to sector 32. */
    outb(0x1f6u, 0xa3u);
    outb(0x1f2u, 5u);
    outb(0x1f7u, 0x91u);
    softpc_device_snapshot_capture_hdd(&hdd_restored);
    outb(0x1f6u, 0xa0u);
    outb(0x1f2u, 9u);
    outb(0x1f7u, 0x91u);
    assert(softpc_device_snapshot_restore_hdd(&hdd_restored));
    outb(0x1f6u, 0xa2u);
    outb(0x1f2u, 1u);
    outb(0x1f3u, 3u);
    outb(0x1f4u, 1u);
    outb(0x1f5u, 0u);
    outb(0x1f7u, 0x20u);
    inb(0x1f7u, &value);
    assert((value & 9u) == 8u);
    for (unsigned i = 0; i < 256u; ++i) {
        word data;
        inw(0x1f0u, &data);
        assert(data == (i == 0u ? 0x5au : 0u));
    }
    /* Interrupt the transfer in the other read phase before restoring. */
    for (unsigned count = 1; count <= 2; ++count) {
        word data;
        outb(0x1f2u, (half_word)count);
        outb(0x1f3u, 3u);
        outb(0x1f7u, 0x20u);
        for (unsigned i = 0; i < 10; ++i) inw(0x1f0u, &data);
        softpc_device_snapshot_capture_hdd(&hdd_restored);
        for (unsigned i = 10; i < 256 * count; ++i) inw(0x1f0u, &data);
        inb(0x1f7u, &value);
        assert((value & 0x89u) == 0);
        outb(0x1f2u, (half_word)(3 - count));
        outb(0x1f3u, 3u);
        outb(0x1f7u, 0x20u);
        assert(softpc_device_snapshot_restore_hdd(&hdd_restored));
        for (unsigned i = 10; i < 256; ++i) inw(0x1f0u, &data);
        inb(0x1f7u, &value);
        assert((value & 0x89u) == (count == 2 ? 8u : 0u));
        if (count == 2) {
            for (unsigned i = 0; i < 256; ++i) {
                inw(0x1f0u, &data);
                assert(data == (i == 0 ? 0xa5u : 0u));
            }
        }
    }
    for (unsigned op = 0x30u; op <= 0x50u; op += 0x20u) {
        word data;
        outb(0x1f2u, 1u);
        outb(0x1f3u, 3u);
        outb(0x1f7u, (half_word)op);
        for (unsigned i = 0; i < 10; ++i) outw(0x1f0u, 0x1122u);
        softpc_device_snapshot_capture_hdd(&hdd_restored);
        for (unsigned i = 10; i < 256; ++i) outw(0x1f0u, 0x3344u);
        assert(softpc_device_snapshot_restore_hdd(&hdd_restored));
        for (unsigned i = 10; i < 256; ++i) outw(0x1f0u, 0x5566u);
        inb(0x1f7u, &value);
        assert(!(value & 0x89u));
        outb(0x1f2u, 1u);
        outb(0x1f3u, 3u);
        outb(0x1f7u, 0x20u);
        for (unsigned i = 0; i < 256; ++i) {
            inw(0x1f0u, &data);
            assert(data == (i < 10 ? 0x1122u : 0x5566u));
        }
    }
    for (command = 0; command <= 15; ++command) {
        hdd_restored = hdd_saved;
        hdd_restored.active_command = command;
        assert(softpc_device_snapshot_restore_hdd(&hdd_restored));
        softpc_device_snapshot_capture_hdd(&hdd_restored);
        assert(hdd_restored.active_command == command);
    }
    hdd_restored.active_command = -1;
    assert(!softpc_device_snapshot_restore_hdd(&hdd_restored));
    hdd_restored.active_command = 16;
    assert(!softpc_device_snapshot_restore_hdd(&hdd_restored));
    assert(softpc_device_snapshot_restore_hdd(&hdd_saved));

    outb(0x61u, 0x01u);
    softpc_device_snapshot_capture_ppi(&ppi_saved);
    outb(0x61u, 0u);
    softpc_device_snapshot_restore_ppi(&ppi_saved);
    softpc_device_snapshot_capture_ppi(&ppi_restored);
    assert(ppi_restored.register_value == ppi_saved.register_value);

    /* COM and LPT each have a controller plus a finite virtual host carrier.
       Restore both after destructive port traffic; output-file endpoints are
       explicitly outside the archive contract and reject capture. */
    outb(0x3f8u, 0x5au);
    outb(0x3fbu, 0x1bu);
    softpc_device_snapshot_capture_serial_controller(&serial_saved);
    assert(dll_softpc_compat_devices_device_snapshot_capture_serial_host(&serial_host_saved));
    {
        half_word received;
        extern void com_recv_char(int adapter);
        inb(0x3f8u, &received); /* Finish the original first-read flush. */
        serial_host_saved.port[0].rx[0] = 0x51u;
        serial_host_saved.port[0].rx[1] = 0x52u;
        serial_host_saved.port[0].rx_count = 2u;
        assert(dll_softpc_compat_devices_device_snapshot_restore_serial_host(&serial_host_saved));
        com_recv_char(0);
        inb(0x3f8u, &received); /* Data-ready -> follow-up input query. */
        assert(received == 0x51u);
        {
            dll_softpc_compat_devices_device_archive *pending = NULL;
            assert(dll_softpc_compat_devices_device_archive_capture(&pending));
            dll_softpc_compat_devices_device_archive_dispose(pending);
        }
        softpc_device_snapshot_capture_serial_controller(&serial_saved);
        assert(dll_softpc_compat_devices_device_snapshot_capture_serial_host(&serial_host_saved));
    }
    outb(0x3f8u, 0u);
    outb(0x3fbu, 0u);
    assert(softpc_device_snapshot_restore_serial_controller(&serial_saved));
    assert(dll_softpc_compat_devices_device_snapshot_restore_serial_host(&serial_host_saved));
    softpc_device_snapshot_capture_serial_controller(&serial_restored);
    assert(dll_softpc_compat_devices_device_snapshot_capture_serial_host(&serial_host_restored));
    assert(lib_memory_compare(&serial_restored, &serial_saved, sizeof(serial_saved)) == 0);
    assert(lib_memory_compare(&serial_host_restored, &serial_host_saved,
        sizeof(serial_host_saved)) == 0);

    /* Restored MCR must route the first write through loopback. */
    outb(0x3fbu, 3u);
    outb(0x3fcu, 0x1fu);
    softpc_device_snapshot_capture_serial_controller(&serial_saved);
    outb(0x3fcu, 0u);
    assert(softpc_device_snapshot_restore_serial_controller(&serial_saved));
    outb(0x3f8u, 0xa5u);
    {
        half_word received;
        inb(0x3f8u, &received);
        assert(received == 0xa5u);
    }
    outb(0x3fcu, 0u);

    outb(0x378u, 0x5au);
    outb(0x37au, 0xedu);
    outb(0x37au, 0xecu);
    softpc_device_snapshot_capture_parallel_controller(&parallel_saved);
    assert(dll_softpc_compat_devices_device_snapshot_capture_parallel_host(&parallel_host_saved));
    outb(0x378u, 0u);
    outb(0x37au, 0u);
    softpc_device_snapshot_restore_parallel_controller(&parallel_saved);
    assert(dll_softpc_compat_devices_device_snapshot_restore_parallel_host(&parallel_host_saved));
    softpc_device_snapshot_capture_parallel_controller(&parallel_restored);
    assert(dll_softpc_compat_devices_device_snapshot_capture_parallel_host(&parallel_host_restored));
    assert(lib_memory_compare(&parallel_restored, &parallel_saved,
        sizeof(parallel_saved)) == 0);
    assert(lib_memory_compare(&parallel_host_restored, &parallel_host_saved,
        sizeof(parallel_host_saved)) == 0);

    assert(dll_softpc_compat_host_com_set_output_path(0, "snapshot-external-com.log"));
    assert(dll_softpc_compat_devices_device_snapshot_capture_serial_host(&serial_host_saved));
    assert(dll_softpc_compat_host_com_set_output_path(0, NULL));
    assert(dll_softpc_compat_host_lpt_set_output_path(0, "snapshot-external-lpt.log"));
    assert(dll_softpc_compat_devices_device_snapshot_capture_parallel_host(&parallel_host_saved));
    assert(dll_softpc_compat_host_lpt_set_output_path(0, NULL));

    /* The delayed printer ACK is scheduler state, not a host artifact.  A
       full archive must accept its semantic callback ID and restore it. */
    q_event_init();
    outb(0x378u, 0x33u);
    outb(0x37au, 0xecu);
    outb(0x37au, 0xedu);
    parallel_archive = NULL;
    assert(dll_softpc_compat_devices_device_archive_capture(&parallel_archive));
    outb(0x378u, 0u);
    q_event_init();
    assert(dll_softpc_compat_devices_device_archive_restore(parallel_archive));
    inb(0x378u, &value);
    assert(value == 0x33u);
    c_cpu_q_ev_set_count(0u);
    dispatch_q_event();
    inb(0x379u, &value);
    assert((value & 0x40u) == 0u);
    inb(0x379u, &value);
    assert((value & 0x40u) != 0u);
    /* Polling before either timer fires must cancel both callbacks. */
    Q_EVENT_SNAPSHOT_STATE queue;
    assert(dll_softpc_compat_devices_device_archive_restore(parallel_archive));
    inb(0x379u, &value);
    assert((value & 0x40u) != 0u);
    inb(0x379u, &value);
    assert((value & 0x40u) == 0u);
    q_event_snapshot_measure(&queue);
    assert(queue.quick_entries == 0u);
    dll_softpc_compat_devices_device_archive_dispose(parallel_archive);

    /* Preserve the InPort's held movement and selected register without
       replaying port I/O.
       The guest owns its DOS INT 33h driver. */
    outb(MOUSE_PORT_0, 0x87u);
    mouse_send(11, -7, 1, 0);
    outb(MOUSE_PORT_1, 0x30u);
    outb(MOUSE_PORT_0, INTERNAL_DATA1_REG);
    lib_memory_set(&mouse_saved, 0, sizeof(mouse_saved));
    softpc_device_snapshot_capture_inport_mouse(&mouse_saved);
    outb(MOUSE_PORT_0, 0x80u);
    mouse_send(-1, 1, 0, 1);
    assert(softpc_device_snapshot_restore_inport_mouse(&mouse_saved));
    lib_memory_set(&mouse_restored, 0, sizeof(mouse_restored));
    softpc_device_snapshot_capture_inport_mouse(&mouse_restored);
    assert(lib_memory_compare(&mouse_restored, &mouse_saved, sizeof(mouse_saved)) == 0);
    mouse_restored.id_toggle = 4;
    assert(!softpc_device_snapshot_restore_inport_mouse(&mouse_restored));
    inb(MOUSE_PORT_1, &value);
    assert(value == 11u);

    /* Plane bytes and programmable DAC entries are guest state.  This does
       not claim controller-register restore; that is a later receiver. */
    EGA_planes[0] = 0x12u;
    EGA_planes[DLL_SOFTPC_COMPAT_DEVICES_DEVICE_VIDEO_PLANE_BYTES - 1u] = 0x34u;
    DAC[7].red = 0x11u;
    DAC[7].green = 0x22u;
    DAC[7].blue = 0x33u;
    assert(dll_softpc_compat_devices_device_snapshot_capture_video_memory(&video_memory_saved));
    EGA_planes[0] = 0u;
    EGA_planes[DLL_SOFTPC_COMPAT_DEVICES_DEVICE_VIDEO_PLANE_BYTES - 1u] = 0u;
    DAC[7].red = DAC[7].green = DAC[7].blue = 0u;
    assert(dll_softpc_compat_devices_device_snapshot_restore_video_memory(&video_memory_saved));
    assert(dll_softpc_compat_devices_device_snapshot_capture_video_memory(&video_memory_restored));
    assert(lib_memory_compare(&video_memory_restored, &video_memory_saved,
        sizeof(video_memory_saved)) == 0);

    /* Controller bytes and the C-VID latches must be replayed through the
       original ports so the semantic capture survives a destructive change. */
    outb(EGA_SEQ_INDEX, 0x04u);
    outb(EGA_SEQ_DATA, 0x0eu);
    outb(EGA_GC_INDEX, 0x03u);
    outb(EGA_GC_DATA, 0x18u);
    outb(EGA_CRTC_INDEX, 0x0eu);
    outb(EGA_CRTC_DATA, 0x12u);
    inb(EGA_IPSTAT1_REG, &value);
    outb(EGA_AC_INDEX_DATA, 0x10u);
    outb(EGA_AC_INDEX_DATA, 0x01u);
    inb(EGA_IPSTAT1_REG, &value);
    outb(EGA_AC_INDEX_DATA, 0x13u);
    softpc_device_snapshot_capture_video_controller(
        &video_controller_saved);
    outb(EGA_SEQ_INDEX, 0x04u);
    outb(EGA_SEQ_DATA, 0x00u);
    outb(EGA_GC_INDEX, 0x03u);
    outb(EGA_GC_DATA, 0x00u);
    outb(EGA_CRTC_INDEX, 0x0eu);
    outb(EGA_CRTC_DATA, 0x00u);
    assert(softpc_device_snapshot_restore_video_controller(
        &video_controller_saved));
    softpc_device_snapshot_capture_video_controller(
        &video_controller_restored);
    assert(lib_memory_compare(&video_controller_restored, &video_controller_saved,
        sizeof(video_controller_saved)) == 0);
    video_controller_restored.dac_component = 3u;
    assert(!softpc_device_snapshot_restore_video_controller(
        &video_controller_restored));

    /* The 8042's pending FIFO and command latch are device state, not a
       frontend queue.  Capture through its real port path, mutate it, then
       compare a fresh semantic capture after restore. */
    insert_code_into_6805_buf(0x1eu);
    outb(0x64u, 0x60u);
    outb(0x60u, 0x25u);
    lib_memory_set(&keyboard_saved, 0, sizeof(keyboard_saved));
    softpc_device_snapshot_capture_keyboard(&keyboard_saved);
    outb(0x64u, 0xadu);
    insert_code_into_6805_buf(0x30u);
    assert(softpc_device_snapshot_restore_keyboard(&keyboard_saved));
    lib_memory_set(&keyboard_restored, 0, sizeof(keyboard_restored));
    softpc_device_snapshot_capture_keyboard(&keyboard_restored);
    assert(lib_memory_compare(&keyboard_restored, &keyboard_saved,
        sizeof(keyboard_saved)) == 0);
    keyboard_restored.fifo_count = 64;
    assert(!softpc_device_snapshot_restore_keyboard(&keyboard_restored));

    /* The IRQ is synchronous. Reading the port schedules a delayed refill. */
    q_event_init();
    outb(0x64u, 0x60u);
    outb(0x60u, 0x05u);
    host_key_down(30);
    q_event_snapshot_measure(&queue);
    assert(queue.quick_entries == 0u);
    inb(0x60u, &value);
    q_event_snapshot_measure(&queue);
    assert(queue.quick_entries == 1u);
    keyboard_archive = NULL;
    assert(dll_softpc_compat_devices_device_archive_capture(&keyboard_archive));
    q_event_init();
    assert(dll_softpc_compat_devices_device_archive_restore(keyboard_archive));
    softpc_device_snapshot_capture_keyboard(&keyboard_restored);
    assert(keyboard_restored.refill_event_handle != 0);
    c_cpu_q_ev_set_count(0u);
    dispatch_q_event();
    softpc_device_snapshot_capture_keyboard(&keyboard_restored);
    assert(keyboard_restored.refill_event_handle == 0);
    dll_softpc_compat_devices_device_archive_dispose(keyboard_archive);
}

int main(void)
{
    const char *path = "softpc-checkpoint-smoke.img";
    unsigned char sector[512] = {0};
    /* cli; BOP f0; hlt; inc ax. The last instruction must not execute. */
    const unsigned char outer[] = {0xfa, 0xc4, 0xc4, 0xf0, 0xf4, 0x40};
    const unsigned char inner[] = {0x90, 0xc4, 0xc4, 0xfe};
    dll_softpc_machine_options options = {0};
    void (*prior_bop)(void);
    FILE *file = fopen(path, "wb");
    assert(file != NULL);
    assert(fwrite(sector, 1u, sizeof(sector), file) == sizeof(sector));
    assert(fclose(file) == 0);
    file = fopen("softpc-checkpoint-hdd.img", "wb");
    assert(file && fseek(file, 32L * 512L, SEEK_SET) == 0);
    assert(fputc(0x5a, file) == 0x5a);
    assert(fseek(file, 33L * 512L, SEEK_SET) == 0);
    assert(fputc(0xa5, file) == 0xa5);
    assert(fseek(file, 2016L * 512L - 1L, SEEK_SET) == 0);
    assert(fputc(0, file) == 0 && fclose(file) == 0);
    options.hard_disk_path = "softpc-checkpoint-hdd.img";
    options.floppy_path = path;
    options.floppy_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    options.hard_disk_mode = LIB_STORAGE_MEDIUM_OVERLAY;
    assert(dll_softpc_machine_create(&options, &dll_softpc_machine_test_probe.machine) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_reset(dll_softpc_machine_test_probe.machine) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_write_physical(dll_softpc_machine_test_probe.machine, 0x500u, outer,
        sizeof(outer)) == DLL_SOFTPC_MACHINE_OK);
    assert(dll_softpc_machine_write_physical(dll_softpc_machine_test_probe.machine, 0x600u, inner,
        sizeof(inner)) == DLL_SOFTPC_MACHINE_OK);
    assert(c_setCS(0u) == 0);
    c_setEIP(0x500u);
    c_setEAX(0x1234u);
    prior_bop = BIOS[0xf0];
    BIOS[0xf0] = dll_softpc_machine_test_nested_bios;
    dll_softpc_compat_ccpu_lifecycle_observe(dll_softpc_machine_test_observe, &dll_softpc_machine_test_probe);
    assert(dll_softpc_machine_run(dll_softpc_machine_test_probe.machine) == DLL_SOFTPC_MACHINE_OK);
    dll_softpc_compat_ccpu_lifecycle_observe(NULL, NULL);
    BIOS[0xf0] = prior_bop;
    assert(dll_softpc_machine_test_probe.halted == 1u && dll_softpc_machine_test_probe.nested_returned && dll_softpc_machine_test_probe.captures == 1u);
    assert(c_getEAX() == 0x1234u && c_getEIP() == 0x505u);
    dll_softpc_machine_test_verify_reentry();
    dll_softpc_machine_test_verify_timeout();
    dll_softpc_machine_test_verify_translation();
    dll_softpc_machine_test_verify_stack_address_width();
    dll_softpc_machine_test_verify_cpu_side_state();
    dll_softpc_machine_test_verify_pic_initialization_archive();
    dll_softpc_machine_test_verify_sas_archive(dll_softpc_machine_test_probe.machine);
    dll_softpc_machine_test_verify_snapshot_archive();
    dll_softpc_machine_test_verify_pit_archive();
    dll_softpc_machine_test_verify_controller_archives();
    dll_softpc_machine_destroy(dll_softpc_machine_test_probe.machine);
    assert(dll_softpc_test_remove_image(options.hard_disk_path));
    assert(dll_softpc_test_remove_image(path));
    return 0;
}
