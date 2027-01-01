include("${CMAKE_CURRENT_LIST_DIR}/Headless-Run.cmake")
execute_process(COMMAND "${supervisor}" --tray=false --timeout 90s --
    "${LAUNCHER}" "${PROGRAM}" RESULT_VARIABLE result)
if(NOT result STREQUAL "0")
    message(FATAL_ERROR "Native package test failed: ${result}")
endif()
