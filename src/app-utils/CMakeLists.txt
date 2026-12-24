cmake_minimum_required(VERSION 3.23)
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(app-utils LANGUAGES NONE)
endif()

# Verify the package even in a source-only import.
include("${CMAKE_CURRENT_LIST_DIR}/verify_corpus.cmake")
