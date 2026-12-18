# Unit ownership review

## Coverage ledger

Freeze the 189 unit registrations at d697b936. Review each name once,
including script gates and child programs. Cross-check tracked test sources
outside this set. Integrations and repository checks are supporting evidence.
Reviewers cover Lib, Emulator through x86, and SoftPC independently.
The coordinator reconciles evidence from providers outward. Keep each
behavior by default. Merge only shared setup, move only with a named
receiver, delete only after equivalent proof, and add only for an identified
missing observation. Complete when every name maps to its owner and
evidence and every action has a scope and disposition. P1 was read only. P2–P10 implement the approved test changes.

## Scope and findings

The installed Kitware 4.4.1 CTest JSON at this revision contains 224
entries. The 189 unit names and full commands are unique. 154 exercise
programs, 35 exercise package constraints and their controls. The other
16 integrations and 19 repository checks do not inflate these counts.
The 154 use 144 binaries and 133 distinct main sources. Eleven extra
binaries build the same entry for another CPU profile. Eleven different
device arguments share one executable. Four Lib registrations pass a
PROGRAM to fixtures/lifetime.cmake. Count the real child, including its
normal run and the 4, 4, 1 and 1 fault variants across the four wrappers.

The review traced direct Ninja object and archive inputs (excluding
order-only dependencies), then checked the recorded project includes
of all 150 unit test compilation objects with `ninja -t deps`. All 150
records were valid. No shared test reached an outer package. Static
archive membership cannot establish which symbols survive LTO. A
header dependency does not prove execution. Script gates count as
structural proof only. No tests, compiler instrumentation or guest
sessions ran during this review. This is a responsibility audit, not
a branch-coverage percentage or a proof of every input combination.

| Owner | Program runs | Gates | EXEs | Test C files | Nonblank lines |
| --- | ---: | ---: | ---: | ---: | ---: |
| Lib | 59 | 17 | 59 | 61 | 9726 |
| Emulator | 17 | 6 | 17 | 18 | 4074 |
| x86-debug | 6 | 6 | 6 | 6 | 1149 |
| x86-ibmpc | 4 | 6 | 4 | 4 | 463 |
| Compat | 15 | 0 | 15 | 14 | 2403 |
| XP mirror | 21 | 0 | 21 | 15 | 2533 |
| Machine | 30 | 0 | 20 | 16 | 10822 |
| Product | 2 | 0 | 2 | 2 | 274 |

Count each compiled unit test C source once under its path owner.
Include helpers such as the PCM probe. Exclude the App-wide fixture_pcm.c
and fixture_midi.c sinks, headers, scripts and integration-only files.
Lib Win32 display.c and retirement.c serve native integration drivers.
Keep storage/linux/file_lock_smoke.c for Linux only (test/lib/CMakeLists.txt
lines 78–80). Windows platform fakes do not demonstrate native Linux
locking. These five cases reconcile the other tracked C files outside
integration directories. Counts guide review, never deletion quotas.

## Decisions from inner providers outward

Keep every registration. A merge means one test facility or one set of
observations with every distinct stimulus retained. A move leaves an
observable consumer check wherever a real boundary is crossed. The
following actions use P1 source coordinates. Each needs a focused failing
control and positive replay before replacing any active observation.

### Lib

1. Types (1) keeps representation and conversion checks. Keep all 17
   package checks, including separate layout, naming, DAG, registration,
   test and source manifests and their deliberate rejection cases.
   A positive scan cannot prove rejection. Keep the Linux build check.
2. Base (11). **Add B1** to existing sync tests. In src/lib/base/sync.c
   lines 43–76 a cancellation slot shifts two event indexes, as used by
   src/emulator/machine/machine.c lines 396–408. Signal the second event
   and expect index 1. With cancellation already set and an event ready,
   check cancellation wins. Check the timeout leaves LIB_UINT32_MAX.
   Exercise the common operation in one fixture and both platform
   adapters only where selection behavior differs. Retain clocks, text,
   input identity, process directory and SHA tests.
3. Storage (7). **Add B2** in storage_read_smoke.c lines 14–67.
   The existing digest precedes the short-tail edit. On the same
   sixteen-page plus seven-byte fixture verify last-page offset, length
   seven and exact bytes. Revert one page to its original bytes and
   expect no visit for it. Reject the first changed page with NO_MEMORY,
   check propagation, no later visits or further reads, then retry.
   This covers medium.c lines 158–193 and the fallible capture_page in
   Compat media_snapshot.c. Keep read-count and base digest checks.
4. Audio (6). Preserve PCM stream ownership, lifecycle faults, MIDI
   framing and separate backend conversions. Retain the PCM owner's
   probe used by App. App does not need private stream access.
5. Console (3) and Console Broker (7). **Merge M1** only the Win32
   mutex allocation, accounting and contention observation in
   console/console_blocking_gate_smoke.c and
   console-broker/win32/broker_blocking_gate_smoke.c lines 7–33.
   Base owns the test facility. Keep each backend, macro binding and
   actual blocked-consumer assertion local. Keep reader cancellation,
   platform failures and output cleanup separate.
6. KVM Base (8), Console (6) and Window (10). **Merge M2** the common
   capture, key sequence and lifecycle stubs in
   kvm-console/win32/console_keyboard_lifetime_smoke.c lines 6–43
   and kvm-window/win32/window_keyboard_lifetime_smoke.c lines 26–63.
   KVM Base owns the test facility. Preserve clearing of borrowed source
   identities. Console records and window messages exercise different
   adapters, including partial rejection. Base still owns mailbox,
   exchange, cursor and generic input contracts. Preserve presentation
   geometry, damage, capture, shutdown and output failure checks.

