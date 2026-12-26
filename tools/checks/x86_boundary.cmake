find_program(boundary_node NAMES node REQUIRED)
if(NOT DEFINED COMPILATION_DATABASE)
    set(COMPILATION_DATABASE "${SOFTPC_SOURCE_DIR}/compile_commands.json")
endif()
execute_process(COMMAND "${boundary_node}" "${CMAKE_CURRENT_LIST_DIR}/x86_boundary.mjs"
    "${SOFTPC_SOURCE_DIR}" "${COMPILATION_DATABASE}" "${BOUNDARY_CONFIGURATION}" COMMAND_ERROR_IS_FATAL ANY)
