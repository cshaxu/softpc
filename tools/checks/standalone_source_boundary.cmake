set(id_start "(^|[^a-zA-Z0-9_])")
set(id_end "([^a-zA-Z0-9_]|$)")
# Package presets must repair stale Release flags in reused build trees.
file(READ "${SOFTPC_SOURCE_DIR}/CMakePresets.json" package_presets)
foreach(preset_index RANGE 0 1)
    string(JSON package_type GET "${package_presets}"
        configurePresets ${preset_index} cacheVariables CMAKE_BUILD_TYPE)
    string(JSON package_flags GET "${package_presets}"
        configurePresets ${preset_index} cacheVariables CMAKE_C_FLAGS_RELEASE)
    if(NOT package_type STREQUAL "Release" OR
        NOT package_flags STREQUAL "-O3 -DNDEBUG")
        message(FATAL_ERROR "Both GNU package presets must select optimized Release flags")
    endif()
endforeach()

# All owned file exits use Storage's UTF-8 boundary, not a locale opener.
file(GLOB_RECURSE owned_file_sources
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/sb_config_interface.h"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/product/*.[ch]"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/machine/*.[ch]"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/*.[ch]")
foreach(source IN LISTS owned_file_sources)
    file(READ "${source}" body)
    if(body MATCHES "(^|[^A-Za-z0-9_])(fopen|freopen|_wfopen|CreateFileA|CreateFileW|lib_c_fopen|lib_win32_wfopen|lib_win32_create_file_[aw])[ \t\r\n]*\\(")
        message(FATAL_ERROR "Owned file entry bypasses Storage UTF-8 contract: ${source}")
    endif()
endforeach()

# New host code has one concrete ownership taxonomy.  No compatibility or
# convenience aggregate may appear beside these seven owners.
set(allowed_host_taxonomies bios ccpu cmos cvidc devices keymouse system)
file(GLOB host_entries RELATIVE "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/*")
foreach(host_entry IN LISTS host_entries)
    if(IS_DIRECTORY "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/${host_entry}")
        list(FIND allowed_host_taxonomies "${host_entry}" host_taxonomy_index)
        if(host_taxonomy_index EQUAL -1)
            message(FATAL_ERROR "Standalone host has no taxonomy owner: ${host_entry}")
        endif()
    endif()
endforeach()

# Implementation headers are private by default. Their filenames carry their
# local role; only public contracts use the *_interface.h suffix.
file(GLOB_RECURSE shared_library_paths RELATIVE "${SOFTPC_SOURCE_DIR}/src/lib"
    "${SOFTPC_SOURCE_DIR}/src/lib/*")
foreach(shared_library_path IN LISTS shared_library_paths)
    if(shared_library_path MATCHES "(^|/|_)(private|internal|native)(_|\\.|/)")
        message(FATAL_ERROR
            "Shared library implementation has a redundant private/internal suffix: ${shared_library_path}")
    endif()
endforeach()

file(GLOB_RECURSE library_named_sources "${SOFTPC_SOURCE_DIR}/src/lib/*.[ch]")
foreach(source IN LISTS library_named_sources)
    file(READ "${source}" naming_source)
    string(REGEX REPLACE "/\\*([^*]|\\*+[^*/])*\\*+/" " " naming_source "${naming_source}")
    string(REGEX REPLACE "//[^\n]*" " " naming_source "${naming_source}")
    if(naming_source MATCHES "[A-Za-z_][A-Za-z0-9_]*_(native|internal|private)(_|[^A-Za-z0-9_])" OR
       naming_source MATCHES "(^|[^A-Za-z0-9_])(native|internal|private)_[A-Za-z0-9_]+")
        message(FATAL_ERROR "Library identifier must name its operation: ${source}")
    endif()
endforeach()

# types is vocabulary only: platform behavior is implemented by the owning
# component's selected win32/linux source, never by a hidden types target.
set(LIBRARY_ROOT "${SOFTPC_SOURCE_DIR}/src/lib")
include("${LIBRARY_ROOT}/verify_fixed_scalars.cmake")
include("${LIBRARY_ROOT}/verify_types_layout.cmake")
file(GLOB_RECURSE types_implementation_sources
    "${SOFTPC_SOURCE_DIR}/src/lib/types/*.c")
if(types_implementation_sources)
    message(FATAL_ERROR
        "types must be header-only: ${types_implementation_sources}")
endif()
file(READ "${SOFTPC_SOURCE_DIR}/src/lib/CMakeLists.txt" lib_cmake_types_source)
if(NOT lib_cmake_types_source MATCHES "${id_start}add_library[ \t\r\n]*[(][ \t\r\n]*types[ \t\r\n]+INTERFACE[ \t\r\n]*[)]" OR
   lib_cmake_types_source MATCHES "${id_start}LIBRARY_TYPES_SOURCES${id_end}")
    message(FATAL_ERROR "types must remain an INTERFACE-only vocabulary target")
endif()
foreach(platform_neutral_base IN ITEMS
    "src/lib/storage/file.c"
    "src/kvm/base/mailbox.c")
    file(READ "${SOFTPC_SOURCE_DIR}/${platform_neutral_base}" base_source)
    if(base_source MATCHES "#[ \t]*(if|ifdef|ifndef|elif)[^\n]*${id_start}(_WIN32|WIN32|_WIN64|__linux__|__APPLE__)${id_end}")
        message(FATAL_ERROR
            "Neutral component base contains platform selection: ${platform_neutral_base}")
    endif()