For M1 and M2 prefer a narrow test-only interface in test/lib/fixtures,
with only the named pair admitted in test/verify_test_boundaries.cmake
lines 32–34 and 105–109. No public runtime helper. Delete duplicate
definitions only if net duplication falls and the negative boundary
tests still reject a third consumer. Otherwise retain local setup.

### Emulator

Keep all five Machine cases. Mouse contents, key queue capacity, lock
failure, worker execution and wait failure are separate observables.
Session keeps nine for synchronization, queue rollback, presentation
planning, closure, state transitions, input handoff, physical key identity,
frames and monitor requests. UI composition checks publication reuse
and concurrency. Product composition checks assembly rollback, and its
monitor owns the command lifecycle. Neither composition replaces the
other. Keep the six package checks on their own inputs. No confirmed
merge, move, deletion or missing behavior in this pass.

### x86-debug and x86-ibmpc

* **Add B3** to xasm32_smoke.c lines 53–83. The single-statement table
  fixes the default mode to 32 bits while product/command.c lines
  814–816 and 1751–1753 follow the guest. Compare independent expected
  bytes for MOV AX,1234 and MOV EAX,12345678 under both defaults.
  The 66 prefix changes sides. Include one supported memory operand.
  Keep paragraph labels, output failures, linear and segment bounds,
  machine leases, decoder digest, ModRM/SIB and guarded memory checks.
* **Delete D1** only repeated work in xasm32_bounds_smoke.c lines
  85–101. With one byte left, setting 0F cannot encode a secondary
  opcode. All 256 probes per mode read the same fourteen prefixes and
  final 0F. Keep an explicit truncated escape rejection once per mode
  and the original primary sweep. This removes 510 of 15,360 calls
  in these loops. Do not collapse distinct remaining lengths.
* Keep PC keyboard failure prefixes, debug-result errors, entry teardown
  and command extension collisions. No extra pause-toggle state table.
  Emulator session_monitor_smoke.c lines 306 onward already tests state
  selection. Integration command_provider_smoke.c lines 1019–1036
  verifies both real dispatch directions with the debug lease. If a
  standalone provider regression is established, test only provider
  routing in command_smoke.c. Retain each package's six checks.

### SoftPC providers and machine assembly

* **Move T1**. In Compat platform_failure_smoke.c keep the platform.c
  white-box substitution at line 121 and local contracts around
  383, 414 and 449. Give Machine test drivers the setup and the run,
  reset and create error propagation checks around 164, 473 and 503.
  Keep both CPU profiles. Expose only the required injection controls
  through a test contract if necessary. **Move T2**. Leave the actual
  DIB and text observations at text_console_compat_smoke.c with Compat,
  but let the outside harness own construction and teardown around
  155–174. Require a real text memory binding, not a substitute buffer.
  Remove the two file exceptions in tools/checks/x86_boundary.mjs
  only after real-path replay and a forbidden-import control.
* **Review L1**. Eight Compat registrations pull in Machine inputs, but
  only the two files above (three registrations) include its headers.
  Test removing the complete VM from parallel_failure, quick_time,
  audio_failure, hdd_media_failure and gfi_image_failure individually.
  Preserve real callbacks and prove the link and failure paths before
  pruning. No confirmed reverse call from these five. Keep first tone,
  first delivery, PCM acceptance and MIDI as different pipeline stages.
* **Move T3**. Seven mirror files use the Machine API for hardware
  setup. Move common create, reset and cleanup responsibility to an
  existing App-owned test driver where that removes direct outer use.
  Keep BIOS, bit index, x87 span and page, CHAIN2, CPU profile and TSS
  oracles with their respective providers. Separate the real wake
  scenario in cpu_profile_smoke.c lines 390–428 and debug resumption
  in tss_debug_smoke.c lines 137–247 from pure CPU checks. Machine
  owns those outer scenarios. Never put Machine calls behind a new
  forwarding header. Retain the six paired CPU entries and the queue,
  keycode, GDP, x87 layout, FM, mixer, MIDI and DSP state tests.
* **Move T4**. Return the seven direct painter bounds checks at
  machine/vga_frame_smoke.c line 789 to mirror host video tests.
  Return pure plane, GDP accessor and dirty-entry assertions around
  1977–2151 to the mirror C-VID owner. Keep BIOS writes through the
  actual machine, frame handoff, mode transitions and snapshot surface
  rebuild in Machine. Preserve both CPU executions. **Move T5**.
  The branch and return width matrices in checkpoint_smoke.c lines
  1283–1394 exercise CPU semantics without a checkpoint round trip.
  Place them with CCPU tests. Keep reentry, timeout, CPU side state,
  queue, PIC, SAS, PIT and controller archive checks with Machine.
* **Merge M3**. machine_smoke.c lines 17–29, 1133–1136 and 1157–1169
  and dual_media_smoke.c lines 13–32 and 47–57 repeat the same boot
  sector, break at 7C05h, marker at 500h and disk count at 475h.
  Keep one Machine-owned dual-media proof per CPU, preserving the
  current SPC386 witness. Keep single-media starts, CMOS, empty
  drive and failed replacement rollback. Do not drop a CPU case just
  because the standalone dual-media registration runs on the default.
