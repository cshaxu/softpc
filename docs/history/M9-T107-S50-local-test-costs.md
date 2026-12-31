# Local test costs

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

## P8 through P11 test work

The owner approved implementation after isolated trials, superseding the research-only scope for these parts. Production, six public packages and the XP mirror are frozen. Trial binaries used existing compiler and linker arguments with private outputs and in-memory variants. No product or test source trees were copied.

- P8. nt_sbfm.c changes archived status on register 4. nt_sb.c saves the selected register and status. A probe checked all 524288 captures against the oracle and 4088 restorations. Keep every transition and double read. For non-control indices round-trip data zero once per starting state and index. Retain all control data and post-restore writes. Four serial pairs in ms were 2243/2098/2238/2214 before and 192/84/84/79 after. Median 2226 to 84. Adopt.
- P9. The privilege, TLB and physical tail cases run consecutively before paged WORD. Remove their trailing resets and keep each next case's initial reset. No intervening guest operation requires a reset. All 26 pairs per profile passed. Median SPC486 293.5 to 273.5 ms (21 faster pairs), SPC386 296.5 to 275 ms (20 faster pairs). Adopt.
- P10. Attribute batches passed but took 6.725/6.609 s vs 6.914/6.578 on 486 and 7.131/6.735 vs 6.695/6.779 on 386. The old attribute loop took just 5–10 ms. Keep current code. Segment probes instead attributed 5.825 of 6.696 s and 6.148 of 7.008 s respectively to EGA dirty alignment. The optimized 486 binary reaches its second comparison only on mismatch. Preserve the independent oracle, damage matrix and full pixel coverage.
- P11. Stable frame and lifecycle counts now share a 150 ms quiet interval after the existing settling check. Serial samples in ms 1135/1049/1019/1062 to 1029/856/888/873. The guest now marks readiness after installing both IRQ1 vector words. Remove the first 250 ms wait, retaining the access checks, actual release and 250 ms post-restart negative observation. Samples 661/665/651/653 to 464/458/425/426, plus eight successful extra candidate runs. No change in handler address.
- Reject advancing sound_delivery immediately after 2048 frames. The retained assertion on BeepLastFreq failed. Instrumentation found 16 at second PPI gate close after about 109 ms, inside the 200 ms PulsePpi window. Frame count alone does not prove separation. Keep 250 ms and the PIT sample without an independent measured benefit.

## P13 Restart and installed-package investigation

Three successive instrumented pairs ran with unchanged assertions, the original overlay image and private work areas. Package ran via the registered desktop launcher and pinned supervisor, using the build-tree host and DLL. Timings include observation overhead. Serial probes are separate from concurrent qualification. No change to either driver.

| Phase in seconds | First | Second | Third |
| --- | ---: | ---: | ---: |
| Restart process | 16.604 | 16.729 | 16.685 |
| First start to DOS | 2.183 | 2.186 | 2.177 |
| Idle proof | 3.008 | 3.026 | 3.006 |
| Second start to DOS | 2.182 | 2.170 | 2.183 |
| WIN to Program Manager | 1.098 | 1.102 | 1.196 |
| First PIF round trip | 2.915 | 2.965 | 2.870 |
| Second PIF round trip | 2.790 | 2.972 | 2.969 |
| Third start to DOS | 2.181 | 2.168 | 2.183 |
| Package process with supervisor | 11.470 | 10.990 | 11.073 |
| Initial DOS wait | 3.055 | 3.036 | 3.034 |
| Restart command to DOS | 3.087 | 3.129 | 3.155 |
| Switch views | 0.285 | 0.284 | 0.284 |
| Save, reset, stop, load, resume and pause | 1.858 | 1.832 | 1.846 |
| Debug commands | 0.133 | 0.131 | 0.131 |

Keep all three restart paths, both prompt observations, the 500 ms CPU ceiling over two seconds, private desktop and real archive. Both tests use win31_en_installed.img. One observes guest frames directly, the other the host console. Their starting boundaries differ. To explain the gap, first time command dispatch, first-generation frame, boot banner and guest prompt against visible console publication. For PIF, time guest acknowledgements separately from cursor cycles before testing any shorter handoff. Do not infer a product regression or count these durations as available savings.

