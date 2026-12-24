#include "lib/types/text_interface.h"
#include "x86-ibmpc/product/hotkey_interface.h"
#include "x86-ibmpc/product/product.h"

typedef struct {
    lib_u32 scan;
    lib_key key;
    lib_bool pressed;
} key_transition;

static lib_bool send_keys(emulator_machine *machine, const key_transition *keys, lib_size count)
{
    for (lib_size i = 0; i < count; ++i) {
        lib_status status;
        kvm_input_event event = { .type = KVM_EVENT_KEY };
        event.data.key.scan_code = keys[i].scan & 0xffu;
        event.data.key.key = keys[i].key;
        event.data.key.flags = (keys[i].scan & 0x0100u) ? LIB_KEY_FLAG_EXTENDED : 0u;
        event.data.key.pressed = keys[i].pressed;
        status = emulator_machine_enqueue_input(machine, &event);
        if (status != LIB_STATUS_OK && status != LIB_STATUS_INVALID_STATE) return LIB_FALSE;
    }
    return LIB_TRUE;
}

static lib_bool x86_ibmpc_product_hotkey_submit_ctrl_alt_del(emulator_machine *machine)
{
    static const key_transition keys[] = {
        { 0x1d, LIB_KEY_CONTROL, LIB_TRUE }, { 0x38, LIB_KEY_ALT, LIB_TRUE },
        { 0x153, LIB_KEY_DELETE, LIB_TRUE }, { 0x153, LIB_KEY_DELETE, LIB_FALSE },
        { 0x38, LIB_KEY_ALT, LIB_FALSE }, { 0x1d, LIB_KEY_CONTROL, LIB_FALSE }
    };
    return send_keys(machine, keys, sizeof(keys) / sizeof(keys[0]));
}

static lib_bool x86_ibmpc_product_hotkey_submit_alt_tab(emulator_machine *machine)
{
    static const key_transition keys[] = {
        { 0x1d, LIB_KEY_CONTROL, LIB_FALSE }, { 0x38, LIB_KEY_ALT, LIB_FALSE },
        { 0x38, LIB_KEY_ALT, LIB_TRUE }, { 0x0fu, LIB_KEY_TAB, LIB_TRUE },
        { 0x0fu, LIB_KEY_TAB, LIB_FALSE }, { 0x38, LIB_KEY_ALT, LIB_FALSE }
    };
    return send_keys(machine, keys, sizeof(keys) / sizeof(keys[0]));
}

lib_bool x86_ibmpc_product_hotkey_handle(emulator_machine *machine,
    emulator_session_machine_state state, const lib_u8 *identifier,
    emulator_session_command_result *out_result)
{
    const char *name;
    *out_result = (emulator_session_command_result) { 0 };
    if (identifier == LIB_NULL) return LIB_FALSE;
    name = (const char *)identifier;
    if (state != EMULATOR_SESSION_MACHINE_RUNNING) return LIB_TRUE;
    if (lib_text_compare(name, "send-ctrl-alt-del") == 0)
        return x86_ibmpc_product_hotkey_submit_ctrl_alt_del(machine);
    if (lib_text_compare(name, "send-alt-tab") == 0)
        return x86_ibmpc_product_hotkey_submit_alt_tab(machine);
    return LIB_TRUE;
}

static const x86_ibmpc_product_hotkey x86_ibmpc_product_hotkey_builtin[] = {
    {{"Ctrl+Alt+I", "switch Console / Window"},
        {'I', LIB_KEY_MODIFIER_CONTROL | LIB_KEY_MODIFIER_ALT, KVM_TOGGLE_INTERFACE, LIB_TRUE}},
    {{"Ctrl+Alt+F", "toggle fullscreen (Window only)"},
        {'F', LIB_KEY_MODIFIER_CONTROL | LIB_KEY_MODIFIER_ALT, KVM_TOGGLE_FULLSCREEN, LIB_TRUE}},
    {{"Ctrl+Alt+M", "release captured mouse"},
        {'M', LIB_KEY_MODIFIER_CONTROL | LIB_KEY_MODIFIER_ALT, KVM_RELEASE_MOUSE, LIB_FALSE}},
    {{"Ctrl+Alt+P", "pause or resume"},
        {'P', LIB_KEY_MODIFIER_CONTROL | LIB_KEY_MODIFIER_ALT, "pause-toggle", LIB_FALSE}},
    {{"Ctrl+Alt+D", "send Ctrl+Alt+Del to the guest"},
        {'D', LIB_KEY_MODIFIER_CONTROL | LIB_KEY_MODIFIER_ALT, "send-ctrl-alt-del", LIB_FALSE}},
    {{"Ctrl+Alt+T", "send Alt+Tab to the guest"},
        {'T', LIB_KEY_MODIFIER_CONTROL | LIB_KEY_MODIFIER_ALT, "send-alt-tab", LIB_FALSE}}
};

