#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"
#include "compat/sb_pcm_interface.h"
#include "compat/sb_resources_interface.h"
#include "compat/sb_midi_interface.h"
#include "compat/platform_interface.h"
#include "compat/ccpu/abi_interface.h"
#include "compat/devices/archive_interface.h"
#include "compat/devices/snapshot_interface.h"
#include "machine/machine.h"
#include "../fixture_cleanup_interface.h"
#include "../fixture_floppy_interface.h"
#include "insignia.h"
#include "host_def.h"
#include "xt.h"
#include "ios.h"
#include "dma.h"
#include "sndblst.h"
#include "nt_sb.h"
#include "bios.h"
#include "cmos.h"
#include "sas.h"
#define HOOKED_IRETS
#include "ica.h"
#include "compat/eoi_interface.h"
#include "quick_ev.h"
#include "compat/devices/quick_snapshot_interface.h"

#undef const
#include <assert.h>
#include <stdio.h>

extern void disk_io(void);
extern void IN8(IU32 *value, IU32 port);
extern void reset(void);
extern int soft_reset;
extern void c_setAX(IU16 value);
extern void c_setCX(IU16 value);
extern void c_setDX(IU16 value);
extern void c_setCF(IBOOL value);
extern IU16 c_getAX(void);
extern IU16 c_getCX(void);
extern IU16 c_getDX(void);
extern ISM32 c_getCF(void);
extern ISM32 c_setSS(IU16 value);
extern ISM32 c_setDS(IU16 value);
extern void c_setSP(IU16 value);
extern void search_for_roms(void);
extern IU8 *c_GetPhyAdd(IU32 address);
extern void c_sas_PRS(IU32 address, IU8 *bytes, IU32 length);
extern void c_sas_PWS(IU32 address, IU8 *bytes, IU32 length);
extern IU16 phy_r16(IU32 address);
extern IU32 phy_r32(IU32 address);
extern ISM32 c_setES(IU16 value);
extern void c_setSI(IU16 value);
extern ISM32 c_getZF(void);
extern ISM32 c_getIF(void);

static int app_softpc_machine_test_eoi_calls, app_softpc_machine_test_eoi_irq, app_softpc_machine_test_eoi_count;
static void app_softpc_machine_test_record_eoi(int irq, int count)
{ ++app_softpc_machine_test_eoi_calls; app_softpc_machine_test_eoi_irq = irq; app_softpc_machine_test_eoi_count = count; }
static void app_softpc_machine_test_wrong_eoi(int irq, int count)
{ (void)irq; (void)count; assert(0); }

static void app_softpc_machine_test_verify_eoi(void)
{
    unsigned automatic, specific;
    assert(!RegisterEOIHook(-1, app_softpc_machine_test_record_eoi));
    assert(!RegisterEOIHook(16, app_softpc_machine_test_record_eoi));
    assert(!RegisterEOIHook(5, NULL));
    assert(!RemoveEOIHook(-1, app_softpc_machine_test_record_eoi));
    assert(!RemoveEOIHook(16, app_softpc_machine_test_record_eoi));
    assert(!RemoveEOIHook(5, NULL));
    assert(RegisterEOIHook(5, app_softpc_machine_test_record_eoi));
    assert(!RegisterEOIHook(5, app_softpc_machine_test_wrong_eoi));
    assert(!RemoveEOIHook(5, app_softpc_machine_test_wrong_eoi));
    host_EOI_hook(-1, 0);
    host_EOI_hook(16, 0);
    assert(app_softpc_machine_test_eoi_calls == 0);
    for (automatic = 0; automatic != 2; ++automatic) {
        for (specific = 0; specific != 2; ++specific) {
            int before = app_softpc_machine_test_eoi_calls;
            IU32 hook = 0;
            /* Program the real PIC through its ports, then acknowledge IRQ5. */
            ica_outb(0x20, 0x11);
            ica_outb(0x21, 0x08);
            ica_outb(0x21, 0x04);
            ica_outb(0x21, automatic ? 0x03 : 0x01);
            ica_outb(0x21, 0xdf);
            ica_hw_interrupt(ICA_MASTER, 5, 1);
            assert(ica_intack(&hook) == 0x0d);
            assert(app_softpc_machine_test_eoi_calls == before + (int)automatic);
            ica_outb(0x20, specific ? 0x65 : 0x20);
            assert(app_softpc_machine_test_eoi_calls == before + 1 && app_softpc_machine_test_eoi_irq == 5 && app_softpc_machine_test_eoi_count == 0);
            ica_outb(0x20, 0x65); /* A second EOI has no in-service owner. */
            assert(app_softpc_machine_test_eoi_calls == before + 1);
        }
    }
    ica_outb(0x21, 0xff);
    ica_hw_interrupt(ICA_MASTER, 5, 1);
    ica_clear_int(ICA_MASTER, 5);
    assert(app_softpc_machine_test_eoi_calls == 5 && app_softpc_machine_test_eoi_count == -1);
    assert(RemoveEOIHook(5, app_softpc_machine_test_record_eoi));
    assert(!RemoveEOIHook(5, app_softpc_machine_test_record_eoi));
    ica_hw_interrupt(ICA_MASTER, 5, 1);
    ica_clear_int(ICA_MASTER, 5);
    assert(app_softpc_machine_test_eoi_calls == 5); /* Teardown removes the only dispatch authority. */
}

static void app_softpc_machine_test_verify_unused_irq(void)
{
    unsigned scenario, failures = 0;
    assert(BIOS[0x73] == D11_int);
    for (scenario = 0; scenario < 4; ++scenario) {
        IU32 hook = 0;
        IU8 master, slave, mask;
        ica0_post(); ica1_post();
        ica_outb(0x21, 0xdb); ica_outb(0xa1, 0xf7);
        if (scenario != 0) {
            /* Slave IRQ11, master IRQ5, or spurious cascade IRQ2. */
            ica_hw_interrupt(scenario == 1 ? ICA_SLAVE : ICA_MASTER,
                scenario == 1 ? 3 : scenario == 2 ? 5 : 2, 1);
            (void)ica_intack(&hook);
        }
        BIOS[0x73]();
        ica_outb(0x20, 0x0b); ica_inb(0x20, &master);
        ica_outb(0xa0, 0x0b); ica_inb(0xa0, &slave);
        ica_inb(0xa1, &mask);
        if (master != 0 || slave != 0 || mask != (scenario == 1 ? 0xff : 0xf7)) {
            fprintf(stderr, "D11 scenario=%u master=%02x slave=%02x mask=%02x\n",
                scenario, master, slave, mask);
            ++failures;
        }
        ica_inb(0x21, &mask);
        assert(mask == (scenario == 2 ? 0xfb : 0xdb));
        assert(sas_hw_at(0x46b) == (scenario == 2 ? 0x20 : scenario == 1 ? 4 : 0xff));
    }
    assert(failures == 0);
}

static void app_softpc_machine_test_verify_delayed_irq(void)
{
    unsigned adapter;
    assert(!host_DelayHwInterrupt(-1, 1, 1000));
    assert(!host_DelayHwInterrupt(16, 1, 1000));
    assert(!host_DelayHwInterrupt(5, -1, 1000));
    for (adapter = 0; adapter != 2; ++adapter) {
        int irq = (int)(adapter * 8 + 5);
        io_addr port = adapter ? 0xa0 : 0x20;
        IU32 hook = 0;
        IU8 value;
        ica0_post();
        ica1_post();
        ica_outb(0x21, adapter ? 0xfb : 0xdf);
        ica_outb(0xa1, adapter ? 0xdf : 0xff);
        assert(host_DelayHwInterrupt(irq, 1, 1000));
        ica_outb(port, 0x0a); /* IRR records the request before delivery. */
        ica_inb(port, &value);
        assert(value & 0x20);
        assert(!(ica_scan_irr(adapter) & 0x80));
        assert(host_DelayHwInterrupt(irq, 1, 5000)); /* Accumulate, do not reschedule. */
        dispatch_q_event();
        assert(!(DelayIrqLine & (1ul << irq)));
        assert(ica_scan_irr(adapter) & 0x80);
        assert(ica_intack(&hook) == (adapter ? 0x75 : 0x0d));
        ica_outb(port, 0x65);
        if (adapter) ica_outb(0x20, 0x62);
        assert(ica_intack(&hook) == (adapter ? 0x75 : 0x0d));
        ica_outb(port, 0x65);
        if (adapter) ica_outb(0x20, 0x62);
        assert(!(ica_scan_irr(adapter) & 0x80));
        /* Cancellation removes the scheduled callback, not the PIC request. */
        assert(host_DelayHwInterrupt(irq, 1, 1000));
        assert(host_DelayHwInterrupt(irq, 0, 0xfffffffful));
        assert(!(DelayIrqLine & (1ul << irq)));
        ica_outb(port, 0x0a);
        ica_inb(port, &value);
        assert(value & 0x20);
        ica_clear_int(adapter, 5);
        dispatch_q_event();
        assert(!(ica_scan_irr(adapter) & 0x80));
        assert(host_DelayHwInterrupt(irq, 0, 0xfffffffful));
    }
}

/* PIC initialization discards old requests; the delayed-release callback must
   not recreate them. Fresh requests still work in normal and automatic EOI. */
static void app_softpc_machine_test_verify_pic_reinitialization(void)
{
    unsigned adapter, automatic, state, repeat;
    for (adapter = 0; adapter < 2; ++adapter)
    for (automatic = 0; automatic < 2; ++automatic)
    for (state = 0; state < 3; ++state) {
        io_addr port = adapter ? 0xa0 : 0x20;
        int irq = (int)(adapter * 8 + 5);
        IU32 hook = 0;
        IU8 value;
        ica0_post(); ica1_post();
        ica_outb(0x21, adapter ? 0xfb : 0xdf);
        ica_outb(0xa1, 0xdf);
        if (state == 1) assert(host_DelayHwInterrupt(irq, 1, 1000));
        if (state == 2) {
            ica_hw_interrupt(adapter, 5, 1);
            assert(ica_intack(&hook) == (adapter ? 0x75 : 0x0d));
            if (adapter) ica_outb(0x20, 0x62);
        }
        for (repeat = 0; repeat < 2; ++repeat) {
            ica_outb(port, 0x11);
            ica_outb(port + 1, adapter ? 0x70 : 0x08);
            ica_outb(port + 1, adapter ? 2 : 4);
            ica_outb(port + 1, automatic ? 3 : 1);
            ica_outb(port + 1, 0xdf);
            dispatch_q_event();
            ica_outb(port, 0x0a); ica_inb(port, &value); assert(value == 0);
            ica_outb(port, 0x0b); ica_inb(port, &value); assert(value == 0);
            assert(!(DelayIrqLine & (1ul << irq)));
        }
        ica_hw_interrupt(adapter, 5, 1);
        assert(ica_intack(&hook) == (adapter ? 0x75 : 0x0d));
        ica_outb(port, 0x65);
        if (adapter) ica_outb(0x20, 0x62);
        assert(!(ica_scan_irr(adapter) & 0x80));
    }
}

static void app_softpc_machine_test_verify_descriptor(app_softpc_machine *machine)
{
    static const struct {
        unsigned char bytes[8];
        sys_addr base, limit;
    } cases[] = {
        { { 0xff, 0xff, 0, 0, 0x10, 0x92, 0, 0 }, 0x100000, 0xffff },
        { { 0x45, 0x23, 0, 0, 0x10, 0x92, 1, 0 }, 0x100000, 0x12345 },
        { { 0xff, 0xff, 0, 0, 0, 0x92, 0x8f, 0 }, 0, 0xffffffff }
    };
    unsigned index, wrapping;
    for (index = 0; index != sizeof(cases) / sizeof(cases[0]); ++index) {
        DESCR entry;
        assert(app_softpc_machine_write_physical(machine, 0x600,
            cases[index].bytes, 8) == APP_SOFTPC_MACHINE_OK);
        read_descriptor(0x600, &entry);
        assert(entry.AR == (cases[index].bytes[5] | (cases[index].bytes[6] << 8)));
        assert(entry.base == cases[index].base);
        assert(entry.limit == cases[index].limit);
    }
    for (wrapping = 0; wrapping != 2; ++wrapping) {
        unsigned char table[32] = { 0 }, source[32], result[32];
        lib_memory_copy(table + 16, cases[0].bytes, 8);
        lib_memory_copy(table + 24, cases[0].bytes, 8);
        table[27] = 0x10; /* destination base 0x101000 */
        for (index = 0; index != sizeof(source); ++index)
            source[index] = (unsigned char)(index + 0x61);
        sas_disable_20_bit_wrapping();
        assert(app_softpc_machine_write_physical(machine, 0x600, table, 32) ==
            APP_SOFTPC_MACHINE_OK);
        assert(app_softpc_machine_write_physical(machine, 0x100000, source, 32) ==
            APP_SOFTPC_MACHINE_OK);
        lib_memory_set(result, 0, sizeof(result));
        assert(app_softpc_machine_write_physical(machine, 0x101000, result, 32) ==
            APP_SOFTPC_MACHINE_OK);
        if (wrapping) sas_enable_20_bit_wrapping();
        c_setES(0);
        c_setSI(0x600);
        c_setAX(0x8700);
        c_setCX(16);
        c_setCF(1);
        cassette_io();
        assert(c_getAX() == 0 && c_getCF() == 0);
        assert(c_getZF() == 1 && c_getIF() == 1);
        assert(!!sas_twenty_bit_wrapping_enabled() == (int)wrapping);
        sas_disable_20_bit_wrapping();
        assert(app_softpc_machine_read_physical(machine, 0x101000, result, 32) ==
            APP_SOFTPC_MACHINE_OK);
        assert(lib_memory_compare(source, result, 32) == 0);
    }
}

static void app_softpc_machine_test_verify_cmos(void)
{
    half_word low, high, value;
    unsigned corrupt;
    softpc_device_cmos_state state;
    /* Reading the RTC mode and writing it back must preserve 24-hour time. */
    softpc_device_snapshot_capture_cmos(&state);
    {
        static const lib_i32 clock[] = { 52, 41, 15, 19, 10, 97, 5 };
        static const half_word regs[] = { CMOS_SECONDS, CMOS_MINUTES, CMOS_HOURS,
            CMOS_DAY_MONTH, CMOS_MONTH, CMOS_YEAR, CMOS_DAY_WEEK };
        static const half_word expected[] = { 0x52, 0x41, 0x15, 0x19, 0x11, 0x97, 6 };
        lib_memory_copy(state.host_time, clock, sizeof(clock));
        assert(softpc_device_snapshot_restore_cmos(&state));
        softpc_device_snapshot_capture_cmos(&state);
        assert(lib_memory_compare(state.host_time, clock, sizeof(clock)) == 0);
        for (unsigned i = 0; i < sizeof(regs) / sizeof(regs[0]); ++i) {
            cmos_outb(CMOS_PORT, regs[i]);
            cmos_inb(CMOS_DATA, &value);
            assert(value == expected[i]);
        }
    }
    cmos_outb(CMOS_PORT, CMOS_REG_B);
    cmos_inb(CMOS_DATA, &value);
    cmos_outb(CMOS_DATA, value);
    cmos_outb(CMOS_PORT, CMOS_HOURS);
    cmos_inb(CMOS_DATA, &value);
    assert(value == 0x15u);
    softpc_device_snapshot_capture_cmos(&state);
    assert(state.bytes[CMOS_REG_B] == REG_B_INIT);
    for (unsigned mode = 0; mode <= (DM | _24_HR); mode += _24_HR) {
        cmos_outb(CMOS_PORT, CMOS_REG_B);
        cmos_outb(CMOS_DATA, (half_word)mode);
        cmos_outb(CMOS_PORT, CMOS_HOURS);
        softpc_device_snapshot_capture_cmos(&state);
        cmos_outb(CMOS_PORT, CMOS_REG_B);
        cmos_outb(CMOS_DATA, (half_word)(mode ^ (DM | _24_HR)));
        assert(softpc_device_snapshot_restore_cmos(&state));
        cmos_inb(CMOS_DATA, &value);
        assert(value == ((mode & _24_HR) ? (mode & DM ? 15u : 0x15u) : 0x83u));
    }
    cmos_outb(CMOS_PORT, CMOS_REG_B);
    cmos_outb(CMOS_DATA, REG_B_INIT);
    /* The fixture has more than 256 KiB of extended memory: comparing a
       byte with the unmasked full KiB value must not be the contract. */
    assert((sas_memory_size() - 0x100000) / 1024 > 255);
    cmos_post();
    assert(cmos_read_byte(CMOS_E_M_S_LO, &low) == 0);
    assert(cmos_read_byte(CMOS_E_M_S_HI, &high) == 0);
    assert((unsigned)low + 256u * high ==
        (sas_memory_size() - 0x100000) / 1024);
    for (corrupt = 0; corrupt != 4; ++corrupt) {
        assert(cmos_write_byte(CMOS_E_M_S_LO,
            (half_word)(low ^ ((corrupt & 1) ? 0x5a : 0))) == 0);
        assert(cmos_write_byte(CMOS_E_M_S_HI,
            (half_word)(high ^ ((corrupt & 2) ? 0xa5 : 0))) == 0);
        cmos_post();
        assert(cmos_read_byte(CMOS_E_M_S_LO, &value) == 0 && value == low);
        assert(cmos_read_byte(CMOS_E_M_S_HI, &value) == 0 && value == high);
    }
}

static void app_softpc_machine_test_dma_word(io_addr port, IU16 value)
{
    outb(port, (half_word)value);
    outb(port, (half_word)(value >> 8));
}

