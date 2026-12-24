set(fixture "${CMAKE_CURRENT_BINARY_DIR}/lib-types-base-convergence-fixture")
file(REMOVE_RECURSE "${fixture}")
file(MAKE_DIRECTORY "${fixture}/src/app-softpc/product"
    "${fixture}/src/app-softpc/softpc.new")
file(WRITE "${fixture}/src/app-softpc/product/legal.c"
    "#include \"lib/types/scalar_interface.h\"\nvoid f(void) { lib_u32 n = 0u; (void)n; }\n")
include("${CMAKE_CURRENT_LIST_DIR}/fixture_check.cmake")
softpc_check_fixture(lib_types_base_convergence "${fixture}" pass)
set(bypass "${fixture}/src/app-softpc/product/illegal.c")
file(WRITE "${bypass}" "#include <string.h>\nvoid f(void) { (void)strlen(\"x\"); }\n")
softpc_check_fixture(lib_types_base_convergence "${fixture}" "Lib Types convergence")
file(RENAME "${bypass}" "${fixture}/src/app-softpc/softpc.new/legacy.c")
softpc_check_fixture(lib_types_base_convergence "${fixture}" pass)
file(REMOVE_RECURSE "${fixture}")
