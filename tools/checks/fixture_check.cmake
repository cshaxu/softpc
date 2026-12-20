include("${CMAKE_CURRENT_LIST_DIR}/../../test/lib/support/verify_diagnostic.cmake")

function(check_fixture script SOFTPC_SOURCE_DIR expected)
    if(expected STREQUAL "pass")
        set(expected "")
    endif()
    shared_verify("${expected}" include "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/${script}.cmake")
endfunction()
