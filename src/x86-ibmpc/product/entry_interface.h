#ifndef X86_IBMPC_PRODUCT_ENTRY_INTERFACE_H
#define X86_IBMPC_PRODUCT_ENTRY_INTERFACE_H

#include "x86-ibmpc/product/command_interface.h"
#include "x86-ibmpc/product/hotkey_interface.h"
#include "x86-debug/product/debug_interface.h"
#include "emulator/product/machine_interface.h"
#include "kvm/session/session_interface.h"

typedef struct x86_ibmpc_product_extensions {
    x86_ibmpc_product_command_extension_submit submit;
    x86_ibmpc_product_command_snapshot_submit submit_snapshot;
    /* Command rows only: Product supplies the title, canonical rows, blank
     * separators and shared hotkey section around this App-owned middle. */
    emulator_product_help_map help;
    /* Borrowed until the Product run finishes. */
    const x86_ibmpc_product_hotkey *hotkeys;
    lib_size hotkey_count;
    x86_ibmpc_product_hotkey_submit submit_hotkey;
    void *context;
} x86_ibmpc_product_extensions;

/* Stable caller storage for both policies until the provider is disposed. */
typedef struct x86_ibmpc_product_context {
    emulator_machine *machine;
    x86_debug *debug;
    lib_bool debug_active;
    char debug_prompt[X86_DEBUG_PROMPT_CAPACITY];
    emulator_product_monitor_provider monitor;
    kvm_hotkey_registry hotkey_registry;
    emulator_product_help_row hotkey_help[KVM_HOTKEY_CAPACITY];
    x86_ibmpc_product_extensions extensions;
} x86_ibmpc_product_context;

lib_status x86_ibmpc_product_initialize(x86_ibmpc_product_context *product,
    emulator_machine *machine, const x86_ibmpc_product_extensions *extensions,
    emulator_session_command_provider *provider);
void x86_ibmpc_product_dispose(x86_ibmpc_product_context *product);

/* App has already interpreted its configuration. Product sees only the
 * choices required to compose Emulator Session/UI; this is not an Emulator UI
 * instance and Product remains its sole creator. */
typedef struct x86_ibmpc_product_ui_options {
    lib_bool console_control;
    /* Session binds the input sinks for both leaves. Leave them zero. */
    kvm_session_options kvm;
} x86_ibmpc_product_ui_options;

typedef lib_status (*x86_ibmpc_product_extensions_configure)(
    emulator_product_machine *machine,
    x86_ibmpc_product_extensions *out_extensions);

/* Both App-composed values are transferred to Product. It does not receive an
 * App configuration object, loader callback, or machine-construction API. */
typedef struct x86_ibmpc_product_definition {
    const char *name;
    const char *banner;
    const char *build_timestamp;
    /* PC Product supplies map_state and state_context on its own copy. */
    emulator_product_machine machine;
    x86_ibmpc_product_ui_options ui;
    x86_ibmpc_product_extensions_configure configure_extensions;
} x86_ibmpc_product_definition;

/* Sole PC process body. Returns the existing process success/failure code. */
lib_i32 x86_ibmpc_product_run(const x86_ibmpc_product_definition *definition);

#endif
