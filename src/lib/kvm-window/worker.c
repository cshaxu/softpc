#include "lib/kvm-window/worker.h"
#include "lib/types/atomic_interface.h"
#include "lib/kvm-base/mailbox_interface.h"
#include "lib/types/memory_interface.h"

/* kvm-base has already attributed and matched this event.  Frozen Window
 * consumes ordinary matcher output, including mismatch replay, but continues
 * to forward the copied registered-hotkey event to the application sink. */
static lib_bool kvm_window_deliver_normalized(void *opaque,
    const kvm_input_event *event)
{
    kvm_window_state *context = (kvm_window_state *)opaque;

    if (!kvm_window_running(context) || event == LIB_NULL) return LIB_FALSE;
    if (context->mode.frozen != LIB_FALSE &&
        (event->type == KVM_EVENT_KEY || event->type == KVM_EVENT_TEXT ||
         event->type == KVM_EVENT_MOUSE)) return LIB_TRUE;
    return context->component->base.input_sink(
        context->component->base.input_context, event);
}

lib_bool kvm_window_emit_normalized(void *opaque, const kvm_input_event *event)
{
    kvm_window_state *context = (kvm_window_state *)opaque;

    if (!kvm_window_running(context)) return LIB_FALSE;
    return kvm_component_emit_to(&context->component->base, event,
        kvm_window_deliver_normalized, context, context->mode.frozen == LIB_FALSE);
}

static lib_bool kvm_window_set_frozen_state(kvm_window_state *context, lib_bool frozen)
{
    if (context->mode.frozen == frozen) return LIB_TRUE;
    if (frozen) {
        kvm_window_platform_release(context);
        if (!kvm_window_running(context)) return LIB_FALSE;
        if (!kvm_window_platform_reset_input(context)) return LIB_FALSE;
    } else {
        if (!kvm_window_platform_focus(context)) return LIB_FALSE;
        context->cursor_blink_visible = LIB_TRUE;
        context->cursor_blink_due = kvm_window_platform_ticks() + KVM_WINDOW_CURSOR_BLINK_INTERVAL_MS;
    }
    context->mode.frozen = frozen;
    if (kvm_window_adaptive(context->component, context->mode)) {
        if (frozen) kvm_window_platform_withdraw_viewport(context);
        else kvm_window_platform_report_viewport(context);
    }
    return kvm_window_platform_refresh(context);
}

lib_bool kvm_window_consume_mailboxes(kvm_window_state *context)
{
    kvm_component_control control;

    while (kvm_window_running(context) &&
        kvm_component_mailboxes_take_control(&context->component->base.mailboxes,
            &control)) {
        lib_status status = LIB_STATUS_OK;
        const kvm_window_mode before = context->mode;
        switch (control.kind) {
        case KVM_COMPONENT_CONTROL_STOP:
            lib_atomic_i32_store_explicit(&context->component->base.stopping, 1,
                LIB_MEMORY_ORDER_RELEASE);
            return LIB_FALSE;
        case KVM_WINDOW_CONTROL_SET_TITLE:
            if (!lib_memory_find(control.payload, '\0', KVM_WINDOW_TITLE_CAPACITY))
                status = LIB_STATUS_INVALID_ARGUMENT;
            else if (!kvm_window_platform_title(context, (char *)control.payload))
                status = LIB_STATUS_IO_ERROR;
            break;
        case KVM_WINDOW_CONTROL_SET_FROZEN:
            if (control.payload[0] > 1u) status = LIB_STATUS_INVALID_ARGUMENT;
            else if (!kvm_window_set_frozen_state(context, control.payload[0])) return LIB_FALSE;
            break;
        case KVM_WINDOW_CONTROL_RELEASE_MOUSE:
            kvm_window_platform_release(context);
            break;
        case KVM_WINDOW_CONTROL_SET_FULLSCREEN:
            if (context->mode.fullscreen == control.payload[0]) break;
            if (!kvm_window_platform_fullscreen(context)) status = LIB_STATUS_IO_ERROR;
            else {
                if (kvm_window_adaptive(context->component, context->mode)) kvm_window_platform_report_viewport(context);
                else kvm_window_platform_withdraw_viewport(context);
            }
            break;
        case KVM_WINDOW_CONTROL_REQUEST_ACK: {
            const kvm_input_event ack = { .type = KVM_EVENT_WINDOW_ACK };
            kvm_window_platform_consume_frame(context);
            (void)kvm_window_emit_normalized(context, &ack);
            break;
        }
        default:
            status = LIB_STATUS_INVALID_ARGUMENT;
        }
        if (status != LIB_STATUS_OK) {
            kvm_component_fail(&context->component->base, status);
            return LIB_FALSE;
        }
        if (kvm_window_should_capture(before, context->mode))
            kvm_window_platform_capture(context);
    }
    return kvm_window_running(context);
}
