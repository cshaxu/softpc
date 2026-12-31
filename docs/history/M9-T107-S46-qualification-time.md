# Qualification time

T107 S46 P1. The owner requested a full technical run under 30 seconds and deletion or consolidation of redundant cases. Owner accepted S46 P1–P13 at e3262ca8. The final full delivery passed 259/259 in 29.485 s. Stable sub-25 s performance was not demonstrated.

## Full delivery

Windows x86, same workspace, warm Ninja and ccache, tools/delivery.cmd full through final recheck before Git. The S45 P28 historical result was 53.682 s.

| Sample | Total seconds | Evidence |
| --- | ---: | --- |
| 67da0f8a baseline | 55.460 | run-13265-3279, 261 passed |
| Single local queue | 54.191 | Single-slot backfill delayed guest |
| Paired background jobs | 48.876 | Guest admitted earlier |
| Combined desktop and restart cases | 38.854 | 260 passed |
| Concurrent image builds | 35.298 | 260 passed |
| Reduced probes | 33.695 | 259 passed |
| VGA test rebuild | 39.104 | 259 passed, first build 5.788 s |
| Final warm | 33.087 | run-16547-24755, 259 passed |

Final configure 2.113 s, builds 2.049 and 2.042 s, publish 0.885 s. Tests 23.555 s including concurrent L0 142 in 5.219 s and local 117 in 23.503 s (75 L1, 20 L2, 22 checks). The desktop lock serializes retirement 5.33 s and package 11.36 s. The frozen retirement fixture checks destruction beyond the old five-second deadline. Keep that proof pending authorization for a deterministic join test. The target was missed by 3.087 s. Individual timings include contention.

Both assets/binary and O:/assets/softpc-win95 verified with their own INIs unchanged. Media unchanged. SHA-256 for nxvm32.exe a7d212bede96612e637e3c066910e3fd41c7418900ca5b64abac0641b3b53908 and softpc32.dll 7592a17c002422ef7eee0060820be3a2f5cf6b9f5229e6bcd00adffe2b337d74.

## Eight-area review

1. Performance. Same-host full wall time fell 40.3%. Restart 29.40 to 18.06 s. Two package runs of 11.37 and 7.75 s became one 11.36 s run. No product workload change. These are individual samples.
2. Complexity. Production unchanged. Named C and JS function estimate in changed tests and tools, one per function plus if, loop, case, catch, logical and conditional decisions after stripping comments and strings. 127 to 126 functions, 920 to 914 total, peak 38 in EGA alignment unchanged. Prompt roundtrip 27 to 28 uses explicit direction selection for two transitions.
3. Ownership. The package test owns both geometries in one process. First raw takeover at 30 by 12 exercises ver and cls, then pause, stop and fresh 80 by 25 boot with banner, debugger and window checks. No separate compact process launch.
4. Simplicity. Production zero lines changed. C tests +42/-74. Remove the separate native MIDI open probe. SB native delivery still opens, sends and cancels SysEx. Lib tests cover capacity with doubles. No separate hardware empty capacity assertion.
5. Dependencies. MinGW DLL imports via services.a. Only packaging requires both images. The package target joins them and checks both timestamps. The first configuration caught the new target in the ownership gate, corrected with its exact name. Shared and XP trees unchanged.
6. Correspondence. Keep paused DOS and running Windows restarts, both PIF directions, first echo, cursor, CLS, EXIT, desktop and idle bound. One paused restart replaces three, two switches per PIF replace six. Lower stress exposure to rare accumulated failures. Both CPU profiles retain all BIOS byte values and full, left and right damage checks using one mode setup. No isolated VGA speed claim.
7. Efficiency. Two CTest invocations replace three. Checks can overlap even if a subsequent result fails. Both branches must finish and all checks must pass. Keep exact starts, JUnit, locks, timeouts and L1 admission before L2. Remove one package copy set and five where processes. Representative Git prefix and drift controls replace repeated repositories, retain all layer selections and actual release checks. No new cache or physical I/O estimate.
8. Symmetry. Both release destinations use the same pair, both CPU tests share geometry coverage. Shared tests keep four slots. Local tests and gates share eight, with paired low-priority work on integration runs to avoid starving the two-slot guest. Registration, ownership, ordering, negative controls and documentation gates passed.

