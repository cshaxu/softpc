#include "ibmpc-product/floppy_interface.h"
#include "lib/types/scalar_interface.h"
#include "lib/types/file_interface.h"
#include "emulator/snapshot/snapshot_interface.h"

#include "extensions_interface.h"

static void dll_softpc_product_extension_message(const char *message,
    emulator_session_command_result *out_result)
{
    (void)lib_c_snprintf(out_result->text, sizeof(out_result->text), "%s\r\n",
        message);
    out_result->arm_prompt = LIB_TRUE;
}

static const char *dll_softpc_product_extension_save(emulator_machine *machine,
    emulator_session_machine_state state, const char *path)
{
    if (!*path) return "Usage: save <file>";
    if (state != EMULATOR_SESSION_MACHINE_RUNNING &&
        state != EMULATOR_SESSION_MACHINE_PAUSED) {
        return "Machine is stopped; use start before save.";
    }
    return emulator_snapshot_save(machine, path) == LIB_STATUS_OK ?
        "Machine saved and paused." : "Cannot save machine state.";
}

static const char *dll_softpc_product_extension_load(emulator_machine *machine,
    emulator_session_machine_state state, const char *path)
{
    if (!*path) return "Usage: load <file>";
    if (state != EMULATOR_SESSION_MACHINE_INIT &&
        state != EMULATOR_SESSION_MACHINE_STOPPED) {
        return state == EMULATOR_SESSION_MACHINE_RUNNING ?
            "Machine is running; stop it before load." :
            "Machine is paused; stop it before load.";
    }
    return emulator_snapshot_load(machine, path) == LIB_STATUS_OK ?
        "Machine loaded and paused." : "Cannot load machine state.";
}

static lib_bool dll_softpc_product_extension_submit_snapshot(void *context,
    emulator_machine *machine, emulator_product_monitor_command command,
    emulator_session_machine_state state,
    const emulator_product_monitor_arguments *arguments,
    emulator_session_command_result *out_result)
{
    const char *path;
    (void)context;
    path = arguments->count == 1u ? arguments->values[0] : "";
    if (command == EMULATOR_PRODUCT_MONITOR_COMMAND_SAVE)
        dll_softpc_product_extension_message(dll_softpc_product_extension_save(machine, state, path), out_result);
    else if (command == EMULATOR_PRODUCT_MONITOR_COMMAND_LOAD)
        dll_softpc_product_extension_message(dll_softpc_product_extension_load(machine, state, path), out_result);
    else return LIB_FALSE;
    return LIB_TRUE;
}

lib_status dll_softpc_product_configure_extensions(const emulator_product_machine *machine,
    ibmpc_product_extensions *out_extensions)
{
    (void)machine;
    *out_extensions = (ibmpc_product_extensions){ .command = ibmpc_product_floppy };
    out_extensions->command.submit_snapshot = dll_softpc_product_extension_submit_snapshot;
    return LIB_STATUS_OK;
}