* **Delete D2**. Commit 07ea75a3 removed twelve old controller scenarios.
  The two machine_smoke profiles now have nine unused image writers
  starting on lines 408, 460, 479, 502, 523, 547, 572, 589 and 609,
  five unused runners at 869, 1029, 1056, 1069 and 1083, and eleven
  unused paths at 1122–1132. Remove only these 245 + 11 physical
  lines, excluding blank separators. No executed checks are removed.
  Do not reinstate obsolete ROM expectations. Retain current PIO,
  partition reads and AH=15 capacity checks.
* **Add B4, subject to production confirmation**. In the existing
  partition or floppy probe, verify INT 13h AH=02 reading two different
  sectors in a single supported request, then AH=03 persistence on a
  disposable writable overlay. Check adjacent bytes and the unchanged
  base. Two AL=1 reads in partition_image_smoke.c lines 42–54 do not
  exercise that count. Confirm the current BIOS accepts the geometry
  before setting expectations. Do not assume a cross-track policy.
* Preserve all eleven device_contract arguments, including separate
  PIC, DMA, controller and sound observations at lines 2377–2431 and
  the cross-process sound save/load consumers. Do not split based on
  size alone. Keep PIT, IRQ, FDC, printer, serial, mouse, BOP, audio,
  lifecycle and snapshot-boundary checks. The four largest Machine
  sources account for 8,269 of 10,822 nonblank lines. Pure provider
  observations above are the actionable concentration.
* **Add B5**. Product config_smoke.c lines 40–55 checks parsing.
  snapshot_transaction_smoke.c lines 323, 373 and 424 starts with VM
  options. presentation_shutdown_smoke.c lines 108–124 uses defaults
  for sound. Verify the missing handoff in composed_machine.c lines
  25–33 with one nondefault configuration (A240 I7 D3, explicit RAM,
  different media modes and both empty and populated optional paths).
  Observe options at VM creation through the authorized assembly
  boundary. Prefer the existing composition driver if a Product unit
  would import Machine internals. Prove omission of a field fails.
  Keep extension and configuration tests. Do not repeat the full parser
  matrix or device protocol tests.

## Registration index

Each row retains the named check. Extra codes refer to the scoped
decisions above. The source is the test entry or driver script, relative
to the repository. Profile pairs and parameter cases remain explicit.
The index is a review snapshot only. CMake still owns registration.

### Lib registrations

