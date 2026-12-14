# Called by the shared C/H scanners. Only the Lib caller can exempt scalar.h.
function(check_fixed_scalars path source)
    set(raw "(^|[^A-Za-z0-9_])(u?int([0-9]+|_least[0-9]+|_fast[0-9]+|ptr|max)_t)([^A-Za-z0-9_]|$)")
    if(source MATCHES "${raw}")
        # Match literals and comments together so a quoted // cannot hide code.
        string(REGEX REPLACE "\"([^\"\\\\]|\\\\.)*\"|'([^'\\\\]|\\\\.)*'|//[^\n]*|/\\*([^*]|\\*+[^*/])*\\*+/"
            " " tokens "${source}")
        if(tokens MATCHES "${raw}")
            message(FATAL_ERROR "Raw scalar ${CMAKE_MATCH_2} outside lib/types/scalar.h in ${path}")
        endif()
    endif()
endfunction()