## P2 deterministic window retirement

Owner thawed only the two fixtures and their manifests. KVM owns the destroy result and single retirement notification. Lib Win32 observes the actual join while the worker is blocked, checks infinite timeout and an unsignaled worker, releases the existing event and performs the real wait. The interception applies only to the included component and changes behavior only in scenario 24. No extra task, context, entered/done events or timer. An isolated component copy with 5000 ms instead of infinite failed on the timeout assertion at retirement.c line 134. All other scenarios and native desktop locking remain. No production, ABI or dependency changes. Two C files +21/-30, one helper removed and one added, one new conditional in the join observer. Platform logic stays with Lib. Both manifests checked and frozen.

Full 259/259 including both CPU profiles, 142 shared, 75 local units, 20 integrations and 22 checks. Retirement 5.33 to 0.29 s. Full samples 29.752 s including fixture recompilation and 31.117 s warm. A trial delaying lightweight checks until registration took 39.852 s under higher load and delayed the two-slot guest, so it was discarded. An occupied old host backup in a separate attempt was cleaned through committed journal recovery after process exit. Final run-18395-13505 took 32.043 s before Git with L0 5.897 s and local 20.691 s in parallel. Sub-30 observed but not consistent. Both releases and preserved configurations verified, media unchanged. Host SHA-256 0c5c1dbdd22406470aef3a7a5c2084adea6684b4a44e41f1d93aa9d2e74157ca, backend c9d2623cd707204cf315a5a60bf49bcbe3452def30cbcc55463c66c84a4ccea3.

## P3 isolated study

Owner requested a sub-25 s feasibility study only. Baseline 7fa3049b. No implementation or release. Three parallel reviews covered build and publication, scheduling, and real guests. Measurements ran sequentially on the same Windows x86 workspace, CMake and CTest 4.4.1, Ninja and ccache. Temporary entry and qualification scripts redirected both releases and the App test package under build/s46. Both release directories started with a matched pair and a copy of the repository INI. The build tree and cache were reused. The timer starts at evidence directory creation and includes tool selection, input hashing, configuration, both builds, packaging, two publications, tests and rechecks. Excludes Git and one-time setup of research variants.

### Compared paths

- A runs the current workflow with the isolated destinations. The first preparation run populated 57 test files and took 44.13 s. It is neither a compiler cold start nor a warm sample.
- B builds the package first and all targets second. Read the inventory concurrently with the second build. Use the existing in-process object and image buffers for timestamp and digest proof on both builds. Schedule the long VGA and FM cases last within L1 and bring four long checks ahead of other background checks. Maintain the two-slot guest, four-slot L0, eight-slot local queue, real desktop/audio locks, L1 admission before L2, and successful publication before testing.
- C adds a trial of one-slot lightweight checks after qualification and shorter internal key intervals in WIN, PIF filenames and EXIT. Only this restart test uses an isolated relink with its original objects and a replacement test translation unit. It runs from the probe path instead of the published test package. All other executables and both product images follow the same paths as B. The last letter, C and LS, modifiers, Enter, both cursor phases, two PIFs, pauses, restarts and three-second idle observation are unchanged.

The experiment used an alternate Ninja graph for B and C to move the CMake hex scan into the JS proof without editing build inputs. Its extra graph read and temporary file are study overhead, forbidden for implementation. Early exploratory samples lacked Ninja glob rechecks and are excluded. The corrected manifest edge required the directory check in both logs and rejected regeneration. Each measured run passed the same 259 distinct names (142 shared, 75 application units, 20 integrations, 22 checks), both publication stale controls and final integrity checks. This does not qualify a release or prove stability. The proof accepted a valid timestamp and rejected a stale object, wrong date, duplicate value, missing terminator and mismatched image in memory.

### Results in seconds