/* Until the DSP port owner is attached, this fixture supplies its channel. */
extern IU32 TimeConstant;
extern IU32 SBBlockSize;
extern IBOOL bExitAuto, bDspPaused;
extern IBOOL bDspActive, SbAnswerDMAPosition, bWriteBurstStarted;
extern IU32 PreviousWaveOutPos, DspNumberDmaQueries, DspVirtualInc;
static lib_u8 app_softpc_machine_test_sb_pcm_bytes[65536];
static lib_u32 app_softpc_machine_test_sb_pcm_count, app_softpc_machine_test_sb_pcm_budget;
static lib_status app_softpc_machine_test_sb_pcm_status = LIB_STATUS_OK;
static lib_u64 app_softpc_machine_test_sb_pcm_epoch = 1, app_softpc_machine_test_sb_pcm_consumed, app_softpc_machine_test_sb_pcm_prior;
static lib_status app_softpc_machine_test_sb_progress_status = LIB_STATUS_OK;
static lib_u32 app_softpc_machine_test_sb_output_rate, app_softpc_machine_test_sb_gain_calls, app_softpc_machine_test_sb_open_calls;
static lib_u16 app_softpc_machine_test_sb_output_gain;
static lib_status app_softpc_machine_test_sb_gain_status = LIB_STATUS_OK;
static lib_status app_softpc_machine_test_sb_open_status = LIB_STATUS_OK, app_softpc_machine_test_sb_close_status = LIB_STATUS_OK;
static lib_status app_softpc_machine_test_sb_active_status = LIB_STATUS_OK;
static lib_bool app_softpc_machine_test_sb_output_active = LIB_TRUE;
static lib_bool app_softpc_machine_test_sb_midi_opened;
static lib_status app_softpc_machine_test_sb_midi_open_status;
static unsigned app_softpc_machine_test_sb_close_calls;
static lib_status app_softpc_machine_test_sb_midi_cancel_failure;
static lib_status app_softpc_machine_test_sb_midi_write_status;
static lib_u32 app_softpc_machine_test_sb_midi_writes;
static lib_u32 app_softpc_machine_test_sb_midi_resets;
static lib_u32 app_softpc_machine_test_sb_midi_oversize_reports;
void softpc_sb_midi_report_oversize(void) { ++app_softpc_machine_test_sb_midi_oversize_reports; }
static lib_u8 app_softpc_machine_test_sb_midi_message[4096];
static lib_u32 app_softpc_machine_test_sb_midi_length;
static lib_u16 app_softpc_machine_test_sb_midi_gain;
static lib_u32 app_softpc_machine_test_sb_midi_gain_calls;
lib_status app_softpc_compat_sb_midi_prepare(void) { return LIB_STATUS_OK; }
lib_status softpc_sb_midi_open(lib_u16 gain)
{
    app_softpc_machine_test_sb_midi_gain = gain; assert(!app_softpc_machine_test_sb_midi_opened);
    if (app_softpc_machine_test_sb_midi_open_status == LIB_STATUS_OK) app_softpc_machine_test_sb_midi_opened = LIB_TRUE;
    return app_softpc_machine_test_sb_midi_open_status;
}
lib_status softpc_sb_midi_close(void) { app_softpc_machine_test_sb_midi_opened = LIB_FALSE; return LIB_STATUS_OK; }
lib_status app_softpc_compat_sb_midi_dispose(void) { return softpc_sb_midi_close(); }
lib_status softpc_sb_midi_reset(void) { ++app_softpc_machine_test_sb_midi_resets; return LIB_STATUS_OK; }
lib_status app_softpc_compat_sb_midi_cancel(void) { return LIB_STATUS_OK; }
lib_status softpc_sb_midi_status(void) { return app_softpc_machine_test_sb_midi_cancel_failure; }
lib_status softpc_sb_midi_gain(lib_u16 gain)
{
    assert(app_softpc_machine_test_sb_midi_opened);
    ++app_softpc_machine_test_sb_midi_gain_calls;
    app_softpc_machine_test_sb_midi_gain = gain;
    return LIB_STATUS_OK;
}
lib_status softpc_sb_midi_write(const lib_u8 *bytes, lib_u32 count)
{
    assert(app_softpc_machine_test_sb_midi_opened && count <= sizeof(app_softpc_machine_test_sb_midi_message));
    if (app_softpc_machine_test_sb_midi_write_status != LIB_STATUS_OK) return app_softpc_machine_test_sb_midi_write_status;
    lib_memory_copy(app_softpc_machine_test_sb_midi_message, bytes, count);
    app_softpc_machine_test_sb_midi_length = count; ++app_softpc_machine_test_sb_midi_writes;
    return LIB_STATUS_OK;
}
lib_status softpc_sb_pcm_open(lib_u32 rate, lib_u16 gain)
{
    assert(app_softpc_machine_test_sb_output_rate == 0);
    ++app_softpc_machine_test_sb_open_calls;
    if (app_softpc_machine_test_sb_open_status != LIB_STATUS_OK) return app_softpc_machine_test_sb_open_status;
    app_softpc_machine_test_sb_output_rate = rate; app_softpc_machine_test_sb_output_gain = gain; app_softpc_machine_test_sb_output_active = LIB_TRUE;
    return LIB_STATUS_OK;
}
lib_status softpc_sb_pcm_close(void)
{
    ++app_softpc_machine_test_sb_close_calls;
    if (app_softpc_machine_test_sb_close_status != LIB_STATUS_OK) return app_softpc_machine_test_sb_close_status;
    app_softpc_machine_test_sb_output_rate = 0;
    return LIB_STATUS_OK;
}
lib_status app_softpc_compat_sb_pcm_dispose(void)
{
    assert(!app_softpc_machine_test_sb_output_rate);
    return LIB_STATUS_OK;
}
lib_status softpc_sb_pcm_clear(void)
{
    if (app_softpc_machine_test_sb_output_rate == 0) return LIB_STATUS_INVALID_STATE;
    app_softpc_machine_test_sb_pcm_count = 0; app_softpc_machine_test_sb_pcm_prior = app_softpc_machine_test_sb_pcm_consumed = 0; ++app_softpc_machine_test_sb_pcm_epoch;
    return LIB_STATUS_OK;
}
lib_status softpc_sb_pcm_set_active(lib_bool active, lib_u32 *pending)
{
    if (app_softpc_machine_test_sb_active_status != LIB_STATUS_OK) return app_softpc_machine_test_sb_active_status;
    if (!active && app_softpc_machine_test_sb_output_active) {
        lib_u64 left = app_softpc_machine_test_sb_pcm_prior + app_softpc_machine_test_sb_pcm_count - app_softpc_machine_test_sb_pcm_consumed;
        if (left < *pending) *pending = (lib_u32)left;
        softpc_sb_pcm_clear();
    }
    app_softpc_machine_test_sb_output_active = active;
    return LIB_STATUS_OK;
}
lib_status softpc_sb_pcm_set_gain(lib_u16 gain)
{
    assert(app_softpc_machine_test_sb_output_rate != 0);
    ++app_softpc_machine_test_sb_gain_calls;
    if (app_softpc_machine_test_sb_gain_status != LIB_STATUS_OK) return app_softpc_machine_test_sb_gain_status;
    app_softpc_machine_test_sb_output_gain = gain;
    return LIB_STATUS_OK;
}
lib_status softpc_sb_pcm_progress(lib_audio_pcm_progress *progress)
{
    progress->epoch = app_softpc_machine_test_sb_pcm_epoch;
    progress->accepted_frames = progress->submitted_frames = app_softpc_machine_test_sb_pcm_prior + app_softpc_machine_test_sb_pcm_count;
    progress->consumed_frames = app_softpc_machine_test_sb_pcm_consumed;
    return app_softpc_machine_test_sb_progress_status;
}
lib_status softpc_sb_pcm_write(const lib_u8 *samples, lib_u32 count, lib_u32 *accepted)
{
    assert(count != 0 && count <= LIB_AUDIO_PCM_STREAM_MAX_FRAMES_PER_SUBMISSION);
    *accepted = 0;
    if (app_softpc_machine_test_sb_pcm_status != LIB_STATUS_OK) return app_softpc_machine_test_sb_pcm_status;
    if (app_softpc_machine_test_sb_pcm_budget == 0) return LIB_STATUS_LIMIT_EXCEEDED;
    *accepted = count < app_softpc_machine_test_sb_pcm_budget ? count : app_softpc_machine_test_sb_pcm_budget;
    assert(app_softpc_machine_test_sb_pcm_count + *accepted <= sizeof(app_softpc_machine_test_sb_pcm_bytes));
    lib_memory_copy(app_softpc_machine_test_sb_pcm_bytes + app_softpc_machine_test_sb_pcm_count, samples, *accepted);
    app_softpc_machine_test_sb_pcm_count += *accepted;
    app_softpc_machine_test_sb_pcm_budget -= *accepted;
    return LIB_STATUS_OK;
}

static void app_softpc_machine_test_sb_start(unsigned count, int automatic)
{
    DspWrite(automatic ? DSP_SET_BLOCK_SIZE : DSP_WRITE);
    DspWrite((IU8)count);
    DspWrite((IU8)(count >> 8));
    if (automatic) DspWrite(DSP_WRITE_AUTO);
}

static void app_softpc_machine_test_verify_sb_block(void)
{
    static const struct {
        unsigned length, queries, increment;
    } blocks[] = {
        {32, 0, 2}, {700, 0, 43}, {65536, 0, 4096},
        {1024, 1, 256}, {1025, 1, 512}, {1025, 256, 5},
        {700, 11, 63}, {700, 701, 0}
    };
    unsigned direction, block, i;
    sys_addr actual_address;
    word actual_count;
    SbDmaChannel = 1;
    PrepareWaveInitialization();
    for (direction = 0; direction != 2; ++direction)
    for (block = 0; block != sizeof(blocks) / sizeof(blocks[0]); ++block) {
        unsigned length = blocks[block].length;
        IU16 start = direction ? 1 : 0xfffe;
        outb(0x0c, 0); app_softpc_machine_test_dma_word(2, start); app_softpc_machine_test_dma_word(3, 0x1234);
        outb(0x83, 2); outb(0x0b, (half_word)(0x49 | direction * 0x20));
        outb(0x0a, 1);
        for (i = 0; i < length; ++i) {
            IU16 address = (IU16)(direction ? start - i : start + i);
            unsigned char sample = (unsigned char)(i * 7 + 3);
            c_sas_PWS(0x20000u + address, &sample, 1);
        }
        StopDspTransfer(TRUE); TimeConstant = 0xa6;
        DspNumberDmaQueries = blocks[block].queries;
        app_softpc_machine_test_sb_pcm_budget = 0;
        app_softpc_machine_test_sb_start(length - 1, 0);
        assert(DspGetStatus() == LIB_STATUS_OK && app_softpc_machine_test_sb_pcm_count == 0);
        assert(DspNumberDmaQueries == 0 && DspVirtualInc == blocks[block].increment);
        /* Modify the source after capture: pending PCM must remain frozen. */
        for (i = 0; i < length; ++i) {
            IU16 address = (IU16)(direction ? start - i : start + i);
            unsigned char zero = 0;
            c_sas_PWS(0x20000u + address, &zero, 1);
        }
        app_softpc_machine_test_sb_pcm_count = 0; app_softpc_machine_test_sb_pcm_budget = 7;
        assert(DspServiceTransfer() == LIB_STATUS_OK && app_softpc_machine_test_sb_pcm_count == 7 && !bWriteBurstStarted);
        assert(DspVirtualInc == blocks[block].increment);
        dma_enquire((half_word)SbDmaChannel, &actual_address, &actual_count);
        assert((actual_address & 0xffff) == start && actual_count == 0x1234);
        assert(DspServiceTransfer() == LIB_STATUS_OK && app_softpc_machine_test_sb_pcm_count == 7);
        app_softpc_machine_test_sb_pcm_budget = length;
        assert(DspServiceTransfer() == LIB_STATUS_OK && bWriteBurstStarted);
        assert(app_softpc_machine_test_sb_pcm_count == length && DspVirtualInc == blocks[block].increment);
        for (i = 0; i < length; ++i)
            assert(app_softpc_machine_test_sb_pcm_bytes[i] == (lib_u8)(i * 7 + 3));
        assert(DspServiceTransfer() == LIB_STATUS_OK && app_softpc_machine_test_sb_pcm_count == length);
        dma_enquire((half_word)SbDmaChannel, &actual_address, &actual_count);
        assert((actual_address & 0xffff) == start && actual_count == 0x1234);
        outb(0x0a, 5);
        app_softpc_machine_test_sb_start(length - 1, 0);
        assert(DspGetStatus() == LIB_STATUS_OK && app_softpc_machine_test_sb_pcm_count == 0);
        outb(0x0a, 1);
        /* Neither XP terminal count may start a block after unmasking. */
        outb(0x0c, 0);
        app_softpc_machine_test_dma_word(3, direction ? 0xffff : 0);
        app_softpc_machine_test_sb_pcm_budget = 7;
        app_softpc_machine_test_sb_start(length - 1, 0);
        assert(DspServiceTransfer() == LIB_STATUS_OK && app_softpc_machine_test_sb_pcm_count == 0);
        StopDspTransfer(TRUE);
    }
}


static void app_softpc_machine_test_verify_sb_output(void)
{
    lib_u32 app_softpc_compat_test_opens, calls;
    softpc_device_sb_dsp_state speaker;
    StopDspTransfer(TRUE); ResetMixer();
    calls = app_softpc_machine_test_sb_gain_calls;
    DspWrite(DSP_SPEAKER_OFF);
    assert(softpc_device_snapshot_capture_sb_dsp(&speaker));
    assert(!speaker.DspSpeakerEnabled && !speaker.DspOutputRate);
    DspWrite(DSP_SPEAKER_ON);
    assert(softpc_device_snapshot_restore_sb_dsp(&speaker));
    assert(softpc_device_snapshot_capture_sb_dsp(&speaker));
    assert(!speaker.DspSpeakerEnabled && app_softpc_machine_test_sb_gain_calls == calls);
    outb(0x0a, 5); /* Output lifecycle without submitting PCM. */
    TimeConstant = 0xa6;
    app_softpc_machine_test_sb_start(31, 0);
    assert(DspGetStatus() == LIB_STATUS_OK);
    assert(app_softpc_machine_test_sb_output_rate == 11025 && app_softpc_machine_test_sb_output_gain == 16383);
    assert(softpc_device_snapshot_capture_sb_dsp(&speaker) && speaker.DspSpeakerEnabled);
    assert(TimeConstant == 0xffff);
    app_softpc_compat_test_opens = app_softpc_machine_test_sb_open_calls;
    app_softpc_machine_test_sb_start(31, 0);
    assert(DspGetStatus() == LIB_STATUS_OK && app_softpc_machine_test_sb_open_calls == app_softpc_compat_test_opens);
    DspWrite(DSP_SPEAKER_OFF); assert(app_softpc_machine_test_sb_output_gain == 0);
    MixerAddrWrite(MIXER_MASTER_VOLUME); MixerDataWrite(14);
    MixerAddrWrite(MIXER_VOICE_VOLUME); MixerDataWrite(6);
    assert(app_softpc_machine_test_sb_output_gain == 0);
    DspWrite(DSP_SPEAKER_ON);
    assert(app_softpc_machine_test_sb_output_gain == (lib_u64)57343 * 49151 / 65535);
    MixerDataWrite(0); assert(app_softpc_machine_test_sb_output_gain == 0);
    DspWrite(DSP_SPEAKER_ON); assert(app_softpc_machine_test_sb_output_gain == 0);
    ResetMixer(); assert(app_softpc_machine_test_sb_output_gain == 16383);
    DspWrite(DSP_SET_SAMPLE_RATE); DspWrite(0xa5);
    app_softpc_machine_test_sb_start(31, 0); /* Same rounded rate does not recreate output. */
    assert(DspGetStatus() == LIB_STATUS_OK && app_softpc_machine_test_sb_open_calls == app_softpc_compat_test_opens);
    app_softpc_machine_test_sb_close_status = LIB_STATUS_IO_ERROR;
    DspWrite(DSP_SET_SAMPLE_RATE); DspWrite(0xd3);
    {
        softpc_device_sb_dsp_state pending;
        assert(softpc_device_snapshot_capture_sb_dsp(&pending));
        assert(pending.TimeConstant == 0xd3 && pending.DspOutputRate == 11025);
    }
    app_softpc_machine_test_sb_start(31, 0);
    assert(DspGetStatus() == LIB_STATUS_IO_ERROR);
    assert(app_softpc_machine_test_sb_output_rate == 11025 && app_softpc_machine_test_sb_open_calls == app_softpc_compat_test_opens);
    app_softpc_machine_test_sb_close_status = LIB_STATUS_OK;
    StopDspTransfer(TRUE); TimeConstant = 0xd3;
    DspWrite(DSP_SPEAKER_OFF);
    app_softpc_machine_test_sb_start(31, 0);
    assert(app_softpc_machine_test_sb_output_gain == MixerGetVoiceGain() && app_softpc_machine_test_sb_output_gain != 0);
    assert(DspGetStatus() == LIB_STATUS_OK && app_softpc_machine_test_sb_output_rate == 22050 && app_softpc_machine_test_sb_open_calls == app_softpc_compat_test_opens + 1);
    DspWrite(DSP_SPEAKER_OFF);
    DspResetWrite(1); DspResetWrite(0);
    app_softpc_machine_test_sb_start(31, 0);
    MixerSetVoiceVolume(6);
    assert(app_softpc_machine_test_sb_output_gain == MixerGetVoiceGain() && app_softpc_machine_test_sb_output_gain != 0);
    app_softpc_machine_test_sb_gain_status = LIB_STATUS_IO_ERROR;
    DspWrite(DSP_SPEAKER_OFF);
    assert(DspServiceTransfer() == LIB_STATUS_IO_ERROR);
    calls = app_softpc_machine_test_sb_gain_calls;
    MixerSetVoiceVolume(6);
    assert(app_softpc_machine_test_sb_gain_calls == calls); /* First failure remains terminal. */
    app_softpc_machine_test_sb_start(31, 0);
    assert(DspGetStatus() == LIB_STATUS_IO_ERROR);
    app_softpc_machine_test_sb_gain_status = LIB_STATUS_OK;
    StopDspTransfer(TRUE); TimeConstant = 0xa6;
    app_softpc_machine_test_sb_open_status = LIB_STATUS_UNSUPPORTED;
    app_softpc_machine_test_sb_start(31, 0);
    assert(DspGetStatus() == LIB_STATUS_UNSUPPORTED && app_softpc_machine_test_sb_output_rate == 0);
    app_softpc_machine_test_sb_open_status = LIB_STATUS_OK;
    app_softpc_machine_test_sb_start(31, 0);
    assert(SbGetStatus() == LIB_STATUS_UNSUPPORTED && app_softpc_machine_test_sb_output_rate == 0);
    StopDspTransfer(TRUE); TimeConstant = 0xa6;
    app_softpc_machine_test_sb_start(31, 0);
    assert(DspGetStatus() == LIB_STATUS_OK && app_softpc_machine_test_sb_output_rate == 11025);
    assert(DspCloseOutput() == LIB_STATUS_OK);
    app_softpc_machine_test_sb_start(31, 0);
    assert(DspGetStatus() == LIB_STATUS_INVALID_STATE);
    StopDspTransfer(TRUE);
}

static IU8 app_softpc_machine_test_sb_read(void) { IU8 value; DspReadData(&value); return value; }
static IU8 app_softpc_machine_test_sb_status(void) { IU8 value; DspReadStatus(&value); return value; }

static void app_softpc_machine_test_verify_sb_interrupt(unsigned delayed)
{
    IU32 hook = 0;
    IU8 value;
    ica_outb(0x20, 0x0a);
    ica_inb(0x20, &value);
    assert(value & 0x20);
    assert(!!(DelayIrqLine & 0x20) == !!delayed);
    if (delayed) {
        assert(!(ica_scan_irr(ICA_MASTER) & 0x80));
        dispatch_q_event();
    }
    assert(ica_scan_irr(ICA_MASTER) & 0x80);
    assert(ica_intack(&hook) == 0x0d);
    ica_outb(0x20, 0x65);
    assert(!(ica_scan_irr(ICA_MASTER) & 0x80));
}

static void app_softpc_machine_test_sb_progress_to(lib_u32 remaining)
{
    app_softpc_machine_test_sb_pcm_consumed = app_softpc_machine_test_sb_pcm_prior + app_softpc_machine_test_sb_pcm_count - remaining;
    assert(SbService() == LIB_STATUS_OK);
}

