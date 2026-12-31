cmake_minimum_required(VERSION 3.23)
if(DEFINED SOFTPC_ARTIFACT_ARCHITECTURE AND NOT SOFTPC_ARTIFACT_ARCHITECTURE STREQUAL "x86")
    message(FATAL_ERROR "SoftPC supports only x86")
endif()
include(tools/build_cache.cmake)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
project(dll-softpc-product LANGUAGES C RC)

# The CCPU is a full instruction interpreter. A single-config generator
# otherwise leaves CMAKE_BUILD_TYPE empty and silently emits an unoptimised
# VM, turning ordinary guest setup scans into multi-minute stalls. Keep an
# explicit user-selected configuration intact; only default a fresh
# single-config tree to Release.
if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_C_STANDARD 17)
# The presentation adapter consumes the shared C11 text contract; the preserved
# device sources keep their existing C90 compilation policy.
set_source_files_properties(src/dll-softpc/compat/video.c PROPERTIES COMPILE_OPTIONS "-std=gnu11")
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

include(CheckCSourceCompiles)
check_c_source_compiles("
#if !defined(__i386__) && !defined(_M_IX86)
#error Expected x86
#endif
int main(void) { return 0; }" SOFTPC_TARGET_I386)
if(NOT SOFTPC_TARGET_I386 OR NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "SoftPC requires a 32-bit x86 toolchain")
endif()
# windres otherwise infers the host architecture.
set(CMAKE_RC_FLAGS "${CMAKE_RC_FLAGS} --target=pe-i386")

set(SOFTPC_FIRMWARE_RESOURCE
    "${CMAKE_CURRENT_SOURCE_DIR}/src/dll-softpc/product/firmware.rc")
set(SOFTPC_FIRMWARE_ROMS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/dll-softpc/softpc.new/roms/bios1.rom"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/dll-softpc/softpc.new/roms/bios4.rom"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/dll-softpc/softpc.new/roms/v7vga.rom")
include("${CMAKE_CURRENT_SOURCE_DIR}/tools/verify_firmware_roms.cmake")
softpc_verify_firmware_roms("${CMAKE_CURRENT_SOURCE_DIR}"
    ${SOFTPC_FIRMWARE_ROMS})
# windres does not discover RCDATA inputs itself.
add_library(dll-softpc-product-firmware OBJECT ${SOFTPC_FIRMWARE_RESOURCE})
set_source_files_properties("${SOFTPC_FIRMWARE_RESOURCE}" PROPERTIES
    OBJECT_DEPENDS "${SOFTPC_FIRMWARE_ROMS}")

add_library(dll-softpc-runtime STATIC)
target_include_directories(dll-softpc-runtime PUBLIC src PRIVATE src/dll-softpc src/dll-softpc/compat)
target_compile_definitions(dll-softpc-runtime PRIVATE _CRT_SECURE_NO_WARNINGS)

# This is a source-synchronised local component, not a cross-repository
# dependency. Project bindings retain all machine and lifecycle decisions;
# the imported library owns generic host, storage, and KVM mechanics.
add_subdirectory(src/lib)
add_subdirectory(src/kvm)
enable_testing()

add_subdirectory(src/emulator)
add_subdirectory(src/x86-debug)
add_subdirectory(src/ibmpc-product)
add_subdirectory(test/lib)
add_subdirectory(test/kvm)
add_subdirectory(test/emulator)
add_subdirectory(test/x86-debug)
add_subdirectory(test/ibmpc-product)
target_link_libraries(dll-softpc-runtime PRIVATE lib-storage lib-base lib-audio-pcm lib-audio-midi)

# CCPU calls the driver's debug observers, so include the VM objects directly
# instead of depending on cyclic static-archive extraction order.
add_library(dll-softpc-machine OBJECT
    src/dll-softpc/machine/machine.c
    src/dll-softpc/machine/driver.c
    src/dll-softpc/machine/input.c
    src/dll-softpc/machine/debug.c
    src/dll-softpc/machine/debug_memory.c
    src/dll-softpc/machine/snapshot.c
    src/dll-softpc/machine/snapshot_image.c)
target_include_directories(dll-softpc-machine PUBLIC src PRIVATE src/dll-softpc)
target_compile_definitions(dll-softpc-machine PRIVATE _CRT_SECURE_NO_WARNINGS
    SOFTPC_STANDALONE=1)
target_link_libraries(dll-softpc-machine PUBLIC dll-softpc-runtime lib-storage kvm-types PRIVATE x86-debug-product-linear)

# The original CCPU manifest is the executable x86 core.  It deliberately
# links no NTVDM host, DOS/WOW component or Win32 presentation provider.
# A narrow original-ROM BIOS Operation table is machine-resident and only
# registers restored hardware services.
include(tools/ccpu_sources.cmake)

# Keep historical order within each profile group while compiling checked-in
# sources directly.  The old generated-source path happened to append these
# translation units after c-files; static archive resolution depends on that
# order.  This is source selection only, not a source transformation.
set(SOFTPC_CCPU_DIRECT_PORT_HEAD
    src/dll-softpc/softpc.new/base/ccpu386/ccpusas4.c
    src/dll-softpc/softpc.new/base/ccpu386/c_main.c)
set(SOFTPC_CCPU_DIRECT_PORT_TAIL
    src/dll-softpc/softpc.new/base/ccpu386/fpu.c
    src/dll-softpc/softpc.new/base/ccpu386/zfrsrvd.c
    src/dll-softpc/softpc.new/base/ccpu386/c_page.c
    src/dll-softpc/softpc.new/base/ccpu386/c_reg.c
    src/dll-softpc/softpc.new/base/ccpu386/c_xcptn.c
    src/dll-softpc/softpc.new/base/ccpu386/popf.c)
list(REMOVE_ITEM SOFTPC_CCPU_SOURCES
    ${SOFTPC_CCPU_DIRECT_PORT_HEAD}
    ${SOFTPC_CCPU_DIRECT_PORT_TAIL})
include(tools/cvid_sources.cmake)

# Inline the private debug binding checks into the two CPU callers.
set_source_files_properties(src/dll-softpc/machine/debug.c
    src/dll-softpc/softpc.new/base/ccpu386/c_main.c
    src/dll-softpc/softpc.new/base/ccpu386/c_page.c PROPERTIES COMPILE_OPTIONS "-flto")
# The XP FPU reads floating-point storage through integer and bit-field views.
set_source_files_properties(src/dll-softpc/softpc.new/base/ccpu386/fpu.c PROPERTIES
    COMPILE_OPTIONS "-fno-strict-aliasing")
set_source_files_properties(src/dll-softpc/softpc.new/base/bios/reset.c PROPERTIES
    COMPILE_OPTIONS "-iquote${CMAKE_CURRENT_SOURCE_DIR}/src/dll-softpc/compat/bios")
add_library(dll-softpc-ccpu-core OBJECT
    ${SOFTPC_CCPU_SOURCES}
    ${SOFTPC_CCPU_DIRECT_PORT_HEAD}
    src/dll-softpc/softpc.new/base/ccpu386/ntstubs.c
    ${SOFTPC_CCPU_DIRECT_PORT_TAIL}
    src/dll-softpc/compat/ccpu/facade.c
    ${SOFTPC_CVIDC_RULE_SOURCES}
    src/dll-softpc/softpc.new/base/cvidc/ev_glue.c
    src/dll-softpc/softpc.new/base/cvidc/evidfunc.c
    src/dll-softpc/softpc.new/base/cvidc/j_c_lang.c
    src/dll-softpc/softpc.new/base/cvidc/vglfunc.c
    src/dll-softpc/softpc.new/base/cvidc/sascdef.c)
add_library(dll-softpc-compat OBJECT
    src/dll-softpc/compat/snapshot_stream.c
    src/dll-softpc/compat/media_snapshot.c
    src/dll-softpc/compat/ccpu/lifecycle.c
    src/dll-softpc/compat/ccpu/archive.c
    src/dll-softpc/compat/devices/archive.c)

# Controllers, firmware and the standalone host boundary evolve independently
# of the CCPU/C-VIDC executor.  Keep them in a separate object target so a
# recovered original device does not force recompilation of the full executor.
set_source_files_properties(src/dll-softpc/softpc.new/base/system/illegalp.c PROPERTIES
    COMPILE_OPTIONS "-iquote${CMAKE_CURRENT_SOURCE_DIR}/src/dll-softpc/compat/system")
set_source_files_properties(src/dll-softpc/softpc.new/base/support/time_day.c PROPERTIES
    COMPILE_OPTIONS "-iquote${CMAKE_CURRENT_SOURCE_DIR}/src/dll-softpc/softpc.new/base/inc")
set_source_files_properties(src/dll-softpc/softpc.new/host/src/nt_sound.c
    test/dll-softpc/softpc.new/host/src/win32/sound_state_smoke.c PROPERTIES
    COMPILE_DEFINITIONS WIN32_LEAN_AND_MEAN)
add_library(dll-softpc-devices OBJECT
    src/dll-softpc/softpc.new/base/support/ios.c
    src/dll-softpc/softpc.new/base/system/ica.c
    src/dll-softpc/softpc.new/base/system/quick_ev.c
    src/dll-softpc/softpc.new/base/system/at_dma.c
    src/dll-softpc/softpc.new/base/system/cmos.c
    src/dll-softpc/softpc.new/base/system/dummy_nt.c
    src/dll-softpc/softpc.new/base/system/idetect.c
    src/dll-softpc/softpc.new/base/system/illegalp.c
    src/dll-softpc/softpc.new/base/system/rom.c
    src/dll-softpc/softpc.new/base/system/timer.c
    src/dll-softpc/softpc.new/base/system/timestrb.c
    src/dll-softpc/softpc.new/base/system/unexp_nt.c
    src/dll-softpc/softpc.new/base/support/time_day.c
    src/dll-softpc/softpc.new/base/bios/cmos_bis.c
    src/dll-softpc/softpc.new/base/bios/build_id.c
    src/dll-softpc/softpc.new/base/bios/reset.c
    src/dll-softpc/softpc.new/base/bios/bootstra.c
    src/dll-softpc/softpc.new/base/bios/slave_bs.c
    src/dll-softpc/softpc.new/base/bios/tape_io.c
    src/dll-softpc/softpc.new/base/bios/equipmnt.c
    src/dll-softpc/softpc.new/base/bios/mem_size.c
    src/dll-softpc/softpc.new/base/bios/rom_basc.c
    src/dll-softpc/softpc.new/base/comms/printer.c
    src/dll-softpc/softpc.new/base/comms/printer_.c
    src/dll-softpc/softpc.new/base/comms/com.c
    src/dll-softpc/softpc.new/base/comms/rs232_io.c
    src/dll-softpc/softpc.new/base/keymouse/ppi.c
    src/dll-softpc/softpc.new/base/keymouse/keyba.c
    src/dll-softpc/softpc.new/base/keymouse/keybd_io.c
    src/dll-softpc/softpc.new/base/keymouse/mouse.c
    src/dll-softpc/softpc.new/base/disks/fla.c
    src/dll-softpc/softpc.new/base/disks/gfi.c
    src/dll-softpc/softpc.new/base/disks/gfi_mpty.c
    src/dll-softpc/softpc.new/base/disks/floppy.c
    src/dll-softpc/softpc.new/base/disks/floppy_i.c
    src/dll-softpc/softpc.new/base/disks/fdisk.c
    src/dll-softpc/softpc.new/base/disks/diskbios.c
    src/dll-softpc/softpc.new/base/video/ega_mode.c
    src/dll-softpc/softpc.new/base/video/ega_prts.c
    src/dll-softpc/softpc.new/base/video/ega_vide.c
    src/dll-softpc/softpc.new/base/video/gfx_updt.c
    src/dll-softpc/softpc.new/base/video/video.c
    src/dll-softpc/softpc.new/base/video/gvi.c
    src/dll-softpc/softpc.new/base/video/video_io.c
    src/dll-softpc/softpc.new/base/video/v7_ports.c
    src/dll-softpc/softpc.new/base/video/v7_video.c
    src/dll-softpc/softpc.new/base/video/vga_mode.c
    src/dll-softpc/softpc.new/base/video/vga_prts.c
    src/dll-softpc/softpc.new/base/video/vga_vide.c
    src/dll-softpc/softpc.new/base/video/ega_read.c
    src/dll-softpc/softpc.new/base/video/ega_writ.c
    src/dll-softpc/softpc.new/base/video/ega_dmmy.c
    src/dll-softpc/softpc.new/base/video/egawrtm0.c
    src/dll-softpc/softpc.new/base/video/egwrtm12.c
    src/dll-softpc/softpc.new/base/video/cga.c
    src/dll-softpc/softpc.new/host/src/nt_ega.c
    src/dll-softpc/softpc.new/host/src/nt_graph.c
    src/dll-softpc/softpc.new/host/src/nt_keycd.c
    src/dll-softpc/softpc.new/host/src/nt_sound.c
    src/dll-softpc/softpc.new/host/src/nt_sb.c
    src/dll-softpc/softpc.new/host/src/nt_sbdsp.c
    src/dll-softpc/softpc.new/host/src/nt_sbfm.c
    src/dll-softpc/softpc.new/host/src/nt_sbmid.c
    src/dll-softpc/softpc.new/host/src/nt_sbmxr.c
    src/dll-softpc/softpc.new/host/src/nt_munge.c
    src/dll-softpc/softpc.new/host/src/nt_cga.c
    src/dll-softpc/softpc.new/host/src/nt_vga.c
    src/dll-softpc/compat/graphics_console_compat.c
    src/dll-softpc/compat/dib_surface.c
    src/dll-softpc/compat/video.c
    src/dll-softpc/compat/v7_pointer.c
    src/dll-softpc/compat/device_bop.c
    src/dll-softpc/compat/memory.c
    src/dll-softpc/compat/gfi_image.c
    src/dll-softpc/compat/hdd_media.c
    src/dll-softpc/compat/serial.c
    src/dll-softpc/compat/parallel.c
    src/dll-softpc/compat/keyboard.c
    src/dll-softpc/compat/audio.c
    src/dll-softpc/compat/eoi.c
    src/dll-softpc/compat/sb_pcm.c
    src/dll-softpc/compat/sb_midi.c
    src/dll-softpc/compat/platform.c)
target_compile_definitions(dll-softpc-ccpu-core PRIVATE
    CPU_40_STYLE CCPU C_VID CPU_486 SPC386 V7VGA WDCTRL_BOP PROD SOFTPC_STANDALONE=1)
target_compile_definitions(dll-softpc-devices PRIVATE
    CPU_40_STYLE CCPU C_VID CPU_486 SPC386 V7VGA WDCTRL_BOP PROD EOI_HOOKS SOFTPC_STANDALONE=1)
target_compile_definitions(dll-softpc-compat PRIVATE
    CPU_40_STYLE CCPU C_VID CPU_486 SPC386 V7VGA WDCTRL_BOP PROD SOFTPC_STANDALONE=1)
# SPC386 owns common 32-bit I/O; SPC486 adds the original 486 CPU semantics.
foreach(target IN ITEMS dll-softpc-ccpu-core dll-softpc-devices dll-softpc-compat)
    target_compile_definitions(${target} PRIVATE SPC486)
endforeach()
target_include_directories(dll-softpc-ccpu-core PRIVATE
    src/dll-softpc/compat/ccpu
    src/dll-softpc/compat
    src/dll-softpc/softpc.new/host/inc
    src/dll-softpc/softpc.new/base/inc
    src/dll-softpc/softpc.new/base/ccpu386
    src/dll-softpc/softpc.new/base/cvidc)
target_include_directories(dll-softpc-devices PRIVATE
    src
    src/dll-softpc
    src/dll-softpc/compat
    src/dll-softpc/compat/ccpu
    src/dll-softpc/softpc.new/host/inc
    src/dll-softpc/softpc.new/base/inc
    src/dll-softpc/softpc.new/base/ccpu386
    src/dll-softpc/softpc.new/base/cvidc)
target_include_directories(dll-softpc-compat PRIVATE
    src
    src/dll-softpc/compat/ccpu
    src/dll-softpc/compat
    src/dll-softpc/softpc.new/host/inc
    src/dll-softpc/softpc.new/base/inc
    src/dll-softpc/softpc.new/base/ccpu386
    src/dll-softpc/softpc.new/base/cvidc)

target_include_directories(dll-softpc-runtime PRIVATE
    src/dll-softpc/compat/ccpu
    src/dll-softpc/compat
    src/dll-softpc/softpc.new/host/inc
    src/dll-softpc/softpc.new/base/inc
    src/dll-softpc/softpc.new/base/ccpu386
    src/dll-softpc/softpc.new/base/cvidc)
target_compile_definitions(dll-softpc-runtime PUBLIC SOFTPC_STANDALONE=1)

set(product_stamp "${CMAKE_CURRENT_BINARY_DIR}/build.stamp")
add_custom_target(dll-softpc-product-stamp
    COMMAND "${CMAKE_COMMAND}" -E touch "${product_stamp}"
    BYPRODUCTS "${product_stamp}" VERBATIM)
add_library(dll-softpc-product-entry OBJECT src/dll-softpc/product/main.c)
set_target_properties(dll-softpc-product-entry PROPERTIES C_COMPILER_LAUNCHER "")
set_source_files_properties(src/dll-softpc/product/main.c PROPERTIES OBJECT_DEPENDS "${product_stamp}")
add_dependencies(dll-softpc-product-entry dll-softpc-product-stamp)
target_link_libraries(dll-softpc-product-entry PRIVATE ibmpc-product lib-types lib-storage)

add_library(dll-softpc-product-config OBJECT src/dll-softpc/product/config.c)
target_include_directories(dll-softpc-product-config PRIVATE src)
target_link_libraries(dll-softpc-product-config PRIVATE lib-base lib-storage)

add_library(dll-softpc-product-composed-machine OBJECT src/dll-softpc/product/composed_machine.c)
target_link_libraries(dll-softpc-product-composed-machine PRIVATE dll-softpc-machine emulator-machine lib-types)

add_library(dll-softpc-product-extensions OBJECT src/dll-softpc/product/extensions.c)
target_link_libraries(dll-softpc-product-extensions PRIVATE ibmpc-product-floppy emulator-snapshot lib-types)

add_library(dll-softpc-product MODULE
    $<TARGET_OBJECTS:dll-softpc-product-entry>
    $<TARGET_OBJECTS:dll-softpc-product-config>
    $<TARGET_OBJECTS:dll-softpc-product-composed-machine>
    $<TARGET_OBJECTS:dll-softpc-product-extensions>)
target_link_libraries(dll-softpc-product PRIVATE ibmpc-product-floppy emulator-snapshot dll-softpc-machine)
target_link_libraries(dll-softpc-product PRIVATE ibmpc-product lib-types lib-storage)

# Build and test a candidate before the publication tool touches the distribution.
set(SOFTPC_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/package")
math(EXPR repository_width "8 * ${CMAKE_SIZEOF_VOID_P}")
set(REPOSITORY_REFRESH_HOST ON)
add_subdirectory(src/exe-nxvm)
set_target_properties(exe-nxvm PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${SOFTPC_OUTPUT_DIRECTORY}"
    C_COMPILER_LAUNCHER "")
set(host_stamp "${CMAKE_BINARY_DIR}/src/exe-nxvm/host.stamp")
set(host_object "${CMAKE_BINARY_DIR}/src/exe-nxvm/CMakeFiles/exe-nxvm.dir/main.c.obj")
set(SOFTPC_LAUNCHER_NAME nxvm32)
file(MAKE_DIRECTORY "${SOFTPC_OUTPUT_DIRECTORY}")
set_target_properties(dll-softpc-product PROPERTIES
    OUTPUT_NAME softpc32 PREFIX "" NXVM_BACKEND TRUE
    LIBRARY_OUTPUT_DIRECTORY "${SOFTPC_OUTPUT_DIRECTORY}")
# CCPU thread-local state uses emutls and pthread even with static libgcc.
target_link_options(dll-softpc-product PRIVATE -static -static-libgcc
    "LINKER:-Map,$<TARGET_FILE:dll-softpc-product>.map")
add_custom_target(dll-softpc-publish-product
    COMMAND "${CMAKE_COMMAND}" "-DDEST=${CMAKE_SOURCE_DIR}/assets/binary"
        "-DHOST=$<TARGET_FILE:exe-nxvm>" "-DBACKEND=$<TARGET_FILE:dll-softpc-product>"
        -P "${CMAKE_SOURCE_DIR}/tools/Publish.cmake"
    DEPENDS dll-softpc-package VERBATIM)
file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/product-$<CONFIG>.txt" CONTENT
"$<TARGET_FILE:exe-nxvm>
${host_object}
${host_stamp}
$<TARGET_FILE:dll-softpc-product>
$<TARGET_OBJECTS:dll-softpc-product-entry>
${product_stamp}
")
# MinGW links the backend against services.a. Only qualification needs both images.
add_custom_target(dll-softpc-package ALL
    COMMAND "${CMAKE_COMMAND}" "-DOBJECT=${host_object}" "-DSTAMP=${host_stamp}"
        "-DEXE=$<TARGET_FILE:exe-nxvm>" "-DBACKEND=$<TARGET_FILE:dll-softpc-product>"
        "-DDLL_OBJECT=$<TARGET_OBJECTS:dll-softpc-product-entry>" "-DDLL_STAMP=${product_stamp}"
        -P "${CMAKE_SOURCE_DIR}/tools/checks/build_timestamp.cmake"
    DEPENDS exe-nxvm dll-softpc-product VERBATIM)

enable_testing()
add_executable(dll-softpc-test-config-smoke test/dll-softpc/product/config_smoke.c
    test/dll-softpc/fixture_vm.c
    $<TARGET_OBJECTS:dll-softpc-product-config> $<TARGET_OBJECTS:dll-softpc-product-composed-machine>)
add_executable(dll-softpc-test-extensions-smoke test/dll-softpc/product/extensions_smoke.c)
target_include_directories(dll-softpc-test-extensions-smoke PRIVATE src)
target_link_libraries(dll-softpc-test-extensions-smoke PRIVATE ibmpc-product-floppy emulator-snapshot emulator-product lib-storage)
lib_storage_test_file_probe(dll-softpc-test-extensions-smoke)
add_test(NAME "dll-softpc/product/extensions_smoke" COMMAND dll-softpc-test-extensions-smoke)
set_tests_properties("dll-softpc/product/extensions_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
target_include_directories(dll-softpc-test-config-smoke PRIVATE src)
target_link_libraries(dll-softpc-test-config-smoke PRIVATE lib-types lib-base lib-storage lib-ini)
add_test(NAME "dll-softpc/product/config_smoke" COMMAND dll-softpc-test-config-smoke)
set_tests_properties("dll-softpc/product/config_smoke" PROPERTIES LABELS "unit")
# A case keeps its own translation unit and CTest process. Share only the link.
function(softpc_test_suite target owner)
    add_executable(${target} "${CMAKE_CURRENT_BINARY_DIR}/${target}.c")
    set(declarations "")
    set(entries "")
    foreach(case IN LISTS ARGN)
        string(REGEX REPLACE "_spc[34]86$" "_smoke" probe "${case}")
        # Original processor and device cases borrow a Machine driver for
        # setup. Register the probe's owner and dispatch through its driver.
        if(probe MATCHES "^dll-softpc/softpc[.]new/base/[^/]+/([a-z0-9_]+)_smoke$")
            set(entry "dll_softpc_machine_test_${CMAKE_MATCH_1}")
            set(name "${case}")
            set(source "test/${probe}.c")
        else()
            set(name "${owner}/${case}")
            set(entry "${probe}")
            set(source "test/${owner}/${entry}.c")
            set_property(SOURCE "${source}" PROPERTY COMPILE_DEFINITIONS "main=${entry}")
        endif()
        target_sources(${target} PRIVATE "${source}")
        set_property(TARGET ${target} APPEND PROPERTY SOFTPC_CASE_SOURCES "${source}")
        string(APPEND declarations "int ${entry}(void);\n")
        string(APPEND entries "    {\"${name}\", ${entry}},\n")
        add_test(NAME "${name}" COMMAND ${target} "${name}")
        if(case MATCHES "_spc[34]86$")
            set_tests_properties("${name}" PROPERTIES TIMEOUT 120)
        endif()
    endforeach()
    configure_file(test/suite.c.in "${target}.c" @ONLY)
endfunction()

softpc_test_suite(dll-softpc-test-machine-tests dll-softpc/machine
    machine_smoke debug_watch_smoke lifecycle_smoke checkpoint_smoke
    dll-softpc/softpc.new/base/system/event_queue_smoke
    dll-softpc/softpc.new/base/keymouse/keyboard_smoke
    dual_media_smoke irq_smoke pit_smoke fdc_smoke printer_smoke serial_smoke
    mouse_smoke bop_smoke
    dll-softpc/softpc.new/base/ccpu386/x87_span_spc486
    dll-softpc/softpc.new/base/ccpu386/x87_page_spc486
    dll-softpc/softpc.new/base/ccpu386/bit_index_spc486)
lib_storage_test_file_probe(dll-softpc-test-machine-tests)
target_sources(dll-softpc-test-machine-tests PRIVATE test/dll-softpc/compat/ccpu/observer_probe.c)
target_link_libraries(dll-softpc-test-machine-tests PRIVATE dll-softpc-machine)
set(test_mirror "${CMAKE_CURRENT_SOURCE_DIR}/src/dll-softpc/softpc.new")
foreach(probe IN ITEMS dual_media pit fdc printer serial mouse bop)
    set_property(SOURCE test/dll-softpc/machine/${probe}_smoke.c PROPERTY INCLUDE_DIRECTORIES
        "${test_mirror}/host/inc" "${test_mirror}/base/inc")
endforeach()
set_property(SOURCE test/dll-softpc/machine/checkpoint_smoke.c
    test/dll-softpc/softpc.new/base/system/event_queue_smoke.c PROPERTY INCLUDE_DIRECTORIES
    "${test_mirror}/host/inc" "${test_mirror}/base/ccpu386" "${test_mirror}/base/inc")

add_executable(dll-softpc-test-parallel-failure-smoke
    test/dll-softpc/compat/parallel_failure_smoke.c)
target_link_libraries(dll-softpc-test-parallel-failure-smoke PRIVATE lib-storage)
target_include_directories(dll-softpc-test-parallel-failure-smoke PRIVATE src src/dll-softpc
    $<TARGET_PROPERTY:dll-softpc-compat,INCLUDE_DIRECTORIES>)
target_compile_definitions(dll-softpc-test-parallel-failure-smoke PRIVATE
    $<TARGET_PROPERTY:dll-softpc-compat,COMPILE_DEFINITIONS>)
set_target_properties(dll-softpc-test-parallel-failure-smoke PROPERTIES
    C_STANDARD 90 C_EXTENSIONS ON)
add_test(NAME "dll-softpc/compat/parallel_failure_smoke" COMMAND dll-softpc-test-parallel-failure-smoke)
set_tests_properties("dll-softpc/compat/parallel_failure_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
add_executable(dll-softpc-test-sound-smoke test/dll-softpc/machine/sound_smoke.c test/lib/audio/pcm/probe.c)
target_link_libraries(dll-softpc-test-sound-smoke PRIVATE dll-softpc-machine)
target_include_directories(dll-softpc-test-sound-smoke PRIVATE
    src/dll-softpc/softpc.new/host/inc
    src/dll-softpc/softpc.new/base/inc)
add_test(NAME "dll-softpc/machine/sound_smoke" COMMAND dll-softpc-test-sound-smoke ppi)
add_test(NAME "integration/dll-softpc/sound_delivery_smoke" COMMAND dll-softpc-test-sound-smoke delivery)
add_executable(integration-dll-softpc-test-audio-lifecycle-smoke test/integration/dll-softpc/audio_lifecycle_smoke.c)
target_link_libraries(integration-dll-softpc-test-audio-lifecycle-smoke PRIVATE dll-softpc-machine)
target_include_directories(integration-dll-softpc-test-audio-lifecycle-smoke PRIVATE src src/dll-softpc)
add_test(NAME "integration/dll-softpc/audio_lifecycle_smoke" COMMAND integration-dll-softpc-test-audio-lifecycle-smoke)
set_tests_properties("integration/dll-softpc/audio_lifecycle_smoke" PROPERTIES
    LABELS "integration;native_audio")
add_executable(dll-softpc-test-keycode-smoke test/dll-softpc/softpc.new/host/src/win32/keycode_smoke.c)
target_sources(dll-softpc-test-keycode-smoke PRIVATE
    "$<FILTER:$<TARGET_OBJECTS:dll-softpc-devices>,INCLUDE,/nt_keycd[.]c[.]>")
target_link_libraries(dll-softpc-test-keycode-smoke PRIVATE lib-types)
target_include_directories(dll-softpc-test-keycode-smoke PRIVATE src/dll-softpc
    src/dll-softpc/softpc.new/host/inc
    src/dll-softpc/softpc.new/base/inc)
add_test(NAME "dll-softpc/softpc.new/host/src/keycode_smoke" COMMAND dll-softpc-test-keycode-smoke)
add_executable(dll-softpc-test-mirror-types-smoke test/dll-softpc/compat/mirror_types_smoke.c)
target_include_directories(dll-softpc-test-mirror-types-smoke PRIVATE src src/dll-softpc/compat
    src/dll-softpc/softpc.new/host/inc src/dll-softpc/softpc.new/base/inc)
add_test(NAME "dll-softpc/compat/mirror_types_smoke" COMMAND dll-softpc-test-mirror-types-smoke)
add_executable(dll-softpc-test-vga-frame-smoke
    test/dll-softpc/machine/vga_frame_smoke.c)
target_link_libraries(dll-softpc-test-vga-frame-smoke PRIVATE dll-softpc-machine)
add_test(NAME "dll-softpc/machine/vga_frame_smoke" COMMAND dll-softpc-test-vga-frame-smoke)
add_executable(dll-softpc-test-chain2-rule-smoke test/dll-softpc/softpc.new/base/cvidc/chain2_rule_smoke.c)
target_link_libraries(dll-softpc-test-chain2-rule-smoke PRIVATE dll-softpc-machine)
add_test(NAME "dll-softpc/softpc.new/base/cvidc/chain2_rule_smoke" COMMAND dll-softpc-test-chain2-rule-smoke)
add_executable(dll-softpc-test-text-console-compat-smoke
    test/dll-softpc/machine/text_console_compat_smoke.c
    test/dll-softpc/compat/win32/text_console_compat_smoke.c)
target_link_libraries(dll-softpc-test-text-console-compat-smoke PRIVATE dll-softpc-machine)
target_include_directories(dll-softpc-test-text-console-compat-smoke PRIVATE src src/dll-softpc)
add_test(NAME "dll-softpc/machine/text_console_compat_smoke"
    COMMAND dll-softpc-test-text-console-compat-smoke)
add_executable(dll-softpc-test-bios-access-smoke test/dll-softpc/softpc.new/base/ccpu386/bios_access_smoke.c)
target_link_libraries(dll-softpc-test-bios-access-smoke PRIVATE dll-softpc-machine)
target_include_directories(dll-softpc-test-bios-access-smoke PRIVATE
    src/dll-softpc/softpc.new/host/inc src/dll-softpc/softpc.new/base/inc)
add_test(NAME "dll-softpc/softpc.new/base/ccpu386/bios_access_smoke" COMMAND dll-softpc-test-bios-access-smoke)
foreach(probe IN ITEMS cpu-profile tss-debug)
    string(REPLACE "-" "_" test_name "${probe}")
    set(target dll-softpc-test-${probe}-smoke)
    add_executable(${target} test/dll-softpc/machine/${test_name}_smoke.c)
    target_link_libraries(${target} PRIVATE dll-softpc-machine)
    target_include_directories(${target} PRIVATE
        src/dll-softpc/softpc.new/host/inc src/dll-softpc/softpc.new/base/inc)
    add_test(NAME "dll-softpc/machine/${test_name}_spc486" COMMAND ${target})
endforeach()
set_tests_properties("dll-softpc/machine/cpu_profile_spc486" PROPERTIES TIMEOUT 120)
target_compile_definitions(dll-softpc-test-cpu-profile-smoke PRIVATE SPC486)

# Share profile-independent objects. The forced header rejects SPC486 use
# in any shared source or transitive include, including generated C-VID.
add_library(dll-softpc-runtime-spc386 STATIC)
foreach(machine IN ITEMS dll-softpc-runtime dll-softpc-runtime-spc386)
    target_sources(${machine} INTERFACE $<TARGET_OBJECTS:dll-softpc-product-firmware>)
    set_property(TARGET ${machine} PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE)
    target_link_options(${machine} INTERFACE -flto-partition=one)
endforeach()
foreach(owner IN ITEMS dll-softpc-ccpu-core dll-softpc-devices dll-softpc-compat)
    target_compile_options(${owner} PRIVATE -include "${CMAKE_CURRENT_SOURCE_DIR}/tools/checks/shared_profile.h")
    target_sources(dll-softpc-runtime PRIVATE $<TARGET_OBJECTS:${owner}>)
    target_sources(dll-softpc-runtime-spc386 PRIVATE $<TARGET_OBJECTS:${owner}>)
endforeach()
foreach(owner IN ITEMS dll-softpc-ccpu-core dll-softpc-devices)
    get_target_property(common ${owner} SOURCES)
    set(variants ${common})
    list(FILTER variants INCLUDE REGEX "/(bswap|cmpxchg|c_bsic|c_main|c_reg|c_seg|c_stack|c_tlb|invd|invlpg|mov|wbinvd|xadd|zfrsrvd|tape_io)[.]c$")
    list(REMOVE_ITEM common ${variants})
    set_property(TARGET ${owner} PROPERTY SOURCES "${common}")
    get_target_property(definitions ${owner} COMPILE_DEFINITIONS)
    list(REMOVE_ITEM definitions SPC486)
    foreach(cpu IN ITEMS spc386 spc486)
        add_library(${owner}-${cpu} OBJECT ${variants})
        set_target_properties(${owner}-${cpu} PROPERTIES
            INCLUDE_DIRECTORIES "$<TARGET_PROPERTY:${owner},INCLUDE_DIRECTORIES>"
            COMPILE_DEFINITIONS "${definitions}")
    endforeach()
    target_compile_definitions(${owner}-spc486 PRIVATE SPC486)
    target_sources(dll-softpc-runtime PRIVATE $<TARGET_OBJECTS:${owner}-spc486>)
    target_sources(dll-softpc-runtime-spc386 PRIVATE $<TARGET_OBJECTS:${owner}-spc386>)
endforeach()
set_target_properties(dll-softpc-ccpu-core dll-softpc-devices dll-softpc-compat
    dll-softpc-ccpu-core-spc386 dll-softpc-ccpu-core-spc486
    dll-softpc-devices-spc386 dll-softpc-devices-spc486
    PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
add_dependencies(dll-softpc-ccpu-core dll-softpc-cvid-sources)
target_link_libraries(dll-softpc-runtime-spc386 PRIVATE lib-storage lib-base lib-audio-pcm lib-audio-midi)
# The 386 probes reuse Machine objects and their own host link contract.
set(cpu_test_links "$<FILTER:$<TARGET_PROPERTY:dll-softpc-machine,LINK_LIBRARIES>,EXCLUDE,^dll-softpc-runtime$>")
softpc_test_suite(dll-softpc-test-machine-spc386-tests dll-softpc/machine
    machine_spc386 debug_watch_spc386 irq_spc386 pit_spc386
    dll-softpc/softpc.new/base/system/event_queue_spc386
    dll-softpc/softpc.new/base/keymouse/keyboard_spc386
    dll-softpc/softpc.new/base/ccpu386/x87_span_spc386
    dll-softpc/softpc.new/base/ccpu386/x87_page_spc386
    dll-softpc/softpc.new/base/ccpu386/bit_index_spc386)
foreach(target IN ITEMS dll-softpc-test-machine-tests dll-softpc-test-machine-spc386-tests)
    target_sources(${target} PRIVATE
        test/dll-softpc/machine/event_queue_driver.c
        test/dll-softpc/machine/keyboard_driver.c
        test/dll-softpc/machine/instruction_driver.c
        test/dll-softpc/softpc.new/base/system/irq_probe.c)
endforeach()
set_property(SOURCE
    test/dll-softpc/softpc.new/base/system/irq_probe.c
    test/dll-softpc/softpc.new/base/keymouse/keyboard_smoke.c
    test/dll-softpc/softpc.new/base/ccpu386/x87_span_smoke.c
    test/dll-softpc/softpc.new/base/ccpu386/x87_page_smoke.c
    test/dll-softpc/softpc.new/base/ccpu386/bit_index_smoke.c
    PROPERTY INCLUDE_DIRECTORIES "${test_mirror}/host/inc" "${test_mirror}/base/inc")
set(cpu_tests dll-softpc-test-machine-spc386-tests)
foreach(probe IN ITEMS cpu-profile bios-access tss-debug vga-frame)
    string(REPLACE "-" "_" test_name "${probe}")
    get_target_property(sources dll-softpc-test-${probe}-smoke SOURCES)
    add_executable(dll-softpc-test-${probe}-spc386-smoke ${sources})
    target_include_directories(dll-softpc-test-${probe}-spc386-smoke PRIVATE
        "${test_mirror}/host/inc" "${test_mirror}/base/inc")
    list(APPEND cpu_tests dll-softpc-test-${probe}-spc386-smoke)
    get_filename_component(test_owner "${sources}" DIRECTORY)
    string(REGEX REPLACE "^test/" "" test_owner "${test_owner}")
    add_test(NAME "${test_owner}/${test_name}_spc386" COMMAND dll-softpc-test-${probe}-spc386-smoke)
    set_tests_properties("${test_owner}/${test_name}_spc386" PROPERTIES
        TIMEOUT 120)
endforeach()
foreach(target IN LISTS cpu_tests)
    target_sources(${target} PRIVATE $<TARGET_OBJECTS:dll-softpc-machine>)
    target_include_directories(${target} PRIVATE src src/dll-softpc)
    target_compile_definitions(${target} PRIVATE SOFTPC_STANDALONE=1)
    target_link_libraries(${target} PRIVATE dll-softpc-runtime-spc386 ${cpu_test_links})
endforeach()
foreach(target IN ITEMS dll-softpc-test-tss-debug-smoke dll-softpc-test-tss-debug-spc386-smoke)
    target_link_options(${target} PRIVATE -Wl,--wrap=Int1_t -Wl,--wrap=Int1_f)
endforeach()
foreach(target IN ITEMS dll-softpc-test-bios-access-smoke dll-softpc-test-bios-access-spc386-smoke)
    target_link_options(${target} PRIVATE -Wl,--wrap=xtrn2phy -Wl,--wrap=host_simulate)
endforeach()
foreach(target IN ITEMS dll-softpc-test-vga-frame-smoke dll-softpc-test-vga-frame-spc386-smoke dll-softpc-test-chain2-rule-smoke)
    target_compile_options(${target} PRIVATE
        -Werror=pointer-to-int-cast -Werror=int-to-pointer-cast)
    target_include_directories(${target} BEFORE PRIVATE
        src/dll-softpc/compat
        src/dll-softpc/softpc.new/host/inc
        src/dll-softpc/softpc.new/base/inc
        src/dll-softpc/softpc.new/base/cvidc)
    target_compile_definitions(${target} PRIVATE
        CPU_40_STYLE CCPU C_VID CPU_486 V7VGA PROD SOFTPC_STANDALONE=1)
endforeach()
foreach(target IN ITEMS dll-softpc-test-vga-frame-smoke dll-softpc-test-vga-frame-spc386-smoke)
    target_sources(${target} PRIVATE test/dll-softpc/softpc.new/video_probe.c
        test/dll-softpc/compat/win32/dib_probe.c)
    target_link_options(${target} PRIVATE -Wl,--wrap=host_simulate)
endforeach()
set(cpu_profile_tests dll-softpc-test-cpu-profile-smoke dll-softpc-test-cpu-profile-spc386-smoke)
foreach(target IN LISTS cpu_profile_tests)
    target_link_options(${target} PRIVATE -Wl,--wrap=PF -Wl,--wrap=ica_intack -Wl,--wrap=do_intrupt -Wl,--wrap=OUT8)
endforeach()
foreach(target IN ITEMS dll-softpc-test-bios-access-smoke dll-softpc-test-bios-access-spc386-smoke dll-softpc-test-chain2-rule-smoke)
    target_sources(${target} PRIVATE $<TARGET_OBJECTS:dll-softpc-test-mirror-driver>)
endforeach()
add_executable(dll-softpc-test-device-contract-smoke
    test/dll-softpc/machine/device_contract_smoke.c)
target_link_libraries(dll-softpc-test-device-contract-smoke PRIVATE dll-softpc-machine)
target_include_directories(dll-softpc-test-device-contract-smoke PRIVATE
    src/dll-softpc/softpc.new/host/inc
    src/dll-softpc/softpc.new/base/inc)
add_test(NAME "dll-softpc/machine/device_contract_dma"
    COMMAND dll-softpc-test-device-contract-smoke dma)
add_test(NAME "dll-softpc/machine/device_contract_memory"
    COMMAND dll-softpc-test-device-contract-smoke memory)
add_test(NAME "dll-softpc/machine/device_contract_disk"
    COMMAND dll-softpc-test-device-contract-smoke disk)
add_test(NAME "dll-softpc/machine/device_contract_rom"
    COMMAND dll-softpc-test-device-contract-smoke rom)
add_test(NAME "dll-softpc/machine/device_contract_descriptor"
    COMMAND dll-softpc-test-device-contract-smoke descriptor)
add_test(NAME "dll-softpc/machine/device_contract_cmos"
    COMMAND dll-softpc-test-device-contract-smoke cmos)
add_test(NAME "dll-softpc/machine/device_contract_eoi"
    COMMAND dll-softpc-test-device-contract-smoke eoi)
add_test(NAME "dll-softpc/machine/device_contract_irq"
    COMMAND dll-softpc-test-device-contract-smoke irq)
add_test(NAME "dll-softpc/machine/device_contract_sb_dma"
    COMMAND dll-softpc-test-device-contract-smoke sb-dma)
add_test(NAME "dll-softpc/machine/device_contract_sb_commands"
    COMMAND dll-softpc-test-device-contract-smoke sb-commands)
add_test(NAME "integration/dll-softpc/sb_executor_smoke"
    COMMAND dll-softpc-test-device-contract-smoke sb-executor)
add_test(NAME "dll-softpc/machine/device_contract_sb_archive"
    COMMAND dll-softpc-test-device-contract-smoke sb-archive)
add_executable(dll-softpc-test-quick-time-smoke test/dll-softpc/compat/quick_time_smoke.c)
target_link_libraries(dll-softpc-test-quick-time-smoke PRIVATE dll-softpc-machine)
target_include_directories(dll-softpc-test-quick-time-smoke PRIVATE
    src/dll-softpc/softpc.new/host/inc
    src/dll-softpc/softpc.new/base/inc)
add_test(NAME "dll-softpc/compat/quick_time_smoke" COMMAND dll-softpc-test-quick-time-smoke)
set_tests_properties("dll-softpc/machine/checkpoint_smoke" PROPERTIES TIMEOUT 15)
add_executable(integration-dll-softpc-test-snapshot-transaction-smoke
    $<TARGET_OBJECTS:dll-softpc-test-machine>
    test/integration/dll-softpc/snapshot_transaction_smoke.c)
add_executable(dll-softpc-test-media-snapshot-smoke test/dll-softpc/compat/media_snapshot_smoke.c
    src/dll-softpc/compat/snapshot_stream.c)
target_include_directories(dll-softpc-test-media-snapshot-smoke PRIVATE src src/dll-softpc)
target_link_libraries(dll-softpc-test-media-snapshot-smoke PRIVATE lib-storage)
add_test(NAME "dll-softpc/compat/media_snapshot_smoke" COMMAND dll-softpc-test-media-snapshot-smoke)
set_tests_properties("dll-softpc/compat/media_snapshot_smoke" PROPERTIES TIMEOUT 20 LABELS "unit")
target_link_libraries(integration-dll-softpc-test-snapshot-transaction-smoke PRIVATE dll-softpc-machine
    emulator-machine kvm-base)
add_test(NAME "integration/dll-softpc/snapshot_transaction_smoke"
    COMMAND integration-dll-softpc-test-snapshot-transaction-smoke)
set_tests_properties("integration/dll-softpc/snapshot_transaction_smoke" PROPERTIES TIMEOUT 20 LABELS "integration")
set(SOFTPC_SNAPSHOT_CROSS_PROCESS_WORK_DIRECTORY
    "${CMAKE_CURRENT_BINARY_DIR}/test-work/integration/dll-softpc/snapshot_cross_process")
add_test(NAME "integration/dll-softpc/snapshot_cross_process"
    COMMAND "${CMAKE_COMMAND}"
        "-DSNAPSHOT_EXECUTABLE=$<TARGET_FILE:integration-dll-softpc-test-snapshot-transaction-smoke>"
        "-DSNAPSHOT_WORKING_DIRECTORY=${SOFTPC_SNAPSHOT_CROSS_PROCESS_WORK_DIRECTORY}"
        -P "${CMAKE_SOURCE_DIR}/test/integration/dll-softpc/snapshot_cross_process.cmake")
set_tests_properties("integration/dll-softpc/snapshot_cross_process" PROPERTIES TIMEOUT 30 LABELS "integration")
add_test(NAME "integration/dll-softpc/sb_archive_cross_process"
    COMMAND "${CMAKE_COMMAND}"
        "-DSB_EXECUTABLE=$<TARGET_FILE:dll-softpc-test-device-contract-smoke>"
        -P "${CMAKE_SOURCE_DIR}/test/integration/dll-softpc/sb_archive_cross_process.cmake")
set_tests_properties("integration/dll-softpc/sb_archive_cross_process" PROPERTIES TIMEOUT 30 LABELS "integration")
add_executable(dll-softpc-test-snapshot-boundary-smoke test/dll-softpc/machine/snapshot_boundary_smoke.c)
target_include_directories(dll-softpc-test-snapshot-boundary-smoke PRIVATE src src/dll-softpc)
add_test(NAME "dll-softpc/machine/snapshot_boundary_smoke" COMMAND dll-softpc-test-snapshot-boundary-smoke)
set_tests_properties("dll-softpc/machine/snapshot_boundary_smoke" PROPERTIES TIMEOUT 15)
softpc_test_suite(integration-dll-softpc-test-runtime-tests integration/dll-softpc
    partition_image_smoke runtime_smoke runtime_restart_boot_smoke runtime_input_continuation_smoke)
target_sources(integration-dll-softpc-test-runtime-tests PRIVATE
    test/integration/dll-softpc/win32/process.c $<TARGET_OBJECTS:dll-softpc-test-machine>)
target_link_libraries(integration-dll-softpc-test-runtime-tests PRIVATE
    dll-softpc-machine emulator-machine lib-types lib-console lib-console-broker lib-storage kvm-base kvm-window kvm-console)
target_include_directories(integration-dll-softpc-test-runtime-tests PRIVATE src/dll-softpc/product)
set_property(SOURCE test/integration/dll-softpc/runtime_restart_boot_smoke.c APPEND PROPERTY COMPILE_DEFINITIONS
    SOFTPC_TEST_RESTART_BOOT_IMAGE="${CMAKE_CURRENT_SOURCE_DIR}/assets/media/win31_en_installed.img")
# Start the long guest run early.
set_tests_properties("integration/dll-softpc/runtime_restart_boot_smoke" PROPERTIES
    LABELS "integration" COST 100)
# Only the measured standalone drivers. Never propagate to a library or an
# embedded implementation. The source boundary checks the actual commands.
set_property(SOURCE test/integration/dll-softpc/command_provider_smoke.c
    test/integration/dll-softpc/snapshot_transaction_smoke.c APPEND PROPERTY
    COMPILE_OPTIONS "$<$<AND:$<CONFIG:Release>,$<C_COMPILER_ID:GNU>>:-O1>")
add_executable(integration-dll-softpc-test-command-provider-smoke test/integration/dll-softpc/command_provider_smoke.c
    $<TARGET_OBJECTS:dll-softpc-product-extensions>)
target_link_libraries(integration-dll-softpc-test-command-provider-smoke PRIVATE ibmpc-product-floppy emulator-snapshot dll-softpc-machine ibmpc-product)
add_test(NAME "integration/dll-softpc/command_provider_smoke" COMMAND integration-dll-softpc-test-command-provider-smoke)
set_tests_properties("integration/dll-softpc/command_provider_smoke" PROPERTIES LABELS "integration" TIMEOUT 45)
add_executable(dll-softpc-test-x87-layout-smoke test/dll-softpc/softpc.new/host/inc/x87_layout_smoke.c)
target_include_directories(dll-softpc-test-x87-layout-smoke PRIVATE
    src src/dll-softpc
    src/dll-softpc/softpc.new/host/inc src/dll-softpc/softpc.new/base/inc)
target_compile_definitions(dll-softpc-test-x87-layout-smoke PRIVATE LITTLEND SOFTPC_STANDALONE)
add_test(NAME "dll-softpc/softpc.new/host/inc/x87_layout_smoke" COMMAND dll-softpc-test-x87-layout-smoke)
set_tests_properties("dll-softpc/softpc.new/host/inc/x87_layout_smoke" PROPERTIES LABELS "unit")
add_executable(dll-softpc-test-host-environment-smoke test/dll-softpc/compat/ccpu/host_environment_smoke.c)
target_include_directories(dll-softpc-test-host-environment-smoke PRIVATE
    src src/dll-softpc/compat/ccpu
    src/dll-softpc/softpc.new/host/inc src/dll-softpc/softpc.new/base/inc)
target_compile_definitions(dll-softpc-test-host-environment-smoke PRIVATE LITTLEND SOFTPC_STANDALONE)
add_test(NAME "dll-softpc/compat/ccpu/host_environment_smoke" COMMAND dll-softpc-test-host-environment-smoke)
add_executable(dll-softpc-test-gdp-state-smoke test/dll-softpc/softpc.new/base/cvidc/gdp_state_smoke.c)
target_include_directories(dll-softpc-test-gdp-state-smoke PRIVATE src/dll-softpc/softpc.new/base/cvidc
    $<TARGET_PROPERTY:dll-softpc-compat,INCLUDE_DIRECTORIES>)
target_compile_definitions(dll-softpc-test-gdp-state-smoke PRIVATE
    $<TARGET_PROPERTY:dll-softpc-compat,COMPILE_DEFINITIONS>)
add_test(NAME "dll-softpc/softpc.new/base/cvidc/gdp_state_smoke" COMMAND dll-softpc-test-gdp-state-smoke)
add_test(NAME "checks/standalone_source_boundary"
    COMMAND "${CMAKE_COMMAND}" "-DSOFTPC_SOURCE_DIR=${CMAKE_SOURCE_DIR}"
        "-DBOUNDARY_CONFIGURATION=$<CONFIG>" "-DCOMPILATION_DATABASE=${CMAKE_BINARY_DIR}/compile_commands.json"
        -P "${CMAKE_SOURCE_DIR}/tools/checks/standalone_source_boundary.cmake")
find_program(SOFTPC_NODE_EXECUTABLE NAMES node)
if(SOFTPC_NODE_EXECUTABLE)
    add_test(NAME "checks/documentation_links"
        COMMAND "${SOFTPC_NODE_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/tools/checks/documentation_links.mjs")
    add_test(NAME "checks/mirror_projection"
        COMMAND "${SOFTPC_NODE_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/tools/checks/mirror_projection.mjs")
    add_test(NAME "checks/cvid_local_storage"
        COMMAND "${SOFTPC_NODE_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/tools/checks/cvid_local_storage.mjs" "${cvid_output}")
    add_test(NAME "checks/cvid_templates"
        COMMAND "${SOFTPC_NODE_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/tools/checks/cvid_templates.mjs"
            "${cvid_output}")
    add_test(NAME "checks/build_cleanup/selftest"
        COMMAND "${SOFTPC_NODE_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/tools/checks/build_cleanup_selftest.mjs")
else()
    add_test(NAME "checks/documentation_links" COMMAND "${CMAKE_COMMAND}" -E false)
    add_test(NAME "checks/mirror_projection" COMMAND "${CMAKE_COMMAND}" -E false)
    add_test(NAME "checks/cvid_templates" COMMAND "${CMAKE_COMMAND}" -E false)
    add_test(NAME "checks/cvid_local_storage" COMMAND "${CMAKE_COMMAND}" -E false)
    add_test(NAME "checks/build_cleanup/selftest"
        COMMAND "${CMAKE_COMMAND}" -E false)
    message(STATUS "Node.js is required for repository checks including documentation links")
endif()
set_tests_properties("checks/build_cleanup/selftest" "checks/documentation_links" PROPERTIES LABELS "checks" TIMEOUT 60)
set_tests_properties("checks/mirror_projection" PROPERTIES LABELS "checks" TIMEOUT 30)
set_tests_properties("checks/cvid_templates" PROPERTIES LABELS "checks" TIMEOUT 180 COST 16)
set_tests_properties("checks/cvid_local_storage" PROPERTIES LABELS "checks" TIMEOUT 60)
add_test(NAME "checks/lib_types_base_convergence"
    COMMAND "${CMAKE_COMMAND}" "-DSOFTPC_SOURCE_DIR=${CMAKE_SOURCE_DIR}" -P
        "${CMAKE_SOURCE_DIR}/tools/checks/lib_types_base_convergence.cmake")
add_test(NAME "checks/lib_types_base_convergence_negative"
    COMMAND "${CMAKE_COMMAND}" "-DSOFTPC_SOURCE_DIR=${CMAKE_SOURCE_DIR}" -P
        "${CMAKE_SOURCE_DIR}/tools/checks/lib_types_base_convergence_negative.cmake")
add_test(NAME "checks/documentation_governance"
    COMMAND "${CMAKE_COMMAND}" "-DSOFTPC_SOURCE_DIR=${CMAKE_SOURCE_DIR}" -P
        "${CMAKE_SOURCE_DIR}/tools/Verify-DocumentationGovernance.cmake")
add_test(NAME "checks/documentation_governance/selftest"
    COMMAND "${CMAKE_COMMAND}" -DSELF_TEST=ON
        "-DSELF_TEST_ROOT=${CMAKE_BINARY_DIR}/documentation-governance-selftest" -P
        "${CMAKE_SOURCE_DIR}/tools/Verify-DocumentationGovernance.cmake")
add_test(NAME "checks/win32_presentation_manifest"
    COMMAND "${CMAKE_COMMAND}" "-DSOFTPC_SOURCE_DIR=${CMAKE_SOURCE_DIR}" -P
        "${CMAKE_SOURCE_DIR}/tools/checks/win32_presentation_manifest.cmake")
add_test(NAME "checks/xp_mirror"
    COMMAND "${CMAKE_COMMAND}" "-DSOFTPC_SOURCE_DIR=${CMAKE_SOURCE_DIR}" -P
        "${CMAKE_SOURCE_DIR}/tools/checks/xp_mirror.cmake")
add_test(NAME "checks/xp_mirror/selftest"
    COMMAND "${CMAKE_COMMAND}" "-DSOFTPC_SOURCE_DIR=${CMAKE_SOURCE_DIR}"
        "-DSELF_TEST_ROOT=${CMAKE_BINARY_DIR}/xp-mirror-selftest" -P
        "${CMAKE_SOURCE_DIR}/tools/checks/xp_mirror_selftest.cmake")
add_test(NAME "checks/inward_component_boundaries"
    COMMAND "${CMAKE_COMMAND}" "-DSOFTPC_SOURCE_DIR=${CMAKE_SOURCE_DIR}" -P
        "${CMAKE_SOURCE_DIR}/tools/checks/inward_component_boundaries.cmake")
set_tests_properties("checks/inward_component_boundaries" PROPERTIES LABELS "checks")
add_test(NAME "checks/inward_component_boundaries/selftest"
    COMMAND "${CMAKE_COMMAND}" "-DSOFTPC_SOURCE_DIR=${CMAKE_SOURCE_DIR}"
        "-DSELF_TEST_ROOT=${CMAKE_BINARY_DIR}/inward-component-boundaries-selftest" -P
        "${CMAKE_SOURCE_DIR}/tools/checks/inward_component_boundaries_selftest.cmake")
set_tests_properties("checks/inward_component_boundaries/selftest" PROPERTIES LABELS "checks")

# Smoke tests intentionally use assert() for both the operation and its
# postcondition.  Keep those checks live even when validating an optimized
# machine library; production targets retain their normal Release NDEBUG.
set(SOFTPC_TEST_TARGETS dll-softpc-test-machine-tests integration-dll-softpc-test-runtime-tests ${cpu_tests}
    dll-softpc-test-tss-debug-smoke
    dll-softpc-test-chain2-rule-smoke dll-softpc-test-host-environment-smoke dll-softpc-test-gdp-state-smoke
    dll-softpc-test-bios-access-smoke dll-softpc-test-cpu-profile-smoke
    dll-softpc-test-media-snapshot-smoke
    dll-softpc-test-parallel-failure-smoke
    dll-softpc-test-sound-smoke
    integration-dll-softpc-test-audio-lifecycle-smoke
    dll-softpc-test-keycode-smoke
    dll-softpc-test-vga-frame-smoke
    dll-softpc-test-text-console-compat-smoke
    dll-softpc-test-device-contract-smoke
    dll-softpc-test-quick-time-smoke
    integration-dll-softpc-test-snapshot-transaction-smoke
    dll-softpc-test-snapshot-boundary-smoke
)
add_executable(dll-softpc-test-queue-archive-smoke test/dll-softpc/softpc.new/base/system/queue_archive_smoke.c)
target_include_directories(dll-softpc-test-queue-archive-smoke PRIVATE src src/dll-softpc
    $<TARGET_PROPERTY:dll-softpc-devices,INCLUDE_DIRECTORIES>)
target_compile_definitions(dll-softpc-test-queue-archive-smoke PRIVATE
    $<TARGET_PROPERTY:dll-softpc-devices,COMPILE_DEFINITIONS>)
# The source-local fixture calls the real private capture path; discard unrelated
# device entry points instead of exporting a test-only production interface.
target_compile_options(dll-softpc-test-queue-archive-smoke PRIVATE -fwhole-program)
set_target_properties(dll-softpc-test-queue-archive-smoke PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
add_test(NAME "dll-softpc/softpc.new/base/system/queue_archive_smoke" COMMAND dll-softpc-test-queue-archive-smoke)
set_tests_properties("dll-softpc/softpc.new/base/system/queue_archive_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
list(APPEND SOFTPC_TEST_TARGETS dll-softpc-test-queue-archive-smoke)
add_executable(dll-softpc-test-sound-state-smoke test/dll-softpc/softpc.new/host/src/win32/sound_state_smoke.c)
target_include_directories(dll-softpc-test-sound-state-smoke PRIVATE src src/dll-softpc
    $<TARGET_PROPERTY:dll-softpc-devices,INCLUDE_DIRECTORIES>)
target_compile_definitions(dll-softpc-test-sound-state-smoke PRIVATE
    $<TARGET_PROPERTY:dll-softpc-devices,COMPILE_DEFINITIONS>)
set_target_properties(dll-softpc-test-sound-state-smoke PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
add_test(NAME "dll-softpc/softpc.new/host/src/sound_state_smoke" COMMAND dll-softpc-test-sound-state-smoke)
set_tests_properties("dll-softpc/softpc.new/host/src/sound_state_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
list(APPEND SOFTPC_TEST_TARGETS dll-softpc-test-sound-state-smoke)
add_executable(dll-softpc-test-audio-first-tone-smoke test/dll-softpc/compat/audio_first_tone_smoke.c)
target_link_libraries(dll-softpc-test-audio-first-tone-smoke PRIVATE lib-base lib-types)
target_include_directories(dll-softpc-test-audio-first-tone-smoke PRIVATE src src/dll-softpc
    $<TARGET_PROPERTY:dll-softpc-compat,INCLUDE_DIRECTORIES>)
target_compile_definitions(dll-softpc-test-audio-first-tone-smoke PRIVATE
    $<TARGET_PROPERTY:dll-softpc-compat,COMPILE_DEFINITIONS>)
set_target_properties(dll-softpc-test-audio-first-tone-smoke PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
add_test(NAME "dll-softpc/compat/audio_first_tone_smoke" COMMAND dll-softpc-test-audio-first-tone-smoke)
set_tests_properties("dll-softpc/compat/audio_first_tone_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
list(APPEND SOFTPC_TEST_TARGETS dll-softpc-test-audio-first-tone-smoke)
add_executable(dll-softpc-test-audio-first-delivery-smoke test/dll-softpc/compat/audio_first_delivery_smoke.c test/lib/audio/pcm/probe.c)
target_link_libraries(dll-softpc-test-audio-first-delivery-smoke PRIVATE lib-audio-pcm lib-base lib-types)
target_include_directories(dll-softpc-test-audio-first-delivery-smoke PRIVATE src src/dll-softpc
    $<TARGET_PROPERTY:dll-softpc-compat,INCLUDE_DIRECTORIES>)
target_compile_definitions(dll-softpc-test-audio-first-delivery-smoke PRIVATE
    $<TARGET_PROPERTY:dll-softpc-compat,COMPILE_DEFINITIONS>)
set_target_properties(dll-softpc-test-audio-first-delivery-smoke PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
add_test(NAME "dll-softpc/compat/audio_first_delivery_smoke" COMMAND dll-softpc-test-audio-first-delivery-smoke)
set_tests_properties("dll-softpc/compat/audio_first_delivery_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
list(APPEND SOFTPC_TEST_TARGETS dll-softpc-test-audio-first-delivery-smoke)
add_executable(dll-softpc-test-sb-pcm-smoke test/dll-softpc/compat/sb_pcm_smoke.c
    src/dll-softpc/compat/sb_pcm.c)
target_include_directories(dll-softpc-test-sb-pcm-smoke PRIVATE src src/dll-softpc)
target_link_libraries(dll-softpc-test-sb-pcm-smoke PRIVATE lib-types)
add_test(NAME "dll-softpc/compat/sb_pcm_smoke" COMMAND dll-softpc-test-sb-pcm-smoke)
set_tests_properties("dll-softpc/compat/sb_pcm_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
list(APPEND SOFTPC_TEST_TARGETS dll-softpc-test-sb-pcm-smoke)
add_executable(dll-softpc-test-sb-mixer-smoke
    test/dll-softpc/softpc.new/host/src/sb_mixer_smoke.c
    src/dll-softpc/softpc.new/host/src/nt_sbmxr.c)
target_include_directories(dll-softpc-test-sb-mixer-smoke PRIVATE src src/dll-softpc
    src/dll-softpc/softpc.new/host/inc src/dll-softpc/softpc.new/base/inc)
target_link_libraries(dll-softpc-test-sb-mixer-smoke PRIVATE lib-types)
add_test(NAME "dll-softpc/softpc.new/host/src/sb_mixer_smoke" COMMAND dll-softpc-test-sb-mixer-smoke)
set_tests_properties("dll-softpc/softpc.new/host/src/sb_mixer_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
list(APPEND SOFTPC_TEST_TARGETS dll-softpc-test-sb-mixer-smoke)
add_executable(dll-softpc-test-sb-fm-smoke
    test/dll-softpc/softpc.new/host/src/sb_fm_smoke.c)
target_include_directories(dll-softpc-test-sb-fm-smoke PRIVATE src src/dll-softpc
    src/dll-softpc/softpc.new/host/inc src/dll-softpc/softpc.new/base/inc)
target_link_libraries(dll-softpc-test-sb-fm-smoke PRIVATE dll-softpc-machine)
add_test(NAME "dll-softpc/softpc.new/host/src/sb_fm_smoke" COMMAND dll-softpc-test-sb-fm-smoke)
set_tests_properties("dll-softpc/softpc.new/host/src/sb_fm_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
list(APPEND SOFTPC_TEST_TARGETS dll-softpc-test-sb-fm-smoke)
add_executable(dll-softpc-test-sb-midi-smoke
    test/dll-softpc/softpc.new/host/src/sb_midi_smoke.c
    $<TARGET_OBJECTS:dll-softpc-test-dsp-midi>)
target_include_directories(dll-softpc-test-sb-midi-smoke PRIVATE src src/dll-softpc
    src/dll-softpc/softpc.new/host/inc src/dll-softpc/softpc.new/base/inc)
target_link_libraries(dll-softpc-test-sb-midi-smoke PRIVATE lib-types)
add_test(NAME "dll-softpc/softpc.new/host/src/sb_midi_smoke" COMMAND dll-softpc-test-sb-midi-smoke)
set_tests_properties("dll-softpc/softpc.new/host/src/sb_midi_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
list(APPEND SOFTPC_TEST_TARGETS dll-softpc-test-sb-midi-smoke)
add_executable(dll-softpc-test-sb-midi-output-smoke
    test/dll-softpc/compat/sb_midi_smoke.c $<TARGET_OBJECTS:dll-softpc-test-compat-midi>)
target_include_directories(dll-softpc-test-sb-midi-output-smoke PRIVATE src src/dll-softpc)
target_link_libraries(dll-softpc-test-sb-midi-output-smoke PRIVATE lib-types)
add_test(NAME "dll-softpc/compat/sb_midi_smoke" COMMAND dll-softpc-test-sb-midi-output-smoke)
set_tests_properties("dll-softpc/compat/sb_midi_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
list(APPEND SOFTPC_TEST_TARGETS dll-softpc-test-sb-midi-output-smoke)
add_executable(integration-dll-softpc-test-sb-midi-native-smoke
    test/integration/dll-softpc/win32/sb_midi_native_smoke.c
    $<TARGET_OBJECTS:dll-softpc-test-dsp-midi> $<TARGET_OBJECTS:dll-softpc-test-compat-midi>)
target_include_directories(integration-dll-softpc-test-sb-midi-native-smoke PRIVATE src src/dll-softpc
    src/dll-softpc/softpc.new/host/inc src/dll-softpc/softpc.new/base/inc)
target_link_libraries(integration-dll-softpc-test-sb-midi-native-smoke PRIVATE lib-base lib-audio-midi)
add_test(NAME "integration/dll-softpc/sb_midi_native_smoke" COMMAND integration-dll-softpc-test-sb-midi-native-smoke)
set_tests_properties("integration/dll-softpc/sb_midi_native_smoke" PROPERTIES
    LABELS "integration;native_audio" TIMEOUT 60 SKIP_RETURN_CODE 77 RESOURCE_LOCK native_midi)
list(APPEND SOFTPC_TEST_TARGETS integration-dll-softpc-test-sb-midi-native-smoke)
foreach(probe IN ITEMS machine/platform compat/audio compat/hdd_media compat/gfi_image)
    get_filename_component(probe_name "${probe}" NAME)
    string(REPLACE "_" "-" probe_name "${probe_name}")
    set(probe_target dll-softpc-test-${probe_name}-failure-smoke)
    add_executable(${probe_target} test/dll-softpc/${probe}_failure_smoke.c)
    target_include_directories(${probe_target} PRIVATE src src/dll-softpc
        $<TARGET_PROPERTY:dll-softpc-compat,INCLUDE_DIRECTORIES>)
    target_compile_definitions(${probe_target} PRIVATE
        $<TARGET_PROPERTY:dll-softpc-compat,COMPILE_DEFINITIONS>)
    # The probes include the actual legacy-facing implementation.
    set_target_properties(${probe_target} PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
    add_test(NAME "dll-softpc/${probe}_failure_smoke" COMMAND ${probe_target})
    set_tests_properties("dll-softpc/${probe}_failure_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
    list(APPEND SOFTPC_TEST_TARGETS ${probe_target})
endforeach()
target_link_libraries(dll-softpc-test-platform-failure-smoke PRIVATE dll-softpc-machine)
target_link_libraries(dll-softpc-test-gfi-image-failure-smoke PRIVATE dll-softpc-machine)
target_link_libraries(dll-softpc-test-hdd-media-failure-smoke PRIVATE lib-storage)
target_sources(dll-softpc-test-audio-failure-smoke PRIVATE
    "$<FILTER:$<TARGET_OBJECTS:dll-softpc-devices>,INCLUDE,/nt_sound[.]c[.]>")
target_link_libraries(dll-softpc-test-audio-failure-smoke PRIVATE lib-base)
target_sources(dll-softpc-test-platform-failure-smoke PRIVATE test/dll-softpc/compat/win32/platform_failure_smoke.c)
get_target_property(shutdown_test_links dll-softpc-product LINK_LIBRARIES)
add_executable(dll-softpc-test-platform-failure-spc386-smoke
    test/dll-softpc/machine/platform_failure_smoke.c
    test/dll-softpc/compat/win32/platform_failure_smoke.c $<TARGET_OBJECTS:dll-softpc-machine>)
target_include_directories(dll-softpc-test-platform-failure-spc386-smoke PRIVATE src src/dll-softpc
    $<TARGET_PROPERTY:dll-softpc-compat,INCLUDE_DIRECTORIES>)
target_compile_definitions(dll-softpc-test-platform-failure-spc386-smoke PRIVATE
    "$<FILTER:$<TARGET_PROPERTY:dll-softpc-compat,COMPILE_DEFINITIONS>,EXCLUDE,^SPC486$>")
target_link_libraries(dll-softpc-test-platform-failure-spc386-smoke PRIVATE
    dll-softpc-runtime-spc386 ${cpu_test_links})
set_target_properties(dll-softpc-test-platform-failure-spc386-smoke PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
add_test(NAME "dll-softpc/machine/platform_failure_smoke_spc386"
    COMMAND dll-softpc-test-platform-failure-spc386-smoke)
set_tests_properties("dll-softpc/machine/platform_failure_smoke_spc386"
    PROPERTIES LABELS "unit" TIMEOUT 15)
foreach(target IN ITEMS dll-softpc-test-platform-failure-smoke dll-softpc-test-platform-failure-spc386-smoke)
    target_link_options(${target} PRIVATE -Wl,--wrap=setup_global_data_ptr -Wl,--wrap=dll_softpc_compat_standalone_dib_init)
endforeach()
list(APPEND SOFTPC_TEST_TARGETS dll-softpc-test-platform-failure-spc386-smoke)
add_executable(integration-dll-softpc-test-presentation-shutdown-smoke
    test/integration/dll-softpc/presentation_shutdown_smoke.c)
target_include_directories(integration-dll-softpc-test-presentation-shutdown-smoke PRIVATE src src/dll-softpc
    src/dll-softpc/compat src/dll-softpc/product)
get_target_property(shutdown_test_sources dll-softpc-product SOURCES)
target_sources(integration-dll-softpc-test-presentation-shutdown-smoke PRIVATE ${shutdown_test_sources})
target_link_libraries(integration-dll-softpc-test-presentation-shutdown-smoke PRIVATE dll-softpc-runtime
    exe-nxvm-product ${shutdown_test_links})
add_test(NAME "integration/dll-softpc/presentation_shutdown_smoke"
    COMMAND integration-dll-softpc-test-presentation-shutdown-smoke)
set_tests_properties("integration/dll-softpc/presentation_shutdown_smoke" PROPERTIES LABELS "integration" TIMEOUT 10)
list(APPEND SOFTPC_TEST_TARGETS integration-dll-softpc-test-presentation-shutdown-smoke)
list(APPEND SOFTPC_TEST_TARGETS integration-dll-softpc-test-command-provider-smoke)
list(APPEND SOFTPC_TEST_TARGETS dll-softpc-test-x87-layout-smoke)
# MinGW cannot lock an incremental cache. Each shared directory has one
# Ninja writer. Keep the product and CPU profile wrappers private.
if(CMAKE_GENERATOR STREQUAL "Ninja" AND CMAKE_C_COMPILER_ID STREQUAL "GNU"
        AND CMAKE_C_COMPILER_VERSION VERSION_GREATER_EQUAL 16)
    set(cache_dir "${CMAKE_CURRENT_BINARY_DIR}/lto/${CMAKE_C_COMPILER_VERSION}")
    set(lto_pools spc386 spc486-0 spc486-1 spc486-2)
    foreach(pool IN LISTS lto_pools)
        set_property(GLOBAL APPEND PROPERTY JOB_POOLS ${pool}=1)
    endforeach()
    set(private_lto dll-softpc-product ${cpu_profile_tests})
    foreach(cache IN LISTS private_lto lto_pools)
        file(MAKE_DIRECTORY "${cache_dir}/${cache}")
    endforeach()
    set(next486 0)
    foreach(target IN ITEMS dll-softpc-product ${SOFTPC_TEST_TARGETS})
        get_target_property(links ${target} LINK_LIBRARIES)
        if(target IN_LIST private_lto)
            set(cache ${target})
        elseif("dll-softpc-runtime-spc386" IN_LIST links)
            set(cache spc386)
            set_property(TARGET ${target} PROPERTY JOB_POOL_LINK ${cache})
        elseif("dll-softpc-machine" IN_LIST links OR "dll-softpc-runtime" IN_LIST links)
            set(cache spc486-${next486})
            math(EXPR next486 "(${next486} + 1) % 3")
            set_property(TARGET ${target} PROPERTY JOB_POOL_LINK ${cache})
        else()
            continue()
        endif()
        target_link_options(${target} PRIVATE
            "-flto-incremental=${cache_dir}/${cache}" -flto-incremental-cache-size=8)
    endforeach()
endif()
# Share only test objects with the same compile contract. The native MIDI
# test keeps its real sink and never receives a mock.
add_library(dll-softpc-test-pcm OBJECT test/dll-softpc/fixture_pcm.c)
add_library(dll-softpc-test-midi OBJECT test/dll-softpc/fixture_midi.c)
add_library(dll-softpc-test-mirror-driver OBJECT test/dll-softpc/machine/mirror_driver.c)
add_library(dll-softpc-test-machine OBJECT test/integration/dll-softpc/machine_fixture.c)
add_library(dll-softpc-test-dsp-midi OBJECT src/dll-softpc/softpc.new/host/src/nt_sbmid.c)
add_library(dll-softpc-test-compat-midi OBJECT src/dll-softpc/compat/sb_midi.c)
target_compile_options(dll-softpc-test-mirror-driver PRIVATE
    -Werror=pointer-to-int-cast -Werror=int-to-pointer-cast)
target_include_directories(dll-softpc-test-mirror-driver PRIVATE src/dll-softpc)
target_link_libraries(dll-softpc-test-mirror-driver PRIVATE dll-softpc-machine)
target_include_directories(dll-softpc-test-machine PRIVATE src/dll-softpc)
target_link_libraries(dll-softpc-test-machine PRIVATE dll-softpc-machine emulator-machine)
target_include_directories(dll-softpc-test-dsp-midi PRIVATE src src/dll-softpc
    src/dll-softpc/softpc.new/host/inc src/dll-softpc/softpc.new/base/inc)
target_include_directories(dll-softpc-test-compat-midi PRIVATE src src/dll-softpc)
foreach(kind IN ITEMS pcm midi dsp-midi compat-midi)
    target_link_libraries(dll-softpc-test-${kind} PRIVATE lib-types)
endforeach()
foreach(target IN ITEMS dll-softpc-test-machine-tests integration-dll-softpc-test-runtime-tests ${cpu_tests}
    dll-softpc-test-tss-debug-smoke
    dll-softpc-test-bios-access-smoke dll-softpc-test-cpu-profile-smoke
    dll-softpc-test-sb-fm-smoke
    dll-softpc-test-vga-frame-smoke dll-softpc-test-chain2-rule-smoke dll-softpc-test-text-console-compat-smoke
    dll-softpc-test-quick-time-smoke
    dll-softpc-test-platform-failure-smoke dll-softpc-test-platform-failure-spc386-smoke integration-dll-softpc-test-snapshot-transaction-smoke
    integration-dll-softpc-test-command-provider-smoke
    integration-dll-softpc-test-presentation-shutdown-smoke)
    target_sources(${target} PRIVATE $<TARGET_OBJECTS:dll-softpc-test-pcm>
        $<TARGET_OBJECTS:dll-softpc-test-midi>)
endforeach()
target_sources(dll-softpc-test-sound-smoke PRIVATE $<TARGET_OBJECTS:dll-softpc-test-midi>)
foreach(softpc_test_target IN LISTS SOFTPC_TEST_TARGETS)
    target_include_directories(${softpc_test_target} PRIVATE src/dll-softpc)
endforeach()
foreach(softpc_test_target IN ITEMS ${SOFTPC_TEST_TARGETS} dll-softpc-test-config-smoke dll-softpc-test-extensions-smoke
        dll-softpc-test-pcm dll-softpc-test-midi dll-softpc-test-mirror-driver dll-softpc-test-machine
        dll-softpc-test-dsp-midi dll-softpc-test-compat-midi)
    if(MSVC)
        target_compile_options(${softpc_test_target} PRIVATE /UNDEBUG)
    else()
        target_compile_options(${softpc_test_target} PRIVATE -UNDEBUG)
    endif()
endforeach()

# Native probes have separate processes and share the interactive lock below.
function(softpc_host_test_options target)
    lib_test_assertions(${target})
    set_property(TARGET ${target} PROPERTY C_STANDARD 11)
    if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
endfunction()

add_executable(integration-dll-softpc-test-desktop tools/desktop.c)

function(softpc_host_test name resource lock)
    string(REPLACE "_" "-" stem "${name}")
    set(target integration-dll-softpc-test-${stem}-smoke)
    set(case integration/dll-softpc/${name}_smoke)
    add_executable(${target} test/${case}.c)
    target_link_libraries(${target} PRIVATE ${ARGN})
    softpc_host_test_options(${target})
    if(resource STREQUAL "desktop")
        add_dependencies(${target} integration-dll-softpc-test-desktop)
        add_test(NAME ${case} COMMAND integration-dll-softpc-test-desktop "$<TARGET_FILE:${target}>")
    else()
        add_test(NAME ${case} COMMAND ${target})
    endif()
    set_tests_properties(${case} PROPERTIES LABELS "${resource}" RESOURCE_LOCK "${lock}" TIMEOUT 30)
endfunction()

add_library(integration-dll-softpc-test-broker-display OBJECT
    test/lib/console-broker/display.c test/lib/console/win32/display.c)
softpc_host_test_options(integration-dll-softpc-test-broker-display)
target_link_libraries(integration-dll-softpc-test-broker-display PRIVATE lib-console)
softpc_host_test(lib_console_broker_display desktop native_desktop
    integration-dll-softpc-test-broker-display lib-console)
softpc_host_test(kvm_console_broker_display desktop native_desktop
    integration-dll-softpc-test-broker-display lib-console-broker kvm-console)
softpc_host_test(kvm_frontend desktop native_desktop kvm-session lib-console-broker)
softpc_host_test(kvm_window_modal desktop native_desktop kvm-window)
softpc_host_test(kvm_window_retirement desktop native_desktop kvm-window)
lib_window_test_fixture(integration-dll-softpc-test-kvm-frontend-smoke desktop)
lib_window_test_fixture(integration-dll-softpc-test-kvm-window-modal-smoke desktop)
lib_window_test_fixture(integration-dll-softpc-test-kvm-window-retirement-smoke retirement)
target_sources(integration-dll-softpc-test-kvm-window-retirement-smoke PRIVATE test/kvm/window/retirement.c)
set_tests_properties(integration/dll-softpc/kvm_frontend_smoke PROPERTIES TIMEOUT 90)

add_executable(integration-dll-softpc-test-package-smoke test/integration/dll-softpc/win32/package_smoke.c)
# Use the released layout and immutable media with a disposable overlay configuration.
file(GENERATE OUTPUT "${SOFTPC_OUTPUT_DIRECTORY}/nxvm.ini" CONTENT
    "[common]\nbackend=softpc32.dll\nconsole_control=1\n[softpc]\nfixed_disk0=\"${CMAKE_CURRENT_SOURCE_DIR}/assets/media/win31_en_installed.img\"\nfixed_disk0_mode=overlay\n" NEWLINE_STYLE LF)
target_include_directories(integration-dll-softpc-test-package-smoke PRIVATE src)
target_link_libraries(integration-dll-softpc-test-package-smoke PRIVATE lib-base lib-storage)
add_dependencies(integration-dll-softpc-test-package-smoke exe-nxvm dll-softpc-product)
target_compile_definitions(integration-dll-softpc-test-package-smoke PRIVATE
    SOFTPC_PACKAGE_DIRECTORY="."
    SOFTPC_PACKAGE_EXECUTABLE="./${SOFTPC_LAUNCHER_NAME}.exe"
    SOFTPC_PACKAGE_MEDIA_DIRECTORY="${CMAKE_CURRENT_SOURCE_DIR}/assets/media")
if(WIN32)
    target_link_libraries(integration-dll-softpc-test-package-smoke PRIVATE user32)
endif()
add_dependencies(integration-dll-softpc-test-package-smoke integration-dll-softpc-test-desktop)
add_test(NAME "integration/dll-softpc/package_smoke" COMMAND integration-dll-softpc-test-desktop "${CMAKE_COMMAND}"
    "-DPROGRAM=$<TARGET_FILE:integration-dll-softpc-test-package-smoke>" -P "${CMAKE_SOURCE_DIR}/tools/run_package_test.cmake")
set_tests_properties("integration/dll-softpc/package_smoke" PROPERTIES
    LABELS "integration;dll-softpc;desktop;x86"
    TIMEOUT 105
    WORKING_DIRECTORY "${SOFTPC_OUTPUT_DIRECTORY}")

set(SOFTPC_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
include(tools/checks/build_ownership.cmake)
add_custom_target(build-integration-tests)
set(REPOSITORY_TEST_WORK "${CMAKE_BINARY_DIR}/test-work")
add_subdirectory(test/exe-nxvm)
add_subdirectory(test/integration/exe-nxvm)
add_custom_target(dll-softpc-tests DEPENDS exe-nxvm dll-softpc-product ${product_tests}
    build-integration-tests)
add_test(NAME "checks/services/dll-softpc-product" COMMAND "${CMAKE_COMMAND}"
    "-DIMAGE=$<TARGET_FILE:dll-softpc-product>" "-DOBJDUMP=${CMAKE_OBJDUMP}" "-DWIDTH=${repository_width}"
    -P "${CMAKE_SOURCE_DIR}/test/exe-nxvm/verify_services.cmake")
target_link_libraries(dll-softpc-product PRIVATE exe-nxvm-services)
include(cmake/VmBackend.cmake)
repository_bind_services("${CMAKE_SOURCE_DIR}")
if(CMAKE_GENERATOR STREQUAL "Ninja")
    add_custom_target(dll-softpc-check-inner
        COMMAND "${CMAKE_COMMAND}" "-DROOT=${CMAKE_SOURCE_DIR}" "-DNINJA=${CMAKE_MAKE_PROGRAM}"
            -P "${CMAKE_SOURCE_DIR}/tools/checks/layers.cmake"
        VERBATIM)
endif()
add_test(NAME "checks/x86_boundary_negative" COMMAND "${SOFTPC_NODE_EXECUTABLE}"
    "${CMAKE_SOURCE_DIR}/tools/checks/x86_boundary_negative.mjs")
set_tests_properties("checks/x86_boundary_negative" PROPERTIES LABELS "checks")
add_test(NAME "checks/qualification" COMMAND "${SOFTPC_NODE_EXECUTABLE}"
    "${CMAKE_SOURCE_DIR}/tools/checks/qualification.mjs" "${CMAKE_COMMAND}" "$<TARGET_FILE:exe-nxvm>"
    "${host_object}" "${host_stamp}" "$<TARGET_FILE:dll-softpc-product>")
set_tests_properties("checks/qualification" PROPERTIES LABELS "checks" TIMEOUT 30 COST 17)
add_test(NAME "checks/test_registration" COMMAND "${SOFTPC_NODE_EXECUTABLE}"
    "${CMAKE_SOURCE_DIR}/tools/checks/test_registration.mjs"
    "${CMAKE_CTEST_COMMAND}" "${CMAKE_BINARY_DIR}" ${product_tests})
add_test(NAME "checks/build_ownership_negative" COMMAND "${CMAKE_COMMAND}"
    "-DSOFTPC_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}"
    -P "${CMAKE_CURRENT_SOURCE_DIR}/tools/checks/build_ownership.cmake")
set_tests_properties("checks/build_ownership_negative" PROPERTIES LABELS "checks")

# Parallel background tests must not share generated media, snapshots or probe
# files. Checked-in media is supplied through an explicit read-only path, so
# every non-desktop test may use a private ignored build directory.  A test's
# registered owner path is also the one source of truth for its tier labels.
get_property(softpc_registered_tests DIRECTORY PROPERTY TESTS)
foreach(softpc_registered_test IN LISTS softpc_registered_tests)
    get_test_property(${softpc_registered_test} LABELS softpc_registered_labels)
    if(softpc_registered_labels STREQUAL "NOTFOUND")
        set(softpc_registered_labels)
    endif()
    if(softpc_registered_test MATCHES "^dll-softpc/")
        list(APPEND softpc_registered_labels unit dll-softpc)
    elseif(softpc_registered_test MATCHES "^integration/dll-softpc/")
        list(APPEND softpc_registered_labels integration dll-softpc)
    elseif(softpc_registered_test MATCHES "^checks/")
        list(APPEND softpc_registered_labels checks)
    endif()
    list(REMOVE_DUPLICATES softpc_registered_labels)
    set_tests_properties(${softpc_registered_test} PROPERTIES
        LABELS "${softpc_registered_labels}")
    if("desktop" IN_LIST softpc_registered_labels OR "native_audio" IN_LIST softpc_registered_labels)
        set_property(TEST "${softpc_registered_test}" APPEND PROPERTY RESOURCE_LOCK interactive)
        set_tests_properties("${softpc_registered_test}" PROPERTIES COST 20)
    endif()
    if(NOT softpc_registered_test STREQUAL "integration/dll-softpc/package_smoke")
        set(softpc_test_work_directory
            "${CMAKE_CURRENT_BINARY_DIR}/test-work/${softpc_registered_test}")
        file(MAKE_DIRECTORY "${softpc_test_work_directory}")
        set_tests_properties(${softpc_registered_test} PROPERTIES
            WORKING_DIRECTORY "${softpc_test_work_directory}")
    endif()
endforeach()
