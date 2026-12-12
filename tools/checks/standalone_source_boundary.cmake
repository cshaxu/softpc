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
include("${LIBRARY_ROOT}/verify_types_layout.cmake")
file(GLOB_RECURSE types_implementation_sources
    "${SOFTPC_SOURCE_DIR}/src/lib/types/*.c")
if(types_implementation_sources)
    message(FATAL_ERROR
        "types must be header-only: ${types_implementation_sources}")
endif()
file(READ "${SOFTPC_SOURCE_DIR}/src/lib/CMakeLists.txt" lib_cmake_types_source)
if(NOT lib_cmake_types_source MATCHES "add_library\\(types INTERFACE\\)" OR
   lib_cmake_types_source MATCHES "LIBRARY_TYPES_SOURCES")
    message(FATAL_ERROR "types must remain an INTERFACE-only vocabulary target")
endif()
foreach(platform_neutral_base IN ITEMS
    "src/lib/base/clock.c"
    "src/lib/base/sync.c"
    "src/lib/storage/file.c"
    "src/lib/kvm-base/mailbox.c")
    file(READ "${SOFTPC_SOURCE_DIR}/${platform_neutral_base}" base_source)
    if(base_source MATCHES "#[ \\t]*(if|ifdef|ifndef)[^\\n]*(WIN32|__linux__|__APPLE__)")
        message(FATAL_ERROR
            "Neutral component base contains platform selection: ${platform_neutral_base}")
    endif()
endforeach()
foreach(component_platform_source IN ITEMS
    "src/lib/base/win32/clock.c"
    "src/lib/base/linux/clock.c"
    "src/lib/base/win32/sync.c"
    "src/lib/base/linux/sync.c"
    "src/lib/storage/win32/file.c"
    "src/lib/storage/linux/file.c")
    if(NOT EXISTS "${SOFTPC_SOURCE_DIR}/${component_platform_source}")
        message(FATAL_ERROR "Missing selected-platform peer: ${component_platform_source}")
    endif()
endforeach()

