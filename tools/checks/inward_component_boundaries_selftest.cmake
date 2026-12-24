cmake_minimum_required(VERSION 3.23)

if(NOT DEFINED SOFTPC_SOURCE_DIR OR NOT DEFINED SELF_TEST_ROOT)
    message(FATAL_ERROR "SOFTPC_SOURCE_DIR and SELF_TEST_ROOT are required")
endif()

file(REMOVE_RECURSE "${SELF_TEST_ROOT}")
foreach(component IN ITEMS lib kvm emulator x86-debug ibmpc-product app-utils app-softpc)
    file(MAKE_DIRECTORY "${SELF_TEST_ROOT}/src/${component}")
    file(MAKE_DIRECTORY "${SELF_TEST_ROOT}/test/${component}")
endforeach()
include("${CMAKE_CURRENT_LIST_DIR}/fixture_check.cmake")

function(expect_outward_rejection path contents owner dependency)
    file(WRITE "${SELF_TEST_ROOT}/${path}" "${contents}\n")
    check_fixture(inward_component_boundaries "${SELF_TEST_ROOT}" "${owner} ->[ \r\n]+${dependency}")
    file(REMOVE "${SELF_TEST_ROOT}/${path}")
endfunction()

file(WRITE "${SELF_TEST_ROOT}/src/app-utils/legal.h" "#include <emulator/session/session_interface.h>")
check_fixture(inward_component_boundaries "${SELF_TEST_ROOT}" pass)
expect_outward_rejection(src/app-utils/probe.h
    "#include <ibmpc-product/entry_interface.h>" app-utils ibmpc-product)
expect_outward_rejection(test/ibmpc-product/probe.c
    "#include <App-Utils\\ini_interface.h>" ibmpc-product app-utils)
expect_outward_rejection(src/x86-debug/CMakeLists.txt
    "target_link_libraries(probe PRIVATE \"app-utils\")" x86-debug app-utils)
expect_outward_rejection(test/app-utils/CMakeLists.txt
    "target_link_libraries(probe PRIVATE x86-debug-product)" app-utils x86-debug)
expect_outward_rejection(test/emulator/CMakeLists.txt
    "target_link_libraries(probe PRIVATE app-utils)" emulator app-utils)

expect_outward_rejection(src/x86-debug/CMakeLists.txt
    "target_link_libraries(probe PRIVATE ibmpc-product)" x86-debug ibmpc-product)
expect_outward_rejection(src/lib/probe.h
    "#include \"ibmpc-product/entry_interface.h\"" lib ibmpc-product)
expect_outward_rejection(test/emulator/README.md
    "See src/x86-debug for details." emulator x86-debug)
expect_outward_rejection(src/x86-debug/CMakeLists.txt
    "target_link_libraries(x86-debug-probe PRIVATE softpc-vm)" x86-debug app-softpc)

expect_outward_rejection(src/lib/probe.h
    "#include \"kvm/types/event_interface.h\"" lib kvm)
expect_outward_rejection(test/kvm/CMakeLists.txt
    "target_link_libraries(probe PRIVATE emulator-session)" kvm emulator)

foreach(script IN ITEMS register test_boundaries_selftest)
    expect_outward_rejection(test/lib/support/${script}.cmake
        "target_link_libraries(probe PRIVATE emulator-machine)" lib emulator)
endforeach()

file(REMOVE_RECURSE "${SELF_TEST_ROOT}")
message(STATUS "Component inward-boundary negative coverage: OK")
