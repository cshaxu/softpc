file(REAL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/build" cvid_build_root)
file(REAL_PATH "${CMAKE_CURRENT_BINARY_DIR}" cvid_binary)
cmake_path(IS_PREFIX cvid_build_root "${cvid_binary}" NORMALIZE in_build)
if(NOT in_build)
    message(FATAL_ERROR "C-VID build outputs must stay under build/")
endif()
set(cvid_input "${CMAKE_CURRENT_SOURCE_DIR}/src/mvdm-templates/new/cvidc")
set(cvid_output "${CMAKE_CURRENT_BINARY_DIR}/generated/cvidc")
if(CMAKE_CONFIGURATION_TYPES)
    set(cvid_output "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/generated/cvidc")
endif()
file(GLOB cvid_inputs CONFIGURE_DEPENDS "${cvid_input}/*")
file(GLOB cvid_units CONFIGURE_DEPENDS RELATIVE "${cvid_input}" "${cvid_input}/*.c.in")
list(LENGTH cvid_units count)
if(NOT count EQUAL 34)
    message(FATAL_ERROR "Expected 34 C-VID rule templates")
endif()
foreach(unit IN LISTS cvid_units)
    if(NOT unit MATCHES "^(sevid0([0-2][0-9]|30)|sinit01[123])[.]c[.]in$")
        message(FATAL_ERROR "Unexpected C-VID unit ${unit}")
    endif()
    get_filename_component(name "${unit}" NAME_WLE)
    list(APPEND SOFTPC_CVIDC_RULE_SOURCES "${cvid_output}/${name}")
endforeach()

# A removal can leave every surviving dependency older than the outputs.
file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/cvid-inputs.txt" CONTENT "${cvid_inputs}")
add_custom_command(OUTPUT ${SOFTPC_CVIDC_RULE_SOURCES}
    COMMAND "${CMAKE_COMMAND}" "-DINPUT=${cvid_input}" "-DOUTPUT=${cvid_output}"
        -P "${CMAKE_CURRENT_LIST_DIR}/MaterializeCvid.cmake"
    DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/cvid-inputs.txt" ${cvid_inputs} "${CMAKE_CURRENT_LIST_DIR}/MaterializeCvid.cmake"
        "${CMAKE_CURRENT_LIST_DIR}/mvdm-templates/render.cmake"
    COMMENT "Rendering C-VID rules" VERBATIM)
add_custom_target(cvid-sources DEPENDS ${SOFTPC_CVIDC_RULE_SOURCES})