static void app_softpc_machine_test_verify_sb_transfer(void)
{
    unsigned direction, i;
    unsigned char value;
    sys_addr actual_address;
    word actual_count;
    for (direction = 0; direction != 2; ++direction) {
        StopDspTransfer(TRUE);
        TimeConstant = 0xa6; ResetMixer();
        ica0_post(); ica_outb(0x21, 0xdf);
        outb(0x0c, 0); app_softpc_machine_test_dma_word(2, 0x1000); app_softpc_machine_test_dma_word(3, 63);
        outb(0x83, 2); outb(0x0b, (half_word)(0x59 | direction * 0x20));
        outb(0x0a, 1);
        for (i = 0; i != 64; ++i) {
            value = (unsigned char)i;
            c_sas_PWS(0x20000 + (direction ? 0x1000 - i : 0x1000 + i), &value, 1);
        }
        app_softpc_machine_test_sb_pcm_budget = 7; app_softpc_machine_test_sb_pcm_consumed = 0;
        DspWrite(DSP_SET_BLOCK_SIZE); DspWrite(31); DspWrite(0);
        DspWrite(DSP_WRITE_AUTO);
        assert(bDspActive && app_softpc_machine_test_sb_pcm_count == 7);
        assert(!bWriteBurstStarted && DspServiceTransfer() == LIB_STATUS_OK);
        assert(!(ica_scan_irr(ICA_MASTER) & 0x80));
        value = 0xff;
        c_sas_PWS(direction ? 0x20ff9 : 0x21007, &value, 1);
        DspWrite(DSP_GENERATE_INT);
        app_softpc_machine_test_verify_sb_interrupt(1); /* Unrelated EOI must not recapture the pending bytes. */
        /* Host capacity returning must not resume a guest-paused partial block. */
        DspWrite(DSP_PAUSE_DMA);
        app_softpc_machine_test_sb_pcm_budget = 4096;
        for (i = 0; i != 3; ++i) {
            assert(DspServiceTransfer() == LIB_STATUS_OK);
            assert(bDspPaused && app_softpc_machine_test_sb_pcm_count == 7 && !bWriteBurstStarted);
            dispatch_q_event();
            assert(!(ica_scan_irr(ICA_MASTER) & 0x80));
            dma_enquire((half_word)SbDmaChannel, &actual_address, &actual_count);
            assert((actual_address & 0xffff) == 0x1000 && actual_count == 63);
        }
        DspWrite(DSP_CONTINUE_DMA);
        assert(!bDspPaused && app_softpc_machine_test_sb_pcm_count == 7);
        assert(DspServiceTransfer() == LIB_STATUS_OK && app_softpc_machine_test_sb_pcm_count == 32);
        for (i = 0; i != 32; ++i) assert(app_softpc_machine_test_sb_pcm_bytes[i] == i);
        app_softpc_machine_test_sb_progress_to(17);
        assert(bWriteBurstStarted);
        app_softpc_machine_test_sb_progress_to(16); /* A small block must be at least half consumed. */
        dma_enquire((half_word)SbDmaChannel, &actual_address, &actual_count);
        assert((actual_address & 0xffff) == (direction ? 0x0fe0 : 0x1020) && actual_count == 31);
        assert(app_softpc_machine_test_sb_pcm_count == 32); /* IRQ alone does not capture another block. */
        host_EOI_hook(SbInterrupt, -1);
        assert(app_softpc_machine_test_sb_pcm_count == 32 && !bWriteBurstStarted);
        DspWrite(DSP_SET_SAMPLE_RATE); DspWrite(0xd3);
        assert(app_softpc_machine_test_sb_output_rate == 11025);
        app_softpc_machine_test_verify_sb_interrupt(0); /* Actual PIC acknowledge + EOI starts block two. */
        assert(app_softpc_machine_test_sb_output_rate == 22050);
        assert(app_softpc_machine_test_sb_pcm_count == 64 && bWriteBurstStarted);
        for (i = 32; i != 64; ++i) assert(app_softpc_machine_test_sb_pcm_bytes[i] == i);
        DspWrite(DSP_PAUSE_DMA);
        app_softpc_machine_test_sb_progress_to(0); app_softpc_machine_test_verify_sb_interrupt(0);
        assert(app_softpc_machine_test_sb_pcm_count == 64 && !bWriteBurstStarted);
        dma_enquire((half_word)SbDmaChannel, &actual_address, &actual_count);
        assert((actual_address & 0xffff) == 0x1000 && actual_count == 63);
        DspWrite(DSP_CONTINUE_DMA);
        assert(SbService() == LIB_STATUS_OK && app_softpc_machine_test_sb_pcm_count == 64); /* Continue alone does not invent an EOI. */
        DspWrite(DSP_WRITE_AUTO);
        assert(app_softpc_machine_test_sb_pcm_count == 96);
        DspWrite(DSP_STOP_AUTO);
        app_softpc_machine_test_sb_progress_to(0); app_softpc_machine_test_verify_sb_interrupt(0);
        assert(app_softpc_machine_test_sb_pcm_count == 128);
        dispatch_q_event(); app_softpc_machine_test_verify_sb_interrupt(0);
        assert(app_softpc_machine_test_sb_pcm_count == 128); /* Last submitted block retains its IRQ. */
        DspWrite(DSP_WRITE_AUTO);
        app_softpc_machine_test_sb_progress_to(0);
        i = app_softpc_machine_test_sb_pcm_count;
        ica0_post(); ica_outb(0x21, 0xdf); /* Guest discarded the pending IRQ. */
        host_EOI_hook(SbInterrupt, -1); /* Negative notification does not restart DMA. */
        assert(DspServiceTransfer() == LIB_STATUS_OK);
        assert(app_softpc_machine_test_sb_pcm_count == i && !bWriteBurstStarted);
        assert(!(ica_scan_irr(ICA_MASTER) & 0x80));
        DspWrite(DSP_WRITE_AUTO); /* Explicit guest restart recovers normally. */
        assert(app_softpc_machine_test_sb_pcm_count == i + 32);
        StopDspTransfer(TRUE); TimeConstant = 0xa6;
        app_softpc_machine_test_sb_start(31, 0);
        assert(DspGetStatus() == LIB_STATUS_OK);
        assert(app_softpc_machine_test_sb_pcm_count == 32);
        StopDspTransfer(TRUE);
        dispatch_q_event();
        assert(!bDspActive && app_softpc_machine_test_sb_output_rate == 0);
        assert(!(ica_scan_irr(ICA_MASTER) & 0x80));
    }
}

static void app_softpc_machine_test_verify_sb_transfer_failures(void)
{
    half_word pending;
    StopDspTransfer(TRUE);
    SbDmaChannel = 1; PrepareWaveInitialization();
    TimeConstant = 0xa6; SBBlockSize = 31;
    ica0_post(); ica_outb(0x21, 0xdf);
    outb(0x0c, 0); app_softpc_machine_test_dma_word(2, 0x1000); app_softpc_machine_test_dma_word(3, 63);
    outb(0x0b, 0x59); outb(0x0a, 1);
    app_softpc_machine_test_sb_pcm_budget = 4096;
    DspWrite(DSP_STOP_AUTO);
    app_softpc_machine_test_sb_start(31, 1);
    assert(app_softpc_machine_test_sb_pcm_count == 32);
    DspWrite(DSP_PAUSE_DMA);
    DspWrite(DSP_WRITE_AUTO);
    assert(app_softpc_machine_test_sb_pcm_count == 64 && !bDspPaused);
    app_softpc_machine_test_sb_start(31, 0);
    assert(app_softpc_machine_test_sb_pcm_count == 32);
    assert(RegisterEOIHook(5, app_softpc_machine_test_record_eoi));
    assert(RemoveEOIHook(5, app_softpc_machine_test_record_eoi));
    StopDspTransfer(TRUE); TimeConstant = 0xa6;
    app_softpc_machine_test_sb_start(31, 1);
    app_softpc_machine_test_sb_progress_to(0);
    app_softpc_machine_test_sb_gain_status = LIB_STATUS_IO_ERROR;
    SetSpeaker(FALSE);
    app_softpc_machine_test_sb_gain_status = LIB_STATUS_OK;
    app_softpc_machine_test_verify_sb_interrupt(0);
    assert(SbGetStatus() == LIB_STATUS_IO_ERROR && app_softpc_machine_test_sb_pcm_count == 32);
    StopDspTransfer(TRUE); TimeConstant = 0xa6;
    app_softpc_machine_test_sb_open_status = LIB_STATUS_UNSUPPORTED;
    DspWrite(DSP_WRITE_HS_AUTO);
    assert(SbGetStatus() == LIB_STATUS_UNSUPPORTED && bHighSpeedMode);
    DspResetWrite(1); DspResetWrite(0);
    assert(SbGetStatus() == LIB_STATUS_OK && !bHighSpeedMode);
    app_softpc_machine_test_sb_start(31, 1);
    assert(DspServiceTransfer() == LIB_STATUS_UNSUPPORTED);
    assert(!bDspActive && app_softpc_machine_test_sb_output_rate == 0);
    app_softpc_machine_test_sb_open_status = LIB_STATUS_OK;
    StopDspTransfer(TRUE); TimeConstant = 0xa6;
    app_softpc_machine_test_sb_start(31, 0);
    assert(DspGetStatus() == LIB_STATUS_OK);
    StopDspTransfer(TRUE); TimeConstant = 0xa6;
    app_softpc_machine_test_sb_pcm_budget = 7;
    app_softpc_machine_test_sb_start(31, 0);
    assert(app_softpc_machine_test_sb_pcm_count == 7);
    app_softpc_machine_test_sb_pcm_status = LIB_STATUS_IO_ERROR;
    assert(DspServiceTransfer() == LIB_STATUS_IO_ERROR && app_softpc_machine_test_sb_pcm_count == 7);
    app_softpc_machine_test_sb_pcm_status = LIB_STATUS_OK; app_softpc_machine_test_sb_pcm_budget = 4096;
    assert(DspServiceTransfer() == LIB_STATUS_IO_ERROR && app_softpc_machine_test_sb_pcm_count == 7);
    StopDspTransfer(TRUE); TimeConstant = 0xa6;
    app_softpc_machine_test_sb_start(31, 0);
    app_softpc_machine_test_sb_gain_status = LIB_STATUS_IO_ERROR;
    SetSpeaker(FALSE);
    dispatch_q_event();
    assert(DspServiceTransfer() == LIB_STATUS_IO_ERROR);
    assert(!(ica_scan_irr(ICA_MASTER) & 0x80));
    app_softpc_machine_test_sb_gain_status = LIB_STATUS_OK;
    StopDspTransfer(TRUE);
    GenerateInterrupt(2);
    assert(DelayIrqLine & 0x20);
    StopDspTransfer(TRUE);
    assert(!(DelayIrqLine & 0x20));
    dispatch_q_event();
    assert(!(DelayIrqLine & 0x20));
    ica_outb(0x20, 0x0a); ica_inb(0x20, &pending);
    assert(!(pending & 0x20));
}

static void app_softpc_machine_test_verify_sb_ports(app_softpc_machine *machine)
{
    IU8 value;
    static const IU16 ports[] = { 0x224, 0x225, 0x226, 0x228, 0x229,
        0x22a, 0x22c, 0x22e, 0x388, 0x389 };
    unsigned i;
    softpc_device_sb_state saved;
    outb(0x331, MPU_PASSTHROUGH_MODE);
    assert(softpc_device_snapshot_capture_sb(&saved) && saved.resources == 1);
    assert(saved.mpu_input == 0xfe);
    assert(SbTerminate()); /* Machine reset installed the production device. */
    io_connect_port(0x330, DMA_ADAPTOR, IO_READ_WRITE);
    assert(SbInitialize()); /* An occupied optional MPU does not disable DSP/FM. */
    assert(Ios_in_adapter_table[0x330] == DMA_ADAPTOR);
    assert(Ios_in_adapter_table[0x331] == EMPTY_ADAPTOR && !app_softpc_machine_test_sb_midi_opened);
    assert(SbTerminate());
    assert(Ios_in_adapter_table[0x330] == DMA_ADAPTOR);
    assert(Ios_out_adapter_table[0x330] == DMA_ADAPTOR);
    io_disconnect_port(0x330, DMA_ADAPTOR);
    app_softpc_machine_test_sb_midi_open_status = LIB_STATUS_IO_ERROR;
    assert(!SbInitialize() && SbGetStatus() == LIB_STATUS_IO_ERROR);
    assert(!SbInitialize() && !app_softpc_machine_test_sb_midi_opened);
    assert(SbTerminate());
    assert(Ios_in_adapter_table[0x224] == EMPTY_ADAPTOR);
    app_softpc_machine_test_sb_midi_open_status = LIB_STATUS_UNSUPPORTED;
    assert(SbInitialize());
    assert(Ios_in_adapter_table[0x330] == EMPTY_ADAPTOR);
    assert(Ios_in_adapter_table[0x331] == EMPTY_ADAPTOR && !app_softpc_machine_test_sb_midi_opened);
    assert(!softpc_device_snapshot_prepare_sb(&saved));
    assert(softpc_device_snapshot_capture_sb(&saved) && saved.resources == 0);
    assert(SbTerminate());
    app_softpc_machine_test_sb_midi_open_status = LIB_STATUS_OK;
    for (i = 0; i < sizeof(ports) / sizeof(ports[0]); ++i) {
        unsigned j;
        io_connect_port(ports[i], DMA_ADAPTOR, IO_READ_WRITE);
        assert(!SbInitialize());
        for (j = 0; j < sizeof(ports) / sizeof(ports[0]); ++j) {
            assert(Ios_in_adapter_table[ports[j]] ==
                (i == j ? DMA_ADAPTOR : EMPTY_ADAPTOR));
            assert(Ios_out_adapter_table[ports[j]] ==
                (i == j ? DMA_ADAPTOR : EMPTY_ADAPTOR));
        }
        io_disconnect_port(ports[i], DMA_ADAPTOR);
    }
    assert(SbInitialize());
    assert(!softpc_device_snapshot_prepare_sb(&saved));
    assert(softpc_device_snapshot_capture_sb(&saved));
    saved.mpu_mode = 2;
    assert(!softpc_device_snapshot_prepare_sb(&saved));
    for (i = 0; i < sizeof(ports) / sizeof(ports[0]); ++i) {
        assert(Ios_in_adapter_table[ports[i]] == SNDBLST_ADAPTER);
        assert(Ios_out_adapter_table[ports[i]] == SNDBLST_ADAPTER);
    }
    inb(0x224, &value); assert(value == 0xff);
    assert(Ios_in_adapter_table[0x330] == SNDBLST_ADAPTER);
    assert(Ios_out_adapter_table[0x331] == SNDBLST_ADAPTER && app_softpc_machine_test_sb_midi_opened);
    app_softpc_machine_test_sb_midi_writes = 0;
    outb(0x330, 0x90); outb(0x330, 60); outb(0x330, 127);
    assert(app_softpc_machine_test_sb_midi_writes == 0); /* XP ignores intelligent-mode MIDI data. */
    inb(0x331, &value); assert(value == 0x80);
    outb(0x331, 0xff);
    assert(DisplayFlags == (USHORT)~DISPLAY_MIDI);
    inb(0x331, &value); assert(value == 0x00);
    inb(0x330, &value); assert(value == 0xfe);
    inb(0x330, &value); assert(value == 0xff);
    inb(0x331, &value); assert(value == 0x80);
    outb(0x331, 0xac); /* No intelligent-mode feature invented. */
    inb(0x330, &value); assert(value == 0xff);
    outb(0x331, 0x3f);
    inb(0x330, &value); assert(value == 0xfe);
    outb(0x330, 0x90); outb(0x330, 60);
    outb(0x22c, 0x38); outb(0x22c, 34); /* DSP data must not finish an MPU note. */
    assert(app_softpc_machine_test_sb_midi_writes == 0);
    outb(0x330, 127);
    assert(app_softpc_machine_test_sb_midi_writes == 1 && app_softpc_machine_test_sb_midi_length == 3);
    assert(app_softpc_machine_test_sb_midi_message[0] == 0x90 && app_softpc_machine_test_sb_midi_message[1] == 60 && app_softpc_machine_test_sb_midi_message[2] == 127);
    outb(0x330, 61); outb(0x330, 100);
    assert(app_softpc_machine_test_sb_midi_writes == 2 && app_softpc_machine_test_sb_midi_message[0] == 0x90);
    outb(0x330, 62); outb(0x331, 0xff); /* Reset cancels incomplete data. */
    inb(0x330, &value); assert(value == 0xfe);
    outb(0x330, 100); assert(app_softpc_machine_test_sb_midi_writes == 2);
    outb(0x331, MPU_PASSTHROUGH_MODE); inb(0x330, &value);
    outb(0x330, 100);
    assert(app_softpc_machine_test_sb_midi_writes == 2);
    outb(0x330, 0xf0);
    for (i = 0; i < LIB_AUDIO_MIDI_SYSEX_MAX_BYTES; ++i) outb(0x330, 1);
    assert(app_softpc_machine_test_sb_midi_oversize_reports == 0 && app_softpc_machine_test_sb_midi_writes == 2);
    outb(0x330, 0xf7);
    assert(app_softpc_machine_test_sb_midi_oversize_reports == 1 && app_softpc_machine_test_sb_midi_writes == 2);
    assert(SbGetStatus() == LIB_STATUS_OK);
    outb(0x331, 0x3f); inb(0x330, &value); assert(value == 0xfe);
    outb(0x330, 100); assert(app_softpc_machine_test_sb_midi_writes == 2);
    inb(0x22c, &value); assert(value == 0x7f);
    inb(0x388, &value); assert(value == 6);
    outb(0x228, 4); outb(0x389, 1); /* Alias selects the same register. */
    inb(0x388, &value); assert(value == 0xc6);
    inb(0x228, &value); assert(value == 0xc6);
    outb(0x388, 4); outb(0x229, 0x82);
    assert(DisplayFlags == (USHORT)~DISPLAY_ADLIB);
    inb(0x228, &value); assert(value == 0xa0);
    inb(0x229, &value); assert(value == 0xff); /* XP has no data read. */
    inb(0x389, &value); assert(value == 0xff);
    assert(SbInitialize()); /* Repeated admission preserves FM state too. */
    inb(0x388, &value); assert(value == 0xa0);
    outb(0x224, MIXER_MASTER_VOLUME); outb(0x225, 0x0e);
    assert(DisplayFlags == (USHORT)~DISPLAY_MIXER);
    assert(app_softpc_machine_test_sb_midi_gain == MixerGetMidiGain());
    outb(0x224, MIXER_FM_VOLUME); outb(0x225, 0x06);
    assert(app_softpc_machine_test_sb_midi_gain == MixerGetMidiGain());
    {
        lib_u32 calls = app_softpc_machine_test_sb_midi_gain_calls;
        outb(0x22c, DSP_SPEAKER_OFF);
        outb(0x22c, DSP_SPEAKER_ON);
        MixerSetVoiceVolume(4);
        assert(app_softpc_machine_test_sb_midi_gain_calls == calls);
    }
    outb(0x224, MIXER_MASTER_VOLUME);
    outb(0x331, MPU_PASSTHROUGH_MODE);
    inb(0x330, &value); assert(value == 0xfe);
    outb(0x330, 0x90); outb(0x330, 60); outb(0x330, 100);
    {
        lib_u32 before = app_softpc_machine_test_sb_midi_writes;
        app_softpc_machine_set_heartbeat(machine, 0);
        assert(app_softpc_machine_test_sb_midi_writes == before);
        assert(SbService() == LIB_STATUS_OK && SbGetStatus() == LIB_STATUS_OK);
        assert(app_softpc_machine_test_sb_midi_writes == before); /* Stop handoff may still service a paused device. */
        app_softpc_machine_set_heartbeat(machine, 1);
        assert(app_softpc_machine_test_sb_midi_writes == before + 33); /* Pedals reset, one held note restored. */
        app_softpc_machine_set_heartbeat(machine, 1);
        assert(app_softpc_machine_test_sb_midi_writes == before + 33);
    }
    assert(SbInitialize()); /* Repeated attach must not reset mixer state. */
    inb(0x225, &value); assert(value == 0x0e);
    outb(0x331, MPU_RESET);
    outb(0x331, MPU_PASSTHROUGH_MODE);
    outb(0x330, 0x90); outb(0x330, 64);
    {
        lib_u32 before = app_softpc_machine_test_sb_midi_writes;
        app_softpc_machine_test_sb_midi_write_status = LIB_STATUS_INVALID_STATE;
        assert(BufferMidi(95) == LIB_STATUS_INVALID_STATE);
        assert(SbGetStatus() == LIB_STATUS_OK && app_softpc_machine_test_sb_midi_writes == before);
        assert(softpc_device_snapshot_capture_sb(&saved));
        app_softpc_machine_test_sb_midi_write_status = LIB_STATUS_OK;
        assert(softpc_device_snapshot_prepare_sb(&saved));
        assert(softpc_device_snapshot_restore_sb(&saved));
        assert(SbService() == LIB_STATUS_OK && app_softpc_machine_test_sb_midi_writes == before);
        SbSetRunning(TRUE);
        assert(app_softpc_machine_test_sb_midi_writes == before + 33 && app_softpc_machine_test_sb_midi_length == 3);
        assert(app_softpc_machine_test_sb_midi_message[0] == 0x90 && app_softpc_machine_test_sb_midi_message[1] == 64 && app_softpc_machine_test_sb_midi_message[2] == 95);
        assert(SbService() == LIB_STATUS_OK && app_softpc_machine_test_sb_midi_writes == before + 33);
    }
    {
        lib_u32 before = app_softpc_machine_test_sb_midi_writes;
        lib_u32 resets = app_softpc_machine_test_sb_midi_resets;
        /* DSP reset must preserve the pending MPU acknowledgement and partial note. */
        outb(0x330, 0x90); outb(0x330, 60);
        outb(0x226, 1);
        inb(0x225, &value); assert(value == 0x0e);
        outb(0x226, 0);
        assert(app_softpc_machine_test_sb_midi_resets == resets);
        inb(0x330, &value); assert(value == 0xfe);
        inb(0x330, &value); assert(value == 0xff);
        outb(0x330, 100);
        assert(app_softpc_machine_test_sb_midi_writes == before + 1);
        assert(app_softpc_machine_test_sb_midi_message[0] == 0x90);
        assert(app_softpc_machine_test_sb_midi_message[1] == 60);
        assert(app_softpc_machine_test_sb_midi_message[2] == 100);
    }
    inb(0x22e, &value); assert(value == 0xff);
    inb(0x388, &value); assert(value == 6);
    inb(0x22a, &value); assert(value == 0xaa);
    inb(0x22e, &value); assert(value == 0x7f);
    outb(0x224, MIXER_MASTER_VOLUME);
    inb(0x225, &value); assert(value == 0x08);
    outb(0x22c, DSP_GET_VERSION);
    inb(0x22a, &value); assert(value == 2);
    inb(0x22a, &value); assert(value == 1);
    outb(0x22c, DSP_SET_SAMPLE_RATE); outb(0x22c, 0xa5);
    outb(0x0a, 5); /* Masked channel: no transfer, but real high-speed state. */
    outb(0x22c, DSP_WRITE_HS);
    assert(DisplayFlags == (USHORT)~DISPLAY_HS_SINGLE);
    assert(bHighSpeedMode);
    inb(0x22c, &value); assert(value == 0xff);
    outb(0x22c, DSP_GET_VERSION); /* Writes ignored until reset. */
    inb(0x22e, &value); assert(value == 0x7f);
    outb(0x224, MIXER_VOICE_VOLUME); outb(0x225, 0x06);
    inb(0x225, &value); assert(value == 0x06);
    outb(0x226, 1); outb(0x226, 0);
    assert(!bHighSpeedMode);
    inb(0x22a, &value); assert(value == 0xaa);
    inb(0x22c, &value); assert(value == 0x7f);
    outb(0x22c, DSP_GET_VERSION);
    inb(0x22a, &value); assert(value == 2);
    inb(0x22a, &value); assert(value == 1);
    outb(0x22c, DSP_SET_SAMPLE_RATE); outb(0x22c, 0xd3);
    outb(0x226, 1); /* Leave a partial reset pulse in the old lifetime. */
    app_softpc_machine_test_sb_close_status = LIB_STATUS_IO_ERROR;
    app_softpc_machine_test_sb_close_calls = 0;
    assert(app_softpc_machine_destroy(machine) == APP_SOFTPC_MACHINE_IO_ERROR);
    assert(app_softpc_machine_test_sb_close_calls == 1 && !app_softpc_machine_test_sb_midi_opened);
    assert(app_softpc_machine_test_sb_output_rate != 0);
    assert(app_softpc_machine_read_physical(machine, 0x20000, &value, 1) ==
        APP_SOFTPC_MACHINE_OK); /* Failed destruction retains the machine and RAM. */
    app_softpc_machine_test_sb_close_status = LIB_STATUS_OK;
    assert(SbTerminate()); assert(SbTerminate());
    assert(!bDspActive && app_softpc_machine_test_sb_output_rate == 0);
    assert(!app_softpc_machine_test_sb_midi_opened && Ios_in_adapter_table[0x330] == EMPTY_ADAPTOR);
    assert(Ios_out_adapter_table[0x331] == EMPTY_ADAPTOR);
    for (i = 0; i < sizeof(ports) / sizeof(ports[0]); ++i) {
        assert(Ios_in_adapter_table[ports[i]] == EMPTY_ADAPTOR);
        assert(Ios_out_adapter_table[ports[i]] == EMPTY_ADAPTOR);
    }
    assert(SbInitialize()); /* Teardown permits a new device lifetime. */
    assert(softpc_device_snapshot_capture_sb(&saved));
    assert(saved.mpu_mode == MPU_INTELLIGENT_MODE && saved.mpu_input == 0xff);
    inb(0x388, &value); assert(value == 6);
    outb(0x228, 4); outb(0x229, 3);
    assert(TimeConstant == 0xa6);
    inb(0x22a, &value); assert(value == 0xaa);
    outb(0x226, 0); /* Must not finish the old lifetime's pulse. */
    inb(0x22e, &value); assert(value == 0x7f);
    outb(0x22c, DSP_SET_SAMPLE_RATE); outb(0x22c, 0xd3);
    outb(0x226, 1);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    inb(0x388, &value); assert(value == 6);
    assert(TimeConstant == 0xa6);
    inb(0x22a, &value); assert(value == 0xaa);
    outb(0x226, 0);
    inb(0x22e, &value); assert(value == 0x7f);
    for (i = 0; i < sizeof(ports) / sizeof(ports[0]); ++i)
        assert(Ios_in_adapter_table[ports[i]] == SNDBLST_ADAPTER);
    app_softpc_machine_test_sb_midi_cancel_failure = LIB_STATUS_IO_ERROR;
    assert(SbGetStatus() == LIB_STATUS_IO_ERROR);
    assert(!SbInitialize()); /* Repeated admission cannot hide a host fault. */
    assert(app_softpc_machine_run(machine) == APP_SOFTPC_MACHINE_IO_ERROR);
    {
        lib_u32 before = app_softpc_machine_test_sb_midi_writes;
        app_softpc_machine_set_heartbeat(machine, 0);
        assert(!app_softpc_machine_test_sb_midi_opened); /* A fault must not bypass host stop/close. */
        app_softpc_machine_set_heartbeat(machine, 1);
        assert(app_softpc_machine_test_sb_midi_writes == before && !app_softpc_machine_test_sb_midi_opened);
        assert(SbGetStatus() == LIB_STATUS_IO_ERROR);
    }
    app_softpc_machine_test_sb_midi_cancel_failure = LIB_STATUS_OK;
    assert(SbTerminate());
    assert(SbInitialize());
    outb(0x331, MPU_PASSTHROUGH_MODE);
    app_softpc_machine_test_sb_midi_write_status = LIB_STATUS_IO_ERROR;
    outb(0x330, 0x90); outb(0x330, 60); outb(0x330, 100);
    assert(SbGetStatus() == LIB_STATUS_IO_ERROR);
    app_softpc_machine_set_heartbeat(machine, 0);
    assert(!app_softpc_machine_test_sb_midi_opened);
    app_softpc_machine_test_sb_midi_write_status = LIB_STATUS_OK;
    app_softpc_machine_set_heartbeat(machine, 1);
    assert(!app_softpc_machine_test_sb_midi_opened && SbGetStatus() == LIB_STATUS_IO_ERROR);
    assert(SbTerminate());
}

