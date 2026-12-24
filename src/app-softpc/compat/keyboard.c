#include "mirror_types_interface.h"
#include "host_def.h"
#include "platform_interface.h"
#include "keyboard.h"
#include "nt_uis.h"
#include "keyba.h"

extern void host_key_down(int key);
extern void host_key_up(int key);
extern unsigned char output_contents;

static void app_softpc_compat_keyboard_host_void(void)
{
}

static void app_softpc_compat_keyboard_host_lights()
{
}

KEYBDFUNCS app_softpc_compat_keyboard_host_functions = {
    app_softpc_compat_keyboard_host_void,
    app_softpc_compat_keyboard_host_void,
    app_softpc_compat_keyboard_host_void,
    app_softpc_compat_keyboard_host_void,
    app_softpc_compat_keyboard_host_lights,
    app_softpc_compat_keyboard_host_lights};

SHORT host_error(error_number, options, app_softpc_compat_extra_text)
int error_number;
int options;
char *app_softpc_compat_extra_text;
{
    UNUSED(error_number);
    UNUSED(options);
    UNUSED(app_softpc_compat_extra_text);
    return 0;
}

void app_softpc_compat_platform_keyboard_discard_stale_output(void)
{
    /* The original reset clears the 8042 full/status state but retains the
       backing data byte. After the host drops a completed run's IRQ1, that
       byte must not be observable through a spurious acknowledgement in the
       new cold run. */
    output_contents = 0u;
}

int app_softpc_compat_platform_keyboard_key(int key, int released)
{
    if (key <= 0)
        return 0;
    if (released)
        host_key_up(key);
    else
        host_key_down(key);
    return 1;
}

int app_softpc_compat_platform_keyboard_scancode(IU8 scan_code)
{
    KEY_EVENT_RECORD event = { 0 };
    event.wVirtualScanCode = scan_code & 0x7fu;
    return app_softpc_compat_platform_keyboard_key(KeyMsgToKeyCode(&event),
        (scan_code & 0x80u) != 0u);
}
