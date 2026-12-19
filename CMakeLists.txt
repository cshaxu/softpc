cmake_minimum_required(VERSION 3.23)
if(DEFINED SOFTPC_ARTIFACT_ARCHITECTURE AND NOT SOFTPC_ARTIFACT_ARCHITECTURE STREQUAL "x86")
    message(FATAL_ERROR "SoftPC supports only x86")
endif()
include(tools/build_cache.cmake)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
project(softpcvm LANGUAGES C RC)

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
set_source_files_properties(src/app-softpc/compat/video.c PROPERTIES COMPILE_OPTIONS "-std=gnu11")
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
    "${CMAKE_CURRENT_SOURCE_DIR}/src/app-softpc/product/firmware.rc")
set(SOFTPC_FIRMWARE_ROMS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/app-softpc/softpc.new/roms/bios1.rom"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/app-softpc/softpc.new/roms/bios4.rom"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/app-softpc/softpc.new/roms/v7vga.rom")
include("${CMAKE_CURRENT_SOURCE_DIR}/tools/verify_firmware_roms.cmake")
softpc_verify_firmware_roms("${CMAKE_CURRENT_SOURCE_DIR}"
    ${SOFTPC_FIRMWARE_ROMS})
# windres does not discover RCDATA inputs itself.
add_library(softpc-firmware OBJECT ${SOFTPC_FIRMWARE_RESOURCE})
set_source_files_properties("${SOFTPC_FIRMWARE_RESOURCE}" PROPERTIES
    OBJECT_DEPENDS "${SOFTPC_FIRMWARE_ROMS}")

add_library(softpc-machine STATIC)
target_include_directories(softpc-machine PUBLIC src PRIVATE src/app-softpc src/app-softpc/compat)
target_compile_definitions(softpc-machine PRIVATE _CRT_SECURE_NO_WARNINGS)

# This is a source-synchronised local component, not a cross-repository
# dependency. Project bindings retain all machine and lifecycle decisions;
# the imported library owns generic host, storage, and KVM mechanics.
add_subdirectory(src/lib)
enable_testing()

add_subdirectory(src/emulator)
add_subdirectory(src/x86-debug)
add_subdirectory(src/x86-ibmpc)
add_subdirectory(test/lib)
add_subdirectory(test/emulator)
add_subdirectory(test/x86-debug)
add_subdirectory(test/x86-ibmpc)
target_link_libraries(softpc-machine PRIVATE storage base audio-pcm audio-midi)

# CCPU calls the driver's debug observers, so include the VM objects directly
# instead of depending on cyclic static-archive extraction order.
add_library(softpc-vm OBJECT
    src/app-softpc/machine/machine.c
    src/app-softpc/machine/driver.c
    src/app-softpc/machine/input.c
    src/app-softpc/machine/debug.c
    src/app-softpc/machine/debug_memory.c
    src/app-softpc/machine/snapshot.c
    src/app-softpc/machine/snapshot_image.c)
target_include_directories(softpc-vm PUBLIC src PRIVATE src/app-softpc)
target_compile_definitions(softpc-vm PRIVATE _CRT_SECURE_NO_WARNINGS
    SOFTPC_STANDALONE=1)
target_link_libraries(softpc-vm PUBLIC softpc-machine emulator-machine storage kvm-base)
if(WIN32)
    target_link_libraries(softpc-vm PRIVATE user32 gdi32)
endif()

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
    src/app-softpc/softpc.new/base/ccpu386/ccpusas4.c
    src/app-softpc/softpc.new/base/ccpu386/c_main.c)
set(SOFTPC_CCPU_DIRECT_PORT_TAIL
    src/app-softpc/softpc.new/base/ccpu386/fpu.c
    src/app-softpc/softpc.new/base/ccpu386/zfrsrvd.c
    src/app-softpc/softpc.new/base/ccpu386/c_page.c
    src/app-softpc/softpc.new/base/ccpu386/c_reg.c
    src/app-softpc/softpc.new/base/ccpu386/c_xcptn.c
    src/app-softpc/softpc.new/base/ccpu386/popf.c)
list(REMOVE_ITEM SOFTPC_CCPU_SOURCES
    ${SOFTPC_CCPU_DIRECT_PORT_HEAD}
    ${SOFTPC_CCPU_DIRECT_PORT_TAIL})
include(tools/CvidSources.cmake)

# Inline the private debug binding checks into the two CPU callers.
set_source_files_properties(src/app-softpc/machine/debug.c
    src/app-softpc/softpc.new/base/ccpu386/c_main.c
    src/app-softpc/softpc.new/base/ccpu386/c_page.c PROPERTIES COMPILE_OPTIONS "-flto")
# The XP FPU reads floating-point storage through integer and bit-field views.
set_source_files_properties(src/app-softpc/softpc.new/base/ccpu386/fpu.c PROPERTIES
    COMPILE_OPTIONS "-fno-strict-aliasing")
set_source_files_properties(src/app-softpc/softpc.new/base/bios/reset.c PROPERTIES
    COMPILE_OPTIONS "-iquote${CMAKE_CURRENT_SOURCE_DIR}/src/app-softpc/compat/bios")
add_library(softpc-ccpu-core OBJECT
    ${SOFTPC_CCPU_SOURCES}
    ${SOFTPC_CCPU_DIRECT_PORT_HEAD}
    src/app-softpc/softpc.new/base/ccpu386/ntstubs.c
    ${SOFTPC_CCPU_DIRECT_PORT_TAIL}
    src/app-softpc/compat/ccpu/facade.c
    ${SOFTPC_CVIDC_RULE_SOURCES}
    src/app-softpc/softpc.new/base/cvidc/ev_glue.c
    src/app-softpc/softpc.new/base/cvidc/evidfunc.c
    src/app-softpc/softpc.new/base/cvidc/j_c_lang.c
    src/app-softpc/softpc.new/base/cvidc/vglfunc.c
    src/app-softpc/softpc.new/base/cvidc/sascdef.c)
add_library(softpc-machine-compat OBJECT
    src/app-softpc/compat/snapshot_stream.c
    src/app-softpc/compat/media_snapshot.c
    src/app-softpc/compat/ccpu/lifecycle.c
    src/app-softpc/compat/ccpu/archive.c
    src/app-softpc/compat/devices/archive.c)

# Controllers, firmware and the standalone host boundary evolve independently
# of the CCPU/C-VIDC executor.  Keep them in a separate object target so a
# recovered original device does not force recompilation of the full executor.
set_source_files_properties(src/app-softpc/softpc.new/base/system/illegalp.c PROPERTIES
    COMPILE_OPTIONS "-iquote${CMAKE_CURRENT_SOURCE_DIR}/src/app-softpc/compat/system")
set_source_files_properties(src/app-softpc/softpc.new/base/support/time_day.c PROPERTIES
    COMPILE_OPTIONS "-iquote${CMAKE_CURRENT_SOURCE_DIR}/src/app-softpc/softpc.new/base/inc")
set_source_files_properties(src/app-softpc/softpc.new/host/src/nt_sound.c
    test/app-softpc/softpc.new/host/src/sound_state_smoke.c PROPERTIES
    COMPILE_DEFINITIONS WIN32_LEAN_AND_MEAN)