| Run | Total | Outside tests | Configure | Two builds | Publish | Tests | L0 | Restart | Package |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| A1 | 33.56 | 11.53 | 2.89 | 5.14 | 1.05 | 22.03 | 6.08 | 18.88 | 11.64 |
| A2 | 33.27 | 11.92 | 2.78 | 5.53 | 1.02 | 21.35 | 7.03 | 18.95 | 10.73 |
| B3 | 33.13 | 10.59 | 3.02 | 4.14 | 1.07 | 22.54 | 8.21 | 18.49 | 12.23 |
| B4 | 31.04 | 9.78 | 2.75 | 3.62 | 1.05 | 21.26 | 6.73 | 18.53 | 11.42 |
| C3 | 30.60 | 10.28 | 2.97 | 3.85 | 1.05 | 20.33 | 6.99 | 17.69 | 11.17 |
| C4 | 30.66 | 10.69 | 2.93 | 4.28 | 1.08 | 19.96 | 7.35 | 17.52 | 11.28 |

Tests overlap. Timings include process contention. The two warm A runs bracketed the early trials. Corrected B/C ran in B C C B order. Two samples per design cannot establish p95. No claim of stable 25 s.

### Eight-area review and recommendation

1. Performance. Mean A 33.42 s, B 32.09 s, C 30.63 s. C saved about 2.78 s overall. With unchanged stage ordering even perfect overlap inside testing leaves 27.97 and 28.21 s for the same observed guest and non-test costs. L0 already fits inside local testing.
2. Complexity. No permanent code delta. Avoid a second graph manager, persistent scheduling state or conditional success paths. Reuse the existing product verifier.
3. Ownership. Build owns freshness. The packaging transaction still owns failure recovery. Keep the guest pacing experiment in its driver only.
4. Simplicity. Drop the unused first presentation-shutdown relink. Reject synthetic dependencies without repeatable gains.
5. Dependencies. Only overlap inventory if the configured graph is stable and executable resolution is valid on an empty tree. Otherwise keep inventory after the final build. Do not move tests ahead of publication.
6. Correspondence. Retain all assertions and both CPU profiles. C needs a dedicated key-order stress series before any adoption. No reduction of idle windows, deadlines or desktop isolation.
7. Efficiency. Reusing two objects and images removes eight logical file payload reads across both builds, about 5.85 MB at measured sizes. Avoid a second scan of the app package or media. Same 57 test images examined, one republished per warm run. No physical disk claim.
8. Symmetry. Use the same proof on host and backend, retain both post-publication checks and ordinary product-only builds. Keep the shared components and production sources frozen.

Next isolate the build-only change with a native build target and one timestamp implementation. Keep the standard build entry free of new dependencies. Reuse a single successful console read per poll for both DOS prompts and distinguish read failure from absence. Do not skip configure, double publication, recovery or final drift checks. An aggressive time target needs further evidence on host build cost and guest waits.

## S46 P4–P10 delivery

Reference 7fa3049b. Production, public packages, XP sources, ROMs and installed configuration stay unchanged. Technical times run from qualification preflight to final verification before Git. The 25 s stretch target uses the nearest-rank p95 of 20 consecutive warm global full runs.

### Decisions and isolation

