cmake_minimum_required(VERSION 3.23)
file(STRINGS "${CMAKE_CURRENT_LIST_DIR}/../layers.txt" scopes)
set(first "$ENV{SOFTPC_FROM}")
foreach(row IN LISTS scopes)
    separate_arguments(group UNIX_COMMAND "${row}")
    list(GET group 0 owner)
    list(APPEND owners "${owner}")
    if(owner STREQUAL first)
        set(selected ${group})
    endif()
endforeach()
if(NOT selected)
    message(FATAL_ERROR "Unknown starting layer: ${first}")
endif()

# Only the selected owners may differ. Root tools and unowned build inputs
# require global qualification, even when all inner archives are current.
set(paths CMakeLists.txt CMakePresets.json tools cmake src test
    ":(exclude)test/integration/dll-softpc" ":(exclude)test/integration/exe-nxvm")
foreach(owner IN LISTS owners)
    if(owner IN_LIST selected)
        list(APPEND paths ":(exclude)src/${owner}" ":(exclude)test/${owner}")
    elseif(owner STREQUAL "exe-nxvm")
        # Both release images refresh their timestamps in every product build.
        list(APPEND targets exe-nxvm-config exe-nxvm-product exe-nxvm-storage)
    else()
        list(APPEND targets "src/${owner}/all")
    endif()
endforeach()
if(NOT targets)
    return()
endif()
execute_process(COMMAND git -C "${ROOT}" status --porcelain --no-renames --untracked-files=all
    -- ${paths} OUTPUT_VARIABLE changes COMMAND_ERROR_IS_FATAL ANY)
if(changes)
    message(FATAL_ERROR "Changes outside selected layers. Start earlier or use global qualification:\n${changes}")
endif()

# Configuration has just run. Skip the always-dirty glob regeneration only.
set(probe "$ENV{RUN_DIR}/plan.ninja")
file(WRITE "${probe}" "include build.ninja\n")
execute_process(COMMAND "${NINJA}" -f "${probe}" -n ${targets}
    OUTPUT_VARIABLE plan OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)
if(NOT plan STREQUAL "ninja: no work to do.")
    message(FATAL_ERROR "Prepare inner products before starting from ${first}:\n${plan}")
endif()
message(STATUS "Reuse ${targets}")
