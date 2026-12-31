cmake_minimum_required(VERSION 3.23)

if(NOT DEFINED SOFTPC_SOURCE_DIR OR NOT DEFINED SELF_TEST_ROOT)
    message(FATAL_ERROR "SOFTPC_SOURCE_DIR and SELF_TEST_ROOT are required")
endif()

file(REMOVE_RECURSE "${SELF_TEST_ROOT}")
foreach(component IN ITEMS lib kvm emulator x86-debug ibmpc-product exe-nxvm app-softpc)
    file(MAKE_DIRECTORY "${SELF_TEST_ROOT}/src/${component}")
    file(MAKE_DIRECTORY "${SELF_TEST_ROOT}/test/${component}")
endforeach()
include("${CMAKE_CURRENT_LIST_DIR}/fixture_check.cmake")

function(softpc_expect_outward_rejection path contents owner dependency)
    file(WRITE "${SELF_TEST_ROOT}/${path}" "${contents}\n")
    softpc_check_fixture(inward_component_boundaries "${SELF_TEST_ROOT}" "${owner} ->[ \r\n]+${dependency}")
    file(REMOVE "${SELF_TEST_ROOT}/${path}")
endfunction()

softpc_expect_outward_rejection(test/lib/support/CMakeLists.txt
    "target_link_libraries(probe PRIVATE x86-debug-product)" lib x86-debug)

file(WRITE "${SELF_TEST_ROOT}/src/emulator/legal.h" "#include <lib/storage/file_interface.h>")
file(WRITE "${SELF_TEST_ROOT}/src/app-softpc/CMakeLists.txt" "target_link_libraries(probe PRIVATE lib-ini emulator-snapshot)")
softpc_check_fixture(inward_component_boundaries "${SELF_TEST_ROOT}" pass)
foreach(tree IN ITEMS src test)
    file(MAKE_DIRECTORY "${SELF_TEST_ROOT}/${tree}/app-utils")
    softpc_check_fixture(inward_component_boundaries "${SELF_TEST_ROOT}" "Retired package: ${tree}/app-utils")
    file(REMOVE_RECURSE "${SELF_TEST_ROOT}/${tree}/app-utils")
endforeach()
softpc_expect_outward_rejection(src/emulator/snapshot/probe.h
    "#include <ibmpc-product/entry_interface.h>" emulator ibmpc-product)
softpc_expect_outward_rejection(test/ibmpc-product/probe.c
    "#include <App-Utils\\ini_interface.h>" ibmpc-product app-utils)
softpc_expect_outward_rejection(src/x86-debug/CMakeLists.txt
    "target_link_libraries(probe PRIVATE \"app-utils\")" x86-debug app-utils)
softpc_expect_outward_rejection(test/emulator/CMakeLists.txt
    "target_link_libraries(probe PRIVATE x86-debug-product)" emulator x86-debug)
softpc_expect_outward_rejection(test/emulator/CMakeLists.txt
    "target_link_libraries(probe PRIVATE app-utils)" emulator app-utils)

softpc_expect_outward_rejection(src/x86-debug/CMakeLists.txt
    "target_link_libraries(probe PRIVATE ibmpc-product)" x86-debug ibmpc-product)
softpc_expect_outward_rejection(src/lib/probe.h
    "#include \"ibmpc-product/entry_interface.h\"" lib ibmpc-product)
softpc_expect_outward_rejection(test/emulator/README.md
    "See src/x86-debug for details." emulator x86-debug)
softpc_expect_outward_rejection(src/x86-debug/CMakeLists.txt
    "target_link_libraries(x86-debug-probe PRIVATE app-softpc-machine)" x86-debug app-softpc)

softpc_expect_outward_rejection(src/lib/probe.h
    "#include \"kvm/types/event_interface.h\"" lib kvm)
softpc_expect_outward_rejection(test/kvm/CMakeLists.txt
    "target_link_libraries(probe PRIVATE emulator-session)" kvm emulator)
softpc_expect_outward_rejection(test/lib/ini/CMakeLists.txt
    "target_link_libraries(probe PRIVATE emulator-snapshot)" lib emulator)
softpc_expect_outward_rejection(src/app-softpc/product/config.c
    "#include <app-utils/ini_interface.h>" app-softpc app-utils)

softpc_expect_outward_rejection(src/exe-nxvm/probe.c
    "#include <ibmpc-product/entry_interface.h>" exe-nxvm ibmpc-product)
softpc_expect_outward_rejection(test/exe-nxvm/CMakeLists.txt
    "target_link_libraries(probe PRIVATE x86-debug-product)" exe-nxvm x86-debug)
softpc_expect_outward_rejection(src/ibmpc-product/probe.c
    "#include <exe-nxvm/config_interface.h>" ibmpc-product exe-nxvm)
foreach(script IN ITEMS register test_boundaries_selftest names_selftest verify_names)
    softpc_expect_outward_rejection(test/lib/support/${script}.cmake
        "target_link_libraries(probe PRIVATE emulator-machine)" lib emulator)
endforeach()

file(REMOVE_RECURSE "${SELF_TEST_ROOT}")
message(STATUS "Component inward-boundary negative coverage: OK")
