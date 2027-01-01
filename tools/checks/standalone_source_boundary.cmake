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
include("${CMAKE_CURRENT_LIST_DIR}/lib_types_base_convergence.cmake")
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
include("${SOFTPC_SOURCE_DIR}/tools/checks/x86_boundary.cmake")
set(ws "[ \t\r\n]*")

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
# The host bootstrap emits a single test executable, never a source unit.
string(REPLACE [=[add_custom_command(output "${cmake_binary_dir}/test-launcher.exe"
    command "${cmake_command}" "-doutput=${test_launcher}" -p "${cmake_source_dir}/tools/testlauncher.cmake"]=] ""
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

# The original lookup owns both VM key records and Compat Scan-1 ingress.
function(softpc_check_key_lookup source lookup)
    lib_c_tokens(tokens "${${source}}")
    if(NOT tokens MATCHES "${id_start}${lookup}${ws}[(]")
        softpc_reject("Missing original key lookup in ${source}")
    endif()
endfunction()
set(bypass "/* KeyMsgToKeyCode(&event) */ OtherKeyMsgToKeyCode(&event)")
softpc_verify("Missing original key lookup" softpc_check_key_lookup bypass KeyMsgToKeyCode)

# Read each local source once for vocabulary, unit assets and controller policy.
file(GLOB_RECURSE app_sources
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/*.[ch]"
    "${SOFTPC_SOURCE_DIR}/test/app-softpc/*"
    "${SOFTPC_SOURCE_DIR}/test/integration/app-softpc/*"
    "${SOFTPC_SOURCE_DIR}/tools/checks/*.cmake")
list(FILTER app_sources EXCLUDE REGEX "/${mirror_vocabulary}")
list(REMOVE_ITEM app_sources
    "${SOFTPC_SOURCE_DIR}/test/integration/app-softpc/win32/package_smoke.c"
    "${SOFTPC_SOURCE_DIR}/test/integration/app-softpc/runtime_restart_boot_smoke.c")
list(APPEND app_sources ${standalone_sources}
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/compat/keyboard.c"
    "${SOFTPC_SOURCE_DIR}/src/app-softpc/machine/input.c")
list(REMOVE_DUPLICATES app_sources)
foreach(source IN LISTS app_sources)
    file(READ "${source}" contents)
    file(RELATIVE_PATH relative "${SOFTPC_SOURCE_DIR}" "${source}")
    if(relative MATCHES "^(src|test)/app-softpc/.*[.][ch]$")
        softpc_check_convergence("${relative}" "${contents}")
    endif()
    if(relative MATCHES "^(test|tools)/")
        string(TOLOWER "${contents}" normalized_contents)
        if(normalized_contents MATCHES "(assets|artifacts)[/\\\\]")
            message(FATAL_ERROR "Unit test names product assets: ${source}")
        endif()
    endif()
    if(relative STREQUAL "src/app-softpc/compat/keyboard.c")
        softpc_verify("" softpc_check_key_lookup contents KeyMsgToKeyCode)
    elseif(relative STREQUAL "src/app-softpc/machine/input.c")
        softpc_verify("" softpc_check_key_lookup contents app_softpc_compat_platform_keyboard_number)
    elseif(relative STREQUAL "src/app-softpc/compat/platform.c")
        string(TOLOWER "${contents}" normalized_platform)
    endif()
    list(FIND standalone_sources "${source}" controller)
    if(controller EQUAL -1)
        continue()
    endif()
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

if(normalized_platform MATCHES "${id_start}host_ata(_|${id_end})")
    message(FATAL_ERROR "Standalone platform retains a handwritten ATA controller")
endif()
if(normalized_platform MATCHES "${id_start}(paint|clear)_v7ptr${id_end}")
    message(FATAL_ERROR "Standalone platform retains V7 presentation callbacks")
endif()
if(normalized_platform MATCHES "${id_start}host_ram(_|${id_end})")
    message(FATAL_ERROR "Standalone platform retains SAS machine-memory backing")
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

if(NOT EXISTS "${SOFTPC_SOURCE_DIR}/test/integration/app-softpc/win32/package_smoke.c")
    message(FATAL_ERROR "Missing fixed-package integration runner")
endif()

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
