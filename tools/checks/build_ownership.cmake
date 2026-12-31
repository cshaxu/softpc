include("${CMAKE_CURRENT_LIST_DIR}/../../src/lib/verify_system_links.cmake")
function(softpc_check_build_target target)
    if(NOT target MATCHES "^(dll-softpc-(cvid-sources|runtime(-spc386)?|machine|ccpu-core|devices|compat|check-inner|publish-product|package|tests|product(-(firmware|stamp|entry|config|extensions|composed-machine))?)|dll-softpc-(ccpu-core|devices)-spc(386|486)|(integration-)?dll-softpc-test-[a-z0-9]+(-[a-z0-9]+)*)$")
        lib_reject("Build ownership: invalid App target: ${target}")
    endif()
endfunction()

function(softpc_check_helper_names prefix source)
    string(REGEX MATCHALL "(^|\n)[ \t]*[a-zA-Z]+[ \t]*[(][ \t\r\n]*[a-zA-Z0-9_]+" declarations "${source}")
    foreach(item IN LISTS declarations)
        string(TOLOWER "${item}" lower)
        if(lower MATCHES "^[ \t\r\n]*(function|macro)[ \t]*[(]" AND
           NOT item MATCHES "[(][ \t\r\n]*${prefix}_[a-z0-9]+(_[a-z0-9]+)*$")
            lib_reject("Build ownership: expected ${prefix} helper in ${item}")
        endif()
    endforeach()
endfunction()

# Case names retain the source owner, including in a multi-case executable.
# Native helper sources have their own exact consumer check below.
function(softpc_check_case_owner path)
    if(path MATCHES "/(win32|linux)/" OR NOT path MATCHES "^test/((integration/)?dll-softpc/.+)_smoke[.]c$")
        return()
    endif()
    set(stem "${CMAKE_MATCH_1}")
    if(stem STREQUAL "dll-softpc/machine/device_contract")
        set(case "${stem}_dma")
    else()
        set(case "${stem}_smoke")
    endif()
    if(NOT case IN_LIST softpc_registered AND NOT "${stem}_spc486" IN_LIST softpc_registered)
        lib_reject("Build ownership: no case registered under source owner: ${path}")
    endif()
endfunction()

