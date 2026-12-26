#include "lib/types/memory_interface.h"
#include "input.h"
#include "compat/platform_interface.h"

static int app_softpc_machine_vm_keyboard_known_key(lib_key key)
{
    static const lib_key ranges[][2] = {
        { 'A', 'Z' }, { '0', '9' }, { LIB_KEY_ENTER, LIB_KEY_DELETE },
        { LIB_KEY_ESCAPE, LIB_KEY_BREAK }, { LIB_KEY_KEYPAD_0, LIB_KEY_KEYPAD_DIVIDE },
        { LIB_KEY_F1, LIB_KEY_F12 }, { LIB_KEY_F13, LIB_KEY_F24 }
    };
    static const char punctuation[] = " ;=,-./`[\\]'";
    for (lib_size i = 0; i < sizeof(ranges) / sizeof(ranges[0]); ++i)
        if (key >= ranges[i][0] && key <= ranges[i][1]) return 1;
    return key < 128u && lib_memory_find(punctuation, (int)key, sizeof(punctuation) - 1u) != NULL;
}

int app_softpc_machine_vm_keyboard_inject_machine_event(app_softpc_machine *machine,
    const kvm_types_input_event *event)
{
    if (machine == NULL || event == NULL ||
        event->type != KVM_TYPES_EVENT_KEY || !app_softpc_machine_vm_keyboard_known_key(event->data.key.key)) return 0;
    const lib_key_event *key = &event->data.key;
    lib_u8 number = app_softpc_compat_platform_keyboard_number((lib_u8)key->scan_code,
        (key->flags & LIB_KEY_FLAG_EXTENDED) != 0u, key->key == LIB_KEY_PAUSE);
    return app_softpc_machine_key_number(machine, number, !key->pressed) == APP_SOFTPC_MACHINE_OK;
}