static void app_softpc_machine_test_verify_sb_deadline(unsigned expected, unsigned long delay);

static void app_softpc_machine_test_verify_sb_executor(app_softpc_machine *machine)
{
    unsigned fail, i;
    for (fail = 0; fail != 2; ++fail) {
        assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
        outb(0x0c, 0); app_softpc_machine_test_dma_word(2, 0x1000); app_softpc_machine_test_dma_word(3, 63);
        outb(0x83, 2); outb(0x0b, 0x49); outb(0x0a, 1);
        for (i = 0; i != 64; ++i) {
            lib_u8 value = (lib_u8)i;
            assert(app_softpc_machine_write_physical(machine, 0x21000 + i,
                &value, 1) == APP_SOFTPC_MACHINE_OK);
        }
        app_softpc_machine_test_sb_pcm_budget = 7;
        outb(0x22c, DSP_WRITE); outb(0x22c, 63); outb(0x22c, 0);
        assert(app_softpc_machine_test_sb_pcm_count == 7 && !bWriteBurstStarted);
        app_softpc_machine_test_sb_pcm_budget = 4096;
        if (fail) {
            app_softpc_machine_test_sb_pcm_status = LIB_STATUS_IO_ERROR;
            app_softpc_compat_platform_request_executor_wake();
            assert(app_softpc_machine_run(machine) == APP_SOFTPC_MACHINE_IO_ERROR);
            assert(DspGetStatus() == LIB_STATUS_IO_ERROR && app_softpc_machine_test_sb_pcm_count == 7);
            app_softpc_machine_test_sb_pcm_status = LIB_STATUS_OK;
        } else {
            softpc_device_sb_dsp_state sound;
            half_word reply;
            app_softpc_compat_platform_executor_event();
            assert(app_softpc_machine_test_sb_pcm_count == 64 && bWriteBurstStarted);
            assert(DspGetStatus() == LIB_STATUS_OK);
            for (i = 0; i != 64; ++i) assert(app_softpc_machine_test_sb_pcm_bytes[i] == i);
            assert(softpc_device_snapshot_capture_sb_dsp(&sound));
            app_softpc_machine_test_verify_sb_deadline(1, 0);
            /* Guest BIOS restart must retire the old completion before its
               quick-event queue is rebuilt, then attach the same DSP anew. */
            soft_reset = 1;
            reset();
            assert(app_softpc_compat_platform_executor_ready());
            assert(softpc_device_snapshot_capture_sb_dsp(&sound));
            app_softpc_machine_test_verify_sb_deadline(0, 0);
            assert(sound.DspTransferSize == 0);
            assert(!bDspActive && !bWriteBurstStarted);
            outb(0x226, 1); outb(0x226, 0);
            inb(0x22a, &reply); assert(reply == 0xaa);
            outb(0x22c, DSP_GET_VERSION);
            inb(0x22a, &reply); assert(reply == 2);
            inb(0x22a, &reply); assert(reply == 1);
        }
    }
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    assert(DspGetStatus() == LIB_STATUS_OK);
}

static void app_softpc_machine_test_verify_sb_machine_pause(app_softpc_machine *machine)
{
    unsigned partial, consumed, i;
    sys_addr before_address, after_address;
    word before_count, after_count;
    for (partial = 0; partial != 2; ++partial)
    for (consumed = 0; consumed != 3; ++consumed) {
        lib_u32 played = consumed == 0 ? 0 : consumed == 1 ? 3 : partial ? 7 : 64;
        lib_u64 epoch;
        assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
        outb(0x0c, 0); app_softpc_machine_test_dma_word(2, 0x1000); app_softpc_machine_test_dma_word(3, 63);
        outb(0x83, 2); outb(0x0b, 0x49); outb(0x0a, 1);
        for (i = 0; i != 64; ++i) {
            lib_u8 value = (lib_u8)i;
            assert(app_softpc_machine_write_physical(machine, 0x21000 + i,
                &value, 1) == APP_SOFTPC_MACHINE_OK);
        }
        app_softpc_machine_test_sb_pcm_budget = partial ? 7 : 64;
        outb(0x22c, DSP_WRITE); outb(0x22c, 63); outb(0x22c, 0);
        app_softpc_machine_test_sb_pcm_consumed = played;
        dma_enquire((half_word)SbDmaChannel, &before_address, &before_count);
        app_softpc_machine_set_heartbeat(machine, 0);
        assert(DspGetStatus() == LIB_STATUS_OK && !app_softpc_machine_test_sb_output_active);
        assert(app_softpc_machine_test_sb_pcm_count == 0 && !bWriteBurstStarted);
        epoch = app_softpc_machine_test_sb_pcm_epoch;
        app_softpc_machine_set_heartbeat(machine, 0);
        assert(app_softpc_machine_test_sb_pcm_epoch == epoch); /* Repeated park cannot discard twice. */
        app_softpc_machine_test_sb_pcm_budget = 4096;
        app_softpc_compat_platform_executor_event();
        assert(SbGetStatus() == LIB_STATUS_OK && app_softpc_machine_test_sb_pcm_count == 0 && !bWriteBurstStarted);
        assert(DspServiceTransfer() == LIB_STATUS_OK && app_softpc_machine_test_sb_pcm_count == 0);
        dma_enquire((half_word)SbDmaChannel, &after_address, &after_count);
        assert((after_address & 0xffff) == (before_address & 0xffff) && after_count == before_count);
        app_softpc_machine_set_heartbeat(machine, 1);
        assert(DspGetStatus() == LIB_STATUS_OK && app_softpc_machine_test_sb_output_active && bWriteBurstStarted);
        assert(app_softpc_machine_test_sb_pcm_count == 64 - played);
        for (i = 0; i < app_softpc_machine_test_sb_pcm_count; ++i) assert(app_softpc_machine_test_sb_pcm_bytes[i] == i + played);
        app_softpc_machine_set_heartbeat(machine, 1);
        assert(app_softpc_machine_test_sb_pcm_count == 64 - played);
        if (played < 64) {
            app_softpc_machine_test_sb_pcm_consumed = 2;
            app_softpc_machine_set_heartbeat(machine, 0);
            assert(DspGetStatus() == LIB_STATUS_OK && !app_softpc_machine_test_sb_output_active);
            played += 2;
            app_softpc_machine_set_heartbeat(machine, 1);
            assert(DspGetStatus() == LIB_STATUS_OK && app_softpc_machine_test_sb_pcm_count == 64 - played);
            for (i = 0; i < app_softpc_machine_test_sb_pcm_count; ++i) assert(app_softpc_machine_test_sb_pcm_bytes[i] == i + played);
        }
        dma_enquire((half_word)SbDmaChannel, &after_address, &after_count);
        assert((after_address & 0xffff) == (before_address & 0xffff) && after_count == before_count);
        /* Resumption did not complete DMA; only the existing deadline may. */
        dispatch_q_event();
        dma_enquire((half_word)SbDmaChannel, &after_address, &after_count);
        assert((after_address & 0xffff) == 0x1040 && after_count == 0xffff);
    }
    app_softpc_machine_test_sb_active_status = LIB_STATUS_IO_ERROR;
    app_softpc_machine_set_heartbeat(machine, 0);
    assert(DspGetStatus() == LIB_STATUS_IO_ERROR && app_softpc_machine_test_sb_output_active);
    app_softpc_machine_test_sb_active_status = LIB_STATUS_OK;
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
}

static void app_softpc_machine_test_sb_reset_ports(void)
{
    IU8 value;
    outb(0x226, 1); outb(0x226, 0);
    inb(0x22a, &value); assert(value == 0xaa);
}

static void app_softpc_machine_test_verify_sb_midi_framing(void)
{
    static const IU8 commands[] = {0x38, 0x34, 0x35, 0x36, 0x37};
    softpc_device_sb_dsp_state pending, actual, invalid;
    sys_addr before_address, after_address;
    word before_count, after_count;
    unsigned command, data;
    IU8 value;
    outb(0x0a, 5); /* No test payload may start an actual PCM transfer. */
    for (command = 0; command < sizeof(commands); ++command) {
        app_softpc_machine_test_sb_reset_ports();
        assert(host_DelayHwInterrupt(5, 0, 0xfffffffful));
        ica0_post(); ica_outb(0x21, 0xdf);
        dma_enquire((half_word)SbDmaChannel, &before_address, &before_count);
        lib_u32 midi = app_softpc_machine_test_sb_midi_writes, pcm = app_softpc_machine_test_sb_open_calls;
        outb(0x22c, commands[command]);
        outb(0x22c, DSP_GET_VERSION);
        inb(0x22e, &value); assert(value == 0x7f);
        app_softpc_machine_test_sb_reset_ports();
        outb(0x22c, commands[command]);
        assert(softpc_device_snapshot_capture_sb_dsp(&pending));
        assert(pending.DSPWriteState == (command ? 0x34 : 12));
        invalid = pending;
        for (unsigned code = 14; code <= 255; ++code) {
            if (code == 0x34) continue;
            invalid.DSPWriteState = (IU8)code;
            assert(!softpc_device_snapshot_restore_sb_dsp(&invalid));
        }
        assert(softpc_device_snapshot_capture_sb_dsp(&actual));
        assert(actual.DSPWriteState == pending.DSPWriteState);
        invalid.DSPWriteState = 13;
        assert(softpc_device_snapshot_restore_sb_dsp(&invalid));
        assert(softpc_device_snapshot_capture_sb_dsp(&actual));
        assert(actual.DSPWriteState == 0x34);
        assert(softpc_device_snapshot_restore_sb_dsp(&pending));
        /* Reset abandons either pending form; a valid command works again. */
        app_softpc_machine_test_sb_reset_ports();
        outb(0x22c, DSP_GET_VERSION);
        assert(app_softpc_machine_test_sb_read() == 2 && app_softpc_machine_test_sb_read() == 1 && app_softpc_machine_test_sb_status() == 0x7f);
        app_softpc_machine_test_sb_reset_ports();
        assert(softpc_device_snapshot_restore_sb_dsp(&pending));
        for (data = 0; data < 256; ++data) {
            if (!command && data) outb(0x22c, 0x38);
            outb(0x22c, (IU8)data);
            inb(0x22c, &value); assert(value == 0x7f);
            assert(softpc_device_snapshot_capture_sb_dsp(&actual));
            assert(actual.DSPWriteState == (command ? 0x34 : 1));
            assert(actual.DSPReadState == pending.DSPReadState && !actual.bHighSpeedMode);
            assert(actual.DspMode == pending.DspMode && actual.DspOutputRate == pending.DspOutputRate);
            assert(actual.TimeConstant == pending.TimeConstant && actual.SBBlockSize == pending.SBBlockSize);
            assert(actual.blockSize == pending.blockSize && actual.IdentByte == pending.IdentByte);
            assert(actual.ReservedRegister == pending.ReservedRegister &&
                actual.DspSpeakerEnabled == pending.DspSpeakerEnabled);
            assert(actual.bDspPaused == pending.bDspPaused && actual.bExitAuto == pending.bExitAuto);
            assert(actual.DspTransferSize == pending.DspTransferSize);
            app_softpc_machine_test_verify_sb_deadline(0, 0);
            assert(app_softpc_machine_test_sb_midi_writes == midi && app_softpc_machine_test_sb_open_calls == pcm);
            ica_outb(0x20, 0x0a); ica_inb(0x20, &value);
            assert(!(value & 0x20) && !(DelayIrqLine & (1ul << 5)));
            if (!command) {
                outb(0x22c, DSP_GET_VERSION);
                assert(app_softpc_machine_test_sb_read() == 2 && app_softpc_machine_test_sb_read() == 1 && app_softpc_machine_test_sb_status() == 0x7f);
            }
        }
        dma_enquire((half_word)SbDmaChannel, &after_address, &after_count);
        assert((after_address & 0xffff) == (before_address & 0xffff) && after_count == before_count);
        app_softpc_machine_test_sb_reset_ports();
        outb(0x22c, DSP_GET_VERSION);
        assert(app_softpc_machine_test_sb_read() == 2 && app_softpc_machine_test_sb_read() == 1 && app_softpc_machine_test_sb_status() == 0x7f);
    }
}