# A suite owns exactly its registered cases. Standalone case targets are
# named after their drivers. Extra fixtures grant no rights to other targets.
function(softpc_check_test_input target path)
    if(NOT CMAKE_SCRIPT_MODE_FILE AND TARGET "${target}")
        get_property(cases TARGET "${target}" PROPERTY SOFTPC_CASE_SOURCES)
        if(path IN_LIST cases)
            return()
        endif()
    endif()
    string(REPLACE "-spc386-" "-" profile "${target}")
    if(NOT path MATCHES "/(win32|linux)/" AND path MATCHES "^test/(integration/)?dll-softpc/(.*/)?([a-z0-9_]+_smoke)[.]c$")
        string(REPLACE "/" "-" prefix "${CMAKE_MATCH_1}")
        string(REPLACE "_" "-" driver "${CMAKE_MATCH_3}")
        if(path STREQUAL "test/dll-softpc/compat/sb_midi_smoke.c")
            set(driver sb-midi-output-smoke)
        endif()
        if(profile STREQUAL "${prefix}dll-softpc-test-${driver}")
            return()
        endif()
    endif()
    set(allowed_dll-softpc-test-extensions-smoke test/lib/storage/win32/file_probe.c)
    set(machine_drivers
        test/dll-softpc/machine/event_queue_driver.c
        test/dll-softpc/machine/keyboard_driver.c
        test/dll-softpc/machine/instruction_driver.c
        test/dll-softpc/softpc.new/base/system/irq_probe.c)
    set(allowed_dll-softpc-test-machine-spc386-tests ${machine_drivers})
    set(allowed_dll-softpc-test-machine-tests ${machine_drivers}
        test/lib/storage/win32/file_probe.c test/dll-softpc/compat/ccpu/observer_probe.c)
    set(allowed_dll-softpc-test-sound-smoke test/lib/audio/pcm/probe.c)
    set(allowed_dll-softpc-test-audio-first-delivery-smoke test/lib/audio/pcm/probe.c)
    set(allowed_dll-softpc-test-keycode-smoke test/dll-softpc/softpc.new/host/src/win32/keycode_smoke.c)
    set(allowed_dll-softpc-test-sound-state-smoke test/dll-softpc/softpc.new/host/src/win32/sound_state_smoke.c)
    set(allowed_dll-softpc-test-text-console-compat-smoke test/dll-softpc/compat/win32/text_console_compat_smoke.c)
    set(allowed_dll-softpc-test-platform-failure-smoke test/dll-softpc/compat/win32/platform_failure_smoke.c)
    set(allowed_dll-softpc-test-vga-frame-smoke test/dll-softpc/compat/win32/dib_probe.c test/dll-softpc/softpc.new/video_probe.c)
    set(allowed_integration-dll-softpc-test-runtime-tests test/integration/dll-softpc/win32/process.c)
    set(allowed_integration-dll-softpc-test-broker-display
        test/lib/console-broker/display.c test/lib/console/win32/display.c)
    set(allowed_integration-dll-softpc-test-kvm-frontend-smoke test/lib/window/win32/desktop.c)
    set(allowed_integration-dll-softpc-test-kvm-window-modal-smoke test/lib/window/win32/desktop.c)
    set(allowed_integration-dll-softpc-test-kvm-window-retirement-smoke
        test/lib/window/win32/retirement.c test/kvm/window/retirement.c)
    set(allowed_integration-dll-softpc-test-package-smoke test/integration/dll-softpc/win32/package_smoke.c)
    set(allowed_integration-dll-softpc-test-sb-midi-native-smoke test/integration/dll-softpc/win32/sb_midi_native_smoke.c)
    set(allowed_dll-softpc-test-pcm test/dll-softpc/fixture_pcm.c)
    set(allowed_dll-softpc-test-midi test/dll-softpc/fixture_midi.c)
    set(allowed_dll-softpc-test-mirror-driver test/dll-softpc/machine/mirror_driver.c)
    set(allowed_dll-softpc-test-machine test/integration/dll-softpc/machine_fixture.c)
    set(allowed_dll-softpc-test-config-smoke test/dll-softpc/fixture_vm.c)
    if(profile MATCHES "^dll-softpc-test-(vga-frame|platform-failure)-smoke$")
        set(target "${profile}")
    endif()
    if(NOT path IN_LIST allowed_${target})
        lib_reject("Build ownership: unauthorized test source for ${target}: ${path}")
    endif()
endfunction()

