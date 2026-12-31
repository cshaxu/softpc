## P1 Measurement and reconciliation

Base d1b6cec0. Three sequential tools/test.cmd L1 L2 runs with existing cached binaries and fresh work areas. Ten applicable checks passed each time. Two further isolated runs used the same loadTests, queue and prepare functions with only the three named L1 costs changed in memory (299 or 301 vs 300), CTest -j4, identical private desktop launchers and locks. No test source copies. All five JUnit sets equal the same 93 names, 465 passes, no skipped cases. Four concurrent slots, one per case. Wall measures the local CTest invocation only. The standalone entry includes other work and is not a full delivery.

| Run | L1 slot s | L2 slot s | Interactive slot s | Restart s | Package s | Wall s | Fixed-duration lower bound s |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| run-22047-10437 | 28.540 | 38.934 | 15.498 | 17.218 | 10.953 | 21.000 | 19.716 |
| run-22200-24092 | 28.345 | 39.236 | 15.944 | 16.972 | 11.280 | 21.410 | 19.469 |
| run-22289-19387 | 28.785 | 38.918 | 15.289 | 17.259 | 10.772 | 21.210 | 19.872 |
| s50-tail | 24.741 | 38.737 | 16.039 | 16.666 | 11.162 | 20.440 | 18.821 |
| s50-long | 24.130 | 38.425 | 15.927 | 16.409 | 11.368 | 21.700 | 18.513 |

## P2 L1 responsibility

Keep 2 product, 12 Compat, 21 mirror-facing and 38 Machine registrations. The complete per-case table below identifies the owner by registered path. Preserve separate CPU processes. Do not merge the eleven device_contract selectors merely because they share a binary. Each receives fresh device globals, memory mappings or interrupt state. Keep boot with two media separate from hot changes and rollback. First tone checks enqueue and idle cancellation, first delivery observes PCM. Separate MIDI parser, adapter and native delivery coverage.

- test/app-softpc/softpc.new/host/src/sb_fm_smoke.c. Keep all 524288 transitions and both non-destructive reads. The snapshot stores selected index and status. Candidate: preserve every control-register data case and one representative data byte for each other index and starting state. This means 8 × (256 + 255) = 4088 full SB round trips. Preserve next-write semantics. First verify all other data bytes have no additional saved effects. This reduces round trips by 99.22%, not necessarily elapsed time.
- test/app-softpc/machine/vga_frame_smoke.c lines 709–736. Try placing the 256 attributes in separate cells per font setting, restoring every cell. Keep single-cell change, stable-frame, glyph bank, underline and both CPU proofs. Attribute-loop time is unmeasured. Other VGA paths include BIOS, DAC, scanout and snapshot reconstruction. Do not assign the whole process cost to this loop.
- test/app-softpc/machine/cpu_profile_smoke.c. Review resets at 188, 241 and 341 against the following scenario starts at 197, 308 and 348. Remove only redundant cleanup resets after checking failure and teardown paths. Up to six calls across both profiles. Keep the independent privilege and stack cases.

## P3 and P4 Integration coverage and waits

Keep every L2 registration. The final table records each distinct obligation. In test/integration/app-softpc/runtime_restart_boot_smoke.c retain the initial DOS boot, restart from paused DOS and restart from running Windows, PIF transitions in both directions, echo, CLS, EXIT and generation checks. A prompt alone does not prove the CPU is idle. Keep the 1 s settling and 2 s CPU sample with 500 ms limit. About 2 s more is guest input pacing. Only try replacing a delay where the guest acknowledges the preceding action. Preserve busy-guest rejection and slow keyboard handoff. In win32/package_smoke.c the product starts once and polls for progress. Removing the 20 ms poll interval cannot save 11 s.

- runtime_smoke.c lines 94–122. Sample both stable frame and lifecycle counters over one 150 ms interval after settling. Preserve both comparisons and the initial stability search. Estimated 0.15 slot s only.
- runtime_input_continuation_smoke.c lines 43–49 and 80–114. The guest marker precedes vector installation. Move readiness after installation and prove first input delivery before removing the first 250 ms delay. Keep the negative observation after restart. The first 0x500 value is overwritten, but the read also asserts success. Drop only if the remaining probe covers the same access contract.
- test/app-softpc/machine/sound_smoke.c lines 194–221. Check effects of the first PIT observation before dropping an overwritten result. Try a bounded wait for 2048 frames only if the test still proves ongoing delivery and clean restart.

