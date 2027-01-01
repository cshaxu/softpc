cmake_minimum_required(VERSION 3.23)
include("${CMAKE_CURRENT_LIST_DIR}/inward_component_boundaries.cmake")

function(softpc_expect_outward_rejection path contents owner dependency)
    softpc_outward("${owner}")
    softpc_verify("${owner} -> ${dependency}" softpc_check_inward_file "${path}" "${owner}" "${contents}")
endfunction()

softpc_outward(emulator)
softpc_verify("" softpc_check_inward_file src/emulator/legal.h emulator "#include <lib/storage/file_interface.h>")
softpc_outward(app-softpc)
softpc_verify("" softpc_check_inward_file src/app-softpc/CMakeLists.txt app-softpc
    "target_link_libraries(probe PRIVATE lib-ini emulator-snapshot)")

softpc_expect_outward_rejection(test/lib/support/CMakeLists.txt
    "target_link_libraries(probe PRIVATE x86-debug-product)" lib x86-debug)

softpc_expect_outward_rejection(src/emulator/snapshot/probe.h
    "#include <ibmpc-product/entry_interface.h>" emulator ibmpc-product)
softpc_expect_outward_rejection(test/ibmpc-product/probe.c
    "#include <App-SoftPC\\product\\config_interface.h>" ibmpc-product app-softpc)
softpc_expect_outward_rejection(src/x86-debug/CMakeLists.txt
    "target_link_libraries(probe PRIVATE \"app-softpc\")" x86-debug app-softpc)
softpc_expect_outward_rejection(test/emulator/CMakeLists.txt
    "target_link_libraries(probe PRIVATE x86-debug-product)" emulator x86-debug)
softpc_expect_outward_rejection(test/emulator/CMakeLists.txt
    "target_link_libraries(probe PRIVATE app-softpc)" emulator app-softpc)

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

softpc_expect_outward_rejection(src/exe-nxvm/probe.c
    "#include <ibmpc-product/entry_interface.h>" exe-nxvm ibmpc-product)
softpc_expect_outward_rejection(test/exe-nxvm/CMakeLists.txt
    "target_link_libraries(probe PRIVATE x86-debug-product)" exe-nxvm x86-debug)
softpc_expect_outward_rejection(src/ibmpc-product/probe.c
    "#include <exe-nxvm/config_interface.h>" ibmpc-product exe-nxvm)
foreach(script IN ITEMS register policies verify_links verify_names)
    softpc_expect_outward_rejection(test/lib/support/${script}.cmake
        "target_link_libraries(probe PRIVATE emulator-machine)" lib emulator)
endforeach()

message(STATUS "Component inward-boundary negative coverage: OK")