# One compiled VM source owner, independent of static archive extraction order.
function(softpc_check_build_source target source)
    if(source MATCHES "^[$]<TARGET_OBJECTS:(dll-softpc-[a-z0-9-]+)>$")
        if(NOT CMAKE_SCRIPT_MODE_FILE)
            get_target_property(kind "${CMAKE_MATCH_1}" TYPE)
            if(NOT kind STREQUAL "OBJECT_LIBRARY")
                lib_reject("Build ownership: expected object library in ${source}")
            endif()
        endif()
        return()
    elseif(source STREQUAL "$<FILTER:$<TARGET_OBJECTS:dll-softpc-devices>,INCLUDE,/nt_keycd[.]c[.]>" OR
           source STREQUAL "$<FILTER:$<TARGET_OBJECTS:dll-softpc-devices>,INCLUDE,/nt_sound[.]c[.]>")
        return()
    elseif(source MATCHES "[$]<")
        lib_reject("Build ownership: unverified source expression ${source}")
        return()
    endif()
    string(REPLACE "\\" "/" source "${source}")
    cmake_path(ABSOLUTE_PATH source BASE_DIRECTORY "${SOFTPC_SOURCE_DIR}" NORMALIZE OUTPUT_VARIABLE path)
    file(RELATIVE_PATH path "${SOFTPC_SOURCE_DIR}" "${path}")
    string(TOLOWER "${path}" path)
    if(path MATCHES "^test/.*[.]c$" AND NOT target STREQUAL "test-owner")
        softpc_check_test_input("${target}" "${path}")
    elseif(path MATCHES "^test/(lib|kvm|emulator|x86-debug|ibmpc-product|exe-nxvm)/")
        lib_reject("Build ownership: unauthorized test source for ${target}: ${path}")
    endif()
    if(path MATCHES "^test/dll-softpc/(.+)/[^/]+[.][ch]$")
        string(REGEX REPLACE "/(win32|linux)$" "" provider "${CMAKE_MATCH_1}")
        if(NOT IS_DIRECTORY "${SOFTPC_SOURCE_DIR}/src/dll-softpc/${provider}")
            lib_reject("Build ownership: test directory has no source owner: ${path}")
        endif()
    endif()
    if(path MATCHES "^src/(lib|kvm|emulator|x86-debug|ibmpc-product|exe-nxvm|app-utils)/" OR
       path MATCHES "^test/app-utils/" OR
       (path MATCHES "^src/dll-softpc/machine/" AND NOT target STREQUAL "dll-softpc-machine") OR
       (target STREQUAL "dll-softpc-machine" AND NOT path MATCHES "^src/dll-softpc/machine/") OR
       (target STREQUAL "dll-softpc-product" AND NOT path MATCHES "^src/dll-softpc/product/"))
        lib_reject("Build ownership: ${target} compiles ${path}")
    endif()
endfunction()

# Object targets compile independently. The executable owns the final link.
function(softpc_check_display_links target)
    foreach(edge IN LISTS ARGN)
        if(TARGET "${edge}")
            get_target_property(edge "${edge}" NAME)
        endif()
        if(edge MATCHES "integration-dll-softpc-test-broker-display" AND
           NOT target MATCHES "^integration-dll-softpc-test-(lib|kvm)-console-broker-display-smoke$")
            lib_reject("Build ownership: unauthorized Broker display fixture for ${target}")
        endif()
    endforeach()
endfunction()

function(softpc_check_product_links target)
    set(entry ibmpc-product lib-types lib-storage)
    set(config lib-base lib-storage)
    set(composed-machine dll-softpc-machine emulator-machine lib-types)
    set(extensions ibmpc-product-floppy emulator-snapshot lib-types)
    string(REPLACE "dll-softpc-product-" "" part "${target}")
    foreach(link IN LISTS ARGN)
        if(NOT link IN_LIST ${part})
            lib_reject("Build ownership: ${target} cannot consume ${link}")
        endif()
    endforeach()
endfunction()

if(CMAKE_SCRIPT_MODE_FILE AND DEFINED CASE_TARGET)
    softpc_check_build_source("${CASE_TARGET}" "${CASE_SOURCE}")