## P5 and P6 Scheduling and sensitivity

tools/test_queue.mjs admits all L1 before L2. The first L2 cannot start until at least 70 L1 finish. For fixed measured durations the lower bound is the greater of total slots divided by four and the shortest 70 L1 slot sum divided by four plus the longer of restart and the eight interactive tests combined. The extra native_desktop lock on six of these does not allow concurrent interactive tests. Baseline slack is at most 1.28–1.94 s under this model. This revises the earlier estimate based only on aggregate slot time.

Replay JUnit durations on four earliest-free slots in queue order, skipping blocked jobs until the interactive lock is released. Baseline predictions 20.934, 21.335, 21.104 s (within 0.11 s of CTest). Moving both vga_frame cases and sb_fm to the end of L1 predicts 20.348, 20.811, 20.237 s. Moving all three first predicts 23.294, 23.041, 23.539 s. Actual durations vary with contention. Each alternative ran once. Test alternating paired runs before changing COST. No persistent timing cache.

Sensitivity only, holding all other durations fixed in the original order. Subtracting 2 s from FM saves 0.27–0.89 s wall. Subtracting 3 s per VGA saves zero wall. Subtracting 1 s from restart alone saves 0–0.37 s. Reducing restart and package by 1 s each saves about 1 s. These are hypothetical changes, not achieved savings. Do not sum independent effects or extrapolate to a 25 s full delivery.

## P7 Decision and eight-area review

Keep 93 registrations, merge work within cases only, remove zero entire cases. First validate tail ordering and FM state equivalence, then shared runtime observation, then condition-based input and sound. Profile VGA phases before batching. Add assertions in existing cases for complete FM state and event counts, single-cell versus batch consistency, IRQ readiness and stale input, plus busy-loop rejection if timing changes. No new executable is justified.

Performance and execution cost are measured above. Complexity and size have zero executable delta. Ownership remains with existing tests. Simplicity favors a static ordering trial over a new scheduler. Coupling and public dependencies are unchanged. Correspondence uses exact JUnit names and separate CPU and product boundaries. Consistency preserves four slots, private desktops and process isolation. No production, test, gate, mirror or public package changes. No release or full-suite claim.

### Inventory with baseline times in seconds

All entries retained. Trial changes refer to the sections above. Times are per-process elapsed durations, not CPU time.