| Retain | Source | Further review |
| --- | --- | --- |
| `lib.types/types_contract` | `test/lib/types/types_contract_smoke.c` | Keep |
| `lib.base/base_text` | `test/lib/base/base_text_smoke.c` | Keep |
| `lib.base/clock` | `test/lib/base/clock_smoke.c` | Keep |
| `lib.base/linux/clock_failure` | `test/lib/base/linux/clock_failure_smoke.c` | Keep |
| `lib.base/linux/keyboard_decode` | `test/lib/base/linux/keyboard_decode_smoke.c` | Keep |
| `lib.base/linux/sync` | `test/lib/base/linux/sync_smoke.c` | B1 |
| `lib.base/process_directory` | `test/lib/base/process_directory_smoke.c` | Keep |
| `lib.base/sha256` | `test/lib/base/sha256_smoke.c` | Keep |
| `lib.base/win32/clock_failure` | `test/lib/base/win32/clock_failure_smoke.c` | Keep |
| `lib.base/win32/keyboard_decode` | `test/lib/base/win32/keyboard_decode_smoke.c` | Keep |
| `lib.base/win32/keyboard_layout` | `test/lib/base/win32/keyboard_layout_smoke.c` | Keep |
| `lib.base/win32/sync` | `test/lib/base/win32/sync_smoke.c` | B1 |
| `lib.storage/linux/file` | `test/lib/storage/linux/file_smoke.c` | Keep |
| `lib.storage/storage_failure_output` | `test/lib/storage/storage_failure_output_smoke.c` | Keep |
| `lib.storage/storage_file_writer_binary` | `test/lib/storage/storage_file_writer_binary_smoke.c` | Keep |
| `lib.storage/storage_position` | `test/lib/storage/storage_position_smoke.c` | Keep |
| `lib.storage/storage_read` | `test/lib/storage/storage_read_smoke.c` | B2 |
| `lib.storage/storage_utf8` | `test/lib/storage/storage_utf8_smoke.c` | Keep |
| `lib.storage/win32/file` | `test/lib/storage/win32/file_smoke.c` | Keep |
| `lib.audio/midi/linux/output` | `test/lib/audio/midi/linux/output_smoke.c` | Keep |
| `lib.audio/midi/midi_output` | `test/lib/audio/midi/midi_output_smoke.c` | Keep |
| `lib.audio/midi/win32/output` | `test/lib/audio/midi/win32/output_smoke.c` | Keep |
| `lib.audio/pcm/linux/stream` | `test/lib/audio/pcm/linux/stream_smoke.c` | Keep |
| `lib.audio/pcm/stream` | `test/lib/audio/pcm/stream_smoke.c` | Keep |
| `lib.audio/pcm/win32/stream` | `test/lib/audio/pcm/win32/stream_smoke.c` | Keep |
| `lib.console/console_blocking_gate` | `test/lib/console/console_blocking_gate_smoke.c` | M1 |
| `lib.console/lib_console` | `test/lib/console/lib_console_smoke.c` | Keep |
| `lib.console/lib_console_event_gate` | `test/lib/console/lib_console_event_gate_smoke.c` | Keep |
| `lib.kvm-base/frame_exchange` | `test/lib/kvm-base/frame_exchange_smoke.c` | Keep |
| `lib.kvm-base/hotkey_policy` | `test/lib/kvm-base/hotkey_policy_smoke.c` | Keep |
| `lib.kvm-base/input_delivery` | `test/lib/kvm-base/input_delivery_smoke.c` | Keep |
| `lib.kvm-base/kvm_component_contract` | `test/lib/kvm-base/kvm_component_contract_smoke.c` | Keep |
| `lib.kvm-base/kvm_frame_lock` | `test/lib/kvm-base/kvm_frame_lock_smoke.c` | Keep |
| `lib.kvm-base/kvm_keyboard_lifetime` | `test/lib/kvm-base/kvm_keyboard_lifetime_smoke.c` | Keep |
| `lib.kvm-base/kvm_mailbox_selection` | `test/lib/kvm-base/kvm_mailbox_selection_smoke.c` | Keep |
| `lib.kvm-base/text_cursor` | `test/lib/kvm-base/text_cursor_smoke.c` | Keep |
| `lib.console-broker/broker_failure_output` | `test/lib/console-broker/broker_failure_output_smoke.c` | Keep |
| `lib.console-broker/console_broker` | `test/lib/console-broker/console_broker_smoke.c` | Keep |
| `lib.console-broker/linux/console` | `test/lib/console-broker/linux/console_smoke.c` | Keep |
| `lib.console-broker/win32/broker_blocking_gate` | `test/lib/console-broker/win32/broker_blocking_gate_smoke.c` | M1 |
| `lib.console-broker/win32/console` | `test/lib/console-broker/win32/console_smoke.c` | Keep |
| `lib.console-broker/win32/console_broker_cancel` | `test/lib/console-broker/win32/console_broker_cancel_smoke.c` | Keep |
| `lib.console-broker/win32/console_broker_reader_failure` | `test/lib/console-broker/win32/console_broker_reader_failure_smoke.c` | Keep |
| `lib.kvm-console/console_failure_output` | `test/lib/kvm-console/console_failure_output_smoke.c` | Keep |
| `lib.kvm-console/linux/component` | `test/lib/kvm-console/linux/component_smoke.c` | Keep |
| `lib.kvm-console/text_frame_contract` | `test/lib/kvm-console/text_frame_contract_smoke.c` | Keep |
| `lib.kvm-console/win32/console_keyboard_lifetime` | `test/lib/kvm-console/win32/console_keyboard_lifetime_smoke.c` | M2 |
| `lib.kvm-console/win32/kvm_console_retirement_barrier` | `test/lib/kvm-console/win32/kvm_console_retirement_barrier_smoke.c` | Keep |
| `lib.kvm-console/win32/kvm_shutdown_failure` | `test/lib/kvm-console/win32/kvm_shutdown_failure_smoke.c` | Keep |
| `lib.kvm-window/geometry` | `test/lib/kvm-window/geometry_smoke.c` | Keep |
| `lib.kvm-window/kvm_frame_copy` | `test/lib/kvm-window/kvm_frame_copy_smoke.c` | Keep |
| `lib.kvm-window/kvm_frame_damage_mouse` | `test/lib/kvm-window/kvm_frame_damage_mouse_smoke.c` | Keep |
| `lib.kvm-window/kvm_leaf_control_capacity` | `test/lib/kvm-window/kvm_leaf_control_capacity_smoke.c` | Keep |
| `lib.kvm-window/linux/component` | `test/lib/kvm-window/linux/component_smoke.c` | Keep |
| `lib.kvm-window/win32/kvm_input_admission` | `test/lib/kvm-window/win32/kvm_input_admission_smoke.c` | Keep |
| `lib.kvm-window/win32/kvm_window_capture_contract` | `test/lib/kvm-window/win32/kvm_window_capture_contract_smoke.c` | Keep |
| `lib.kvm-window/win32/modifier_state` | `test/lib/kvm-window/win32/modifier_state_smoke.c` | Keep |
| `lib.kvm-window/win32/window_keyboard_lifetime` | `test/lib/kvm-window/win32/window_keyboard_lifetime_smoke.c` | M2 |
| `lib.kvm-window/window_failure_output` | `test/lib/kvm-window/window_failure_output_smoke.c` | Keep |
| `lib.component-control-ownership` | `test/lib/component_dag_forbidden_include_smoke.cmake` | Keep |
| `lib.component-dag` | `src/lib/verify_component_dependencies.cmake` | Keep |
| `lib.component-dag-forbidden-include` | `test/lib/component_dag_forbidden_include_smoke.cmake` | Keep |
| `lib.component-dag-relative-include` | `test/lib/component_dag_forbidden_include_smoke.cmake` | Keep |
| `lib.component-dag-unknown-include` | `test/lib/component_dag_forbidden_include_smoke.cmake` | Keep |
| `lib.kvm-naming` | `src/lib/verify_kvm_naming.cmake` | Keep |
| `lib.kvm-naming-forbidden` | `test/lib/kvm_naming_forbidden_smoke.cmake` | Keep |
| `lib.linux-build-contract` | `src/lib/verify_linux_build_contract.cmake` | Keep |
| `lib.manifest` | `src/lib/verify_manifest.cmake` | Keep |
| `lib.test-boundaries` | `test/lib/../verify_test_boundaries.cmake` | Keep |
| `lib.test-boundaries-selftest` | `test/lib/../test_boundaries_selftest.cmake` | Keep |
| `lib.test-manifest` | `test/lib/../verify_manifest.cmake` | Keep |
| `lib.test-registration` | `test/lib/../registration_selftest.cmake` | Keep |
| `lib.test-types-boundary` | `test/lib/../verify_types_boundary.cmake` | Keep |
| `lib.test-types-boundary-selftest` | `test/lib/../types_boundary_selftest.cmake` | Keep |
| `lib.types-layout` | `src/lib/verify_types_layout.cmake` | Keep |
| `lib.types-layout-selftest` | `test/lib/types_layout_selftest.cmake` | Keep |

