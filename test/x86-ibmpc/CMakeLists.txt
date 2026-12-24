cmake_minimum_required(VERSION 3.23)
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(shared-test-x86-ibmpc LANGUAGES C)
    enable_testing()
endif()
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()
get_filename_component(CORPUS_ROOT "${CMAKE_CURRENT_LIST_DIR}/../../src/x86-ibmpc" ABSOLUTE)
if(NOT TARGET x86-ibmpc-product)
    add_subdirectory("${CORPUS_ROOT}" "${CMAKE_CURRENT_BINARY_DIR}/x86-ibmpc")
endif()
include("${CMAKE_CURRENT_LIST_DIR}/../lib/support/register.cmake")

add_test(NAME x86-ibmpc.test-boundaries COMMAND "${CMAKE_COMMAND}"
    "-DTEST_ROOT=${CMAKE_CURRENT_SOURCE_DIR}" "-DTEST_LAYER=x86-ibmpc"
    "-DTEST_SOURCE_ROOT=${CORPUS_ROOT}"
    -P "${CMAKE_CURRENT_LIST_DIR}/../lib/support/verify_test_boundaries.cmake")
set_tests_properties(x86-ibmpc.test-boundaries PROPERTIES LABELS "unit;x86-ibmpc" TIMEOUT 30)
set(SHARED_X86_IBMPC_TEST_TARGETS)

shared_register_test(x86-ibmpc product/keyboard x86-ibmpc-product-keyboard)
shared_register_test(x86-ibmpc product/debug_result x86-ibmpc-product-command)
shared_register_test(x86-ibmpc product/entry x86-ibmpc-product-entry)
shared_register_test(x86-ibmpc product/command x86-ibmpc-product-command)

add_test(NAME x86-ibmpc.corpus COMMAND "${CMAKE_COMMAND}"
    "-DCORPUS_ROOT=${CORPUS_ROOT}" -P "${CORPUS_ROOT}/verify_corpus.cmake")
set_tests_properties(x86-ibmpc.corpus PROPERTIES LABELS "unit;x86-ibmpc" TIMEOUT 30)
add_test(NAME x86-ibmpc.corpus-negative COMMAND "${CMAKE_COMMAND}"
    "-DCORPUS_ROOT=${CORPUS_ROOT}" "-DPROBE_ROOT=${CMAKE_CURRENT_BINARY_DIR}/corpus-negative"
    "-Dcompiler=${CMAKE_C_COMPILER}" -P "${CMAKE_CURRENT_LIST_DIR}/verify_negative.cmake")
set_tests_properties(x86-ibmpc.corpus-negative PROPERTIES LABELS "unit;x86-ibmpc" TIMEOUT 30)
add_test(NAME x86-ibmpc.test-manifest COMMAND "${CMAKE_COMMAND}"
    "-DTEST_ROOT=${CMAKE_CURRENT_SOURCE_DIR}"
    -P "${CMAKE_CURRENT_LIST_DIR}/../lib/support/verify_manifest.cmake")
set_tests_properties(x86-ibmpc.test-manifest PROPERTIES LABELS "unit;x86-ibmpc" TIMEOUT 30)
add_test(NAME x86-ibmpc.test-types-boundary COMMAND "${CMAKE_COMMAND}"
    "-DTEST_ROOTS=${CMAKE_CURRENT_SOURCE_DIR}"
    -P "${CMAKE_CURRENT_LIST_DIR}/../lib/support/verify_types_boundary.cmake")
set_tests_properties(x86-ibmpc.test-types-boundary PROPERTIES LABELS "unit;x86-ibmpc" TIMEOUT 30)
add_test(NAME x86-ibmpc.manifest COMMAND "${CMAKE_COMMAND}"
    "-DCORPUS_ROOT=${CORPUS_ROOT}"
    -P "${CORPUS_ROOT}/verify_manifest.cmake")
set_tests_properties(x86-ibmpc.manifest PROPERTIES LABELS "unit;x86-ibmpc" TIMEOUT 30)
include("${CMAKE_CURRENT_LIST_DIR}/../lib/support/verify_links.cmake")
set(providers ${library_components})
foreach(package IN ITEMS kvm emulator x86-debug)
    include("${shared_sources}/${package}/component_dependencies.cmake")
    foreach(component IN LISTS components)
        list(APPEND providers "${package}-${component}")
    endforeach()
endforeach()
include("${CORPUS_ROOT}/component_dependencies.cmake")

function(x86-ibmpc_check_unit_links target)
    set(leaves ${providers} x86-ibmpc-product x86-ibmpc-product-entry
        x86-ibmpc-product-command x86-ibmpc-product-keyboard)
    shared_unit_links(x86-ibmpc "${target}" "${components}" "x86-ibmpc-" "${leaves}")
    foreach(real IN LISTS unit_links)
        if(real IN_LIST library_components)
            set(provider "lib/${real}")
        elseif(real IN_LIST providers)
            string(REGEX REPLACE "^(x86-debug|emulator|kvm)-" "\\1/" provider "${real}")
        else()
            continue()
        endif()
        foreach(owner IN LISTS unit_owners)
            check_edge("${owner}" "${provider}")
        endforeach()
    endforeach()
endfunction()
shared_verify_test_registration(x86-ibmpc)

add_custom_target(shared-x86-ibmpc-tests DEPENDS ${SHARED_X86_IBMPC_TEST_TARGETS})