| Registration | Run 1 | Run 2 | Run 3 | Mean | Coverage or review |
| --- | ---: | ---: | ---: | ---: | --- |
| `app-softpc/product/extensions_smoke` | 0.043 | 0.046 | 0.076 | 0.055 | Keep owner-specific checks |
| `app-softpc/product/config_smoke` | 0.368 | 0.298 | 0.301 | 0.322 | Keep owner-specific checks |
| `app-softpc/machine/machine_smoke` | 0.667 | 0.657 | 0.734 | 0.686 | Keep owner-specific checks |
| `app-softpc/machine/debug_watch_smoke` | 0.030 | 0.032 | 0.054 | 0.039 | Keep owner-specific checks |
| `app-softpc/machine/lifecycle_smoke` | 0.052 | 0.053 | 0.058 | 0.055 | Keep owner-specific checks |
| `app-softpc/machine/checkpoint_smoke` | 1.232 | 1.238 | 1.325 | 1.265 | Keep owner-specific checks |
| `app-softpc/softpc.new/base/system/event_queue_smoke` | 0.049 | 0.047 | 0.053 | 0.050 | Keep owner-specific checks |
| `app-softpc/softpc.new/base/keymouse/keyboard_smoke` | 0.048 | 0.072 | 0.052 | 0.057 | Keep owner-specific checks |
| `app-softpc/machine/dual_media_smoke` | 0.091 | 0.072 | 0.079 | 0.081 | Keep owner-specific checks |
| `app-softpc/machine/irq_smoke` | 0.049 | 0.049 | 0.051 | 0.050 | Keep owner-specific checks |
| `app-softpc/machine/pit_smoke` | 0.170 | 0.168 | 0.199 | 0.179 | Keep owner-specific checks |
| `app-softpc/machine/fdc_smoke` | 0.444 | 0.462 | 0.509 | 0.472 | Keep owner-specific checks |
| `app-softpc/machine/printer_smoke` | 0.058 | 0.056 | 0.072 | 0.062 | Keep owner-specific checks |
| `app-softpc/machine/serial_smoke` | 0.065 | 0.068 | 0.076 | 0.070 | Keep owner-specific checks |
| `app-softpc/machine/mouse_smoke` | 0.080 | 0.083 | 0.096 | 0.086 | Keep owner-specific checks |
| `app-softpc/machine/bop_smoke` | 0.066 | 0.071 | 0.078 | 0.072 | Keep owner-specific checks |
| `app-softpc/softpc.new/base/ccpu386/x87_span_spc486` | 0.085 | 0.083 | 0.088 | 0.085 | Keep owner-specific checks |
| `app-softpc/softpc.new/base/ccpu386/x87_page_spc486` | 0.553 | 0.550 | 0.557 | 0.553 | Keep owner-specific checks |
| `app-softpc/softpc.new/base/ccpu386/bit_index_spc486` | 0.051 | 0.050 | 0.058 | 0.053 | Keep owner-specific checks |
| `app-softpc/compat/parallel_failure_smoke` | 0.042 | 0.041 | 0.210 | 0.098 | Keep owner-specific checks |
| `app-softpc/machine/sound_smoke` | 0.112 | 0.104 | 0.114 | 0.110 | Keep owner-specific checks |
| `app-softpc/softpc.new/host/src/keycode_smoke` | 0.076 | 0.039 | 0.042 | 0.052 | Keep owner-specific checks |
| `app-softpc/compat/mirror_types_smoke` | 0.037 | 0.047 | 0.035 | 0.040 | Keep owner-specific checks |
| `app-softpc/machine/vga_frame_smoke` | 8.209 | 8.046 | 8.078 | 8.111 | Profile attribute batching |
| `app-softpc/softpc.new/base/cvidc/chain2_rule_smoke` | 0.187 | 0.189 | 0.200 | 0.192 | Keep owner-specific checks |
| `app-softpc/machine/text_console_compat_smoke` | 0.074 | 0.096 | 0.077 | 0.082 | Keep owner-specific checks |
| `app-softpc/softpc.new/base/ccpu386/bios_access_smoke` | 0.071 | 0.058 | 0.055 | 0.062 | Keep owner-specific checks |
| `app-softpc/machine/cpu_profile_spc486` | 0.366 | 0.362 | 0.335 | 0.354 | Check reset pairs |
| `app-softpc/machine/tss_debug_spc486` | 0.378 | 0.398 | 0.392 | 0.390 | Keep owner-specific checks |
| `app-softpc/machine/machine_spc386` | 0.641 | 0.646 | 0.637 | 0.641 | Keep owner-specific checks |
| `app-softpc/machine/debug_watch_spc386` | 0.038 | 0.033 | 0.027 | 0.032 | Keep owner-specific checks |
| `app-softpc/machine/irq_spc386` | 0.050 | 0.049 | 0.084 | 0.061 | Keep owner-specific checks |
| `app-softpc/machine/pit_spc386` | 0.152 | 0.167 | 0.167 | 0.162 | Keep owner-specific checks |
| `app-softpc/softpc.new/base/system/event_queue_spc386` | 0.046 | 0.051 | 0.047 | 0.048 | Keep owner-specific checks |
| `app-softpc/softpc.new/base/keymouse/keyboard_spc386` | 0.047 | 0.049 | 0.046 | 0.047 | Keep owner-specific checks |
| `app-softpc/softpc.new/base/ccpu386/x87_span_spc386` | 0.084 | 0.088 | 0.076 | 0.083 | Keep owner-specific checks |
| `app-softpc/softpc.new/base/ccpu386/x87_page_spc386` | 0.552 | 0.558 | 0.548 | 0.553 | Keep owner-specific checks |
| `app-softpc/softpc.new/base/ccpu386/bit_index_spc386` | 0.082 | 0.055 | 0.049 | 0.062 | Keep owner-specific checks |
| `app-softpc/machine/cpu_profile_spc386` | 0.327 | 0.350 | 0.335 | 0.337 | Check reset pairs |
| `app-softpc/softpc.new/base/ccpu386/bios_access_spc386` | 0.058 | 0.051 | 0.056 | 0.055 | Keep owner-specific checks |
| `app-softpc/machine/tss_debug_spc386` | 0.363 | 0.366 | 0.332 | 0.354 | Keep owner-specific checks |
| `app-softpc/machine/vga_frame_spc386` | 8.047 | 7.993 | 7.977 | 8.006 | Profile attribute batching |
| `app-softpc/machine/device_contract_dma` | 0.081 | 0.092 | 0.081 | 0.085 | Isolate device state |
| `app-softpc/machine/device_contract_memory` | 0.047 | 0.047 | 0.045 | 0.046 | Isolate device state |
| `app-softpc/machine/device_contract_disk` | 0.046 | 0.045 | 0.046 | 0.046 | Isolate device state |
| `app-softpc/machine/device_contract_rom` | 0.046 | 0.044 | 0.039 | 0.043 | Isolate device state |
| `app-softpc/machine/device_contract_descriptor` | 0.045 | 0.045 | 0.042 | 0.044 | Isolate device state |
| `app-softpc/machine/device_contract_cmos` | 0.046 | 0.045 | 0.045 | 0.045 | Isolate device state |
| `app-softpc/machine/device_contract_eoi` | 0.043 | 0.053 | 0.045 | 0.047 | Isolate device state |
| `app-softpc/machine/device_contract_irq` | 0.042 | 0.045 | 0.041 | 0.043 | Isolate device state |
| `app-softpc/machine/device_contract_sb_dma` | 0.049 | 0.066 | 0.059 | 0.058 | Isolate device state |
| `app-softpc/machine/device_contract_sb_commands` | 0.075 | 0.079 | 0.078 | 0.077 | Isolate device state |
| `app-softpc/machine/device_contract_sb_archive` | 0.114 | 0.122 | 0.113 | 0.116 | Isolate device state |
| `app-softpc/compat/quick_time_smoke` | 0.090 | 0.073 | 0.066 | 0.076 | Keep owner-specific checks |
| `app-softpc/compat/media_snapshot_smoke` | 0.211 | 0.214 | 0.216 | 0.214 | Keep owner-specific checks |
| `app-softpc/machine/snapshot_boundary_smoke` | 0.036 | 0.059 | 0.065 | 0.054 | Keep owner-specific checks |
| `app-softpc/softpc.new/host/inc/x87_layout_smoke` | 0.040 | 0.039 | 0.035 | 0.038 | Keep owner-specific checks |
| `app-softpc/compat/ccpu/host_environment_smoke` | 0.038 | 0.038 | 0.055 | 0.044 | Keep owner-specific checks |
| `app-softpc/softpc.new/base/cvidc/gdp_state_smoke` | 0.037 | 0.036 | 0.036 | 0.036 | Keep owner-specific checks |
| `app-softpc/softpc.new/base/system/queue_archive_smoke` | 0.096 | 0.041 | 0.086 | 0.075 | Keep owner-specific checks |
| `app-softpc/softpc.new/host/src/sound_state_smoke` | 0.041 | 0.045 | 0.034 | 0.040 | Keep owner-specific checks |
| `app-softpc/compat/audio_first_tone_smoke` | 0.042 | 0.043 | 0.063 | 0.049 | Keep owner-specific checks |
| `app-softpc/compat/audio_first_delivery_smoke` | 0.041 | 0.040 | 0.039 | 0.040 | Keep owner-specific checks |
| `app-softpc/compat/sb_pcm_smoke` | 0.038 | 0.041 | 0.037 | 0.038 | Keep owner-specific checks |
| `app-softpc/softpc.new/host/src/sb_mixer_smoke` | 0.045 | 0.046 | 0.043 | 0.045 | Keep owner-specific checks |
| `app-softpc/softpc.new/host/src/sb_fm_smoke` | 2.290 | 2.319 | 2.279 | 2.296 | Separate FM transitions and archive |
| `app-softpc/softpc.new/host/src/sb_midi_smoke` | 0.040 | 0.043 | 0.038 | 0.040 | Keep owner-specific checks |
| `app-softpc/compat/sb_midi_smoke` | 0.040 | 0.042 | 0.068 | 0.050 | Keep owner-specific checks |
| `app-softpc/machine/platform_failure_smoke` | 0.222 | 0.199 | 0.216 | 0.212 | Keep owner-specific checks |
| `app-softpc/compat/audio_failure_smoke` | 0.041 | 0.046 | 0.046 | 0.044 | Keep owner-specific checks |
| `app-softpc/compat/hdd_media_failure_smoke` | 0.040 | 0.040 | 0.042 | 0.040 | Keep owner-specific checks |
| `app-softpc/compat/gfi_image_failure_smoke` | 0.048 | 0.049 | 0.050 | 0.049 | Keep owner-specific checks |
| `app-softpc/machine/platform_failure_smoke_spc386` | 0.190 | 0.216 | 0.204 | 0.203 | Keep owner-specific checks |
| `integration/app-softpc/runtime_restart_boot_smoke` | 17.218 | 16.972 | 17.259 | 17.150 | DOS and Windows restart, PIF and idle |
| `integration/app-softpc/audio_lifecycle_smoke` | 1.028 | 1.023 | 0.941 | 0.997 | Native audio reopen and lifetime |
| `integration/app-softpc/sb_midi_native_smoke` | 0.930 | 0.923 | 0.909 | 0.921 | Native MIDI short and long events, cancellation |
| `integration/app-softpc/lib_console_broker_display_smoke` | 0.734 | 0.763 | 0.694 | 0.730 | Native console replacement and restoration |
| `integration/app-softpc/kvm_console_broker_display_smoke` | 0.595 | 0.586 | 0.627 | 0.602 | Unicode and static-frame repaint |
| `integration/app-softpc/kvm_frontend_smoke` | 0.503 | 0.533 | 0.532 | 0.523 | First viewport, capture and restoration |
| `integration/app-softpc/kvm_window_modal_smoke` | 0.447 | 0.541 | 0.504 | 0.498 | Modal exit and viewport |
| `integration/app-softpc/kvm_window_retirement_smoke` | 0.308 | 0.296 | 0.309 | 0.304 | Retirement, raster and delayed destruction |
| `integration/app-softpc/package_smoke` | 10.953 | 11.280 | 10.772 | 11.002 | Real host Monitor, hotkeys, snapshot and debugger |
| `integration/app-softpc/sound_delivery_smoke` | 0.729 | 0.739 | 0.739 | 0.736 | Guest sound before and after restart |
| `integration/app-softpc/sb_executor_smoke` | 0.136 | 0.136 | 0.130 | 0.134 | SB backpressure, failures and BIOS reset |
| `integration/app-softpc/snapshot_transaction_smoke` | 0.641 | 0.647 | 0.797 | 0.695 | Write failure retry and corruption |
| `integration/app-softpc/snapshot_cross_process` | 1.637 | 1.626 | 1.688 | 1.650 | Disk and no-disk save/load across processes |
| `integration/app-softpc/sb_archive_cross_process` | 0.187 | 0.210 | 0.161 | 0.186 | DSP archive across processes |
| `integration/app-softpc/partition_image_smoke` | 0.076 | 0.070 | 0.069 | 0.072 | MBR/EBR boundaries and overlay isolation |
| `integration/app-softpc/runtime_smoke` | 1.006 | 1.005 | 1.015 | 1.009 | Stable frame and lifecycle counts |
| `integration/app-softpc/runtime_input_continuation_smoke` | 0.638 | 0.689 | 0.638 | 0.655 | IRQ1 delivery and stale input |
| `integration/app-softpc/command_provider_smoke` | 0.696 | 0.685 | 0.701 | 0.694 | Debug memory, prompt and repeated save |
| `integration/app-softpc/presentation_shutdown_smoke` | 0.050 | 0.059 | 0.046 | 0.052 | Presentation failure teardown |
| `integration/exe-nxvm/loader` | 0.422 | 0.456 | 0.385 | 0.421 | Host path, ABI rejection and reload |
