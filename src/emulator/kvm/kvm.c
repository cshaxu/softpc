#include "emulator/kvm/kvm_interface.h"
#include "lib/kvm-base/publisher_interface.h"
#include "lib/kvm-console/console_interface.h"
#include "lib/kvm-window/window_interface.h"
#include "lib/types/memory_interface.h"
#include "lib/types/text_interface.h"

struct emulator_kvm {
    emulator_kvm_selection selection;
    lib_bool fullscreen;
    kvm_window *window;
    kvm_console *console;
    emulator_kvm_options options;
    kvm_publisher *publisher;
    lib_u32 window_delivered_frame_sequence;
    lib_u32 console_delivered_frame_sequence;
};

lib_status emulator_kvm_create(const emulator_kvm_options *options, emulator_kvm **out_kvm)
{
    emulator_kvm *kvm = lib_allocate_zero(1u, sizeof(*kvm));
    *out_kvm = kvm;
    if (!kvm) return LIB_STATUS_NO_MEMORY;
    kvm->options = *options;
    kvm->selection = EMULATOR_KVM_CONSOLE;
    return LIB_STATUS_OK;
}

lib_status emulator_kvm_create_window(emulator_kvm *kvm, const char *title, lib_bool frozen)
{
    kvm_window_options options = { 0 };
    lib_status status;
    if (kvm->window != LIB_NULL) return LIB_STATUS_OK;
    options.component = kvm->options.window_input;
    options.initial_title = title;
    options.initial_frozen = frozen;
    options.keep_mouse_capture_on_unfocus = kvm->options.keep_mouse_capture_on_unfocus;
    options.content_policy = kvm->options.content_policy;
    status = kvm_window_create(&options, &kvm->window);
    if (status != LIB_STATUS_OK) return status;
    kvm->window_delivered_frame_sequence = 0u;
    return kvm->fullscreen ? kvm_window_set_fullscreen(kvm->window, LIB_TRUE) : LIB_STATUS_OK;
}

lib_status emulator_kvm_create_console(emulator_kvm *kvm)
{
    if (kvm->console != LIB_NULL) return LIB_STATUS_OK;
    lib_status status = kvm_console_create(&kvm->options.console_input, &kvm->console);
    if (status == LIB_STATUS_OK) kvm->console_delivered_frame_sequence = 0u;
    return status;
}

const emulator_kvm_selection *emulator_kvm_get_selection(const emulator_kvm *kvm)
{
    return &kvm->selection;
}

lib_status emulator_kvm_handle_hotkey(emulator_kvm *kvm,
    const kvm_input_event *event, lib_bool *out_handled)
{
    const char *id = (const char *)event->data.hotkey.identifier;
    *out_handled = LIB_TRUE;
    if (lib_text_compare(id, EMULATOR_KVM_TOGGLE_INTERFACE) == 0) {
        kvm->selection = kvm->selection == EMULATOR_KVM_CONSOLE ? EMULATOR_KVM_WINDOW : EMULATOR_KVM_CONSOLE;
    } else if (lib_text_compare(id, EMULATOR_KVM_TOGGLE_FULLSCREEN) == 0) {
        if (kvm->window && event->source_identity == kvm_window_source_identity(kvm->window)) {
            lib_status status = kvm_window_set_fullscreen(kvm->window, !kvm->fullscreen);
            if (status == LIB_STATUS_OK) kvm->fullscreen = !kvm->fullscreen;
            return status;
        }
    } else if (lib_text_compare(id, EMULATOR_KVM_RELEASE_MOUSE) == 0) {
        return emulator_kvm_release_window_mouse(kvm);
    } else {
        *out_handled = LIB_FALSE;
    }
    return LIB_STATUS_OK;
}

lib_status emulator_kvm_destroy_window(emulator_kvm *kvm)
{
    lib_status status = kvm_window_destroy(kvm->window);
    kvm->window = LIB_NULL;
    return status;
}

lib_status emulator_kvm_destroy_console(emulator_kvm *kvm)
{
    lib_status status = kvm_console_destroy(kvm->console);
    kvm->console = LIB_NULL;
    return status;
}

lib_status emulator_kvm_destroy(emulator_kvm *kvm)
{
    if (!kvm) return LIB_STATUS_OK;
    lib_status window = kvm->window ? emulator_kvm_destroy_window(kvm) : LIB_STATUS_OK;
    lib_status console = kvm->console ? emulator_kvm_destroy_console(kvm) : LIB_STATUS_OK;
    lib_release(kvm);
    return window != LIB_STATUS_OK ? window : console;
}

lib_console *emulator_kvm_console(emulator_kvm *kvm)
{
    return kvm->console ? kvm_console_get_console(kvm->console) : LIB_NULL;
}

lib_status emulator_kvm_set_title(emulator_kvm *kvm, const char *title)
{
    return kvm->window ? kvm_window_set_title(kvm->window, title) : LIB_STATUS_OK;
}

lib_status emulator_kvm_set_frozen(emulator_kvm *kvm, lib_bool frozen)
{
    return kvm->window ? kvm_window_set_frozen(kvm->window, frozen) : LIB_STATUS_OK;
}

lib_status emulator_kvm_request_ack(emulator_kvm *kvm, emulator_kvm_selection target)
{
    if (target == EMULATOR_KVM_WINDOW && kvm->window) return kvm_window_request_ack(kvm->window);
    if (target == EMULATOR_KVM_CONSOLE && kvm->console) return kvm_console_request_ack(kvm->console);
    return LIB_STATUS_INVALID_STATE;
}

lib_status emulator_kvm_bind_publisher(emulator_kvm *kvm, kvm_publisher *publisher)
{
    if (kvm->window || kvm->console) return LIB_STATUS_INVALID_STATE;
    kvm->publisher = publisher;
    return LIB_STATUS_OK;
}

lib_status emulator_kvm_publish_frame(emulator_kvm *kvm, lib_u32 sequence,
    lib_bool window, lib_bool console)
{
    lib_status status;
    if (!kvm->publisher) return LIB_STATUS_INVALID_ARGUMENT;
    if (console && kvm->console && kvm->console_delivered_frame_sequence != sequence) {
        status = kvm_console_publish_frame(kvm->console, kvm->publisher->console_frames);
        if (status != LIB_STATUS_OK) return status;
        kvm->console_delivered_frame_sequence = sequence;
    }
    if (window && kvm->window && kvm->window_delivered_frame_sequence != sequence) {
        status = kvm_window_publish_frame(kvm->window, kvm->publisher->frames);
        if (status != LIB_STATUS_OK) return status;
        kvm->window_delivered_frame_sequence = sequence;
    }
    return LIB_STATUS_OK;
}

lib_bool emulator_kvm_take_viewport(emulator_kvm *kvm, lib_u64 source_identity,
    kvm_window_viewport *out_viewport)
{
    return kvm->options.content_policy == KVM_WINDOW_CONTENT_ADAPTIVE &&
        kvm_window_take_viewport(kvm->window, source_identity, out_viewport);
}

lib_status emulator_kvm_release_window_mouse(emulator_kvm *kvm)
{
    return kvm == LIB_NULL || kvm->window == LIB_NULL ? LIB_STATUS_OK :
        kvm_window_release_mouse(kvm->window);
}
