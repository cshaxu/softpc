#ifndef EMULATOR_KVM_INTERFACE_H
#define EMULATOR_KVM_INTERFACE_H

#include "lib/console/console_interface.h"
#include "lib/kvm-base/component_interface.h"
#include "lib/kvm-types/frame_interface.h"

typedef struct emulator_kvm emulator_kvm;
struct kvm_publisher;

#define EMULATOR_KVM_TOGGLE_INTERFACE "toggle-interface"
#define EMULATOR_KVM_TOGGLE_FULLSCREEN "toggle-fullscreen"
#define EMULATOR_KVM_RELEASE_MOUSE "release-window-mouse"

typedef enum emulator_kvm_selection {
    EMULATOR_KVM_CONSOLE,
    EMULATOR_KVM_WINDOW
} emulator_kvm_selection;

typedef struct emulator_kvm_options {
    kvm_component_options window_input;
    kvm_component_options console_input;
    lib_bool keep_mouse_capture_on_unfocus;
    kvm_window_content_policy content_policy;
} emulator_kvm_options;

/* Serialize on the host control thread. Sinks only enqueue, including during teardown. */
lib_status emulator_kvm_create(const emulator_kvm_options *options, emulator_kvm **out_kvm);
lib_status emulator_kvm_destroy(emulator_kvm *kvm);
const emulator_kvm_selection *emulator_kvm_get_selection(const emulator_kvm *kvm);
lib_status emulator_kvm_handle_hotkey(emulator_kvm *kvm,
    const kvm_input_event *event, lib_bool *out_handled);

lib_status emulator_kvm_create_window(emulator_kvm *kvm, const char *title, lib_bool frozen);
lib_status emulator_kvm_create_console(emulator_kvm *kvm);
lib_status emulator_kvm_destroy_window(emulator_kvm *kvm);
lib_status emulator_kvm_destroy_console(emulator_kvm *kvm);
/* Borrow for raw binding. Detach the broker before destroying the Console. */
lib_console *emulator_kvm_console(emulator_kvm *kvm);
lib_status emulator_kvm_set_title(emulator_kvm *kvm, const char *title);
lib_status emulator_kvm_set_frozen(emulator_kvm *kvm, lib_bool frozen);
lib_status emulator_kvm_release_window_mouse(emulator_kvm *kvm);
lib_bool emulator_kvm_take_viewport(emulator_kvm *kvm, lib_u64 source_identity,
    kvm_window_viewport *out_viewport);
lib_status emulator_kvm_request_ack(emulator_kvm *kvm, emulator_kvm_selection target);

/* The leaves borrow exchanges until destruction. Destroy both before replacing
 * the source or detaching it with NULL. Each notification consumes latest. */
lib_status emulator_kvm_bind_publisher(emulator_kvm *kvm, struct kvm_publisher *publisher);
lib_status emulator_kvm_publish_frame(emulator_kvm *kvm, lib_u32 sequence,
    lib_bool window, lib_bool console);

#endif
