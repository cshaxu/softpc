#include "mirror_types_interface.h"
#include "host_def.h"
#include "platform_interface.h"
#include "keyboard.h"
#include "nt_uis.h"
#include "keyba.h"

extern void host_key_down(int key);
extern void host_key_up(int key);
extern unsigned char output_contents;

static void softpc_keyboard_host_void(void)
{
}

static void softpc_keyboard_host_lights()
{
}

KEYBDFUNCS softpc_keyboard_host_functions = {
    softpc_keyboard_host_void,
    softpc_keyboard_host_void,
    softpc_keyboard_host_void,
    softpc_keyboard_host_void,
    softpc_keyboard_host_lights,
    softpc_keyboard_host_lights};

SHORT host_error(error_number, options, extra_text)
int error_number;
int options;
char *extra_text;
{
    UNUSED(error_number);
    UNUSED(options);
    UNUSED(extra_text);
    return 0;
}

void softpc_platform_keyboard_discard_stale_output(void)
{
    /* The original reset clears the 8042 full/status state but retains the
       backing data byte. After the host drops a completed run's IRQ1, that
       byte must not be observable through a spurious acknowledgement in the
       new cold run. */
    output_contents = 0u;
}

int softpc_platform_keyboard_key(int key, int released)
{
    if (key <= 0)
        return 0;
    if (released)
        host_key_up(key);
    else
        host_key_down(key);
    return 1;
}

int softpc_platform_keyboard_scancode(IU8 scan_code)
{
    KEY_EVENT_RECORD event = { 0 };
    event.wVirtualScanCode = scan_code & 0x7fu;
    return softpc_platform_keyboard_key(KeyMsgToKeyCode(&event),
        (scan_code & 0x80u) != 0u);
}