## P12 Cost ordering

After the FM change only the two VGA units remain long. Trial order ABBAAB, A current order and B VGA last within L1. CTest real seconds in run order were 20.68, 18.68, 19.10, 19.50, 19.98, 19.34. Means 20.053 to 19.040. For units alone, ABBA with B VGA first took 9.56, 7.45, 7.78, 10.46 seconds. Means 10.010 to 7.615. All 558 combined and 292 unit results passed. Results describe local CTest time, not whole-suite savings.

Set COST 8 on both VGA registrations. Use the existing unit priority band in descending estimated duration for unit-only queues and ascending duration for mixed queues. All units still start before integrations. No lock change, historical timing database or new scheduling service. A synthetic registration pair checks both directions alongside the existing ordering and single-slot negatives.

## P14 Review

1. Performance. Above matched trials and rejected variants. The extra P10 comparison experiment was inconsistent, 8.623 vs 9.752 seconds on 486 and 7.240 vs 6.850 on 386. No guest code changes.
2. Complexity. Across 34 test functions, lexical count of one per function plus if, for, while, case, ternary and logical operators (comments, directives and literals excluded) totals 226 to 228, peak 24 unchanged. FM main 11 to 13 for the representative round-trip predicate. Queue gains one conditional for mixed vs unit-only ordering.
3. Ownership. Four drivers retain their own assertions. CMake supplies workload cost. Only the local queue decides the priority direction.
4. Simplicity. Git numstat against 00186434 gives production +0/-0, test +4/-7, local build and checks +13/-2. No new persistent state or API.
5. Dependencies. No changed includes, target links, packages or external inputs. Production and public paths unchanged.
6. Correspondence. All FM transitions and release markers, both CPUs, frame and lifecycle counters retained. P13 drivers unchanged. No tests removed.
7. Execution. Each scope measured once on the final source inputs, four slots, isolated desktop, all repository probes forced. Final Git handoff shared by both scopes and bound to the full run. Per-case times from JUnit. Local tier spans from first Start to last result on the CTest output stream. Serial setup counts once. Ninja elapsed intervals deduplicated across outputs.
8. Symmetry. Both VGA profiles use one weight. All other local registrations share the same ordering contract. No new platform paths.

| Stage | Small count | Slot s | Wall s | Full count | Slot s | Wall s |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Configure and build | 8 commands | 5.268 | 3.928 | 8 commands | 5.570 | 4.080 |
| Inventory, prepare and checks | 19 | 16.744 | 5.522 | 19 | 17.777 | 5.741 |
| L0 | 142 | 18.953 | 5.076 | 142 | 19.875 | 5.285 |
| L1 | 73 | 22.469 | 7.050 | 73 | 23.708 | 9.538 |
| L2 | 0 | 0 | 0 | 20 | 43.476 | 20.867 |

Small run-25384-18028 passed 234/234 in 24.728 s. Full run-25466-24594 passed 254/254 in 41.672 s including 7.138 s of L1/L2 overlap. Technical wall includes preflight, packaging, dual publication (1.068 and 1.017 s), supervisor overhead and recheck before Git. Ninja compacted its log. The initial byte-offset observer failed after both successful runs. Recovered all eight unique intervals per run from the retained records by timestamp and command identity.

Both input digests a3a78adecfd0646c3c54cbed159df74931a2a12d08be06b82bfe37c8e235d5b6. Both destinations passed the timestamp and digest checks, preserving INIs and the guest image. Final host 3cbd9d6881a181c13f6b235943865f35564658697ca0a9d8a032721407d759f3 and DLL 496b39ddea53b4f45b21b5a1c39ccb69a5e076b9f0ed53c1b367a7e2a83ca40c both stamped Dec 31 2026 14:47:45.

The full run's lib_console_broker_display_smoke took 5.417 s while holding the interactive lock. Two fresh isolated local queues using the final binaries passed 93/93 each in 19.77 and 20.26 s, with display times of 1.20 and 0.88 s. The cause of the single slow display result remains undetermined. No timeout or assertion adjustment. These are not replacement delivery times.

Owner accepted and closed S50 at a18a9c42. T107 remains open.
