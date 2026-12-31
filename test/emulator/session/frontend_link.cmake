cmake_minimum_required(VERSION 3.23)

file(READ "${MAP}" link_map)
foreach(archive IN ITEMS lib-base lib-window lib-console lib-console-broker kvm-base kvm-console kvm-window kvm-session)
    if(NOT link_map MATCHES "lib${archive}[.]a[(]")
        message(FATAL_ERROR "Session front end did not link ${archive}")
    endif()
endforeach()