- P4. Qualification checks each entry object's freshness, unique date literal and terminated image string on the same buffers used for digests. Repeat after the second build and reject unchanged objects. Check host and backend at both destinations and after testing. The product-only CMake path retains its own proof. Added a valid single-digit day and negatives for stale object, stale date, duplicate, unterminated and missing image values. Avoid eight extra file payload reads across two builds. No persistent cache.
- P5. First build both production images, build requested test targets with the final pair. Global Ninja command closure 793 to 792, only the redundant CMake proof command excluded. Avoid relinking presentation shutdown against the throwaway first pair. Keep inventory after the build. With a missing executable CTest JSON retained the test name but omitted its command.
- P6. In separate instrumented package runs the same two DOS prompts shared one console read per poll. Polls 208 to 207, successful reads 374 to 207, characters 652880 to 369720, wall 11.407 to 10.935 s. A detached console previously satisfied both absence checks. Both now reject a failed read. Preserve visible monitor checks. In restart runs compare published metadata first, then copy the latest frame with the same generation and use the copied sequence. Polls 736 to 721, copies 736 to 53, duplicate copies 682 to zero, graphics copies 261 to 30. Logical frame payload 332785600 to 37448384 bytes, wall 18.976 to 18.808 s. One additional short metadata lock on changed frames. Memory traffic only, no disk claim.
- P7. Five isolated guest passes 17.248, 17.054, 16.885, 16.878, 17.264 s. Idle CPU 0–31.25 ms with the original 500 ms limit over 2 s. Reduce only the 30 internal gaps in WIN, PIF names and EXIT from 50 to 10 ms. Preserve final key, Enter, CLS, Alt transitions, first echo, mode, desktop, idle and deadline checks. Combined first pass including two test rebuilds 37.301 s, 259/259.
- P8. CMake trace 2.696 s configure and 2.191 s generation including profiling overhead. Ownership checks 493 calls, 0.547 s inclusive. Ninja glob verification covers C-VID but cannot replace configure checks on new Machine, test, integration, Types and Base files, cache locations and reparse points. Keep configure and its current ownership of positive checks.
- P9. Isolated host compilation, one warmup and six rotated runs per variant. Median main 1067.5 ms, lean Windows headers 1068.5 ms, precompiled headers 355 ms with 2545 ms cold cost and 29901984 extra bytes. All 19 objects 4393 bytes and identical after masking the compiler literal. Reject the extra I/O. Host compilation overlaps DLL work. Even removing it could save only about 0.8–1.1 s per pair of builds in observed traces. A separate timestamp translation unit would affect host main, a new private C source, host and root CMake files (estimate +9/-6), plus NXVM host object selection. No production change approved or made.
- P10. Give five long background checks explicit CTest cost 1. Keep low-cost jobs paired during integration, eight local slots, four public slots, resource locks and admission order. No synthetic dependencies. No standalone speed claim for ordering.

### Repeated verification

Warm Windows x86 runs with the same Ninja/ccache tree. Redirect both publication destinations to separate scratch directories with seeded INIs. Run all 259 identical names including 142 shared, 75 local unit, 20 integration and 22 checks. Both releases rejected stale images on every run. All 5180 results passed. Includes six desktop and two native audio cases per run.

Seconds in order: 29.09, 29.18, 28.49, 28.80, 29.31, 29.30, 29.36, 28.70, 28.49, 28.28, 29.19, 30.03, 31.54, 31.88, 31.13, 31.23, 31.66, 30.47, 28.66, 28.50.

| Seconds | Min | Median | p95 | Max |
| --- | ---: | ---: | ---: | ---: |
| Technical | 28.278 | 29.246 | 31.656 | 31.883 |
| Configure | 2.027 | 2.343 | 2.973 | 2.992 |
| Two builds | 3.286 | 3.530 | 3.987 | 4.186 |
| Publish | 0.882 | 0.932 | 1.036 | 1.051 |
| Tests | 19.520 | 19.913 | 21.034 | 21.204 |
| Shared within tests | 5.486 | 5.870 | 6.344 | 6.444 |
| Restart within tests | 17.055 | 17.318 | 17.566 | 17.571 |
| Package within tests | 10.883 | 11.079 | 11.344 | 11.490 |
| Outside tests | 8.561 | 9.333 | 10.756 | 10.849 |
| Outside tests plus restart | 25.629 | 26.726 | 28.188 | 28.420 |

13/20 below 30 s, none below 25 s. Runs 12–18 ended with documentation governance selftest. Run 14 vs 11 added 1.26 s configure/build and 1.08 s tests, of which restart grew only 0.19 s. No host cause inferred. Even perfect overlap within testing leaves the measured outside work plus restart. Further progress needs reductions on both sides of that boundary.

### Eight-area review

1. Performance. Median 29.246 vs P3 two-run reference 33.42 s. No stability claim or comparison of cold compilation.
2. Complexity. Named C/JS function estimate across changed code 82 to 81 functions, 502 to 502 decisions including function entries, peak 28 in prompt_roundtrip. Lexical estimate counts branches, loops, cases, catch, logical and conditional operators.
3. Ownership. Keep build evidence in qualification, console and guest probes in their existing test drivers.
4. Simplicity. Test C +57/-81, tools +54/-22, CMake +6/-2. No production changes, new scheduler or cache.
5. Dependencies. Retain product-only build and final test graph. No new cross-package or external inputs.
6. Correspondence. Preserve both CPU profiles, all outcomes, failure paths and dirty input checks. Extend the existing qualification fixture.
7. Efficiency. Reuse the build buffers and accepted frame. All 20 runs included. No extra per-run probes.
8. Consistency. Apply the same date and image proof to both targets and destinations. Preserve monitor and guest ownership boundaries.

