# M9 T106 S36 compile and link census

The [source ledger](m9-t106-s36-build-reuse.tsv) covers the Release x86
cached test preset at 5afc8de0. Each row names a repository source or a
generated translation unit relative to the build tree. Counts are per
source. Owners are CMake targets. Consumer IDs below identify each EXE
that directly uses an object or extracts it from a project archive.
Repeated libraries are listed once per name in the last column.

## Method and reconciliation

Match compile_commands.json outputs to Ninja all commands, existing objects
and Ninja log entries. Compare commands after slash normalization and
removal of output paths. Count distinct SHA-256 values of object files.
For repeated C sources replay the original compiler flags with GCC -E -P
and hash stdout (566 runs). A dash indicates no comparison. The profile
column compares only the paired production builds, even where tests add
more owners. Equality describes this checkout and toolchain only.

| Edges per path | Paths | Edges |
| --- | ---: | ---: |
| 1 | 201 | 201 |
| 2 | 266 | 532 |
| 3 | 6 | 18 |
| 4 | 4 | 16 |
| 64 | 1 | 64 |
| Total | 478 | 831 |

There are 767 C edges and 64 resource edges. Of 353 edges above one
per path, 42 repeat a command (40 RC, one nt_sbmid.c and one integration
machine_fixture.c). Counting identical objects instead yields 336 repeats.
Seventeen paths produce distinct objects, including cpu_profile_smoke.c
and KVM input.c outside the fifteen production profile differences.

Read direct objects and 20 archive memberships from build.ninja. Replay
each final GCC link with isolated output, import library, temporary and
incremental LTO paths, adding a GNU ld map and omitting post-build steps.
Match archive member names to Ninja objects, resolving duplicate basenames
using the requesting symbol and nm definitions. All 158 maps reconciled.
Membership counts inputs before section collection or LTO elimination.

The 20 archives and 158 executables have distinct object sets within each
class. The links use 14,023 project object occurrences from 825 distinct
objects. All 478 sources reach a final link, 336 reach multiple links.
No EXE includes two objects from the same source. The two sync.c files
belong to different layers (101 Win32 and 86 portable consumers).
Linker search repetition affects 19 commands and 40 excess library
arguments. A second replay keeping only the last occurrence of each
project archive linked all 19 with unchanged project member multisets.
This does not establish runtime equivalence or a speedup.

## Consumer key

