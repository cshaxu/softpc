#include "mirror_types_interface.h"
#include "host_def.h"
#include "xt.h"
#include "ica.h"
#include "quick_ev.h"
#include "eoi_interface.h"
#include "lib/types/scalar_interface.h"
#include "devices/snapshot_interface.h"

/* One registration per original PIC line, like XP's host EOI boundary.
 * Device teardown removes its registration before withdrawing pending IRQs. */
static EOIHOOKPROC dll_softpc_compat_eoi_hooks[16];
unsigned long DelayIrqLine;
static q_ev_handle dll_softpc_compat_eoi_delay_handles[16];

static void dll_softpc_compat_eoi_release(long irq)
{
    IU32 adapter = (IU32)irq >> 3;
    IU8 line;
    dll_softpc_compat_eoi_delay_handles[irq] = 0;
    DelayIrqLine &= ~(1ul << irq);
    line = ica_scan_irr(adapter);
    if (line & 0x80) ica_interrupt_cpu(adapter, line & 7);
}

void dll_softpc_compat_devices_device_snapshot_restore_eoi(const lib_u32 delayed[16])
{
    lib_u32 irq;
    DelayIrqLine = 0;
    for (irq = 0; irq < 16; ++irq) {
        dll_softpc_compat_eoi_delay_handles[irq] = delayed[irq];
        if (delayed[irq]) DelayIrqLine |= 1ul << irq;
    }
}

Q_CALLBACK_FN const dll_softpc_compat_devices_event_delayed_irq = dll_softpc_compat_eoi_release;

int host_DelayHwInterrupt(int irq, int count, unsigned long delay)
{
    unsigned long bit;
    q_ev_handle handle;
    if ((unsigned)irq >= 16u || count < 0) return 0;
    bit = 1ul << irq;
    if (delay == 0xfffffffful) {
        if (dll_softpc_compat_eoi_delay_handles[irq] != 0) {
            delete_q_event(dll_softpc_compat_eoi_delay_handles[irq]);
            dll_softpc_compat_eoi_delay_handles[irq] = 0;
            DelayIrqLine &= ~bit;
        }
        return 1;
    }
    if (!(DelayIrqLine & bit)) {
        if (delay < 1000) delay = 1000;
        /* Preserve XP's interpreted-CPU quick-event delay and overhead offset.
         * This is not a second wall-clock timer or a physical-audio deadline. */
        handle = add_q_event_i(dll_softpc_compat_eoi_release, delay - 200, irq);
        if (handle == 0 || handle == 0xffff) return 0;
        dll_softpc_compat_eoi_delay_handles[irq] = handle;
        DelayIrqLine |= bit;
    }
    if (count != 0) ica_hw_interrupt((IU32)irq >> 3, (IU32)irq & 7, count);
    return 1;
}

int RegisterEOIHook(int irq, EOIHOOKPROC hook)
{
    if ((unsigned)irq >= 16u || hook == LIB_NULL ||
        dll_softpc_compat_eoi_hooks[irq] != LIB_NULL) return 0;
    dll_softpc_compat_eoi_hooks[irq] = hook;
    return 1;
}

int RemoveEOIHook(int irq, EOIHOOKPROC hook)
{
    if ((unsigned)irq >= 16u || hook == LIB_NULL ||
        dll_softpc_compat_eoi_hooks[irq] != hook) return 0;
    dll_softpc_compat_eoi_hooks[irq] = LIB_NULL;
    return 1;
}

void host_EOI_hook(int irq, int count)
{
    if ((unsigned)irq < 16u && dll_softpc_compat_eoi_hooks[irq] != LIB_NULL)
        dll_softpc_compat_eoi_hooks[irq](irq, count);
}