Formal global full run-25740-3887 passed 259/259 in 29.098 s before Git. Configure 2.530 s, builds 1.771 and 1.640 s, publication 0.922 s, tests 19.744 s including L0 5.884 s. Both destinations rejected stale images and preserved INIs and guest media. SHA-256 host 5312128bc364e98cf8145eb7f8022dbd4ff85c4e8329f07d22c3f42e32163f83 and backend f1757fcd304ff93bac1d0ff4f615755fdb15ac6ed3e4d9ddd08c179443f6189d.

## S46 P11–P13 single-slot verification

Baseline c4b5e241. Scope and stop conditions cover both image proofs, the shared and local CTest registrations, queue generation and exact acceptance inventory. Reject extra reads of image payloads, lost negative controls, changed user inputs or reduced coverage. Only test/lib layout registration and manifest were unfrozen. No production change.

### P11 timestamp proof

The standalone build must work without Node. Delivery already holds both object and image buffers. A mandatory Node dependency or another CMake image scan would violate these constraints. Keep the two runtime implementations together under tools/checks, with the same compiler literal and installed image in the qualification fixture. CMake reports its literal through stdout. Node reuses the fixture bytes and checks the extracted literal with actual file times. Both reject the same broken terminator. Retain Node stale date, stale object, duplicate and missing literal controls. Swapping two images compiled in the same second was not a valid negative control. Isolated corruption of each terminator failed as intended.

Standalone CMake invocation time in ms, warm ABBA repeated three times on the same two objects and images. A separate processes 674.2, 570.6, 628.2, 682.9, 621.6, 580.1. B one process 611.7, 504.7, 563.6, 596.1, 582.4, 563.3. Medians 624.9 and 573.0. Remove the unused proof file and selftest write/read. Delivery continues to hash the same bytes used by its proof. No physical disk I/O estimate.

### P12 scheduling

Isolated full test entry on the same hot package, real shared registrations, native locks and exact 259 names each time. Times below are the tests stage only. First comparison ABBA BA, then CDDC DC, then EFFE FE. The single-slot study referenced the existing shared build directories with a scratch CTest registration override. Final implementation removes the original reservation at its owner.

| Variant | Tests seconds |
| --- | --- |
| A previous reservation and cost | 36.361, 19.500, 19.323 |
| B pair all unlocked background jobs, drop five costs | 22.071, 22.180, 22.043 |
| C previous slot counts independent of priority, drop five costs | 19.535, 20.068, 20.030 |
| D same slots, keep five costs | 19.291, 19.544, 19.654 |
| E one slot each, drop five costs | 18.788, 18.984, 18.672 |
| F one slot each, keep five costs | 18.701, 18.462, 18.804 |

A1 also had shared time 12.209 s and native audio processor time 12.84 s. Retained in the record. E saves 0.712 s against median A. The 0.087 s median advantage of F over E falls inside run variation. Adopt E. Remove automatic pairing, all three explicit double reservations and five cost overrides. Keep high priority for guest restart, four shared and eight local slots, L1 admission before L2, isolation, actual timeouts and native locks. Central inventory classification rejects multi-slot declarations before selection. Exercise invalid shared, local unit, integration and check properties in the existing fixture. Independent test/lib configured with 58 single-slot cases, all passed unfiltered in 4.34 s.

### P13 eight-area audit

1. Performance. Measure standalone proof separately from test time. Both improve in isolation. No change to guest behavior or claim of stable sub-25 s.
2. Complexity. Same lexical function estimate for affected JS as P10, 37 functions both sides, 168 to 161, peak main 19. Queue 12 to 10, prepare 12 to 7. CMake combines two identical executions with one optional backend branch and removes the two proof-file conditions.
3. Ownership. Move JS timestamp proof out of test publication. Keep raw registration in its component and enforce slot count globally.
4. Simplicity. Production and C test source zero. Build, manifest and tools +72/-67 including qualification fixture +19/-10. No new process, cache or scheduler.
5. Dependencies. Standalone product target checked both images without a JS proof process. No cross-package dependency. Staged handoff carries both timestamps.
6. Correspondence. Match exact tests, both profiles, desktop, audio, negative controls and standalone Lib scope. No other shared edits.
7. Efficiency. One CMake process instead of two, no proof file or queue cost-to-slot pass. Keep independent final release checks.
8. Symmetry. Both images share the same CMake function. Embedded and standalone Lib use the same source registration. All tests consume a single slot regardless of cost.