static lib_status x86_ibmpc_product_hotkey_register(kvm_hotkey_registry *registry,
    const kvm_hotkey_registration *binding)
{
    const char *identifier = (const char *)binding->identifier;

    if (identifier[0] == '\0') return LIB_STATUS_INVALID_ARGUMENT;
    for (lib_u32 index = 0u; index < registry->count; ++index)
        if (lib_text_compare_n(identifier, (const char *)registry->entries[index].identifier,
                sizeof(binding->identifier)) == 0)
            return LIB_STATUS_INVALID_STATE;
    return kvm_hotkey_registry_register(registry, binding);
}

lib_status x86_ibmpc_product_hotkey_configure(x86_ibmpc_product_context *product)
{
    const lib_size builtins = sizeof(x86_ibmpc_product_hotkey_builtin) /
        sizeof(x86_ibmpc_product_hotkey_builtin[0]);
    const x86_ibmpc_product_extensions *extensions = &product->extensions;

    if (extensions->hotkey_count > KVM_HOTKEY_CAPACITY - builtins)
        return LIB_STATUS_LIMIT_EXCEEDED;
    if (extensions->hotkey_count != 0u && extensions->hotkeys == LIB_NULL)
        return LIB_STATUS_INVALID_ARGUMENT;

    kvm_hotkey_registry_initialize(&product->hotkey_registry);
    for (lib_size index = 0u; index < builtins + extensions->hotkey_count; ++index) {
        const x86_ibmpc_product_hotkey *hotkey = index < builtins ?
            &x86_ibmpc_product_hotkey_builtin[index] : &extensions->hotkeys[index - builtins];

        if (hotkey->registration.key != 0u) {
            lib_status status;

            if (index >= builtins && extensions->submit_hotkey == LIB_NULL)
                return LIB_STATUS_INVALID_ARGUMENT;
            status = x86_ibmpc_product_hotkey_register(&product->hotkey_registry,
                &hotkey->registration);
            if (status != LIB_STATUS_OK) return status;
        }
        product->hotkey_help[index] = hotkey->help;
    }
    product->monitor.hotkeys = (emulator_product_help_map){
        product->hotkey_help, builtins + extensions->hotkey_count};
    return LIB_STATUS_OK;
}

lib_bool x86_ibmpc_product_hotkey_dispatch(void *opaque,
    emulator_session_machine_state state, const lib_u8 *identifier,
    emulator_session_command_result *out)
{
    emulator_product_monitor_provider *monitor = opaque;
    x86_ibmpc_product_context *product = monitor->context;
    if (identifier == LIB_NULL) return LIB_FALSE;
    if (lib_text_compare((const char *)identifier, "pause-toggle") == 0)
        return emulator_product_monitor_request_lifecycle(monitor,
            state == EMULATOR_SESSION_MACHINE_PAUSED ? EMULATOR_PRODUCT_MONITOR_COMMAND_RESUME :
                EMULATOR_PRODUCT_MONITOR_COMMAND_PAUSE, state, out);
    for (lib_size index = 0u; index < product->extensions.hotkey_count; ++index) {
        const kvm_hotkey_registration *binding = &product->extensions.hotkeys[index].registration;

        if (binding->key != 0u &&
            lib_text_compare((const char *)identifier, (const char *)binding->identifier) == 0) {
            *out = (emulator_session_command_result){0};
            return product->extensions.submit_hotkey(product->extensions.context,
                product->machine, state, (const char *)identifier, out);
        }
    }
    return x86_ibmpc_product_hotkey_handle(product->machine, state,
        identifier, out);
}