set(standalone_sources
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/ccpu/facade.c"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/cvidc/gdp_state.c"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/cvidc/gdp_state.h"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/cvidc/gdp_slots.h"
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
if(NOT product_entries STREQUAL "compat;machine;product;softpc.new")
    message(FATAL_ERROR "App Product root must contain Product, Machine, Compat and the original mirror")
endif()
foreach(app_source IN ITEMS
    "src/app-softpc/product/main.c"
    "src/app-softpc/machine/driver.c"
    "src/app-softpc/product/composed_machine.c"
    "src/app-softpc/product/extensions.c"
    "src/x86-ibmpc/product/keyboard.c")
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
if(NOT EXISTS "${SOFTPC_SOURCE_DIR}/src/emulator/ui/ui.c")
    message(FATAL_ERROR "Emulator UI source is missing")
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
if(NOT shared_product_composition MATCHES "emulator_session_create" OR
   shared_product_composition MATCHES "emulator_session_(queue|state|reconciler)_")
    message(FATAL_ERROR "Shared Product must compose, not implement, emulator session control")
endif()

# App code may compose Emulator Product through root contracts, but never reach
# their implementation, private helper, or source file. Keeping this
# allow-list small makes the post-extraction ownership boundary executable.
set(allowed_emulator_product_contracts
    "emulator/machine/machine_interface.h"
    "emulator/session/session_interface.h"
    "emulator/ui/ui_interface.h"
    "x86-debug/product/debug_interface.h"
    "x86-debug/product/protocol_interface.h"
    "x86-ibmpc/product/entry_interface.h"
    "emulator/product/machine_interface.h"
    "x86-debug/xasm32/xasm32_interface.h")
file(GLOB_RECURSE product_emulator_consumers
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/product/*.[ch]"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/machine/*.[ch]"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/*.[ch]")
foreach(source IN LISTS product_emulator_consumers)
    file(STRINGS "${source}" emulator_include_lines REGEX
        "#[ \t]*include[ \t]+[<\"](emulator|x86-debug|x86-ibmpc)/[^>\"]+[>\"]")
    foreach(include_line IN LISTS emulator_include_lines)
        string(REGEX REPLACE
            ".*[<\"]((emulator|x86-debug|x86-ibmpc)/[^>\"]+)[>\"].*" "\\1" emulator_contract
            "${include_line}")
        list(FIND allowed_emulator_product_contracts "${emulator_contract}"
            emulator_contract_index)
        if(emulator_contract_index EQUAL -1)
            message(FATAL_ERROR
                "App reaches a non-public Emulator Product boundary: ${source}: ${include_line}")
        endif()
    endforeach()
    file(READ "${source}" emulator_product_source)
    if(emulator_product_source MATCHES "(emulator|x86-debug|x86-ibmpc)/[A-Za-z0-9_/-]+\\.c")
        message(FATAL_ERROR "App includes an Emulator Product implementation: ${source}")
    endif()
endforeach()

include("${SOFTPC_SOURCE_DIR}/tools/checks/x86_boundary.cmake")

# The imported KVM component consumes copied values only.
# It cannot acquire SoftPC's runtime, machine, renderer, or original key-map
# ownership; those remain in the project binding under src/app-softpc/product.
file(GLOB_RECURSE shared_win32_sources
    "${SOFTPC_SOURCE_DIR}/src/lib/kvm-base/*.[ch]"
    "${SOFTPC_SOURCE_DIR}/src/lib/kvm-window/*.[ch]"
    "${SOFTPC_SOURCE_DIR}/src/lib/kvm-console/*.[ch]")
foreach(source IN LISTS shared_win32_sources)
    file(READ "${source}" shared_win32_contents)
    if(shared_win32_contents MATCHES
        "(softpc_machine|app_runtime|KeyMsgToKeyCode|EGA_planes|host_machine_)")
        message(FATAL_ERROR "Shared Win32 presentation leaks project ownership: ${source}")
    endif()
endforeach()

# The checked-in shared corpus must be reusable without exposing either
# importing application's identity through native class registration or source.
# The standalone CMake project name is an explicit NXVM compatibility
# exemption and is deliberately not included here.
file(GLOB_RECURSE shared_identity_sources
    "${SOFTPC_SOURCE_DIR}/src/lib/*.[ch]"
    "${SOFTPC_SOURCE_DIR}/src/lib/README.md")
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
    "${SOFTPC_SOURCE_DIR}/src/lib/*.md")
foreach(source IN LISTS shared_neutral_corpus)
    file(READ "${source}" shared_neutral_contents)
    string(TOLOWER "${shared_neutral_contents}" normalized_shared_neutral)
    if(normalized_shared_neutral MATCHES
        "(^|[^[:alnum:]_])(guest|vm|machine)([^[:alnum:]_]|$)")
        message(FATAL_ERROR
            "Shared library leaks product execution terminology: ${source}")
    endif()
endforeach()

# A shared public contract is visibly named. Product code must not reach a
# component implementation header. Shared contracts may include a private
# same-component inline helper where the canonical corpus needs its declarations
# to compile; that transitive implementation detail is not a x86 include.
file(GLOB_RECURSE product_lib_consumers
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/product/*.[ch]"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/*.[ch]")
foreach(source IN LISTS product_lib_consumers)
    file(STRINGS "${source}" include_lines REGEX
        "#[ \t]*include[ \t]+\"lib/[^\"]+\.h\"")
    foreach(include_line IN LISTS include_lines)
        if(include_line MATCHES "lib/types/(atomic|file)\\.h")
            # Types owns neutral compiler atomics and ISO C runtime vocabulary.
            continue()
        endif()
        string(FIND "${include_line}" "_interface.h\"" interface_suffix)
        if(interface_suffix EQUAL -1)
            message(FATAL_ERROR "Non-interface library header crosses a public boundary: ${source}")
        endif()
        if(include_line MATCHES "lib/kvm-base/(worker|mailbox|mailbox_wake|input|actions)_interface.h" OR
           include_line MATCHES "lib/[^/]+/(win32|linux)/" OR
           include_line MATCHES "lib/console/binding_interface.h")
            message(FATAL_ERROR "Leaf-support contract crosses an application boundary: ${source}")
        endif()
    endforeach()
endforeach()

# kvm-window owns no product default.  The application supplies one creation
# title, kvm-window copies it before native startup, and the native Window uses
# that copy rather than a hidden literal.
file(READ "${SOFTPC_SOURCE_DIR}/src/lib/kvm-window/window_interface.h" window_header)
file(READ "${SOFTPC_SOURCE_DIR}/src/lib/kvm-window/window.c" window_source)
file(READ "${SOFTPC_SOURCE_DIR}/src/lib/kvm-window/win32/component.c"
    native_window_source)
string(FIND "${window_header}" "const char *initial_title" title_option_index)
string(FIND "${window_source}" "lib_memory_copy(window->initial_title" title_copy_index)
string(FIND "${native_window_source}" "component->initial_title" title_native_index)
if(title_option_index EQUAL -1 OR title_copy_index EQUAL -1 OR
    title_native_index EQUAL -1)
    message(FATAL_ERROR "kvm-window must use the application's copied initial title")
endif()

# The public KVM input ABI uses only lib-defined key identities and flags. Win32
# values are permitted inside the private win32 adapter and SoftPC binding, not
# in the shared public event contract.
file(READ "${SOFTPC_SOURCE_DIR}/src/lib/kvm-base/event_interface.h" kvm_event_header)
if(kvm_event_header MATCHES "VK_[A-Za-z0-9_]+" OR
    kvm_event_header MATCHES "ENHANCED_KEY" OR
    kvm_event_header MATCHES "KEY_EVENT_RECORD")
    message(FATAL_ERROR "Public KVM input ABI leaks a Win32 key/injection value")
endif()

# Component selection is application policy.  Shared KVM must not retain the
# removed unified runner or a target router.
file(READ "${SOFTPC_SOURCE_DIR}/src/app-softpc/product/main.c" app_main_source)
file(READ "${SOFTPC_SOURCE_DIR}/src/emulator/ui/ui.c" emulator_ui_source)
if(EXISTS "${SOFTPC_SOURCE_DIR}/src/lib/ux" OR
   app_main_source MATCHES "kvm_presenter|kvm_run" OR
   shared_product_composition MATCHES "kvm_presenter|kvm_run" OR
   emulator_ui_source MATCHES "kvm_presenter|kvm_run")
    message(FATAL_ERROR "Standalone retains the removed unified KVM route")
endif()

# Console Broker owns only native Console I/O. Emulator UI owns its logical
# Console and line sink, and binds it through the public broker API.
file(READ "${SOFTPC_SOURCE_DIR}/src/lib/console-broker/console_interface.h" console_broker_public)
file(READ "${SOFTPC_SOURCE_DIR}/src/lib/console-broker/console.c" console_broker_source)
file(READ "${SOFTPC_SOURCE_DIR}/src/emulator/ui/ui.c" emulator_ui_console_source)
if(console_broker_public MATCHES "console_broker_cooked" OR
   console_broker_source MATCHES "console_broker_cooked" OR
   emulator_ui_console_source MATCHES "console_broker_cooked" OR
   NOT emulator_ui_console_source MATCHES "console_broker_replace" OR
   NOT emulator_ui_console_source MATCHES "console_broker_request_cooked_line")
    message(FATAL_ERROR "Console broker retains monitor-specific ownership")
endif()

# The library's verify_types_layout above owns the complete source/build DAG.
# Do not keep a second hardcoded subset here.

file(STRINGS "${SOFTPC_SOURCE_DIR}/src/app-softpc/softpc.new/base/ccpu386/c-files"
    ccpu_source_names)
foreach(name IN LISTS ccpu_source_names)
    if(NOT name MATCHES "^p\\.")
        list(APPEND standalone_sources
            "${SOFTPC_SOURCE_DIR}/src/app-softpc/softpc.new/base/ccpu386/${name}")
    endif()
endforeach()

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
# Target post-build validation does not generate source files.
string(REGEX REPLACE "add_custom_command[ \t\r\n]*\\([ \t\r\n]*target[ \t\r\n]+[a-z0-9_-]+[ \t\r\n]+post_build[^)]*\\)" ""
    normalized_build_definition "${normalized_build_definition}")
if(normalized_build_definition MATCHES
    "(add_custom_command|python3|generated-(ccpu|cvid|device))")
    message(FATAL_ERROR "Standalone build retains generated-source machinery")
endif()
if(normalized_build_definition MATCHES "target_compile_definitions\\([^\\)]*ntvdm")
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
    string(TOLOWER "${contents}" normalized_contents)
    if(normalized_contents MATCHES "(^|[^[:alnum:]_])(mvdm|ntvdm|vdm|wow|vdd|basesrv|csr|dos)([^[:alnum:]_]|$)")
        message(FATAL_ERROR "Standalone CCPU contains x86-shell semantics: ${source}")
    endif()
endforeach()

file(READ "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/platform.c"
    standalone_platform)
string(TOLOWER "${standalone_platform}" normalized_platform)
if(normalized_platform MATCHES "host_ata")
    message(FATAL_ERROR "Standalone platform retains a handwritten ATA controller")
endif()
if(normalized_platform MATCHES "paint_v7ptr|clear_v7ptr")
    message(FATAL_ERROR "Standalone platform retains V7 presentation callbacks")
endif()
if(normalized_platform MATCHES "host_ram")
    message(FATAL_ERROR "Standalone platform retains SAS machine-memory backing")
endif()

# Presentation is deliberately a DIB consumer.  Controller planes and DAC
# interpretation stay in the original nt_cga/nt_ega/nt_vga renderer path.
file(READ "${SOFTPC_SOURCE_DIR}/src/lib/kvm-window/win32/component.c" window_frontend)
string(TOLOWER "${window_frontend}" normalized_window_frontend)
if(normalized_window_frontend MATCHES "ega_planes|\\bdac\\b")
    message(FATAL_ERROR "Standalone window bypasses the original SoftPC renderer")
endif()

file(READ "${SOFTPC_SOURCE_DIR}/src/lib/kvm-console/win32/component.c" console_frontend)
string(TOLOWER "${window_frontend}${console_frontend}" normalized_frontends)
if(normalized_frontends MATCHES "host_key_(down|up)|mouse_send")
    message(FATAL_ERROR "Standalone frontend bypasses original SoftPC input controllers")
endif()

# Runtime owns every machine pointer.  Both display frontends are mailbox
# clients: they may enqueue host records and copy published frames only.
if(normalized_frontends MATCHES "host_machine_")
    message(FATAL_ERROR "Standalone frontend directly accesses the machine")
endif()

# Application globals make their owner visible. The compatibility host remains
# part of the original machine's generated and direct host ABI, and therefore
# retains the historical spellings imported by that machine.
file(GLOB_RECURSE standalone_owner_sources
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/product/*.[ch]")
foreach(source IN LISTS standalone_owner_sources)
    file(READ "${source}" owner_source)
    string(REPLACE "softpc_machine" "" owner_source "${owner_source}")
    if(owner_source MATCHES "(^|[^[:alnum:]_])softpc_[A-Za-z0-9_]+")
        message(FATAL_ERROR "Standalone application retains an unowned softpc_ symbol: ${source}")
    endif()
endforeach()

# Shared Product owns the one callback-safe teardown path.  The App hands it a
# composed private machine but never recreates Emulator teardown locally.
file(READ "${SOFTPC_SOURCE_DIR}/src/emulator/product/composition.c" composition_source)
foreach(required_teardown IN ITEMS
    "emulator_machine_shutdown" "emulator_ui_destroy" "emulator_session_destroy"
    "emulator_machine_destroy" "machine.bind" "machine.destroy")
    string(FIND "${composition_source}" "${required_teardown}" teardown_index)
    if(teardown_index EQUAL -1)
        message(FATAL_ERROR "Shared Product is missing teardown step: ${required_teardown}")
    endif()
endforeach()
if(composition_source MATCHES "strcmp|x86_debug_|pause-toggle|send-ctrl-alt-del|send-alt-enter")
    message(FATAL_ERROR "Composition must not interpret commands, hotkeys or debugger policy")
endif()
file(GLOB shared_provider_sources "${SOFTPC_SOURCE_DIR}/src/x86-ibmpc/product/*.c")
foreach(source IN LISTS shared_provider_sources)
    if(NOT source MATCHES "/command_provider\\.c$")
        file(READ "${source}" contents)
        if(contents MATCHES "\\.handle_hotkey[ \t]*=")
            message(FATAL_ERROR "Only shared command provider may register the x86 hotkey provider")
        endif()
    endif()
endforeach()

# Emulator UI owns KVM/broker teardown; App/Compat must not add a second owner.
file(GLOB app_shutdown_sources "${SOFTPC_SOURCE_DIR}/src/app-softpc/product/*.c"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/*.c")
set(checked_shutdown "kvm_(window|console)_destroy|console_broker_destroy")
foreach(source IN LISTS app_shutdown_sources)
    file(STRINGS "${source}" shutdown_lines REGEX "(${checked_shutdown})[ \t]*\\(")
    foreach(line IN LISTS shutdown_lines)
        message(FATAL_ERROR "KVM/broker teardown bypasses Emulator UI: ${source}: ${line}")
    endforeach()
endforeach()

# Host policy stays outside the original type/declaration headers.
foreach(header IN ITEMS cfpu_def.h nt_graph.h)
    file(READ "${SOFTPC_SOURCE_DIR}/src/app-softpc/softpc.new/host/inc/${header}" original_header)
    if(original_header MATCHES "SOFTPC_STANDALONE")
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

foreach(product_test_root IN ITEMS app core checks)
    execute_process(COMMAND "${CMAKE_COMMAND}"
        "-DKVM_NAMING_ROOT=${SOFTPC_SOURCE_DIR}/test/${product_test_root}"
        -P "${SOFTPC_SOURCE_DIR}/src/lib/verify_kvm_naming.cmake"
        RESULT_VARIABLE naming_result)
    if(NOT naming_result EQUAL 0)
        message(FATAL_ERROR "App test KVM naming failed: ${product_test_root}")
    endif()
endforeach()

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
file(READ "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/keyboard.c" keyboard)
file(READ "${SOFTPC_SOURCE_DIR}/src/app-softpc/softpc.new/host/inc/host_def.h" host_profile)
if(keycodes MATCHES "softpc_host_scan1_to_key" OR
   NOT keyboard MATCHES "KeyMsgToKeyCode" OR
   host_profile MATCHES "#define SOFTPC_STANDALONE" OR
   EXISTS "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/input.h")
    message(FATAL_ERROR "Retired standalone lookup/header profile remains")
endif()

# T88: every CHAIN2 rule uses the selected marker, never inline CGA accounting.
set(chain2_marker_count 0)
foreach(unit IN ITEMS 016 017 018 019 020)
    file(READ "${SOFTPC_SOURCE_DIR}/src/app-softpc/softpc.new/base/cvidc/sevid${unit}.c"
        chain2_rules)
    string(REPLACE ";" "" marker_source "${chain2_rules}")
    string(REGEX MATCHALL
        "r21\\)\\) = \\(IS32\\)\\((1356|1360|1364)\\)[\r\n]+[^\r\n]+[\r\n]+[^\r\n]*softpc_gdp_rule_slot[^\r\n]*\\(r21\\)[^\r\n]*\\(v1,v2,v3,v4\\)"
        markers "${marker_source}")
    list(LENGTH markers marker_count)
    math(EXPR chain2_marker_count "${chain2_marker_count} + ${marker_count}")
    if(chain2_rules MATCHES "IS32\\)\\(1340\\)")
        message(FATAL_ERROR "CHAIN2 rule retains inline CGA dirty accounting: ${unit}")
    endif()
    foreach(label RANGE 18 73)
        if(chain2_rules MATCHES "(case[ \t\r\n]+L25_${label}if_f_id[ \t\r\n]*:|goto[ \t\r\n]+L25_${label}if_f|(^|[\r\n])[ \t]*L25_${label}if_f[ \t]*:)")
            message(FATAL_ERROR "Retired CHAIN2 dirty control flow remains: ${unit}/${label}")
        endif()
    endforeach()
endforeach()
if(NOT chain2_marker_count EQUAL 28)
    message(FATAL_ERROR "CHAIN2 marker ledger must contain exactly 28 entries")
endif()
# Continuations reached through same-file nested callers retain their activation.
# Direct-only Copy entries may use the original tail-return calls (T100 S1 P50).
foreach(record IN ITEMS
    "sevid000.c:L26_1if_d,L26_3if_d,L26_5if_d,L26_24if_d,L26_26if_d,L26_28if_d"
    "sevid016.c:L21_1if_d,L21_9if_d"
    "sevid017.c:L21_19if_d,L21_24if_d,L21_35if_d,L21_43if_d,L21_53if_d,L21_58if_d,L21_69if_d"
    "sevid018.c:L21_77if_d,L21_87if_d,L21_92if_d,L21_103if_d,L21_111if_d,L21_121if_d,L21_126if_d"
    "sevid019.c:L21_143if_d,L21_141if_d,L21_147if_d,L21_149if_d,L21_167if_d,L21_177if_d,L21_185if_d,L21_195if_d,L21_203if_d,L21_213if_d,L21_221if_d"
    "sevid020.c:L21_231if_d,L21_241if_d,L21_239if_d,L21_245if_d,L21_247if_d")
    string(REPLACE ":" ";" fields "${record}")
    list(GET fields 0 unit)
    list(GET fields 1 labels)
    string(REPLACE "," ";" labels "${labels}")
    file(READ "${SOFTPC_SOURCE_DIR}/src/app-softpc/softpc.new/base/cvidc/${unit}" rules)
    foreach(label IN LISTS labels)
        if(NOT rules MATCHES "goto ${label}; /\\* keep this activation's saved locals\\. \\*/" OR
           rules MATCHES "returnValue[ \t]*=[ \t]*${label}\\(")
            message(FATAL_ERROR "CHAIN2 continuation loses its local activation: ${unit}/${label}")
        endif()
    endforeach()
endforeach()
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