add_library(softpc-machine-devices OBJECT
    src/app-softpc/softpc.new/base/support/ios.c
    src/app-softpc/softpc.new/base/system/ica.c
    src/app-softpc/softpc.new/base/system/quick_ev.c
    src/app-softpc/softpc.new/base/system/at_dma.c
    src/app-softpc/softpc.new/base/system/cmos.c
    src/app-softpc/softpc.new/base/system/dummy_nt.c
    src/app-softpc/softpc.new/base/system/idetect.c
    src/app-softpc/softpc.new/base/system/illegalp.c
    src/app-softpc/softpc.new/base/system/rom.c
    src/app-softpc/softpc.new/base/system/timer.c
    src/app-softpc/softpc.new/base/system/timestrb.c
    src/app-softpc/softpc.new/base/system/unexp_nt.c
    src/app-softpc/softpc.new/base/support/time_day.c
    src/app-softpc/softpc.new/base/bios/cmos_bis.c
    src/app-softpc/softpc.new/base/bios/build_id.c
    src/app-softpc/softpc.new/base/bios/reset.c
    src/app-softpc/softpc.new/base/bios/bootstra.c
    src/app-softpc/softpc.new/base/bios/slave_bs.c
    src/app-softpc/softpc.new/base/bios/tape_io.c
    src/app-softpc/softpc.new/base/bios/equipmnt.c
    src/app-softpc/softpc.new/base/bios/mem_size.c
    src/app-softpc/softpc.new/base/bios/rom_basc.c
    src/app-softpc/softpc.new/base/comms/printer.c
    src/app-softpc/softpc.new/base/comms/printer_.c
    src/app-softpc/softpc.new/base/comms/com.c
    src/app-softpc/softpc.new/base/comms/rs232_io.c
    src/app-softpc/softpc.new/base/keymouse/ppi.c
    src/app-softpc/softpc.new/base/keymouse/keyba.c
    src/app-softpc/softpc.new/base/keymouse/keybd_io.c
    src/app-softpc/softpc.new/base/keymouse/mouse.c
    src/app-softpc/softpc.new/base/disks/fla.c
    src/app-softpc/softpc.new/base/disks/gfi.c
    src/app-softpc/softpc.new/base/disks/gfi_mpty.c
    src/app-softpc/softpc.new/base/disks/floppy.c
    src/app-softpc/softpc.new/base/disks/floppy_i.c
    src/app-softpc/softpc.new/base/disks/fdisk.c
    src/app-softpc/softpc.new/base/disks/diskbios.c
    src/app-softpc/softpc.new/base/video/ega_mode.c
    src/app-softpc/softpc.new/base/video/ega_prts.c
    src/app-softpc/softpc.new/base/video/ega_vide.c
    src/app-softpc/softpc.new/base/video/gfx_updt.c
    src/app-softpc/softpc.new/base/video/video.c
    src/app-softpc/softpc.new/base/video/gvi.c
    src/app-softpc/softpc.new/base/video/video_io.c
    src/app-softpc/softpc.new/base/video/v7_ports.c
    src/app-softpc/softpc.new/base/video/v7_video.c
    src/app-softpc/softpc.new/base/video/vga_mode.c
    src/app-softpc/softpc.new/base/video/vga_prts.c
    src/app-softpc/softpc.new/base/video/vga_vide.c
    src/app-softpc/softpc.new/base/video/ega_read.c
    src/app-softpc/softpc.new/base/video/ega_writ.c
    src/app-softpc/softpc.new/base/video/ega_dmmy.c
    src/app-softpc/softpc.new/base/video/egawrtm0.c
    src/app-softpc/softpc.new/base/video/egwrtm12.c
    src/app-softpc/softpc.new/base/video/cga.c
    src/app-softpc/softpc.new/host/src/nt_ega.c
    src/app-softpc/softpc.new/host/src/nt_graph.c
    src/app-softpc/softpc.new/host/src/nt_keycd.c
    src/app-softpc/softpc.new/host/src/nt_sound.c
    src/app-softpc/softpc.new/host/src/nt_sb.c
    src/app-softpc/softpc.new/host/src/nt_sbdsp.c
    src/app-softpc/softpc.new/host/src/nt_sbfm.c
    src/app-softpc/softpc.new/host/src/nt_sbmid.c
    src/app-softpc/softpc.new/host/src/nt_sbmxr.c
    src/app-softpc/softpc.new/host/src/nt_munge.c
    src/app-softpc/softpc.new/host/src/nt_cga.c
    src/app-softpc/softpc.new/host/src/nt_vga.c
    src/app-softpc/compat/graphics_console_compat.c
    src/app-softpc/compat/dib_surface.c
    src/app-softpc/compat/video.c
    src/app-softpc/compat/v7_pointer.c
    src/app-softpc/compat/device_bop.c
    src/app-softpc/compat/memory.c
    src/app-softpc/compat/gfi_image.c
    src/app-softpc/compat/hdd_media.c
    src/app-softpc/compat/serial.c
    src/app-softpc/compat/parallel.c
    src/app-softpc/compat/keyboard.c
    src/app-softpc/compat/audio.c
    src/app-softpc/compat/eoi.c
    src/app-softpc/compat/sb_pcm.c
    src/app-softpc/compat/sb_midi.c
    src/app-softpc/compat/platform.c)
target_compile_definitions(softpc-ccpu-core PRIVATE
    CPU_40_STYLE CCPU C_VID CPU_486 SPC386 V7VGA WDCTRL_BOP PROD SOFTPC_STANDALONE=1)
target_compile_definitions(softpc-machine-devices PRIVATE
    CPU_40_STYLE CCPU C_VID CPU_486 SPC386 V7VGA WDCTRL_BOP PROD EOI_HOOKS SOFTPC_STANDALONE=1)
target_compile_definitions(softpc-machine-compat PRIVATE
    CPU_40_STYLE CCPU C_VID CPU_486 SPC386 V7VGA WDCTRL_BOP PROD SOFTPC_STANDALONE=1)
# SPC386 owns common 32-bit I/O; SPC486 adds the original 486 CPU semantics.
foreach(target IN ITEMS softpc-ccpu-core softpc-machine-devices softpc-machine-compat)
    target_compile_definitions(${target} PRIVATE SPC486)
endforeach()
target_include_directories(softpc-ccpu-core PRIVATE
    src/app-softpc/compat/ccpu
    src/app-softpc/compat
    src/app-softpc/softpc.new/host/inc
    src/app-softpc/softpc.new/base/inc
    src/app-softpc/softpc.new/base/ccpu386
    src/app-softpc/softpc.new/base/cvidc)
target_include_directories(softpc-machine-devices PRIVATE
    src
    src/app-softpc
    src/app-softpc/compat
    src/app-softpc/compat/ccpu
    src/app-softpc/softpc.new/host/inc
    src/app-softpc/softpc.new/base/inc
    src/app-softpc/softpc.new/base/ccpu386
    src/app-softpc/softpc.new/base/cvidc)
target_include_directories(softpc-machine-compat PRIVATE
    src
    src/app-softpc/compat/ccpu
    src/app-softpc/compat
    src/app-softpc/softpc.new/host/inc
    src/app-softpc/softpc.new/base/inc
    src/app-softpc/softpc.new/base/ccpu386
    src/app-softpc/softpc.new/base/cvidc)

# Original SAS/CCPU macros are confined to the debugger memory translation unit.
set_source_files_properties(src/app-softpc/machine/debug_memory.c PROPERTIES
    INCLUDE_DIRECTORIES "$<TARGET_PROPERTY:softpc-machine-compat,INCLUDE_DIRECTORIES>"
    COMPILE_DEFINITIONS "$<TARGET_PROPERTY:softpc-machine-compat,COMPILE_DEFINITIONS>")

target_include_directories(softpc-machine PRIVATE
    src/app-softpc/compat/ccpu
    src/app-softpc/compat
    src/app-softpc/softpc.new/host/inc
    src/app-softpc/softpc.new/base/inc
    src/app-softpc/softpc.new/base/ccpu386
    src/app-softpc/softpc.new/base/cvidc)
target_compile_definitions(softpc-machine PUBLIC SOFTPC_STANDALONE=1)

set(product_stamp "${CMAKE_CURRENT_BINARY_DIR}/build.stamp")
add_custom_target(softpc-build-stamp
    COMMAND "${CMAKE_COMMAND}" -E touch "${product_stamp}"
    BYPRODUCTS "${product_stamp}" VERBATIM)
add_library(softpc-entry OBJECT src/app-softpc/product/main.c)
set_target_properties(softpc-entry PROPERTIES C_COMPILER_LAUNCHER "")
set_source_files_properties(src/app-softpc/product/main.c PROPERTIES OBJECT_DEPENDS "${product_stamp}")
add_dependencies(softpc-entry softpc-build-stamp)
target_link_libraries(softpc-entry PRIVATE softpc-vm x86-ibmpc-product types storage)

add_executable(softpcvm
    $<TARGET_OBJECTS:softpc-entry>
    src/app-softpc/product/config.c
    src/app-softpc/product/composed_machine.c
    src/app-softpc/product/extensions.c
    $<TARGET_OBJECTS:softpc-firmware>)
target_link_libraries(softpcvm PRIVATE softpc-vm)
target_link_libraries(softpcvm PRIVATE x86-ibmpc-product types storage)

