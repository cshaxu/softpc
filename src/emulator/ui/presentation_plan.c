#include "emulator/ui/ui_interface.h"
#include "lib/types/text_interface.h"

lib_bool emulator_ui_handle_hotkey(emulator_ui_selection *selection,
    const kvm_input_event *event)
{
    if (lib_text_compare((const char *)event->data.hotkey.identifier,
            EMULATOR_UI_TOGGLE_INTERFACE) != 0) return LIB_FALSE;
    *selection = *selection == EMULATOR_UI_CONSOLE ? EMULATOR_UI_WINDOW : EMULATOR_UI_CONSOLE;
    return LIB_TRUE;
}

emulator_ui_presentation_plan emulator_ui_derive_presentation(
    emulator_ui_selection selection, lib_bool console_control,
    emulator_ui_state state, lib_bool frame_available, lib_bool graphics)
{
    lib_bool running = state == EMULATOR_UI_STATE_RUNNING;
    lib_bool window = selection == EMULATOR_UI_WINDOW;
    /* Keep the cooked reader until a Console guest supplies its first frame. */
    lib_bool raw = running && !window && frame_available && !(graphics && console_control);
    return (emulator_ui_presentation_plan) {
        (running || state == EMULATOR_UI_STATE_PAUSED) && (window || graphics),
        raw, !raw
    };
}
