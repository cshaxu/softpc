include("${CMAKE_CURRENT_LIST_DIR}/../../src/lib/verify_diagnostic.cmake")
# One compiled VM source owner, independent of static archive extraction order.
function(softpc_check_build_source target source)
    if(source MATCHES "^[$]<TARGET_OBJECTS:(softpc-[A-Za-z0-9_-]+)>$")
        if(NOT CMAKE_SCRIPT_MODE_FILE)
            get_target_property(kind "${CMAKE_MATCH_1}" TYPE)
            if(NOT kind STREQUAL "OBJECT_LIBRARY")
                shared_reject("Build ownership: expected object library in ${source}")
            endif()
        endif()
        return()
    elseif(source STREQUAL "$<FILTER:$<TARGET_OBJECTS:softpc-machine-devices>,INCLUDE,/nt_keycd[.]c[.]>" OR
           source STREQUAL "$<FILTER:$<TARGET_OBJECTS:softpc-machine-devices>,INCLUDE,/nt_sound[.]c[.]>")
        return()
    elseif(source MATCHES "[$]<")
        shared_reject("Build ownership: unverified source expression ${source}")
        return()
    endif()
    string(REPLACE "\\" "/" source "${source}")
    cmake_path(ABSOLUTE_PATH source BASE_DIRECTORY "${SOFTPC_SOURCE_DIR}" NORMALIZE OUTPUT_VARIABLE path)
    file(RELATIVE_PATH path "${SOFTPC_SOURCE_DIR}" "${path}")
    string(TOLOWER "${path}" path)
    if(path MATCHES "^test/app-softpc/(.+)/[^/]+[.][ch]$")
        if(NOT IS_DIRECTORY "${SOFTPC_SOURCE_DIR}/src/app-softpc/${CMAKE_MATCH_1}")
            shared_reject("Build ownership: test directory has no source owner: ${path}")
        endif()
    endif()
    if(path MATCHES "^src/(lib|kvm|emulator|x86-debug|ibmpc-product|app-utils)/" OR
       path MATCHES "^test/(lib/ini|emulator/snapshot|app-utils)/" OR
       (path MATCHES "^src/app-softpc/machine/" AND NOT target STREQUAL "softpc-vm") OR
       (target STREQUAL "softpc-vm" AND NOT path MATCHES "^src/app-softpc/machine/") OR
       (target STREQUAL "softpcvm" AND NOT path MATCHES "^src/app-softpc/product/"))
        shared_reject("Build ownership: ${target} compiles ${path}")
    endif()
endfunction()

if(CMAKE_SCRIPT_MODE_FILE AND DEFINED CASE_TARGET)
    softpc_check_build_source("${CASE_TARGET}" "${CASE_SOURCE}")
elseif(CMAKE_SCRIPT_MODE_FILE)
    include("${CMAKE_CURRENT_LIST_DIR}/../../test/lib/support/verify_diagnostic.cmake")
    foreach(sample IN ITEMS "softpc-vm|src/app-softpc/machine/driver.c|0"
        "softpcvm|src/app-softpc/product/composed_machine.c|0" "probe|test/app-softpc/machine/machine_smoke.c|0"
        "softpcvm|src/app-softpc/machine/driver.c|1" "probe|src/app-softpc/machine/debug.c|1"
        "softpc-runtime-smoke|src/emulator/session/event_queue.c|1"
        "helper|src/kvm/session/session.c|1" "helper|src/Lib/storage/medium.c|1"
        "helper|src/x86-debug/product/debug.c|1" "helper|src/ibmpc-product/hotkey.c|1"
        "helper|src/app-softpc/../App-Utils/ini.c|1" "probe|test/lib/ini/ini.c|1"
        "helper|src/app-softpc/../Lib/ini/ini.c|1" "probe|test/emulator/snapshot/snapshot.c|1"
        "helper|$<$<CONFIG:Release>:src/emulator/session/event_queue.c>|1"
        "helper|$<TARGET_OBJECTS:softpc-entry>|0"
        "helper|$<FILTER:$<TARGET_OBJECTS:softpc-machine-devices>,INCLUDE,/nt_sound[.]c[.]>|0"
        "helper|$<TARGET_OBJECTS:window>|1"
        "softpc-machine|src/app-softpc/machine/input.c|1" "softpc-vm|src/app-softpc/compat/platform.c|1"
        "softpcvm|src/app-softpc/product/../core/compat/platform.c|1"
        "probe|test/app-softpc/unit/machine/probe.c|1"
        "probe|test/app-softpc/unknown/probe.c|1"
        "probe|test/app-softpc/softpc.new/base/ccpu386/probe.c|0")
        string(REPLACE "|" ";" parts "${sample}")
        list(GET parts 0 target)
        list(GET parts 1 source)
        list(GET parts 2 failure)
        set(expected "")
        if(failure)
            set(expected "Build ownership:")
        endif()
        shared_verify("${expected}" softpc_check_build_source "${target}" "${source}")
    endforeach()
else()
    get_target_property(machine_profile softpc-machine INTERFACE_COMPILE_DEFINITIONS)
    if(NOT "SOFTPC_STANDALONE=1" IN_LIST machine_profile)
        message(FATAL_ERROR "Build ownership: machine consumers lack the standalone profile")
    endif()
    set(product_test_inputs)
    get_property(targets DIRECTORY PROPERTY BUILDSYSTEM_TARGETS)
    foreach(target IN LISTS targets)
        get_target_property(kind "${target}" TYPE)
        if(kind STREQUAL "EXECUTABLE" AND NOT target STREQUAL "softpcvm")
            list(APPEND product_tests "$<TARGET_FILE:${target}>")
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
    get_target_property(actual softpc-vm SOURCES)
    list(SORT expected)
    list(SORT actual)
    if(NOT actual STREQUAL expected)
        message(FATAL_ERROR "Build ownership: VM sources are missing or duplicated")
    endif()
endif()