First formal run-1137-3167 failed the build ownership gate on the new CMake function prefix. Renamed to softpc_check_timestamp, reran ownership and the product-only target, then repeated global full. Final run-1329-14731 passed 259/259 in 29.485 s before Git, including configure 2.598 s, builds 1.924 and 1.917 s, publication 1.096 s and tests 19.130 s (shared 6.034 s, local 19.077 s). Exact names match A2. Inventory and generated local commands have no multi-slot reservations. Shared 142, local units 75, integrations 20 including six desktop and two native audio, checks 22. Formal tests improved from 19.744 s, total grew from 29.098 s. One pair cannot establish stability. Both destinations rejected stale images and preserved settings and media. SHA-256 host 309f7f6deb8cc48841d04f453f94cdd37793ed287f2759e4a0a301430a54ee32, backend c4043a3d040d6642bf3d31ac449d73d8fbb3e1e3f91a136dfc8862e6baea56d0.

## Owner requests and closure

好，验收通过，收口S45，保持T107开放。准入S46，挑战:技术验证耗时压缩到30s以内，不得增加重复IO、重复计算。第一性原理找出所有没有真正必要性的测试予以删除。该合并的合并 该精简的精简 覆盖真实有意义的测试场景。批准，仅解冻相关测试与清单。好，S46追加P3，采用多agent并行预研如何将全仓大全套技术验证稳定压缩到25秒以内，先隔离实测，不增加重复IO和计算，不降低有效测试覆盖，给我完整的优化方案和预期收益，暂不实施。好，批准S46追加P4至P10，按照你的建议依次执行。采用多agent并行预研，P6、P7先隔离实测，P8、P9先深入调研，涉及生产代码修改另行申报原因和规模。严格落实八项质量规范，不增加重复IO和计算，不降低有效测试和门禁覆盖，自行设定目标持续执行，老规矩大全套。好，批准S46追加P11至P13，按照你的建议依次实施。采用多agent并行预研，保持生产代码和公共十组件冻结，先隔离实测，确认有净收益后再实施。严格落实八项质量规范，保持架构统一、代码极简，不增加重复IO和计算，不降低有效验证覆盖，老规矩大全套。单个测试不得占用多槽。仅解冻该注册和清单，所有入口统一单槽。

批准收口s46

## P14 single cached build

T107 S46 P14. Compare the previous two passes with one final target set. Verify both timestamp-bearing objects and image literals, stale inputs, scoped targets, stage reuse, dual release, inventory and Git handoff. Stop on any lost coverage.

### P14 verification and review

Owner reopened the same S and authorized the execution-rule exception. Restore the brief from history with the previous acceptance intact. Baseline 02c98f1c. No new task number.

