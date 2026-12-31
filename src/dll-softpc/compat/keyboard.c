#include "mirror_types_interface.h"
#include "host_def.h"
#include "platform_interface.h"
#include "keyboard.h"
#include "nt_uis.h"
#include "keyba.h"

extern void host_key_down(int key);
extern void host_key_up(int key);
extern unsigned char output_contents;

static void dll_softpc_compat_keyboard_host_void(void)
{
}

static void dll_softpc_compat_keyboard_host_lights()
{
}

KEYBDFUNCS dll_softpc_compat_keyboard_host_functions = {
    dll_softpc_compat_keyboard_host_void,
    dll_softpc_compat_keyboard_host_void,
    dll_softpc_compat_keyboard_host_void,
    dll_softpc_compat_keyboard_host_void,
    dll_softpc_compat_keyboard_host_lights,
    dll_softpc_compat_keyboard_host_lights};

SHORT host_error(error_number, options, dll_softpc_compat_extra_text)
int error_number;
int options;
char *dll_softpc_compat_extra_text;
{
    UNUSED(error_number);
    UNUSED(options);
    UNUSED(dll_softpc_compat_extra_text);
    return 0;
}

void dll_softpc_compat_platform_keyboard_discard_stale_output(void)
{
    /* The original reset clears the 8042 full/status state but retains the
       backing data byte. After the host drops a completed run's IRQ1, that
       byte must not be observable through a spurious acknowledgement in the
       new cold run. */
    output_contents = 0u;
}

int dll_softpc_compat_platform_keyboard_key(int key, int released)
{
    if (key <= 0)
        return 0;
    if (released)
        host_key_up(key);
    else
        host_key_down(key);
    return 1;
}

lib_u8 dll_softpc_compat_platform_keyboard_number(lib_u8 scan_code, lib_bool extended, lib_bool pause)
{
    KEY_EVENT_RECORD event = { 0 };
    event.wVirtualScanCode = scan_code;
    if (extended) event.dwControlKeyState = ENHANCED_KEY;
    /* Pause and Num Lock share scan 45h. Only Pause needs a virtual key. */
    if (pause) event.wVirtualKeyCode = VK_PAUSE;
    return KeyMsgToKeyCode(&event);
}

int dll_softpc_compat_platform_keyboard_scancode(IU8 scan_code)
{
    lib_u8 number = dll_softpc_compat_platform_keyboard_number(scan_code & 0x7fu, LIB_FALSE, LIB_FALSE);
    return dll_softpc_compat_platform_keyboard_key(number, (scan_code & 0x80u) != 0u);
}
