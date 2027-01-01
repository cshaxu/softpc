# Repository contract between the imported host, input and presentation owners.
set(frontend_areas emulator/session emulator/control kvm/session)
macro(softpc_frontend_input path name)
    set(frontend_${path} ${name})
    list(APPEND frontend_inputs ${name})
endmacro()
softpc_frontend_input(emulator/product/composition.c shared_product_composition)
softpc_frontend_input(kvm/window/window_interface.h window_header)
softpc_frontend_input(kvm/window/window.c window_source)
softpc_frontend_input(kvm/window/worker.c window_worker)
softpc_frontend_input(kvm/types/event_interface.h kvm_event_header)
softpc_frontend_input(lib/window/win32/component.c native_window_source)
softpc_frontend_input(kvm/console/worker.c console_frontend)
softpc_frontend_input(kvm/base/component_interface.h component_header)
softpc_frontend_input(kvm/session/session_interface.h session_header)
softpc_frontend_input(emulator/control/control_interface.h control_header)
softpc_frontend_input(emulator/session/session.c session_source)
softpc_frontend_input(lib/console-broker/console_interface.h broker_header)
softpc_frontend_input(lib/console-broker/console.c broker_source)

# Check component vocabulary, not file layout or spellings of local variables.
# Behavioral matrices cover the mapping between inputs, plans and actions.
function(softpc_check_frontend_owner owner source)
    lib_c_tokens(tokens "${source}")
    if(owner STREQUAL "emulator/session")
        set(required kvm_session_route_for kvm_session_next_action "KVM_TYPES_INPUT_(WINDOW|CONSOLE)"
            emulator_control_initialize lib_console_broker_replace)
        set(forbidden "(lib_)?console_broker_cooked|emulator_session_derive_presentation|emulator_(session_)?presentation_(plan|input_context)|console_status_surface|monitor_console_enabled|from_console|(lib_)?console_broker_(request|cancel)_cooked_line")
    elseif(owner STREQUAL "emulator/control")
        set(required lib_console_broker_request_cooked_line lib_console_broker_cancel_cooked_line lib_console_write_text)
        set(forbidden "(lib_)?console_broker_(create|destroy|replace)")
    elseif(owner STREQUAL "kvm/session")
        set(required kvm_session_route_for kvm_session_next_action)
        set(forbidden "(lib_)?console_broker_[a-zA-Z0-9_]+|console_control|emulator_[a-zA-Z0-9_]+")
    endif()
    if(tokens MATCHES "(^|[^a-zA-Z0-9_])(${forbidden})([^a-zA-Z0-9_]|$)")
        softpc_reject("Foreign frontend responsibility in ${owner}: ${CMAKE_MATCH_2}")
    endif()
    foreach(symbol IN LISTS required)
        if(NOT tokens MATCHES "(^|[^a-zA-Z0-9_])${symbol}([^a-zA-Z0-9_]|$)")
            softpc_reject("Missing frontend contract in ${owner}: ${symbol}")
        endif()
    endforeach()
endfunction()

function(softpc_check_frontend_contract name body)
    lib_c_tokens(tokens "${body}")
    string(REGEX MATCH "${id_start}struct[ \t\r\n]+${name}[ \t\r\n]*[{]" opening "${tokens}")
    if(NOT opening)
        softpc_reject("Missing frontend struct: ${name}")
    endif()
    # Only direct members satisfy required fields. Forbidden names also apply inside payloads.
    string(FIND "${tokens}" "${opening}" start)
    string(LENGTH "${opening}" length)
    math(EXPR start "${start} + ${length}")
    string(SUBSTRING "${tokens}" ${start} -1 tail)
    set(fields "")
    set(members "")
    set(depth 1)
    while(depth)
        string(REGEX MATCH "^[^{}]*[{}]" part "${tail}")
        if(part STREQUAL "")
            softpc_reject("Unclosed frontend struct: ${name}")
        endif()
        string(APPEND members "${part}")
        if(depth EQUAL 1)
            string(APPEND fields "${part}")
        endif()
        if(part MATCHES "[{]$")
            math(EXPR depth "${depth}+1")
        else()
            math(EXPR depth "${depth}-1")
        endif()
        string(LENGTH "${part}" length)
        string(SUBSTRING "${tail}" ${length} -1 tail)
    endwhile()
    set(field "(^|;)[ \t\r\n]*")
    set(end "[ \t\r\n]*;")
    if(name STREQUAL "emulator_control")
        if(members MATCHES "${id_start}lib_console_broker${id_end}")
            softpc_reject("Control must only borrow the Broker during cooked operations")
        endif()
    elseif(name STREQUAL "kvm_session_options")
        string(REGEX MATCHALL "[a-zA-Z_][a-zA-Z0-9_]*" identifiers "${members}")
        list(FILTER identifiers INCLUDE REGEX "^kvm_base_component_delivery$")
        list(LENGTH identifiers count)
        if(NOT count EQUAL 1 OR members MATCHES "${id_start}kvm_(types_input_sink|base_component_failure_sink)${id_end}" OR
           NOT fields MATCHES "${field}kvm_base_component_delivery[ \t\r\n]+[a-zA-Z_][a-zA-Z0-9_]*${end}")
            softpc_reject("KVM Session needs a single delivery contract")
        endif()
    elseif(name STREQUAL "kvm_types_input_origin")
        if(NOT fields MATCHES "${field}lib_u64[ \t\r\n]+identity${end}" OR
           NOT fields MATCHES "${field}kvm_types_input_source[ \t\r\n]+source${end}")
            softpc_reject("Incomplete input origin")
        endif()
    elseif(name STREQUAL "kvm_types_input_event")
        if(NOT fields MATCHES "${field}kvm_types_input_origin[ \t\r\n]+origin${end}" OR
           members MATCHES "${id_start}(kvm_types_input_source|source_identity)${id_end}")
            softpc_reject("KVM input lacks source attribution")
        endif()
    elseif(members MATCHES "${id_start}kvm_(base_component_delivery|types_input_sink|base_component_failure_sink)${id_end}")
        softpc_reject("KVM leaf options must not own delivery")
    endif()
