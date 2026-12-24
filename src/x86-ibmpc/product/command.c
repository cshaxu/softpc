#include "lib/types/file_interface.h"
#include "x86-ibmpc/product/product.h"

_Static_assert(EMULATOR_SESSION_PROMPT_CAPACITY >= X86_DEBUG_PROMPT_CAPACITY,
               "Session prompt must hold debugger continuation prompts");

static void x86_ibmpc_product_command_set_prompt(const x86_ibmpc_product_context *product,
    emulator_session_command_result *out)
{
    (void)lib_c_snprintf(out->prompt, sizeof(out->prompt), "%s",
        product->debug_active ? product->debug_prompt :
            EMULATOR_SESSION_MONITOR_PROMPT);
}

static void x86_ibmpc_product_command_message(emulator_session_command_result *out,
    const char *text)
{
    (void)lib_c_snprintf(out->text, sizeof(out->text), "%s\r\n", text);
    out->arm_prompt = LIB_TRUE;
}

static lib_bool x86_ibmpc_product_command_submit_extension(void *opaque,
    emulator_session_machine_state state, const char *name,
    const emulator_product_monitor_arguments *arguments,
    emulator_session_command_result *out)
{
    x86_ibmpc_product_context *product = opaque;

    return product->extensions.submit != LIB_NULL &&
        product->extensions.submit(product->extensions.context, product->machine,
            state, name, arguments, out);
}

static lib_bool x86_ibmpc_product_command_submit_fixed(void *opaque,
    emulator_product_monitor_command fixed_command,
    emulator_session_machine_state state, const emulator_product_monitor_arguments *arguments,
    emulator_session_command_result *out)
{
    x86_ibmpc_product_context *product = opaque;

    if (fixed_command == EMULATOR_PRODUCT_MONITOR_COMMAND_SAVE ||
        fixed_command == EMULATOR_PRODUCT_MONITOR_COMMAND_LOAD)
        return product->extensions.submit_snapshot != LIB_NULL &&
            product->extensions.submit_snapshot(product->extensions.context,
                product->machine, fixed_command, state, arguments, out);
    if (fixed_command == EMULATOR_PRODUCT_MONITOR_COMMAND_DEBUG) {
        if (x86_debug_open(product->debug, product->machine) != LIB_STATUS_OK) {
            x86_ibmpc_product_command_message(out, "Cannot open debugger.");
            return LIB_TRUE;
        }
        product->debug_active = LIB_TRUE;
        (void)lib_c_snprintf(product->debug_prompt, sizeof(product->debug_prompt), "-");
        out->arm_prompt = LIB_TRUE;
        x86_ibmpc_product_command_set_prompt(product, out);
        return LIB_TRUE;
    }
    return LIB_FALSE;
}

static void x86_ibmpc_product_command_copy_debug(x86_ibmpc_product_context *product,
    emulator_session_machine_state state, const x86_debug_result *result,
    lib_status status, emulator_session_command_result *out)
{
    if (status != LIB_STATUS_OK)
        *out = (emulator_session_command_result){0};
    if (status == LIB_STATUS_INVALID_ARGUMENT) {
        x86_debug_close(product->debug);
        product->debug_active = LIB_FALSE;
        x86_ibmpc_product_command_message(out, "Invalid debug context.");
        x86_ibmpc_product_command_set_prompt(product, out);
        return;
    }
    if (!result->prompt_ready) {
        if (out->arm_prompt) x86_ibmpc_product_command_set_prompt(product, out);
        return;
    }
    out->detail = result->text;
    (void)lib_c_snprintf(product->debug_prompt, sizeof(product->debug_prompt), "%s", result->prompt);
    if (!result->keep_active) {
        x86_debug_close(product->debug);
        product->debug_active = LIB_FALSE;
    }
    if (result->lifecycle_request == X86_DEBUG_LIFECYCLE_RESUME &&
        state == EMULATOR_SESSION_MACHINE_PAUSED)
        out->request = EMULATOR_SESSION_REQUEST_RESUME;
    else if (result->lifecycle_request != X86_DEBUG_LIFECYCLE_NONE)
        (void)lib_c_snprintf(out->text, sizeof(out->text), "Debug lifecycle request is not applicable.");
    out->arm_prompt = out->request == EMULATOR_SESSION_REQUEST_NONE;
    x86_ibmpc_product_command_set_prompt(product, out);
}

static void x86_ibmpc_product_command_reject_line(void *opaque,
    emulator_session_command_result *out_result)
{
    emulator_product_monitor_provider *monitor = opaque;

    emulator_product_monitor_provider_reject_line(monitor, out_result);
    x86_ibmpc_product_command_set_prompt(monitor->context, out_result);
}

static void x86_ibmpc_product_command_submit_line(void *opaque,
    emulator_session_machine_state state, const char *line,
    emulator_session_command_result *out_result)
{
    emulator_product_monitor_provider *monitor = opaque;
    x86_ibmpc_product_context *product = monitor->context;

    if (product->debug_active) {
        x86_debug_result result = {0};
        lib_status status = x86_debug_submit_line(product->debug, line, &result);
        *out_result = (emulator_session_command_result){0};
        x86_ibmpc_product_command_copy_debug(product, state, &result, status, out_result);
        return;
    }
    emulator_product_monitor_provider_submit_line(opaque, state, line, out_result);
}

static void x86_ibmpc_product_command_note_runtime(void *opaque,
    emulator_session_machine_state prior, emulator_session_machine_state completed,
    emulator_session_command_result *out_result)
{
    emulator_product_monitor_provider *monitor = opaque;
    x86_ibmpc_product_context *product = monitor->context;

    emulator_product_monitor_provider_note_runtime(monitor, prior, completed, out_result);
    if (product->debug_active) {
        static const x86_debug_machine_state states[] = {
            [EMULATOR_SESSION_MACHINE_INIT] = X86_DEBUG_MACHINE_STOPPED,
            [EMULATOR_SESSION_MACHINE_STOPPED] = X86_DEBUG_MACHINE_STOPPED,
            [EMULATOR_SESSION_MACHINE_RUNNING] = X86_DEBUG_MACHINE_RUNNING,
            [EMULATOR_SESSION_MACHINE_PAUSED] = X86_DEBUG_MACHINE_PAUSED,
            [EMULATOR_SESSION_MACHINE_ERROR] = X86_DEBUG_MACHINE_FAULT,
            [EMULATOR_SESSION_MACHINE_RESET_COMPLETED] = X86_DEBUG_MACHINE_RESET
        };
        x86_debug_result result = {0};
        lib_status status = x86_debug_observe_machine(product->debug, states[completed], LIB_STATUS_OK, &result);
        x86_ibmpc_product_command_copy_debug(product, completed, &result, status, out_result);
    }
}

lib_status x86_ibmpc_product_command_initialize(x86_ibmpc_product_context *product,
    emulator_session_command_provider *provider)
{
    product->monitor.extension_commands = product->extensions.help;
    product->monitor.submit_fixed = x86_ibmpc_product_command_submit_fixed;
    product->monitor.submit_extension = x86_ibmpc_product_command_submit_extension;
    provider->open = emulator_product_monitor_provider_open;
    provider->reject_line = x86_ibmpc_product_command_reject_line;
    provider->submit_line = x86_ibmpc_product_command_submit_line;
    provider->note_runtime = x86_ibmpc_product_command_note_runtime;
    return x86_debug_create(&product->debug);
}

void x86_ibmpc_product_dispose(x86_ibmpc_product_context *product)
{
    if (product != LIB_NULL)
        x86_debug_destroy(product->debug);
}