### Emulator registrations

| Retain | Source | Further review |
| --- | --- | --- |
| `emulator.machine/input_queue_capacity` | `test/emulator/machine/input_queue_capacity_smoke.c` | Keep |
| `emulator.machine/input_queue_mouse_fifo` | `test/emulator/machine/input_queue_mouse_fifo_smoke.c` | Keep |
| `emulator.machine/input_queue_ownership` | `test/emulator/machine/input_queue_ownership_smoke.c` | Keep |
| `emulator.machine/machine` | `test/emulator/machine/machine_smoke.c` | Keep |
| `emulator.machine/machine_wait` | `test/emulator/machine/machine_wait_smoke.c` | Keep |
| `emulator.session/control_reconciler` | `test/emulator/session/control_reconciler_smoke.c` | Keep |
| `emulator.session/control_state_matrix` | `test/emulator/session/control_state_matrix_smoke.c` | Keep |
| `emulator.session/physical_key_identity` | `test/emulator/session/physical_key_identity_smoke.c` | Keep |
| `emulator.session/presentation_plan` | `test/emulator/session/presentation_plan_smoke.c` | Keep |
| `emulator.session/reconciler` | `test/emulator/session/reconciler_smoke.c` | Keep |
| `emulator.session/session_frame` | `test/emulator/session/session_frame_smoke.c` | Keep |
| `emulator.session/session_monitor` | `test/emulator/session/session_monitor_smoke.c` | Keep |
| `emulator.session/session_queue_failure` | `test/emulator/session/session_queue_failure_smoke.c` | Keep |
| `emulator.session/sync` | `test/emulator/session/sync_smoke.c` | Keep |
| `emulator.ui/composition` | `test/emulator/ui/composition_smoke.c` | Keep |
| `emulator.product/composition` | `test/emulator/product/composition_smoke.c` | Keep |
| `emulator.product/monitor` | `test/emulator/product/monitor_smoke.c` | Keep |
| `emulator.corpus` | `src/emulator/verify_corpus.cmake` | Keep |
| `emulator.manifest` | `src/emulator/verify_manifest.cmake` | Keep |
| `emulator.test-boundaries` | `test/emulator/../verify_test_boundaries.cmake` | Keep |
| `emulator.test-manifest` | `test/emulator/../verify_manifest.cmake` | Keep |
| `emulator.test-types-boundary` | `test/emulator/../verify_types_boundary.cmake` | Keep |
| `emulator.verifier-negative` | `test/emulator/verify_negative.cmake` | Keep |

### x86-debug registrations

| Retain | Source | Further review |
| --- | --- | --- |
| `x86-debug.product/linear` | `test/x86-debug/product/linear_smoke.c` | Keep |
| `x86-debug.product/machine` | `test/x86-debug/product/machine_smoke.c` | Keep |
| `x86-debug.product/output` | `test/x86-debug/product/output_smoke.c` | Keep |
| `x86-debug.xasm32/xasm32` | `test/x86-debug/xasm32/xasm32_smoke.c` | B3 |
| `x86-debug.xasm32/xasm32_bounds` | `test/x86-debug/xasm32/xasm32_bounds_smoke.c` | D1 |
| `x86-debug.xasm32/xasm32_contract` | `test/x86-debug/xasm32/xasm32_contract_smoke.c` | Keep |
| `x86-debug.corpus` | `src/x86-debug/verify_corpus.cmake` | Keep |
| `x86-debug.corpus-negative` | `test/x86-debug/verify_negative.cmake` | Keep |
| `x86-debug.manifest` | `src/x86-debug/verify_manifest.cmake` | Keep |
| `x86-debug.test-boundaries` | `test/x86-debug/../verify_test_boundaries.cmake` | Keep |
| `x86-debug.test-manifest` | `test/x86-debug/../verify_manifest.cmake` | Keep |
| `x86-debug.test-types-boundary` | `test/x86-debug/../verify_types_boundary.cmake` | Keep |

### x86-ibmpc registrations

| Retain | Source | Further review |
| --- | --- | --- |
| `x86-ibmpc.product/command` | `test/x86-ibmpc/product/command_smoke.c` | Keep |
| `x86-ibmpc.product/debug_result` | `test/x86-ibmpc/product/debug_result_smoke.c` | Keep |
| `x86-ibmpc.product/entry` | `test/x86-ibmpc/product/entry_smoke.c` | Keep |
| `x86-ibmpc.product/keyboard` | `test/x86-ibmpc/product/keyboard_smoke.c` | Keep |
| `x86-ibmpc.corpus` | `src/x86-ibmpc/verify_corpus.cmake` | Keep |
| `x86-ibmpc.corpus-negative` | `test/x86-ibmpc/verify_negative.cmake` | Keep |
| `x86-ibmpc.manifest` | `src/x86-ibmpc/verify_manifest.cmake` | Keep |
| `x86-ibmpc.test-boundaries` | `test/x86-ibmpc/../verify_test_boundaries.cmake` | Keep |
| `x86-ibmpc.test-manifest` | `test/x86-ibmpc/../verify_manifest.cmake` | Keep |
| `x86-ibmpc.test-types-boundary` | `test/x86-ibmpc/../verify_types_boundary.cmake` | Keep |