endforeach()
include("${LIBRARY_ROOT}/base_sources.cmake")
base_sources("${LIBRARY_ROOT}/base" win32 checked_base_sources)
foreach(component_platform_source IN ITEMS
    "src/lib/storage/win32/file.c"
    "src/lib/storage/linux/file.c")
    if(NOT EXISTS "${SOFTPC_SOURCE_DIR}/${component_platform_source}")
        message(FATAL_ERROR "Missing selected-platform peer: ${component_platform_source}")
    endif()
endforeach()

set(standalone_sources
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/ccpu/facade.c"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/softpc.new/base/cvidc/sascdef.c"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/softpc.new/base/support/ios.c"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/softpc.new/base/disks/fdisk.c"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/gfi_image.c"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/hdd_media.c"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/video.c"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/v7_pointer.c"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/memory.c"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/softpc.new/base/keymouse/keybd_io.c"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/softpc.new/base/system/idetect.c"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/device_bop.c"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/platform.c"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/machine/machine.c")

if(EXISTS "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/softpc_compat")
    message(FATAL_ERROR "Standalone host retains the obsolete softpc_compat taxonomy")
endif()

# The transitional aggregates must not return after the source-layout move.
if(EXISTS "${SOFTPC_SOURCE_DIR}/src/host")
    message(FATAL_ERROR "Standalone retains the retired src/host layout")
endif()
foreach(retired_root IN ITEMS mvdm vm compat)
    if(EXISTS "${SOFTPC_SOURCE_DIR}/src/${retired_root}")
        message(FATAL_ERROR "Standalone retains retired source root: ${retired_root}")
    endif()