static void app_softpc_machine_test_verify_sb_command_dma(void)
{
    static const struct { unsigned address, incremented, decremented; } edges[] = {
        { 0x1000, 0x1003, 0x0ffd },
        { 0xfffe, 0x0001, 0xfffb },
        { 0x0001, 0x0004, 0xfffe }
    };
    unsigned automatic, decrement, edge;
    sys_addr info_address;
    word info_count;
    unsigned char observed;
    for (automatic = 0; automatic != 2; ++automatic)
    for (decrement = 0; decrement != 2; ++decrement)
    for (edge = 0; edge != sizeof(edges) / sizeof(edges[0]); ++edge) {
        outb(0x0c, 0); app_softpc_machine_test_dma_word(2, edges[edge].address); app_softpc_machine_test_dma_word(3, 2);
        outb(0x83, 2); outb(0x0b, (half_word)(0x49 | decrement * 0x20));
        DspWrite(automatic ? DSP_SET_BLOCK_SIZE : DSP_WRITE);
        DspWrite(2); DspWrite(0);
        if (automatic) DspWrite(DSP_WRITE_AUTO);
        dma_enquire((half_word)SbDmaChannel, &info_address, &info_count);
        assert((info_address & 0xffff) == (decrement ? edges[edge].decremented : edges[edge].incremented));
        assert(info_count == 0xffff && (info_address >> 16) == 2);
        assert(dmaGetAdaptor()->controller[0].status.all & 2);
        assert(!bDspActive);
        app_softpc_machine_test_verify_sb_interrupt(1);
    }
    /* XP's one-byte probe raises IRQ without advancing the DMA registers. */
    outb(0x83, 0);
    outb(0x0c, 0); app_softpc_machine_test_dma_word(2, 0x1000); app_softpc_machine_test_dma_word(3, 2);
    DspWrite(DSP_WRITE); DspWrite(0); DspWrite(0);
    dma_enquire((half_word)SbDmaChannel, &info_address, &info_count);
    assert((info_address & 0xffff) == 0x1000 && info_count == 2);
    app_softpc_machine_test_verify_sb_interrupt(1);
    outb(0x83, 0x22);
    DspWrite(DSP_READ); DspWrite(1); DspWrite(0);
    c_sas_PRS(0x221000, &observed, 1);
    assert(observed == 0x80);
    app_softpc_machine_test_verify_sb_interrupt(1);
    for (edge = 0; edge != 2; ++edge)
    for (decrement = 0; decrement != 2; ++decrement) {
        IU16 start = edge ? (decrement ? 0 : 0xffff) : 0x1000;
        sys_addr page = edge ? 0x220000 : 0;
        outb(0x83, (half_word)(page >> 16));
        outb(0x0c, 0); app_softpc_machine_test_dma_word(2, start); app_softpc_machine_test_dma_word(3, 2);
        outb(0x0b, (half_word)(0x49 | decrement * 0x20));
        DspWrite(DSP_TABLE_MUNGE); DspWrite(0);
        DspWrite(DSP_TABLE_MUNGE); DspWrite(0);
        c_sas_PRS(page + start, &observed, 1);
        assert(observed == 0x20);
        c_sas_PRS(page + (IU16)(start + (decrement ? -1 : 1)), &observed, 1);
        assert(observed == 0xc5);
        dma_enquire((half_word)SbDmaChannel, &info_address, &info_count);
        assert(info_address == page + (IU16)(start + (decrement ? -2 : 2)) && info_count == 0);
    }
    outb(0x83, 0);
}

static void app_softpc_machine_test_verify_sb_commands(void)
{
    unsigned i;
    SbDmaChannel = 1;
    PrepareWaveInitialization();
    ica0_post();
    ica_outb(0x21, 0xdf);
    GenerateInterrupt(0);
    app_softpc_machine_test_verify_sb_interrupt(0);
    assert(app_softpc_machine_test_sb_status() == 0xff && app_softpc_machine_test_sb_read() == 0xaa);
    assert(app_softpc_machine_test_sb_status() == 0x7f && app_softpc_machine_test_sb_read() == 0xff);
    DspResetWrite(0);
    assert(app_softpc_machine_test_sb_status() == 0x7f);
    DspResetWrite(1); DspResetWrite(2);
    assert(app_softpc_machine_test_sb_status() == 0x7f);
    DspResetWrite(0);
    assert(!bDspActive && app_softpc_machine_test_sb_output_rate == 0);
    assert(app_softpc_machine_test_sb_status() == 0xff && app_softpc_machine_test_sb_read() == 0xaa && app_softpc_machine_test_sb_status() == 0x7f);
    DspWrite(DSP_GET_VERSION);
    assert(app_softpc_machine_test_sb_status() == 0xff && app_softpc_machine_test_sb_read() == 2 && app_softpc_machine_test_sb_status() == 0xff);
    assert(app_softpc_machine_test_sb_read() == 1 && app_softpc_machine_test_sb_status() == 0x7f && app_softpc_machine_test_sb_read() == 0xff);
    for (i = 0x30; i <= 0x33; ++i) {
        DspWrite((IU8)i);
        assert(app_softpc_machine_test_sb_status() == 0x7f);
        DspWrite(DSP_GET_VERSION); /* Unsupported input has no outgoing payload. */
        assert(app_softpc_machine_test_sb_read() == 2 && app_softpc_machine_test_sb_read() == 1 && app_softpc_machine_test_sb_status() == 0x7f);
    }
    DspWrite(0x39);
    DspWrite(DSP_GET_VERSION);
    assert(app_softpc_machine_test_sb_read() == 2 && app_softpc_machine_test_sb_read() == 1 && app_softpc_machine_test_sb_status() == 0x7f);
    app_softpc_machine_test_verify_sb_midi_framing();
    for (i = 0; i != 256; ++i) {
        DspWrite(DSP_CARD_IDENTIFY); DspWrite((IU8)i);
        assert(app_softpc_machine_test_sb_status() == 0xff && app_softpc_machine_test_sb_read() == (IU8)~i && app_softpc_machine_test_sb_status() == 0x7f);
        DspWrite(DSP_LOAD_RES_REG); DspWrite((IU8)i); DspWrite(DSP_READ_RES_REG);
        assert(app_softpc_machine_test_sb_read() == i);
    }
    DspWrite(DSP_SET_SAMPLE_RATE); DspWrite(0xa5);
    assert(TimeConstant == 0xa5 && GetSamplingRate() == 11025);
    DspWrite(DSP_SET_BLOCK_SIZE); DspWrite(0x34); DspWrite(0x12);
    assert(SBBlockSize == 0x1234);
    outb(0x0a, 5); /* Dispatch test: masked DMA does not submit a block. */
    DspWrite(DSP_WRITE_AUTO);
    assert(bDspActive);
    DspWrite(DSP_WRITE); DspWrite(0x21); DspWrite(0);
    assert(bDspActive && SBBlockSize == 0x21);
    DspWrite(DSP_WRITE_HS_AUTO);
    assert(bDspActive && bHighSpeedMode);
    DspResetWrite(1); DspResetWrite(0);
    assert(bDspActive && !bHighSpeedMode);
    assert(TimeConstant == 0xffff && app_softpc_machine_test_sb_output_rate == 11025);
    assert(SBBlockSize == 0x7ff && app_softpc_machine_test_sb_read() == 0xaa);
    {
        softpc_device_sb_dsp_state idle;
        DspWrite(DSP_STOP_AUTO);
        assert(softpc_device_snapshot_capture_sb_dsp(&idle));
        assert(!idle.DspTransferSize && idle.DspOutputRate == 11025);
        StopDspTransfer(TRUE);
        assert(softpc_device_snapshot_restore_sb_dsp(&idle));
        DspSetRunning(TRUE);
        DspWrite(DSP_WRITE_AUTO);
        assert(bExitAuto);
    }
    DspWrite(DSP_WRITE_HS);
    assert(bDspActive && bHighSpeedMode);
    DspResetWrite(1); DspResetWrite(0); (void)app_softpc_machine_test_sb_read();
    DspResetWrite(1); DspResetWrite(0); (void)app_softpc_machine_test_sb_read();
    assert(!bDspActive && app_softpc_machine_test_sb_output_rate == 0 && TimeConstant == 0xa6);
    for (i = 0; i != 2; ++i) {
        app_softpc_machine_test_sb_start(31, i);
        DspWrite(DSP_PAUSE_DMA); assert(bDspPaused);
        DspWrite(DSP_PAUSE_DMA); assert(bDspPaused);
        DspWrite(DSP_CONTINUE_DMA); assert(!bDspPaused);
        DspWrite(DSP_CONTINUE_DMA); assert(!bDspPaused);
        DspWrite(DSP_PAUSE_DMA);
        DspResetWrite(1); DspResetWrite(0); (void)app_softpc_machine_test_sb_read();
        assert(!bDspPaused && !bDspActive);
    }
    {
        lib_u32 calls = app_softpc_machine_test_sb_gain_calls;
        DspWrite(DSP_SPEAKER_ON); DspWrite(DSP_SPEAKER_OFF);
        assert(app_softpc_machine_test_sb_gain_calls == calls); /* Closed output receives no gain writes. */
    }
    DspWrite(DSP_STOP_AUTO); assert(bExitAuto);
    DspWrite(DSP_GENERATE_INT); app_softpc_machine_test_verify_sb_interrupt(1);
    DspWrite(0xff); assert(app_softpc_machine_test_sb_status() == 0x7f && !bDspActive);
    app_softpc_machine_test_verify_sb_command_dma();
}

static int app_softpc_machine_test_sb_test_encode_event(Q_CALLBACK_FN callback, unsigned long *id)
{
    extern Q_CALLBACK_FN const softpc_event_sb_completion;
    assert(callback != NULL);
    *id = callback == softpc_event_sb_completion;
    return 1;
}

static void app_softpc_machine_test_verify_sb_deadline(unsigned expected, unsigned long delay)
{
    Q_EVENT_SNAPSHOT_STATE state;
    Q_EVENT_SNAPSHOT_ENTRY quick[32], tick[32];
    unsigned long i, matches = 0;
    q_event_snapshot_capture(&state, quick, tick, app_softpc_machine_test_sb_test_encode_event);
    for (i = 0; i < state.quick_entries; ++i)
        if (quick[i].callback_id && (!delay || quick[i].original_time == delay)) ++matches;
    assert(matches == expected);
}

static void app_softpc_machine_test_verify_sb_completion(void)
{
    unsigned direction, automatic, scenario, i;
    sys_addr actual_address;
    word actual_count;
    StopDspTransfer(TRUE);
    for (direction = 0; direction != 2; ++direction)
    for (automatic = 0; automatic != 2; ++automatic)
    for (scenario = 0; scenario != 8; ++scenario) {
        ica0_post(); ica_outb(0x21, 0xdf);
        outb(0x0c, 0); app_softpc_machine_test_dma_word(2, 0x1000); app_softpc_machine_test_dma_word(3, 0x400);
        outb(0x83, 2); outb(0x0b, (half_word)(0x49 | direction * 0x20 | automatic * 0x10));
        outb(0x0a, 1);
        StopDspTransfer(TRUE); TimeConstant = 0xa6;
        app_softpc_machine_test_sb_pcm_consumed = 0; app_softpc_machine_test_sb_pcm_budget = 0;
        app_softpc_machine_test_sb_start(0x400, 0);
        assert(DspGetStatus() == LIB_STATUS_OK && app_softpc_machine_test_sb_pcm_count == 0);
        app_softpc_machine_test_verify_sb_deadline(0, 93000);
        /* Prior submitted audio can straddle the 32-bit counter boundary. */
        app_softpc_machine_test_sb_pcm_prior = direction ? 0x100000007ull : 0;
        app_softpc_machine_test_sb_pcm_budget = 13;
        assert(DspServiceTransfer() == LIB_STATUS_OK && !bWriteBurstStarted);
        app_softpc_machine_test_verify_sb_deadline(0, 93000);
        if (direction) {
            softpc_device_sb_dsp_state partial;
            app_softpc_machine_test_sb_pcm_consumed = app_softpc_machine_test_sb_pcm_prior - 7;
            assert(softpc_device_snapshot_capture_sb_dsp(&partial));
            assert(partial.DspTransferConsumed == 0);
            app_softpc_machine_test_sb_pcm_consumed = app_softpc_machine_test_sb_pcm_prior + 3;
            assert(softpc_device_snapshot_capture_sb_dsp(&partial));
            assert(partial.DspTransferConsumed == 3);
        }
        app_softpc_machine_test_sb_pcm_budget = 1025;
        if (scenario == 6) {
            /* Last enqueue succeeds, then the output worker reports failure. */
            app_softpc_machine_test_sb_progress_status = LIB_STATUS_IO_ERROR;
            assert(DspServiceTransfer() == LIB_STATUS_IO_ERROR);
            assert(app_softpc_machine_test_sb_pcm_count == 1025);
            app_softpc_machine_test_verify_sb_deadline(0, 93000);
            app_softpc_machine_test_sb_progress_status = LIB_STATUS_OK;
            app_softpc_machine_test_sb_pcm_prior = app_softpc_machine_test_sb_pcm_consumed = 0;
            StopDspTransfer(TRUE);
            continue;
        }
        bHighSpeedMode = TRUE;
        assert(DspServiceTransfer() == LIB_STATUS_OK && bWriteBurstStarted && !bHighSpeedMode);
        DspWrite(DSP_PAUSE_DMA); assert(bDspPaused);
        DspWrite(DSP_CONTINUE_DMA); assert(!bDspPaused);
        app_softpc_machine_test_verify_sb_deadline(1, 93000);
        assert(DspServiceTransfer() == LIB_STATUS_OK && app_softpc_machine_test_sb_pcm_count == 1025);
        app_softpc_machine_test_verify_sb_deadline(1, 93000); /* Servicing a live deadline must not recapture. */
        dma_enquire((half_word)SbDmaChannel, &actual_address, &actual_count);
        assert((actual_address & 0xffff) == 0x1000 && actual_count == 0x400);
        assert(!(ica_scan_irr(ICA_MASTER) & 0x80));
        if (scenario == 1 || scenario == 2) {
            SbGetDMAPosition();
            for (i = 0; i != (scenario == 2 ? 9u : 1u); ++i) {
                dispatch_q_event();
                assert(!(ica_scan_irr(ICA_MASTER) & 0x80));
            }
            if (scenario == 1) app_softpc_machine_test_sb_pcm_consumed = app_softpc_machine_test_sb_pcm_prior + (direction ? 1021 : 1025);
        }
        if (scenario == 3) {
            softpc_device_sb_dsp_state paused;
            lib_u64 epoch = app_softpc_machine_test_sb_pcm_epoch;
            app_softpc_machine_test_sb_pcm_consumed = app_softpc_machine_test_sb_pcm_prior + 221;
            app_softpc_machine_test_sb_progress_status = LIB_STATUS_IO_ERROR; /* No pre-stop progress query. */
            DspSetRunning(FALSE);
            app_softpc_machine_test_sb_progress_status = LIB_STATUS_OK;
            assert(softpc_device_snapshot_capture_sb_dsp(&paused));
            assert(paused.DspTransferConsumed == 221);
            assert(app_softpc_machine_test_sb_pcm_epoch == epoch + 1 && !app_softpc_machine_test_sb_output_active && !app_softpc_machine_test_sb_pcm_count);
            app_softpc_machine_test_verify_sb_deadline(0, 93000);
        }
        if (scenario == 7) {
            app_softpc_machine_test_sb_active_status = LIB_STATUS_IO_ERROR;
            DspSetRunning(FALSE);
            app_softpc_machine_test_sb_active_status = LIB_STATUS_OK;
            assert(DspGetStatus() == LIB_STATUS_IO_ERROR && app_softpc_machine_test_sb_output_active);
            app_softpc_machine_test_verify_sb_deadline(1, 93000);
        }
        if (scenario == 4) app_softpc_machine_test_sb_progress_status = LIB_STATUS_IO_ERROR;
        if (scenario == 5) StopDspTransfer(TRUE);
        dispatch_q_event();
        if (scenario >= 3) {
            assert(!(ica_scan_irr(ICA_MASTER) & 0x80));
            dma_enquire((half_word)SbDmaChannel, &actual_address, &actual_count);
            assert((actual_address & 0xffff) == 0x1000 && actual_count == 0x400);
            assert(DspServiceTransfer() == (scenario == 4 || scenario == 7 ? LIB_STATUS_IO_ERROR : LIB_STATUS_OK));
        } else {
            dma_enquire((half_word)SbDmaChannel, &actual_address, &actual_count);
            assert((actual_address >> 16) == 2);
            assert((actual_address & 0xffff) == (automatic ? 0x1000 : direction ? 0x0bff : 0x1401));
            assert(actual_count == (automatic ? 0x400 : 0xffff));
            assert(dmaGetAdaptor()->controller[0].status.all & 2);
            assert(!SbAnswerDMAPosition && !bWriteBurstStarted);
            app_softpc_machine_test_verify_sb_interrupt(0);
            assert(DspServiceTransfer() == LIB_STATUS_OK);
            assert(app_softpc_machine_test_sb_pcm_count == 1025); /* Completion cannot queue the block again. */
            if (scenario == 2) {
                lib_u64 epoch = app_softpc_machine_test_sb_pcm_epoch;
                outb(0x0c, 0); app_softpc_machine_test_dma_word(2, 0x1000); app_softpc_machine_test_dma_word(3, 0x400);
                outb(0x0a, 1);
                app_softpc_machine_test_sb_pcm_budget = 1025;
                app_softpc_machine_test_sb_start(0x400, automatic);
                assert(app_softpc_machine_test_sb_pcm_count == 1025 && app_softpc_machine_test_sb_pcm_epoch == epoch + 1);
            }
        }
        app_softpc_machine_test_sb_pcm_prior = app_softpc_machine_test_sb_pcm_consumed = 0;
        app_softpc_machine_test_sb_progress_status = LIB_STATUS_OK;
        StopDspTransfer(TRUE);
    }
    /* Win95 and Me use 1376-frame auto-init blocks at 22050 Hz. */
    ica0_post(); ica_outb(0x21, 0xdf);
    outb(0x0c, 0); app_softpc_machine_test_dma_word(2, 0x1000); app_softpc_machine_test_dma_word(3, 1375);
    outb(0x0b, 0x59); outb(0x0a, 1);
    TimeConstant = 0xd3; app_softpc_machine_test_sb_pcm_budget = 1376;
    app_softpc_machine_test_sb_start(1375, 1);
    assert(app_softpc_machine_test_sb_output_rate == 22050 && app_softpc_machine_test_sb_pcm_count == 1376);
    app_softpc_machine_test_verify_sb_deadline(0, 0);
    app_softpc_machine_test_sb_progress_to(442);
    assert(bWriteBurstStarted && !(ica_scan_irr(ICA_MASTER) & 0x80));
    DspWrite(DSP_PAUSE_DMA);
    app_softpc_machine_test_sb_progress_to(441);
    assert(!bWriteBurstStarted);
    app_softpc_machine_test_verify_sb_interrupt(0);
    app_softpc_machine_test_sb_progress_to(0);
    assert(app_softpc_machine_test_sb_pcm_count == 1376 && !(ica_scan_irr(ICA_MASTER) & 0x80));
    StopDspTransfer(TRUE);
    {
        softpc_device_sb_dsp_state state;
        ica0_post(); ica_outb(0x21, 0xdf);
        outb(0x0c, 0); app_softpc_machine_test_dma_word(2, 0x1000); app_softpc_machine_test_dma_word(3, 511);
        outb(0x0b, 0x59); outb(0x0a, 1);
        TimeConstant = 0xa6; app_softpc_machine_test_sb_pcm_budget = 2048;
        app_softpc_machine_test_sb_start(511, 1);
        DspWrite(DSP_STOP_AUTO);
        app_softpc_machine_test_sb_progress_to(0); app_softpc_machine_test_verify_sb_interrupt(0);
        /* Final auto block stays on the auto deadline after hook removal. */
        app_softpc_machine_test_verify_sb_deadline(1, 53000);
        assert(softpc_device_snapshot_capture_sb_dsp(&state));
        StopDspTransfer(TRUE);
        assert(softpc_device_snapshot_restore_sb_dsp(&state));
        DspSetRunning(TRUE);
        app_softpc_machine_test_verify_sb_deadline(1, 53000);
        StopDspTransfer(TRUE);
    }
    assert(!bDspActive);
}

