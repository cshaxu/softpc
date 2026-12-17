# Td S30 direct include baseline

At ce2be0fb, Git listed 219 source and 162 test files ending in .c,
.h or .rc outside src/app-softpc/softpc.new and src/mvdm-templates.
Count each literal directive once at its physical line, including
conditional code and unbuilt platforms. Do not count CMake inputs,
generated files or negative fixture templates as compiled consumers.

| Consumer | Own | Cross-owner interface spelling | Private header | Implementation | Mirror target | System or SDK | Literal total |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| src | 233 | 180 | 80 | 0 | 115 | 55 | 663 |
| test | 199 | 93 | 323 | 4 | 145 | 98 | 862 |

Two more macro includes in compat/device_bop.c use host_def.h bindings
TypesH (sys/types.h) and CpuH (cpu4.h). The 273 interface spellings still
need consumer authorization. The 407 candidates below measure textual
edges, not unique headers or proven runtime dependencies.

## Method and limits

Enumerate with git ls-tree -r --name-only ce2be0fb src test. Match direct
include directives. For quoted paths try the local directory first.
Use normalized paths from the cached GCC x86 compile database by source,
then repository source, test, App, Compat and mirror include roots for
unbuilt or header-only inputs. Inspect unmatched SDK names separately.
Five collisions resolved in include order to host/inc/error.h, Compat
ccpu/cfpu_def.h and nt_graph.h, and cvidc/evid_c.h and gdpvar.h.
This is a source baseline. A per-target preprocessing check still needs
to verify alternate configurations, actual expanded dependencies and
permissions. Use the [owner map](../../../design/ARCHITECTURE.md#include-ownership).
Count imports of shared App fixture headers under their test provider.

## Receivers

Lib Types owns 62 source and 180 test sites. Other Lib providers own
18 test sites including fixtures and native integration tests. Compat
owns 16 source and 58 test sites, shared SB values two source sites,
Machine eight test sites, Product three test sites and App fixtures 60
test sites. The four implementation imports comprise PCM stream.c, both
Console Broker console.c files and KVM Window component.c. The KVM Base
worker interface also consumes Types atomic.h.

## Candidate sites by provider

Each row groups the direct consumer lines for one provider file.
The provider owns resolution together with the named consumers.

| Provider | Consumer | Lines |
| --- | --- | --- |
| `src/app-softpc/compat/audio.h` | `src/app-softpc/machine/driver.c` | 7 |
| `src/app-softpc/compat/audio.h` | `test/app-softpc/machine/sound_smoke.c` | 4 |
| `src/app-softpc/compat/audio.h` | `test/integration/app-softpc/audio_lifecycle_smoke.c` | 1 |
| `src/app-softpc/compat/ccpu/abi.h` | `src/app-softpc/machine/debug.c` | 3 |
| `src/app-softpc/compat/ccpu/abi.h` | `src/app-softpc/machine/machine.c` | 4 |
| `src/app-softpc/compat/ccpu/abi.h` | `test/app-softpc/machine/checkpoint_smoke.c` | 4 |
| `src/app-softpc/compat/ccpu/abi.h` | `test/app-softpc/machine/device_contract_smoke.c` | 6 |
| `src/app-softpc/compat/ccpu/abi.h` | `test/app-softpc/machine/fdc_smoke.c` | 3 |
| `src/app-softpc/compat/ccpu/abi.h` | `test/app-softpc/machine/irq_smoke.c` | 14 |
| `src/app-softpc/compat/ccpu/abi.h` | `test/app-softpc/machine/lifecycle_smoke.c` | 5 |
| `src/app-softpc/compat/ccpu/abi.h` | `test/app-softpc/machine/vga_frame_smoke.c` | 4 |
| `src/app-softpc/compat/ccpu/abi.h` | `test/app-softpc/softpc.new/base/ccpu386/bios_access_smoke.c` | 3 |
| `src/app-softpc/compat/ccpu/abi.h` | `test/app-softpc/softpc.new/base/ccpu386/bit_index_smoke.c` | 2 |
| `src/app-softpc/compat/ccpu/abi.h` | `test/app-softpc/softpc.new/base/ccpu386/cpu_profile_smoke.c` | 2 |
| `src/app-softpc/compat/ccpu/abi.h` | `test/app-softpc/softpc.new/base/ccpu386/tss_debug_smoke.c` | 2 |
| `src/app-softpc/compat/ccpu/abi.h` | `test/app-softpc/softpc.new/base/ccpu386/x87_page_smoke.c` | 2 |
| `src/app-softpc/compat/ccpu/abi.h` | `test/app-softpc/softpc.new/base/ccpu386/x87_span_smoke.c` | 2 |
| `src/app-softpc/compat/ccpu/abi.h` | `test/integration/app-softpc/snapshot_transaction_smoke.c` | 6 |
| `src/app-softpc/compat/ccpu/archive.h` | `src/app-softpc/machine/snapshot.h` | 6 |
| `src/app-softpc/compat/ccpu/archive.h` | `test/app-softpc/softpc.new/base/ccpu386/tss_debug_smoke.c` | 3 |
| `src/app-softpc/compat/ccpu/archive.h` | `test/integration/app-softpc/snapshot_transaction_smoke.c` | 5 |
| `src/app-softpc/compat/ccpu/lifecycle.h` | `src/app-softpc/machine/driver.c` | 6 |
| `src/app-softpc/compat/ccpu/lifecycle.h` | `src/app-softpc/machine/machine.c` | 3 |
| `src/app-softpc/compat/ccpu/lifecycle.h` | `src/app-softpc/machine/snapshot.h` | 5 |
| `src/app-softpc/compat/ccpu/lifecycle.h` | `test/app-softpc/machine/checkpoint_smoke.c` | 5 |
| `src/app-softpc/compat/ccpu/lifecycle.h` | `test/app-softpc/machine/irq_smoke.c` | 15 |
| `src/app-softpc/compat/ccpu/lifecycle.h` | `test/app-softpc/machine/lifecycle_smoke.c` | 4 |
| `src/app-softpc/compat/ccpu/lifecycle.h` | `test/app-softpc/softpc.new/base/ccpu386/cpu_profile_smoke.c` | 4 |
| `src/app-softpc/compat/ccpu/lifecycle.h` | `test/app-softpc/softpc.new/base/ccpu386/tss_debug_smoke.c` | 4 |
| `src/app-softpc/compat/ccpu/snapshot.h` | `test/app-softpc/softpc.new/base/ccpu386/cpu_profile_smoke.c` | 5 |
| `src/app-softpc/compat/conapi.h` | `test/app-softpc/machine/vga_frame_smoke.c` | 23 |
| `src/app-softpc/compat/devices/archive.h` | `src/app-softpc/machine/snapshot.h` | 7 |
| `src/app-softpc/compat/devices/archive.h` | `test/app-softpc/machine/checkpoint_smoke.c` | 6 |
| `src/app-softpc/compat/devices/archive.h` | `test/app-softpc/machine/device_contract_smoke.c` | 7 |
| `src/app-softpc/compat/devices/archive.h` | `test/app-softpc/machine/mouse_smoke.c` | 17 |
| `src/app-softpc/compat/devices/quick_snapshot.h` | `test/app-softpc/machine/checkpoint_smoke.c` | 24 |
| `src/app-softpc/compat/devices/quick_snapshot.h` | `test/app-softpc/machine/device_contract_smoke.c` | 25 |
| `src/app-softpc/compat/devices/quick_snapshot.h` | `test/app-softpc/machine/mouse_smoke.c` | 15 |
| `src/app-softpc/compat/devices/snapshot.h` | `test/app-softpc/machine/checkpoint_smoke.c` | 7 |
| `src/app-softpc/compat/devices/snapshot.h` | `test/app-softpc/machine/device_contract_smoke.c` | 8 |
| `src/app-softpc/compat/devices/snapshot.h` | `test/app-softpc/machine/fdc_smoke.c` | 4 |
| `src/app-softpc/compat/devices/snapshot.h` | `test/app-softpc/machine/irq_smoke.c` | 17 |
| `src/app-softpc/compat/devices/snapshot.h` | `test/app-softpc/machine/mouse_smoke.c` | 16 |
| `src/app-softpc/compat/devices/snapshot.h` | `test/app-softpc/machine/pit_smoke.c` | 2 |
| `src/app-softpc/compat/devices/snapshot.h` | `test/app-softpc/machine/printer_smoke.c` | 14 |
| `src/app-softpc/compat/devices/snapshot.h` | `test/app-softpc/machine/serial_smoke.c` | 14 |
| `src/app-softpc/compat/devices/snapshot.h` | `test/app-softpc/machine/sound_smoke.c` | 5 |
| `src/app-softpc/compat/devices/snapshot.h` | `test/app-softpc/machine/vga_frame_smoke.c` | 24 |
| `src/app-softpc/compat/devices/snapshot.h` | `test/app-softpc/softpc.new/host/src/sb_midi_smoke.c` | 6 |
| `src/app-softpc/compat/devices/snapshot.h` | `test/integration/app-softpc/snapshot_transaction_smoke.c` | 8 |
| `src/app-softpc/compat/dib_surface.h` | `src/app-softpc/machine/machine.c` | 8 |
| `src/app-softpc/compat/dib_surface.h` | `test/app-softpc/machine/vga_frame_smoke.c` | 21 |
| `src/app-softpc/compat/eoi.h` | `test/app-softpc/machine/device_contract_smoke.c` | 23 |
| `src/app-softpc/compat/media_snapshot.h` | `src/app-softpc/machine/snapshot.h` | 8 |
| `src/app-softpc/compat/media_snapshot.h` | `test/integration/app-softpc/snapshot_transaction_smoke.c` | 7 |
| `src/app-softpc/compat/mirror_types.h` | `test/app-softpc/softpc.new/base/cvidc/gdp_state_smoke.c` | 2 |
| `src/app-softpc/compat/nt_graph.h` | `test/app-softpc/machine/vga_frame_smoke.c` | 25 |
| `src/app-softpc/compat/platform.h` | `src/app-softpc/machine/debug.c` | 4 |
| `src/app-softpc/compat/platform.h` | `src/app-softpc/machine/driver.c` | 8 |
| `src/app-softpc/compat/platform.h` | `src/app-softpc/machine/machine.c` | 5 |
| `src/app-softpc/compat/platform.h` | `src/app-softpc/machine/snapshot.c` | 2 |
| `src/app-softpc/compat/platform.h` | `test/app-softpc/machine/checkpoint_smoke.c` | 9 |
| `src/app-softpc/compat/platform.h` | `test/app-softpc/machine/device_contract_smoke.c` | 5 |
| `src/app-softpc/compat/platform.h` | `test/app-softpc/machine/irq_smoke.c` | 16 |
| `src/app-softpc/compat/platform.h` | `test/app-softpc/machine/vga_frame_smoke.c` | 22 |
| `src/app-softpc/compat/platform.h` | `test/app-softpc/softpc.new/base/ccpu386/cpu_profile_smoke.c` | 3 |
| `src/app-softpc/compat/sb_midi.h` | `src/app-softpc/machine/machine.c` | 6 |
| `src/app-softpc/compat/sb_midi.h` | `test/app-softpc/machine/device_contract_smoke.c` | 4 |
| `src/app-softpc/compat/sb_midi.h` | `test/app-softpc/softpc.new/host/src/sb_midi_smoke.c` | 5 |
| `src/app-softpc/compat/sb_midi.h` | `test/integration/app-softpc/sb_midi_native_smoke.c` | 3 |
| `src/app-softpc/compat/sb_pcm.h` | `test/app-softpc/machine/device_contract_smoke.c` | 2 |
| `src/app-softpc/compat/sb_resources.h` | `src/app-softpc/machine/machine.c` | 7 |
| `src/app-softpc/compat/sb_resources.h` | `test/app-softpc/machine/device_contract_smoke.c` | 3 |
| `src/app-softpc/compat/sb_resources.h` | `test/integration/app-softpc/snapshot_transaction_smoke.c` | 9 |
| `src/app-softpc/machine/debug.h` | `test/app-softpc/fixture_execution.h` | 4 |
| `src/app-softpc/machine/driver.h` | `test/integration/app-softpc/command_provider_smoke.c` | 5 |
| `src/app-softpc/machine/driver.h` | `test/integration/app-softpc/machine_fixture.h` | 4 |
| `src/app-softpc/machine/machine.h` | `test/app-softpc/compat/platform_failure_smoke.c` | 2 |
| `src/app-softpc/machine/machine.h` | `test/app-softpc/compat/text_console_compat_smoke.c` | 5 |
| `src/app-softpc/machine/machine.h` | `test/app-softpc/softpc.new/base/ccpu386/bios_access_smoke.c` | 2 |
| `src/app-softpc/machine/machine.h` | `test/app-softpc/softpc.new/base/cvidc/chain2_rule_smoke.c` | 11 |
| `src/app-softpc/machine/snapshot.h` | `test/integration/app-softpc/snapshot_transaction_smoke.c` | 4 |
| `src/app-softpc/product/composed_machine.h` | `test/integration/app-softpc/presentation_shutdown_smoke.c` | 5 |
| `src/app-softpc/product/config.h` | `test/integration/app-softpc/presentation_shutdown_smoke.c` | 4 |
| `src/app-softpc/product/extensions.h` | `test/integration/app-softpc/command_provider_smoke.c` | 4 |
| `src/app-softpc/sb_config.h` | `src/app-softpc/compat/sb_resources.h` | 4 |
| `src/app-softpc/sb_config.h` | `src/app-softpc/product/config.c` | 3 |
| `src/lib/audio/pcm/stream.c` | `test/app-softpc/compat/audio_first_delivery_smoke.c` | 106 |
| `src/lib/audio/pcm/stream.h` | `test/app-softpc/compat/audio_first_delivery_smoke.c` | 2 |
| `src/lib/audio/pcm/stream.h` | `test/app-softpc/machine/sound_smoke.c` | 17 |
| `src/lib/console-broker/console.c` | `test/lib/integration/console_broker_display_smoke.c` | 96 |
| `src/lib/console-broker/win32/console.c` | `test/lib/integration/console_broker_display_smoke.c` | 93 |
| `src/lib/kvm-window/win32/component.c` | `test/lib/integration/kvm_window_retirement_smoke.c` | 130 |
| `src/lib/kvm-window/window.h` | `test/lib/integration/kvm_window_retirement_smoke.c` | 5 |
| `src/lib/types/atomic.h` | `src/app-softpc/compat/ccpu/lifecycle.c` | 4 |
| `src/lib/types/atomic.h` | `src/app-softpc/compat/platform.c` | 3 |
| `src/lib/types/atomic.h` | `src/app-softpc/machine/driver.c` | 9 |
| `src/lib/types/atomic.h` | `src/lib/console-broker/console.c` | 5 |
| `src/lib/types/atomic.h` | `src/lib/console/console.c` | 3 |
| `src/lib/types/atomic.h` | `src/lib/kvm-base/worker_interface.h` | 7 |
| `src/lib/types/atomic.h` | `test/emulator/machine/machine_fixture.c` | 2 |
| `src/lib/types/atomic.h` | `test/emulator/machine/machine_fixture.h` | 5 |
| `src/lib/types/atomic.h` | `test/emulator/machine/machine_smoke.c` | 2 |
| `src/lib/types/atomic.h` | `test/lib/console-broker/console_broker_smoke.c` | 209 |
| `src/lib/types/file.h` | `src/app-softpc/compat/audio.c` | 9 |
| `src/lib/types/file.h` | `src/app-softpc/compat/sb_midi.c` | 4 |
| `src/lib/types/file.h` | `src/app-softpc/product/extensions.c` | 2 |
| `src/lib/types/file.h` | `src/emulator/product/composition.c` | 2 |
| `src/lib/types/file.h` | `src/emulator/product/monitor.c` | 2 |
| `src/lib/types/file.h` | `src/emulator/session/session.c` | 6 |
| `src/lib/types/file.h` | `src/lib/storage/file.h` | 6 |
| `src/lib/types/file.h` | `src/lib/storage/linux/file.c` | 2 |
| `src/lib/types/file.h` | `src/lib/storage/win32/file.c` | 1 |
| `src/lib/types/file.h` | `src/x86-debug/product/command.c` | 6 |
| `src/lib/types/file.h` | `src/x86-debug/xasm32/xasm32.h` | 5 |
| `src/lib/types/file.h` | `src/x86-ibmpc/product/command.c` | 2 |
| `src/lib/types/file.h` | `src/x86-ibmpc/product/entry.c` | 2 |
| `src/lib/types/file.h` | `test/app-softpc/compat/audio_failure_smoke.c` | 7 |
| `src/lib/types/file.h` | `test/app-softpc/fixture_cleanup.h` | 7 |
| `src/lib/types/file.h` | `test/emulator/product/composition_smoke.c` | 3 |
| `src/lib/types/file.h` | `test/emulator/product/monitor_smoke.c` | 2 |
| `src/lib/types/file.h` | `test/integration/app-softpc/sb_midi_native_smoke.c` | 2 |
| `src/lib/types/file.h` | `test/lib/fixtures/lifetime.h` | 2 |
| `src/lib/types/file.h` | `test/lib/integration/console_broker_display_smoke.c` | 3 |
| `src/lib/types/file.h` | `test/lib/integration/kvm_window_modal_smoke.c` | 2 |
| `src/lib/types/file.h` | `test/lib/integration/native_midi_output_smoke.c` | 2 |
| `src/lib/types/file.h` | `test/lib/storage/cleanup.h` | 2 |
| `src/lib/types/file.h` | `test/lib/storage/linux/file_lock_smoke.c` | 2 |
| `src/lib/types/file.h` | `test/lib/storage/linux/file_smoke.c` | 2 |
| `src/lib/types/file.h` | `test/lib/storage/storage_file_writer_binary_smoke.c` | 2 |
| `src/lib/types/file.h` | `test/lib/storage/storage_position_smoke.c` | 2 |
| `src/lib/types/file.h` | `test/lib/storage/storage_utf8_smoke.c` | 2 |
| `src/lib/types/file.h` | `test/x86-debug/product/machine_smoke.c` | 3 |
| `src/lib/types/file.h` | `test/x86-ibmpc/product/command_smoke.c` | 1 |
| `src/lib/types/file.h` | `test/x86-ibmpc/product/entry_smoke.c` | 2 |
| `src/lib/types/linux/clock.h` | `src/lib/base/linux/clock.c` | 4 |
| `src/lib/types/linux/clock.h` | `src/lib/base/linux/sync.c` | 6 |
| `src/lib/types/linux/file.h` | `src/lib/storage/linux/file.c` | 6 |
| `src/lib/types/linux/process.h` | `src/lib/base/linux/process.c` | 2 |
| `src/lib/types/linux/sync.h` | `src/lib/base/linux/sync.c` | 5 |
| `src/lib/types/linux/test.h` | `test/lib/storage/linux/file_lock_smoke.c` | 6 |
| `src/lib/types/linux/test.h` | `test/x86-debug/xasm32/xasm32_bounds_smoke.c` | 9 |
| `src/lib/types/test.h` | `test/app-softpc/compat/sb_midi_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/app-softpc/compat/sb_pcm_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/app-softpc/fixture_cleanup.h` | 6 |
| `src/lib/types/test.h` | `test/app-softpc/fixture_midi.c` | 2 |
| `src/lib/types/test.h` | `test/app-softpc/fixture_pcm.c` | 2 |
| `src/lib/types/test.h` | `test/app-softpc/fixture_time.h` | 4 |
| `src/lib/types/test.h` | `test/app-softpc/softpc.new/host/src/sb_fm_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/app-softpc/softpc.new/host/src/sb_midi_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/app-softpc/softpc.new/host/src/sb_mixer_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/emulator/machine/input_queue_capacity_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/emulator/machine/input_queue_mouse_fifo_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/emulator/machine/input_queue_ownership_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/emulator/machine/machine_fixture.c` | 1 |
| `src/lib/types/test.h` | `test/emulator/machine/machine_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/emulator/machine/machine_wait_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/emulator/product/composition_smoke.c` | 2 |
| `src/lib/types/test.h` | `test/emulator/product/monitor_smoke.c` | 3 |
| `src/lib/types/test.h` | `test/emulator/session/control_reconciler_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/emulator/session/control_state_matrix_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/emulator/session/physical_key_identity_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/emulator/session/presentation_plan_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/emulator/session/reconciler_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/emulator/session/session_frame_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/emulator/session/session_monitor_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/emulator/session/session_queue_failure_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/emulator/session/sync_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/emulator/ui/composition_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/integration/app-softpc/sb_midi_native_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/audio/midi/linux/output_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/audio/midi/midi_output_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/audio/midi/win32/output_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/audio/pcm/linux/stream_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/audio/pcm/stream_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/audio/pcm/win32/stream_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/base/base_text_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/base/clock_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/base/linux/clock_failure_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/base/linux/keyboard_decode_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/base/linux/sync_fakes.h` | 1 |
| `src/lib/types/test.h` | `test/lib/base/linux/sync_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/base/process_directory_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/base/win32/clock_failure_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/base/win32/keyboard_decode_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/base/win32/keyboard_layout_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/base/win32/sync_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/console-broker/broker_failure_output_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/console-broker/console_broker_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/console-broker/linux/console_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/console-broker/win32/broker_blocking_gate_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/console-broker/win32/console_broker_cancel_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/console-broker/win32/console_broker_reader_failure_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/console-broker/win32/console_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/console/console_blocking_gate_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/console/lib_console_event_gate_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/console/lib_console_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/fixtures/lifetime.h` | 1 |
| `src/lib/types/test.h` | `test/lib/integration/console_broker_display_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/integration/kvm_window_modal_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/integration/kvm_window_retirement_smoke.c` | 3 |
| `src/lib/types/test.h` | `test/lib/integration/native_midi_output_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/kvm-base/frame_exchange_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/kvm-base/hotkey_policy_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/kvm-base/input_delivery_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/kvm-base/kvm_component_contract_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/kvm-base/kvm_frame_lock_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/kvm-base/kvm_keyboard_lifetime_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/kvm-base/kvm_mailbox_selection_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/kvm-base/text_cursor_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/kvm-console/console_failure_output_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/kvm-console/linux/component_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/kvm-console/text_frame_contract_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/kvm-console/win32/console_keyboard_lifetime_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/kvm-console/win32/kvm_console_retirement_barrier_smoke.c` | 3 |
| `src/lib/types/test.h` | `test/lib/kvm-console/win32/kvm_shutdown_failure_smoke.c` | 3 |
| `src/lib/types/test.h` | `test/lib/kvm-window/geometry_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/kvm-window/kvm_frame_copy_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/kvm-window/kvm_frame_damage_mouse_smoke.c` | 3 |
| `src/lib/types/test.h` | `test/lib/kvm-window/kvm_leaf_control_capacity_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/kvm-window/linux/component_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/kvm-window/win32/kvm_input_admission_smoke.c` | 3 |
| `src/lib/types/test.h` | `test/lib/kvm-window/win32/kvm_window_capture_contract_smoke.c` | 3 |
| `src/lib/types/test.h` | `test/lib/kvm-window/win32/modifier_state_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/kvm-window/win32/window_keyboard_lifetime_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/kvm-window/window_failure_output_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/storage/cleanup.h` | 1 |
| `src/lib/types/test.h` | `test/lib/storage/linux/file_lock_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/storage/linux/file_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/storage/storage_failure_output_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/storage/storage_file_writer_binary_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/storage/storage_position_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/storage/storage_utf8_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/lib/storage/win32/file_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/x86-debug/product/linear_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/x86-debug/product/machine_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/x86-debug/product/output_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/x86-debug/xasm32/xasm32_bounds_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/x86-debug/xasm32/xasm32_contract_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/x86-debug/xasm32/xasm32_smoke.c` | 1 |
| `src/lib/types/test.h` | `test/x86-ibmpc/product/debug_result_smoke.c` | 1 |
| `src/lib/types/win32/audio.h` | `src/lib/audio/midi/win32/output.c` | 2 |
| `src/lib/types/win32/audio.h` | `src/lib/audio/pcm/win32/stream.c` | 2 |
| `src/lib/types/win32/audio.h` | `test/lib/audio/midi/win32/output_smoke.c` | 2 |
| `src/lib/types/win32/audio.h` | `test/lib/audio/pcm/win32/stream_smoke.c` | 3 |
| `src/lib/types/win32/clock.h` | `src/lib/base/win32/clock.c` | 2 |
| `src/lib/types/win32/clock.h` | `test/lib/base/win32/clock_failure_smoke.c` | 4 |
| `src/lib/types/win32/console.h` | `src/lib/console-broker/win32/console.c` | 12 |
| `src/lib/types/win32/console.h` | `src/lib/kvm-console/win32/component.c` | 7 |
| `src/lib/types/win32/console.h` | `test/lib/console-broker/win32/console_broker_cancel_smoke.c` | 3 |
| `src/lib/types/win32/console.h` | `test/lib/console-broker/win32/console_broker_reader_failure_smoke.c` | 3 |
| `src/lib/types/win32/console.h` | `test/lib/console-broker/win32/console_smoke.c` | 3 |
| `src/lib/types/win32/console.h` | `test/lib/integration/console_broker_display_smoke.c` | 4 |
| `src/lib/types/win32/file.h` | `src/lib/console-broker/win32/console.c` | 2 |
| `src/lib/types/win32/file.h` | `src/lib/storage/win32/file.c` | 6 |
| `src/lib/types/win32/file.h` | `test/app-softpc/product/extensions_smoke.c` | 2 |
| `src/lib/types/win32/file.h` | `test/lib/storage/storage_utf8_smoke.c` | 6 |
| `src/lib/types/win32/file.h` | `test/lib/storage/win32/file_smoke.c` | 3 |
| `src/lib/types/win32/file.h` | `test/x86-debug/product/machine_smoke.c` | 4 |
| `src/lib/types/win32/input.h` | `src/lib/base/win32/input.c` | 2 |
| `src/lib/types/win32/input.h` | `src/lib/console-broker/win32/console.c` | 3 |
| `src/lib/types/win32/input.h` | `src/lib/kvm-window/win32/input.c` | 2 |
| `src/lib/types/win32/input.h` | `test/lib/base/win32/keyboard_decode_smoke.c` | 6 |
| `src/lib/types/win32/input.h` | `test/lib/base/win32/keyboard_layout_smoke.c` | 5 |
| `src/lib/types/win32/input.h` | `test/lib/kvm-window/win32/modifier_state_smoke.c` | 3 |
| `src/lib/types/win32/process.h` | `src/lib/base/win32/process.c` | 2 |
| `src/lib/types/win32/process.h` | `test/lib/base/process_directory_smoke.c` | 29 |
| `src/lib/types/win32/scalar.h` | `src/lib/base/win32/input.c` | 3 |
| `src/lib/types/win32/scalar.h` | `src/lib/base/win32/sync.c` | 1 |
| `src/lib/types/win32/scalar.h` | `src/lib/console-broker/win32/console.c` | 4 |
| `src/lib/types/win32/scalar.h` | `src/lib/kvm-console/win32/component.c` | 2 |
| `src/lib/types/win32/scalar.h` | `src/lib/kvm-window/win32/component.c` | 1 |
| `src/lib/types/win32/scalar.h` | `src/lib/kvm-window/win32/geometry.c` | 1 |
| `src/lib/types/win32/scalar.h` | `src/lib/kvm-window/win32/mouse.c` | 2 |
| `src/lib/types/win32/scalar.h` | `src/lib/kvm-window/win32/mouse.h` | 6 |
| `src/lib/types/win32/scalar.h` | `src/lib/storage/win32/file.c` | 2 |
| `src/lib/types/win32/scalar.h` | `test/lib/base/win32/clock_failure_smoke.c` | 3 |
| `src/lib/types/win32/sync.h` | `src/lib/audio/midi/win32/output.c` | 3 |
| `src/lib/types/win32/sync.h` | `src/lib/audio/pcm/win32/stream.c` | 3 |
| `src/lib/types/win32/sync.h` | `src/lib/base/win32/sync.c` | 4 |
| `src/lib/types/win32/sync.h` | `src/lib/console-broker/win32/console.c` | 5 |
| `src/lib/types/win32/sync.h` | `src/lib/kvm-console/win32/component.c` | 3 |
| `src/lib/types/win32/sync.h` | `src/lib/kvm-window/win32/component.c` | 2 |
| `src/lib/types/win32/sync.h` | `src/lib/kvm-window/win32/geometry.c` | 2 |
| `src/lib/types/win32/sync.h` | `src/lib/kvm-window/win32/mouse.c` | 3 |
| `src/lib/types/win32/sync.h` | `src/lib/storage/win32/file.c` | 3 |
| `src/lib/types/win32/sync.h` | `test/lib/audio/midi/win32/output_smoke.c` | 3 |
| `src/lib/types/win32/sync.h` | `test/lib/audio/pcm/win32/stream_smoke.c` | 4 |
| `src/lib/types/win32/sync.h` | `test/lib/base/win32/sync_smoke.c` | 4 |
| `src/lib/types/win32/sync.h` | `test/lib/console-broker/win32/console_broker_cancel_smoke.c` | 4 |
| `src/lib/types/win32/sync.h` | `test/lib/console-broker/win32/console_broker_reader_failure_smoke.c` | 4 |
| `src/lib/types/win32/sync.h` | `test/lib/console-broker/win32/console_smoke.c` | 4 |
| `src/lib/types/win32/sync.h` | `test/lib/integration/console_broker_display_smoke.c` | 5 |
| `src/lib/types/win32/sync.h` | `test/lib/integration/kvm_window_retirement_smoke.c` | 7 |
| `src/lib/types/win32/sync.h` | `test/lib/kvm-console/win32/kvm_shutdown_failure_smoke.c` | 7 |
| `src/lib/types/win32/sync.h` | `test/lib/kvm-window/win32/kvm_window_capture_contract_smoke.c` | 7 |
| `src/lib/types/win32/sync.h` | `test/lib/storage/win32/file_smoke.c` | 4 |
| `src/lib/types/win32/test.h` | `test/app-softpc/fixture_cleanup.h` | 10 |
| `src/lib/types/win32/test.h` | `test/lib/base/win32/keyboard_decode_smoke.c` | 2 |
| `src/lib/types/win32/test.h` | `test/lib/base/win32/keyboard_layout_smoke.c` | 2 |
| `src/lib/types/win32/test.h` | `test/lib/base/win32/sync_smoke.c` | 2 |
| `src/lib/types/win32/test.h` | `test/lib/console-broker/console_broker_smoke.c` | 9 |
| `src/lib/types/win32/test.h` | `test/lib/console-broker/win32/broker_blocking_gate_smoke.c` | 2 |
| `src/lib/types/win32/test.h` | `test/lib/console-broker/win32/console_broker_cancel_smoke.c` | 2 |
| `src/lib/types/win32/test.h` | `test/lib/console-broker/win32/console_broker_reader_failure_smoke.c` | 2 |
| `src/lib/types/win32/test.h` | `test/lib/console-broker/win32/console_smoke.c` | 2 |
| `src/lib/types/win32/test.h` | `test/lib/console/console_blocking_gate_smoke.c` | 2 |
| `src/lib/types/win32/test.h` | `test/lib/console/lib_console_event_gate_smoke.c` | 7 |
| `src/lib/types/win32/test.h` | `test/lib/integration/console_broker_display_smoke.c` | 2 |
| `src/lib/types/win32/test.h` | `test/lib/integration/kvm_window_modal_smoke.c` | 3 |
| `src/lib/types/win32/test.h` | `test/lib/integration/kvm_window_retirement_smoke.c` | 4 |
| `src/lib/types/win32/test.h` | `test/lib/kvm-base/kvm_frame_lock_smoke.c` | 2 |
| `src/lib/types/win32/test.h` | `test/lib/kvm-console/win32/console_keyboard_lifetime_smoke.c` | 2 |
| `src/lib/types/win32/test.h` | `test/lib/kvm-console/win32/kvm_console_retirement_barrier_smoke.c` | 9 |
| `src/lib/types/win32/test.h` | `test/lib/kvm-console/win32/kvm_shutdown_failure_smoke.c` | 4 |
| `src/lib/types/win32/test.h` | `test/lib/kvm-window/win32/kvm_input_admission_smoke.c` | 4 |
| `src/lib/types/win32/test.h` | `test/lib/kvm-window/win32/kvm_window_capture_contract_smoke.c` | 4 |
| `src/lib/types/win32/test.h` | `test/lib/kvm-window/win32/window_keyboard_lifetime_smoke.c` | 2 |
| `src/lib/types/win32/test.h` | `test/lib/storage/cleanup.h` | 11 |
| `src/lib/types/win32/test.h` | `test/x86-debug/product/machine_smoke.c` | 2 |
| `src/lib/types/win32/test.h` | `test/x86-debug/xasm32/xasm32_bounds_smoke.c` | 7 |
| `src/lib/types/win32/text.h` | `src/lib/base/win32/process.c` | 3 |
| `src/lib/types/win32/text.h` | `src/lib/console-broker/win32/console.c` | 13 |
| `src/lib/types/win32/text.h` | `src/lib/kvm-window/win32/component.c` | 14 |
| `src/lib/types/win32/text.h` | `src/lib/storage/win32/file.c` | 7 |
| `src/lib/types/win32/text.h` | `test/lib/base/process_directory_smoke.c` | 30 |
| `src/lib/types/win32/text.h` | `test/lib/storage/win32/file_smoke.c` | 5 |
| `src/lib/types/win32/window.h` | `src/lib/console-broker/win32/console.c` | 6 |
| `src/lib/types/win32/window.h` | `src/lib/kvm-window/win32/component.c` | 13 |
| `src/lib/types/win32/window.h` | `src/lib/kvm-window/win32/geometry.h` | 6 |
| `src/lib/types/win32/window.h` | `src/lib/kvm-window/win32/mouse.c` | 1 |
| `src/lib/types/win32/window.h` | `src/lib/kvm-window/win32/mouse.h` | 5 |
| `src/lib/types/win32/window.h` | `test/lib/integration/kvm_window_retirement_smoke.c` | 6 |
| `src/lib/types/win32/window.h` | `test/lib/kvm-window/win32/kvm_input_admission_smoke.c` | 6 |
| `src/lib/types/win32/window.h` | `test/lib/kvm-window/win32/kvm_window_capture_contract_smoke.c` | 6 |
| `src/lib/types/win32/window.h` | `test/lib/kvm-window/win32/window_keyboard_lifetime_smoke.c` | 4 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/compat/platform_failure_smoke.c` | 8 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/machine/bop_smoke.c` | 3 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/machine/checkpoint_smoke.c` | 10 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/machine/device_contract_smoke.c` | 10 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/machine/dual_media_smoke.c` | 3 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/machine/fdc_smoke.c` | 5 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/machine/irq_smoke.c` | 4 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/machine/lifecycle_smoke.c` | 6 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/machine/machine_smoke.c` | 5 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/machine/mouse_smoke.c` | 3 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/machine/partition_image_smoke.c` | 4 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/machine/pit_smoke.c` | 3 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/machine/printer_smoke.c` | 2 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/machine/serial_smoke.c` | 3 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/machine/sound_smoke.c` | 6 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/machine/vga_frame_smoke.c` | 5 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/softpc.new/base/ccpu386/bios_access_smoke.c` | 8 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/softpc.new/base/ccpu386/bit_index_smoke.c` | 7 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/softpc.new/base/ccpu386/cpu_profile_smoke.c` | 12 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/softpc.new/base/ccpu386/tss_debug_smoke.c` | 9 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/softpc.new/base/ccpu386/x87_page_smoke.c` | 7 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/softpc.new/base/ccpu386/x87_span_smoke.c` | 7 |
| `test/app-softpc/fixture_cleanup.h` | `test/app-softpc/softpc.new/base/cvidc/chain2_rule_smoke.c` | 12 |
| `test/app-softpc/fixture_cleanup.h` | `test/integration/app-softpc/runtime_input_continuation_smoke.c` | 3 |
| `test/app-softpc/fixture_cleanup.h` | `test/integration/app-softpc/runtime_smoke.c` | 3 |
| `test/app-softpc/fixture_execution.h` | `test/app-softpc/machine/checkpoint_smoke.c` | 1 |
| `test/app-softpc/fixture_execution.h` | `test/app-softpc/machine/dual_media_smoke.c` | 1 |
| `test/app-softpc/fixture_execution.h` | `test/app-softpc/machine/irq_smoke.c` | 1 |
| `test/app-softpc/fixture_execution.h` | `test/app-softpc/machine/machine_smoke.c` | 1 |
| `test/app-softpc/fixture_execution.h` | `test/app-softpc/machine/mouse_smoke.c` | 1 |
| `test/app-softpc/fixture_execution.h` | `test/app-softpc/machine/partition_image_smoke.c` | 1 |
| `test/app-softpc/fixture_execution.h` | `test/app-softpc/machine/sound_smoke.c` | 1 |
| `test/app-softpc/fixture_execution.h` | `test/app-softpc/softpc.new/base/ccpu386/bit_index_smoke.c` | 1 |
| `test/app-softpc/fixture_execution.h` | `test/app-softpc/softpc.new/base/ccpu386/cpu_profile_smoke.c` | 1 |
| `test/app-softpc/fixture_execution.h` | `test/app-softpc/softpc.new/base/ccpu386/tss_debug_smoke.c` | 1 |
| `test/app-softpc/fixture_execution.h` | `test/app-softpc/softpc.new/base/ccpu386/x87_page_smoke.c` | 1 |
| `test/app-softpc/fixture_execution.h` | `test/app-softpc/softpc.new/base/ccpu386/x87_span_smoke.c` | 1 |
| `test/app-softpc/fixture_floppy.h` | `test/app-softpc/compat/text_console_compat_smoke.c` | 3 |
| `test/app-softpc/fixture_floppy.h` | `test/app-softpc/machine/bop_smoke.c` | 4 |
| `test/app-softpc/fixture_floppy.h` | `test/app-softpc/machine/fdc_smoke.c` | 6 |
| `test/app-softpc/fixture_floppy.h` | `test/app-softpc/machine/mouse_smoke.c` | 4 |
| `test/app-softpc/fixture_floppy.h` | `test/app-softpc/machine/printer_smoke.c` | 3 |
| `test/app-softpc/fixture_floppy.h` | `test/app-softpc/machine/serial_smoke.c` | 4 |
| `test/app-softpc/fixture_floppy.h` | `test/app-softpc/machine/sound_smoke.c` | 7 |
| `test/app-softpc/fixture_floppy.h` | `test/app-softpc/machine/vga_frame_smoke.c` | 6 |
| `test/app-softpc/fixture_floppy.h` | `test/app-softpc/softpc.new/base/ccpu386/bios_access_smoke.c` | 9 |
| `test/app-softpc/fixture_floppy.h` | `test/app-softpc/softpc.new/base/ccpu386/bit_index_smoke.c` | 8 |
| `test/app-softpc/fixture_floppy.h` | `test/app-softpc/softpc.new/base/ccpu386/cpu_profile_smoke.c` | 13 |
| `test/app-softpc/fixture_floppy.h` | `test/app-softpc/softpc.new/base/ccpu386/tss_debug_smoke.c` | 10 |
| `test/app-softpc/fixture_floppy.h` | `test/app-softpc/softpc.new/base/ccpu386/x87_page_smoke.c` | 8 |
| `test/app-softpc/fixture_floppy.h` | `test/app-softpc/softpc.new/base/ccpu386/x87_span_smoke.c` | 8 |
| `test/app-softpc/fixture_floppy.h` | `test/integration/app-softpc/command_provider_smoke.c` | 1 |
| `test/app-softpc/fixture_floppy.h` | `test/integration/app-softpc/presentation_shutdown_smoke.c` | 8 |
| `test/app-softpc/fixture_floppy.h` | `test/integration/app-softpc/runtime_smoke.c` | 4 |
| `test/app-softpc/fixture_floppy.h` | `test/integration/app-softpc/snapshot_transaction_smoke.c` | 3 |
| `test/app-softpc/fixture_time.h` | `test/app-softpc/compat/quick_time_smoke.c` | 1 |
| `test/app-softpc/fixture_time.h` | `test/app-softpc/machine/lifecycle_smoke.c` | 1 |
| `test/app-softpc/fixture_time.h` | `test/app-softpc/machine/sound_smoke.c` | 2 |
| `test/app-softpc/fixture_time.h` | `test/integration/app-softpc/machine_fixture.h` | 5 |
| `test/app-softpc/fixture_time.h` | `test/integration/app-softpc/package_smoke.c` | 1 |
| `test/lib/fixtures/console_frame.h` | `test/lib/kvm-console/win32/kvm_console_retirement_barrier_smoke.c` | 1 |
| `test/lib/fixtures/console_frame.h` | `test/lib/kvm-console/win32/kvm_shutdown_failure_smoke.c` | 1 |
| `test/lib/fixtures/lifetime.h` | `test/lib/audio/pcm/stream_smoke.c` | 3 |
| `test/lib/fixtures/lifetime.h` | `test/lib/console-broker/win32/console_broker_cancel_smoke.c` | 6 |
| `test/lib/fixtures/lifetime.h` | `test/lib/kvm-console/win32/kvm_shutdown_failure_smoke.c` | 8 |
| `test/lib/fixtures/lifetime.h` | `test/lib/kvm-window/win32/kvm_window_capture_contract_smoke.c` | 8 |
| `test/lib/fixtures/window_frame.h` | `test/lib/integration/kvm_window_modal_smoke.c` | 5 |
| `test/lib/fixtures/window_frame.h` | `test/lib/integration/kvm_window_retirement_smoke.c` | 1 |
| `test/lib/fixtures/window_frame.h` | `test/lib/kvm-window/kvm_frame_damage_mouse_smoke.c` | 1 |
| `test/lib/fixtures/window_frame.h` | `test/lib/kvm-window/win32/kvm_input_admission_smoke.c` | 1 |
| `test/lib/fixtures/window_frame.h` | `test/lib/kvm-window/win32/kvm_window_capture_contract_smoke.c` | 1 |
