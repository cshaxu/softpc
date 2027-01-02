#ifndef KVM_WINDOW_TEST_PROBE_H
#define KVM_WINDOW_TEST_PROBE_H

#include "kvm/window/window_interface.h"

typedef struct kvm_window_test_probe_state {
    lib_status start_status;
    lib_u64 identity;
    lib_bool fullscreen;
    lib_u32 toggles, frames, joined;
} kvm_window_test_probe_state;

extern kvm_window_test_probe_state kvm_window_test_probe;
void kvm_window_test_close_queue(void);
void kvm_window_test_viewport(kvm_types_window_viewport viewport);
void kvm_window_test_fill_queue(void);

#endif
