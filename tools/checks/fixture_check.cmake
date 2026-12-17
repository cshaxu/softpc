# A failing probe must report the expected contract, not just a nonzero exit.
function(check_fixture script root expected)
    set(verifier "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/${script}.cmake")
    if(expected STREQUAL "pass")
        set(SOFTPC_SOURCE_DIR "${root}")
        include("${verifier}")
        return()
    endif()
    execute_process(COMMAND "${CMAKE_COMMAND}" "-DSOFTPC_SOURCE_DIR=${root}" -P "${verifier}"
        RESULT_VARIABLE result OUTPUT_VARIABLE output ERROR_VARIABLE error)
    if(result STREQUAL "0" OR NOT "${output}${error}" MATCHES "${expected}")
        message(FATAL_ERROR "${script} expected ${expected}: ${output}${error}")
    endif()
endfunction()