### Compat registrations

| Retain | Source | Further review |
| --- | --- | --- |
| `app-softpc/compat/audio_failure_smoke` | `test/app-softpc/compat/audio_failure_smoke.c` | L1 |
| `app-softpc/compat/audio_first_delivery_smoke` | `test/app-softpc/compat/audio_first_delivery_smoke.c` | Keep |
| `app-softpc/compat/audio_first_tone_smoke` | `test/app-softpc/compat/audio_first_tone_smoke.c` | Keep |
| `app-softpc/compat/ccpu/host_environment_smoke` | `test/app-softpc/compat/ccpu/host_environment_smoke.c` | Keep |
| `app-softpc/compat/gfi_image_failure_smoke` | `test/app-softpc/compat/gfi_image_failure_smoke.c` | L1 |
| `app-softpc/compat/hdd_media_failure_smoke` | `test/app-softpc/compat/hdd_media_failure_smoke.c` | L1 |
| `app-softpc/compat/media_snapshot_smoke` | `test/app-softpc/compat/media_snapshot_smoke.c` | Keep |
| `app-softpc/compat/mirror_types_smoke` | `test/app-softpc/compat/mirror_types_smoke.c` | Keep |
| `app-softpc/compat/parallel_failure_smoke` | `test/app-softpc/compat/parallel_failure_smoke.c` | L1 |
| `app-softpc/compat/platform_failure_smoke` | `test/app-softpc/compat/platform_failure_smoke.c` | T1 |
| `app-softpc/compat/platform_failure_smoke_spc386` | `test/app-softpc/compat/platform_failure_smoke.c` | T1 |
| `app-softpc/compat/quick_time_smoke` | `test/app-softpc/compat/quick_time_smoke.c` | L1 |
| `app-softpc/compat/sb_midi_smoke` | `test/app-softpc/compat/sb_midi_smoke.c` | Keep |
| `app-softpc/compat/sb_pcm_smoke` | `test/app-softpc/compat/sb_pcm_smoke.c` | Keep |
| `app-softpc/compat/text_console_compat_smoke` | `test/app-softpc/compat/text_console_compat_smoke.c` | T2 |

### XP mirror registrations

| Retain | Source | Further review |
| --- | --- | --- |
| `app-softpc/softpc.new/base/ccpu386/bios_access_smoke` | `test/app-softpc/softpc.new/base/ccpu386/bios_access_smoke.c` | T3 |
| `app-softpc/softpc.new/base/ccpu386/bios_access_spc386` | `test/app-softpc/softpc.new/base/ccpu386/bios_access_smoke.c` | T3 |
| `app-softpc/softpc.new/base/ccpu386/bit_index_spc386` | `test/app-softpc/softpc.new/base/ccpu386/bit_index_smoke.c` | T3 |
| `app-softpc/softpc.new/base/ccpu386/bit_index_spc486` | `test/app-softpc/softpc.new/base/ccpu386/bit_index_smoke.c` | T3 |
| `app-softpc/softpc.new/base/ccpu386/cpu_profile_spc386` | `test/app-softpc/softpc.new/base/ccpu386/cpu_profile_smoke.c` | T3 |
| `app-softpc/softpc.new/base/ccpu386/cpu_profile_spc486` | `test/app-softpc/softpc.new/base/ccpu386/cpu_profile_smoke.c` | T3 |
| `app-softpc/softpc.new/base/ccpu386/tss_debug_spc386` | `test/app-softpc/softpc.new/base/ccpu386/tss_debug_smoke.c` | T3 |
| `app-softpc/softpc.new/base/ccpu386/tss_debug_spc486` | `test/app-softpc/softpc.new/base/ccpu386/tss_debug_smoke.c` | T3 |
| `app-softpc/softpc.new/base/ccpu386/x87_page_spc386` | `test/app-softpc/softpc.new/base/ccpu386/x87_page_smoke.c` | T3 |
| `app-softpc/softpc.new/base/ccpu386/x87_page_spc486` | `test/app-softpc/softpc.new/base/ccpu386/x87_page_smoke.c` | T3 |
| `app-softpc/softpc.new/base/ccpu386/x87_span_spc386` | `test/app-softpc/softpc.new/base/ccpu386/x87_span_smoke.c` | T3 |
| `app-softpc/softpc.new/base/ccpu386/x87_span_spc486` | `test/app-softpc/softpc.new/base/ccpu386/x87_span_smoke.c` | T3 |
| `app-softpc/softpc.new/base/cvidc/chain2_rule_smoke` | `test/app-softpc/softpc.new/base/cvidc/chain2_rule_smoke.c` | T3 |
| `app-softpc/softpc.new/base/cvidc/gdp_state_smoke` | `test/app-softpc/softpc.new/base/cvidc/gdp_state_smoke.c` | Keep |
| `app-softpc/softpc.new/base/system/queue_archive_smoke` | `test/app-softpc/softpc.new/base/system/queue_archive_smoke.c` | Keep |
| `app-softpc/softpc.new/host/inc/x87_layout_smoke` | `test/app-softpc/softpc.new/host/inc/x87_layout_smoke.c` | Keep |
| `app-softpc/softpc.new/host/src/keycode_smoke` | `test/app-softpc/softpc.new/host/src/keycode_smoke.c` | Keep |
| `app-softpc/softpc.new/host/src/sb_fm_smoke` | `test/app-softpc/softpc.new/host/src/sb_fm_smoke.c` | Keep |
| `app-softpc/softpc.new/host/src/sb_midi_smoke` | `test/app-softpc/softpc.new/host/src/sb_midi_smoke.c` | Keep |
| `app-softpc/softpc.new/host/src/sb_mixer_smoke` | `test/app-softpc/softpc.new/host/src/sb_mixer_smoke.c` | Keep |
| `app-softpc/softpc.new/host/src/sound_state_smoke` | `test/app-softpc/softpc.new/host/src/sound_state_smoke.c` | Keep |

