# Repository test review

## P1 audit

Freeze at ef926776. Review every tracked test path, every configured Release CTest name including repository checks, their drivers and production dependencies. Retain each under its current owner unless a specific recommendation below names the behavior, receiving owner and proof. Count amendments separately from registrations. Complete when the inventory agrees with the retained execution and the five dispositions and eight review areas have evidence or explicit limits. No changes to runtime or verification. [Remaining plan](../history/M9-T106-S75-pc-policy.md#remaining-plan) resumes at S79.

## Coverage ledger

Windows Release, ef926776. Read the generated CTestTestfile tree recursively, compare name and label totals with CTest JSON and the S77 P9 record, then join direct executables to Ninja link statements. Each current identity has a positive execution count in CTest cost history. Historical counters do not establish the outcome of a particular run. Listing tests refreshed LastTest.log, so individual final-run results were not reconstructed. No new runs or timing claims.

### Structural screen

| test subtree | Paths | C/H | Lines | Functions | CC | Peak and function |
|---|---:|---:|---:|---:|---:|---|
| lib | 91 | 72 | 7840 | 338 | 1454 | 27 output_smoke.c / main |
| kvm | 43 | 34 | 6447 | 203 | 1235 | 27 publisher_smoke.c / main |
| emulator | 25 | 20 | 5027 | 206 | 1009 | 36 presentation_smoke.c / main |
| x86-debug | 9 | 6 | 1291 | 31 | 345 | 71 linear_smoke.c / main |
| ibmpc-product | 7 | 4 | 683 | 32 | 225 | 24 entry_smoke.c / ibmpc_product_dispose |
| app-softpc | 69 | 69 | 17335 | 518 | 2954 | 39 device_contract_smoke.c / verify_sb_completion |
| integration | 14 | 12 | 3464 | 125 | 632 | 20 package_smoke.c / package_window_restart |

The two root entries are README.md and suite.c.in. Across 260 paths, 217 C/H files have 42,087 lines, 1,453 recognized function bodies and lexical CC 7,854. Count non-expanded C after removing comments, literals and directives, one per recognized function plus if, for, while, case, conditional and short-circuit operators. This includes assertion predicates and inactive branches. The other 43 paths cover registration, documentation, manifests, templates, fixtures and checks. Retain them by path under their existing owners unless listed below. Of 181 C files, 177 occur in the Windows Ninja graph by path. KVM frontend_smoke.c is compiled by integration/standalone.cmake. Lib storage/linux/{file_lock_smoke,utf8}.c and types/linux/guard.c are platform selections. Linux-named substitute tests on Windows are not a Linux build.

### Per-registration disposition

Retain the behavior of every listed suffix under its prefix. The exception lists specify proposed refinements and receivers. Fault driver and contract script are both unit labels. The archive marker means a direct test driver has libsoftpc-machine on its Ninja link edge, not that every member is extracted. Script children are separate.

| Prefix | Role | Count | Suffixes |
|---|---|---:|---|
| app-softpc/compat/ | unit + Machine archive | 2 | `quick_time_smoke`, `gfi_image_failure_smoke` |
| app-softpc/compat/ | unit | 10 | `parallel_failure_smoke`, `mirror_types_smoke`, `media_snapshot_smoke`, `ccpu/host_environment_smoke`, `audio_first_tone_smoke`, `audio_first_delivery_smoke`, `sb_pcm_smoke`, `sb_midi_smoke`, `audio_failure_smoke`, `hdd_media_failure_smoke` |
| app-softpc/machine/ | unit + Machine archive | 46 | `machine_smoke`, `debug_watch_smoke`, `lifecycle_smoke`, `checkpoint_smoke`, `event_queue_smoke`, `keyboard_smoke`, `dual_media_smoke`, `irq_smoke`, `pit_smoke`, `fdc_smoke`, `printer_smoke`, `serial_smoke`, `mouse_smoke`, `bop_smoke`, `x87_span_spc486`, `x87_page_spc486`, `bit_index_spc486`, `sound_smoke`, `vga_frame_smoke`, `text_console_compat_smoke`, `cpu_profile_spc486`, `tss_debug_spc486`, `machine_spc386`, `debug_watch_spc386`, `keyboard_spc386`, `x87_span_spc386`, `x87_page_spc386`, `bit_index_spc386`, `irq_spc386`, `pit_spc386`, `cpu_profile_spc386`, `tss_debug_spc386`, `vga_frame_spc386`, `device_contract_dma`, `device_contract_memory`, `device_contract_disk`, `device_contract_rom`, `device_contract_descriptor`, `device_contract_cmos`, `device_contract_eoi`, `device_contract_irq`, `device_contract_sb_dma`, `device_contract_sb_commands`, `device_contract_sb_archive`, `platform_failure_smoke`, `platform_failure_smoke_spc386` |
| app-softpc/machine/ | unit | 1 | `snapshot_boundary_smoke` |
| app-softpc/product/ | unit | 2 | `extensions_smoke`, `config_smoke` |
| app-softpc/softpc.new/ | unit + Machine archive | 4 | `base/cvidc/chain2_rule_smoke`, `base/ccpu386/bios_access_smoke`, `base/ccpu386/bios_access_spc386`, `host/src/sb_fm_smoke` |
| app-softpc/softpc.new/ | unit | 7 | `host/src/keycode_smoke`, `host/inc/x87_layout_smoke`, `base/cvidc/gdp_state_smoke`, `base/system/queue_archive_smoke`, `host/src/sound_state_smoke`, `host/src/sb_mixer_smoke`, `host/src/sb_midi_smoke` |
| checks/ | gate | 20 | `standalone_source_boundary`, `documentation_links`, `mirror_projection`, `cvid_local_storage`, `cvid_templates`, `build_cleanup/selftest`, `lib_types_base_convergence`, `lib_types_base_convergence_negative`, `kvm_naming`, `documentation_governance`, `documentation_governance/selftest`, `win32_presentation_manifest`, `xp_mirror`, `xp_mirror/selftest`, `inward_component_boundaries`, `inward_component_boundaries/selftest`, `x86_boundary_negative`, `qualification`, `test_registration`, `build_ownership_negative` |
| emulator.control/ | unit | 1 | `control` |
| emulator.machine/ | unit | 4 | `input_queue_mouse_fifo`, `input_queue_ownership`, `input_queue_capacity`, `machine_wait` |
| emulator.product/ | unit | 3 | `composition`, `monitor`, `machine` |
| emulator.session/ | unit | 10 | `sync`, `session_queue_failure`, `presentation_plan`, `reconciler`, `control_state_matrix`, `control_reconciler`, `physical_key_identity`, `session_frame`, `session_monitor`, `presentation` |
| integration/app-softpc/ | desktop | 2 | `package_smoke`, `package_smoke/compact_console` |
| integration/app-softpc/ | integration | 11 | `sound_delivery_smoke`, `sb_executor_smoke`, `snapshot_transaction_smoke`, `snapshot_cross_process`, `sb_archive_cross_process`, `partition_image_smoke`, `runtime_smoke`, `runtime_restart_boot_smoke`, `runtime_input_continuation_smoke`, `command_provider_smoke`, `presentation_shutdown_smoke` |
| integration/app-softpc/ | native audio | 2 | `audio_lifecycle_smoke`, `sb_midi_native_smoke` |
| kvm.base/ | unit | 9 | `kvm_component_contract`, `kvm_mailbox_selection`, `frame_exchange`, `publisher`, `text_cursor`, `hotkey_policy`, `input_delivery`, `kvm_frame_lock`, `kvm_keyboard_lifetime` |
| kvm.console/ | fault driver | 1 | `kvm_shutdown_failure` |
| kvm.console/ | unit | 5 | `text_frame_contract`, `console_failure_output`, `worker_unavailable`, `kvm_console_retirement_barrier`, `console_keyboard_lifetime` |
| kvm.integration/ | desktop | 4 | `kvm_window_retirement`, `kvm_window_modal`, `console_broker_display`, `kvm_frontend` |
| kvm.session/ | unit | 1 | `session` |
| kvm.window/ | fault driver | 1 | `kvm_window_capture_contract` |
| kvm.window/ | unit | 8 | `kvm_frame_copy`, `window_failure_output`, `geometry`, `component`, `kvm_leaf_control_capacity`, `kvm_frame_damage_mouse`, `kvm_input_admission`, `window_keyboard_lifetime` |
| lib.audio/ | fault driver | 1 | `pcm/stream` |
| lib.audio/ | unit | 5 | `midi/midi_output`, `midi/linux/output`, `pcm/linux/stream`, `pcm/win32/stream`, `midi/win32/output` |
| lib.base/ | unit | 13 | `clock`, `sha256`, `process_directory`, `base_text`, `linux/sync`, `linux/process_directory`, `linux/keyboard_decode`, `linux/clock_failure`, `win32/clock_failure`, `win32/keyboard_layout`, `win32/keyboard_decode`, `win32/sync`, `win32/process_directory` |
| lib.console-broker/ | unit | 3 | `broker_failure_output`, `console_broker`, `broker_blocking_gate` |
| lib.console/ | fault driver | 1 | `win32/console_cancel` |
| lib.console/ | unit | 6 | `lib_console`, `linux/console`, `lib_console_event_gate`, `win32/console_reader_failure`, `win32/console`, `console_blocking_gate` |
| lib.integration/ | native audio | 1 | `native_midi_output` |
| lib.storage/ | unit | 8 | `storage_file`, `storage_medium`, `storage_position`, `storage_read`, `storage_utf8`, `storage_failure_output`, `linux/file`, `win32/file` |
| lib.types/ | unit | 1 | `types_contract` |
| lib.window/ | unit | 1 | `win32/modifier_state` |
| x86-debug.product/ | unit | 3 | `output`, `linear`, `machine` |
| x86-debug.xasm32/ | unit | 3 | `xasm32`, `xasm32_contract`, `xasm32_bounds` |
| lib. | contract script | 14 | `test-boundaries`, `test-boundaries-selftest`, `test-registration`, `types-layout`, `test-manifest`, `manifest`, `linux-build-contract`, `component-dag`, `component-dag-forbidden-include`, `component-dag-relative-include`, `component-dag-unknown-include`, `types-layout-selftest`, `test-types-boundary`, `test-types-boundary-selftest` |
| kvm. | contract script | 9 | `test-boundaries`, `test-types-boundary`, `test-manifest`, `corpus`, `manifest`, `corpus-selftest`, `naming`, `naming-forbidden`, `test-boundaries-selftest` |
| emulator. | contract script | 6 | `test-boundaries`, `manifest`, `corpus`, `verifier-negative`, `test-types-boundary`, `test-manifest` |
| x86-debug. | contract script | 6 | `test-boundaries`, `corpus`, `corpus-negative`, `test-manifest`, `test-types-boundary`, `manifest` |
| ibmpc-product. | contract script | 10 | `test-boundaries`, `hotkey`, `debug_result`, `entry`, `command`, `corpus`, `corpus-negative`, `test-manifest`, `test-types-boundary`, `manifest` |

## Decisions and proposed order

These are review findings. No implementation or case removal is authorized. References below are relative to test/ unless prefixed by src/ or tools/. P2 onward is a proposal. All ten shared directories stay frozen. Preserve the [later stages](../history/M9-T106-S75-pc-policy.md#remaining-plan).

### Keep

- Lib. Keep Types representation, scalar and platform probes, Base time, text, input, task and digest tests. Keep portable and platform failure tests separate. The Storage read probe checks counts, partial tails, overlay and base digest, whereas platform file tests exercise distinct acquisition, locking and close failures. Keep PCM stream backpressure and worker faults separate from the outer observation fixture. The native MIDI case checks capability, capacity and teardown, even an unsupported result can pass. Do not count that as playback.
- KVM. Keep pure matcher and frame exchange contracts, Session routing, capture, focus, retirement, source identity, failure delivery and real desktop flows. The two leaves need distinct creation failure controls. Keep KVM shutdown and capture subprocess matrices. They use the actual fault index, unlike the Console cancellation issue below. A single suite registration is not a single assertion.
- Emulator. Keep Machine wait and queue white boxes, Session generation, monitor, queue failure, frame and presentation behavior, Control, Product composition, cleanup and explicit command tests. They exercise different handoffs. Keep the real publisher test even if its owner changes.
- x86-debug. Keep xasm32 normal vectors, guarded buffer access and direct writer boundaries. Keep linear transfer overlap, bad addresses and partial transfer counts. In ibmpc-product retain Entry teardown order, independent Hotkey, Command dispatch and Debug result handling.
- App. Keep the two Product tests, Compat replacements, mirror layout and rule coverage, CPU pairs, Machine device timing, lifecycle, media and snapshot checks. Retain the distinct parser and Compat tests both named sb_midi_smoke. Repeated pause and running-state calls in device_contract_smoke.c:1378 and the two MIDI probes test idempotence. Keep separate first-tone, worker-delivery, sound PPI and actual device lifetimes.
- Integrations. App has 15. Keep the PPI versus delivery and SB executor selectors isolated by process, real audio lifecycle and MIDI, transaction versus cross-process snapshot with media and empty drive, separate SB archive, partition boot, runtime state, restart/PIF, input continuation, command provider, presentation shutdown, normal and compact package cases. The last pair has different geometry and debugger expectations. Preserve real desktop KVM retirement, modal, Broker display and independent frontend plus Lib MIDI. Nine cases require interactive serialization (six desktop, three native audio). Keep native locks, eight slots, two processors for restart and frontend, CPU profile-specific selection and independent working directories.
- Keep all 20 repository checks. Coverage of mirror fidelity, template reproduction, source ownership, registration, documentation, cleanup and delivery is distinct from device behavior. Preserve positive checks and their deliberately failing controls.

### Merge candidates

| ID | Current evidence | Proposed receiver and acceptance |
|---|---|---|
| M1 | lib/base/linux/sync_smoke.c:137 and win32/sync_smoke.c:124 repeat six statements | Use the existing sync_contract_interface.h for cancellation precedence only. Both providers must prove cancelled index, auto-reset signal still available once and timeout next. Keep setup and OS errors separate. Skip if extra glue outweighs reuse. |
| M2 | emulator/session/presentation_plan_smoke.c:11,35-36 checks one fact twice | Replace two complementary flags with one exact expected console enum. Preserve all 13 rows and Window expectation. See A4. |
| M3 | ibmpc-product/hotkey_smoke.c:42-98 splits two chords and one rejection loop | Reuse the existing chord table for both rejection classes. Keep independent expected transitions and counts. See A6. |
| M4 | app-softpc/machine/machine_smoke.c:19-373 has 18 matched file write sequences | Use app-softpc/fixture_floppy_interface.h:16 softpc_test_write_image with the real 512-byte length. Keep guest code bytes and file length exact. Replacing six lines with one per sample saves about 90 lines before includes. Also check irq_smoke.c:205, lifecycle_smoke.c:53 and device_contract_smoke.c:2438 for signature or idle writer reuse. Do not rewrite the two 1024-byte HDD cases or turn the PIT zero image into bootable media. |
| M5 | machine_smoke.c:515/621 and :685/698 each duplicate a runner | Share the INT16/IRQ1 observation and the direct video/INT10 observation separately. Keep four programs, fresh machines, path-specific diagnostics, marker 1Eh and V/07h checks. |
| M6 | CMakeLists.txt:673 and test/kvm/CMakeLists.txt:100 call the same naming verifier on the same canonical root | Consider one execution per full selection in S79 only after proving coverage for standalone KVM and every layered delivery. Keep the forbidden-name probe and tools/checks/standalone_source_boundary.cmake:711 App scan on its different root. No unconditional deletion. |

### Ownership and migration

| ID | Finding | Decision |
|---|---|---|
| R1 | emulator/product/machine_smoke.c and machine_fixture.c exercise real Machine and KVM Base Publisher with a fake driver. The link line names Emulator Machine, KVM Base, Storage and Base, no Product implementation. | Move this combination to Emulator integration with its exact driver permission and remove the Product path exceptions. First separate any Machine-only expectations that must still run in small. Require small to retain those checks and full to cover all transitions, cancellation, frame and teardown cases. Keep the present registration if equivalent small coverage is not possible. Never introduce a Machine to KVM Base dependency. |
| R2 | Lib native Window mechanisms are exercised via test/lib/window/win32 helpers driven by KVM tests | Return only standalone OS conversion and native failure assertions to Lib when independently runnable. KVM still checks freeze, capture transitions, scale, frame, generation and ACK. Keep the native injector in Lib. Do not copy it or create a second display path. |
| R3 | app-softpc/fixture_vm.c:6-31 embeds Product-specific disk, path, memory and sound expectations in a VM substitute | Prefer expectations beside product/config_smoke.c if an existing legal value contract suffices. Keep the substitute at App scope. No Product import of machine/vm_interface.h or new pass-through API. Otherwise retain and document the current arrangement. |
| R4 | lib/README.md:42-43 assigns native I/O to Broker and omits Window in the responsibility table | Correct the guide to Console native I/O, Broker binding and isolation, Window native services. Keep test helpers under their owning service. |

### Delete candidates

No whole registration or file has proven zero unique value. Remove only the redundant second delta assignment in emulator/machine/input_queue_mouse_fifo_smoke.c:18, the duplicate flag and assertion after M2, and the superseded locals and runner blocks after M4/M5. Retire three repeated fault injections only as replacements in A1. No deletion of subprocesses, error cases, ownership checks, repeated real-device transitions, CPU variants, locks or timing oracles.

### Additions and priority

| ID | Evidence | Required positive and negative controls |
|---|---|---|
| A1 high | lib/CMakeLists.txt:103 passes four numbers via lib/fixtures/lifetime.cmake:9. console/win32/console_cancel_smoke.c:68-69,102 ignores argv and sets the same fail_wake. | Retain normal cancellation and four child processes. Distinguish stop signal failure, failed wake write, successful write with zero records and failed final wait while the reader is still outstanding. Prove the selected injection was reached before accepting exit 6 and the fatal marker. Also keep the completed-reader race and flush failure cleanup. Production src/lib/console/win32/reader.c:165-190 can clean up after an observed exit. Do not require a fatal result just because signaling failed. PCM uses one fault, KVM Console and Window actually decode the index. |
| A2 high | lib/support/register.cmake:115-123 checks presence of its own label, unlike tools/coverage.mjs:35-41. | Add a standalone configure probe in registration_selftest.cmake:86 for unit plus lib plus kvm. Reject multiple owners and incompatible execution classes, accept one owner plus legitimate resource labels. Preserve outer validation. Static discrepancy, no malformed configure attempted. |
| A3 high | emulator/machine/input_queue_mouse_fifo_smoke.c:13-26 pushes equal records. Swapping them is undetectable. | Keep both identical samples for non-coalescing and append a distinct opposite delta, button and origin. Verify semantic fields in order, no fourth event. Avoid reliance on padding. A reversed sequence must fail. |
| A4 high | Emulator plan currently accepts TEXT substituted for STATUS. KVM Session tests check raw routing, not the Emulator override in src/emulator/session/presentation_state.c:121. | Require TEXT for text takeover, STATUS for graphics with Console selected and control off, UNUSED when control suppresses status. Keep paused, stopped, error and no-frame rows. |
| A5 high | kvm/window/window_failure_output_smoke.c:6-15 and console/console_failure_output_smoke.c:7-13 supply several invalid values together. Short-circuit in src/kvm/window/window.c:37 and console/console.c:22 can mask a missing check. | Start with valid options, title and delivery. Invalidate options, delivery, each sink, title and content policy individually where applicable. Assert rejection and cleared sentinel output. Preserve valid create and unavailable-worker controls separately. |
| A6 | ibmpc-product/hotkey_smoke.c:8-15 counts only accepted events. src/ibmpc-product/hotkey.c:11-22 continues after INVALID_STATE. | Count attempts before refusal. For both chords at each prefix, require hard error to stop after the rejected attempt, INVALID_STATE to continue all six attempts, and exact accepted prefix without replay. Paused and mouse-only operations must attempt zero new keys. |
| A7 | x86-debug/xasm32/xasm32_contract_smoke.c:7-26 checks cursor/error only on successful writes. | In the existing 1/2/4-byte by 16-position matrix verify little-endian bytes plus unchanged prefix and suffix. Retain all overflow no-write checks. |
| A8 | app-softpc/product/config_smoke.c:85-111 covers three fullscreen/control combinations. | Add initial_full_screen=1 with console_control=0 in the same parse and compose path. Expect Window, fullscreen, control disabled. Preserve invalid numeric cases. |
| A9 | app-softpc/machine/snapshot_boundary_smoke.c ends after clock failure cleanup. | Restore the clock stub and reuse the same state through a successful begin, checkpoint and finish. Assert exact stop count, no implicit restart, cleared error and idle. Keep 999/1000 and nesting controls. No changes to save strategy. |
| A10 | Intermittent S77 failures were not present together on the last run. | Add diagnostics at package_smoke.c:600-607 (attach outcome and process state), lib/console-broker/display.c:44 (return and iteration), runtime_restart_boot_smoke.c:296-307 (separate submission, mode and prompt failure). Stage 3 spans several operations. Trace the first CLS from admission to guest consumption before assigning a cause. Preserve prompt row, palette, six transitions, timeout and locks. |
| A11 | tools/checks/x86_boundary.mjs checks typedef tags but misses bare struct definitions. src/lib/base/linux/sync.c:41 and win32/sync.c:36 define base_sync_linux_task and base_sync_win32_task. | Test bare struct, union and enum definitions, legal forward declarations and foreign uses. Qualify these two private tags and the Linux white-box reference only with separate production approval. The 398 exported definitions from S77 were a different population. |

### Eight-area assessment

1. Performance. No code, guest workload or benchmark changed. The first S77 full build took 93.155 seconds. Its final cached test phase took 41.512 seconds. They are different stages. No savings claimed from removing duplicate setup. Cost history spans different candidates.
2. Complexity. Use the structural screen above. Verify_sb_completion, presentation and linear transfer peaks include result checks. Share only repeated setup and table traversal. Preserve independent failure observations. No measured before/after delta in this audit.
3. Files and components. R1 is an ownership mismatch even though the current dependency is permitted via src/emulator/component_dependencies.cmake:19-22. R2 and R3 are conditional. Number of files alone does not justify moving a fixture.
4. Simplicity. M4 is the highest-confidence volume reduction. Keep independent host-specific cleanup in Lib Storage. Do not add a wrapper to save a few assertions.
5. Dependencies. Of 72 App units, 52 use 19 direct drivers linked with Machine archives (46 Machine, four mirror, two Compat). Thirteen of those cases explicitly select SPC386. The other 20 have no such direct edge. The 17-case machine driver, eight-case SPC386 driver and eleven unit selectors of the device driver account for 36. Sound and device drivers also expose integration selectors in separate processes. Keep profile and fault bindings. quick_time_smoke only consumes time from compat/platform.c:552-559, but that translation unit also owns lifecycle services. Treat narrower linkage as an S79 experiment requiring a real link map, not a reason to stub the clock. GFI needs controller registration, FM includes SB state and PIC, CHAIN2 needs real GDP and mapping. Compare the [previous scope](../history/M9-T106-S44-unit-link-scope.md) before attempting cuts.
6. Test correspondence. 205 unit labels include 160 direct executable invocations, four child-process drivers and 41 contract scripts. They are not 205 independent algorithm probes. The 20 integrations and 20 checks are additional. Sample density by distinct outcomes, not source lines. A1-A9 are test gaps or improvements, not reproduced product defects.
7. Execution. Parallel Lib, other shared and App owner reviews plus central integration and graph checks. Inspected registrations, working paths, shared EXE selectors and locks. No disabled name or ambiguous current owner found. Preserve diagnostics across retries. No measured branch coverage, archive extraction map, cross-host result or fresh reliability estimate.
8. Consistency. Keep the same constructor negatives on both KVM leaves and the same cancellation contract on both providers. Shared packages must work independently. Correct R4 and distinguish tag definitions from consumers in A11. No project-specific assumptions in public fixtures.

### Proposed implementation sequence

- P2 Lib contracts and registration (A1, A2, M1, R4).
- P3 KVM creation and native fixture ownership (A5, R2).
- P4 Emulator queues, exact routing and fixture ownership (A3, A4, M2, R1).
- P5 debugger and PC policy (A6, A7, M3).
- P6 App setup, configuration and recovery (A8, A9, M4, M5, R3).
- P7 diagnostics and separate naming-gate proof (A10, A11). Keep production renames outside a test-only authorization.
- P8 recheck all identities, negative controls, both profile drivers, standalone shared packages, full desktop and audio verification. Transfer M6 and link timing to S79. No new step is active until approved.

## P2-P8 verification

Owner approved the joint correction including affected shared packages. Baseline fd1b90e6. All P1 registration dispositions stand with these refinements.

- P2 A1/A2/M1/R4. Four isolated Console children now distinguish stop failure, wake failure, zero records written and final wait failure. Check the injection before accepting fatal exit. Reject mixed owners and execution classes at registration. Share cancellation priority, preserved signal and timeout assertions across providers. Correct the Lib guide.
- P3 A5/R2. Four Console and six Window invalid constructors isolate one cause apiece and check cleared output. Keep combined failures. Native injection and independent modifier tests already belong to Lib. Keep capture and failure sequences requiring live KVM policy in their joined tests.
- P4 A3/A4/M2/R1. Mouse FIFO checks A,A,B in order and empty after three, with distinct origin, buttons and movement. Compare named fields. Check the exact Console role and Window in all 13 plan rows. Keep the existing approved Product fixture binding. Moving the whole driver to integration would drop Machine stop and wake failure coverage from small. Splitting its real publisher lifecycle would duplicate setup.
- P5 A6/A7/M3. Both six-event chords now distinguish attempts from accepted events at every refusal position for hard errors and INVALID_STATE. Verify all 15 output bytes in each of 48 assembler cases including unchanged surroundings and overflow.
- P6 A8/A9/M4/M5/R3. Add fullscreen without Console control and successful checkpoint retry after clock failure. Share sector writes and two pairs of runners while keeping four programs, their paths, boot markers, disk lengths and blank PIT media. Keep VM expectations in the App substitute. Product has no independent permitted VM observation interface.
- P7 A10/A11. Report attach error and process evidence, Broker transition status and round, restart input submission and mode or prompt stage. First CLS goes through emulator_machine_enqueue_input, Machine queue pop, driver input, vm_keyboard_inject_machine_event, KeyMsgToKeyCode and softpc_machine_key_number. Admission does not prove DOS consumed the key. No historical failure attributed or timeout relaxed. The former gate accepted the injected base_sync_win32_task definition. Reject unqualified bare struct, union and enum definitions, permit forward references and foreign uses. Align only two private Base tags and their white-box consumers. The first standalone build caught two stale Win32 test casts, corrected before qualification.
- P8. Standalone ten-directory Release 138/138 in 33.01 s. Windows global full run-17275-998 matched all 245 unique ledger names exactly. Passed 20 checks, 205 units and 20 integrations including both CPU profiles, six desktop and three native audio cases. Both releases verified 9ca12cac6ea5037f375dbaa4aa5d731cd5601b5f2ea11dc8090f166c1694ef24 with unchanged INIs.

### Eight-area close review

1. Performance. Production edits are tag spelling only. No guest speed claim or benchmark.
2. Complexity. Lexical count per function starts at one and adds if, for, while, case, conditional and logical operators, ignoring comments, literals and directives. Changed production C stays 24 functions, sum 78, peak 17. Changed test C/H goes from 203 to 206 functions, sum 1293 to 1312, peak 39. Extra test branches distinguish injected failures and diagnostics.
3. Boundaries. No new files, executables or product interfaces. R1 through R4 resolved above.
4. Simplicity. Test C/H +243/-276 across 19 paths. Production C +9/-9. Reuse the existing writer and sync contract.
5. Direction. No new production dependencies, permission exceptions or mirror changes. Keep M6 and archive timing for S79.
6. Correspondence. Same identities, process isolation, CPU selections and native locks. Stronger observations within existing drivers. No measured branch coverage.
7. Efficiency. Parallel preparation and one joint qualification. Configure 2.161 s, cached build 13.688 s, rebuild 1.626 s, publish 1.296 s, tests 37.375 s. Stage sum 56.146 s excludes Git and independent verification.
8. Symmetry. Equivalent constructor negatives and provider contracts. Linux inspected only, no Linux execution claimed.

## P9-P13 symbol alignment

Continuation from a1eae342. Owner approved Lib, KVM and Emulator test and source naming enforcement, including required consumers. No production rename was needed. The component and directory identify the owner. Test-owned C symbols append test to that path before the role. Native private names include the platform. Implementations of a shared contract keep its declaring prefix. Lib Types retains its existing vocabulary.

| Group | Scope | C/H files changed | Identifier sites |
| --- | --- | ---: | ---: |
| P9 | Production audit and repository check | 0 | 0 |
| P10 | Lib fixtures and tests | 58 | 3757 |
| P11 | KVM fixtures and tests | 32 | 2756 |
| P12 | Emulator fixtures and tests | 17 | 2046 |
| P13 | App PCM and debugger file consumers | 3 | 11 |

The prior boundary check accepted a second file variable named extra after a valid kvm_base_test_count. Its new control rejects this exact declaration. Positive and negative samples also cover callbacks, aliases, tags, enumerators, macros, function prefixes, platform helpers, replacement bindings and main. The repository check scans source and test C/H files independently of the current build selection. The standalone fixture guard check and KVM self-test now use the fixtures directory. This is a lexical check of the project's C forms, not a compiler or proof of arbitrary macro expansions.

### P13 review

1. Performance. Production tree unchanged. No added runtime work or guest speed claim.
2. Complexity. Changed C/H functions 760 before and after, lexical sum 3806 and peak 36 unchanged. The JavaScript verifier has additional parsing and ownership decisions outside these counts.
3. Boundaries. No file moves or ownership changes. Keep the Console shutdown definition and its matching Broker declaration, ABI substitutes, field names and local variables. The two local enum constants in storage_read_smoke remain local.
4. Simplicity. Test C/H +6782/-6782. All 8570 changed sites match per-file identifier maps. No literal, comment, member access or control token changes. Longer names increase text size. No aliases or forwarding headers.
5. Direction. Only update consumers of existing test contracts, including the CMake printf binding. No new runtime or tool dependency. Independent Ctags inspection used locally only.
6. Correspondence. GCC preprocessing compared 104 Windows compile commands with the prior source after mapping renamed identifiers, including the compiler's underscore-prefixed assembler label for the printf substitute. All matched. Independent ten-directory Release passed 138/138 in 29.09 seconds. Global full run-20423-7773 matched 245 unique ledger names and passed 20 checks, 205 units and 20 integrations including desktop and native audio.
7. Execution. Three parallel component reviews. First standalone build caught the debugger's two file-probe uses. Updated both before qualifying. One full delivery. Configure 2.538 s, cached build 19.734 s, rebuild 2.063 s, publication 1.500 s, tests 38.358 s, stage sum 64.193 s excluding Git. Both releases verified 39b32488b02226b6ba32f520efb131565fb7d7c09f20f5d1b4837f2f1e5ba3da and preserved INIs.
8. Symmetry. Apply shared owner vocabulary to helpers, named types, globals, macros and providers. Preserve explicit test substitutes for real platform names. Linux reviewed statically only.
