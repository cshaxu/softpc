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

set(LIBRARY_ROOT "${SOFTPC_SOURCE_DIR}/src/lib")
include("${LIBRARY_ROOT}/verify_fixed_scalars.cmake")
# Direct runs and hot selections without configuration still own this check.
if(NOT LIB_BASE_COVERED)
    include("${LIBRARY_ROOT}/base_sources.cmake")
    lib_base_sources("${LIBRARY_ROOT}/base" checked_base_sources)
endif()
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

file(GLOB product_entries RELATIVE "${SOFTPC_SOURCE_DIR}/src/app-softpc"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/*")
if(NOT product_entries STREQUAL "compat;cvidc;machine;product;sb_config_interface.h;softpc.new")
    message(FATAL_ERROR "Unexpected App root layout: ${product_entries}")
endif()
file(READ "${SOFTPC_SOURCE_DIR}/src/emulator/product/composition.c" shared_product_composition)
lib_c_tokens(composition "${shared_product_composition}")
if(NOT composition MATCHES "${id_start}emulator_session_create[ \t\r\n]*[(]" OR
   composition MATCHES "${id_start}emulator_session_(queue|state|reconciler)_")
    message(FATAL_ERROR "Shared Product must compose, not implement, emulator session control")
endif()

include("${SOFTPC_SOURCE_DIR}/tools/checks/x86_boundary.cmake")

# kvm-window owns no product default.  The application supplies one creation
# title, kvm-window copies it before native startup, and the native Window uses
# that copy rather than a hidden literal.
file(READ "${SOFTPC_SOURCE_DIR}/src/kvm/window/window_interface.h" window_header)
file(READ "${SOFTPC_SOURCE_DIR}/src/kvm/window/window.c" window_source)
file(READ "${SOFTPC_SOURCE_DIR}/src/kvm/window/worker.c" window_worker)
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
file(READ "${SOFTPC_SOURCE_DIR}/src/kvm/types/event_interface.h" kvm_event_header)
if(kvm_event_header MATCHES "${id_start}(VK_[A-Za-z0-9_]+|(ENHANCED_KEY|KEY_EVENT_RECORD)${id_end})")
    message(FATAL_ERROR "Public KVM input ABI leaks a Win32 key/injection value")
endif()

# Check component vocabulary, not file layout or spellings of local variables.
# Behavioral matrices cover the mapping between inputs, plans and actions.
include("${CMAKE_CURRENT_LIST_DIR}/fixture_check.cmake")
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

foreach(owner IN ITEMS emulator/session emulator/control kvm/session)
    file(GLOB_RECURSE units "${SOFTPC_SOURCE_DIR}/src/${owner}/*.c")
    set(body "")
    foreach(unit IN LISTS units)
        file(READ "${unit}" code)
        string(APPEND body "${code}\n")
    endforeach()
    softpc_check_frontend_owner("${owner}" "${body}")
endforeach()
file(READ "${SOFTPC_SOURCE_DIR}/src/kvm/base/component_interface.h" component_header)
file(READ "${SOFTPC_SOURCE_DIR}/src/kvm/session/session_interface.h" session_header)
file(READ "${SOFTPC_SOURCE_DIR}/src/emulator/control/control_interface.h" control_header)
softpc_check_frontend_contract(emulator_control "${control_header}")
softpc_check_frontend_contract(kvm_window_options "${window_header}")
softpc_check_frontend_contract(kvm_session_options "${session_header}")
softpc_check_frontend_contract(kvm_base_component_options "${component_header}")
softpc_check_frontend_contract(kvm_types_input_origin "${kvm_event_header}")
softpc_check_frontend_contract(kvm_types_input_event "${kvm_event_header}")
softpc_verify("Foreign frontend" softpc_check_frontend_owner emulator/session "emulator_session_derive_presentation()")
softpc_verify("Foreign frontend" softpc_check_frontend_owner emulator/control "lib_console_broker_replace()")
softpc_verify("Foreign frontend" softpc_check_frontend_owner kvm/session "console_control")
softpc_verify("Missing frontend" softpc_check_frontend_owner kvm/session "/* kvm_session_route_for */ kvm_session_next_action()")
softpc_verify("only borrow" softpc_check_frontend_contract emulator_control "struct emulator_control { lib_console_broker *broker }")
softpc_verify("single delivery" softpc_check_frontend_contract kvm_session_options
    "struct kvm_session_options { kvm_base_component_delivery a, b }")
softpc_verify("leaf options" softpc_check_frontend_contract kvm_base_component_options
    "struct kvm_base_component_options { kvm_types_input_sink sink }")
softpc_verify("Incomplete input origin" softpc_check_frontend_contract kvm_types_input_origin "struct kvm_types_input_origin { lib_u64 identity }")
softpc_verify("source attribution" softpc_check_frontend_contract kvm_types_input_event "struct kvm_types_input_event { kvm_types_input_source source }")
# Keep declaration separators out of softpc_verify's argument list.
function(softpc_check_sample name)
    softpc_check_frontend_contract("${name}" "struct ${name} { ${sample} };")
endfunction()

function(softpc_verify_fields expected name sample)
    softpc_verify("${expected}" softpc_check_sample "${name}")
endfunction()

softpc_verify_fields("" kvm_types_input_origin "lib_u64\nidentity ; kvm_types_input_source /* key */\tsource;")
foreach(bad IN ITEMS "lib_u64 identity_extra" "mylib_u64 identity" "lib_u64 identity2" "lib_u64 identity[2]")
    softpc_verify_fields("Incomplete input origin" kvm_types_input_origin "${bad}; kvm_types_input_source source;")
endforeach()
foreach(bad IN ITEMS "kvm_types_input_source source2" "kvm_types_input_source source_" "mykvm_types_input_source source")
    softpc_verify_fields("Incomplete input origin" kvm_types_input_origin "lib_u64 identity; ${bad};")
endforeach()
softpc_verify("Missing frontend struct" softpc_check_frontend_contract emulator_control "mystruct emulator_control {}")
softpc_verify_fields("" emulator_control "int console_brokerage;")
softpc_verify_fields("" kvm_window_options "int mykvm_types_input_sink; int kvm_base_component_delivery2;")
softpc_verify_fields("" kvm_session_options "kvm_base_component_delivery\ndelivery; int kvm_types_input_sink_id;")
softpc_verify_fields("single delivery" kvm_session_options "mykvm_base_component_delivery delivery;")
softpc_verify_fields("single delivery" kvm_session_options "kvm_base_component_delivery delivery; kvm_base_component_delivery *other;")
softpc_verify_fields("" kvm_types_input_event "kvm_types_input_origin origin; int source_identity_count; int mykvm_types_input_source;")
foreach(bad IN ITEMS "kvm_types_input_origin origin_more;" "mykvm_types_input_origin origin;"
        "union { kvm_types_input_origin origin; } u;"
        "kvm_types_input_origin origin; union { lib_u64 source_identity; } u;"
        "kvm_types_input_origin origin; union { int a; } u; lib_u64 source_identity;"
        "kvm_types_input_origin origin; kvm_types_input_source source;")
    softpc_verify_fields("source attribution" kvm_types_input_event "${bad}")
endforeach()

foreach(broker_file IN ITEMS console_interface.h console.c)
    file(READ "${LIBRARY_ROOT}/console-broker/${broker_file}" broker_body)
    if(broker_body MATCHES "${id_start}(lib_)?console_broker_cooked(_|${id_end})")
        message(FATAL_ERROR "Console broker retains monitor-specific ownership")
    endif()
endforeach()

# L0-0 lib.types-layout owns the complete source/build DAG.
# Do not keep a second hardcoded subset here.

include("${SOFTPC_SOURCE_DIR}/tools/ccpu_sources.cmake")
list(APPEND standalone_sources ${SOFTPC_CCPU_SOURCES})

# Original controller sources retain inactive historic host branches so their
# provenance and machine implementation remain intact.  The standalone target
# must never activate those branches.
file(READ "${SOFTPC_SOURCE_DIR}/CMakeLists.txt" build_definition)
string(TOLOWER "${build_definition}" normalized_build_definition)
# Only the C-VID template target may supply generated C to this build.
if(NOT normalized_build_definition MATCHES "include[(]tools/cvid_sources[.]cmake[)]" OR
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
    lib_c_tokens(tokens "${contents}")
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
lib_c_tokens(session_source "${session_source}")
if(composition MATCHES "${id_start}emulator_(session_)?presentation_(create|destroy)${id_end}" OR
   NOT session_source MATCHES "${id_start}emulator_session_presentation_create${ws}[(]" OR
   NOT session_source MATCHES "${id_start}emulator_session_presentation_destroy${ws}[(]")
    message(FATAL_ERROR "Session must own Presentation construction and teardown")
endif()
if(shared_product_composition MATCHES "${id_start}(x86_debug_|(strcmp|pause-toggle|send-ctrl-alt-del|send-alt-tab|toggle-interface|KVM_TYPES_TOGGLE_INTERFACE)${id_end})")
    message(FATAL_ERROR "Composition must not interpret commands, hotkeys or debugger policy")
endif()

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
if(duplicate_original_headers)
    message(FATAL_ERROR "Compat duplicates original GDP/SAS declarations")
endif()

# M8 T1: test tiers are an input boundary, not merely a CTest convention.
# Unit fixtures may write their tiny disk bytes under build/, but neither their
# source nor their resource scripts may name product artifacts. Integration is
# deliberately separate because it exercises that package.
file(GLOB_RECURSE unit_test_sources
    "${SOFTPC_SOURCE_DIR}/test/app-softpc/product/*"
    "${SOFTPC_SOURCE_DIR}/test/app-softpc/machine/*"
    "${SOFTPC_SOURCE_DIR}/test/app-softpc/compat/*"
    "${SOFTPC_SOURCE_DIR}/test/app-softpc/softpc.new/*"
    "${SOFTPC_SOURCE_DIR}/test/integration/app-softpc/*"
    "${SOFTPC_SOURCE_DIR}/tools/checks/*.cmake")
list(REMOVE_ITEM unit_test_sources
    "${SOFTPC_SOURCE_DIR}/test/integration/app-softpc/win32/package_smoke.c"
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

if(NOT EXISTS "${SOFTPC_SOURCE_DIR}/test/integration/app-softpc/win32/package_smoke.c")
    message(FATAL_ERROR "Missing fixed-package integration runner")
endif()

# The original lookup owns both VM key records and Compat Scan-1 ingress.
function(softpc_check_key_lookup source lookup)
    lib_c_tokens(tokens "${${source}}")
    if(NOT tokens MATCHES "${id_start}${lookup}${ws}[(]")
        softpc_reject("Missing original key lookup in ${source}")
    endif()
endfunction()
file(READ "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/keyboard.c" keyboard)
file(READ "${SOFTPC_SOURCE_DIR}/src/app-softpc/machine/input.c" input)
softpc_verify("" softpc_check_key_lookup keyboard KeyMsgToKeyCode)
softpc_verify("" softpc_check_key_lookup input app_softpc_compat_platform_keyboard_number)
set(bypass "/* KeyMsgToKeyCode(&event) */ OtherKeyMsgToKeyCode(&event)")
softpc_verify("Missing original key lookup" softpc_check_key_lookup bypass KeyMsgToKeyCode)
file(READ "${SOFTPC_SOURCE_DIR}/src/app-softpc/softpc.new/host/inc/host_def.h" host_profile)
if(host_profile MATCHES "#[ \t]*define[ \t]+SOFTPC_STANDALONE${id_end}")
    message(FATAL_ERROR "Host policy returned to the mirror: host_def.h")
endif()

# Unselected C-VID bulk entries retain XP behavior. Review before connecting.
file(STRINGS "${SOFTPC_SOURCE_DIR}/src/app-softpc/softpc.new/base/ccpu386/ccpusas4.c"
    sas_bulk REGEX "${id_start}(read_[bw]_(page|fill|move)_ptrs${id_end}|read_pointers[.][A-Za-z_]+)")
list(FILTER sas_bulk EXCLUDE REGEX "^[ \t]*#define|${id_start}read_pointers[.][bw]_read${id_end}")
if(sas_bulk)
    message(FATAL_ERROR "Revalidate C-VID bulk rules before changing SAS dispatch")
endif()

if(NOT build_definition MATCHES "MATCHES \\\"\\^app-softpc/\\\"" OR
   NOT build_definition MATCHES "list\\(APPEND softpc_registered_labels unit app-softpc\\)")
    message(FATAL_ERROR "CMake does not derive the unit test tier from its owner path")
endif()
if(NOT build_definition MATCHES "MATCHES \\\"\\^integration/app-softpc/\\\"" OR
   NOT build_definition MATCHES "list\\(APPEND softpc_registered_labels integration app-softpc\\)")
    message(FATAL_ERROR "CMake does not derive the integration test tier from its owner path")
endif()