static void app_softpc_machine_test_verify_sb_dma_read_ports(void)
{
    unsigned channel, decrement, count, paused;
    half_word low, high;
    for (channel = 0; channel < 4; ++channel)
    for (paused = 0; paused != 2; ++paused)
    for (decrement = 0; decrement != 2; ++decrement)
    for (count = 0; count != 2; ++count) {
        io_addr port = (io_addr)(channel * 2 + count);
        SbDmaChannel = (IU16)channel;
        PrepareWaveInitialization();
        outb(0x0c, 0); app_softpc_machine_test_dma_word((io_addr)(channel * 2), 0x12f0);
        app_softpc_machine_test_dma_word((io_addr)(channel * 2 + 1), 0x1000);
        outb(0x0b, (half_word)(0x48 | channel | decrement * 0x20));
        outb(0x0a, (half_word)SbDmaChannel);
        TimeConstant = 0xa6;
        DspNumberDmaQueries = 0;
        app_softpc_machine_test_sb_pcm_budget = 1025;
        app_softpc_machine_test_sb_start(0x400, 0);
        assert(bDspActive && SbAnswerDMAPosition && bWriteBurstStarted);
        outb(0x0c, 0);
        if (paused) DspWrite(DSP_PAUSE_DMA);
        inb(port, &low);
        assert(DspNumberDmaQueries == 1);
        inb(port, &high);
        assert(DspNumberDmaQueries == 1);
        if (paused) {
            assert(bDspPaused);
            DspWrite(DSP_CONTINUE_DMA);
        }
        assert(((unsigned)high * 256 + low) ==
            (count ? 0x0fc0u : decrement ? 0x12b0u : 0x1330u));
        /* Other channels and the word-wide controller must not sample SB. */
        for (io_addr other = 0; other < 8; ++other) {
            if (other / 2 == channel) continue;
            outb(0x0c, 0); inb(other, &low); inb(other, &high);
        }
        outb(0xd8, 0); inb(0xc4, &low); inb(0xc4, &high);
        assert(DspNumberDmaQueries == 1);
        StopDspTransfer(TRUE);
        outb(0x0c, 0); inb(port, &low); inb(port, &high);
        assert(DspNumberDmaQueries == 1);
    }
}

static void app_softpc_machine_test_verify_sb_position(void)
{
    unsigned decrement, small, automatic, i;
    sys_addr actual_address;
    word actual_count;
    SbDmaChannel = 1;
    PrepareWaveInitialization();
    StopDspTransfer(TRUE);
    TimeConstant = 0xa6;
    outb(0x0c, 0); app_softpc_machine_test_dma_word(2, 0x1234); app_softpc_machine_test_dma_word(3, 0x1000);
    outb(0x83, 2); outb(0x0b, 0x59);
    outb(0x0a, 5);
    app_softpc_machine_test_sb_pcm_budget = 1025;
    DspNumberDmaQueries = 0;
    app_softpc_machine_test_sb_start(0x400, 1);
    SbGetDMAPosition();
    assert(DspNumberDmaQueries == 0 && !bWriteBurstStarted);
    DspWrite(DSP_SET_BLOCK_SIZE); DspWrite(0xff); DspWrite(0);
    outb(0x0a, 1);
    ica0_post(); ica_outb(0x21, 0xdf);
    DspWrite(DSP_GENERATE_INT);
    app_softpc_machine_test_verify_sb_interrupt(1);
    SbGetDMAPosition();
    dma_enquire(1, &actual_address, &actual_count);
    assert(actual_address == 0x21234 && actual_count == 0x1000);
    assert(DspNumberDmaQueries == 0 && bWriteBurstStarted);
    StopDspTransfer(TRUE);
    /* A 1376-byte auto-init block after two queries uses the maximum step.
       Repeated low/high count reads must stop eight bytes short of SBBlockSize. */
    TimeConstant = 0xa6;
    DspNumberDmaQueries = 2;
    app_softpc_machine_test_sb_pcm_budget = 1376;
    app_softpc_machine_test_sb_start(1375, 1);
    assert(DspVirtualInc == 512);
    outb(0x0c, 0);
    for (i = 0; i < 64; ++i) {
        half_word low, high;
        inb(3, &low);
        inb(3, &high);
        assert((high * 256u + low) == 0x1000u - (i < 2 ? (i + 1) * 512u : 1367u));
    }
    assert(DspNumberDmaQueries == 64 && DspVirtualInc == 2);
    StopDspTransfer(TRUE);
    for (decrement = 0; decrement != 2; ++decrement)
    for (small = 0; small != 2; ++small)
    for (automatic = 0; automatic != 2; ++automatic) {
        IU16 start = decrement ? 0x0010 : 0xfff0;
        outb(0x0c, 0); app_softpc_machine_test_dma_word(2, start); app_softpc_machine_test_dma_word(3, 0x1000);
        outb(0x83, 2); outb(0x0b, (half_word)(0x49 | decrement * 0x20));
        outb(0x0a, (half_word)SbDmaChannel);
        StopDspTransfer(TRUE); TimeConstant = 0xa6;
        DspNumberDmaQueries = 0;
        app_softpc_machine_test_sb_pcm_budget = 256;
        app_softpc_machine_test_sb_start(0xff, automatic);
        assert(bWriteBurstStarted && !SbAnswerDMAPosition);
        SbGetDMAPosition();
        assert(DspNumberDmaQueries == 0);
        app_softpc_machine_test_sb_pcm_budget = 7;
        app_softpc_machine_test_sb_start(small ? 0x100 : 0x400, automatic);
        assert(SbAnswerDMAPosition && !bWriteBurstStarted);
        {
            softpc_device_sb_dsp_state state;
            assert(softpc_device_snapshot_capture_sb_dsp(&state));
            StopDspTransfer(TRUE);
            assert(softpc_device_snapshot_restore_sb_dsp(&state));
            DspSetRunning(TRUE);
        }
        SbGetDMAPosition();
        assert(DspNumberDmaQueries == 0);
        dma_enquire((half_word)SbDmaChannel, &actual_address, &actual_count);
        assert((actual_address & 0xffff) == start && actual_count == 0x1000);
        app_softpc_machine_test_sb_pcm_budget = 1025;
        assert(DspServiceTransfer() == LIB_STATUS_OK && bWriteBurstStarted);
        SbGetDMAPosition();
        SbGetDMAPosition();
        dma_enquire((half_word)SbDmaChannel, &actual_address, &actual_count);
        assert(actual_address == (small ? (decrement ? 0x2fff0 : 0x20010)
                                       : (decrement ? 0x2ff90 : 0x20070)));
        assert(actual_count == (small ? 0x0fe0 : 0x0f80));
        if (small) {
            softpc_device_sb_dsp_state state;
            assert(softpc_device_snapshot_capture_sb_dsp(&state));
            SbGetDMAPosition();
            StopDspTransfer(TRUE);
            assert(softpc_device_snapshot_restore_sb_dsp(&state));
            app_softpc_machine_test_sb_pcm_budget = 1025;
            DspSetRunning(TRUE);
        }
        for (i = 2; i != 100; ++i) SbGetDMAPosition();
        assert(DspNumberDmaQueries == 100);
        dma_enquire((half_word)SbDmaChannel, &actual_address, &actual_count);
        assert((actual_address >> 16) == 2);
        if (small) {
            assert((actual_address & 0xffff) == (decrement ? 0xff60 : 0x00a0));
            assert(actual_count == 0x0f50 && DspVirtualInc == 16);
            assert(PreviousWaveOutPos == 0);
        } else {
            assert((actual_address & 0xffff) == (decrement ? 0xfc18 : 0x03e8));
            assert(actual_count == 0x0c08 && DspVirtualInc == 2);
            assert(PreviousWaveOutPos == (automatic ? 0u : 100u));
        }
    }
    StopDspTransfer(TRUE);
}

static void app_softpc_machine_test_verify_sb_dma(void)
{
    static const struct { IU32 constant, rate, stored; } rates[] = {
        { 0, 3921, 1 }, { 1, 3921, 1 }, { 0x80, 7812, 0x80 },
        { 0x82, 8000, 0x82 }, { 0x83, 8000, 0x83 }, { 0x84, 8000, 0x84 },
        { 0xa5, 11025, 0xa5 }, { 0xa6, 11025, 0xa6 },
        { 0xd2, 22050, 0xd2 }, { 0xd3, 22050, 0xd3 },
        { 0xe9, 44100, 0xe9 }, { 0xea, 44100, 0xea }, { 0xff, 44100, 0xea }
    };
    unsigned i, channel, automatic, decrement;
    sys_addr info_address;
    word info_count;
    half_word status;
    for (i = 0; i != sizeof(rates) / sizeof(rates[0]); ++i) {
        TimeConstant = rates[i].constant;
        assert(GetSamplingRate() == rates[i].rate && TimeConstant == rates[i].stored);
    }
    for (channel = 1; channel <= 3; channel += 2)
    for (automatic = 0; automatic != 2; ++automatic)
    for (decrement = 0; decrement != 2; ++decrement) {
        StopDspTransfer(TRUE); TimeConstant = 0xa6;
        SbDmaChannel = (IU16)channel;
        PrepareWaveInitialization();
        outb(0x0c, 0);
        app_softpc_machine_test_dma_word((io_addr)(channel * 2), 0x9234);
        app_softpc_machine_test_dma_word((io_addr)(channel * 2 + 1), 31);
        outb(channel == 1 ? 0x83 : 0x82, 0xab);
        outb(0x0b, (half_word)(0x48 | channel | automatic * 0x10 | decrement * 0x20));
        outb(0x0a, (half_word)(4 | channel));
        for (i = 0; i != 32; ++i) {
            IU8 sample = (IU8)(i + 17);
            c_sas_PWS(0xab0000u + (decrement ? 0x9234 - i : 0x9234 + i), &sample, 1);
        }
        app_softpc_machine_test_sb_pcm_budget = 32;
        app_softpc_machine_test_sb_start(31, 0);
        assert(DspGetStatus() == LIB_STATUS_OK && app_softpc_machine_test_sb_pcm_count == 0);
        outb(0x0a, (half_word)channel);
        app_softpc_machine_test_sb_start(31, 0);
        assert(DspGetStatus() == LIB_STATUS_OK && app_softpc_machine_test_sb_pcm_count == 32);
        for (i = 0; i != 32; ++i) assert(app_softpc_machine_test_sb_pcm_bytes[i] == i + 17);
        dispatch_q_event();
        dma_enquire((half_word)channel, &info_address, &info_count);
        assert(info_address == (automatic ? 0xab9234u : decrement ? 0xab9214u : 0xab9254u));
        assert(info_count == (automatic ? 31 : 0xffff));
        inb(0x08, &status);
        assert((status & (0x11u << channel)) == (0x11u << channel));
        inb(0x08, &status);
        assert(!(status & (1u << channel))); /* Native status read consumes TC. */
    }
    StopDspTransfer(TRUE);
    SbDmaChannel = 1;
    PrepareWaveInitialization();
    app_softpc_machine_test_verify_sb_position();
    app_softpc_machine_test_verify_sb_dma_read_ports();
}

static void app_softpc_machine_test_verify_dma_transfers(app_softpc_machine *machine)
{
    static unsigned char original[0x20000], actual[0x20000], expected[0x20000];
    static const IU16 starts[] = { 0x2100, 0, 1, 0xffff, 0xfffe };
    unsigned controller, decrement, type, start, index;

    for (controller = 0; controller != 2; ++controller)
    for (decrement = 0; decrement != (controller ? 1 : 2); ++decrement)
    for (type = 0; type != 3; ++type)
    for (start = 0; start != sizeof(starts) / sizeof(starts[0]); ++start) {
        const unsigned unit = controller ? 2 : 1;
        const unsigned bytes = 0x10000 * unit;
        const half_word channel = controller ? 5 : 1;
        unsigned char guarded[24], wanted[24];
        sys_addr address;
        word count;
        IU16 offset = starts[start];
        unsigned transfer, lane;

        for (index = 0; index != bytes; ++index)
            original[index] = (unsigned char)(index ^ (index >> 8) ^ 0x5a);
        lib_memory_copy(expected, original, bytes);
        lib_memory_set(guarded, 0xa5, sizeof(guarded));
        for (index = 0; index != 4 * unit; ++index)
            guarded[8 + index] = (unsigned char)(index + 0x31);
        lib_memory_copy(wanted, guarded, sizeof(wanted));
        for (transfer = 0; transfer != 4; ++transfer) {
            for (lane = 0; lane != unit; ++lane) {
                unsigned position = (unsigned)offset * unit + lane;
                if (type == DMA_WRITE_TRANSFER)
                    expected[position] = guarded[8 + transfer * unit + lane];
                if (type == DMA_READ_TRANSFER)
                    wanted[8 + transfer * unit + lane] = original[position];
            }
            offset = (IU16)(decrement ? offset - 1 : offset + 1);
        }
        assert(app_softpc_machine_write_physical(machine, 0x40000,
            original, bytes) == APP_SOFTPC_MACHINE_OK);
        dma_post();
        outb(controller ? 0xd8 : 0x0c, 0);
        app_softpc_machine_test_dma_word(controller ? 0xc4 : 0x02, starts[start]);
        app_softpc_machine_test_dma_word(controller ? 0xc6 : 0x03, 3);
        /* Word channels ignore page bit zero; both cases address bank 4. */
        outb(controller ? 0x8b : 0x83, controller ? 5 : 4);
        outb(controller ? 0xd6 : 0x0b,
            (half_word)(0x41 | (type << 2) | (decrement << 5)));
        outb(controller ? 0xd4 : 0x0a, 1);
        /* Zero length and a disabled controller must not touch either side. */
        assert(dma_request(channel, (char *)guarded + 8, 0) == TRUE);
        outb(controller ? 0xd0 : 0x08, 4);
        assert(dma_request(channel, (char *)guarded + 8, 4) == TRUE);
        outb(controller ? 0xd0 : 0x08, 0);
        dma_enquire(channel, &address, &count);
        assert(address == 0x40000 + (unsigned)starts[start] * unit);
        assert(count == 3);
        for (index = 0; index != sizeof(guarded); ++index)
            assert(guarded[index] == (index >= 8 && index < 8 + 4 * unit ?
                (unsigned char)(index - 8 + 0x31) : 0xa5));
        /* Split the device request too: partial progress, then terminal count. */
        assert(dma_request(channel, (char *)guarded + 8, 1) == TRUE);
        assert(dma_request(channel, (char *)guarded + 8 + unit, 3) == FALSE);
        for (index = 0; index != sizeof(guarded); ++index)
            assert(guarded[index] == wanted[index]);
        assert(app_softpc_machine_read_physical(machine, 0x40000,
            actual, bytes) == APP_SOFTPC_MACHINE_OK);
        for (index = 0; index != bytes; ++index)
            assert(actual[index] == expected[index]);
        dma_enquire(channel, &address, &count);
        assert(address == 0x40000 + (unsigned)offset * unit);
        assert(count == 0xffff);
        /* Reading status acknowledges TC; the automatically masked channel
           must leave the complete guarded buffer unchanged on another call. */
        {
            half_word status;
            inb(controller ? 0xd0 : 0x08, &status);
            assert((status & 2) != 0);
            inb(controller ? 0xd0 : 0x08, &status);
            assert((status & 2) == 0);
        }
        assert(dma_request(channel, (char *)guarded + 8, 4) == TRUE);
        for (index = 0; index != sizeof(guarded); ++index)
            assert(guarded[index] == wanted[index]);
        if (type == DMA_WRITE_TRANSFER) {
            /* SAS remains the authority for ROM writes in either direction.
               Reuse this private RAM bank as a temporary protected fixture. */
            sas_connect_memory(0x40000, 0x40000 + bytes - 1, SAS_ROM);
            outb(controller ? 0xd8 : 0x0c, 0);
            app_softpc_machine_test_dma_word(controller ? 0xc4 : 0x02, starts[start]);
            app_softpc_machine_test_dma_word(controller ? 0xc6 : 0x03, 3);
            outb(controller ? 0xd4 : 0x0a, 1);
            for (index = 8; index != 8 + 4 * unit; ++index)
                guarded[index] ^= 0xff;
            assert(dma_request(channel, (char *)guarded + 8, 4) == FALSE);
            sas_connect_memory(0x40000, 0x40000 + bytes - 1, SAS_RAM);
            assert(app_softpc_machine_read_physical(machine, 0x40000,
                actual, bytes) == APP_SOFTPC_MACHINE_OK);
            for (index = 0; index != bytes; ++index)
                assert(actual[index] == expected[index]);
        }
    }
}

