include("${CMAKE_CURRENT_LIST_DIR}/../../src/lib/verify_system_links.cmake")
function(softpc_check_build_target target)
    if(NOT target MATCHES "^(app-softpc-(cvid-sources|runtime(-spc386)?|machine|ccpu-core|devices|compat|check-inner|tests|product(-(firmware|stamp|entry|config|extensions|composed-machine))?)|app-softpc-(ccpu-core|devices)-spc(386|486)|(integration-)?app-softpc-test-[a-z0-9]+(-[a-z0-9]+)*)$")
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

# One compiled VM source owner, independent of static archive extraction order.
function(softpc_check_build_source target source)
    if(source MATCHES "^[$]<TARGET_OBJECTS:(app-softpc-[a-z0-9-]+)>$")
        if(NOT CMAKE_SCRIPT_MODE_FILE)
            get_target_property(kind "${CMAKE_MATCH_1}" TYPE)
            if(NOT kind STREQUAL "OBJECT_LIBRARY")
                lib_reject("Build ownership: expected object library in ${source}")
            endif()
        endif()
        return()
    elseif(source STREQUAL "$<FILTER:$<TARGET_OBJECTS:app-softpc-devices>,INCLUDE,/nt_keycd[.]c[.]>" OR
           source STREQUAL "$<FILTER:$<TARGET_OBJECTS:app-softpc-devices>,INCLUDE,/nt_sound[.]c[.]>")
        return()
    elseif(source MATCHES "[$]<")
        lib_reject("Build ownership: unverified source expression ${source}")
        return()
    endif()
    string(REPLACE "\\" "/" source "${source}")
    cmake_path(ABSOLUTE_PATH source BASE_DIRECTORY "${SOFTPC_SOURCE_DIR}" NORMALIZE OUTPUT_VARIABLE path)
    file(RELATIVE_PATH path "${SOFTPC_SOURCE_DIR}" "${path}")
    string(TOLOWER "${path}" path)
    # Never grant platform privileges just by creating a directory.
    if(path MATCHES "^test/.+/(linux|win32)/.*[.]c$" AND NOT target STREQUAL "test-owner")
        set(native_app-softpc-test-extensions-smoke test/lib/storage/win32/file_probe.c)
        set(native_app-softpc-test-machine-tests test/lib/storage/win32/file_probe.c)
        set(native_app-softpc-test-keycode-smoke test/app-softpc/softpc.new/host/src/win32/keycode_smoke.c)
        set(native_app-softpc-test-sound-state-smoke test/app-softpc/softpc.new/host/src/win32/sound_state_smoke.c)
        set(native_app-softpc-test-text-console-compat-smoke test/app-softpc/compat/win32/text_console_compat_smoke.c)
        set(native_app-softpc-test-platform-failure-smoke test/app-softpc/compat/win32/platform_failure_smoke.c)
        set(native_app-softpc-test-platform-failure-spc386-smoke test/app-softpc/compat/win32/platform_failure_smoke.c)
        set(native_integration-app-softpc-test-runtime-tests test/integration/app-softpc/win32/process.c)
        set(native_integration-app-softpc-test-package-smoke test/integration/app-softpc/win32/package_smoke.c)
        set(native_integration-app-softpc-test-sb-midi-native-smoke test/integration/app-softpc/win32/sb_midi_native_smoke.c)
        if(NOT path STREQUAL "${native_${target}}")
            lib_reject("Build ownership: unauthorized native source for ${target}: ${path}")
        endif()
    endif()
    if(path MATCHES "^test/app-softpc/(.+)/[^/]+[.][ch]$")
        string(REGEX REPLACE "/(win32|linux)$" "" provider "${CMAKE_MATCH_1}")
        if(NOT IS_DIRECTORY "${SOFTPC_SOURCE_DIR}/src/app-softpc/${provider}")
            lib_reject("Build ownership: test directory has no source owner: ${path}")
        endif()
    endif()
    if(path MATCHES "^src/(lib|kvm|emulator|x86-debug|ibmpc-product|app-utils)/" OR
       path MATCHES "^test/(lib/ini|emulator/snapshot|app-utils)/" OR
       (path MATCHES "^src/app-softpc/machine/" AND NOT target STREQUAL "app-softpc-machine") OR
       (target STREQUAL "app-softpc-machine" AND NOT path MATCHES "^src/app-softpc/machine/") OR
       (target STREQUAL "app-softpc-product" AND NOT path MATCHES "^src/app-softpc/product/"))
        lib_reject("Build ownership: ${target} compiles ${path}")
    endif()
endfunction()

if(CMAKE_SCRIPT_MODE_FILE AND DEFINED CASE_TARGET)
    softpc_check_build_source("${CASE_TARGET}" "${CASE_SOURCE}")