# Build and test a candidate before the publication tool touches the distribution.
set(SOFTPC_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/package")
set(SOFTPC_LAUNCHER_NAME softpc32)
file(MAKE_DIRECTORY "${SOFTPC_OUTPUT_DIRECTORY}")
set_target_properties(softpcvm PROPERTIES
    OUTPUT_NAME "${SOFTPC_LAUNCHER_NAME}"
    RUNTIME_OUTPUT_DIRECTORY "${SOFTPC_OUTPUT_DIRECTORY}")

file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/product-$<CONFIG>.txt" CONTENT
"$<TARGET_FILE:softpcvm>
$<TARGET_OBJECTS:softpc-entry>
${product_stamp}
")
add_custom_command(TARGET softpcvm POST_BUILD
    COMMAND "${CMAKE_COMMAND}"
        "-DOBJECT=$<TARGET_OBJECTS:softpc-entry>"
        "-DSTAMP=${product_stamp}"
        "-DEXE=$<TARGET_FILE:softpcvm>"
        -P "${CMAKE_SOURCE_DIR}/tools/checks/build_timestamp.cmake"
    COMMAND "${CMAKE_COMMAND}" -E sha256sum "$<TARGET_FILE:softpcvm>"
    VERBATIM)

enable_testing()
add_executable(softpc-machine-smoke test/app-softpc/machine/machine_smoke.c)
add_executable(softpc-config-smoke test/app-softpc/product/config_smoke.c
    test/app-softpc/fixture_vm.c
    src/app-softpc/product/config.c src/app-softpc/product/composed_machine.c)
add_executable(softpc-extensions-smoke test/app-softpc/product/extensions_smoke.c)
target_include_directories(softpc-extensions-smoke PRIVATE src)
target_link_libraries(softpc-extensions-smoke PRIVATE emulator-product)
add_test(NAME "app-softpc/product/extensions_smoke" COMMAND softpc-extensions-smoke)
set_tests_properties("app-softpc/product/extensions_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
target_include_directories(softpc-config-smoke PRIVATE src)
target_link_libraries(softpc-config-smoke PRIVATE types base)
add_test(NAME "app-softpc/product/config_smoke" COMMAND softpc-config-smoke)
set_tests_properties("app-softpc/product/config_smoke" PROPERTIES LABELS "unit")
target_link_libraries(softpc-machine-smoke PRIVATE softpc-vm)
add_test(NAME "app-softpc/machine/machine_smoke" COMMAND softpc-machine-smoke)
add_executable(softpc-dual-media-smoke test/app-softpc/machine/dual_media_smoke.c)
target_link_libraries(softpc-dual-media-smoke PRIVATE softpc-vm)
target_include_directories(softpc-dual-media-smoke PRIVATE
    src/app-softpc/softpc.new/host/inc
    src/app-softpc/softpc.new/base/inc)
add_test(NAME "app-softpc/machine/dual_media_smoke" COMMAND softpc-dual-media-smoke)
add_executable(softpc-partition-image-smoke test/app-softpc/machine/partition_image_smoke.c)
target_link_libraries(softpc-partition-image-smoke PRIVATE softpc-vm)
add_test(NAME "app-softpc/machine/partition_image_smoke" COMMAND softpc-partition-image-smoke)
add_executable(softpc-irq-smoke test/app-softpc/machine/irq_smoke.c)
add_executable(softpc-pit-smoke test/app-softpc/machine/pit_smoke.c)
target_link_libraries(softpc-pit-smoke PRIVATE softpc-vm)
target_include_directories(softpc-pit-smoke PRIVATE
    src/app-softpc/softpc.new/host/inc
    src/app-softpc/softpc.new/base/inc)
add_test(NAME "app-softpc/machine/pit_smoke" COMMAND softpc-pit-smoke)
target_link_libraries(softpc-irq-smoke PRIVATE softpc-vm)
target_include_directories(softpc-irq-smoke PRIVATE
    src/app-softpc/softpc.new/host/inc
    src/app-softpc/softpc.new/base/inc)
add_test(NAME "app-softpc/machine/irq_smoke" COMMAND softpc-irq-smoke)
add_executable(softpc-fdc-smoke test/app-softpc/machine/fdc_smoke.c)
target_link_libraries(softpc-fdc-smoke PRIVATE softpc-vm)
target_include_directories(softpc-fdc-smoke PRIVATE
    src/app-softpc/softpc.new/host/inc
    src/app-softpc/softpc.new/base/inc)
add_test(NAME "app-softpc/machine/fdc_smoke" COMMAND softpc-fdc-smoke)
add_executable(softpc-printer-smoke test/app-softpc/machine/printer_smoke.c)
target_link_libraries(softpc-printer-smoke PRIVATE softpc-vm)
target_include_directories(softpc-printer-smoke PRIVATE
    src/app-softpc/softpc.new/host/inc
    src/app-softpc/softpc.new/base/inc)
add_test(NAME "app-softpc/machine/printer_smoke" COMMAND softpc-printer-smoke)
add_executable(softpc-parallel-failure-smoke
    test/app-softpc/compat/parallel_failure_smoke.c)
target_link_libraries(softpc-parallel-failure-smoke PRIVATE storage)
target_include_directories(softpc-parallel-failure-smoke PRIVATE src src/app-softpc
    $<TARGET_PROPERTY:softpc-machine-compat,INCLUDE_DIRECTORIES>)
target_compile_definitions(softpc-parallel-failure-smoke PRIVATE
    $<TARGET_PROPERTY:softpc-machine-compat,COMPILE_DEFINITIONS>)
set_target_properties(softpc-parallel-failure-smoke PROPERTIES
    C_STANDARD 90 C_EXTENSIONS ON)
add_test(NAME "app-softpc/compat/parallel_failure_smoke" COMMAND softpc-parallel-failure-smoke)
set_tests_properties("app-softpc/compat/parallel_failure_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
add_executable(softpc-sound-smoke test/app-softpc/machine/sound_smoke.c test/lib/audio/pcm/probe.c)
target_link_libraries(softpc-sound-smoke PRIVATE softpc-vm)
target_include_directories(softpc-sound-smoke PRIVATE
    src/app-softpc/softpc.new/host/inc
    src/app-softpc/softpc.new/base/inc)
add_test(NAME "app-softpc/machine/sound_smoke" COMMAND softpc-sound-smoke)
add_executable(softpc-audio-lifecycle-smoke test/integration/app-softpc/audio_lifecycle_smoke.c)
target_link_libraries(softpc-audio-lifecycle-smoke PRIVATE softpc-vm)
target_include_directories(softpc-audio-lifecycle-smoke PRIVATE src src/app-softpc)
add_test(NAME "integration/app-softpc/audio_lifecycle_smoke" COMMAND softpc-audio-lifecycle-smoke)
set_tests_properties("integration/app-softpc/audio_lifecycle_smoke" PROPERTIES
    LABELS "integration;native_audio")
add_executable(softpc-serial-smoke test/app-softpc/machine/serial_smoke.c)
target_link_libraries(softpc-serial-smoke PRIVATE softpc-vm)
target_include_directories(softpc-serial-smoke PRIVATE
    src/app-softpc/softpc.new/host/inc
    src/app-softpc/softpc.new/base/inc)
add_test(NAME "app-softpc/machine/serial_smoke" COMMAND softpc-serial-smoke)
add_executable(softpc-mouse-smoke test/app-softpc/machine/mouse_smoke.c)
target_link_libraries(softpc-mouse-smoke PRIVATE softpc-vm)
target_include_directories(softpc-mouse-smoke PRIVATE
    src/app-softpc/softpc.new/host/inc
    src/app-softpc/softpc.new/base/inc)
add_test(NAME "app-softpc/machine/mouse_smoke" COMMAND softpc-mouse-smoke)
add_executable(softpc-keycode-smoke test/app-softpc/softpc.new/host/src/keycode_smoke.c)
target_link_libraries(softpc-keycode-smoke PRIVATE softpc-vm)
target_include_directories(softpc-keycode-smoke PRIVATE src/app-softpc
    src/app-softpc/softpc.new/host/inc
    src/app-softpc/softpc.new/base/inc)
add_test(NAME "app-softpc/softpc.new/host/src/keycode_smoke" COMMAND softpc-keycode-smoke)
add_executable(softpc-mirror-types-smoke test/app-softpc/compat/mirror_types_smoke.c)
target_include_directories(softpc-mirror-types-smoke PRIVATE src src/app-softpc/compat
    src/app-softpc/softpc.new/host/inc src/app-softpc/softpc.new/base/inc)
add_test(NAME "app-softpc/compat/mirror_types_smoke" COMMAND softpc-mirror-types-smoke)
add_executable(softpc-vga-frame-smoke
    test/app-softpc/machine/vga_frame_smoke.c)
target_link_libraries(softpc-vga-frame-smoke PRIVATE softpc-vm)
add_test(NAME "app-softpc/machine/vga_frame_smoke" COMMAND softpc-vga-frame-smoke)
add_executable(softpc-chain2-rule-smoke test/app-softpc/softpc.new/base/cvidc/chain2_rule_smoke.c)
target_link_libraries(softpc-chain2-rule-smoke PRIVATE softpc-vm)
add_test(NAME "app-softpc/softpc.new/base/cvidc/chain2_rule_smoke" COMMAND softpc-chain2-rule-smoke)
add_executable(softpc-text-console-compat-smoke
    test/app-softpc/machine/text_console_compat_smoke.c
    test/app-softpc/compat/text_console_compat_smoke.c)
target_link_libraries(softpc-text-console-compat-smoke PRIVATE softpc-vm)
target_include_directories(softpc-text-console-compat-smoke PRIVATE src src/app-softpc)
add_test(NAME "app-softpc/machine/text_console_compat_smoke"
    COMMAND softpc-text-console-compat-smoke)
add_executable(softpc-bop-smoke test/app-softpc/machine/bop_smoke.c)
target_link_libraries(softpc-bop-smoke PRIVATE softpc-vm)
target_include_directories(softpc-bop-smoke PRIVATE
    src/app-softpc/softpc.new/host/inc
    src/app-softpc/softpc.new/base/inc)
add_test(NAME "app-softpc/machine/bop_smoke" COMMAND softpc-bop-smoke)
add_executable(softpc-bios-access-smoke test/app-softpc/softpc.new/base/ccpu386/bios_access_smoke.c)
target_link_libraries(softpc-bios-access-smoke PRIVATE softpc-vm)
target_include_directories(softpc-bios-access-smoke PRIVATE
    src/app-softpc/softpc.new/host/inc src/app-softpc/softpc.new/base/inc)
add_test(NAME "app-softpc/softpc.new/base/ccpu386/bios_access_smoke" COMMAND softpc-bios-access-smoke)
foreach(probe IN ITEMS cpu-profile x87-span x87-page bit-index tss-debug)
    string(REPLACE "-" "_" test_name "${probe}")
    set(target softpc-${probe}-smoke)
    add_executable(${target} test/app-softpc/machine/${test_name}_smoke.c)
    target_link_libraries(${target} PRIVATE softpc-vm)
    target_include_directories(${target} PRIVATE
        src/app-softpc/softpc.new/host/inc src/app-softpc/softpc.new/base/inc)
    add_test(NAME "app-softpc/machine/${test_name}_spc486" COMMAND ${target})
endforeach()
set_tests_properties("app-softpc/machine/cpu_profile_spc486" "app-softpc/machine/x87_span_spc486"
    "app-softpc/machine/x87_page_spc486" "app-softpc/machine/bit_index_spc486" PROPERTIES TIMEOUT 120)
target_compile_definitions(softpc-cpu-profile-smoke PRIVATE SPC486)

# Share profile-independent objects. The forced header rejects SPC486 use
# in any shared source or transitive include, including generated C-VID.
add_library(softpc-machine-spc386 STATIC)
foreach(machine IN ITEMS softpc-machine softpc-machine-spc386)
    set_property(TARGET ${machine} PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE)
    target_link_options(${machine} INTERFACE -flto-partition=one)
endforeach()
foreach(owner IN ITEMS softpc-ccpu-core softpc-machine-devices softpc-machine-compat)
    target_compile_options(${owner} PRIVATE -include "${CMAKE_CURRENT_SOURCE_DIR}/tools/checks/shared_profile.h")
    target_sources(softpc-machine PRIVATE $<TARGET_OBJECTS:${owner}>)
    target_sources(softpc-machine-spc386 PRIVATE $<TARGET_OBJECTS:${owner}>)
endforeach()
foreach(owner IN ITEMS softpc-ccpu-core softpc-machine-devices)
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
    target_sources(softpc-machine PRIVATE $<TARGET_OBJECTS:${owner}-spc486>)
    target_sources(softpc-machine-spc386 PRIVATE $<TARGET_OBJECTS:${owner}-spc386>)
endforeach()
set_target_properties(softpc-ccpu-core softpc-machine-devices softpc-machine-compat
    softpc-ccpu-core-spc386 softpc-ccpu-core-spc486
    softpc-machine-devices-spc386 softpc-machine-devices-spc486
    PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
add_dependencies(softpc-ccpu-core cvid-sources)
target_link_libraries(softpc-machine-spc386 PRIVATE storage base audio-pcm audio-midi)
get_target_property(cpu_test_links softpc-vm LINK_LIBRARIES)
list(REMOVE_ITEM cpu_test_links softpc-machine)
foreach(probe IN ITEMS cpu-profile bios-access machine x87-span x87-page bit-index tss-debug irq pit vga-frame)
    string(REPLACE "-" "_" test_name "${probe}")
    get_target_property(sources softpc-${probe}-smoke SOURCES)
    add_executable(softpc-${probe}-spc386-smoke ${sources} $<TARGET_OBJECTS:softpc-vm>)
    target_include_directories(softpc-${probe}-spc386-smoke PRIVATE src src/app-softpc
        src/app-softpc/softpc.new/host/inc src/app-softpc/softpc.new/base/inc)
    target_compile_definitions(softpc-${probe}-spc386-smoke PRIVATE SOFTPC_STANDALONE=1)
    target_link_libraries(softpc-${probe}-spc386-smoke PRIVATE softpc-machine-spc386 ${cpu_test_links})
    get_filename_component(test_owner "${sources}" DIRECTORY)
    string(REGEX REPLACE "^test/" "" test_owner "${test_owner}")
    add_test(NAME "${test_owner}/${test_name}_spc386" COMMAND softpc-${probe}-spc386-smoke)
    set_tests_properties("${test_owner}/${test_name}_spc386" PROPERTIES
        TIMEOUT 120)
endforeach()
foreach(target IN ITEMS softpc-tss-debug-smoke softpc-tss-debug-spc386-smoke)
    target_link_options(${target} PRIVATE -Wl,--wrap=Int1_t -Wl,--wrap=Int1_f)
endforeach()
foreach(target IN ITEMS softpc-bios-access-smoke softpc-bios-access-spc386-smoke)
    target_link_options(${target} PRIVATE -Wl,--wrap=xtrn2phy -Wl,--wrap=host_simulate)
endforeach()
foreach(target IN ITEMS softpc-vga-frame-smoke softpc-vga-frame-spc386-smoke softpc-chain2-rule-smoke)
    target_compile_options(${target} PRIVATE
        -Werror=pointer-to-int-cast -Werror=int-to-pointer-cast)
    target_include_directories(${target} BEFORE PRIVATE
        src/app-softpc/compat
        src/app-softpc/softpc.new/host/inc
        src/app-softpc/softpc.new/base/inc
        src/app-softpc/softpc.new/base/cvidc)
    target_compile_definitions(${target} PRIVATE
        CPU_40_STYLE CCPU C_VID CPU_486 V7VGA PROD SOFTPC_STANDALONE=1)
endforeach()
foreach(target IN ITEMS softpc-vga-frame-smoke softpc-vga-frame-spc386-smoke)
    target_sources(${target} PRIVATE test/app-softpc/softpc.new/video_probe.c)
    target_link_options(${target} PRIVATE -Wl,--wrap=host_simulate)
endforeach()
foreach(target IN ITEMS softpc-cpu-profile-smoke softpc-cpu-profile-spc386-smoke)
    target_link_options(${target} PRIVATE -Wl,--wrap=PF -Wl,--wrap=ica_intack -Wl,--wrap=do_intrupt -Wl,--wrap=OUT8)
endforeach()
foreach(target IN ITEMS softpc-bios-access-smoke softpc-bios-access-spc386-smoke softpc-chain2-rule-smoke)
    target_sources(${target} PRIVATE $<TARGET_OBJECTS:softpc-test-mirror-driver>)
endforeach()
add_executable(softpc-device-contract-smoke
    test/app-softpc/machine/device_contract_smoke.c)
target_link_libraries(softpc-device-contract-smoke PRIVATE softpc-vm)
target_include_directories(softpc-device-contract-smoke PRIVATE
    src/app-softpc/softpc.new/host/inc
    src/app-softpc/softpc.new/base/inc)
add_test(NAME "app-softpc/machine/device_contract_dma"
    COMMAND softpc-device-contract-smoke dma)
add_test(NAME "app-softpc/machine/device_contract_memory"
    COMMAND softpc-device-contract-smoke memory)
add_test(NAME "app-softpc/machine/device_contract_disk"
    COMMAND softpc-device-contract-smoke disk)
add_test(NAME "app-softpc/machine/device_contract_rom"
    COMMAND softpc-device-contract-smoke rom)
add_test(NAME "app-softpc/machine/device_contract_descriptor"
    COMMAND softpc-device-contract-smoke descriptor)
add_test(NAME "app-softpc/machine/device_contract_cmos"
    COMMAND softpc-device-contract-smoke cmos)
add_test(NAME "app-softpc/machine/device_contract_eoi"
    COMMAND softpc-device-contract-smoke eoi)
add_test(NAME "app-softpc/machine/device_contract_irq"
    COMMAND softpc-device-contract-smoke irq)
add_test(NAME "app-softpc/machine/device_contract_sb_dma"
    COMMAND softpc-device-contract-smoke sb-dma)
add_test(NAME "app-softpc/machine/device_contract_sb_commands"
    COMMAND softpc-device-contract-smoke sb-commands)
add_test(NAME "app-softpc/machine/device_contract_sb_archive"
    COMMAND softpc-device-contract-smoke sb-archive)
add_executable(softpc-quick-time-smoke test/app-softpc/compat/quick_time_smoke.c)
target_link_libraries(softpc-quick-time-smoke PRIVATE softpc-vm)
target_include_directories(softpc-quick-time-smoke PRIVATE
    src/app-softpc/softpc.new/host/inc
    src/app-softpc/softpc.new/base/inc)
add_test(NAME "app-softpc/compat/quick_time_smoke" COMMAND softpc-quick-time-smoke)
add_executable(softpc-lifecycle-smoke test/app-softpc/machine/lifecycle_smoke.c)
target_link_libraries(softpc-lifecycle-smoke PRIVATE softpc-vm)
add_test(NAME "app-softpc/machine/lifecycle_smoke" COMMAND softpc-lifecycle-smoke)
add_executable(softpc-checkpoint-smoke test/app-softpc/machine/checkpoint_smoke.c)
target_link_libraries(softpc-checkpoint-smoke PRIVATE softpc-vm)
target_include_directories(softpc-checkpoint-smoke PRIVATE
    src/app-softpc/softpc.new/host/inc
    src/app-softpc/softpc.new/base/ccpu386
    src/app-softpc/softpc.new/base/inc)
add_test(NAME "app-softpc/machine/checkpoint_smoke" COMMAND softpc-checkpoint-smoke)
set_tests_properties("app-softpc/machine/checkpoint_smoke" PROPERTIES TIMEOUT 15)
add_executable(softpc-snapshot-transaction-smoke
    $<TARGET_OBJECTS:softpc-test-machine>
    test/integration/app-softpc/snapshot_transaction_smoke.c)
add_executable(softpc-media-snapshot-smoke test/app-softpc/compat/media_snapshot_smoke.c
    src/app-softpc/compat/snapshot_stream.c)
target_include_directories(softpc-media-snapshot-smoke PRIVATE src src/app-softpc)
target_link_libraries(softpc-media-snapshot-smoke PRIVATE storage)
add_test(NAME "app-softpc/compat/media_snapshot_smoke" COMMAND softpc-media-snapshot-smoke)
set_tests_properties("app-softpc/compat/media_snapshot_smoke" PROPERTIES TIMEOUT 20 LABELS "unit")
target_link_libraries(softpc-snapshot-transaction-smoke PRIVATE softpc-vm
    emulator-machine)
add_test(NAME "integration/app-softpc/snapshot_transaction_smoke"
    COMMAND softpc-snapshot-transaction-smoke)
set_tests_properties("integration/app-softpc/snapshot_transaction_smoke" PROPERTIES TIMEOUT 20 LABELS "integration")
set(SOFTPC_SNAPSHOT_CROSS_PROCESS_WORK_DIRECTORY
    "${CMAKE_CURRENT_BINARY_DIR}/test-work/integration/app-softpc/snapshot_cross_process")
add_test(NAME "integration/app-softpc/snapshot_cross_process"
    COMMAND "${CMAKE_COMMAND}"
        "-DSNAPSHOT_EXECUTABLE=$<TARGET_FILE:softpc-snapshot-transaction-smoke>"
        "-DSNAPSHOT_WORKING_DIRECTORY=${SOFTPC_SNAPSHOT_CROSS_PROCESS_WORK_DIRECTORY}"
        -P "${CMAKE_SOURCE_DIR}/test/integration/app-softpc/snapshot_cross_process.cmake")
set_tests_properties("integration/app-softpc/snapshot_cross_process" PROPERTIES TIMEOUT 30 LABELS "integration")
add_test(NAME "integration/app-softpc/sb_archive_cross_process"
    COMMAND "${CMAKE_COMMAND}"
        "-DSB_EXECUTABLE=$<TARGET_FILE:softpc-device-contract-smoke>"
        -P "${CMAKE_SOURCE_DIR}/test/integration/app-softpc/sb_archive_cross_process.cmake")
set_tests_properties("integration/app-softpc/sb_archive_cross_process" PROPERTIES TIMEOUT 30 LABELS "integration")
add_executable(softpc-snapshot-boundary-smoke test/app-softpc/machine/snapshot_boundary_smoke.c)
target_include_directories(softpc-snapshot-boundary-smoke PRIVATE src src/app-softpc)
add_test(NAME "app-softpc/machine/snapshot_boundary_smoke" COMMAND softpc-snapshot-boundary-smoke)
set_tests_properties("app-softpc/machine/snapshot_boundary_smoke" PROPERTIES TIMEOUT 15)
add_executable(softpc-runtime-smoke
    test/integration/app-softpc/runtime_smoke.c
    $<TARGET_OBJECTS:softpc-test-machine>)
target_link_libraries(softpc-runtime-smoke PRIVATE softpc-vm emulator-machine types console console-broker storage kvm-base kvm-window kvm-console x86-ibmpc-product-keyboard)
target_include_directories(softpc-runtime-smoke PRIVATE src/app-softpc/product)
add_test(NAME "integration/app-softpc/runtime_smoke" COMMAND softpc-runtime-smoke)
add_executable(softpc-runtime-restart-boot-smoke
    test/integration/app-softpc/runtime_restart_boot_smoke.c
    $<TARGET_OBJECTS:softpc-test-machine>)
target_link_libraries(softpc-runtime-restart-boot-smoke PRIVATE
    softpc-vm emulator-machine types console console-broker storage kvm-base kvm-window kvm-console x86-ibmpc-product-keyboard)
target_include_directories(softpc-runtime-restart-boot-smoke PRIVATE src/app-softpc/product)
target_compile_definitions(softpc-runtime-restart-boot-smoke PRIVATE
    SOFTPC_TEST_RESTART_BOOT_IMAGE="${CMAKE_CURRENT_SOURCE_DIR}/assets/media/win31_en_installed.img")
add_test(NAME "integration/app-softpc/runtime_restart_boot_smoke"
    COMMAND softpc-runtime-restart-boot-smoke)
set_tests_properties("integration/app-softpc/runtime_restart_boot_smoke" PROPERTIES
    LABELS "integration")
# This test drives a live guest through Windows UI transitions with bounded
# real-time waits. Reserve the requested parallel capacity instead of making
# those waits depend on unrelated CPU-heavy test processes.
set_tests_properties("integration/app-softpc/runtime_restart_boot_smoke" PROPERTIES PROCESSORS 8)
add_executable(softpc-runtime-input-continuation-smoke
    test/integration/app-softpc/runtime_input_continuation_smoke.c
    $<TARGET_OBJECTS:softpc-test-machine>)
target_link_libraries(softpc-runtime-input-continuation-smoke PRIVATE
    softpc-vm emulator-machine types console console-broker storage kvm-base kvm-window kvm-console x86-ibmpc-product-keyboard)
target_include_directories(softpc-runtime-input-continuation-smoke PRIVATE src/app-softpc/product)
add_test(NAME "integration/app-softpc/runtime_input_continuation_smoke"
    COMMAND softpc-runtime-input-continuation-smoke)
add_executable(softpc-command-provider-smoke test/integration/app-softpc/command_provider_smoke.c
    src/app-softpc/product/extensions.c src/app-softpc/product/config.c)
target_link_libraries(softpc-command-provider-smoke PRIVATE softpc-vm x86-debug-product emulator-session emulator-machine x86-ibmpc-product-command x86-ibmpc-product-keyboard)
add_test(NAME "integration/app-softpc/command_provider_smoke" COMMAND softpc-command-provider-smoke)
set_tests_properties("integration/app-softpc/command_provider_smoke" PROPERTIES LABELS "integration" TIMEOUT 45)
add_executable(softpc-x87-layout-smoke test/app-softpc/softpc.new/host/inc/x87_layout_smoke.c)
target_include_directories(softpc-x87-layout-smoke PRIVATE
    src src/app-softpc
    src/app-softpc/softpc.new/host/inc src/app-softpc/softpc.new/base/inc)
target_compile_definitions(softpc-x87-layout-smoke PRIVATE LITTLEND SOFTPC_STANDALONE)
add_test(NAME "app-softpc/softpc.new/host/inc/x87_layout_smoke" COMMAND softpc-x87-layout-smoke)
set_tests_properties("app-softpc/softpc.new/host/inc/x87_layout_smoke" PROPERTIES LABELS "unit")
add_executable(softpc-host-environment-smoke test/app-softpc/compat/ccpu/host_environment_smoke.c)
target_include_directories(softpc-host-environment-smoke PRIVATE
    src src/app-softpc/compat/ccpu
    src/app-softpc/softpc.new/host/inc src/app-softpc/softpc.new/base/inc)
target_compile_definitions(softpc-host-environment-smoke PRIVATE LITTLEND SOFTPC_STANDALONE)
add_test(NAME "app-softpc/compat/ccpu/host_environment_smoke" COMMAND softpc-host-environment-smoke)
add_executable(softpc-gdp-state-smoke test/app-softpc/softpc.new/base/cvidc/gdp_state_smoke.c)
target_include_directories(softpc-gdp-state-smoke PRIVATE src/app-softpc/softpc.new/base/cvidc
    $<TARGET_PROPERTY:softpc-machine-compat,INCLUDE_DIRECTORIES>)
target_compile_definitions(softpc-gdp-state-smoke PRIVATE
    $<TARGET_PROPERTY:softpc-machine-compat,COMPILE_DEFINITIONS>)
add_test(NAME "app-softpc/softpc.new/base/cvidc/gdp_state_smoke" COMMAND softpc-gdp-state-smoke)
add_test(NAME "checks/standalone_source_boundary"
    COMMAND "${CMAKE_COMMAND}" "-DSOFTPC_SOURCE_DIR=${CMAKE_SOURCE_DIR}"
        "-DCOMPILATION_DATABASE=${CMAKE_BINARY_DIR}/compile_commands.json"
        "-DCVID_DIR=${cvid_output}" -P "${CMAKE_SOURCE_DIR}/tools/checks/standalone_source_boundary.cmake")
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
            "${cvid_output}" "${CMAKE_GENERATOR}")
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
set_tests_properties("checks/cvid_templates" PROPERTIES LABELS "checks" TIMEOUT 180)
set_tests_properties("checks/cvid_local_storage" PROPERTIES LABELS "checks" TIMEOUT 60)
add_test(NAME "checks/lib_types_base_convergence"
    COMMAND "${CMAKE_COMMAND}" "-DSOFTPC_SOURCE_DIR=${CMAKE_SOURCE_DIR}" -P
        "${CMAKE_SOURCE_DIR}/tools/checks/lib_types_base_convergence.cmake")
add_test(NAME "checks/lib_types_base_convergence_negative"
    COMMAND "${CMAKE_COMMAND}" "-DSOFTPC_SOURCE_DIR=${CMAKE_SOURCE_DIR}" -P
        "${CMAKE_SOURCE_DIR}/tools/checks/lib_types_base_convergence_negative.cmake")
add_test(NAME "checks/kvm_naming"
    COMMAND "${CMAKE_COMMAND}" "-DKVM_NAMING_ROOT=${CMAKE_SOURCE_DIR}" -P
        "${CMAKE_SOURCE_DIR}/src/lib/verify_kvm_naming.cmake")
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
set(SOFTPC_TEST_TARGETS softpc-tss-debug-smoke softpc-tss-debug-spc386-smoke
    softpc-bit-index-smoke softpc-bit-index-spc386-smoke
    softpc-x87-page-smoke softpc-x87-page-spc386-smoke
    softpc-x87-span-smoke softpc-x87-span-spc386-smoke softpc-chain2-rule-smoke softpc-host-environment-smoke softpc-gdp-state-smoke
    softpc-bios-access-smoke softpc-cpu-profile-smoke
    softpc-cpu-profile-spc386-smoke softpc-bios-access-spc386-smoke softpc-machine-spc386-smoke
    softpc-pit-smoke
    softpc-media-snapshot-smoke
    softpc-machine-smoke
    softpc-dual-media-smoke
    softpc-partition-image-smoke
    softpc-irq-smoke softpc-irq-spc386-smoke softpc-pit-spc386-smoke
    softpc-fdc-smoke
    softpc-printer-smoke
    softpc-parallel-failure-smoke
    softpc-sound-smoke
    softpc-audio-lifecycle-smoke
    softpc-serial-smoke
    softpc-mouse-smoke
    softpc-keycode-smoke
    softpc-vga-frame-smoke softpc-vga-frame-spc386-smoke
    softpc-text-console-compat-smoke
    softpc-bop-smoke
    softpc-device-contract-smoke
    softpc-quick-time-smoke
    softpc-lifecycle-smoke
    softpc-checkpoint-smoke
    softpc-snapshot-transaction-smoke
    softpc-snapshot-boundary-smoke
    softpc-runtime-smoke
    softpc-runtime-restart-boot-smoke
    softpc-runtime-input-continuation-smoke
)
add_executable(softpc-queue-archive-smoke test/app-softpc/softpc.new/base/system/queue_archive_smoke.c)
target_include_directories(softpc-queue-archive-smoke PRIVATE src src/app-softpc
    $<TARGET_PROPERTY:softpc-machine-devices,INCLUDE_DIRECTORIES>)
target_compile_definitions(softpc-queue-archive-smoke PRIVATE
    $<TARGET_PROPERTY:softpc-machine-devices,COMPILE_DEFINITIONS>)
# The source-local fixture calls the real private capture path; discard unrelated
# device entry points instead of exporting a test-only production interface.
target_compile_options(softpc-queue-archive-smoke PRIVATE -fwhole-program)
set_target_properties(softpc-queue-archive-smoke PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
add_test(NAME "app-softpc/softpc.new/base/system/queue_archive_smoke" COMMAND softpc-queue-archive-smoke)
set_tests_properties("app-softpc/softpc.new/base/system/queue_archive_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
list(APPEND SOFTPC_TEST_TARGETS softpc-queue-archive-smoke)
add_executable(softpc-sound-state-smoke test/app-softpc/softpc.new/host/src/sound_state_smoke.c)
target_include_directories(softpc-sound-state-smoke PRIVATE src src/app-softpc
    $<TARGET_PROPERTY:softpc-machine-devices,INCLUDE_DIRECTORIES>)
target_compile_definitions(softpc-sound-state-smoke PRIVATE
    $<TARGET_PROPERTY:softpc-machine-devices,COMPILE_DEFINITIONS>)
set_target_properties(softpc-sound-state-smoke PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
add_test(NAME "app-softpc/softpc.new/host/src/sound_state_smoke" COMMAND softpc-sound-state-smoke)
set_tests_properties("app-softpc/softpc.new/host/src/sound_state_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
list(APPEND SOFTPC_TEST_TARGETS softpc-sound-state-smoke)
add_executable(softpc-audio-first-tone-smoke test/app-softpc/compat/audio_first_tone_smoke.c)
target_link_libraries(softpc-audio-first-tone-smoke PRIVATE base types)
target_include_directories(softpc-audio-first-tone-smoke PRIVATE src src/app-softpc
    $<TARGET_PROPERTY:softpc-machine-compat,INCLUDE_DIRECTORIES>)
target_compile_definitions(softpc-audio-first-tone-smoke PRIVATE
    $<TARGET_PROPERTY:softpc-machine-compat,COMPILE_DEFINITIONS>)
set_target_properties(softpc-audio-first-tone-smoke PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
add_test(NAME "app-softpc/compat/audio_first_tone_smoke" COMMAND softpc-audio-first-tone-smoke)
set_tests_properties("app-softpc/compat/audio_first_tone_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
list(APPEND SOFTPC_TEST_TARGETS softpc-audio-first-tone-smoke)
add_executable(softpc-audio-first-delivery-smoke test/app-softpc/compat/audio_first_delivery_smoke.c test/lib/audio/pcm/probe.c)
target_link_libraries(softpc-audio-first-delivery-smoke PRIVATE audio-pcm base types)
target_include_directories(softpc-audio-first-delivery-smoke PRIVATE src src/app-softpc
    $<TARGET_PROPERTY:softpc-machine-compat,INCLUDE_DIRECTORIES>)
target_compile_definitions(softpc-audio-first-delivery-smoke PRIVATE
    $<TARGET_PROPERTY:softpc-machine-compat,COMPILE_DEFINITIONS>)
set_target_properties(softpc-audio-first-delivery-smoke PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
add_test(NAME "app-softpc/compat/audio_first_delivery_smoke" COMMAND softpc-audio-first-delivery-smoke)
set_tests_properties("app-softpc/compat/audio_first_delivery_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
list(APPEND SOFTPC_TEST_TARGETS softpc-audio-first-delivery-smoke)
add_executable(softpc-sb-pcm-smoke test/app-softpc/compat/sb_pcm_smoke.c
    src/app-softpc/compat/sb_pcm.c)
target_include_directories(softpc-sb-pcm-smoke PRIVATE src src/app-softpc)
target_link_libraries(softpc-sb-pcm-smoke PRIVATE types)
add_test(NAME "app-softpc/compat/sb_pcm_smoke" COMMAND softpc-sb-pcm-smoke)
set_tests_properties("app-softpc/compat/sb_pcm_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
list(APPEND SOFTPC_TEST_TARGETS softpc-sb-pcm-smoke)
add_executable(softpc-sb-mixer-smoke
    test/app-softpc/softpc.new/host/src/sb_mixer_smoke.c
    src/app-softpc/softpc.new/host/src/nt_sbmxr.c)
target_include_directories(softpc-sb-mixer-smoke PRIVATE src src/app-softpc
    src/app-softpc/softpc.new/host/inc src/app-softpc/softpc.new/base/inc)
target_link_libraries(softpc-sb-mixer-smoke PRIVATE types)
add_test(NAME "app-softpc/softpc.new/host/src/sb_mixer_smoke" COMMAND softpc-sb-mixer-smoke)
set_tests_properties("app-softpc/softpc.new/host/src/sb_mixer_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
list(APPEND SOFTPC_TEST_TARGETS softpc-sb-mixer-smoke)
add_executable(softpc-sb-fm-smoke
    test/app-softpc/softpc.new/host/src/sb_fm_smoke.c)
target_include_directories(softpc-sb-fm-smoke PRIVATE src src/app-softpc
    src/app-softpc/softpc.new/host/inc src/app-softpc/softpc.new/base/inc)
target_link_libraries(softpc-sb-fm-smoke PRIVATE softpc-vm)
add_test(NAME "app-softpc/softpc.new/host/src/sb_fm_smoke" COMMAND softpc-sb-fm-smoke)
set_tests_properties("app-softpc/softpc.new/host/src/sb_fm_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
list(APPEND SOFTPC_TEST_TARGETS softpc-sb-fm-smoke)
add_executable(softpc-sb-midi-smoke
    test/app-softpc/softpc.new/host/src/sb_midi_smoke.c
    $<TARGET_OBJECTS:softpc-test-dsp-midi>)
target_include_directories(softpc-sb-midi-smoke PRIVATE src src/app-softpc
    src/app-softpc/softpc.new/host/inc src/app-softpc/softpc.new/base/inc)
target_link_libraries(softpc-sb-midi-smoke PRIVATE types)
add_test(NAME "app-softpc/softpc.new/host/src/sb_midi_smoke" COMMAND softpc-sb-midi-smoke)
set_tests_properties("app-softpc/softpc.new/host/src/sb_midi_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
list(APPEND SOFTPC_TEST_TARGETS softpc-sb-midi-smoke)
add_executable(softpc-sb-midi-output-smoke
    test/app-softpc/compat/sb_midi_smoke.c $<TARGET_OBJECTS:softpc-test-compat-midi>)
target_include_directories(softpc-sb-midi-output-smoke PRIVATE src src/app-softpc)
target_link_libraries(softpc-sb-midi-output-smoke PRIVATE types)
add_test(NAME "app-softpc/compat/sb_midi_smoke" COMMAND softpc-sb-midi-output-smoke)
set_tests_properties("app-softpc/compat/sb_midi_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
list(APPEND SOFTPC_TEST_TARGETS softpc-sb-midi-output-smoke)
add_executable(softpc-sb-midi-native-smoke
    test/integration/app-softpc/sb_midi_native_smoke.c
    $<TARGET_OBJECTS:softpc-test-dsp-midi> $<TARGET_OBJECTS:softpc-test-compat-midi>)
target_include_directories(softpc-sb-midi-native-smoke PRIVATE src src/app-softpc
    src/app-softpc/softpc.new/host/inc src/app-softpc/softpc.new/base/inc)
target_link_libraries(softpc-sb-midi-native-smoke PRIVATE base audio-midi)
add_test(NAME "integration/app-softpc/sb_midi_native_smoke" COMMAND softpc-sb-midi-native-smoke)
set_tests_properties("integration/app-softpc/sb_midi_native_smoke" PROPERTIES
    LABELS "integration;native_audio" TIMEOUT 60 SKIP_RETURN_CODE 77 RESOURCE_LOCK native_midi)
list(APPEND SOFTPC_TEST_TARGETS softpc-sb-midi-native-smoke)
foreach(probe IN ITEMS machine/platform compat/audio compat/hdd_media compat/gfi_image)
    get_filename_component(probe_name "${probe}" NAME)
    string(REPLACE "_" "-" probe_name "${probe_name}")
    set(probe_target softpc-${probe_name}-failure-smoke)
    add_executable(${probe_target} test/app-softpc/${probe}_failure_smoke.c)
    target_link_libraries(${probe_target} PRIVATE softpc-vm)
    target_include_directories(${probe_target} PRIVATE src src/app-softpc
        $<TARGET_PROPERTY:softpc-machine-compat,INCLUDE_DIRECTORIES>)
    target_compile_definitions(${probe_target} PRIVATE
        $<TARGET_PROPERTY:softpc-machine-compat,COMPILE_DEFINITIONS>)
    # The probes include the actual legacy-facing implementation.
    set_target_properties(${probe_target} PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
    add_test(NAME "app-softpc/${probe}_failure_smoke" COMMAND ${probe_target})
    set_tests_properties("app-softpc/${probe}_failure_smoke" PROPERTIES LABELS "unit" TIMEOUT 15)
    list(APPEND SOFTPC_TEST_TARGETS ${probe_target})
endforeach()
target_sources(softpc-platform-failure-smoke PRIVATE test/app-softpc/compat/platform_failure_smoke.c)
get_target_property(shutdown_test_links softpcvm LINK_LIBRARIES)
add_executable(softpc-platform-failure-spc386-smoke
    test/app-softpc/machine/platform_failure_smoke.c
    test/app-softpc/compat/platform_failure_smoke.c $<TARGET_OBJECTS:softpc-vm>)
target_include_directories(softpc-platform-failure-spc386-smoke PRIVATE src src/app-softpc
    $<TARGET_PROPERTY:softpc-machine-compat,INCLUDE_DIRECTORIES>)
target_compile_definitions(softpc-platform-failure-spc386-smoke PRIVATE
    "$<FILTER:$<TARGET_PROPERTY:softpc-machine-compat,COMPILE_DEFINITIONS>,EXCLUDE,^SPC486$>")
target_link_libraries(softpc-platform-failure-spc386-smoke PRIVATE
    softpc-machine-spc386 ${cpu_test_links})
set_target_properties(softpc-platform-failure-spc386-smoke PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
add_test(NAME "app-softpc/machine/platform_failure_smoke_spc386"
    COMMAND softpc-platform-failure-spc386-smoke)
set_tests_properties("app-softpc/machine/platform_failure_smoke_spc386"
    PROPERTIES LABELS "unit" TIMEOUT 15)
list(APPEND SOFTPC_TEST_TARGETS softpc-platform-failure-spc386-smoke)
add_executable(softpc-presentation-shutdown-smoke
    test/integration/app-softpc/presentation_shutdown_smoke.c)
target_include_directories(softpc-presentation-shutdown-smoke PRIVATE src src/app-softpc
    src/app-softpc/compat src/app-softpc/product)
get_target_property(shutdown_test_sources softpcvm SOURCES)
list(REMOVE_ITEM shutdown_test_sources $<TARGET_OBJECTS:softpc-entry>
    $<TARGET_OBJECTS:softpc-firmware>)
target_sources(softpc-presentation-shutdown-smoke PRIVATE ${shutdown_test_sources})
target_link_libraries(softpc-presentation-shutdown-smoke PRIVATE softpc-machine
    ${shutdown_test_links})
add_test(NAME "integration/app-softpc/presentation_shutdown_smoke"
    COMMAND softpc-presentation-shutdown-smoke)
set_tests_properties("integration/app-softpc/presentation_shutdown_smoke" PROPERTIES LABELS "integration" TIMEOUT 10)
list(APPEND SOFTPC_TEST_TARGETS softpc-presentation-shutdown-smoke)
list(APPEND SOFTPC_TEST_TARGETS softpc-command-provider-smoke)
list(APPEND SOFTPC_TEST_TARGETS softpc-x87-layout-smoke)
# MinGW cannot lock a shared incremental cache across parallel links.
if(CMAKE_GENERATOR STREQUAL "Ninja" AND CMAKE_C_COMPILER_ID STREQUAL "GNU"
        AND CMAKE_C_COMPILER_VERSION VERSION_GREATER_EQUAL 16)
    set(cache_dir "${CMAKE_CURRENT_BINARY_DIR}/lto/${CMAKE_C_COMPILER_VERSION}")
    foreach(target IN ITEMS softpcvm ${SOFTPC_TEST_TARGETS})
        file(MAKE_DIRECTORY "${cache_dir}/${target}")
    endforeach()
    foreach(machine IN ITEMS softpc-machine softpc-machine-spc386)
        target_link_options(${machine} INTERFACE
            "-flto-incremental=${cache_dir}/$<TARGET_PROPERTY:NAME>" -flto-incremental-cache-size=8)
    endforeach()
endif()
# Share only test objects with the same compile contract. The native MIDI
# test keeps its real sink and never receives a mock.
add_library(softpc-test-pcm OBJECT test/app-softpc/fixture_pcm.c)
add_library(softpc-test-midi OBJECT test/app-softpc/fixture_midi.c)
add_library(softpc-test-mirror-driver OBJECT test/app-softpc/machine/mirror_driver.c)
add_library(softpc-test-machine OBJECT test/integration/app-softpc/machine_fixture.c)
add_library(softpc-test-dsp-midi OBJECT src/app-softpc/softpc.new/host/src/nt_sbmid.c)
add_library(softpc-test-compat-midi OBJECT src/app-softpc/compat/sb_midi.c)
target_compile_options(softpc-test-mirror-driver PRIVATE
    -Werror=pointer-to-int-cast -Werror=int-to-pointer-cast)
target_include_directories(softpc-test-mirror-driver PRIVATE src/app-softpc)
target_link_libraries(softpc-test-mirror-driver PRIVATE softpc-vm)
target_include_directories(softpc-test-machine PRIVATE src/app-softpc)
target_link_libraries(softpc-test-machine PRIVATE softpc-vm emulator-machine)
target_include_directories(softpc-test-dsp-midi PRIVATE src src/app-softpc
    src/app-softpc/softpc.new/host/inc src/app-softpc/softpc.new/base/inc)
target_include_directories(softpc-test-compat-midi PRIVATE src src/app-softpc)
foreach(kind IN ITEMS pcm midi dsp-midi compat-midi)
    target_link_libraries(softpc-test-${kind} PRIVATE types)
endforeach()
foreach(target IN ITEMS softpc-tss-debug-smoke softpc-tss-debug-spc386-smoke
    softpc-bit-index-smoke softpc-bit-index-spc386-smoke
        softpc-x87-page-smoke softpc-x87-page-spc386-smoke
        softpc-x87-span-smoke softpc-x87-span-spc386-smoke
        softpc-bios-access-smoke softpc-cpu-profile-smoke
        softpc-cpu-profile-spc386-smoke softpc-bios-access-spc386-smoke softpc-machine-spc386-smoke
        softpc-machine-smoke softpc-dual-media-smoke softpc-sb-fm-smoke
        softpc-partition-image-smoke softpc-pit-smoke softpc-irq-smoke softpc-irq-spc386-smoke softpc-pit-spc386-smoke
        softpc-fdc-smoke softpc-printer-smoke
        softpc-serial-smoke softpc-mouse-smoke softpc-keycode-smoke
        softpc-vga-frame-smoke softpc-vga-frame-spc386-smoke softpc-chain2-rule-smoke softpc-text-console-compat-smoke softpc-bop-smoke
        softpc-quick-time-smoke softpc-lifecycle-smoke softpc-checkpoint-smoke
        softpc-platform-failure-smoke softpc-platform-failure-spc386-smoke softpc-snapshot-transaction-smoke
        softpc-runtime-smoke softpc-runtime-restart-boot-smoke
        softpc-runtime-input-continuation-smoke softpc-command-provider-smoke
        softpc-presentation-shutdown-smoke)
    target_sources(${target} PRIVATE $<TARGET_OBJECTS:softpc-test-pcm>
        $<TARGET_OBJECTS:softpc-test-midi>)
endforeach()
target_sources(softpc-sound-smoke PRIVATE $<TARGET_OBJECTS:softpc-test-midi>)
foreach(softpc_test_target IN LISTS SOFTPC_TEST_TARGETS)
    target_include_directories(${softpc_test_target} PRIVATE src/app-softpc)
    # The machine resource port reads fixed firmware from the hosting module.
    # Keep every executable test self-contained, just like the launcher.
    target_sources(${softpc_test_target} PRIVATE $<TARGET_OBJECTS:softpc-firmware>)
endforeach()
foreach(softpc_test_target IN ITEMS ${SOFTPC_TEST_TARGETS} softpc-config-smoke softpc-extensions-smoke
        softpc-test-pcm softpc-test-midi softpc-test-mirror-driver softpc-test-machine
        softpc-test-dsp-midi softpc-test-compat-midi)
    if(MSVC)
        target_compile_options(${softpc_test_target} PRIVATE /UNDEBUG)
    else()
        target_compile_options(${softpc_test_target} PRIVATE -UNDEBUG)
    endif()
endforeach()

add_executable(softpc-package-smoke test/integration/app-softpc/package_smoke.c)
# Use the released layout and immutable media with a disposable overlay configuration.
file(GENERATE OUTPUT "${SOFTPC_OUTPUT_DIRECTORY}/softpc.ini" CONTENT
    "memory_mb=16\nhard_disk=${CMAKE_CURRENT_SOURCE_DIR}/assets/media/win31_en_installed.img\nhard_disk_mode=overlay\ndisplay=window\nconsole_control=1\n")
target_include_directories(softpc-package-smoke PRIVATE src)
target_link_libraries(softpc-package-smoke PRIVATE base)
add_dependencies(softpc-package-smoke softpcvm)
target_compile_definitions(softpc-package-smoke PRIVATE
    SOFTPC_PACKAGE_DIRECTORY="${SOFTPC_OUTPUT_DIRECTORY}"
    SOFTPC_PACKAGE_EXECUTABLE="${SOFTPC_OUTPUT_DIRECTORY}/${SOFTPC_LAUNCHER_NAME}.exe"
    SOFTPC_PACKAGE_MEDIA_DIRECTORY="${CMAKE_CURRENT_SOURCE_DIR}/assets/media")
if(WIN32)
    target_link_libraries(softpc-package-smoke PRIVATE user32)
endif()
add_test(NAME "integration/app-softpc/package_smoke" COMMAND "${CMAKE_COMMAND}"
    "-DPROGRAM=$<TARGET_FILE:softpc-package-smoke>" -P "${CMAKE_SOURCE_DIR}/tools/Run-PackageTest.cmake")
add_test(NAME "integration/app-softpc/package_smoke/compact_console" COMMAND "${CMAKE_COMMAND}"
    "-DPROGRAM=$<TARGET_FILE:softpc-package-smoke>" -DMODE=--compact-console
    -P "${CMAKE_SOURCE_DIR}/tools/Run-PackageTest.cmake")
set_tests_properties("integration/app-softpc/package_smoke" "integration/app-softpc/package_smoke/compact_console" PROPERTIES
    LABELS "integration;app-softpc;desktop;x86"
    TIMEOUT 105
    RESOURCE_LOCK "softpc-package-desktop"
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")

set(SOFTPC_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
include(tools/checks/build_ownership.cmake)
add_custom_target(softpc-app-tests DEPENDS softpcvm ${product_tests})
if(CMAKE_GENERATOR STREQUAL "Ninja")
    add_custom_target(softpc-check-inner
        COMMAND "${CMAKE_COMMAND}" "-DROOT=${CMAKE_SOURCE_DIR}" "-DNINJA=${CMAKE_MAKE_PROGRAM}"
            -P "${CMAKE_SOURCE_DIR}/tools/checks/layers.cmake"
        VERBATIM)
endif()
add_test(NAME "checks/x86_boundary_negative" COMMAND "${SOFTPC_NODE_EXECUTABLE}"
    "${CMAKE_SOURCE_DIR}/tools/checks/x86_boundary_negative.mjs")
set_tests_properties("checks/x86_boundary_negative" PROPERTIES LABELS "checks")
add_test(NAME "checks/qualification" COMMAND "${SOFTPC_NODE_EXECUTABLE}"
    "${CMAKE_SOURCE_DIR}/tools/checks/qualification.mjs" "${CMAKE_COMMAND}" "$<TARGET_FILE:softpcvm>")
set_tests_properties("checks/qualification" PROPERTIES LABELS "checks" TIMEOUT 30)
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
    if(softpc_registered_test MATCHES "^app-softpc/")
        list(APPEND softpc_registered_labels unit app-softpc)
    elseif(softpc_registered_test MATCHES "^integration/app-softpc/")
        list(APPEND softpc_registered_labels integration app-softpc)
    elseif(softpc_registered_test MATCHES "^checks/")
        list(APPEND softpc_registered_labels checks)
    endif()
    list(REMOVE_DUPLICATES softpc_registered_labels)
    set_tests_properties(${softpc_registered_test} PROPERTIES
        LABELS "${softpc_registered_labels}")
    list(FIND softpc_registered_labels "desktop" softpc_desktop_label)
    if(softpc_desktop_label EQUAL -1)
        set(softpc_test_work_directory
            "${CMAKE_CURRENT_BINARY_DIR}/test-work/${softpc_registered_test}")
        file(MAKE_DIRECTORY "${softpc_test_work_directory}")
        set_tests_properties(${softpc_registered_test} PROPERTIES
            WORKING_DIRECTORY "${softpc_test_work_directory}")
    endif()
endforeach()

# Start long independent fixtures early. The live restart still owns all eight slots.
if(CMAKE_VERSION VERSION_GREATER_EQUAL 3.28)
    set_tests_properties(lib.types-layout-selftest DIRECTORY test/lib
        PROPERTIES RUN_SERIAL FALSE PROCESSORS 2 COST 30)
    set_tests_properties(emulator.verifier-negative DIRECTORY test/emulator
        PROPERTIES RUN_SERIAL FALSE PROCESSORS 2 COST 15)
    # Serialize desktop and audio together without blocking background work.
    foreach(owner IN ITEMS . test/lib test/emulator test/x86-debug test/x86-ibmpc)
        get_property(cases DIRECTORY "${owner}" PROPERTY TESTS)
        foreach(case IN LISTS cases)
            get_test_property("${case}" LABELS DIRECTORY "${owner}" labels)
            if("desktop" IN_LIST labels OR "native_audio" IN_LIST labels)
                set_property(TEST "${case}" DIRECTORY "${owner}" APPEND PROPERTY RESOURCE_LOCK interactive)
                set_tests_properties("${case}" DIRECTORY "${owner}" PROPERTIES COST 20)
            endif()
        endforeach()
    endforeach()
endif()
