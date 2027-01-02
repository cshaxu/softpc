#ifndef KVM_SESSION_TEST_PROBE_H
#define KVM_SESSION_TEST_PROBE_H

#include "kvm/session/session_interface.h"

lib_u64 kvm_session_test_window(kvm_session *session);
void kvm_session_test_viewport(kvm_types_window_viewport viewport);
void kvm_session_test_fill_controls(void);

#endif