1. Performance. Alternate the old delivery build A and single pass B on the same warm Ninja tree and input digest. Order A1 B1 B2 A2 A3 B3. Compile stage A 3.808, 3.423, 3.561 s, B 1.996, 1.738, 1.785 s. Median 3.561 to 1.785 s. Complete build entry including configure and packaging A 8.328, 7.494, 7.549 s, B 6.046, 5.702, 5.618 s. No cold or stable sub-25 s claim.
2. Complexity. Same lexical JS method as P13, changed scripts 21 named functions, total 66 and peak main 19 unchanged. Build 4 to 2. Timestamp proof 2 to 4 to reject stale markers and out-of-interval compiler literals.
3. Ownership. Qualification owns the start time, proof checks the existing marker, object and terminated image string. No cache or new phase. The ordinary CMake product build already ran once.
4. Simplicity. Production and test C unchanged. Orchestration and proof +10/-13, regression script +11/-8. Eliminate the throwaway image pair, keep the final selected target closure.
5. Dependencies. Searched README, rules, design and tools for consecutive builds, rebuild and timestamp consumers. Small, full and staged build use one common invocation. Later stages retain object and image digests, input checks and publication verification. No consumer requires a rebuild timer. No shared package or mirror edit.
6. Correspondence. Existing qualification negatives extended with an older matching marker/object pair and a same-day stale compiler string despite refreshed metadata. Consecutive unchanged B1 and B2 changed both object hashes, both image hashes and both embedded times. Host 07:28:47 to 07:28:53, backend 07:28:46 to 07:28:52. Repeat that focused proof on build mechanism changes only.
7. Efficiency. One fewer product build and four fewer logical payload reads and hashes (2926238 bytes in the trial). Release and handoff drift checks remain. Full run-5254-23723 reached 26.526 s before Git vs 29.485 s in P13. Configure 2.286, compile 1.798, publish 0.993, tests 18.821 including shared 5.498 and local 18.760 s. Each image linked once. Only the removed pass is an attributable saving.
8. Consistency. Both images use the same freshness interval at compiler second resolution. Both destinations rejected stale publication and retained their INIs. Guest media unchanged. All 259 passed (217 units, 20 integrations including desktop and native audio, 22 checks). SHA-256 host 33ea18ba2086051786c843b27ebc7f34f9904cb7d8bf92a4a5028b086e518fff and backend f990385059981f38e880a0a5e9b9377141810fa4321eb4a1a320593b360c0332.

## P15–P21 repeated work

Audit P15 old image and timestamp decisions, P16 standalone publish, P17 manifest and supervisor verification. Measure P18 transaction hashes, P19 Git handoff and P20 input scans before adoption. P21 requires failure controls, drift detection, the same full inventory, eight-area review and remote verification.

### P21 evidence and eight-area review

1. Performance. Six samples per variant, alternating order after warmup. Single destination P18 preflight hashing median 1072.55 to 1005.25 ms (ranges 961–1133 and 885–1037). Wrong expected backend rejected with originals intact. P19 Git binary verification median 432.65 to 138.2 ms (385–478 and 134–142). P20 1192 inputs, identical digest, 206.7 to 188.75 ms (175–233 and 148–211). Probe saving is deterministic, timing ranges overlap. No guest code changed.
2. Complexity. Changed JS named functions, approximate branch and boolean count 103 to 102, peak 19 to 17 in main. No new persistent state.
3. Boundaries. P15 candidate proof replaces old-image timestamp comparison. P16 staged publish run-8566-10863 used run-8504-3251, accepted two different old images bearing the same compiler second, preserved INIs and skipped test inventory and package validation. P17 test reuse compares original command descriptors once. Package smoke owns supervisor verification. Isolated offline installation passed and wrong digest failed.
4. Size. Eight tool files +96/-75 including checks +16/-5. No new framework. Estimated logical reads saved per review and commit combined 109057260 bytes (image and product pair). Full avoids reading two old hosts in JS and an extra supervisor preflight. No physical disk measurement.
5. Dependencies. Preflight uses native CMake SHA-256. After staging, recoverable helpers still permit rollback. Git binary blob and qualification identities share bytes within each phase. INI retains Git conversion. Source, publication and media drift across phases remain checked.
6. Coverage. Permanent index-only, binary, media, INI and publication checks. Missing input retained its marker, directory read error propagated in isolation. First full run-8670-27132 caught a next-day object accepted by time interval alone. Restored same-date requirement and retained negative.
7. Efficiency. Final run-8860-27948 full 27.455 s versus P14 26.526 s. No full-speed gain established. Preflight 0.719, inputs 0.290, configure 2.716, one build 1.926, inventory 0.337, package 0.247, publish 1.024, tests 19.270 (L0 5.777 overlaps local 19.213), recheck 0.290 seconds. Git handoff is outside this interval.
8. Consistency. Both installations and independent INI preservation verified. Host e7af857d593b7a4b2982673a262afd24568bbe95c34dcffa30524b877da30d85 and DLL 7a634bbac4c323076979b28251fc9a4958ac1966decd3371571957bd673f916a. L0 142, L1 75, L2 20 including six desktop and two native audio, checks 22. All passed. Shared packages and production unchanged.
