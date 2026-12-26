cmake_minimum_required(VERSION 3.23)

function(emulator_test_check_assertions relative includes source)
    if(relative MATCHES "^session/")
        lib_c_tokens(tokens "${source}")
        if(tokens MATCHES "(^|[^A-Za-z0-9_])lib_test_assert[ \t\r\n]*[(][ \t\r\n]*kvm_session_handle_hotkey[ \t\r\n]*[(]")
            lib_reject("Direct hotkey assertions belong to KVM Session: ${relative}")
        endif()
    endif()
endfunction()

include("${CMAKE_CURRENT_LIST_DIR}/../lib/support/verify_test_boundaries.cmake")
