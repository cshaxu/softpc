#include "irq_probe_interface.h"
#include "compat/ccpu/lifecycle_interface.h"

#include <assert.h>
#include "insignia.h"
#include "host_def.h"
#include "ios.h"
#include "ica.h"

void softpc_test_irq_configure(unsigned controller, unsigned slave, unsigned automatic)
{
    unsigned port = controller ? 0xa0 : 0x20;
    outb(port, 0x11);
    outb(port + 1, controller ? 0x68 : 0x60);
    outb(port + 1, controller ? 2 : 4);
    outb(port + 1, automatic ? 3 : 1);
    outb(port + 1, controller == slave ? 0x9f : controller ? 0xff : 0xfb);
}

void softpc_test_irq_raise(unsigned controller, unsigned line)
{
    ica_hw_interrupt(controller, line, 1);
}

void softpc_test_irq_eoi(unsigned slave)
{
    if (slave) outb(0xa0, 0x20);
    outb(0x20, 0x20);
}

softpc_test_irq_masks softpc_test_irq_reject(void)
{
    softpc_test_irq_masks masks;
    IU32 hook = 0;
    inb(0x21u, &masks.master);
    inb(0xa1u, &masks.slave);
    outb(0x21u, 0xffu);
    outb(0xa1u, 0xffu);
    outb(0x21u, 0xdfu);
    ica_hw_interrupt(ICA_MASTER, 5, 1);
    assert((cpu_interrupt_map & 1u) != 0);
    outb(0x21u, 0xffu);
    assert((cpu_interrupt_map & 1u) == 0);
    ica_clear_int(ICA_MASTER, 5);
    assert(ica_intack(&hook) == -1);
    return masks;
}

void softpc_test_irq_restore(softpc_test_irq_masks masks)
{
    outb(0xa1u, masks.slave);
    outb(0x21u, masks.master);
}
