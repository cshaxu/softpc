# Preserve XP object order without the PIG harness, its variants or the unused NOP worker.
get_filename_component(SOFTPC_CCPU_SOURCE_DIR
    "${CMAKE_CURRENT_LIST_DIR}/../src/app-softpc/softpc.new/base/ccpu386" ABSOLUTE)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${SOFTPC_CCPU_SOURCE_DIR}/c-files")
file(STRINGS "${SOFTPC_CCPU_SOURCE_DIR}/c-files" SOFTPC_CCPU_SOURCES)
list(FILTER SOFTPC_CCPU_SOURCES EXCLUDE REGEX "^(p\\.|(ccpupig|c_getset|nop)\\.c$)")
list(TRANSFORM SOFTPC_CCPU_SOURCES PREPEND "${SOFTPC_CCPU_SOURCE_DIR}/")