endfunction()

function(softpc_check_frontend)
    foreach(input IN LISTS frontend_inputs)
        if(NOT DEFINED ${input})
            message(FATAL_ERROR "Missing frontend input: ${input}")
        endif()
    endforeach()
    lib_c_tokens(composition "${shared_product_composition}")
    if(NOT composition MATCHES "${id_start}emulator_session_create[ \t\r\n]*[(]" OR
       composition MATCHES "${id_start}emulator_session_(queue|state|reconciler)_")
        message(FATAL_ERROR "Shared Product must compose, not implement, emulator session control")
    endif()

    # kvm-window owns no product default.  The application supplies one creation
    # title, kvm-window copies it before native startup, and the native Window uses
    # that copy rather than a hidden literal.
    foreach(unit IN ITEMS window_header window_source window_worker)
        lib_c_tokens(${unit} "${${unit}}")
    endforeach()
    set(ws "[ \t\r\n]*")
    if(NOT window_header MATCHES "${id_start}const[ \t\r\n]+char${ws}[*]${ws}initial_title${id_end}" OR
       NOT window_source MATCHES "${id_start}lib_memory_copy${ws}[(]${ws}window${ws}->${ws}initial_title${ws}," OR
       NOT window_worker MATCHES "${id_start}lib_window_title${ws}[(]${ws}state${ws}->${ws}window${ws},${ws}state${ws}->${ws}component${ws}->${ws}initial_title${ws}[)]")
        message(FATAL_ERROR "kvm-window must use the application's copied initial title")
    endif()

    # The public KVM input ABI uses only lib-defined key identities and flags. Win32
    # values are permitted inside the private win32 adapter and SoftPC binding, not
    # in the shared public event contract.
    if(kvm_event_header MATCHES "${id_start}(VK_[A-Za-z0-9_]+|(ENHANCED_KEY|KEY_EVENT_RECORD)${id_end})")
        message(FATAL_ERROR "Public KVM input ABI leaks a Win32 key/injection value")
    endif()

    lib_c_tokens(session_source "${session_source}")
    softpc_check_frontend_contract(emulator_control "${control_header}")
    softpc_check_frontend_contract(kvm_window_options "${window_header}")
    softpc_check_frontend_contract(kvm_session_options "${session_header}")
    softpc_check_frontend_contract(kvm_base_component_options "${component_header}")
    softpc_check_frontend_contract(kvm_types_input_origin "${kvm_event_header}")
    softpc_check_frontend_contract(kvm_types_input_event "${kvm_event_header}")
    foreach(broker_body IN ITEMS broker_header broker_source)
        if(${broker_body} MATCHES "${id_start}(lib_)?console_broker_cooked(_|${id_end})")
            message(FATAL_ERROR "Console broker retains monitor-specific ownership")
        endif()
    endforeach()

    # Presentation is deliberately a DIB consumer.  Controller planes and DAC
    # interpretation stay in the original nt_cga/nt_ega/nt_vga renderer path.
    string(TOLOWER "${native_window_source}" normalized_window_frontend)
    if(normalized_window_frontend MATCHES "${id_start}(ega_planes|dac)${id_end}")
        message(FATAL_ERROR "Standalone window bypasses the original SoftPC renderer")
    endif()

    string(TOLOWER "${native_window_source}${window_worker}${console_frontend}" normalized_frontends)
    if(normalized_frontends MATCHES "${id_start}(host_key_(down|up)|mouse_send)${id_end}")
        message(FATAL_ERROR "Standalone frontend bypasses original SoftPC input controllers")
    endif()

    # Runtime owns every machine pointer.  Both display frontends are mailbox
    # clients: they may enqueue host records and copy published frames only.
    if(normalized_frontends MATCHES "${id_start}host_machine_")
        message(FATAL_ERROR "Standalone frontend directly accesses the machine")
    endif()

    # Shared Product owns the one callback-safe teardown path.  The App hands it a
    # composed private machine but never recreates Emulator teardown locally.
    foreach(required_teardown IN ITEMS
        "emulator_machine_shutdown" "emulator_session_destroy"
        "emulator_machine_destroy" "machine${ws}[.]${ws}bind" "machine${ws}[.]${ws}destroy")
        if(NOT composition MATCHES "${id_start}${required_teardown}${ws}[(]")
            message(FATAL_ERROR "Shared Product is missing teardown step: ${required_teardown}")
        endif()
    endforeach()
    if(composition MATCHES "${id_start}emulator_(session_)?presentation_(create|destroy)${id_end}" OR
       NOT session_source MATCHES "${id_start}emulator_session_presentation_create${ws}[(]" OR
       NOT session_source MATCHES "${id_start}emulator_session_presentation_destroy${ws}[(]")
        message(FATAL_ERROR "Session must own Presentation construction and teardown")
    endif()
    if(shared_product_composition MATCHES "${id_start}(x86_debug_|(strcmp|pause-toggle|send-ctrl-alt-del|send-alt-tab|toggle-interface|KVM_TYPES_TOGGLE_INTERFACE)${id_end})")
        message(FATAL_ERROR "Composition must not interpret commands, hotkeys or debugger policy")
    endif()
endfunction()