static void app_softpc_machine_test_verify_dma(app_softpc_machine *machine)
{
    unsigned controller, decrement, automatic, round, index;
    for (controller = 0; controller != 2; ++controller)
    for (decrement = 0; decrement != (controller ? 1 : 2); ++decrement)
    for (automatic = 0; automatic != 2; ++automatic) {
        const half_word channel = controller ? 5 : 1;
        const io_addr address_port = controller ? 0xc4 : 0x02;
        const io_addr count_port = controller ? 0xc6 : 0x03;
        const io_addr clear_port = controller ? 0xd8 : 0x0c;
        const unsigned unit = controller ? 2 : 1;
        const IU16 initial = 0x2100;
        const lib_u32 physical = (lib_u32)initial * unit;
        unsigned char memory[32], output[8];
        sys_addr address;
        word count;

        for (index = 0; index < sizeof(memory); ++index)
            memory[index] = (unsigned char)(index + 0x31);
        assert(app_softpc_machine_write_physical(machine, physical - 16,
            memory, sizeof(memory)) == APP_SOFTPC_MACHINE_OK);
        dma_post();
        outb(clear_port, 0);
        app_softpc_machine_test_dma_word(address_port, initial);
        app_softpc_machine_test_dma_word(count_port, 3);
        outb(controller ? 0x8b : 0x83, 0);
        /* Real reads also verify the reloaded address on the second round. */
        outb(controller ? 0xd6 : 0x0b,
            (half_word)(0x49 |
                (decrement << 5) | (automatic << 4)));
        outb(controller ? 0xd4 : 0x0a, 1);
        for (round = 0; round != 2; ++round) {
            lib_memory_set(output, 0, sizeof(output));
            assert(dma_request(channel, (char *)output, 4) == FALSE);
            for (index = 0; index != 4; ++index) {
                unsigned byte;
                for (byte = 0; byte != unit; ++byte)
                    assert(output[index * unit + byte] ==
                        memory[16 + (decrement ? -index * unit : index * unit) + byte]);
            }
            dma_enquire(channel, &address, &count);
            if (automatic) {
                assert(address == physical);
                assert(count == 3);
            } else {
                assert(address == physical + (decrement ? -4 * unit : 4 * unit));
                assert(count == 0xffff);
                lib_memory_set(output, 0x5a, sizeof(output));
                /* Terminal count masks the channel: no second transfer. */
                assert(dma_request(channel, (char *)output, 4) == TRUE);
                for (index = 0; index < sizeof(output); ++index)
                    assert(output[index] == 0x5a);
                break;
            }
        }
    }
    app_softpc_machine_test_verify_dma_transfers(machine);
}

static void app_softpc_machine_test_verify_disk(app_softpc_machine *machine)
{
    /* Guest-owned INT 41h parameter table: no real disk or assets required.
       AH=08h and AH=15h must agree after reserving the diagnostic cylinder. */
    static const struct {
        IU16 cylinders;
        IU8 heads, sectors;
        IU16 high, low, cx;
        IU8 last_head;
    } cases[] = {
        { 18, 4, 17, 0, 1156, 0x1011, 3 },
        { 513, 4, 32, 1, 0, 0xff60, 3 },
        { 1024, 16, 63, 15, 0xbc10, 0xfeff, 15 },
        { 1025, 16, 63, 15, 0xc000, 0xffff, 15 },
        { 1026, 16, 63, 15, 0xc000, 0xff7f, 31 },
        { 2080, 16, 63, 31, 0xee40, 0x06bf, 63 },
        { 4161, 16, 63, 63, 0xfc00, 0x07bf, 127 }
    };
    const unsigned char vector[4] = { 0, 6, 0, 0 };
    unsigned index;
    assert(app_softpc_machine_write_physical(machine, 0x104, vector, 4) ==
        APP_SOFTPC_MACHINE_OK);
    for (index = 0; index < sizeof(cases) / sizeof(cases[0]); ++index) {
        unsigned char parameters[16] = { 0 };
        parameters[0] = (unsigned char)cases[index].cylinders;
        parameters[1] = (unsigned char)(cases[index].cylinders >> 8);
        parameters[2] = cases[index].heads;
        parameters[14] = cases[index].sectors;
        assert(app_softpc_machine_write_physical(machine, 0x600, parameters, 16) ==
            APP_SOFTPC_MACHINE_OK);
        c_setAX(0x1500);
        c_setCX(0xffff);
        c_setDX(0x0080);
        c_setCF(1);
        assert(BIOS[BIOS_DISK_IO] == disk_io);
        BIOS[BIOS_DISK_IO]();
        assert((c_getAX() >> 8) == 3 && c_getCF() == 0);
        assert(c_getCX() == cases[index].high);
        assert(c_getDX() == cases[index].low);
        c_setAX(0x0800);
        c_setDX(0x0080);
        BIOS[BIOS_DISK_IO]();
        assert(!c_getCF() && c_getCX() == cases[index].cx);
        assert((c_getDX() >> 8) == cases[index].last_head);
    }
    /* Seek the last advertised head of a 2 GiB image, then one past it. */
    for (index = 127; index <= 128; ++index) {
        c_setAX(0x0c00);
        c_setCX(0x07bf);
        c_setDX((IU16)((index << 8) | 0x80));
        BIOS[BIOS_DISK_IO]();
        assert(c_getCF() == (index == 128));
    }
    /* The public dispatcher rejects absent D: before read_dasd is called. */
    c_setAX(0x1500);
    c_setCX(0x5a5a);
    c_setDX(0x0081);
    BIOS[BIOS_DISK_IO]();
    assert(c_getCF() == 1);
    assert(c_getAX() == 0x1500);
    assert(c_getCX() == 0x5a5a && c_getDX() == 0x0081);
}

static void app_softpc_machine_test_verify_reset_return(void)
{
    static const half_word shutdowns[] = { BLOCK_MOVE, JMP_DWORD_NOICA, JMP_DWORD_ICA };
    IU16 stack[13] = { 0, 0, 0x123, 0x234, 0x345, 0, 0x456, 0x567,
        0x678, 0x789, 0x1234, 0x2000, 0 };
    unsigned i;
    half_word status;
    int saved_reset = soft_reset;
    for (i = 0; i < sizeof(shutdowns) / sizeof(shutdowns[0]); ++i) {
        /* Use the original keyboard/CMOS receivers and BIOS reset body. */
        outb(0x64, 0x60); outb(0x60, 0x45);
        inb(0x64, &status); assert(status & 0x04);
        sas_storew(0x467, shutdowns[i] == BLOCK_MOVE ? 0x7000 : 0x1234);
        sas_storew(0x469, shutdowns[i] == BLOCK_MOVE ? 0 : 0x2000);
        c_sas_PWS(0x7000, (IU8 *)stack, sizeof(stack));
        outb(CMOS_PORT, CMOS_SHUT_DOWN); outb(CMOS_DATA, shutdowns[i]);
        soft_reset = 1;
        reset();
        assert(c_getCS() == 0x2000 && c_getEIP() == 0x1234);
        assert(c_getSS() == 0 && c_getESP() ==
            (shutdowns[i] == BLOCK_MOVE ? 0x701a : 0x400));
        outb(CMOS_PORT, CMOS_SHUT_DOWN); inb(CMOS_DATA, &status);
        assert(status == 0);
    }
    soft_reset = saved_reset;
}

static void app_softpc_machine_test_verify_rom(app_softpc_machine *machine)
{
    /* The fixed machine has no option ROM. Guest writes must not install one. */
    const unsigned char signature[] = { 0x55, 0xaa };
    unsigned char observed[2];
    for (unsigned address = 0xc8000; address < 0xf0000; address += 0x800) {
        assert(sas_memory_type(address) == SAS_ROM);
        assert(app_softpc_machine_write_physical(machine, address, signature, 2) ==
            APP_SOFTPC_MACHINE_OK);
        assert(app_softpc_machine_read_physical(machine, address, observed, 2) ==
            APP_SOFTPC_MACHINE_OK);
        assert(lib_memory_compare(observed, signature, 2) != 0);
    }
    search_for_roms();
    app_softpc_machine_test_verify_reset_return();
}

static lib_status app_softpc_machine_test_sb_archive_write(void *context, const lib_u8 *bytes, lib_size size)
{
    return fwrite(bytes, 1, size, context) == size ? LIB_STATUS_OK : LIB_STATUS_IO_ERROR;
}

static lib_status app_softpc_machine_test_sb_archive_read(void *context, lib_u8 *bytes, lib_size size)
{
    return fread(bytes, 1, size, context) == size ? LIB_STATUS_OK : LIB_STATUS_IO_ERROR;
}

static void app_softpc_machine_test_verify_sb_parser_archive(void)
{
    static const struct { IU8 bytes[3]; unsigned length, prime_munge; } commands[] = {
        { { DSP_CARD_IDENTIFY, 0x5a }, 2, 0 },
        { { 0x34, DSP_GET_VERSION }, 2, 0 },
        { { 0x38, DSP_GET_VERSION }, 2, 0 },
        { { DSP_LOAD_RES_REG, 0x96 }, 2, 0 },
        { { DSP_SET_SAMPLE_RATE, 0xd3 }, 2, 0 },
        { { DSP_SET_BLOCK_SIZE, 0x34, 0x12 }, 3, 0 },
        { { DSP_SET_BLOCK_SIZE, 0, 0 }, 3, 0 },
        { { DSP_SET_BLOCK_SIZE, 0xff, 0xff }, 3, 0 },
        { { DSP_WRITE, 3, 0 }, 3, 0 },
        { { DSP_READ, 0, 0 }, 3, 0 },
        { { DSP_TABLE_MUNGE, 0x17 }, 2, 0 },
        { { DSP_TABLE_MUNGE, 0x32 }, 2, 1 }
    };
    unsigned command, prefix, i;
    for (command = 0; command < sizeof(commands) / sizeof(commands[0]); ++command)
    for (prefix = 1; prefix < commands[command].length; ++prefix) {
        app_softpc_compat_devices_device_archive *saved = NULL, *decoded = NULL;
        softpc_device_sb_dsp_state initial, expected, actual;
        IU8 observed = 0;
        sys_addr expected_dma_address, actual_dma_address;
    word expected_dma_count, actual_dma_count;
        FILE *file = tmpfile();
        assert(file);
        ResetAll();
        StopDspTransfer(TRUE);
        assert(softpc_device_snapshot_capture_sb_dsp(&initial));
        initial.TableMungeFirstByte = 1;
        assert(softpc_device_snapshot_restore_sb_dsp(&initial));
        outb(0x0c, 0); app_softpc_machine_test_dma_word(2, 0x1000); app_softpc_machine_test_dma_word(3, 63);
        outb(0x83, 2); outb(0x0b, 0x49); outb(0x0a, 1);
        if (commands[command].prime_munge) {
            DspWrite(DSP_TABLE_MUNGE); DspWrite(0x17);
        }
        for (i = 0; i < prefix; ++i) DspWrite(commands[command].bytes[i]);
        assert(app_softpc_compat_devices_device_archive_capture(&saved));
        assert(app_softpc_compat_devices_device_archive_write(saved, app_softpc_machine_test_sb_archive_write, file) == LIB_STATUS_OK);
        assert(fseek(file, 0, SEEK_SET) == 0);
        assert(app_softpc_compat_devices_device_archive_read(&decoded, app_softpc_machine_test_sb_archive_read, file) == LIB_STATUS_OK);
        for (i = prefix; i < commands[command].length; ++i) DspWrite(commands[command].bytes[i]);
        assert(softpc_device_snapshot_capture_sb_dsp(&expected));
        dma_enquire((half_word)SbDmaChannel, &expected_dma_address, &expected_dma_count);
        ResetAll();
        DspWrite(DSP_SET_BLOCK_SIZE); DspWrite(0xff); DspWrite(0xff);
        assert(app_softpc_compat_devices_device_archive_restore(decoded));
        if (commands[command].prime_munge) c_sas_PWS(0x21001, &observed, 1);
        for (i = prefix; i < commands[command].length; ++i) DspWrite(commands[command].bytes[i]);
        if (commands[command].prime_munge) {
            c_sas_PRS(0x21001, &observed, 1);
            assert(observed == 0xe2); /* (0x32 ^ 0xa5) + saved 0x4b */
        }
        assert(softpc_device_snapshot_capture_sb_dsp(&actual));
        dma_enquire((half_word)SbDmaChannel, &actual_dma_address, &actual_dma_count);
        assert(actual.DSPWriteState == expected.DSPWriteState && actual.DSPReadState == expected.DSPReadState);
        assert(actual.SBBlockSize == expected.SBBlockSize && actual.blockSize == expected.blockSize);
        assert(actual.IdentByte == expected.IdentByte && actual.ReservedRegister == expected.ReservedRegister);
        assert(actual.TimeConstant == expected.TimeConstant);
        assert(actual.TableMungeFirstByte == expected.TableMungeFirstByte && actual.TableMungeData == expected.TableMungeData);
        assert((actual_dma_address & 0xffff) == (expected_dma_address & 0xffff) && actual_dma_count == expected_dma_count);
        app_softpc_compat_devices_device_archive_dispose(decoded);
        app_softpc_compat_devices_device_archive_dispose(saved);
        assert(fclose(file) == 0);
    }
    ResetAll();
}

static void app_softpc_machine_test_verify_invalid_delayed_irq(FILE *file)
{
    unsigned i;
    app_softpc_compat_devices_device_archive *invalid = NULL;
    lib_u32 header[9 + 2 * 16], event[6], invalid_irq = 16;
    unsigned long pending = DelayIrqLine;
    long param;
    /* Corrupt the delayed IRQ in the quick queue before resetting output. */
    rewind(file);
    assert(fread(header, sizeof(header), 1, file) == 1);
    for (i = 0; i < header[7]; ++i) {
        assert(fread(event, sizeof(event), 1, file) == 1);
        if (event[4] == APP_SOFTPC_COMPAT_DEVICES_DEVICE_QUEUE_DELAYED_IRQ) break;
    }
    assert(i < header[7]);
    param = ftell(file) - 3 * (long)sizeof(lib_u32);
    assert(fseek(file, param, SEEK_SET) == 0);
    assert(fwrite(&invalid_irq, sizeof(invalid_irq), 1, file) == 1);
    assert(fseek(file, 0, SEEK_SET) == 0);
    assert(app_softpc_compat_devices_device_archive_read(&invalid, app_softpc_machine_test_sb_archive_read, file) == LIB_STATUS_OK);
    assert(!app_softpc_compat_devices_device_archive_restore(invalid));
    assert(DelayIrqLine == pending && app_softpc_machine_test_sb_output_active);
    app_softpc_compat_devices_device_archive_dispose(invalid);
    assert(fseek(file, param, SEEK_SET) == 0);
    assert(fwrite(&event[3], sizeof(event[3]), 1, file) == 1 && fflush(file) == 0);
}

static void app_softpc_machine_test_write_sb_archive_case(app_softpc_machine *machine, FILE *file,
    unsigned automatic, unsigned prefix)
{
    app_softpc_compat_devices_device_archive *saved = NULL;
    IU8 value, sample;
    unsigned i;
    ResetAll();
    ica0_post(); ica1_post(); ica_outb(0x21, 0xdf);
    outb(0x0c, 0); app_softpc_machine_test_dma_word(2, 0x1000); app_softpc_machine_test_dma_word(3, 63);
    outb(0x83, 2); outb(0x0b, (IU8)(0x49 | (automatic ? 0x10 : 0)));
    outb(0x0a, 1);
    for (i = 0; i < 64; ++i) {
        sample = (IU8)(i + 17);
        assert(app_softpc_machine_write_physical(machine, 0x21000 + i, &sample, 1) == APP_SOFTPC_MACHINE_OK);
    }
    app_softpc_machine_test_sb_pcm_budget = prefix == 0 || automatic == 2 ? 7 : 64;
    app_softpc_machine_test_sb_start(63, automatic);
    if (automatic == 2) {
        DspWrite(DSP_STOP_AUTO);
        app_softpc_machine_test_sb_pcm_budget = 64;
        assert(DspServiceTransfer() == LIB_STATUS_OK && bWriteBurstStarted);
    }
    assert(DspGetStatus() == LIB_STATUS_OK);
    DspWrite(prefix ? DSP_SPEAKER_ON : DSP_SPEAKER_OFF);
    app_softpc_machine_test_sb_pcm_consumed = prefix == 2 ? 64 : 3;
    outb(0x224, MIXER_VOICE_VOLUME); outb(0x225, 0xa6);
    outb(0x388, 4); outb(0x389, 1);
    outb(0x331, MPU_PASSTHROUGH_MODE); /* Retain unread ACK and partial note. */
    outb(0x330, 0x90); outb(0x330, 60);
    DspWrite(DSP_GET_VERSION); DspReadData(&value); assert(value == 2);
    GenerateInterrupt(5); /* Delayed IRQ and completion are independent. */
    assert(app_softpc_compat_devices_device_archive_capture(&saved));
    assert(app_softpc_compat_devices_device_archive_write(saved, app_softpc_machine_test_sb_archive_write, file) == LIB_STATUS_OK);
    app_softpc_compat_devices_device_archive_dispose(saved);
    assert(fflush(file) == 0 && fseek(file, 0, SEEK_SET) == 0);
}

