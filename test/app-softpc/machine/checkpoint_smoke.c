#include "../fixture_execution_interface.h"
#include "lib/types/types_interface.h"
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
typedef struct checkpoint_dac_entry {
    unsigned char red, green, blue;
} checkpoint_dac_entry;
extern unsigned char *EGA_planes;
extern checkpoint_dac_entry *DAC;

extern void (*BIOS[256])(void);
extern void c_setSS_BASE_LIMIT_AR(IU32 base, IU32 limit, IU16 ar);
extern unsigned long c_cpu_q_ev_get_count(void);
extern void c_cpu_q_ev_set_count(unsigned long count);
extern void dispatch_tic_event(void);
extern IU32 calc_q_inst_for_time(IU32 time);
extern IU32 calc_q_time_for_inst(IU32 count);
extern IBOOL DisableQuickTickRecal;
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

typedef struct checkpoint_probe {
    softpc_machine *machine;
    unsigned calls, nested, halted;
    int nested_returned;
    softpc_ccpu_entry entry;
    unsigned long counter;
    softpc_snapshot snapshot;
    unsigned captures;
    unsigned timeouts, wakes;
} checkpoint_probe;

static checkpoint_probe probe;
static unsigned event_count;
static void record_event(long param);

typedef struct checkpoint_byte_stream {
    unsigned char *bytes;
    lib_size byte_count;
    lib_size capacity;
    lib_size offset;
} checkpoint_byte_stream;

