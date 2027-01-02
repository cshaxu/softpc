cmake_minimum_required(VERSION 3.23)
set(lib_test_diagnostic softpc_reject)
include("${CMAKE_CURRENT_LIST_DIR}/../../test/kvm/contracts.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/../../test/emulator/contracts.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/inward_component_boundaries.cmake")

function(softpc_expect_outward_rejection path contents owner dependency)
    softpc_outward("${owner}")
    softpc_verify("${owner} -> ${dependency}" softpc_check_inward_file "${path}" "${owner}" "${contents}")
endfunction()

softpc_verify("Foreign frontend" emulator_test_owner emulator/session "emulator_session_derive_presentation()")
softpc_verify("Foreign frontend" emulator_test_owner emulator/control "lib_console_broker_replace()")
softpc_verify("Foreign frontend" kvm_test_session "console_control")
softpc_verify("Missing frontend" kvm_test_session "/* kvm_session_route_for */ kvm_session_next_action()")
softpc_verify("only borrow" emulator_test_control emulator_control "struct emulator_control { lib_console_broker *broker }")
softpc_verify("single delivery" kvm_test_options kvm_session_options
    "struct kvm_session_options { kvm_base_component_delivery a, b }")
softpc_verify("leaf options" kvm_test_options kvm_base_component_options
    "struct kvm_base_component_options { kvm_types_input_sink sink }")
softpc_verify("Incomplete input origin" kvm_test_options kvm_types_input_origin "struct kvm_types_input_origin { lib_u64 identity }")
softpc_verify("source attribution" kvm_test_options kvm_types_input_event "struct kvm_types_input_event { kvm_types_input_source source }")
# Keep declaration separators out of softpc_verify's argument list.
function(softpc_check_sample name)
    if(name MATCHES "^kvm_")
        kvm_test_options("${name}" "struct ${name} { ${sample} };")
    else()
        emulator_test_control("${name}" "struct ${name} { ${sample} };")
    endif()
endfunction()

function(softpc_verify_fields expected name sample)
    softpc_verify("${expected}" softpc_check_sample "${name}")
endfunction()

softpc_verify_fields("" kvm_types_input_origin "lib_u64\nidentity ; kvm_types_input_source /* key */\tsource;")
foreach(bad IN ITEMS "lib_u64 identity_extra" "mylib_u64 identity" "lib_u64 identity2" "lib_u64 identity[2]")
    softpc_verify_fields("Incomplete input origin" kvm_types_input_origin "${bad}; kvm_types_input_source source;")
endforeach()
foreach(bad IN ITEMS "kvm_types_input_source source2" "kvm_types_input_source source_" "mykvm_types_input_source source")
    softpc_verify_fields("Incomplete input origin" kvm_types_input_origin "lib_u64 identity; ${bad};")
endforeach()
softpc_verify("Missing frontend struct" emulator_test_control emulator_control "mystruct emulator_control {}")
softpc_verify_fields("" emulator_control "int console_brokerage;")
softpc_verify_fields("" kvm_window_options "int mykvm_types_input_sink; int kvm_base_component_delivery2;")
softpc_verify_fields("" kvm_session_options "kvm_base_component_delivery\ndelivery; int kvm_types_input_sink_id;")
softpc_verify_fields("single delivery" kvm_session_options "mykvm_base_component_delivery delivery;")
softpc_verify_fields("single delivery" kvm_session_options "kvm_base_component_delivery delivery; kvm_base_component_delivery *other;")
softpc_verify_fields("" kvm_types_input_event "kvm_types_input_origin origin; int source_identity_count; int mykvm_types_input_source;")
foreach(bad IN ITEMS "kvm_types_input_origin origin_more;" "mykvm_types_input_origin origin;"
        "union { kvm_types_input_origin origin; } u;"
        "kvm_types_input_origin origin; union { lib_u64 source_identity; } u;"
        "kvm_types_input_origin origin; union { int a; } u; lib_u64 source_identity;"
        "kvm_types_input_origin origin; kvm_types_input_source source;")
    softpc_verify_fields("source attribution" kvm_types_input_event "${bad}")
endforeach()

softpc_outward(lib)
softpc_verify("" softpc_check_inward_file src/lib/probe.h lib "/* guest native_value */ lib_machine_id")
softpc_verify("Library identifier" softpc_check_inward_file src/lib/probe.h lib "lib_native_value")
softpc_verify("execution terminology" softpc_check_inward_file src/lib/probe.h lib "int Machine")
softpc_verify("execution terminology" softpc_check_inward_file src/lib/README.md lib "See `vm`")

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