### Machine registrations

| Retain | Source | Further review |
| --- | --- | --- |
| `app-softpc/machine/bop_smoke` | `test/app-softpc/machine/bop_smoke.c` | Keep |
| `app-softpc/machine/checkpoint_smoke` | `test/app-softpc/machine/checkpoint_smoke.c` | T5 |
| `app-softpc/machine/device_contract_cmos` | `test/app-softpc/machine/device_contract_smoke.c` | Keep |
| `app-softpc/machine/device_contract_descriptor` | `test/app-softpc/machine/device_contract_smoke.c` | Keep |
| `app-softpc/machine/device_contract_disk` | `test/app-softpc/machine/device_contract_smoke.c` | Keep |
| `app-softpc/machine/device_contract_dma` | `test/app-softpc/machine/device_contract_smoke.c` | Keep |
| `app-softpc/machine/device_contract_eoi` | `test/app-softpc/machine/device_contract_smoke.c` | Keep |
| `app-softpc/machine/device_contract_irq` | `test/app-softpc/machine/device_contract_smoke.c` | Keep |
| `app-softpc/machine/device_contract_memory` | `test/app-softpc/machine/device_contract_smoke.c` | Keep |
| `app-softpc/machine/device_contract_rom` | `test/app-softpc/machine/device_contract_smoke.c` | Keep |
| `app-softpc/machine/device_contract_sb_archive` | `test/app-softpc/machine/device_contract_smoke.c` | Keep |
| `app-softpc/machine/device_contract_sb_commands` | `test/app-softpc/machine/device_contract_smoke.c` | Keep |
| `app-softpc/machine/device_contract_sb_dma` | `test/app-softpc/machine/device_contract_smoke.c` | Keep |
| `app-softpc/machine/dual_media_smoke` | `test/app-softpc/machine/dual_media_smoke.c` | M3 |
| `app-softpc/machine/fdc_smoke` | `test/app-softpc/machine/fdc_smoke.c` | Keep |
| `app-softpc/machine/irq_smoke` | `test/app-softpc/machine/irq_smoke.c` | Keep |
| `app-softpc/machine/irq_spc386` | `test/app-softpc/machine/irq_smoke.c` | Keep |
| `app-softpc/machine/lifecycle_smoke` | `test/app-softpc/machine/lifecycle_smoke.c` | Keep |
| `app-softpc/machine/machine_smoke` | `test/app-softpc/machine/machine_smoke.c` | M3 D2 |
| `app-softpc/machine/machine_spc386` | `test/app-softpc/machine/machine_smoke.c` | M3 D2 |
| `app-softpc/machine/mouse_smoke` | `test/app-softpc/machine/mouse_smoke.c` | Keep |
| `app-softpc/machine/partition_image_smoke` | `test/app-softpc/machine/partition_image_smoke.c` | B4 |
| `app-softpc/machine/pit_smoke` | `test/app-softpc/machine/pit_smoke.c` | Keep |
| `app-softpc/machine/pit_spc386` | `test/app-softpc/machine/pit_smoke.c` | Keep |
| `app-softpc/machine/printer_smoke` | `test/app-softpc/machine/printer_smoke.c` | Keep |
| `app-softpc/machine/serial_smoke` | `test/app-softpc/machine/serial_smoke.c` | Keep |
| `app-softpc/machine/snapshot_boundary_smoke` | `test/app-softpc/machine/snapshot_boundary_smoke.c` | Keep |
| `app-softpc/machine/sound_smoke` | `test/app-softpc/machine/sound_smoke.c` | Keep |
| `app-softpc/machine/vga_frame_smoke` | `test/app-softpc/machine/vga_frame_smoke.c` | T4 |
| `app-softpc/machine/vga_frame_spc386` | `test/app-softpc/machine/vga_frame_smoke.c` | T4 |

### Product registrations

| Retain | Source | Further review |
| --- | --- | --- |
| `app-softpc/product/config_smoke` | `test/app-softpc/product/config_smoke.c` | B5 |
| `app-softpc/product/extensions_smoke` | `test/app-softpc/product/extensions_smoke.c` | Keep |

## Delivery ledger

P2 B1/B2, P3 M1/M2, P4 B3/D1, P5 T1/T2/L1, P6 T3, P7 T4/T5,
P8 M3/D2/B4, P9 B5 and P10 reconciliation proceed in order. Preserve
all P1 behaviors. Only test packages are unfrozen. Independent scratch
owners prepare Lib, Compat and mirror patches. The coordinator reviews
and verifies each change before the final full qualification.