static void app_softpc_machine_test_verify_sb_archive_case(app_softpc_machine *machine, FILE *file,
    int writing, unsigned automatic, unsigned prefix)
{
    app_softpc_compat_devices_device_archive *decoded = NULL;
    softpc_device_sb_state sound;
    sys_addr dma_address;
    word dma_count;
    IU8 value;
    unsigned i;
    assert(file);
    if (writing) {
        assert(app_softpc_compat_platform_set_clock_running(1));
        app_softpc_machine_test_write_sb_archive_case(machine, file, automatic, prefix);
    }
    assert(app_softpc_compat_devices_device_archive_read(&decoded, app_softpc_machine_test_sb_archive_read, file) == LIB_STATUS_OK);
    if (writing) app_softpc_machine_test_verify_invalid_delayed_irq(file);
    assert(app_softpc_compat_platform_set_clock_running(0));
    ResetAll();
    app_softpc_machine_test_sb_pcm_budget = 65536;
    assert(app_softpc_compat_devices_device_archive_restore(decoded));
    app_softpc_machine_test_verify_sb_deadline(0, 0);
    assert(softpc_device_snapshot_capture_sb(&sound));
    assert(sound.dsp.DspTransferConsumed == (prefix == 2 ? 64u : 3u));
    assert(app_softpc_machine_test_sb_output_gain == (prefix ? MixerGetVoiceGain() : 0));
    {
        softpc_device_sb_dsp_state invalid = sound.dsp;
        invalid.DspTransferSize = 65537;
        assert(!softpc_device_snapshot_restore_sb_dsp(&invalid));
        invalid = sound.dsp; invalid.DspTransferConsumed = 65;
        assert(!softpc_device_snapshot_restore_sb_dsp(&invalid));
        invalid = sound.dsp; invalid.DSPWriteState = 0;
        assert(!softpc_device_snapshot_restore_sb_dsp(&invalid));
        invalid = sound.dsp; invalid.DspOutputRate = 0;
        assert(!softpc_device_snapshot_restore_sb_dsp(&invalid));
    }
    assert(!app_softpc_machine_test_sb_output_active && app_softpc_machine_test_sb_pcm_count == 0);
    DspReadData(&value); assert(value == 1);
    inb(0x225, &value); assert(value == 0xa6);
    inb(0x388, &value); assert(value == 0xc6);
    inb(0x330, &value); assert(value == 0xfe);
    assert(DelayIrqLine & (1u << SbInterrupt));
    assert(app_softpc_compat_platform_set_clock_running(1));
    assert(SbGetStatus() == LIB_STATUS_OK);
    assert(app_softpc_machine_test_sb_pcm_count == (prefix == 2 ? 0u : 61u));
    for (i = 0; i < app_softpc_machine_test_sb_pcm_count; ++i) assert(app_softpc_machine_test_sb_pcm_bytes[i] == i + 20);
    outb(0x330, 100);
    assert(app_softpc_machine_test_sb_midi_length == 3 && app_softpc_machine_test_sb_midi_message[0] == 0x90 &&
        app_softpc_machine_test_sb_midi_message[1] == 60 && app_softpc_machine_test_sb_midi_message[2] == 100);
    if (automatic == 1) app_softpc_machine_test_sb_progress_to(0);
    for (i = 0; i < 100 && bWriteBurstStarted; ++i) dispatch_q_event();
    assert(!bWriteBurstStarted);
    dma_enquire((half_word)SbDmaChannel, &dma_address, &dma_count);
    assert((dma_address & 0xffff) == (automatic ? 0x1000 : 0x1040));
    assert(dma_count == (automatic ? 63 : 0xffff));
    if (automatic == 1) {
        lib_u32 previous = app_softpc_machine_test_sb_pcm_count;
        IU32 hook = 0;
        for (i = 0; i < 100 && (DelayIrqLine & (1u << SbInterrupt)); ++i) dispatch_q_event();
        assert(!(DelayIrqLine & (1u << SbInterrupt)));
        assert(ica_scan_irr(ICA_MASTER) & 0x80);
        assert(ica_intack(&hook) == 0x0d);
        ica_outb(0x20, 0x65);
        assert(bWriteBurstStarted && app_softpc_machine_test_sb_pcm_count == previous + 64);
        for (i = 0; i < 64; ++i) assert(app_softpc_machine_test_sb_pcm_bytes[previous + i] == i + 17);
    }
    if (automatic == 2) {
        assert(RegisterEOIHook(SbInterrupt, app_softpc_machine_test_record_eoi));
        assert(RemoveEOIHook(SbInterrupt, app_softpc_machine_test_record_eoi));
    }
    app_softpc_compat_devices_device_archive_dispose(decoded);
    assert(fclose(file) == 0);
}

static void app_softpc_machine_test_verify_sb_archive(app_softpc_machine *machine, const char *write_path,
    const char *read_path)
{
    if (write_path || read_path) {
        FILE *file = write_path ? fopen(write_path, "w+b") : fopen(read_path, "rb");
        app_softpc_machine_test_verify_sb_archive_case(machine, file, write_path != NULL, 0, 1);
    } else {
        for (unsigned automatic = 0; automatic < 3; ++automatic)
            for (unsigned prefix = 0; prefix < 3; ++prefix)
                app_softpc_machine_test_verify_sb_archive_case(machine, tmpfile(), 1, automatic, prefix);
    }
    ResetAll();
    if (!write_path && !read_path) app_softpc_machine_test_verify_sb_parser_archive();
}

static void app_softpc_machine_test_verify_physical_memory(app_softpc_machine *machine)
{
    lib_u32 directory[1024] = {0}, pages[1024];
    const unsigned char initial[] = {0x11, 0x22, 0x33, 0x44};
    const unsigned char shadow[] = {0xaa, 0xbb, 0xcc, 0xdd};
    const unsigned char changed[] = {0x51, 0x62, 0x73, 0x84};
    const unsigned char tail[] = {0x10, 0x21, 0x32, 0x43, 0x54, 0x65, 0x76, 0x87};
    unsigned char observed[8], rom, value;
    const lib_u32 size = app_softpc_machine_memory_bytes(machine);
    const unsigned long cr0 = c_getCR0(), cr3 = c_getCR3();
    const int wrap = sas_twenty_bit_wrapping_enabled();
    const unsigned char memory_type = sas_memory_type(0x80000);
    unsigned i;
    sas_disable_20_bit_wrapping();
    directory[0] = 0x301007;
    for (i = 0; i < 1024; ++i)
        pages[i] = (i < 256 ? 0x100000u : 0u) + i * 4096u + 7u;
    assert(app_softpc_machine_write_physical(machine, 0x300000, directory,
        sizeof(directory)) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_write_physical(machine, 0x301000, pages,
        sizeof(pages)) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_write_physical(machine, 0x4ffe, initial, 4) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_write_physical(machine, 0x104ffe, shadow, 4) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_write_physical(machine, 0x1b8000, shadow, 4) == APP_SOFTPC_MACHINE_OK);
    c_setCR3(0x300000);
    c_setCR0(cr0 | 0x80000001ul);
    sas_load(0x4ffe, &value);
    assert(value == shadow[0]); /* The nonidentity mapping is actually active. */
    assert(app_softpc_machine_read_physical(machine, 0x4ffe, observed, 4) == APP_SOFTPC_MACHINE_OK);
    assert(lib_memory_compare(observed, initial, 4) == 0);
    assert(app_softpc_machine_write_physical(machine, 0x4ffe, changed, 4) == APP_SOFTPC_MACHINE_OK);
    assert(lib_memory_compare(c_GetPhyAdd(0x4ffe), changed, 4) == 0);
    assert(lib_memory_compare(c_GetPhyAdd(0x104ffe), shadow, 4) == 0);
    assert(sas_memory_type(0xb8000) == SAS_VIDEO);
    assert(app_softpc_machine_write_physical(machine, 0xb8000, initial, 4) == APP_SOFTPC_MACHINE_OK);
    c_sas_PRS(0xb8000, observed, 4);
    assert(lib_memory_compare(observed, initial, 4) == 0);
    assert(app_softpc_machine_read_physical(machine, 0xb8000, observed, 4) == APP_SOFTPC_MACHINE_OK);
    assert(lib_memory_compare(observed, initial, 4) == 0);
    assert(lib_memory_compare(c_GetPhyAdd(0x1b8000), shadow, 4) == 0);
    c_setCR0(cr0);
    c_setCR3(cr3);

    /* Independent host-byte checks prevent a broken SAS reader validating itself. */
    assert(app_softpc_machine_write_physical(machine, 0, initial, 4) == APP_SOFTPC_MACHINE_OK);
    assert(lib_memory_compare(c_GetPhyAdd(0), initial, 4) == 0);
    assert(app_softpc_machine_read_physical(machine, 0, observed, 4) == APP_SOFTPC_MACHINE_OK);
    assert(lib_memory_compare(observed, initial, 4) == 0);
    assert(app_softpc_machine_write_physical(machine, size - sizeof(tail), tail,
        sizeof(tail)) == APP_SOFTPC_MACHINE_OK);
    assert(lib_memory_compare(c_GetPhyAdd(size - sizeof(tail)), tail, sizeof(tail)) == 0);
    assert(app_softpc_machine_read_physical(machine, size - sizeof(tail), observed,
        sizeof(observed)) == APP_SOFTPC_MACHINE_OK);
    assert(lib_memory_compare(observed, tail, sizeof(tail)) == 0);
    for (i = 0; i < sizeof(tail); ++i) {
        assert(app_softpc_machine_read_physical(machine, size - sizeof(tail) + i,
            &value, 1) == APP_SOFTPC_MACHINE_OK);
        assert(value == tail[i]);
    }
    assert(phy_r16(size - 2) == 0x8776);
    assert(phy_r32(size - 4) == 0x87766554ul);

    value = 0x5a;
    lib_memory_set(observed, 0x5a, sizeof(observed));
    assert(app_softpc_machine_read_physical(NULL, 0, &value, 1) == APP_SOFTPC_MACHINE_INVALID_ARGUMENT);
    assert(app_softpc_machine_read_physical(machine, 0, NULL, 1) == APP_SOFTPC_MACHINE_INVALID_ARGUMENT);
    assert(app_softpc_machine_read_physical(machine, 0, &value, 0) == APP_SOFTPC_MACHINE_INVALID_ARGUMENT);
    assert(app_softpc_machine_read_physical(machine, size, &value, 1) == APP_SOFTPC_MACHINE_INVALID_ARGUMENT);
    assert(app_softpc_machine_read_physical(machine, size - 1, observed, 2) == APP_SOFTPC_MACHINE_INVALID_ARGUMENT);
    assert(app_softpc_machine_read_physical(machine, 0xffffffffu, observed, 2) == APP_SOFTPC_MACHINE_INVALID_ARGUMENT);
    assert(value == 0x5a);
    for (i = 0; i < sizeof(observed); ++i) assert(observed[i] == 0x5a);
    assert(app_softpc_machine_write_physical(NULL, 0, &value, 1) == APP_SOFTPC_MACHINE_INVALID_ARGUMENT);
    assert(app_softpc_machine_write_physical(machine, 0, NULL, 1) == APP_SOFTPC_MACHINE_INVALID_ARGUMENT);
    assert(app_softpc_machine_write_physical(machine, 0, &value, 0) == APP_SOFTPC_MACHINE_INVALID_ARGUMENT);
    assert(app_softpc_machine_write_physical(machine, size, &value, 1) == APP_SOFTPC_MACHINE_INVALID_ARGUMENT);
    assert(app_softpc_machine_write_physical(machine, size - 1, initial, 2) == APP_SOFTPC_MACHINE_INVALID_ARGUMENT);
    assert(app_softpc_machine_write_physical(machine, 0xffffffffu, initial, 2) == APP_SOFTPC_MACHINE_INVALID_ARGUMENT);
    assert(lib_memory_compare(c_GetPhyAdd(0), initial, 4) == 0);
    assert(lib_memory_compare(c_GetPhyAdd(size - sizeof(tail)), tail, sizeof(tail)) == 0);

    assert(sas_memory_type(0xf0000) == SAS_ROM);
    c_sas_PRS(0xf0000, &rom, 1);
    value = rom ^ 0xff;
    assert(app_softpc_machine_write_physical(machine, 0xf0000, &value, 1) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_read_physical(machine, 0xf0000, &value, 1) == APP_SOFTPC_MACHINE_OK);
    assert(value == rom);
    assert(app_softpc_machine_write_physical(machine, 0x80000, initial, 4) == APP_SOFTPC_MACHINE_OK);
    sas_connect_memory(0x80000, 0x80fff, SAS_INACCESSIBLE);
    assert(app_softpc_machine_write_physical(machine, 0x80000, changed, 4) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_read_physical(machine, 0x80000, &value, 1) == APP_SOFTPC_MACHINE_OK);
    assert(value == 0xff && lib_memory_compare(c_GetPhyAdd(0x80000), initial, 4) == 0);
    sas_connect_memory(0x80000, 0x80fff, memory_type);

    assert(app_softpc_machine_write_physical(machine, 0x100000, shadow, 4) == APP_SOFTPC_MACHINE_OK);
    sas_enable_20_bit_wrapping();
    assert(app_softpc_machine_read_physical(machine, 0x100000, observed, 4) == APP_SOFTPC_MACHINE_OK);
    assert(lib_memory_compare(observed, initial, 4) == 0);
    assert(app_softpc_machine_write_physical(machine, 0x100000, changed, 4) == APP_SOFTPC_MACHINE_OK);
    assert(lib_memory_compare(c_GetPhyAdd(0), changed, 4) == 0);
    sas_disable_20_bit_wrapping();
    assert(app_softpc_machine_read_physical(machine, 0x100000, observed, 4) == APP_SOFTPC_MACHINE_OK);
    assert(lib_memory_compare(observed, shadow, 4) == 0);
    if (wrap) sas_enable_20_bit_wrapping();
}

static void app_softpc_machine_test_verify_sb_paged_dma(app_softpc_machine *machine)
{
    lib_u32 directory[1024] = {0}, pages[1024];
    unsigned char shadow[4096], observed;
    unsigned i;
    unsigned long cr0, cr3;
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    cr0 = c_getCR0(); cr3 = c_getCR3();
    sas_disable_20_bit_wrapping();
    /* Low linear addresses deliberately refer to different physical RAM.
       DMA must ignore this mapping for both playback and DSP probe writes. */
    directory[0] = 0x301007;
    for (i = 0; i < 1024; ++i)
        pages[i] = (i < 256 ? 0x100000u : 0u) + i * 4096u + 7u;
    assert(app_softpc_machine_write_physical(machine, 0x300000, directory,
        sizeof(directory)) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_write_physical(machine, 0x301000, pages,
        sizeof(pages)) == APP_SOFTPC_MACHINE_OK);
    lib_memory_set(shadow, 0x5a, sizeof(shadow));
    for (i = 0; i < 0x30000; i += sizeof(shadow))
        assert(app_softpc_machine_write_physical(machine, 0x100000 + i, shadow,
            sizeof(shadow)) == APP_SOFTPC_MACHINE_OK);
    c_setCR3(0x300000);
    c_setCR0(cr0 | 0x80000001ul);
    sas_load(0x1000, &observed);
    assert(observed == 0x5a); /* Confirm the test's nonidentity mapping is live. */
    app_softpc_machine_test_verify_sb_commands(); /* ADC and both table-munge writes. */
    app_softpc_machine_test_verify_sb_block(); /* Both directions, 64K wrap and full bank. */
    app_softpc_machine_test_verify_sb_transfer(); /* Partial submissions and auto-init/IRQ. */
    for (i = 0; i < 0x30000; i += sizeof(shadow)) {
        unsigned j;
        c_sas_PRS(0x100000 + i, shadow, sizeof(shadow));
        for (j = 0; j < sizeof(shadow); ++j) assert(shadow[j] == 0x5a);
    }
    c_setCR0(cr0); c_setCR3(cr3);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
}

static void app_softpc_machine_test_verify_io_port_isolation(void)
{
    half_word generic = 0;
    IU32 instruction = 0;
    softpc_device_pic_state before, after;

    /* An unregistered high port must not read the slave PIC's mask or
       consume its pending poll through a truncated dispatch-table index. */
    outb(0xa1, 0xa5);
    inb(0x421, &generic);
    outb(0xa0, 0x0c);
    softpc_device_snapshot_capture_pic(&before);
    IN8(&instruction, 0x420);
    softpc_device_snapshot_capture_pic(&after);
    assert(generic == 0xff);
    assert(instruction == 0xff);
    assert(before.adapter[1].mode == after.adapter[1].mode);
}

int main(int argc, char **argv)
{
    const char *path = "device-contract.img";
    app_softpc_machine_options options = { path, NULL };
    app_softpc_machine *machine = NULL;
    assert(argc == 2 || argc == 3);
    app_softpc_test_write_idle_sector(path);
    assert(app_softpc_machine_create(&options, &machine) == APP_SOFTPC_MACHINE_OK);
    assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
    if (argc == 3) {
        if (lib_text_compare(argv[1], "sb-save") == 0)
            app_softpc_machine_test_verify_sb_archive(machine, argv[2], NULL);
        else {
            assert(lib_text_compare(argv[1], "sb-load") == 0);
            app_softpc_machine_test_verify_sb_archive(machine, NULL, argv[2]);
        }
    }
    else if (lib_text_compare(argv[1], "memory") == 0)
        app_softpc_machine_test_verify_physical_memory(machine);
    else if (lib_text_compare(argv[1], "dma") == 0)
        app_softpc_machine_test_verify_dma(machine);
    else if (lib_text_compare(argv[1], "rom") == 0)
        app_softpc_machine_test_verify_rom(machine);
    else if (lib_text_compare(argv[1], "descriptor") == 0)
        app_softpc_machine_test_verify_descriptor(machine);
    else if (lib_text_compare(argv[1], "cmos") == 0)
        app_softpc_machine_test_verify_cmos();
    else if (lib_text_compare(argv[1], "eoi") == 0)
    { app_softpc_machine_test_verify_eoi(); app_softpc_machine_test_verify_pic_reinitialization(); app_softpc_machine_test_verify_unused_irq(); app_softpc_machine_test_verify_io_port_isolation(); }
    else if (lib_text_compare(argv[1], "irq") == 0)
        app_softpc_machine_test_verify_delayed_irq();
    else if (lib_text_compare(argv[1], "sb-dma") == 0)
        app_softpc_machine_test_verify_sb_dma();
    else if (lib_text_compare(argv[1], "sb-archive") == 0)
        app_softpc_machine_test_verify_sb_archive(machine, NULL, NULL);
    else if (lib_text_compare(argv[1], "sb-commands") == 0)
    {
        app_softpc_machine_test_verify_sb_commands();
        app_softpc_machine_test_verify_sb_block();
        app_softpc_machine_test_verify_sb_completion();
        app_softpc_machine_test_verify_sb_output();
        app_softpc_machine_test_verify_sb_transfer();
        app_softpc_machine_test_verify_sb_transfer_failures();
        app_softpc_machine_test_verify_sb_ports(machine);
        app_softpc_machine_test_verify_sb_paged_dma(machine);
    }
    else if (lib_text_compare(argv[1], "sb-executor") == 0)
    {
        app_softpc_machine_test_verify_sb_executor(machine);
        app_softpc_machine_test_verify_sb_machine_pause(machine);
    }
    else {
        assert(lib_text_compare(argv[1], "disk") == 0);
        app_softpc_machine_test_verify_disk(machine);
    }
    assert(app_softpc_machine_destroy(machine) == APP_SOFTPC_MACHINE_OK);
    if (lib_text_compare(argv[1], "sb-dma") == 0) {
        softpc_device_sb_state saved;
        options.sb_resources = 1; /* The MPU presence bit belongs to the archive. */
        assert(app_softpc_machine_create(&options, &machine) == APP_SOFTPC_MACHINE_INVALID_ARGUMENT);
        options.sb_resources = SOFTPC_SB_240 | SOFTPC_SB_IRQ7 | SOFTPC_SB_DMA3;
        assert(app_softpc_machine_create(&options, &machine) == APP_SOFTPC_MACHINE_OK);
        for (int reset = 0; reset < 2; ++reset) {
            assert(app_softpc_machine_reset(machine) == APP_SOFTPC_MACHINE_OK);
            assert(!softpc_host_configure_sb(0));
            assert(SbInterrupt == 7 && SbDmaChannel == 3);
            assert(Ios_in_adapter_table[0x22a] == EMPTY_ADAPTOR);
            assert(Ios_out_adapter_table[0x24c] == SNDBLST_ADAPTER);
            assert(Ios_in_adapter_table[0x388] == SNDBLST_ADAPTER);
            assert(softpc_device_snapshot_capture_sb(&saved));
            assert(saved.resources == (options.sb_resources | 1));
            for (unsigned flag = SOFTPC_SB_240; flag <= SOFTPC_SB_DMA3; flag *= 2) {
                saved.resources ^= flag;
                assert(!softpc_device_snapshot_prepare_sb(&saved));
                saved.resources ^= flag;
            }
            assert(softpc_device_snapshot_prepare_sb(&saved));
            assert(softpc_device_snapshot_restore_sb(&saved));
        }
        assert(app_softpc_machine_destroy(machine) == APP_SOFTPC_MACHINE_OK);
        assert(Ios_out_adapter_table[0x24c] == EMPTY_ADAPTOR);
    }
    assert(app_softpc_test_remove_image(path));
    puts("App SoftPC device contract: OK");
    return 0;
}
