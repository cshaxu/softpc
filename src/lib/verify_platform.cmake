# Reuse the layout verifier's C tokens and component-relative paths.
function(check_platform_owner path local_source code)
    if(NOT local_source MATCHES "^(win32|linux)/")
        if(code MATCHES "(^|[^a-zA-Z0-9_])(lib_(win32|linux)_|LIB_(WIN32|LINUX)_|_WIN32|__linux__)")
            shared_reject("Native vocabulary in portable Lib code: ${path}")
        endif()
        return()
    endif()
    if((local_source MATCHES "^win32/" AND code MATCHES "lib_linux_|LIB_LINUX_") OR
       (local_source MATCHES "^linux/" AND code MATCHES "lib_win32_|LIB_WIN32_"))
        shared_reject("Wrong native provider: ${path}")
    endif()

    # Match protocol families even in new platform files and private headers.
    set(root_only "KVM_WINDOW_CONTENT_|KVM_HOTKEY_|KVM_EVENT_HOTKEY|AUDIO_PCM_STREAM_CONTROL_|LIB_STORAGE_MEDIUM_")
    list(APPEND root_only "lib_audio_midi_output_|audio_midi_short_pack|audio_midi_sysex_validate")
    list(APPEND root_only "lib_audio_pcm_stream_[a-z_]+[ \t\r\n]*[(]|audio_pcm_stream_platform_set_gain")
    list(APPEND root_only "LIB_CONSOLE_EVENT_|lib_console_deliver_event|restore_cooked_request")
    list(APPEND root_only "lib_console_set_event_sink|kvm_console_worker_(start|join)")
    list(JOIN root_only "|" policy)
    if(code MATCHES "(^|[^A-Za-z0-9_])(${policy})")
        shared_reject("Service policy in native provider: ${path}: ${CMAKE_MATCH_2}")
    endif()
endfunction()