### P2

B1 and B2 extend existing Base and Storage tests. Six focused cases
passed including both sync adapters, storage_read and three gates.
Isolated wrong-event, wrong-tail-length and continuing-callback controls
failed as intended. The changed-data control also hit the earlier read
comparison. No production or registration change.

### P3

M1 and M2 share Base mutex instrumentation and KVM Base capture in
two test-only fixtures. Each admits exactly two adapter sources. The
existing verifier self-test accepts the intended consumers and rejects
other files in the same directories. Ten focused cases passed. The
adapters retain their own inputs and failure assertions.

### P4

B3 now checks both default sizes and DS:[BX+SI]. The initial bare
[BX+SI] spelling failed the assembler case (44/45). Isolated assembly
confirmed the required segment syntax and 8B00 versus 67668B00.
Forcing the old 32-bit default then failed with code 14. D1 uses one
map sweep and checks the final truncated escape once per mode, saving
510 calls. All 45 Emulator and x86 cases passed on replay.

### P5

T1/T2 split platform fault injection and DIB observations from the
Machine drivers. The two platform_failure registrations and one
text_console_compat registration move from compat to machine. Former
exceptions are rejected for includes and raw calls. L1 removed VM and
audio sink inputs from parallel_failure. Isolated link trials for the
other four required clock, PPI, disk or DMA services and Machine debug
callbacks. Keep those real services. Both CPU drivers and all fifteen
affected units plus two boundary checks passed.

### P6

T3 uses one Machine-owned processor fixture. BIOS and CHAIN2 keep
direct mirror probes and a common outer driver. CPU profile, TSS debug,
bit index, x87 span and page actually reset and run a machine, so both
profiles of each now register under machine rather than the mirror.
Keep one execution path per case. Thirteen cases and the source gate
passed. The updated gate and its negative controls also passed, rejecting
outer Machine includes and calls from mirror tests.

### P7

T4 relocates seven direct video probes to the mirror test owner.
All seven bodies compared equal. T5 corrects the P1 assumption that
the width matrices were isolated CPU probes. Both use Machine reset,
physical writes and trace, so the Machine CPU profile now runs them
on both CPUs instead of checkpoint alone. Both bodies matched after
substituting the machine parameter. Seven cases passed, including
SPC386 and SPC486 CPU profiles (4.41 and 4.38 seconds).

### P8

M3 keeps the boot marker and fixed disk count on both machine profiles.
The replacement test still executes the initial boot, checks CMOS and
the replacement after a rejected mount. Both use one sector writer.
D2 removes only the uncalled helpers and unused paths identified above.
B4 used current BIOS reads of two sectors, copied logical data to a
primary sector through AH=03, then checked a three-sector readback and
the unchanged base. A one-sector substitution and an omitted write
independently failed the byte comparison in isolation. All seven focused
tests passed. Test diff +44/-337.

### P9

B5 extends config_smoke with real Product composition. Only the App
test fixture observes vm_create, including A240 I7 D3, two RAM sizes,
media modes and absent or populated paths. It returns distinct errors
before opening devices. The existing presentation integration retains
the successful handoff. Five cases passed. Removing only the sound
assignment in a disposable composition copy failed the new assertion.

### P10

The P1 registration index is historical. Reconcile its 189 unit names
by applying exactly the three P5 and ten P6 owner changes. Compat now
has 12, mirror 11 and Machine 43. Other counts are unchanged. No test
was removed. The configured 224 commands and all properties matched
after renaming those working directories. The 154 program runs still
use 144 binaries. Rechecked all 159 valid test object dependency
records and shared link closures. No outward shared edges or Machine
headers in Compat or mirror test objects. A scan of non-integration C
tests found no remaining definition-only static functions by the P1
single-token heuristic. No claim of native Linux or branch coverage.

Against be3a946a, git diff -M --numstat for test gives +1219/-1382,
including manifests and gates. Test C and headers alone give +1199/-1373
across 37 changed paths with renames. Root CMake and tools give +41/-48.
No src changes, product performance or ABI changes. Shared changes are
test-only. Measured C complexity on the union of changed C and header
paths before and after, counting one per function body plus if, for,
while, case, conditional operator and logical conjunction/disjunction
outside comments and strings. This source estimate includes test checks
and excludes macro expansion. Total 1696 to 1682, peak unchanged at 38.
The bounds main fell from 18 to 9. Individual sync and storage tests
grew for new observations. Keep real reset paths and independent
negative controls. Test-only providers own instrumentation while
Machine owns orchestration and Product supplies configuration.

Parallel isolation let the coordinator replay focused controls in order
before one final large five. Configuration and the changed cached build
took 54.610 s (62 steps), unchanged rebuild 5.451 s, parallel publication
3.444 s. Both stale timestamps were rejected. The fresh compiler stamp
and SHA-256 matched the candidate and both published copies. INIs were
unchanged. CTest took 78.85 s, 189 units, 16 integrations and 19 checks
all passed with no skips or retries. Through inventory and testing the
run took 142.859 s before Git operations. This included changed links,
not an unchanged warm run. Candidate SHA-256
`ff9b1934ec43942a36569b795082a207af18d6be3164b525895a21e2b6677c0a`.

Owner accepted S31 through 019bbd31. T106 remains open.
