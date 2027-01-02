#include "kvm/console/console.h"
#include "probe_interface.h"

lib_u32 kvm_console_test_frames;

static lib_status kvm_console_test_notify(void *context)
{
    kvm_console *console = context;
    kvm_base_component_control control;
    if (!console->base.mailboxes.closed && !kvm_base_component_take_control(&console->base, &control))
        ++kvm_console_test_frames;
    return LIB_STATUS_OK;
}

lib_status kvm_console_worker_start(kvm_console *console)
{
    console->base.mailboxes.notify = kvm_console_test_notify;
    console->base.mailboxes.notify_context = console;
    return LIB_STATUS_OK;
}

lib_status kvm_console_worker_join(kvm_console *console)
{
    (void)console;
    return LIB_STATUS_OK;
}
