# Repository contract between the imported host, input and presentation owners.
macro(softpc_frontend_input path name)
    set(frontend_${path} ${name})
    list(APPEND frontend_inputs ${name})
endmacro()
softpc_frontend_input(kvm/window/worker.c window_worker)
softpc_frontend_input(lib/window/win32/component.c native_window_source)
softpc_frontend_input(kvm/console/worker.c console_frontend)
softpc_frontend_input(lib/console-broker/console_interface.h broker_header)
softpc_frontend_input(lib/console-broker/console.c broker_source)

function(softpc_check_frontend)
    foreach(input IN LISTS frontend_inputs)
        if(NOT DEFINED ${input})
            message(FATAL_ERROR "Missing frontend input: ${input}")
        endif()
    endforeach()
    foreach(broker_body IN ITEMS broker_header broker_source)
        if(${broker_body} MATCHES "${id_start}(lib_)?console_broker_cooked(_|${id_end})")
            message(FATAL_ERROR "Console broker retains monitor-specific ownership")
        endif()
    endforeach()

    # Presentation is deliberately a DIB consumer.  Controller planes and DAC
    # interpretation stay in the original nt_cga/nt_ega/nt_vga renderer path.
    string(TOLOWER "${native_window_source}" normalized_window_frontend)
    if(normalized_window_frontend MATCHES "${id_start}(ega_planes|dac)${id_end}")
        message(FATAL_ERROR "Standalone window bypasses the original SoftPC renderer")
    endif()

    string(TOLOWER "${native_window_source}${window_worker}${console_frontend}" normalized_frontends)
    if(normalized_frontends MATCHES "${id_start}(host_key_(down|up)|mouse_send)${id_end}")
        message(FATAL_ERROR "Standalone frontend bypasses original SoftPC input controllers")
    endif()

    # Runtime owns every machine pointer.  Both display frontends are mailbox
    # clients: they may enqueue host records and copy published frames only.
    if(normalized_frontends MATCHES "${id_start}host_machine_")
        message(FATAL_ERROR "Standalone frontend directly accesses the machine")
    endif()
endfunction()