elseif(CMAKE_SCRIPT_MODE_FILE)
    cmake_policy(SET CMP0057 NEW)
    include("${CMAKE_CURRENT_LIST_DIR}/../../test/lib/support/verify_diagnostic.cmake")
    include("${CMAKE_CURRENT_LIST_DIR}/layers.cmake")
    softpc_layer_inputs(exe-nxvm)
    foreach(path IN ITEMS cmake ":(exclude)src/exe-nxvm" ":(exclude)test/exe-nxvm"
            ":(exclude)test/integration/exe-nxvm" ":(exclude)test/integration/dll-softpc")
        if(NOT path IN_LIST paths)
            message(FATAL_ERROR "Missing host scope input: ${path}")
        endif()
    endforeach()
    foreach(first IN ITEMS dll-softpc x86-debug)
        softpc_layer_inputs("${first}")
        if(":(exclude)test/exe-nxvm" IN_LIST paths OR NOT "exe-nxvm-config" IN_LIST targets)
            message(FATAL_ERROR "Host changes must block narrower qualification")
        endif()
    endforeach()
    lib_test_verify("" softpc_check_helper_names softpc "function(softpc_publish)")
    lib_test_verify("Build ownership:" softpc_check_helper_names softpc "Macro(softpc2_publish)")
    lib_test_verify("Build ownership:" softpc_check_helper_names softpc "function(hash out value)")
    file(GLOB_RECURSE helpers "${SOFTPC_SOURCE_DIR}/tools/*.cmake"
        "${SOFTPC_SOURCE_DIR}/test/integration/dll-softpc/*.cmake")
    list(APPEND helpers "${SOFTPC_SOURCE_DIR}/CMakeLists.txt")
    foreach(path IN LISTS helpers)
        file(READ "${path}" contents)
        if(path MATCHES "/test/integration/")
            softpc_check_helper_names(integration_dll_softpc_test "${contents}")
        else()
            softpc_check_helper_names(softpc "${contents}")
        endif()
    endforeach()
    lib_test_verify("" softpc_check_product_links dll-softpc-product-extensions emulator-snapshot)
    lib_test_verify("" softpc_check_display_links integration-dll-softpc-test-lib-console-broker-display-smoke
        integration-dll-softpc-test-broker-display)
    lib_test_verify("unauthorized Broker display fixture" softpc_check_display_links dll-softpc-test-machine
        "$<LINK_ONLY:integration-dll-softpc-test-broker-display>")
    lib_test_verify("Build ownership:" softpc_check_product_links dll-softpc-product-extensions dll-softpc-machine)
    lib_test_verify("Build ownership:" softpc_check_product_links dll-softpc-product-composed-machine ibmpc-product-floppy)
    lib_test_verify("Direct platform library" lib_reject_native_links dll-softpc-machine -lgdi32)
    lib_test_verify("" softpc_check_build_target dll-softpc-product)
    lib_test_verify("" softpc_check_build_target integration-dll-softpc-test-runtime-tests)
    foreach(driver IN ITEMS kvm-frontend kvm-window-modal)
        lib_test_verify("" softpc_check_build_source integration-dll-softpc-test-${driver}-smoke
            test/lib/window/win32/desktop.c)
        lib_test_verify("unauthorized test source" softpc_check_build_source
            integration-dll-softpc-test-${driver}-smoke test/kvm/window/retirement.c)
    endforeach()
    foreach(bad IN ITEMS softpcvm dll-softpc-test- dll-softpc-machine2 dll-softpc-test-bad_name)
        lib_test_verify("Build ownership:" softpc_check_build_target "${bad}")
    endforeach()
    set(softpc_registered dll-softpc/product/config_smoke dll-softpc/softpc.new/base/ccpu386/x87_page_spc486)
    lib_test_verify("" softpc_check_case_owner test/dll-softpc/product/config_smoke.c)
    lib_test_verify("" softpc_check_case_owner test/dll-softpc/softpc.new/base/ccpu386/x87_page_smoke.c)
    lib_test_verify("no case registered under source owner" softpc_check_case_owner test/dll-softpc/machine/x87_page_smoke.c)
    lib_test_verify("no case registered under source owner" softpc_check_case_owner test/dll-softpc/machine/config_smoke.c)
    foreach(directory IN ITEMS unit/machine unknown unknown/win32)
        lib_test_verify("test directory has no source owner" softpc_check_build_source
            test-owner "test/dll-softpc/${directory}/probe.c")
    endforeach()
    foreach(file IN ITEMS machine/instruction_driver.c machine/event_queue_driver.c
            machine/keyboard_driver.c softpc.new/base/system/irq_probe.c)
        foreach(profile IN ITEMS machine-tests machine-spc386-tests)
            lib_test_verify("" softpc_check_build_source dll-softpc-test-${profile} "test/dll-softpc/${file}")
        endforeach()
        lib_test_verify("unauthorized test source" softpc_check_build_source
            dll-softpc-test-config-smoke "test/dll-softpc/${file}")
    endforeach()
    foreach(foreign IN ITEMS lib/audio/pcm/probe.c lib/console-broker/display.c
            kvm/window/kvm_input_admission_smoke.c emulator/session/session_monitor_smoke.c
            x86-debug/product/machine_smoke.c ibmpc-product/command_smoke.c exe-nxvm/config.c
            dll-softpc/compat/win32/dib_probe.c)
        lib_test_verify("unauthorized test source" softpc_check_build_source
            dll-softpc-test-config-smoke "test/${foreign}")
    endforeach()
    foreach(sample IN ITEMS "dll-softpc-machine|src/dll-softpc/machine/driver.c|0"
        "dll-softpc-product|src/dll-softpc/product/composed_machine.c|0" "test-owner|test/dll-softpc/machine/machine_smoke.c|0"
        "dll-softpc-test-vga-frame-smoke|test/dll-softpc/machine/vga_frame_smoke.c|0"
        "integration-dll-softpc-test-snapshot-transaction-smoke|test/integration/dll-softpc/snapshot_transaction_smoke.c|0"
        "dll-softpc-test-config-smoke|test/dll-softpc/machine/vga_frame_smoke.c|1"
        "dll-softpc-test-config-smoke|test/integration/dll-softpc/config_smoke.c|1"
        "interface|test/dll-softpc/fixture_vm.c|1"
        "dll-softpc-test-machine-spc386-tests|test/lib/storage/win32/file_probe.c|1"
        "dll-softpc-product|src/dll-softpc/machine/driver.c|1" "probe|src/dll-softpc/machine/debug.c|1"
        "dll-softpc-test-runtime-smoke|src/emulator/session/event_queue.c|1"
        "helper|src/kvm/session/session.c|1" "helper|src/Lib/storage/medium.c|1"
        "helper|src/exe-nxvm/config.c|1" "helper|src/x86-debug/product/debug.c|1" "helper|src/ibmpc-product/hotkey.c|1"
        "helper|src/dll-softpc/../App-Utils/ini.c|1" "probe|test/lib/ini/ini.c|1"
        "helper|src/dll-softpc/../Lib/ini/ini.c|1" "probe|test/emulator/snapshot/snapshot.c|1"
        "helper|$<$<CONFIG:Release>:src/emulator/session/event_queue.c>|1"
        "helper|$<TARGET_OBJECTS:dll-softpc-product-entry>|0"
        "helper|$<FILTER:$<TARGET_OBJECTS:dll-softpc-devices>,INCLUDE,/nt_sound[.]c[.]>|0"
        "helper|$<TARGET_OBJECTS:lib-window>|1"
        "dll-softpc-runtime|src/dll-softpc/machine/input.c|1" "dll-softpc-machine|src/dll-softpc/compat/platform.c|1"
        "dll-softpc-product|src/dll-softpc/product/../core/compat/platform.c|1"
        "dll-softpc-test-sound-smoke|test/lib/audio/pcm/probe.c|0"
        "dll-softpc-test-audio-first-delivery-smoke|test/lib/audio/pcm/probe.c|0"
        "dll-softpc-test-extensions-smoke|test/lib/storage/win32/file_probe.c|0"
        "dll-softpc-test-machine-tests|test/lib/storage/win32/file_probe.c|0"
        "dll-softpc-test-extensions-smoke|test/dll-softpc/../Lib/audio/pcm/probe.c|1"
        "dll-softpc-test-vga-frame-smoke|test/dll-softpc/compat/win32/dib_probe.c|0"
        "dll-softpc-test-vga-frame-spc386-smoke|test/dll-softpc/compat/win32/dib_probe.c|0"
        "dll-softpc-test-platform-failure-smoke|test/dll-softpc/compat/win32/platform_failure_smoke.c|0"
        "dll-softpc-test-config-smoke|test/dll-softpc/compat/win32/platform_failure_smoke.c|1"
        "probe|test/lib/storage/linux/probe.c|1"
        "test-owner|test/dll-softpc/softpc.new/base/ccpu386/probe.c|0")
        string(REPLACE "|" ";" parts "${sample}")
        list(GET parts 0 target)
        list(GET parts 1 source)
        list(GET parts 2 failure)
        set(expected "")
        if(failure)
            set(expected "Build ownership:")
        endif()
        lib_test_verify("${expected}" softpc_check_build_source "${target}" "${source}")
    endforeach()
