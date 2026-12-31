add_executable(exe-nxvm-test-config config.c)
target_link_libraries(exe-nxvm-test-config PRIVATE exe-nxvm-config)
target_link_options(exe-nxvm-test-config PRIVATE -Wl,--wrap=fprintf)
add_test(NAME exe-nxvm.config COMMAND exe-nxvm-test-config)
set_tests_properties(exe-nxvm.config PROPERTIES LABELS "exe-nxvm;unit" TIMEOUT 30)

add_executable(exe-nxvm-test-presentation presentation.c)
target_link_libraries(exe-nxvm-test-presentation PRIVATE exe-nxvm-product)
add_test(NAME exe-nxvm.presentation COMMAND exe-nxvm-test-presentation)
set_tests_properties(exe-nxvm.presentation PROPERTIES LABELS "exe-nxvm;unit" TIMEOUT 30)

foreach(tree IN ITEMS src test)
    set(name exe-nxvm.manifest)
    if(tree STREQUAL "test")
        set(name exe-nxvm.test-manifest)
    endif()
    add_test(NAME ${name} COMMAND "${CMAKE_COMMAND}"
        "-DTEST_ROOT=${CMAKE_CURRENT_SOURCE_DIR}/../../${tree}/exe-nxvm"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/../lib/support/verify_manifest.cmake")
    set_tests_properties(${name} PROPERTIES LABELS "exe-nxvm;unit" TIMEOUT 30)
endforeach()

add_test(NAME exe-nxvm.services COMMAND "${CMAKE_COMMAND}"
    "-DIMAGE=$<TARGET_FILE:exe-nxvm>" "-DOBJDUMP=${CMAKE_OBJDUMP}" "-DWIDTH=${repository_width}"
    -P "${CMAKE_CURRENT_SOURCE_DIR}/verify_services.cmake")
set_tests_properties(exe-nxvm.services PROPERTIES LABELS "exe-nxvm;unit" TIMEOUT 30)
