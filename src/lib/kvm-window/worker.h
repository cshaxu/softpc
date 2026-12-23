#ifndef KVM_WINDOW_WORKER_H
#define KVM_WINDOW_WORKER_H

#include "lib/kvm-window/window.h"
#include "lib/types/atomic_interface.h"

#define KVM_WINDOW_CURSOR_BLINK_INTERVAL_MS 250u

/* The platform embeds this as its first member. Only its owner thread mutates it. */
typedef struct kvm_window_state {
    kvm_window *component;
    kvm_window_mode mode;
    lib_bool cursor_blink_visible;
    lib_u32 cursor_blink_due;
} kvm_window_state;

static inline lib_bool kvm_window_running(const kvm_window_state *state)
{
    return state->component && lib_atomic_i32_load_explicit(&state->component->base.stopping,
        LIB_MEMORY_ORDER_ACQUIRE) == 0;
}

lib_bool kvm_window_consume_mailboxes(kvm_window_state *state);
lib_bool kvm_window_emit_normalized(void *opaque, const kvm_input_event *event);
lib_bool kvm_window_platform_title(kvm_window_state *state, const char *title);
lib_bool kvm_window_platform_fullscreen(kvm_window_state *state);
void kvm_window_platform_capture(kvm_window_state *state);
void kvm_window_platform_release(kvm_window_state *state);
lib_u32 kvm_window_platform_ticks(void);
lib_bool kvm_window_platform_focus(kvm_window_state *state);
lib_bool kvm_window_platform_refresh(kvm_window_state *state);
void kvm_window_platform_report_viewport(kvm_window_state *state);
void kvm_window_platform_withdraw_viewport(kvm_window_state *state);
lib_bool kvm_window_platform_reset_input(kvm_window_state *state);
void kvm_window_platform_consume_frame(kvm_window_state *state);

#endif