else()
    get_target_property(machine_profile dll-softpc-runtime INTERFACE_COMPILE_DEFINITIONS)
    if(NOT "SOFTPC_STANDALONE=1" IN_LIST machine_profile)
        message(FATAL_ERROR "Build ownership: machine consumers lack the standalone profile")
    endif()
    set(product_test_inputs)
    get_property(targets DIRECTORY PROPERTY BUILDSYSTEM_TARGETS)
    foreach(target IN LISTS targets)
        softpc_check_build_target("${target}")
        foreach(property IN ITEMS LINK_LIBRARIES INTERFACE_LINK_LIBRARIES)
            get_property(links TARGET "${target}" PROPERTY "${property}")
            softpc_check_display_links("${target}" ${links})
        endforeach()
        get_target_property(kind "${target}" TYPE)
        if(kind STREQUAL "EXECUTABLE" AND NOT target STREQUAL "dll-softpc-product")
            list(APPEND product_tests "$<TARGET_FILE:${target}>")
        endif()
        if(target MATCHES "^dll-softpc-product-(entry|config|extensions|composed-machine)$")
            get_property(links TARGET "${target}" PROPERTY LINK_LIBRARIES)
            softpc_check_product_links("${target}" ${links})
        endif()
        if(target MATCHES "dll-softpc-test-|^dll-softpc-(machine|product.*)$")
            foreach(property IN ITEMS LINK_LIBRARIES INTERFACE_LINK_LIBRARIES LINK_OPTIONS INTERFACE_LINK_OPTIONS)
                get_property(links TARGET "${target}" PROPERTY "${property}")
                if(target STREQUAL "integration-dll-softpc-test-package-smoke" AND property STREQUAL "LINK_LIBRARIES")
                    list(REMOVE_ITEM links user32)
                endif()
                lib_reject_native_links("${target}" "${links}")
            endforeach()
        endif()
        get_property(propagated TARGET "${target}" PROPERTY INTERFACE_SOURCES)
        foreach(source IN LISTS propagated)
            # A provider's private fixture permission never transfers to its users.
            softpc_check_build_source(interface "${source}")
        endforeach()
        get_target_property(sources "${target}" SOURCES)
        foreach(source IN LISTS sources)
            softpc_check_build_source("${target}" "${source}")
            if(source MATCHES "^test/(dll-softpc|integration/dll-softpc)/.*\\.c$")
                list(APPEND product_test_inputs "${source}")
            endif()
        endforeach()
    endforeach()
    file(GLOB_RECURSE product_test_files RELATIVE "${SOFTPC_SOURCE_DIR}"
        "${SOFTPC_SOURCE_DIR}/test/dll-softpc/*.c"
        "${SOFTPC_SOURCE_DIR}/test/dll-softpc/*.h"
        "${SOFTPC_SOURCE_DIR}/test/integration/dll-softpc/*.c")
    get_property(softpc_registered DIRECTORY PROPERTY TESTS)
    foreach(source IN LISTS product_test_files)
        softpc_check_case_owner("${source}")
        softpc_check_build_source(test-owner "${source}")
    endforeach()
    list(FILTER product_test_files INCLUDE REGEX "[.]c$")
    list(REMOVE_DUPLICATES product_test_inputs)
    list(SORT product_test_inputs)
    list(SORT product_test_files)
    if(NOT product_test_inputs STREQUAL product_test_files)
        message(FATAL_ERROR "Build ownership: product tests are unregistered or missing")
    endif()
    file(GLOB expected RELATIVE "${SOFTPC_SOURCE_DIR}" "${SOFTPC_SOURCE_DIR}/src/dll-softpc/machine/*.c")
    get_target_property(actual dll-softpc-machine SOURCES)
    list(SORT expected)
    list(SORT actual)
    if(NOT actual STREQUAL expected)
        message(FATAL_ERROR "Build ownership: VM sources are missing or duplicated")
    endif()
endif()
