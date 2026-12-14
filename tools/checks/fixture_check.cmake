# A failing probe must report the expected contract, not just a nonzero exit.
function(check_fixture script root expected)
    execute_process(COMMAND "${CMAKE_COMMAND}" "-DSOFTPC_SOURCE_DIR=${root}"
        -P "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/${script}.cmake"
        RESULT_VARIABLE result OUTPUT_VARIABLE output ERROR_VARIABLE error)
    if(expected STREQUAL "pass")
        if(NOT result STREQUAL "0")
            message(FATAL_ERROR "${script} rejected valid fixture: ${output}${error}")
        endif()
    elseif(result STREQUAL "0" OR NOT "${output}${error}" MATCHES "${expected}")
        message(FATAL_ERROR "${script} expected ${expected}: ${output}${error}")
    endif()
endfunction()
