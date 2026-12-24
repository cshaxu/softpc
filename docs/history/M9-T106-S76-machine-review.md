# Machine review

At 838c026e review all 15 Machine production files and 28 local test files, integration and registration paths. Complete the audit when each owner has a disposition, evidence limits and next checks. Preserve the restart prompt oracle. [Remaining sequence](../history/M9-T106-S75-pc-policy.md#remaining-plan) resumes at S77.

## P1 audit

Read-only at 838c026e. Three parallel reviews covered runtime, snapshots and input. Coordinator checked producers, dispatch, debugger, tests and counterexamples. Static findings below do not claim new guest observations. No changed source, executable, media, test, fixture or timeout.

### Dispositions and proposed order

- P2. First reset rollback. machine.c:153–172 initializes SAS and global video data before setting hardware_initialized. compat/video.c:112 and dib_surface.c:164 can fail on text or DIB allocation. Destroy at machine.c:410–425 then skips GDP, SAS and text cleanup. Inject a first-boot allocation failure after each acquisition and check live resources after destroy and a second create. Undo only acquired resources locally in reverse order. Do not set the ready flag early or release process-lifetime DIB metadata. Check the vm_interface.h failed-create promise against driver.c:105–110 when shutdown itself fails. Keep exclusive admission while resources are live.
- P3. Shorten archive lifetime. driver.c:159–172 holds captured_image across vm_driver_executor_event. Emulator machine.c:344–367 signals completion before waiting paused. driver.c:191–204 holds staged_image across lifecycle_resume and c_cpu_simulate (compat/ccpu/lifecycle.c:55). The CCPU archive has distinct allocated RAM copied at capture and restore (compat/ccpu/archive.c:47–67,132–134). Save during a loaded run can overlap both RAM copies. Measure live bytes at first pause, save completion, next save, resume and destroy. Compare disposing after synchronous write before rendezvous and releasing restored CCPU storage before resume. The resume entry pointer must stay valid until taken. Check media and device borrow periods before attempting full disposal. Preserve first-stop content and error tests in snapshot_transaction_smoke.c:225–252, checkpoint and cross-process cases. No format change required.
- P4. Restore one construction contract. vm_interface.h and machine_interface.h:22–33 repeat eight options. Product composed_machine.c:18–33 to driver.c:75–95 to machine.c:84–102 copies them twice. Share a single Machine-owned value type, retain narrow Product access via vm_interface.h. Keep positional path defaults and test the precedence of live-owner vs invalid mode and RAM errors before folding duplicate validation. Keep distinct startup and restored hardware. VM owns audio and process admission. The non-owning driver constructor remains necessary for tests.
- P5. Remove the unused time_strobe declaration, softpc_machine_instruction_address and final BACKEND_UNAVAILABLE enumerator after checking consumers and gates. Keep instruction_pointer, memory_bytes and key_scancode used by independent tests. On ordinary run, machine.c:280–284 already checks executor readiness on return before driver.c:207–208 repeats it. Keep pre-run and restored-run checks. Test snapshot.c:12 against Base clock ownership (test/lib/base/win32/clock_failure_smoke.c already exercises invalid frequencies). Keep timeout, depth, counter failure and frequency changes. Compile-check the two stream callback casts against actual preprocessed types. Do not silently drop any independent negative case.
- P6. Input semantics before table deletion. input.c:9–46 maps 43 special keys plus four ranges back to native VK. The selected nt_keycd.c:426–473 uses VK only for scan 45h Pause vs Num Lock, otherwise scan and ENHANCED. The table also filters keys. Compare every accepted physical and generated key, zero, unsupported nonzero, E0, Pause, Num Lock and key-up before reducing this mapping. Preserve rejection even with a plausible scan. Keep the original lookup. Extend machine_smoke.c:471–486. The standalone_source_boundary.cmake:748 check names both ingresses yet reads only Compat. Add a Machine bypass negative case. Approximate ceiling 35–38 lines and 11 CC saved if the accepted set needs no second whitelist.
- P7. Independent restart investigation. [S54 local verification](../history/M9-T106-S54-library.md#s54-local-verification) shows one stage 3 frame containing ls and a subsequent pass. runtime_restart_boot_smoke.c:192–206,250–264,284–306 queues C scan 2Eh directly in stage 2 after the row-13 prompt. Stage 3 observes the later row-1 oracle. Emulator machine.c:723–731 admits and wakes, :83–93,335 drains one event per delivery. driver.c:245–249 ignores the injection result. input.c:48–65 goes through KeyMsgToKeyCode (2Eh maps to 48), machine.c:220–227, compat/keyboard.c:46–56, keyba.c:957–1042 then keyboard output and port 60h. Host KVM matching is bypassed. A displayed prompt does not locate the first missing make. Correlate enqueue, delivery result, keyboard scan enable, IRQ1, guest IN, PIF transition and DOS echo on one timeline under idle and busy loads. No causal claim, sleep, resubmission or relaxed oracle. Keep TODO open.
- P8. Retain debugger and frame correctness first. debug.c:247–337 has 22 explicit protocol cases within CC 35. Preserve the CR0 constraint, watch-first matching beyond observation capacity and count bounds. debug_memory.c preflights the complete individual operation without guest faults. transfer_linear intentionally invokes single-byte operations to preserve the successful prefix. Align physical[32] with X86_DEBUG_BYTES if header ownership allows. Preserve command_provider_smoke.c:108–215,432–586 and TSS, paging and watch regressions. The per-byte translation and overlapping search are measurement candidates only. Do not batch special mappings.
- P9. Graphics and final review. driver.c:287–306 checks normalized DIB fields before consuming damage then converts the full raster. vga_frame_smoke.c:1069–1093 intentionally changes borrowed metadata. Keep rejection and pending-damage coverage unless producer and consumer can prove equivalent guarantees. A dirty rectangle alone cannot reconstruct another frame slot or reflect a palette change. Measure sparse, full, palette-only and text/font updates before introducing any cache. Retain the graphics restoration wait instead of publishing a fallback text frame. Recheck both CPU profiles, restart prompt, snapshot and desktop paths on an approved candidate.

### Eight quality areas

1. Performance. Highest-confidence cost is retained archive storage. For guest RAM R, two live archive allocations account for roughly 2R plus metadata, independent of working-set residency. Not a measured speedup. The counting writer visits sections twice but does not copy payload on its first pass.
2. Complexity. Separate protocol dispatch from branching in reset, snapshot read and transfer. Do not extract helpers solely to reduce peaks.
3. Boundaries. Keep machine.c low-level hardware, driver.c Emulator binding, input.c guest protocol, debug.c and debug_memory.c execution and bus, snapshot.c and snapshot_image.c rendezvous and storage. No file split indicated.
4. Scale. Eliminate dead declarations and duplicate transport before considering alternative algorithms. No promised global reduction.
5. Dependency. Keep Product on vm_interface.h. machine.h, input.h and snapshot.h stay private. driver_interface.h supports machine_fixture and command_provider. snapshot_interface.h supports transaction inspection. debug_interface.h supports fixture_execution. No evidence to remove these contracts.
6. Test fit. Device and VGA fixtures have 5374 lines together and cover different hardware contracts. Review scenario ownership and shared setup, preserve separate error paths. Peak test CC 39 in verify_sb_completion and verify_dma_transfers. No coverage inference from line counts.
7. Execution efficiency. No new executable recommended. Reuse existing fixture targets and failure injection. Global validation only when crossing owner boundaries requiring it. Documentation gates for P1.
8. Symmetry. Keep create/destroy, capture/restore and read/write paired at their actual owners. Cold reset, restore and guest warm reset have different responsibilities and must remain distinct.

### File inventory

Tracked C and H files by owner, 15 production and 28 local test files. Integration callers outside the totals. Same lexical convention as S75 counting functions plus if, loops, case, conditional and short-circuit operators, before macro expansion. Observed 1834 production lines, 80 functions, CC 454. Local tests 11793 lines, 311 functions, CC 1935. This is structural screening, not executed branch coverage.

| Tree | File | Lines | Functions | CC | Peak |
| --- | --- | ---: | ---: | ---: | ---: |
| src | debug.c | 337 | 12 | 119 | 35 |
| src | debug_interface.h | 24 | 0 | 0 |  |
| src | debug_memory.c | 36 | 1 | 15 | 15 |
| src | driver.c | 509 | 25 | 100 | 14 |
| src | driver_interface.h | 13 | 0 | 0 |  |
| src | input.c | 66 | 2 | 19 | 13 |
| src | input.h | 7 | 0 | 0 |  |
| src | machine.c | 430 | 28 | 130 | 16 |
| src | machine.h | 61 | 0 | 0 |  |
| src | machine_interface.h | 68 | 0 | 0 |  |
| src | snapshot.c | 43 | 3 | 13 | 8 |
| src | snapshot.h | 35 | 0 | 0 |  |
| src | snapshot_image.c | 155 | 9 | 58 | 20 |
| src | snapshot_interface.h | 22 | 0 | 0 |  |
| src | vm_interface.h | 28 | 0 | 0 |  |
| test | bit_index_smoke.c | 91 | 3 | 29 | 22 |
| test | bop_smoke.c | 260 | 1 | 5 | 5 |
| test | checkpoint_smoke.c | 1219 | 21 | 128 | 21 |
| test | cpu_profile_smoke.c | 735 | 26 | 189 | 24 |
| test | debug_watch_smoke.c | 37 | 1 | 10 | 10 |
| test | device_contract_smoke.c | 2525 | 65 | 590 | 39 |
| test | dual_media_smoke.c | 87 | 1 | 1 | 1 |
| test | event_queue_smoke.c | 153 | 7 | 28 | 10 |
| test | fdc_smoke.c | 606 | 19 | 70 | 16 |
| test | irq_smoke.c | 267 | 5 | 35 | 23 |
| test | keyboard_fixture.h | 34 | 2 | 4 | 3 |
| test | keyboard_smoke.c | 213 | 7 | 33 | 12 |
| test | lifecycle_smoke.c | 87 | 4 | 5 | 2 |
| test | machine_smoke.c | 901 | 48 | 68 | 4 |
| test | mirror_driver.c | 13 | 2 | 2 | 1 |
| test | mouse_smoke.c | 241 | 2 | 10 | 9 |
| test | pit_smoke.c | 288 | 10 | 38 | 11 |
| test | platform_failure_smoke.c | 56 | 4 | 4 | 1 |
| test | printer_smoke.c | 79 | 1 | 3 | 3 |
| test | processor_fixture.h | 21 | 1 | 1 | 1 |
| test | serial_smoke.c | 101 | 1 | 5 | 5 |
| test | snapshot_boundary_smoke.c | 85 | 3 | 11 | 8 |
| test | sound_smoke.c | 317 | 9 | 49 | 19 |
| test | text_console_compat_smoke.c | 21 | 1 | 1 | 1 |
| test | tss_debug_smoke.c | 273 | 11 | 72 | 19 |
| test | vga_frame_smoke.c | 2849 | 50 | 478 | 38 |
| test | x87_page_smoke.c | 146 | 3 | 42 | 37 |
| test | x87_span_smoke.c | 88 | 3 | 24 | 21 |

## P2-P9 verification

Relative to a55f9003. Three independent work streams covered initialization, snapshot storage and key conversion. Coordinator integrated the changes in place. All probes used disposable build trees or executables.

- P2. On initial GDP failure release SAS. On partial DIB failure release text, GDP and SAS with the same helper as destruction. Keep admission until cleanup succeeds. The original 486 failure injection exposed retained resources. Both profiles passed both failure points and retry after correction.
- P3. Release the captured image after the synchronous writer and before parking. Restore owns a local continuation through resume, so release the staged image after applying it. A 16 MiB guest, Release snapshot transaction, three alternating baseline/candidate pairs gave private bytes at restored pause 96980992/96960512/96956416 vs 78483456/78467072/78471168 and after repeated paused saves 115478528/115453952/115449856 vs the same candidate values. Median reductions 17.63 and 35.27 MiB. Each redundant parked RAM allocation fell from 16777216 bytes to zero. Two six-run series passed including the added failed writer and retry. An exploratory requirement for identical consecutive archive bytes failed on both versions outside RAM. Preserve guest state checks rather than assuming all metadata is constant. No format change.
- P4. Share the eight Machine-owned options via vm_interface.h and remove the Driver copy. The public VM boundary rejects invalid modes before admission while an occupied VM takes precedence over invalid RAM. Exercise both cases. Product still sees only the composition interface.
- P5. Remove the unused instruction address query, timer declaration, unused backend result and compatible callback casts. Retain pre-run and restored readiness checks. Ordinary run owns its own result. Base clock failure tests own zero frequency rejection. Machine still tests clock errors, changing frequency, timeout, depth and timer failure.
- P6. Preserve admissibility and the Pause discriminator. The original scan lookup consumes no other VK distinction. Original vs reduced conversion agreed on 443418 inputs per CPU profile including extended scans, key releases and unsupported values. Permanent tests check C, Pause, Num Lock and both Controls via keyboard state. Check both ingress sites and reject the lookalike symbol with a commented call.
- P7. Trace the original restart fixture under idle and two simultaneous processes sharing cores 0 and 1. Across both PIF modes, all 36 C make/break pairs reached queue, delivery, IRQ1 and port 60h with correct prompt. Observed make/break times from CLS marker in ms were 0–2/0–9 idle and 20–70/32–86 busy. Historical missing C remains unexplained. Keep TODO, timeout and oracle unchanged.
- P8. Size translation preflight from X86_DEBUG_BYTES. Preserve the 22 protocol cases, partial transfer semantics, watch ordering and special mappings.
- P9. Isolated i686 GCC -O3 comparison of the production conversion loop at 1024×768 vs an 8×16 dirty patch. Five alternating batches of 250 conversions in microseconds per frame gave 487.772/579.712/580.842/626.441/520.021 vs 0.1028/0.1028/0.1032/0.1344/0.1404. Same-slot steady pixels agreed. Mismatch counts first frame 786304, alternating slot 1, palette-only 3072, resize 1872. Reject partial conversion before further tuning. No cache, text/font change or guest speed claim. Retain DIB validation, pending damage and restoration wait.

### Quality and delivery

Performance evidence covers parked memory and isolated conversion only. With the P1 counting method Machine production 1834 to 1780 lines, 80 functions, CC 454 to 443, peak 35 in debugger dispatch. Machine local tests 11793 to 11814 lines, 311 functions, CC 1935 to 1937, peak 39. Additional fault and transaction tests live at the original Compat and integration boundaries. No file split or merge. One options definition, symmetric failure cleanup, unchanged ownership direction and no new external dependency. XP mirror and templates unchanged. Parallel probes and one common qualification avoid separate product releases.

Full run-26551-9442 passed 20 checks, 205 unit and 20 integration cases. Configure 2.339 s, cached build 44.161 s, timestamp rebuild 2.820 s, publish 2.035 s, tests 44.124 s. Both releases SHA-256 d65ba9886fc59051d03338761b58579070f6d27840ae92f457fd1b7ec99b3719 with unchanged INIs.