| ID | Executable stem | Repeated archives |
| ---: | --- | --- |
| 1 | softpc32 | src/lib/libstorage.a |
| 2 | softpc-audio-failure-smoke | - |
| 3 | softpc-audio-first-delivery-smoke | - |
| 4 | softpc-audio-first-tone-smoke | - |
| 5 | softpc-audio-lifecycle-smoke | - |
| 6 | softpc-bios-access-smoke | - |
| 7 | softpc-bios-access-spc386-smoke | src/lib/libkvm-base.a |
| 8 | softpc-bit-index-smoke | - |
| 9 | softpc-bit-index-spc386-smoke | src/lib/libkvm-base.a |
| 10 | softpc-bop-smoke | - |
| 11 | softpc-chain2-rule-smoke | - |
| 12 | softpc-checkpoint-smoke | - |
| 13 | softpc-command-provider-smoke | src/emulator/machine/libemulator-machine.a, src/emulator/session/libemulator-session.a, src/x86-debug/libx86-debug-product.a |
| 14 | softpc-config-smoke | - |
| 15 | softpc-cpu-profile-smoke | - |
| 16 | softpc-cpu-profile-spc386-smoke | src/lib/libkvm-base.a |
| 17 | softpc-device-contract-smoke | - |
| 18 | softpc-dual-media-smoke | - |
| 19 | softpc-extensions-smoke | - |
| 20 | softpc-fdc-smoke | - |
| 21 | softpc-gdp-state-smoke | - |
| 22 | softpc-gfi-image-failure-smoke | - |
| 23 | softpc-hdd-media-failure-smoke | - |
| 24 | softpc-host-environment-smoke | - |
| 25 | softpc-irq-smoke | - |
| 26 | softpc-irq-spc386-smoke | src/lib/libkvm-base.a |
| 27 | softpc-keycode-smoke | - |
| 28 | softpc-lifecycle-smoke | - |
| 29 | softpc-machine-smoke | - |
| 30 | softpc-machine-spc386-smoke | src/lib/libkvm-base.a |
| 31 | softpc-media-snapshot-smoke | - |
| 32 | softpc-mirror-types-smoke | - |
| 33 | softpc-mouse-smoke | - |
| 34 | softpc-package-smoke | - |
| 35 | softpc-parallel-failure-smoke | - |
| 36 | softpc-partition-image-smoke | - |
| 37 | softpc-pit-smoke | - |
| 38 | softpc-pit-spc386-smoke | src/lib/libkvm-base.a |
| 39 | softpc-platform-failure-smoke | - |
| 40 | softpc-platform-failure-spc386-smoke | src/lib/libkvm-base.a |
| 41 | softpc-presentation-shutdown-smoke | libsoftpc-machine.a, src/lib/libstorage.a |
| 42 | softpc-printer-smoke | - |
| 43 | softpc-queue-archive-smoke | - |
| 44 | softpc-quick-time-smoke | - |
| 45 | softpc-runtime-input-continuation-smoke | src/emulator/machine/libemulator-machine.a, src/lib/libconsole-broker.a, src/lib/libconsole.a, src/lib/libkvm-base.a, src/lib/libkvm-console.a, src/lib/libkvm-window.a, src/lib/libstorage.a |
| 46 | softpc-runtime-restart-boot-smoke | src/emulator/machine/libemulator-machine.a, src/lib/libconsole-broker.a, src/lib/libconsole.a, src/lib/libkvm-base.a, src/lib/libkvm-console.a, src/lib/libkvm-window.a, src/lib/libstorage.a |
| 47 | softpc-runtime-smoke | src/emulator/machine/libemulator-machine.a, src/lib/libconsole-broker.a, src/lib/libconsole.a, src/lib/libkvm-base.a, src/lib/libkvm-console.a, src/lib/libkvm-window.a, src/lib/libstorage.a |
| 48 | softpc-sb-fm-smoke | - |
| 49 | softpc-sb-midi-native-smoke | - |
| 50 | softpc-sb-midi-output-smoke | - |
| 51 | softpc-sb-midi-smoke | - |
| 52 | softpc-sb-mixer-smoke | - |
| 53 | softpc-sb-pcm-smoke | - |
| 54 | softpc-serial-smoke | - |
| 55 | softpc-snapshot-boundary-smoke | - |
| 56 | softpc-snapshot-transaction-smoke | - |
| 57 | softpc-sound-smoke | - |
| 58 | softpc-sound-state-smoke | - |
| 59 | softpc-text-console-compat-smoke | - |
| 60 | softpc-tss-debug-smoke | - |
| 61 | softpc-tss-debug-spc386-smoke | src/lib/libkvm-base.a |
| 62 | softpc-vga-frame-smoke | - |
| 63 | softpc-vga-frame-spc386-smoke | src/lib/libkvm-base.a |
| 64 | softpc-x87-layout-smoke | - |
| 65 | softpc-x87-page-smoke | - |
| 66 | softpc-x87-page-spc386-smoke | src/lib/libkvm-base.a |
| 67 | softpc-x87-span-smoke | - |
| 68 | softpc-x87-span-spc386-smoke | src/lib/libkvm-base.a |
| 69 | emulator-product-composition-smoke | - |
| 70 | emulator-test-machine-input_queue_capacity | - |
| 71 | emulator-test-machine-input_queue_mouse_fifo | - |
| 72 | emulator-test-machine-input_queue_ownership | - |
| 73 | emulator-test-machine-machine | - |
| 74 | emulator-test-machine-machine_wait | - |
| 75 | emulator-test-product-monitor | - |
| 76 | emulator-test-session-control_reconciler | - |
| 77 | emulator-test-session-control_state_matrix | - |
| 78 | emulator-test-session-physical_key_identity | - |
| 79 | emulator-test-session-presentation_plan | - |
| 80 | emulator-test-session-reconciler | - |
| 81 | emulator-test-session-session_frame | - |
| 82 | emulator-test-session-session_monitor | - |
| 83 | emulator-test-session-session_queue_failure | - |
| 84 | emulator-test-session-sync | - |
| 85 | emulator-test-ui-composition | src/lib/libbase.a |
| 86 | lib-test-audio-midi-linux-output | - |
| 87 | lib-test-audio-midi-midi_output | - |
| 88 | lib-test-audio-midi-win32-output | - |
| 89 | lib-test-audio-pcm-linux-stream | - |
| 90 | lib-test-audio-pcm-stream | - |
| 91 | lib-test-audio-pcm-win32-stream | - |
| 92 | lib-test-base-base_text | - |
| 93 | lib-test-base-clock | - |
| 94 | lib-test-base-linux-clock_failure | - |
| 95 | lib-test-base-linux-keyboard_decode | - |
| 96 | lib-test-base-linux-sync | - |
| 97 | lib-test-base-process_directory | - |
| 98 | lib-test-base-sha256 | - |
| 99 | lib-test-base-win32-clock_failure | - |
| 100 | lib-test-base-win32-keyboard_decode | - |
| 101 | lib-test-base-win32-keyboard_layout | - |
| 102 | lib-test-base-win32-sync | - |
| 103 | lib-test-console-broker-broker_failure_output | - |
| 104 | lib-test-console-broker-console_broker | - |
| 105 | lib-test-console-broker-linux-console | - |
| 106 | lib-test-console-broker-win32-broker_blocking_gate | - |
| 107 | lib-test-console-broker-win32-console | - |
| 108 | lib-test-console-broker-win32-console_broker_cancel | - |
| 109 | lib-test-console-broker-win32-console_broker_reader_failure | - |
| 110 | lib-test-console-console_blocking_gate | - |
| 111 | lib-test-console-lib_console | - |
| 112 | lib-test-console-lib_console_event_gate | - |
| 113 | lib-test-integration-console_broker_display | src/lib/libconsole.a |
| 114 | lib-test-integration-kvm_window_modal | - |
| 115 | lib-test-integration-kvm_window_retirement | - |
| 116 | lib-test-integration-native_midi_output | - |
| 117 | lib-test-kvm-base-frame_exchange | - |
| 118 | lib-test-kvm-base-hotkey_policy | - |
| 119 | lib-test-kvm-base-input_delivery | - |
| 120 | lib-test-kvm-base-kvm_component_contract | - |
| 121 | lib-test-kvm-base-kvm_frame_lock | - |
| 122 | lib-test-kvm-base-kvm_keyboard_lifetime | - |
| 123 | lib-test-kvm-base-kvm_mailbox_selection | - |
| 124 | lib-test-kvm-base-text_cursor | - |
| 125 | lib-test-kvm-console-console_failure_output | - |
| 126 | lib-test-kvm-console-linux-component | - |
| 127 | lib-test-kvm-console-text_frame_contract | - |
| 128 | lib-test-kvm-console-win32-console_keyboard_lifetime | - |
| 129 | lib-test-kvm-console-win32-kvm_console_retirement_barrier | - |
| 130 | lib-test-kvm-console-win32-kvm_shutdown_failure | - |
| 131 | lib-test-kvm-window-geometry | - |
| 132 | lib-test-kvm-window-kvm_frame_copy | - |
| 133 | lib-test-kvm-window-kvm_frame_damage_mouse | - |
| 134 | lib-test-kvm-window-kvm_leaf_control_capacity | - |
| 135 | lib-test-kvm-window-linux-component | - |
| 136 | lib-test-kvm-window-win32-kvm_input_admission | - |
| 137 | lib-test-kvm-window-win32-kvm_window_capture_contract | - |
| 138 | lib-test-kvm-window-win32-modifier_state | - |
| 139 | lib-test-kvm-window-win32-window_keyboard_lifetime | - |
| 140 | lib-test-kvm-window-window_failure_output | - |
| 141 | lib-test-storage-linux-file | - |
| 142 | lib-test-storage-storage_failure_output | - |
| 143 | lib-test-storage-storage_file_writer_binary | - |
| 144 | lib-test-storage-storage_position | - |
| 145 | lib-test-storage-storage_read | - |
| 146 | lib-test-storage-storage_utf8 | - |
| 147 | lib-test-storage-win32-file | - |
| 148 | lib-test-types-types_contract | - |
| 149 | x86-debug-test-product-linear | - |
| 150 | x86-debug-test-product-machine | - |
| 151 | x86-debug-test-product-output | - |
| 152 | x86-debug-test-xasm32-xasm32 | - |
| 153 | x86-debug-test-xasm32-xasm32_bounds | - |
| 154 | x86-debug-test-xasm32-xasm32_contract | - |
| 155 | x86-ibmpc-product-command-smoke | - |
| 156 | x86-ibmpc-product-entry-smoke | - |
| 157 | x86-ibmpc-test-product-debug_result | - |
| 158 | x86-ibmpc-test-product-keyboard | - |
