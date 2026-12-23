add_library(emulator-kvm kvm.c)
target_include_directories(emulator-kvm PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../..)
target_link_libraries(emulator-kvm PUBLIC console kvm-types kvm-base PRIVATE kvm-window kvm-console)