static lib_status checkpoint_write_bytes(void *context,
    const lib_u8 *bytes, lib_size byte_count)
{
    checkpoint_byte_stream *stream = context;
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

static lib_status checkpoint_read_bytes(void *context, lib_u8 *bytes,
    lib_size byte_count)
{
    checkpoint_byte_stream *stream = context;

    if (stream == NULL || (byte_count != 0u && bytes == NULL) ||
        stream->offset > stream->byte_count ||
        byte_count > stream->byte_count - stream->offset)
        return LIB_STATUS_INVALID_ARGUMENT;
    if (byte_count != 0u)
        lib_memory_copy(bytes, stream->bytes + stream->offset, byte_count);
    stream->offset += byte_count;
    return LIB_STATUS_OK;
}

static void nested_bios(void)
{
    /* Deliberately keep return state on a real C stack, exactly like the
       original keyboard/video BIOS callbacks. BOP FE must return here. */
    unsigned long saved_ip = c_getEIP();
    assert(softpc_snapshot_begin(&probe.snapshot) == LIB_STATUS_OK);
    c_setEIP(0x600u);
    assert(softpc_ccpu_lifecycle_depth() == 1);
    c_cpu_simulate();
    assert(softpc_ccpu_lifecycle_depth() == 1);
    assert(c_getEIP() == 0x604u);
    c_setEIP(saved_ip);
    probe.nested_returned = 1;
}

static void observe(void *context, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    checkpoint_probe *state = context;
    unsigned long ip = c_getEIP();
    assert(state == &probe);
    assert(++state->calls < 100u);
    assert(depth == 1u || depth == 2u);
    assert(softpc_ccpu_lifecycle_depth() == (long)depth);
    if (softpc_snapshot_checkpoint(&state->snapshot, depth)) {
        assert(depth == 1u && state->nested_returned);
        assert(state->snapshot.phase == SOFTPC_SNAPSHOT_READY);
        ++state->captures;
        assert(softpc_snapshot_finish(&state->snapshot) == LIB_STATUS_OK);
    }
    if (depth == 2u) {
        assert(!state->nested_returned && !entry->halted);
        assert(ip >= 0x600u && ip < 0x604u);
        ++state->nested;
        assert(state->snapshot.phase == SOFTPC_SNAPSHOT_WAITING);
        return; /* An inner CPU entry is not an outer capture boundary. */
    }
    if (entry->halted) {
        assert(state->nested_returned && state->nested != 0u);
        assert(ip == 0x505u); /* HLT has already advanced IP. */
        ++state->halted;
        state->entry = *entry;
        state->counter = c_cpu_q_ev_get_count();
        softpc_machine_request_stop(state->machine);
    }
}

static void reentered_halt(void *context, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    checkpoint_probe *state = context;
    assert(depth == 1u && entry->halted && entry->trap == state->entry.trap);
    assert(c_getEIP() == 0x505u && c_getEAX() == 0x1234u);
    assert(c_cpu_q_ev_get_count() == state->counter);
    assert(++state->calls == 1u);
    /* Resume while an existing invocation is live must not nest the CPU. */
    assert(!softpc_ccpu_lifecycle_resume(entry));
    softpc_machine_request_stop(state->machine);
}

static void capture_shadow(void *context, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    checkpoint_probe *state = context;
    assert(depth == 1u && !entry->halted && ++state->calls < 10u);
    if (c_getEIP() != 0x702u) return;
    assert((c_getEFLAGS() & 0x200u) != 0u && c_getEAX() == 0x10u);
    state->entry = *entry;
    state->counter = c_cpu_q_ev_get_count();
    softpc_machine_request_stop(state->machine);
}

static void resumed_wake(void *context)
{
    checkpoint_probe *state = context;
    /* The first restored checkpoint must precede queued host work. */
    assert(state->calls != 0u);
    ++state->wakes;
}

static void finish_shadow(void *context, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    checkpoint_probe *state = context;
    assert(depth == 1u && ++state->calls < 100u);
    if (state->calls == 1u) {
        assert(c_getEIP() == 0x702u && !entry->halted);
        assert(c_cpu_q_ev_get_count() == state->counter);
    }
    if (entry->halted) {
        unsigned char marker[2];
        assert(c_getEIP() == 0x705u && c_getEAX() == 0x11u);
        assert(softpc_machine_read_physical(state->machine, 0xa00u,
            marker, sizeof(marker)) == SOFTPC_MACHINE_OK);
        /* IRQ handler must observe the INC after STI, never the prior AX. */
        assert(marker[0] == 0x11u && marker[1] == 0u);
        ++state->halted;
        softpc_machine_request_stop(state->machine);
    }
}

static void cancelled_halt(void *context, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    checkpoint_probe *state = context;
    assert(depth == 1u && entry->halted && c_getEIP() == 0x505u);
    if (++state->calls == 1u) {
        ica_hw_interrupt(ICA_MASTER, 5, 1);
        ica_clear_int(ICA_MASTER, 5);
    } else {
        softpc_machine_request_stop(state->machine);
    }
}

static void verify_reentry(void)
{
    const unsigned char program[] = { 0xfa, 0xfb, 0x40, 0xfa, 0xf4 };
    const unsigned char handler[] = { 0xa3, 0x00, 0x0a, 0xcf };
    const unsigned char vector[] = { 0x00, 0x09, 0x00, 0x00 };
    softpc_ccpu_entry invalid = { 2, 0u };
    unsigned long flags = c_getEFLAGS();
    unsigned repeat;
    assert(!softpc_ccpu_lifecycle_resume(NULL));
    assert(!softpc_ccpu_lifecycle_resume(&invalid));
    invalid = (softpc_ccpu_entry){ 0, 1u };
    assert(!softpc_ccpu_lifecycle_resume(&invalid));
    invalid = (softpc_ccpu_entry){ 1, 2u };
    assert(!softpc_ccpu_lifecycle_resume(&invalid));
    softpc_ccpu_lifecycle_observe(reentered_halt, &probe);
    /* Debug may have changed TF while a previous HLT was paused. Its pending
       trap remains the one captured on instruction entry, not the new TF. */
    c_setEFLAGS(flags | 0x100u);
    for (repeat = 0; repeat < 4u; ++repeat) {
        probe.entry.trap = repeat & 1u;
        c_setEFLAGS((flags & ~0x100u) | (probe.entry.trap ? 0u : 0x100u));
        probe.calls = 0u;
        assert(softpc_ccpu_lifecycle_resume(&probe.entry));
        assert(softpc_ccpu_lifecycle_depth() == 0);
        softpc_ccpu_lifecycle_clear_exit();
        assert(probe.calls == 1u);
        assert(((c_getEFLAGS() >> 8) & 1u) == !probe.entry.trap);
    }
    /* With INTR withdrawn before the next sample, HLT must keep waiting. */
    ica0_post(); ica1_post();
    ica_outb(0x21u, 0xdfu);
    c_setEFLAGS(0x202u);
    probe.calls = probe.entry.trap = 0u;
    softpc_ccpu_lifecycle_observe(cancelled_halt, &probe);
    assert(softpc_ccpu_lifecycle_resume(&probe.entry));
    softpc_ccpu_lifecycle_clear_exit();
    softpc_ccpu_lifecycle_observe(NULL, NULL);
    assert(probe.calls == 2u);
    c_setEFLAGS(2u);
    assert(softpc_machine_write_physical(probe.machine, 0x700u,
        program, sizeof(program)) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_write_physical(probe.machine, 0x900u,
        handler, sizeof(handler)) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_write_physical(probe.machine, 0x20u,
        vector, sizeof(vector)) == SOFTPC_MACHINE_OK);
    assert(c_setSS(0u) == 0 && c_setDS(0u) == 0);
    c_setESP(0x2000u);
    c_setEIP(0x700u);
    c_setEAX(0x10u);
    /* Configure the real master PIC for IRQ0 -> vector 8. */
    outb(0x20u, 0x11u); outb(0x21u, 0x08u);
    outb(0x21u, 0x04u); outb(0x21u, 0x01u);
    outb(0x21u, 0xfeu); outb(0xa1u, 0xffu);
    probe.calls = 0u;
    softpc_ccpu_lifecycle_observe(capture_shadow, &probe);
    assert(softpc_machine_run(probe.machine) == SOFTPC_MACHINE_OK);
    assert(c_getEIP() == 0x702u && !probe.entry.halted);
    ica_hw_interrupt(ICA_MASTER, 0u, 1);
    probe.calls = probe.halted = 0u;
    softpc_ccpu_lifecycle_observe(finish_shadow, &probe);
    softpc_machine_set_executor_callback(probe.machine, resumed_wake, &probe);
    softpc_machine_request_wake(probe.machine);
    assert(softpc_ccpu_lifecycle_resume(&probe.entry));
    softpc_ccpu_lifecycle_clear_exit();
    softpc_machine_set_executor_callback(probe.machine, NULL, NULL);
    assert(probe.halted == 1u && probe.wakes != 0u);
    softpc_ccpu_lifecycle_observe(NULL, NULL);
}

static void observe_timeout(void *context, unsigned long depth,
    const softpc_ccpu_entry *entry)
{
    checkpoint_probe *state = context;
    ++state->calls; /* No instruction/iteration budget: only the host deadline. */
    if (!softpc_snapshot_checkpoint(&state->snapshot, depth)) return;
    assert(depth == 2u && entry->halted && !state->nested_returned);
    assert(state->snapshot.phase == SOFTPC_SNAPSHOT_FAILED);
    assert(state->snapshot.status == LIB_STATUS_LIMIT_EXCEEDED);
    ++state->timeouts;
    /* The failed capture does not unwind. The test explicitly stops the CPU
       for cleanup; no saved continuation is claimed for this inner stack. */
    softpc_machine_request_stop(state->machine);
}

static void verify_timeout(void)
{
    const unsigned char outer[] = { 0xc4, 0xc4, 0xf0, 0xf4 };
    const unsigned char inner[] = { 0xfa, 0xf4 };
    void (*prior_bop)(void);
    assert(softpc_machine_reset(probe.machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_write_physical(probe.machine, 0x500u, outer,
        sizeof(outer)) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_write_physical(probe.machine, 0x600u, inner,
        sizeof(inner)) == SOFTPC_MACHINE_OK);
    assert(c_setCS(0u) == 0);
    c_setEIP(0x500u);
    probe.calls = probe.timeouts = 0u;
    probe.nested_returned = 0;
    prior_bop = BIOS[0xf0];
    BIOS[0xf0] = nested_bios;
    softpc_ccpu_lifecycle_observe(observe_timeout, &probe);
    assert(softpc_machine_run(probe.machine) == SOFTPC_MACHINE_OK);
    softpc_ccpu_lifecycle_observe(NULL, NULL);
    BIOS[0xf0] = prior_bop;
    assert(probe.timeouts == 1u && !probe.nested_returned);
    assert(softpc_ccpu_lifecycle_depth() == 0);
    assert(softpc_snapshot_finish(&probe.snapshot) == LIB_STATUS_OK);
}

static void verify_translation(void)
{
    const unsigned char directory[] = {0x03, 0x20, 0, 0};
    const unsigned char old_page[] = {0x03, 0x30, 0, 0};
    const unsigned char new_page[] = {0x03, 0x40, 0, 0};
    assert(softpc_machine_reset(probe.machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_write_physical(probe.machine, 0x1004u, directory,
        sizeof(directory)) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_write_physical(probe.machine, 0x2000u, old_page,
        sizeof(old_page)) == SOFTPC_MACHINE_OK);
    c_setCR3(0x1000u);
    /* The original translation entry point is intentionally exercised without
       running instructions: page-table writes do not invalidate its TLB. */
    assert(lin2phy(0x400123u, 0) == 0x3123u);
    assert(softpc_machine_write_physical(probe.machine, 0x2000u, new_page,
        sizeof(new_page)) == SOFTPC_MACHINE_OK);
    assert(lin2phy(0x400123u, 0) == 0x3123u);
    flush_tlb();
    assert(lin2phy(0x400123u, 0) == 0x4123u);
    /* A load that merely flushed TLB would therefore not restore this state. */
    flush_tlb();
}

static long event_order[8];

static void verify_stack_address_width(void)
{
    /* Ordinary stack-pointer updates use SS.B. This helper test does not
       establish the separate contract for loading a new pointer from TSS. */
    c_setSS_BASE_LIMIT_AR(0u, 0xffffffffu, 0x4093u);
    c_setESP(0x80010df0u);
    set_current_SP(0x80010e00u);
    assert(c_getESP() == 0x80010e00u);
}

static void verify_cpu_side_state(void)
{
    assert(softpc_machine_reset(probe.machine) == SOFTPC_MACHINE_OK);
    CCPU_DR[0] = 0x1234u;
    CCPU_DR[7] = 1u; /* Local instruction breakpoint 0. */
    setup_breakpoints();
    assert(nr_inst_break == 1u && nr_data_break == 0u);
    CCPU_DR[6] = 0u;
    check_for_inst_exception(0x1234u);
    assert(CCPU_DR[6] == 1u && nr_inst_break == 1u);
    assert(debug_exception_pending);
    assert(softpc_machine_reset(probe.machine) == SOFTPC_MACHINE_OK);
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

static void verify_pic_initialization_archive(void)
{
    unsigned adapter, step, i;
    softpc_device_pic_state saved, actual;

    assert(softpc_machine_reset(probe.machine) == SOFTPC_MACHINE_OK);
    for (adapter = 0; adapter < 2; ++adapter) {
        const unsigned port = adapter ? 0xa0u : 0x20u;
        const unsigned char icw[] = {0x11u, adapter ? 0x70u : 0x38u,
            adapter ? 2u : 4u, 1u};
        for (step = 1; step <= 4; ++step) {
            softpc_device_archive *archive = NULL;
            softpc_device_archive *decoded = NULL;
            checkpoint_byte_stream stream = {0};
            ica0_post(); ica1_post();
            for (i = 0; i < step; ++i) ica_outb(port + (i != 0), icw[i]);
            assert(softpc_device_archive_capture(&archive));
            assert(softpc_device_archive_write(archive, checkpoint_write_bytes,
                &stream) == LIB_STATUS_OK);
            for (i = step; i < 4; ++i) ica_outb(port + 1u, icw[i]);
            softpc_device_snapshot_capture_pic(&saved);
            assert(saved.adapter[adapter].base == icw[1]);
            assert(saved.adapter[adapter].imr == 0u && saved.adapter[adapter].mode == 0x11u);
            ica0_post(); ica1_post();
            assert(softpc_device_archive_read(&decoded, checkpoint_read_bytes,
                &stream) == LIB_STATUS_OK);
            assert(stream.offset == stream.byte_count);
            assert(softpc_device_archive_restore(decoded));
            softpc_device_snapshot_capture_pic(&actual);
            assert(actual.adapter[adapter].sequence == (step == 4 ? 0 : (int)step + 1));
            for (i = step; i < 4; ++i) ica_outb(port + 1u, icw[i]);
            softpc_device_snapshot_capture_pic(&actual);
            assert(actual.adapter[adapter].base == saved.adapter[adapter].base);
            assert(actual.adapter[adapter].imr == saved.adapter[adapter].imr);
            assert(actual.adapter[adapter].mode == saved.adapter[adapter].mode);
            assert(actual.adapter[adapter].sequence == 0);
            softpc_device_archive_dispose(decoded);
            softpc_device_archive_dispose(archive);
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
    assert(softpc_machine_reset(probe.machine) == SOFTPC_MACHINE_OK);
}

static void verify_sas_archive(softpc_machine *machine)
{
    softpc_ccpu_archive archive = {0};
    assert(softpc_machine_reset(machine) == SOFTPC_MACHINE_OK);
    for (unsigned wrap = 0; wrap < 2; ++wrap) {
        sas_connect_memory(0x40000, 0x40fff, SAS_RAM);
        sas_store(0x40000, 0x42 + wrap);
        sas_connect_memory(0x40000, 0x40fff, SAS_ROM);
        if (wrap) sas_enable_20_bit_wrapping();
        else sas_disable_20_bit_wrapping();
        assert(softpc_ccpu_archive_capture(&archive));
        sas_connect_memory(0x40000, 0x40fff, SAS_RAM);
        sas_store(0x40000, 0);
        if (wrap) sas_disable_20_bit_wrapping();
        else sas_enable_20_bit_wrapping();
        assert(softpc_ccpu_archive_restore(&archive));
        assert(sas_hw_at(0x40000) == 0x42 + wrap);
        assert(sas_memory_type(0x40000) == SAS_ROM);
        assert(!!sas_twenty_bit_wrapping_enabled() == wrap);
    }
    softpc_ccpu_archive_dispose(&archive);
}

static void verify_snapshot_archive(void)
{
    const unsigned char directory[] = {0x03, 0x20, 0, 0};
    const unsigned char old_page[] = {0x03, 0x30, 0, 0};
    const unsigned char new_page[] = {0x03, 0x40, 0, 0};
    const unsigned char marker[] = {0x5a, 0xa5};
    const unsigned char altered[] = {0, 0};
    softpc_snapshot_image image = {0};
    softpc_snapshot_image decoded_image = {0};
    softpc_ccpu_archive decoded = {0};
    softpc_device_archive *decoded_devices = NULL;
    softpc_ccpu_entry entry = {1, 0u};
    checkpoint_byte_stream stream = {0};
    checkpoint_byte_stream device_stream = {0};
    checkpoint_byte_stream device_round_trip = {0};
    checkpoint_byte_stream image_stream = {0};
    unsigned char readback[2];
    half_word cmos_value;
    softpc_device_inport_mouse_state mouse_before, mouse_after;
    softpc_device_pic_state mouse_pic, saved_mouse_pic;
    FPSTACKENTRY fpu_stack[8] = {0};
    unsigned index;

    assert(softpc_machine_reset(probe.machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_write_physical(probe.machine, 0x1004u, directory,
        sizeof(directory)) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_write_physical(probe.machine, 0x2000u, old_page,
        sizeof(old_page)) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_write_physical(probe.machine, 0x5000u, marker,
        sizeof(marker)) == SOFTPC_MACHINE_OK);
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
    assert(softpc_machine_set_floppy(probe.machine, NULL, LIB_STORAGE_MEDIUM_OVERLAY) == SOFTPC_MACHINE_OK);
    assert(softpc_device_snapshot_restore_floppy_host(
        &(softpc_device_floppy_host_state){.drive_type = {3u, 0u}}));
    assert(softpc_snapshot_image_capture(&image, &entry) == LIB_STATUS_OK);
    assert(softpc_ccpu_archive_write_core(&image.ccpu,
        checkpoint_write_bytes, &stream) == LIB_STATUS_OK);
    assert(stream.byte_count != 0u);
    for (index = 0; index <= 4; index += 4) {
        stream.offset = 0u; stream.bytes[index] ^= 1u;
        assert(softpc_ccpu_archive_read_core(&decoded, image.ccpu.sas.memory_bytes,
            checkpoint_read_bytes, &stream) == LIB_STATUS_INVALID_ARGUMENT);
        assert(decoded.memory == NULL && decoded.page_types == NULL &&
            decoded.tlb_page_index == NULL);
        stream.bytes[index] ^= 1u;
    }
    stream.offset = 0u;
    assert(softpc_ccpu_archive_read_core(&decoded, image.ccpu.sas.memory_bytes,
        checkpoint_read_bytes,
        &stream) == LIB_STATUS_OK);
    assert(stream.offset == stream.byte_count);
    /* A complete core alone cannot be installed as a machine image. */
    decoded_image.ccpu = decoded;
    assert(softpc_snapshot_image_restore(&decoded_image) == LIB_STATUS_INVALID_ARGUMENT);
    decoded_image.ccpu = (softpc_ccpu_archive){0};
    assert(decoded.registers.eax == image.ccpu.registers.eax);
    assert(decoded.execution.interrupt_map == image.ccpu.execution.interrupt_map);
    assert(decoded.execution.debug_exception_pending == 1u);
    assert(decoded.execution.debug_registers[7] ==
        image.ccpu.execution.debug_registers[7]);
    assert(lib_memory_compare(decoded.tlb.entries, image.ccpu.tlb.entries,
        sizeof(decoded.tlb.entries)) == 0);
    assert(decoded.fpu.control == image.ccpu.fpu.control);
    assert(decoded.sas.memory_bytes == image.ccpu.sas.memory_bytes);
    assert(lib_memory_compare(decoded.memory, image.ccpu.memory,
        image.ccpu.sas.memory_bytes) == 0);
    assert(lib_memory_compare(decoded.page_types, image.ccpu.page_types,
        image.ccpu.sas.page_type_bytes) == 0);
    assert(lib_memory_compare(decoded.tlb_page_index, image.ccpu.tlb_page_index,
        SOFTPC_CCPU_FAST_TLB_PAGE_COUNT) == 0);
    assert(lib_memory_compare(decoded.tlb.next_set, image.ccpu.tlb.next_set,
        sizeof(decoded.tlb.next_set)) == 0);
    /* The final cursor is checked before the decoded image can be applied. */
    {
        lib_u32 *last = &image.ccpu.tlb.next_set[SOFTPC_CCPU_TLB_ENTRY_COUNT - 1];
        lib_u32 saved = *last;
        *last = SOFTPC_CCPU_TLB_SET_COUNT;
        stream.byte_count = stream.offset = 0;
        assert(softpc_ccpu_archive_write_core(&image.ccpu,
            checkpoint_write_bytes, &stream) == LIB_STATUS_OK);
        *last = saved;
        assert(softpc_ccpu_archive_read_core(&decoded, image.ccpu.sas.memory_bytes,
            checkpoint_read_bytes, &stream) == LIB_STATUS_INVALID_ARGUMENT);
        assert(!softpc_ccpu_archive_restore(&decoded));
    }
    softpc_ccpu_archive_dispose(&decoded);
    lib_release(stream.bytes);

    assert(softpc_device_archive_write(image.devices,
        checkpoint_write_bytes, &device_stream) == LIB_STATUS_OK);
    assert(device_stream.byte_count != 0u);
    /* The eight canonical identity bytes are mandatory; a truncated stream
       must fail cleanly. */
    device_stream.byte_count -= 8u;
    assert(softpc_device_archive_read(&decoded_devices,
        checkpoint_read_bytes, &device_stream) != LIB_STATUS_OK);
    assert(decoded_devices == NULL);
    device_stream.byte_count += 8u;
    device_stream.offset = 0u;
    assert(softpc_device_archive_read(&decoded_devices,
        checkpoint_read_bytes, &device_stream) == LIB_STATUS_OK);
    assert(device_stream.offset == device_stream.byte_count);
    assert(softpc_device_archive_write(decoded_devices,
        checkpoint_write_bytes, &device_round_trip) == LIB_STATUS_OK);
    assert(device_round_trip.byte_count == device_stream.byte_count);
    assert(lib_memory_compare(device_round_trip.bytes, device_stream.bytes,
        device_stream.byte_count) == 0);
    outb(MOUSE_PORT_0, 0x87u);
    assert(softpc_device_archive_restore(decoded_devices));
    softpc_device_snapshot_capture_inport_mouse(&mouse_after);
    assert(mouse_after.startup_interrupt_bursts == mouse_before.startup_interrupt_bursts);
    assert(mouse_after.mode == 0x11u);
    softpc_device_snapshot_capture_pic(&mouse_pic);
    assert(mouse_pic.adapter[1].count[1] == saved_mouse_pic.adapter[1].count[1]);
    outb(MOUSE_PORT_0, 0x87u);
    softpc_device_archive_dispose(decoded_devices);
    lib_release(device_round_trip.bytes);
    lib_release(device_stream.bytes);

    assert(softpc_snapshot_image_write(&image, checkpoint_write_bytes,
        &image_stream) == LIB_STATUS_OK);
    assert(image_stream.byte_count != 0u);
    assert(image_stream.bytes[3] == 'W');
    image_stream.bytes[3] = 'V';
    assert(softpc_snapshot_image_read(&decoded_image,
        checkpoint_read_bytes,
        &image_stream) == LIB_STATUS_INVALID_ARGUMENT);
    assert(image_stream.offset == 4u);
    image_stream.bytes[3] = 'W';
    image_stream.offset = 0u;
    image_stream.bytes[5] ^= 0x10u; /* Header and SAS sizes must agree. */
    assert(softpc_snapshot_image_read(&decoded_image, checkpoint_read_bytes,
        &image_stream) == LIB_STATUS_INVALID_ARGUMENT);
    image_stream.bytes[5] ^= 0x10u;
    image_stream.offset = 0u;
    assert(softpc_snapshot_image_read(&decoded_image,
        checkpoint_read_bytes,
        &image_stream) == LIB_STATUS_OK);
    assert(image_stream.offset == image_stream.byte_count);
    assert(decoded_image.ccpu.memory && decoded_image.devices && decoded_image.media);
    assert(decoded_image.ccpu.execution.debug_exception_pending == 1u);
    assert(decoded_image.entry.halted == image.entry.halted);
    assert(decoded_image.entry.trap == image.entry.trap);
    assert(lib_memory_compare(decoded_image.ccpu.memory, image.ccpu.memory,
        image.ccpu.sas.memory_bytes) == 0);
    softpc_snapshot_image_dispose(&decoded_image);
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
    assert(softpc_machine_write_physical(probe.machine, 0x5000u, altered,
        sizeof(altered)) == SOFTPC_MACHINE_OK);
    flush_tlb();
    assert(softpc_media_archive_prepare(image.media) == LIB_STATUS_OK);
    assert(softpc_media_archive_restore(image.media) == LIB_STATUS_OK);
    assert(softpc_device_snapshot_restore_floppy_host(
        &(softpc_device_floppy_host_state){.drive_type = {4u, 0u}}));
    assert(softpc_snapshot_image_restore(&image) == LIB_STATUS_OK);
    assert(debug_exception_pending);
    {
        softpc_device_floppy_host_state floppy;
        softpc_device_snapshot_capture_floppy_host(&floppy);
        assert(floppy.drive_type[0] == 3u && floppy.drive_type[1] == 0u);
        assert(!softpc_device_snapshot_restore_floppy_host(
            &(softpc_device_floppy_host_state){.drive_type = {6u, 0u}}));
        assert(!softpc_device_snapshot_restore_floppy_host(
            &(softpc_device_floppy_host_state){.drive_type = {4u, 4u}}));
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
    assert(softpc_machine_read_physical(probe.machine, 0x5000u, readback,
        sizeof(readback)) == SOFTPC_MACHINE_OK);
    assert(readback[0] == marker[0] && readback[1] == marker[1]);
    /* The restored TLB must remain live even after the restored page table is
       changed; rebuilding or flushing it would instead produce 0x4123. */
    assert(softpc_machine_write_physical(probe.machine, 0x2000u, new_page,
        sizeof(new_page)) == SOFTPC_MACHINE_OK);
    assert(lin2phy(0x400123u, 0) == 0x3123u);
    softpc_snapshot_image_dispose(&image);
}

static void verify_pit_archive(void)
{
    softpc_device_pit_state saved, restored;

    assert(softpc_machine_reset(probe.machine) == SOFTPC_MACHINE_OK);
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

static void verify_controller_archives(void)
{
    softpc_device_dma_state dma_saved, dma_restored;
    softpc_device_pic_state pic_saved, pic_restored;
    softpc_device_fdc_state fdc_saved, fdc_restored;
    softpc_device_hdd_state hdd_saved, hdd_restored;
    softpc_device_ppi_state ppi_saved, ppi_restored;
    softpc_device_inport_mouse_state mouse_saved, mouse_restored;
    softpc_device_keyboard_state keyboard_saved, keyboard_restored;
    static softpc_device_video_memory_state video_memory_saved,
        video_memory_restored;
    softpc_device_video_controller_state video_controller_saved = {0},
        video_controller_restored = {0};
    softpc_device_serial_controller_state serial_saved, serial_restored;
    softpc_device_serial_host_state serial_host_saved, serial_host_restored;
    softpc_device_parallel_controller_state parallel_saved = {0}, parallel_restored = {0};
    softpc_device_parallel_host_state parallel_host_saved, parallel_host_restored;
    softpc_device_archive *keyboard_archive, *parallel_archive;
    half_word value;
    int command;

    assert(softpc_machine_reset(probe.machine) == SOFTPC_MACHINE_OK);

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
    softpc_device_snapshot_capture_dma(&dma_saved);
    outb(DMA_CLEAR_FLIP_FLOP, 0u);
    outb(DMA_CH2_ADDRESS, 0u);
    outb(DMA_CH2_ADDRESS, 0u);
    outb(DMA_FLA_PAGE_REG, 0u);
    dma_restored = dma_saved;
    dma_restored.first_last[1] = 2u;
    assert(!softpc_device_snapshot_restore_dma(&dma_restored));
    softpc_device_snapshot_capture_dma(&dma_restored);
    assert(dma_restored.base_address[0][2][0] == 0u);
    assert(softpc_device_snapshot_restore_dma(&dma_saved));
    softpc_device_snapshot_capture_dma(&dma_restored);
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
    assert(softpc_device_snapshot_capture_serial_host(&serial_host_saved));
    {
        half_word received;
        extern void com_recv_char(int adapter);
        inb(0x3f8u, &received); /* Finish the original first-read flush. */
        serial_host_saved.port[0].rx[0] = 0x51u;
        serial_host_saved.port[0].rx[1] = 0x52u;
        serial_host_saved.port[0].rx_count = 2u;
        assert(softpc_device_snapshot_restore_serial_host(&serial_host_saved));
        com_recv_char(0);
        inb(0x3f8u, &received); /* Data-ready -> follow-up input query. */
        assert(received == 0x51u);
        {
            softpc_device_archive *pending = NULL;
            assert(softpc_device_archive_capture(&pending));
            softpc_device_archive_dispose(pending);
        }
        softpc_device_snapshot_capture_serial_controller(&serial_saved);
        assert(softpc_device_snapshot_capture_serial_host(&serial_host_saved));
    }
    outb(0x3f8u, 0u);
    outb(0x3fbu, 0u);
    assert(softpc_device_snapshot_restore_serial_controller(&serial_saved));
    assert(softpc_device_snapshot_restore_serial_host(&serial_host_saved));
    softpc_device_snapshot_capture_serial_controller(&serial_restored);
    assert(softpc_device_snapshot_capture_serial_host(&serial_host_restored));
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
    assert(softpc_device_snapshot_capture_parallel_host(&parallel_host_saved));
    outb(0x378u, 0u);
    outb(0x37au, 0u);
    softpc_device_snapshot_restore_parallel_controller(&parallel_saved);
    assert(softpc_device_snapshot_restore_parallel_host(&parallel_host_saved));
    softpc_device_snapshot_capture_parallel_controller(&parallel_restored);
    assert(softpc_device_snapshot_capture_parallel_host(&parallel_host_restored));
    assert(lib_memory_compare(&parallel_restored, &parallel_saved,
        sizeof(parallel_saved)) == 0);
    assert(lib_memory_compare(&parallel_host_restored, &parallel_host_saved,
        sizeof(parallel_host_saved)) == 0);

    assert(softpc_host_com_set_output_path(0, "snapshot-external-com.log"));
    assert(softpc_device_snapshot_capture_serial_host(&serial_host_saved));
    assert(softpc_host_com_set_output_path(0, NULL));
    assert(softpc_host_lpt_set_output_path(0, "snapshot-external-lpt.log"));
    assert(softpc_device_snapshot_capture_parallel_host(&parallel_host_saved));
    assert(softpc_host_lpt_set_output_path(0, NULL));

    /* The delayed printer ACK is scheduler state, not a host artifact.  A
       full archive must accept its semantic callback ID and restore it. */
    q_event_init();
    outb(0x378u, 0x33u);
    outb(0x37au, 0xecu);
    outb(0x37au, 0xedu);
    parallel_archive = NULL;
    assert(softpc_device_archive_capture(&parallel_archive));
    outb(0x378u, 0u);
    q_event_init();
    assert(softpc_device_archive_restore(parallel_archive));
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
    assert(softpc_device_archive_restore(parallel_archive));
    inb(0x379u, &value);
    assert((value & 0x40u) != 0u);
    inb(0x379u, &value);
    assert((value & 0x40u) == 0u);
    q_event_snapshot_measure(&queue);
    assert(queue.quick_entries == 0u);
    softpc_device_archive_dispose(parallel_archive);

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
    EGA_planes[SOFTPC_DEVICE_VIDEO_PLANE_BYTES - 1u] = 0x34u;
    DAC[7].red = 0x11u;
    DAC[7].green = 0x22u;
    DAC[7].blue = 0x33u;
    assert(softpc_device_snapshot_capture_video_memory(&video_memory_saved));
    EGA_planes[0] = 0u;
    EGA_planes[SOFTPC_DEVICE_VIDEO_PLANE_BYTES - 1u] = 0u;
    DAC[7].red = DAC[7].green = DAC[7].blue = 0u;
    assert(softpc_device_snapshot_restore_video_memory(&video_memory_saved));
    assert(softpc_device_snapshot_capture_video_memory(&video_memory_restored));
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
    assert(softpc_device_archive_capture(&keyboard_archive));
    q_event_init();
    assert(softpc_device_archive_restore(keyboard_archive));
    softpc_device_snapshot_capture_keyboard(&keyboard_restored);
    assert(keyboard_restored.refill_event_handle != 0);
    c_cpu_q_ev_set_count(0u);
    dispatch_q_event();
    softpc_device_snapshot_capture_keyboard(&keyboard_restored);
    assert(keyboard_restored.refill_event_handle == 0);
    softpc_device_archive_dispose(keyboard_archive);
}

static void record_event(long param)
{
    assert(event_count < sizeof(event_order) / sizeof(event_order[0]));
    event_order[event_count++] = param;
}

static void verify_event_queue(void)
{
    q_ev_handle quick_cancel, tick_cancel;
    assert(softpc_machine_reset(probe.machine) == SOFTPC_MACHINE_OK);
    assert(softpc_platform_set_clock_running(0));
    /* Own these queues for the test; no device callbacks or wall-time sleeps. */
    q_event_init();
    tic_event_init();
    assert(!DisableQuickTickRecal);
    assert(calc_q_inst_for_time(100u) == 10u);
    assert(calc_q_time_for_inst(3u) == 30u);
    assert(add_q_event_i(record_event, 100u, 11) == 1);
    assert(add_q_event_i(record_event, 100u, 12) == 2);
    quick_cancel = add_q_event_i(record_event, 200u, 13);
    assert(quick_cancel == 3 && c_cpu_q_ev_get_count() == 10u);
    /* The live counter may be below the head's original delay. Inserting
       another event must preserve this progress and the equal-deadline order. */
    c_cpu_q_ev_set_count(3u);
    assert(add_q_event_i(record_event, 50u, 14) == 4);
    assert(c_cpu_q_ev_get_count() == 3u && event_count == 0u);
    c_cpu_q_ev_set_count(0u);
    dispatch_q_event();
    assert(event_count == 2u && event_order[0] == 11 && event_order[1] == 12);
    assert(c_cpu_q_ev_get_count() == 2u);
    delete_q_event(quick_cancel);
    c_cpu_q_ev_set_count(0u);
    dispatch_q_event();
    assert(event_count == 3u && event_order[2] == 14);
    dispatch_q_event();
    assert(event_count == 3u);

    assert(add_tic_event(record_event, 3u, 21) == 1);
    assert(add_tic_event(record_event, 3u, 22) == 2);
    tick_cancel = add_tic_event(record_event, 6u, 23);
    dispatch_tic_event();
    dispatch_tic_event();
    assert(event_count == 3u);
    dispatch_tic_event();
    assert(event_count == 5u && event_order[3] == 21 && event_order[4] == 22);
    delete_tic_event(tick_cancel);
    dispatch_tic_event();
    assert(event_count == 5u);
    /* Replaying the add API during load would execute this immediately. */
    assert(add_q_event_i(record_event, 0u, 31) == 0);
    assert(add_tic_event(record_event, 0u, 32) == 0);
    assert(event_count == 7u && event_order[5] == 31 && event_order[6] == 32);
    q_event_init();
    tic_event_init();
    assert(softpc_platform_set_clock_running(1));
}

static int snapshot_encode_event(Q_CALLBACK_FN callback,
    unsigned long *callback_id)
{
    if (callback != record_event || callback_id == NULL) return 0;
    *callback_id = 1u;
    return 1;
}

static Q_CALLBACK_FN snapshot_decode_event(unsigned long callback_id)
{
    return callback_id == 1u ? record_event : NULL;
}

static void verify_event_queue_archive(void)
{
    Q_EVENT_SNAPSHOT_STATE state;
    Q_EVENT_SNAPSHOT_ENTRY quick[4], tick[4];
    unsigned long saved_callback;

    assert(softpc_machine_reset(probe.machine) == SOFTPC_MACHINE_OK);
    assert(softpc_platform_set_clock_running(0));
    q_event_init();
    tic_event_init();
    event_count = 0u;
    assert(add_q_event_i(record_event, 100u, 41) == 1);
    assert(add_q_event_i(record_event, 100u, 42) == 2);
    assert(add_tic_event(record_event, 3u, 51) == 1);
    assert(add_tic_event(record_event, 5u, 52) == 2);
    c_cpu_q_ev_set_count(4u);
    lib_memory_set(&state, 0xff, sizeof(state));
    q_event_snapshot_capture(&state, quick, tick,
        snapshot_encode_event);
    assert(state.quick_entries == 2u && state.tick_entries == 2u);
    assert(state.quick_hash_head[0] == 0 && state.tick_hash_head[0] == 0);
    assert(state.quick_delay_us == 40u && state.tick_count == 3u);
    assert(event_count == 0u);
    /* Rebuild must be all-or-nothing: a bad late tick callback must not
       discard the still-live quick queue while it validates the archive. */
    saved_callback = tick[1].callback_id;
    tick[1].callback_id = 99u;
    assert(!q_event_snapshot_restore(&state, quick, 4u, tick, 4u,
        snapshot_decode_event));
    tick[1].callback_id = saved_callback;
    assert(event_count == 0u && c_cpu_q_ev_get_count() == 4u);
    q_event_init();
    tic_event_init();
    assert(q_event_snapshot_restore(&state, quick, 4u, tick, 4u,
        snapshot_decode_event));
    /* Restore links records only: it must never run an event callback. */
    assert(event_count == 0u && c_cpu_q_ev_get_count() == 4u);
    c_cpu_q_ev_set_count(0u);
    dispatch_q_event();
    assert(event_count == 2u && event_order[0] == 41 && event_order[1] == 42);
    dispatch_tic_event(); dispatch_tic_event(); dispatch_tic_event();
    assert(event_count == 3u && event_order[2] == 51);
    dispatch_tic_event();
    assert(event_count == 3u);
    dispatch_tic_event();
    assert(event_count == 4u && event_order[3] == 52);
    q_event_init();
    tic_event_init();
    assert(softpc_platform_set_clock_running(1));
}

static unsigned encode_branch(unsigned char *code, unsigned cs32, unsigned op32,
    unsigned addr32, unsigned kind, unsigned long displacement)
{
    unsigned length = 0, i;
    if (op32 != cs32) code[length++] = 0x66;
    if (addr32 != cs32) code[length++] = 0x67;
    if (kind == 1) {
        code[length++] = 0x0f; code[length++] = 0x85;
        for (i = 0; i < (op32 ? 4u : 2u); ++i)
            code[length++] = (unsigned char)(displacement >> (8u * i));
    } else {
        static const unsigned char opcode[] = {0x75, 0, 0xe3, 0xe2, 0xe1, 0xe0};
        code[length++] = opcode[kind];
        code[length++] = (unsigned char)displacement;
    }
    return length;
}

static void verify_branch_ip_width(void)
{
    /* Independent target/fall-through oracles, including the Win95 trigger:
       a 32-bit CS, 66 JECXZ and nonzero ECX must retain the high EIP bits. */
    static const unsigned long starts[][4] = {
        {0x2340, 0xfffc, 0xfffe, 0x12340},
        {0x2340, 0xfffc, 0x12340, 0x12340}
    };
    unsigned cs32, op32, addr32, kind, taken, location, backwards;
    for (cs32 = 0; cs32 < 2; ++cs32)
    for (op32 = 0; op32 < 2; ++op32)
    for (addr32 = 0; addr32 < 2; ++addr32)
    for (kind = 0; kind < 6; ++kind)
    for (taken = 0; taken < 2; ++taken)
    for (location = 0; location < 4; ++location)
    for (backwards = 0; backwards < 2; ++backwards) {
        unsigned char code[8] = {0};
        unsigned length;
        unsigned long start = starts[cs32][location];
        unsigned long displacement = backwards ? (unsigned long)-7 : 7u;
        unsigned long count, expected, flags = 2u;
        length = encode_branch(code, cs32, op32, addr32, kind, displacement);
        if (kind < 2) flags |= taken ? 0u : 0x40u;
        if (kind == 4) flags |= 0x40u;
        count = kind == 2 ? (taken ? 0u : 7u) : (taken ? 2u : 1u);
        if (!addr32) count |= 0x12340000u;
        expected = start + length;
        if (taken) {
            expected += displacement;
            if (!op32) expected &= 0xffffu;
        } else if (!cs32 && start < 0x10000u) expected &= 0xffffu;
        assert(softpc_machine_reset(probe.machine) == SOFTPC_MACHINE_OK);
        assert(softpc_machine_write_physical(probe.machine,
            start, code, length) == SOFTPC_MACHINE_OK);
        c_setCS_SELECTOR(8);
        c_setCS_BASE_LIMIT_AR(0, 0xffffffffu, cs32 ? 0x409b : 0x009b);
        c_setCPL(0); c_setCR0(1);
        c_setEIP(start); c_setECX(count); c_setEFLAGS(flags);
        assert(softpc_test_execute(probe.machine, X86_DEBUG_EXECUTION_TRACE, 1u) == SOFTPC_MACHINE_OK);
        if (c_getEIP() != expected)
            fprintf(stderr, "branch CS%u OP%u ADDR%u kind%u taken%u start%lx back%u: %lx != %lx\n",
                cs32, op32, addr32, kind, taken, start, backwards, c_getEIP(), expected);
        assert(c_getEIP() == expected);
        if (kind >= 3) assert(c_getECX() == (addr32 ? count - 1u :
            (count & 0xffff0000u) | ((count - 1u) & 0xffffu)));
    }
}

static void verify_return_stack_width(void)
{
    /* Real CCPU execution: ring 0 -> ring 3, with independent operand/SS sizes.
       The existing stack is 16-bit, so its high ESP bits are distinguishable. */
    unsigned kind, wide, big;
    for (kind = 0; kind < 3; ++kind)
    for (wide = 0; wide < 2; ++wide) for (big = 0; big < 2; ++big) {
        unsigned char gdt[24] = {0};
        unsigned char stack[24] = {0};
        /* IRET, RETF, RETF 4: exercise the original decoder and stack frame. */
        static const unsigned char opcode[] = {0xcf, 0xcb, 0xca};
        const unsigned char code[] = {0x66, opcode[kind], 4, 0};
        const unsigned long values[] = {0x600, 0x0b,
            kind ? 0x12345678 : 2, kind ? 0x13 : 0x12345678, 0x13};
        unsigned i, j, width = wide ? 4 : 2;
        unsigned adjustment = kind == 2 ? 4u : 0u;
        assert(softpc_machine_reset(probe.machine) == SOFTPC_MACHINE_OK);
        gdt[8] = gdt[9] = 0xff;
        gdt[13] = 0xfb; /* Present ring-3 code. */
        gdt[16] = gdt[17] = 0xff;
        gdt[21] = 0xf3; /* Present ring-3 writable data. */
        gdt[22] = big ? 0x40 : 0;
        for (i = 0; i < (kind ? 4u : 5u); ++i) for (j = 0; j < width; ++j)
            stack[i * width + j + (i >= 2 ? adjustment : 0)] =
                (unsigned char)(values[i] >> (8 * j));
        assert(softpc_machine_write_physical(probe.machine, 0x700, gdt, sizeof(gdt)) == SOFTPC_MACHINE_OK);
        assert(softpc_machine_write_physical(probe.machine, 0x900, stack, sizeof(stack)) == SOFTPC_MACHINE_OK);
        assert(softpc_machine_write_physical(probe.machine, 0x500, code + !wide, (wide ? 2 : 1) + (kind == 2 ? 2 : 0)) == SOFTPC_MACHINE_OK);
        c_setGDT_BASE_LIMIT(0x700, sizeof(gdt) - 1);
        c_setCS_SELECTOR(8);
        c_setCS_BASE_LIMIT_AR(0, 0xffff, 0x9b);
        c_setSS_SELECTOR(16);
        c_setSS_BASE_LIMIT_AR(0, 0xffff, 0x93);
        c_setEFLAGS(2);
        c_setESP(0xabcd0900);
        c_setEIP(0x500);
        c_setCPL(0);
        c_setCR0(1);
        assert(softpc_test_execute(probe.machine, X86_DEBUG_EXECUTION_TRACE, 1u) == SOFTPC_MACHINE_OK);
        assert(c_getCPL() == 3 && c_getEIP() == 0x600u);
        assert(c_getCS() == 0x0bu && c_getSS() == 0x13u);
        /* A 32-bit return restores ESP even when the returned SS has B=0. */
        if (wide) assert(c_getESP() == 0x12345678u + adjustment);
        else assert((c_getESP() & 0xffffu) == 0x5678u + adjustment);
    }
}

int main(void)
{
    const char *path = "softpc-checkpoint-smoke.img";
    unsigned char sector[512] = {0};
    /* cli; BOP f0; hlt; inc ax. The last instruction must not execute. */
    const unsigned char outer[] = {0xfa, 0xc4, 0xc4, 0xf0, 0xf4, 0x40};
    const unsigned char inner[] = {0x90, 0xc4, 0xc4, 0xfe};
    softpc_machine_options options = {0};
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
    assert(softpc_machine_create(&options, &probe.machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_reset(probe.machine) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_write_physical(probe.machine, 0x500u, outer,
        sizeof(outer)) == SOFTPC_MACHINE_OK);
    assert(softpc_machine_write_physical(probe.machine, 0x600u, inner,
        sizeof(inner)) == SOFTPC_MACHINE_OK);
    assert(c_setCS(0u) == 0);
    c_setEIP(0x500u);
    c_setEAX(0x1234u);
    prior_bop = BIOS[0xf0];
    BIOS[0xf0] = nested_bios;
    softpc_ccpu_lifecycle_observe(observe, &probe);
    assert(softpc_machine_run(probe.machine) == SOFTPC_MACHINE_OK);
    softpc_ccpu_lifecycle_observe(NULL, NULL);
    BIOS[0xf0] = prior_bop;
    assert(probe.halted == 1u && probe.nested_returned && probe.captures == 1u);
    assert(c_getEAX() == 0x1234u && c_getEIP() == 0x505u);
    verify_reentry();
    verify_timeout();
    verify_translation();
    verify_stack_address_width();
    verify_cpu_side_state();
    verify_pic_initialization_archive();
    verify_sas_archive(probe.machine);
    verify_snapshot_archive();
    verify_pit_archive();
    verify_controller_archives();
    verify_event_queue();
    verify_event_queue_archive();
    verify_branch_ip_width();
    verify_return_stack_width();
    softpc_machine_destroy(probe.machine);
    assert(softpc_test_remove_image(options.hard_disk_path));
    assert(softpc_test_remove_image(path));
    return 0;
}
