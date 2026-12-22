#include "lib/types/scalar_interface.h"
#include "input.h"
#include <windows.h>

#include "../softpc.new/host/inc/nt_uis.h"

/* This is SoftPC's private guest-protocol adapter. Shared KVM values never
 * expose these Win32 constants; they reach KeyMsgToKeyCode only here. */
static WORD vm_keyboard_to_virtual_key(lib_u32 key)
{
    if ((key >= '0' && key <= '9') || (key >= 'A' && key <= 'Z'))
        return (WORD)key;
    if (key >= BASE_KEY_KEYPAD_0 && key <= BASE_KEY_KEYPAD_9)
        return (WORD)(VK_NUMPAD0 + key - BASE_KEY_KEYPAD_0);
    if (key >= BASE_KEY_F1 && key <= BASE_KEY_F12)
        return (WORD)(VK_F1 + key - BASE_KEY_F1);
    if (key >= BASE_KEY_F13 && key <= BASE_KEY_F24)
        return (WORD)(VK_F13 + key - BASE_KEY_F13);
    static const struct { base_key key; WORD vk; } special[] = {
        { ' ', VK_SPACE }, { ';', VK_OEM_1 },
        { '=', VK_OEM_PLUS }, { ',', VK_OEM_COMMA },
        { '-', VK_OEM_MINUS }, { '.', VK_OEM_PERIOD },
        { '/', VK_OEM_2 }, { '`', VK_OEM_3 },
        { '[', VK_OEM_4 }, { '\\', VK_OEM_5 },
        { ']', VK_OEM_6 }, { '\'', VK_OEM_7 },
        { BASE_KEY_BACKSPACE, VK_BACK }, { BASE_KEY_TAB, VK_TAB },
        { BASE_KEY_ENTER, VK_RETURN }, { BASE_KEY_ESCAPE, VK_ESCAPE },
        { BASE_KEY_SHIFT, VK_SHIFT }, { BASE_KEY_CONTROL, VK_CONTROL },
        { BASE_KEY_ALT, VK_MENU }, { BASE_KEY_CAPS_LOCK, VK_CAPITAL },
        { BASE_KEY_NUM_LOCK, VK_NUMLOCK }, { BASE_KEY_SCROLL_LOCK, VK_SCROLL },
        { BASE_KEY_BREAK, VK_CANCEL }, { BASE_KEY_PAUSE, VK_PAUSE },
        { BASE_KEY_PRINT_SCREEN, VK_SNAPSHOT }, { BASE_KEY_HOME, VK_HOME },
        { BASE_KEY_END, VK_END }, { BASE_KEY_PAGE_UP, VK_PRIOR },
        { BASE_KEY_PAGE_DOWN, VK_NEXT }, { BASE_KEY_LEFT, VK_LEFT },
        { BASE_KEY_UP, VK_UP }, { BASE_KEY_RIGHT, VK_RIGHT },
        { BASE_KEY_DOWN, VK_DOWN }, { BASE_KEY_INSERT, VK_INSERT },
        { BASE_KEY_DELETE, VK_DELETE }, { BASE_KEY_LEFT_WINDOWS, VK_LWIN },
        { BASE_KEY_RIGHT_WINDOWS, VK_RWIN }, { BASE_KEY_MENU, VK_APPS },
        { BASE_KEY_KEYPAD_MULTIPLY, VK_MULTIPLY }, { BASE_KEY_KEYPAD_ADD, VK_ADD },
        { BASE_KEY_KEYPAD_SUBTRACT, VK_SUBTRACT }, { BASE_KEY_KEYPAD_DECIMAL, VK_DECIMAL },
        { BASE_KEY_KEYPAD_DIVIDE, VK_DIVIDE },
    };
    for (lib_size i = 0; i < sizeof(special) / sizeof(special[0]); ++i)
        if (special[i].key == key) return special[i].vk;
    return 0u;
}

int vm_keyboard_inject_machine_event(softpc_machine *machine,
    const kvm_input_event *event)
{
    KEY_EVENT_RECORD copy;
    BYTE key_number;

    if (machine == NULL || event == NULL ||
        event->type != KVM_EVENT_KEY) return 0;
    ZeroMemory(&copy, sizeof(copy));
    copy.bKeyDown = event->data.key.pressed != 0;
    copy.wVirtualKeyCode = vm_keyboard_to_virtual_key(event->data.key.key);
    if (copy.wVirtualKeyCode == 0u) return 0;
    copy.wVirtualScanCode = (WORD)(event->data.key.scan_code & 0xffu);
    if ((event->data.key.flags & BASE_KEY_FLAG_EXTENDED) != 0u)
        copy.dwControlKeyState |= ENHANCED_KEY;
    key_number = KeyMsgToKeyCode(&copy);
    return key_number != 0u && softpc_machine_key_number(machine, key_number,
        (lib_u8)!copy.bKeyDown) == SOFTPC_MACHINE_OK;
}