elseif(CMAKE_SCRIPT_MODE_FILE)
    include("${CMAKE_CURRENT_LIST_DIR}/../../test/lib/support/verify_diagnostic.cmake")
    lib_test_verify("" softpc_check_helper_names softpc "function(softpc_publish)")
    lib_test_verify("Build ownership:" softpc_check_helper_names softpc "Macro(softpc2_publish)")
    lib_test_verify("Build ownership:" softpc_check_helper_names softpc "function(hash out value)")
    file(GLOB_RECURSE helpers "${SOFTPC_SOURCE_DIR}/tools/*.cmake"
        "${SOFTPC_SOURCE_DIR}/test/integration/app-softpc/*.cmake")
    list(APPEND helpers "${SOFTPC_SOURCE_DIR}/CMakeLists.txt")
    foreach(path IN LISTS helpers)
        file(READ "${path}" contents)
        if(path MATCHES "/test/integration/")
            softpc_check_helper_names(integration_app_softpc_test "${contents}")
        else()
            softpc_check_helper_names(softpc "${contents}")
        endif()
    endforeach()
    lib_test_verify("" softpc_check_build_target app-softpc-product)
    lib_test_verify("" softpc_check_build_target integration-app-softpc-test-runtime-tests)
    foreach(bad IN ITEMS softpcvm app-softpc-test- app-softpc-machine2 app-softpc-test-bad_name)
        lib_test_verify("Build ownership:" softpc_check_build_target "${bad}")
    endforeach()
    foreach(sample IN ITEMS "app-softpc-machine|src/app-softpc/machine/driver.c|0"
        "app-softpc-product|src/app-softpc/product/composed_machine.c|0" "probe|test/app-softpc/machine/machine_smoke.c|0"
        "app-softpc-product|src/app-softpc/machine/driver.c|1" "probe|src/app-softpc/machine/debug.c|1"
        "app-softpc-test-runtime-smoke|src/emulator/session/event_queue.c|1"
        "helper|src/kvm/session/session.c|1" "helper|src/Lib/storage/medium.c|1"
        "helper|src/x86-debug/product/debug.c|1" "helper|src/ibmpc-product/hotkey.c|1"
        "helper|src/app-softpc/../App-Utils/ini.c|1" "probe|test/lib/ini/ini.c|1"
        "helper|src/app-softpc/../Lib/ini/ini.c|1" "probe|test/emulator/snapshot/snapshot.c|1"
        "helper|$<$<CONFIG:Release>:src/emulator/session/event_queue.c>|1"
        "helper|$<TARGET_OBJECTS:app-softpc-product-entry>|0"
        "helper|$<FILTER:$<TARGET_OBJECTS:app-softpc-devices>,INCLUDE,/nt_sound[.]c[.]>|0"
        "helper|$<TARGET_OBJECTS:lib-window>|1"
        "app-softpc-runtime|src/app-softpc/machine/input.c|1" "app-softpc-machine|src/app-softpc/compat/platform.c|1"
        "app-softpc-product|src/app-softpc/product/../core/compat/platform.c|1"
        "probe|test/app-softpc/unit/machine/probe.c|1"
        "probe|test/app-softpc/unknown/probe.c|1"
        "probe|test/app-softpc/unknown/win32/probe.c|1"
        "app-softpc-test-platform-failure-smoke|test/app-softpc/compat/win32/platform_failure_smoke.c|0"
        "app-softpc-test-config-smoke|test/app-softpc/compat/win32/platform_failure_smoke.c|1"
        "probe|test/lib/storage/linux/probe.c|1"
        "probe|test/app-softpc/softpc.new/base/ccpu386/probe.c|0")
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
    get_target_property(machine_profile app-softpc-runtime INTERFACE_COMPILE_DEFINITIONS)
    if(NOT "SOFTPC_STANDALONE=1" IN_LIST machine_profile)
        message(FATAL_ERROR "Build ownership: machine consumers lack the standalone profile")
    endif()
    set(product_test_inputs)
    get_property(targets DIRECTORY PROPERTY BUILDSYSTEM_TARGETS)
    foreach(target IN LISTS targets)
        softpc_check_build_target("${target}")
        get_target_property(kind "${target}" TYPE)
        if(kind STREQUAL "EXECUTABLE" AND NOT target STREQUAL "app-softpc-product")
            list(APPEND product_tests "$<TARGET_FILE:${target}>")
        endif()
        if(target MATCHES "app-softpc-test-")
            foreach(property IN ITEMS LINK_LIBRARIES INTERFACE_LINK_LIBRARIES LINK_OPTIONS INTERFACE_LINK_OPTIONS)
                get_property(links TARGET "${target}" PROPERTY "${property}")
                if(target STREQUAL "integration-app-softpc-test-package-smoke" AND property STREQUAL "LINK_LIBRARIES")
                    list(REMOVE_ITEM links user32)
                endif()
                lib_reject_native_links("${target}" "${links}")
            endforeach()
        endif()
        get_target_property(sources "${target}" SOURCES)
        foreach(source IN LISTS sources)
            softpc_check_build_source("${target}" "${source}")
            if(source MATCHES "^test/(app-softpc|integration/app-softpc)/.*\\.c$")
                list(APPEND product_test_inputs "${source}")
            endif()
        endforeach()
    endforeach()
    file(GLOB_RECURSE product_test_files RELATIVE "${SOFTPC_SOURCE_DIR}"
        "${SOFTPC_SOURCE_DIR}/test/app-softpc/*.c"
        "${SOFTPC_SOURCE_DIR}/test/app-softpc/*.h"
        "${SOFTPC_SOURCE_DIR}/test/integration/app-softpc/*.c")
    foreach(source IN LISTS product_test_files)
        softpc_check_build_source(test-owner "${source}")
    endforeach()
    list(FILTER product_test_files INCLUDE REGEX "[.]c$")
    list(REMOVE_DUPLICATES product_test_inputs)
    list(SORT product_test_inputs)
    list(SORT product_test_files)
    if(NOT product_test_inputs STREQUAL product_test_files)
        message(FATAL_ERROR "Build ownership: product tests are unregistered or missing")
    endif()
    file(GLOB expected RELATIVE "${SOFTPC_SOURCE_DIR}" "${SOFTPC_SOURCE_DIR}/src/app-softpc/machine/*.c")
    get_target_property(actual app-softpc-machine SOURCES)
    list(SORT expected)
    list(SORT actual)
    if(NOT actual STREQUAL expected)
        message(FATAL_ERROR "Build ownership: VM sources are missing or duplicated")
    endif()
endif()