endforeach()
file(GLOB product_entries RELATIVE "${SOFTPC_SOURCE_DIR}/src/app-softpc"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/*")
if(NOT product_entries STREQUAL "compat;machine;product;sb_config_interface.h;softpc.new")
    message(FATAL_ERROR "Unexpected App root layout: ${product_entries}")
endif()
foreach(app_source IN ITEMS
    "src/app-softpc/product/main.c"
    "src/app-softpc/machine/driver.c"
    "src/app-softpc/product/composed_machine.c"
    "src/app-softpc/product/extensions.c"
    "src/ibmpc-product/hotkey.c")
    if(NOT EXISTS "${SOFTPC_SOURCE_DIR}/${app_source}")
        message(FATAL_ERROR "Standalone application source is missing: ${app_source}")
    endif()
endforeach()
foreach(retired_machine_source IN ITEMS
    "src/app-softpc/compat/machine.c"
    "src/app-softpc/compat/machine.h"
    "src/app-softpc/product/command_binding.c"
    "src/app-softpc/product/command_binding.h"
    "src/app-softpc/product/machine_driver.c"
    "src/app-softpc/product/machine_driver.h"
    "src/app-softpc/product/prompt_trace.c"
    "src/app-softpc/product/prompt_trace.h"
    "src/app-softpc/product/runtime.c"
    "src/app-softpc/product/runtime.h"
    "src/app-softpc/product/input_queue.c"
    "src/app-softpc/product/input_queue.h")
    if(EXISTS "${SOFTPC_SOURCE_DIR}/${retired_machine_source}")
        message(FATAL_ERROR "Application retains a second machine implementation: ${retired_machine_source}")
    endif()
endforeach()
if(NOT EXISTS "${SOFTPC_SOURCE_DIR}/src/emulator/machine/machine.c")
    message(FATAL_ERROR "Emulator machine source is missing")
endif()
if(NOT EXISTS "${SOFTPC_SOURCE_DIR}/src/kvm/session/session.c")
    message(FATAL_ERROR "Emulator presentation source is missing")
endif()
if(NOT EXISTS "${SOFTPC_SOURCE_DIR}/src/emulator/session/session.c")
    message(FATAL_ERROR "Emulator session source is missing")
endif()
foreach(retired_session_source IN ITEMS
    "src/app-softpc/product/control.c"
    "src/app-softpc/product/control.h"
    "src/app-softpc/product/control_state.c"
    "src/app-softpc/product/control_state.h"
    "src/app-softpc/product/reconciler.c"
    "src/app-softpc/product/reconciler.h"
    "src/app-softpc/product/presentation_plan.c"
    "src/app-softpc/product/presentation_plan.h")
    if(EXISTS "${SOFTPC_SOURCE_DIR}/${retired_session_source}")
        message(FATAL_ERROR "Application retains a second session implementation: ${retired_session_source}")
    endif()
endforeach()
file(READ "${SOFTPC_SOURCE_DIR}/src/emulator/product/composition.c" shared_product_composition)
shared_c_tokens(composition "${shared_product_composition}")
if(NOT composition MATCHES "${id_start}emulator_session_create[ \t\r\n]*[(]" OR
   composition MATCHES "${id_start}emulator_session_(queue|state|reconciler)_")
    message(FATAL_ERROR "Shared Product must compose, not implement, emulator session control")
endif()

# App code may compose Emulator Product through root contracts, but never reach
# their implementation, private helper, or source file. Keeping this
# allow-list small makes the post-extraction ownership boundary executable.
set(allowed_emulator_product_contracts
    "lib/ini/ini_interface.h"
    "emulator/snapshot/snapshot_interface.h"
    "emulator/machine/machine_interface.h"
    "emulator/session/session_interface.h"
    "emulator/session/presentation_interface.h"
    "x86-debug/product/debug_interface.h"
    "x86-debug/product/linear_interface.h"
    "x86-debug/product/protocol_interface.h"
    "ibmpc-product/entry_interface.h"
    "ibmpc-product/extensions_interface.h"
    "ibmpc-product/floppy_interface.h"
    "ibmpc-product/ui_interface.h"
    "emulator/product/machine_interface.h"
    "x86-debug/xasm32/xasm32_interface.h")
foreach(source IN LISTS owned_file_sources)
    file(STRINGS "${source}" emulator_include_lines REGEX
        "#[ \t]*include[ \t]+[<\"](emulator|x86-debug|ibmpc-product|lib/ini)/[^>\"]+[>\"]")
    foreach(include_line IN LISTS emulator_include_lines)
        string(REGEX REPLACE
            ".*[<\"]((emulator|x86-debug|ibmpc-product|lib/ini)/[^>\"]+)[>\"].*" "\\1" emulator_contract
            "${include_line}")
        list(FIND allowed_emulator_product_contracts "${emulator_contract}"
            emulator_contract_index)
        if(emulator_contract_index EQUAL -1)
            message(FATAL_ERROR
                "App reaches a non-public Emulator Product boundary: ${source}: ${include_line}")
        endif()
    endforeach()
    file(READ "${source}" emulator_product_source)
    if(emulator_product_source MATCHES "(emulator|x86-debug|ibmpc-product|lib/ini)/[A-Za-z0-9_/-]+\\.c")
        message(FATAL_ERROR "App includes an Emulator Product implementation: ${source}")
    endif()
endforeach()

include("${SOFTPC_SOURCE_DIR}/tools/checks/x86_boundary.cmake")

# The imported KVM component consumes copied values only.
# It cannot acquire SoftPC's runtime, machine, renderer, or original key-map
# ownership; those remain in the project binding under src/app-softpc/product.
file(GLOB_RECURSE shared_win32_sources
    "${SOFTPC_SOURCE_DIR}/src/kvm/base/*.[ch]"
    "${SOFTPC_SOURCE_DIR}/src/kvm/window/*.[ch]"
    "${SOFTPC_SOURCE_DIR}/src/kvm/console/*.[ch]")
foreach(source IN LISTS shared_win32_sources)
    file(READ "${source}" shared_win32_contents)
    if(shared_win32_contents MATCHES
        "${id_start}((softpc_machine|app_runtime)(_|${id_end})|(KeyMsgToKeyCode|EGA_planes)${id_end}|host_machine_)")
        message(FATAL_ERROR "Shared Win32 presentation leaks project ownership: ${source}")
    endif()
endforeach()

# The checked-in shared corpus must be reusable without exposing either
# importing application's identity through native class registration or source.
# The standalone CMake project name is an explicit NXVM compatibility
# exemption and is deliberately not included here.
file(GLOB_RECURSE shared_identity_sources
    "${SOFTPC_SOURCE_DIR}/src/lib/*.[ch]"
    "${SOFTPC_SOURCE_DIR}/src/lib/README.md"
    "${SOFTPC_SOURCE_DIR}/src/kvm/*.[ch]"
    "${SOFTPC_SOURCE_DIR}/src/kvm/README.md")
foreach(source IN LISTS shared_identity_sources)
    file(READ "${source}" shared_identity_contents)
    string(TOLOWER "${shared_identity_contents}" normalized_shared_identity)
    if(normalized_shared_identity MATCHES "(softpc|insignia|nxvm)")
        message(FATAL_ERROR "Shared library leaks importing application identity: ${source}")
    endif()
endforeach()

# Shared implementation and its component documentation describe only generic
# application mechanics. Product execution vocabulary belongs in the importer.
file(GLOB_RECURSE shared_neutral_corpus
    "${SOFTPC_SOURCE_DIR}/src/lib/*.[ch]"
    "${SOFTPC_SOURCE_DIR}/src/lib/*.md"
    "${SOFTPC_SOURCE_DIR}/src/kvm/*.[ch]"
    "${SOFTPC_SOURCE_DIR}/src/kvm/*.md")
foreach(source IN LISTS shared_neutral_corpus)
    file(READ "${source}" shared_neutral_contents)
    # Audit symbols, including code spans in documentation, not explanatory prose.
    if(source MATCHES "[.]md$")
        string(REGEX MATCHALL "[`][^`\n]+[`]" symbols "${shared_neutral_contents}")
    else()
        shared_c_tokens(symbols "${shared_neutral_contents}")
    endif()
    string(TOLOWER "${symbols}" normalized_shared_neutral)
    if(normalized_shared_neutral MATCHES
        "${id_start}(guest|vm|machine)${id_end}")
        message(FATAL_ERROR
            "Shared library leaks product execution terminology: ${source}")
    endif()
endforeach()

# A shared public contract is visibly named. Product code must not reach a
# component implementation header. Shared contracts may include a private
# same-component inline helper where the canonical corpus needs its declarations
# to compile; that transitive implementation detail is not a x86 include.
file(GLOB_RECURSE product_lib_consumers
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/sb_config_interface.h"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/product/*.[ch]"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/*.[ch]")
foreach(source IN LISTS product_lib_consumers)
    file(STRINGS "${source}" include_lines REGEX
        "#[ \t]*include[ \t]+\"(lib|kvm)/[^\"]+\.h\"")
    foreach(include_line IN LISTS include_lines)
        string(FIND "${include_line}" "_interface.h\"" interface_suffix)
        if(interface_suffix EQUAL -1)
            message(FATAL_ERROR "Non-interface library header crosses a public boundary: ${source}")
        endif()
        if(include_line MATCHES "kvm/base/(worker|mailbox|mailbox_wake|input|actions)_interface[.]h\"" OR
           include_line MATCHES "(lib|kvm)/[^/]+/(win32|linux)/" OR
           include_line MATCHES "lib/console/binding_interface[.]h\"")
            message(FATAL_ERROR "Leaf-support contract crosses an application boundary: ${source}")
        endif()
    endforeach()
endforeach()

# kvm-window owns no product default.  The application supplies one creation
# title, kvm-window copies it before native startup, and the native Window uses
# that copy rather than a hidden literal.
file(READ "${SOFTPC_SOURCE_DIR}/src/kvm/window/window_interface.h" window_header)
file(READ "${SOFTPC_SOURCE_DIR}/src/kvm/window/window.c" window_source)
file(READ "${SOFTPC_SOURCE_DIR}/src/kvm/window/worker.c" window_worker)
foreach(unit IN ITEMS window_header window_source window_worker)
    shared_c_tokens(${unit} "${${unit}}")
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
file(READ "${SOFTPC_SOURCE_DIR}/src/kvm/types/event_interface.h" kvm_event_header)
if(kvm_event_header MATCHES "${id_start}(VK_[A-Za-z0-9_]+|(ENHANCED_KEY|KEY_EVENT_RECORD)${id_end})")
    message(FATAL_ERROR "Public KVM input ABI leaks a Win32 key/injection value")
endif()

# Applications select startup preferences. KVM Session derives the display route.
file(READ "${SOFTPC_SOURCE_DIR}/src/app-softpc/product/main.c" app_main_source)
file(READ "${SOFTPC_SOURCE_DIR}/src/kvm/session/session.c" kvm_session_source)
if(EXISTS "${SOFTPC_SOURCE_DIR}/src/lib/ux" OR
   app_main_source MATCHES "${id_start}kvm_(presenter|run)(_|${id_end})" OR
   shared_product_composition MATCHES "${id_start}kvm_(presenter|run)(_|${id_end})" OR
   kvm_session_source MATCHES "${id_start}kvm_(presenter|run)(_|${id_end})")
    message(FATAL_ERROR "Standalone retains the removed unified KVM route")
endif()

# Check component vocabulary, not file layout or spellings of local variables.
# Behavioral matrices cover the mapping between inputs, plans and actions.
include("${SOFTPC_SOURCE_DIR}/test/lib/support/verify_diagnostic.cmake")
function(check_frontend_owner owner source)
    shared_c_tokens(tokens "${source}")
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
        shared_reject("Foreign frontend responsibility in ${owner}: ${CMAKE_MATCH_2}")
    endif()
    foreach(symbol IN LISTS required)
        if(NOT tokens MATCHES "(^|[^a-zA-Z0-9_])${symbol}([^a-zA-Z0-9_]|$)")
            shared_reject("Missing frontend contract in ${owner}: ${symbol}")
        endif()
    endforeach()
endfunction()

function(check_frontend_contract name body)
    shared_c_tokens(tokens "${body}")
    string(REGEX MATCH "${id_start}struct[ \t\r\n]+${name}[ \t\r\n]*[{]" opening "${tokens}")
    if(NOT opening)
        shared_reject("Missing frontend struct: ${name}")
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
            shared_reject("Unclosed frontend struct: ${name}")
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
            shared_reject("Control must only borrow the Broker during cooked operations")
        endif()
    elseif(name STREQUAL "kvm_session_options")
        string(REGEX MATCHALL "[a-zA-Z_][a-zA-Z0-9_]*" identifiers "${members}")
        list(FILTER identifiers INCLUDE REGEX "^kvm_base_component_delivery$")
        list(LENGTH identifiers count)
        if(NOT count EQUAL 1 OR members MATCHES "${id_start}kvm_(types_input_sink|base_component_failure_sink)${id_end}" OR
           NOT fields MATCHES "${field}kvm_base_component_delivery[ \t\r\n]+[a-zA-Z_][a-zA-Z0-9_]*${end}")
            shared_reject("KVM Session needs a single delivery contract")
        endif()
    elseif(name STREQUAL "kvm_types_input_origin")
        if(NOT fields MATCHES "${field}lib_u64[ \t\r\n]+identity${end}" OR
           NOT fields MATCHES "${field}kvm_types_input_source[ \t\r\n]+source${end}")
            shared_reject("Incomplete input origin")
        endif()
    elseif(name STREQUAL "kvm_types_input_event")
        if(NOT fields MATCHES "${field}kvm_types_input_origin[ \t\r\n]+origin${end}" OR
           members MATCHES "${id_start}(kvm_types_input_source|source_identity)${id_end}")
            shared_reject("KVM input lacks source attribution")
        endif()
    elseif(members MATCHES "${id_start}kvm_(base_component_delivery|types_input_sink|base_component_failure_sink)${id_end}")
        shared_reject("KVM leaf options must not own delivery")
    endif()
endfunction()

foreach(owner IN ITEMS emulator/session emulator/control kvm/session)
    file(GLOB_RECURSE units "${SOFTPC_SOURCE_DIR}/src/${owner}/*.c")
    set(body "")
    foreach(unit IN LISTS units)
        file(READ "${unit}" code)
        string(APPEND body "${code}\n")
    endforeach()
    check_frontend_owner("${owner}" "${body}")
endforeach()
file(READ "${SOFTPC_SOURCE_DIR}/src/kvm/base/component_interface.h" component_header)
file(READ "${SOFTPC_SOURCE_DIR}/src/kvm/session/session_interface.h" session_header)
file(READ "${SOFTPC_SOURCE_DIR}/src/emulator/control/control_interface.h" control_header)
check_frontend_contract(emulator_control "${control_header}")
check_frontend_contract(kvm_window_options "${window_header}")
check_frontend_contract(kvm_session_options "${session_header}")
check_frontend_contract(kvm_base_component_options "${component_header}")
check_frontend_contract(kvm_types_input_origin "${kvm_event_header}")
check_frontend_contract(kvm_types_input_event "${kvm_event_header}")
shared_verify("Foreign frontend" check_frontend_owner emulator/session "emulator_session_derive_presentation()")
shared_verify("Foreign frontend" check_frontend_owner emulator/control "lib_console_broker_replace()")
shared_verify("Foreign frontend" check_frontend_owner kvm/session "console_control")
shared_verify("Missing frontend" check_frontend_owner kvm/session "/* kvm_session_route_for */ kvm_session_next_action()")
shared_verify("only borrow" check_frontend_contract emulator_control "struct emulator_control { lib_console_broker *broker }")
shared_verify("single delivery" check_frontend_contract kvm_session_options
    "struct kvm_session_options { kvm_base_component_delivery a, b }")
shared_verify("leaf options" check_frontend_contract kvm_base_component_options
    "struct kvm_base_component_options { kvm_types_input_sink sink }")
shared_verify("Incomplete input origin" check_frontend_contract kvm_types_input_origin "struct kvm_types_input_origin { lib_u64 identity }")
shared_verify("source attribution" check_frontend_contract kvm_types_input_event "struct kvm_types_input_event { kvm_types_input_source source }")
# Keep declaration separators out of shared_verify's argument list.
function(check_sample name)
    check_frontend_contract("${name}" "struct ${name} { ${sample} };")
endfunction()

function(verify_fields expected name sample)
    shared_verify("${expected}" check_sample "${name}")
endfunction()

verify_fields("" kvm_types_input_origin "lib_u64\nidentity ; kvm_types_input_source /* key */\tsource;")
foreach(bad IN ITEMS "lib_u64 identity_extra" "mylib_u64 identity" "lib_u64 identity2" "lib_u64 identity[2]")
    verify_fields("Incomplete input origin" kvm_types_input_origin "${bad}; kvm_types_input_source source;")
endforeach()
foreach(bad IN ITEMS "kvm_types_input_source source2" "kvm_types_input_source source_" "mykvm_types_input_source source")
    verify_fields("Incomplete input origin" kvm_types_input_origin "lib_u64 identity; ${bad};")
endforeach()
shared_verify("Missing frontend struct" check_frontend_contract emulator_control "mystruct emulator_control {}")
verify_fields("" emulator_control "int console_brokerage;")
verify_fields("" kvm_window_options "int mykvm_types_input_sink; int kvm_base_component_delivery2;")
verify_fields("" kvm_session_options "kvm_base_component_delivery\ndelivery; int kvm_types_input_sink_id;")
verify_fields("single delivery" kvm_session_options "mykvm_base_component_delivery delivery;")
verify_fields("single delivery" kvm_session_options "kvm_base_component_delivery delivery; kvm_base_component_delivery *other;")
verify_fields("" kvm_types_input_event "kvm_types_input_origin origin; int source_identity_count; int mykvm_types_input_source;")
foreach(bad IN ITEMS "kvm_types_input_origin origin_more;" "mykvm_types_input_origin origin;"
        "union { kvm_types_input_origin origin; } u;"
        "kvm_types_input_origin origin; union { lib_u64 source_identity; } u;"
        "kvm_types_input_origin origin; union { int a; } u; lib_u64 source_identity;"
        "kvm_types_input_origin origin; kvm_types_input_source source;")
    verify_fields("source attribution" kvm_types_input_event "${bad}")
endforeach()

foreach(broker_file IN ITEMS console_interface.h console.c)
    file(READ "${LIBRARY_ROOT}/console-broker/${broker_file}" broker_body)
    if(broker_body MATCHES "${id_start}(lib_)?console_broker_cooked(_|${id_end})")
        message(FATAL_ERROR "Console broker retains monitor-specific ownership")
    endif()
endforeach()

# The library's verify_types_layout above owns the complete source/build DAG.
# Do not keep a second hardcoded subset here.

include("${SOFTPC_SOURCE_DIR}/tools/ccpu_sources.cmake")
list(APPEND standalone_sources ${SOFTPC_CCPU_SOURCES})

# Original controller sources retain inactive historic host branches so their
# provenance and machine implementation remain intact.  The standalone target
# must never activate those branches.
file(READ "${SOFTPC_SOURCE_DIR}/CMakeLists.txt" build_definition)
string(TOLOWER "${build_definition}" normalized_build_definition)
file(GLOB retired_source_transform_scripts
    "${SOFTPC_SOURCE_DIR}/scripts/transform_*.py")
if(retired_source_transform_scripts)
    message(FATAL_ERROR "Standalone build retains source-transform scripts: ${retired_source_transform_scripts}")
endif()
# Only the C-VID template target may supply generated C to this build.
if(NOT normalized_build_definition MATCHES "include[(]tools/cvidsources[.]cmake[)]" OR
   normalized_build_definition MATCHES "base/cvidc/(sevid|sinit)")
    message(FATAL_ERROR "C-VID units must come from the template target")
endif()
# Target post-build validation does not generate source files.
string(REGEX REPLACE "add_custom_command[ \t\r\n]*\\([ \t\r\n]*target[ \t\r\n]+[a-z0-9_-]+[ \t\r\n]+post_build[^)]*\\)" ""
    normalized_build_definition "${normalized_build_definition}")
if(normalized_build_definition MATCHES
    "(add_custom_command|python3|generated-(ccpu|cvid|device))")
    message(FATAL_ERROR "Standalone build retains other generated-source machinery")
endif()
if(normalized_build_definition MATCHES "${id_start}target_compile_definitions${ws}[(][^)]*${id_start}ntvdm${id_end}")
    message(FATAL_ERROR "Standalone SoftPC enables an NTVDM compile definition")
endif()

# cmosnt.c is the Windows NT RTC host variant.  The standalone machine uses
# the original cross-host controller in cmos.c and must not link that variant.
if(normalized_build_definition MATCHES "cmosnt\\.c")
    message(FATAL_ERROR "Standalone SoftPC activates the NT-specific CMOS controller")
endif()

# The fixed VM must retain the original machine controllers.  Standalone
# sources are permitted only at their host/media/presentation boundaries;
# dropping one of these source files is a regression toward a replacement
# controller even if the new implementation happens to build.
set(required_original_controller_sources
    "src/app-softpc/softpc.new/base/support/ios.c"
    "src/app-softpc/softpc.new/base/system/ica.c"
    "src/app-softpc/softpc.new/base/system/quick_ev.c"
    "src/app-softpc/softpc.new/base/system/at_dma.c"
    "src/app-softpc/softpc.new/base/system/cmos.c"
    "src/app-softpc/softpc.new/base/system/dummy_nt.c"
    "src/app-softpc/softpc.new/base/system/idetect.c"
    "src/app-softpc/softpc.new/base/system/illegalp.c"
    "src/app-softpc/softpc.new/base/system/rom.c"
    "src/app-softpc/softpc.new/base/system/timer.c"
    "src/app-softpc/softpc.new/base/system/timestrb.c"
    "src/app-softpc/softpc.new/base/system/unexp_nt.c"
    "src/app-softpc/softpc.new/base/support/time_day.c"
    "src/app-softpc/softpc.new/base/bios/cmos_bis.c"
    "src/app-softpc/softpc.new/base/bios/build_id.c"
    "src/app-softpc/softpc.new/base/bios/reset.c"
    "src/app-softpc/softpc.new/base/bios/bootstra.c"
    "src/app-softpc/softpc.new/base/bios/slave_bs.c"
    "src/app-softpc/softpc.new/base/bios/tape_io.c"
    "src/app-softpc/softpc.new/base/bios/equipmnt.c"
    "src/app-softpc/softpc.new/base/bios/mem_size.c"
    "src/app-softpc/softpc.new/base/bios/rom_basc.c"
    "src/app-softpc/softpc.new/base/keymouse/ppi.c"
    "src/app-softpc/softpc.new/base/keymouse/keyba.c"
    "src/app-softpc/softpc.new/base/keymouse/keybd_io.c"
    "src/app-softpc/softpc.new/base/keymouse/mouse.c"
    "src/app-softpc/softpc.new/base/disks/fla.c"
    "src/app-softpc/softpc.new/base/disks/gfi.c"
    "src/app-softpc/softpc.new/base/disks/gfi_mpty.c"
    "src/app-softpc/softpc.new/base/disks/floppy.c"
    "src/app-softpc/softpc.new/base/disks/floppy_i.c"
    "src/app-softpc/softpc.new/base/disks/fdisk.c"
    "src/app-softpc/softpc.new/base/disks/diskbios.c"
    "src/app-softpc/softpc.new/base/comms/com.c"
    "src/app-softpc/softpc.new/base/comms/printer.c"
    "src/app-softpc/softpc.new/base/comms/printer_.c"
    "src/app-softpc/softpc.new/base/comms/rs232_io.c"
    "src/app-softpc/softpc.new/base/video/ega_mode.c"
    "src/app-softpc/softpc.new/base/video/ega_prts.c"
    "src/app-softpc/softpc.new/base/video/ega_vide.c"
    "src/app-softpc/softpc.new/base/video/gfx_updt.c"
    "src/app-softpc/softpc.new/base/video/video.c"
    "src/app-softpc/softpc.new/base/video/gvi.c"
    "src/app-softpc/softpc.new/base/video/video_io.c"
    "src/app-softpc/softpc.new/base/video/v7_ports.c"
    "src/app-softpc/softpc.new/base/video/v7_video.c"
    "src/app-softpc/softpc.new/base/video/vga_mode.c"
    "src/app-softpc/softpc.new/base/video/vga_prts.c"
    "src/app-softpc/softpc.new/base/video/vga_vide.c"
    "src/app-softpc/softpc.new/base/video/ega_read.c"
    "src/app-softpc/softpc.new/base/video/ega_writ.c"
    "src/app-softpc/softpc.new/base/video/ega_dmmy.c"
    "src/app-softpc/softpc.new/base/video/egawrtm0.c"
    "src/app-softpc/softpc.new/base/video/egwrtm12.c"
    "src/app-softpc/softpc.new/base/video/cga.c"
    "src/app-softpc/softpc.new/host/src/nt_cga.c"
    "src/app-softpc/softpc.new/host/src/nt_ega.c"
    "src/app-softpc/softpc.new/host/src/nt_vga.c"
    "src/app-softpc/softpc.new/host/src/nt_munge.c"
    "src/app-softpc/softpc.new/host/src/nt_graph.c"
    "src/app-softpc/softpc.new/host/src/nt_keycd.c"
    "src/app-softpc/softpc.new/host/src/nt_sound.c")
foreach(source IN LISTS required_original_controller_sources)
    string(FIND "${build_definition}" "${source}" source_location)
    if(source_location EQUAL -1)
        message(FATAL_ERROR "Standalone SoftPC omits original controller: ${source}")
    endif()
endforeach()

foreach(source IN LISTS standalone_sources)
    file(READ "${source}" contents)
    shared_c_tokens(tokens "${contents}")
    if(source MATCHES "/softpc[.]new/")
        # XP retains historic conditionals. Build definitions are checked above.
        string(REGEX REPLACE "#[ \t]*(if|elif|else|endif|error)[^\n]*" "" tokens "${tokens}")
    endif()
    string(TOLOWER "${tokens}" normalized_contents)
    if(normalized_contents MATCHES "${id_start}(mvdm|ntvdm|vdm|wow|vdd|basesrv|csr|dos)${id_end}")
        message(FATAL_ERROR "Standalone CCPU contains x86-shell semantics: ${source}")
    endif()
endforeach()

file(READ "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/platform.c"
    standalone_platform)
string(TOLOWER "${standalone_platform}" normalized_platform)
if(normalized_platform MATCHES "${id_start}host_ata(_|${id_end})")
    message(FATAL_ERROR "Standalone platform retains a handwritten ATA controller")
endif()
if(normalized_platform MATCHES "${id_start}(paint|clear)_v7ptr${id_end}")
    message(FATAL_ERROR "Standalone platform retains V7 presentation callbacks")
endif()
if(normalized_platform MATCHES "${id_start}host_ram(_|${id_end})")
    message(FATAL_ERROR "Standalone platform retains SAS machine-memory backing")
endif()

# Presentation is deliberately a DIB consumer.  Controller planes and DAC
# interpretation stay in the original nt_cga/nt_ega/nt_vga renderer path.
file(READ "${SOFTPC_SOURCE_DIR}/src/lib/window/win32/component.c" native_window_source)
string(TOLOWER "${native_window_source}" normalized_window_frontend)
if(normalized_window_frontend MATCHES "${id_start}(ega_planes|dac)${id_end}")
    message(FATAL_ERROR "Standalone window bypasses the original SoftPC renderer")
endif()

file(READ "${SOFTPC_SOURCE_DIR}/src/kvm/console/worker.c" console_frontend)
string(TOLOWER "${native_window_source}${window_worker}${console_frontend}" normalized_frontends)
if(normalized_frontends MATCHES "${id_start}(host_key_(down|up)|mouse_send)${id_end}")
    message(FATAL_ERROR "Standalone frontend bypasses original SoftPC input controllers")
endif()

# Runtime owns every machine pointer.  Both display frontends are mailbox
# clients: they may enqueue host records and copy published frames only.
if(normalized_frontends MATCHES "${id_start}host_machine_")
    message(FATAL_ERROR "Standalone frontend directly accesses the machine")
endif()

# Application globals make their owner visible. The compatibility host remains
# part of the original machine's generated and direct host ABI, and therefore
# retains the historical spellings imported by that machine.
file(GLOB_RECURSE standalone_owner_sources
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/product/*.[ch]")
foreach(source IN LISTS standalone_owner_sources)
    file(READ "${source}" owner_source)
    shared_c_tokens(tokens "${owner_source}")
    string(REGEX MATCHALL "[A-Za-z_][A-Za-z0-9_]*" symbols "${tokens}")
    list(FILTER symbols INCLUDE REGEX "^softpc_")
    list(FILTER symbols EXCLUDE REGEX "^softpc_((machine|product|extension)(_.*)?|snapshot_output)$")
    if(symbols)
        message(FATAL_ERROR "Standalone application retains an unowned softpc_ symbol: ${source}")
    endif()
endforeach()

# Shared Product owns the one callback-safe teardown path.  The App hands it a
# composed private machine but never recreates Emulator teardown locally.
foreach(required_teardown IN ITEMS
    "emulator_machine_shutdown" "emulator_session_destroy"
    "emulator_machine_destroy" "machine${ws}[.]${ws}bind" "machine${ws}[.]${ws}destroy")
    if(NOT composition MATCHES "${id_start}${required_teardown}${ws}[(]")
        message(FATAL_ERROR "Shared Product is missing teardown step: ${required_teardown}")
    endif()
endforeach()
file(READ "${SOFTPC_SOURCE_DIR}/src/emulator/session/session.c" session_source)
shared_c_tokens(session_source "${session_source}")
if(composition MATCHES "${id_start}emulator_(session_)?presentation_(create|destroy)${id_end}" OR
   NOT session_source MATCHES "${id_start}emulator_session_presentation_create${ws}[(]" OR
   NOT session_source MATCHES "${id_start}emulator_session_presentation_destroy${ws}[(]")
    message(FATAL_ERROR "Session must own Presentation construction and teardown")
endif()
if(shared_product_composition MATCHES "${id_start}(x86_debug_|(strcmp|pause-toggle|send-ctrl-alt-del|send-alt-tab|toggle-interface|KVM_TYPES_TOGGLE_INTERFACE)${id_end})")
    message(FATAL_ERROR "Composition must not interpret commands, hotkeys or debugger policy")
endif()

# Emulator presentation owns KVM/broker teardown; App/Compat must not add a second owner.
file(GLOB app_shutdown_sources "${SOFTPC_SOURCE_DIR}/src/app-softpc/product/*.c"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/*.c")
set(checked_shutdown "kvm_(window|console)_destroy|lib_console_broker_destroy")
foreach(source IN LISTS app_shutdown_sources)
    file(STRINGS "${source}" shutdown_lines REGEX "(${checked_shutdown})[ \t]*\\(")
    foreach(line IN LISTS shutdown_lines)
        message(FATAL_ERROR "KVM/broker teardown bypasses Emulator presentation: ${source}: ${line}")
    endforeach()
endforeach()

# Host policy stays outside the original type/declaration headers.
foreach(header IN ITEMS cfpu_def.h nt_graph.h)
    file(READ "${SOFTPC_SOURCE_DIR}/src/app-softpc/softpc.new/host/inc/${header}" original_header)
    if(original_header MATCHES "${id_start}SOFTPC_STANDALONE${id_end}")
        message(FATAL_ERROR "Host policy returned to the mirror: ${header}")
    endif()
endforeach()

# GDP/SAS vocabulary comes from the retained original headers, never a copy.
file(GLOB_RECURSE duplicate_original_headers
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/gdpvar.h"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/sas4gen.h")
if(duplicate_original_headers OR build_definition MATCHES "compat/ccpu/legacy")
    message(FATAL_ERROR "Compat duplicates original GDP/SAS declarations")
endif()

set(KVM_NAMING_ROOT "${SOFTPC_SOURCE_DIR}/test/app-softpc")
include("${SOFTPC_SOURCE_DIR}/src/kvm/verify_kvm_naming.cmake")

# M8 T1: test tiers are an input boundary, not merely a CTest convention.
# Unit fixtures may write their tiny disk bytes under build/, but neither their
# source nor their resource scripts may name product artifacts. Integration is
# deliberately separate because it exercises that package.
if(EXISTS "${SOFTPC_SOURCE_DIR}/tests" OR
   EXISTS "${SOFTPC_SOURCE_DIR}/test/app-softpc/unit" OR
   EXISTS "${SOFTPC_SOURCE_DIR}/test/unit" OR EXISTS "${SOFTPC_SOURCE_DIR}/test/support")
    message(FATAL_ERROR "Legacy test directory remains; use the owned test/ directories")
endif()
file(GLOB_RECURSE unit_test_sources
    "${SOFTPC_SOURCE_DIR}/test/app-softpc/product/*"
    "${SOFTPC_SOURCE_DIR}/test/app-softpc/machine/*"
    "${SOFTPC_SOURCE_DIR}/test/app-softpc/compat/*"
    "${SOFTPC_SOURCE_DIR}/test/app-softpc/softpc.new/*"
    "${SOFTPC_SOURCE_DIR}/test/integration/app-softpc/*"
    "${SOFTPC_SOURCE_DIR}/tools/checks/*.cmake")
list(REMOVE_ITEM unit_test_sources
    "${SOFTPC_SOURCE_DIR}/test/integration/app-softpc/package_smoke.c"
    "${SOFTPC_SOURCE_DIR}/test/integration/app-softpc/runtime_restart_boot_smoke.c")
foreach(source IN LISTS unit_test_sources)
    if(IS_DIRECTORY "${source}")
        continue()
    endif()
    file(READ "${source}" contents)
    string(TOLOWER "${contents}" normalized_contents)
    if(normalized_contents MATCHES "(assets|artifacts)[/\\\\]")
        message(FATAL_ERROR "Unit test names product assets: ${source}")
    endif()
endforeach()

if(NOT EXISTS "${SOFTPC_SOURCE_DIR}/test/integration/app-softpc/package_smoke.c")
    message(FATAL_ERROR "Missing fixed-package integration runner")
endif()

# The original lookup owns both VM key records and Compat Scan-1 ingress.
file(READ "${SOFTPC_SOURCE_DIR}/src/app-softpc/softpc.new/host/src/nt_keycd.c" keycodes)
function(check_key_lookup source)
    shared_c_tokens(tokens "${${source}}")
    if(NOT tokens MATCHES "${id_start}KeyMsgToKeyCode${ws}[(]")
        shared_reject("Missing original key lookup in ${source}")
    endif()
endfunction()
foreach(ingress IN ITEMS compat/keyboard.c machine/input.c)
    file(READ "${SOFTPC_SOURCE_DIR}/src/app-softpc/${ingress}" "${ingress}")
    shared_verify("" check_key_lookup "${ingress}")
endforeach()
set(bypass "/* KeyMsgToKeyCode(&event) */ OtherKeyMsgToKeyCode(&event)")
shared_verify("Missing original key lookup" check_key_lookup bypass)
file(READ "${SOFTPC_SOURCE_DIR}/src/app-softpc/softpc.new/host/inc/host_def.h" host_profile)
if(keycodes MATCHES "${id_start}softpc_host_scan1_to_key${id_end}" OR
   host_profile MATCHES "#[ \t]*define[ \t]+SOFTPC_STANDALONE${id_end}" OR
   EXISTS "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/input.h")
    message(FATAL_ERROR "Retired standalone lookup/header profile remains")
endif()

# Unselected C-VID bulk entries retain XP behavior. Review before connecting.
file(STRINGS "${SOFTPC_SOURCE_DIR}/src/app-softpc/softpc.new/base/ccpu386/ccpusas4.c"
    sas_bulk REGEX "${id_start}(read_[bw]_(page|fill|move)_ptrs${id_end}|read_pointers[.][A-Za-z_]+)")
list(FILTER sas_bulk EXCLUDE REGEX "^[ \t]*#define|${id_start}read_pointers[.][bw]_read${id_end}")
if(sas_bulk)
    message(FATAL_ERROR "Revalidate C-VID bulk rules before changing SAS dispatch")
endif()

# Scalar CHAIN2 writers dispatch through the installed byte and word markers.
set(chain2_marker_count 0)
foreach(unit IN ITEMS 016 017 018 019 020)
    file(READ "${CVID_DIR}/sevid${unit}.c"
        chain2_rules)
    string(REGEX MATCHALL "r1 \\+ (1356|1360)\\)" markers "${chain2_rules}")
    list(LENGTH markers marker_count)
    math(EXPR chain2_marker_count "${chain2_marker_count} + ${marker_count}")
endforeach()
if(NOT chain2_marker_count EQUAL 6)
    message(FATAL_ERROR "CHAIN2 marker ledger must contain six scalar entries")
endif()
if(build_definition MATCHES "tests/")
    message(FATAL_ERROR "CMake retains a legacy tests/ source reference")
endif()
if(NOT build_definition MATCHES "MATCHES \\\"\\^app-softpc/\\\"" OR
   NOT build_definition MATCHES "list\\(APPEND softpc_registered_labels unit app-softpc\\)")
    message(FATAL_ERROR "CMake does not derive the unit test tier from its owner path")
endif()
if(NOT build_definition MATCHES "MATCHES \\\"\\^integration/app-softpc/\\\"" OR
   NOT build_definition MATCHES "list\\(APPEND softpc_registered_labels integration app-softpc\\)")
    message(FATAL_ERROR "CMake does not derive the integration test tier from its owner path")
endif()
