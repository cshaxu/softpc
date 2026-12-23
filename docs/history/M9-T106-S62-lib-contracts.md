# M9 T106 S62 Lib contracts and audio scheduling

Accepted and closed through P16 (f93d6410).

## M9 T106 S62 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner extended S62 after P4. The Lib exception applied only to P5–P7 and affected clients. Owner approved P8 joint implementation, limited to Lib presentation and Emulator with affected consumers. UI and Machine are peers below Session. Owner approved P10–P13 after design P9. Lib exception only for Audio and affected consumers. Owner approved P14 isolated diagnosis and then P15–P16 for HLT and polling. |
| Objective | Simplify from Types outward and verify eight quality areas. Track the 50% challenge without hiding costs. |
| Non-goals | No edits to reference repositories, guest media or INI. Preserve semantics, test coverage and platform support. |
| Reference Baseline | Extension from SoftPC 4e127a1f. NXVM 6ead06755 and NTVDM64 7156d6f43b are read-only working-tree references. |
| Candidate Proposal | Four Lib owners, retained below |
| Files And ABI Surface | Types and Base retain A. Audio and Storage own production, tests and manifests. P8 starts from db0e5ad2. Console, Broker, KVM Base, Console and Window, Emulator UI and affected consumers, tests, checks and manifests only. P10–P13 start at 962dd732. Audio source, tests, manifests and affected callers only. Preserve both platform contracts. P15–P16 from 580759e9 cover only c_main.c, nt_sbdsp.c, matching tests, ledger, manifests and delivery. |
| Applicable Rules | Execution, documentation, architecture, coding, shared ownership and UI. |
| Verification | Parallel design review, focused checks, standalone package, full cached dual publication and complete tests. Use controlled Git handoff. |
| Expected Markers | Coverage ledger, boundaries, projected deltas, constraints and validation matrix. |
| Asset Needs | Coordinator owns build/s62 and associated delivery run-* logs and exit files. 3 GiB, ten minutes per job, investigate two minutes without progress. |
| Reporting Requirements | Eight review dimensions, net code and test costs, external handoff and coverage limits. |
| Stop Conditions | Reject semantic regressions, unsupported performance claims and out-of-scope edits. |
| Exit Criteria | Record P5 A decision, qualify P6 Audio and P7 Storage, verify publications and remote, qualify P8 with peer boundaries and full delivery. P9 compares Audio contracts, accounting models, migration costs and qualification requirements. P10–P13 require isolated benefit before adoption, Win95/Me rechecks and full delivery. P14 compares 962dd732 and 19b059a6 for WinMe DMA bytes and empty refills, with recommendations and limits. Verify IRQ return after HLT, DOS polling cost and Me playback with isolated probes and separate App-outward full deliveries. |
| Original Owner Request | 好，收口S61，准入T106 S62，按照你的建议采用多agent并行联合审计Types、Base、Console和Console Broker，允许重新设计接口契约和调整组件职责，核实三仓实际消费者，从第一性原理出发，重点消除防御性编程和上下游重复逻辑。先给我完整的精简方案、预计代码规模和圈复杂度变化，暂不实施。我的目标是代码量砍半。 |
| Similar-Issue Sweep | Trace state and failure ownership across native, common and outer layers, including tests that invent failures. |

## Four Lib owners and the cost of their contracts

## Scope and method

P1 is a read-only design review against SoftPC c3a5f8ae. Recheck moving
references before any implementation. NXVM 58a438d73 and NTVDM64
7439d55249 were working-tree comparisons including local edits. No build,
benchmark or cross-repository dependency. The approved expansion below supersedes the P1 estimates and numbering for execution.

Count each tracked C or H file in src/lib and test/lib under types, base,
console and console-broker once, including both platform branches and
header declarations. Reproduce with git ls-tree -r, git cat-file --batch
and splitlines. CC is the P1/S61 source measure per named function,
one plus if, for, while, case, logical AND/OR and ternary after stripping
comments and literals. It includes conditional source variants, including
the word if in preprocessor conditions inside functions. No macro expansion.
Do not compare that figure to a compiled CFG. File counts and group sums
are the coverage ledger. Every family below has a keep, redesign or
experiment decision. Acceptance requires measuring the final combined
diff and checking callers, tests and gates separately.

| Family | Production files / lines / CC / peak | Test files / lines / CC / peak |
| --- | --- | --- |
| Types | 26 / 1121 / 36 / 3 | 1 / 133 / 4 / 4 |
| Base | 25 / 1302 / 269 / 17 | 13 / 972 / 200 / 24 |
| Console | 3 / 315 / 59 / 10 | 3 / 377 / 50 / 13 |
| Broker | 8 / 1312 / 342 / 17 | 9 / 1967 / 403 / 23 |
| Total | 62 / 4050 / 706 / 17 | 26 / 3449 / 657 / 24 |

The production half target is 2025. Combined 7499 would have to fall to
3749 or less. Removing all comments and blank lines would still leave
about 3425 production lines. No credit for that, code generation, moving
files, packing statements or moving validation out to another layer.
Count caller, fixture, build, gate and manifest costs separately. Charge
new implementation outside the measured roots against savings.

## Consumers and minimum ownership

- Types owns portable vocabulary and platform renaming. SoftPC and NXVM
  share the current shape. NTVDM64 uses the earlier lib-nxvm/lib layout.
  Searching C-family production and test trees outside Types for a sample
  of 652 distinct macro, typedef and inline names found all 544 sampled
  platform names (469 production, 75 test only). Text matches are not
  build reachability. Keep the platform names, MSVC and C11 operations,
  including pointer atomics used by NXVM board DMA. Keep private platform
  headers, platform parity and explicit Atomic opt-in.
- Base owns values, host operations and portable cancellation priority.
  Each of SoftPC and NXVM has nine external wait_any call sites (PCM four,
  Machine three, KVM Console one, speaker or RunOS one). NTVDM64 has no
  equivalent external call. NXVM waiting.c uses the raw counter twice.
  KVM Window feeds KVM Base in all three. Native Broker also decodes
  records in the first two. Treat the older NTVDM64 signatures separately.
- Console owns logical lifetime, callbacks and two independent gates.
  Broker alone assigns generations and attaches native output. KVM Console
  worker writes mapped frames. UI writes monitor text and owns policy.
  Only UI calls the five Broker operations in SoftPC and NXVM. NTVDM64
  has neither component. Keep join, stale drops, current-owner comparison,
  partial cooked read cancellation and old-reader restoration. Session
  still owns prompts and commands. No guest or display selection changes.

## Proposed order and budgets

All reductions are net design estimates within the indicated family,
not measured patches. Groups exclude each other's deletions.

| Step | Change | Production lines saved | CC saved |
| --- | --- | ---: | ---: |
| P2 | Types contract and allocation controls | 0 | 0 |
| P3 | Base clock | 18–20 | 4 |
| P4 | Base synchronization | 16–22 | 7–10 |
| P5 | Base input and wait experiment | 2–4 | 3–4 |
| P6 | Console sink and generation setters | 12–18 | 4–7 |
| P7 | Broker control event results | 16–24 | 5–9 |
| P8 | Native preconditions | 18–27 | 23–31 |
| P9 | Bind output identity by value | 35–52 | 4–8 |
| P10 | Cross-layer review and final measurement | 0 | 0 |
| Total | Conditional on all proofs | 117–167 | 50–73 |

Expected production 3883–3933 lines and CC 633–656. No promised drop in
the peak of 17. UI and KVM Console may save another 5–9 lines and 1–3
CC outside the roots. If contracts must stay unchanged, reject the
affected candidate and report the smaller result.

### P2 — Types

Keep eight common headers (415 lines), twelve Win32 (602) and six Linux
(104). scalar_interface.h already verifies pointer width. Remove only
the duplicate two-line test assertion, retaining all other checks. Four
CRT aliases would save about seven lines locally but would collide with
fault substitutions in 12/18/5 test files across the three projects.
Keep wrappers unless a trial shows net savings including injection sites.
Do not retire MSVC support, weaken atomic order or fold unrelated headers.

### P3–P5 — Base

- Clock (5 files, 81 lines). Require live output pointers from internal
  clients. Name both provider functions base_clock_monotonic_counter,
  use the public declaration directly in milliseconds and retire the
  forwarding body and clock.h. Preserve native failure, positive frequency
  and overflow handling. Recheck both platform doubles, source ownership
  inventory and the private-call negative test in types_layout_selftest.
- Sync (5, 496). Remove task_wait_cancel as a separate public convenience
  operation. Use wait_any with zero events and a cancel task for polling
  and timed tests. Keep task_cancelled. Let both providers own null-safe
  event destruction. For create, prove all output slots, entry pointers
  and mode arguments before tightening their preconditions. Preserve
  clearing outputs on failed acquisition. Keep independent join and cancel,
  wake and destroy in Machine and audio. Never drop native error handling.
- Input (7, 417). Require valid decoder state, record and output only
  after checking both KVM Window submission paths and Broker. Keep the
  consumed/unmapped/rejected distinction, split surrogates, repeat and
  layout handling. No extra checks in callers to make the numbers work.
- Retain process (3, 103), text (2, 49) and SHA (3, 156). The second
  conversion on path failure differentiates capacity from malformed text
  and I/O. Importing Window-domain aliases to avoid it adds coupling.
  Keep strict UTF-8 and digest lifetime tests.
- Experiment only. Common wait_any builds event pointers then Win32
  builds handles. Try direct native handle construction from the original
  array plus optional cancellation. Reject duplication of cancellation
  semantics or a slower path. Check 0, 1, 2, 63 events, cancellation
  priority, pending auto-reset signals, index, timeout and failure. Keep
  63-event capacity. No savings booked. No new Linux implementation or build.

### P6–P9 — Console and Broker

- Require a live Console in setters. One generation setter uses zero to
  invalidate, while Broker still rejects wrap before activation. A valid
  output or event sink assignment cannot fail. Keep detach barriers.
  Remove unreachable attach-failure cleanup in KVM Console and equivalent
  status handling in UI. Cover real thread and allocation failure instead.
- INPUT_RESET and ACTIVATED are valid synchronous notifications. The sink
  returns void and absence is permitted. Use existing dispatch and remove
  synthetic control failure propagation, including the S61 P4 injected
  failure once the contract changes. Retain the result for ordinary
  reader delivery and real I/O, retirement, activation and rollback errors.
  Keep a missing-sink, stale-event and failure/recreation matrix.
- Trace create, replace, request, cancel and destroy before removing
  second checks in native lock, prepare, activate, retire and bound writes.
  Failed creation and partial retirement are distinct. Never assume a
  reader exists just because the backend exists. Keep signed COORD limits,
  actual handle validity, raw mode repair, display clipping, retry extent,
  genuine cancellation races and terminal failure if join is unproven.
  Linux remains unsupported with the same private signatures.
- Console already copies the output binding. Store backend context and
  output generation there alongside text and frame callbacks. Pass the
  logical Console itself as source and the copied generation to each
  typed callback. Remove Broker's heap object, current_output pointer,
  creator, forwarding callbacks and free paths. Use matching callback
  prototypes without casting function pointers. Do not fetch generation
  from mutable input state. Output lock protects each borrowed tuple,
  native gate checks source and generation after entry. Detach outside
  the native gate while transaction exclusion remains held. Recheck
  creation cleanup that currently uses current_output as an activation
  marker. Preserve reference lifetime across UI destruction. Test delayed
  old writers, A-B-A, raw and cooked rollback, stale output, no sink,
  failed creation, final disposal and handle balance. Compare performance
  with real native switching. This is independent of S61's rejected
  two-slot cache.

### P10 — Evidence and limits

Keep all equivalent cases, gate negatives and the real display integration.
Types test minus two lines. Estimate another 25–55 lines and 4–10 CC saved
across Console-related test adaptations including external doubles, before
new concurrency coverage. Base fixture and gate costs are unpriced. Do
not claim these as a net test reduction. Account separately for CMake,
manifests, platform selection, public name and private adapter checks.
No registration cuts. Re-run the standalone package and full Lib-outward
qualification with desktop and native audio on the final candidate.

Review user timings, CC totals and peaks, ownership, source and test
deltas, dependency direction, source-test correspondence and execution
efficiency. Recheck the three working trees and verify actual diff and
remote identity before acceptance. The best estimate still leaves 1858
lines beyond the production target. Even eliminating the entire Broker
and Console would leave 2423 lines in Types and Base alone. A new proposal
to remove supported behavior would need explicit tradeoffs and approval.

## Approved expansion

好，批准扩充S62，按照这九个阶段重新规划。采用多agent并行预研，从零设计的角度重新审视分层和接口契约，保持架构统一、代码极简、风格正规对称。

要求架构/代码的一致性和对称性纳入质量规范，成为八条质量规范。已有审计文档批准提交推送。

自行设定目标执行S62。从底层向上逐层解决，最终公共八组件完全符合质量规范。

The execution ledger covers all tracked files beneath src and test for
Lib, Emulator, x86-debug and x86-ibmpc. For each stage retain demonstrated
semantics, simplify a proven redundancy or reject with evidence. Count
caller, test, manifest and gate changes separately. The P1 reference to
untested alternatives is historical. No change to external repositories.

1. Recheck the real dependency graph, independent package and both consumers.
2. Apply Td S34. Keep established owner prefixes and platform renaming.
   Order constructor outputs last, callback before context. A buffer and
   capacity form one argument group. Preserve mandated calling conventions.
3. Types and Base contracts, provider parity and affected tests.
4. Logical Console and native Broker ownership and fault boundaries.
5. Inspect the KVM text frame mapping, validation and output lifetime.
6. Adapt UI and outward callers in dependency order, including both x86 owners.
7. Keep coverage through test migration at each owner, check fixture symmetry.
8. Extend mechanical checks with positive and negative controls.
9. Compare three trees, report the eight areas, run full qualification
   and verify the published files, reviewed tree and remote ref.

Deliver related changes together when changing a contract requires its
callers and fixtures to build in the same revision. Keep builds standalone.

## P2 — Simplify Base provider and wait contracts

Stage 3 removes the clock forwarding header and uses direct platform exports for pure operations. Retain the common wait contract including cancellation priority, 63 events and failure propagation. The cancellation-only wrapper had no product consumers. Both provider doubles and Machine exercise the common operation. Writable output and decoder lifetime belong to callers. Preserve Types renaming and CRT injection. Direct event indexing versus existing arrays at 180000 waits per case, eight alternating runs, median ns 836.71 to 850.69, 931.66 to 938.63, 952.36 to 934.87 and 901.55 to 968.47 with equal sums. Reject this alternative.

Lib outward, two cached passes and both publications verified. 20 gates, 193 unit and 19 integration passed. Stage seconds {'configure': 2.166, 'build': 62.963, 'rebuild': 1.941, 'publish': 1.226, 'tests': 30.733}. SHA-256 99a9b00a6c36bd12cdbe8418b22624cccaf8d4346fd8ed95e380257dde64e4c7.

## P3 — Give Console bindings independent output identity

Stages 4 and 5 pass the source and bound generation directly through the existing output gate. Broker owns native I/O and rollback. Valid object setters cannot fail. Replace synthetic setter failures with reader and worker failures. Isolated 12 entries passed, eight cancellation/shutdown fault processes returned the specified 6. Replacement output 3 with input 1 proves independent binding identity. Retain text conversion because bank, underline, native attributes and previous-frame comparison have distinct semantics. No ownership edge back from Console to Broker. Production -128 lines and tests +2.

Lib outward, two cached passes and both publications verified. 20 gates, 193 unit and 19 integration passed. Stage seconds {'configure': 1.45, 'build': 12.373, 'rebuild': 2.123, 'publish': 1.339, 'tests': 28.329}. SHA-256 26c0d107e27b753f305ab682096f47a3a5da538545a6a78ef83976f8c6a7bcf7.

## P4 — Align shared interfaces and eliminate repeated setup

Stages 6–9. Eight-area review against 7c0043fc. Final standalone Win32 x86 Release copy of only the eight directories passed 125/125 in 9.70 s including desktop and native audio. No Linux build or new implementation.

| Package | Production lines / CC before → after | Test lines / CC before → after |
| --- | --- | --- |
| Lib | 10727 / 2551 → 10540 / 2484 | 12026 / 2467 → 12030 / 2469 |
| Emulator | 3832 / 919 → 3824 / 915 | 4482 / 956 → 4496 / 955 |
| x86-debug | 19071 / 3706 → 19068 / 3706 | 1211 / 321 → 1210 / 321 |
| x86-ibmpc | 568 / 95 → 572 / 95 | 550 / 165 → 550 / 165 |
| Total | 34198 / 7271 → 34004 / 7200 | 18269 / 3909 → 18286 / 3910 |

1. Performance. Isolated x86 Monitor, eight ABBA samples per binary, one million submit_line calls each. Reject lookup-only due to slower short requests. Reuse parsed command and clear result once per public operation. Mixed median 440.27 → 335.28 ms and short lifecycle 349.505 → 225.595 ms, sums 84000000 and 3000000 unchanged. Coordinator repeated short commands, baseline ms 341.73, 332.35, 334.37, 287.80, 282.49, 304.96, 285.12, 308.67 versus 221.24, 221.62, 226.73, 210.88, 177.16, 177.79, 177.41, 186.63. No claim of guest speedup. Actual Broker display switches passed in 1.00, 0.57 and 0.53 s across P2–4, single runs only.
2. Complexity. P1 lexical metric. Four lower owners 706 → 646 with peak 17, tests 657 → 654 with peak 24 → 23. All-package peaks unchanged at gettoken 263 and test main 61. Grammar decisions merit independent differential testing before decomposition. Additional test branches exercise distinct outcomes.
3. Boundaries. Shared C/H production files 157 → 156, functions 1490 → 1481. Tests retain 108 files and 851 functions. Keep Audio pending as an in/out limit and count. Frame storage is caller-owned and reusable. Storage opens file and queries size once, all creation variants share allocation and cleanup. Window removes only checks after live context acquisition.
4. Size. Four lower owners 4050 → 3889 lines and tests 3449 → 3433. Half target unmet. Removing real rollback, platform mapping or error ownership for a numerical target would change behavior. Shared source +389/-583, tests +347/-330, eight application and fixture files +29/-29, checks +39/-1, manifests +112/-113, package README +3/-3.
5. Dependencies. No new target, reverse include or reference-repository edge. At NXVM 5fb2ea5e5 update RunOS session creation and firmware paragraph assembly on import. At NTVDM64 472f81f93f account for older lib-nxvm keyboard and Console contracts. Rebuild consumers together. Neither external project was changed or qualified.
6. Test ownership. Preserve PCM, capture and storage failure controls. Monitor regression feeds an old prompt into the independent lifecycle entry. Frame diagnostics, xasm bounds, input release and snapshot digest call counts follow the updated contracts. No case removed from the CTest roster.
7. Efficiency. Parallel provider, Broker and outer experiments reused cached builds. Initial compile caught a macro-bound digest double. Include substituted functions when auditing call sites. Reran both suites after the final naming pass.
8. Regularity. Receivers precede inputs and output groups. Registration pairs sink then context, invocation retains context first. Match x86 declarations and definitions, keep platform renaming and native lifetime checks. Shared header scans cover named out parameters, capacities and typed sink ordering with positive and negative fixtures. They cannot infer ownership of arbitrary unmarked pointers or prove callback semantics. Retain explicit review for those.

Lib outward, two cached passes and both publications verified. 20 gates, 193 unit and 19 integration passed. Stage seconds {'configure': 2.14, 'build': 46.427, 'rebuild': 1.829, 'publish': 1.229, 'tests': 27.86}. SHA-256 05837b79391dd805dfa4cc5624e8b9303f6e4559b21ac27984d80588178835f6.

## Independent Lib extension after P4

好，批准S62追加P5至P7，按照你的规划采用多agent并行预研、主会话审计合入，先把独立Lib组件治理完。公共Lib仅限本次整改解冻，允许同步整改受影响的外层消费者，严格落实八项质量规范，性能优化先隔离实测，老规矩大五件套。P8先给我完整的联合架构重设计方案，暂不实施。

This sequence supersedes the original P1 estimates. Count tracked C/H as above.
At 4e127a1f the nine Lib directories total 10540 lines and CC 2484.
Review each family against both references, retain with consumer evidence or
change with an isolated comparison and regression. Include outward costs.
No changes to the mirror, installed user settings or reference repositories.

| Stage | Production lines / CC | Tests lines / CC | Decision required |
| --- | --- | --- | --- |
| P5 Types and Base | 2383 / 290 | 1086 / 206 | Keep cancellation and join ownership, both platform contracts and renaming |
| P6 PCM and MIDI | 1484 / 435 | 1482 / 286 | Compare queue, endpoint and progress ownership. Preserve pause, controls and MIDI completion |
| P7 Storage | 775 / 202 | 921 / 195 | Compare typed streams and shared resources. Preserve direct, overlay, errors and partial transfers |
| P8 joint presentation | 5898 / 1557 plus UI 533 / 124 | Review interaction boundaries | Approved after P7, including worker, exchange, console and host ownership |

## P5 — Retain task lifetime contracts after three-tree review

Decision A. No Types or Base source, ABI, test or platform changes. In src and test search for base_sync_task_request_cancel, join and destroy, and event_wait. Machine joins independently after failed requests to protect borrowed state. Normal destruction also handles partial construction. PCM and the SoftPC speaker request cancellation before unblocking native or FIFO waits. The final destroy still needs to cancel a task during initialization failure. Win32 permits waiting again and Linux tracks joined to avoid a second pthread_join. RunOS uses single-event waits and NXVM DMA needs pointer atomics. NTVDM64 uses its own task layer. Failed keyboard transitions can leave a scan or key, so retain output cleanup. Preserve previous wait benchmark decision and provider symmetry. No runtime optimization claimed, no added dependency, test migration or CC change. Reused the existing negative tests and cached run while isolating P6 and P7 outside tracked inputs.

Lib outward, two cached passes and both publications verified. 20 gates, 193 unit and 19 integration passed. Stage seconds {'configure': 1.533, 'build': 1.955, 'rebuild': 1.864, 'publish': 1.152, 'tests': 28.048}. SHA-256 0dbe8b4404d637e8d2599497ffec285515ad7502a49210362b464fb0fa67896d.

## P6 — Borrow contiguous PCM batches until endpoint acceptance

The PCM worker alone consumes the FIFO and advances the epoch on clear. Producers append only to free space while submitted samples remain counted. Keep native acceptance bounds, error checks and public epoch semantics. Keep the native wait and task cancellation check before submission. No extra platform coupling, MIDI changes or public ABI changes. Splitting wrap into two submissions failed the existing three-frame test. C borrows a contiguous range until acceptance and copies a wrap into the existing 4096-byte scratch area. Both reach one submission and accounting path. Extend partial acceptance at index zero and at the final slot. No removal of coverage.

Isolated i686 Release worker with simulated endpoint. Eight runs per variant, elapsed ms for 30720000 frames at most 511 per request. Baseline 100.644,103.482,98.983,102.358,96.413,97.528,96.625,97.751. Epoch-only cleanup median 101.219. C 82.520,83.917,92.590,87.944,99.323,84.527,86.971,91.152. At 64 frames per request, 3840000 frames, baseline 84.474,75.152,75.393,77.133,76.745,83.902,74.285,84.468. C 89.200,70.656,68.080,64.494,69.954,69.399,69.802,79.309. Medians fell 11.1% and 9.2%. Separate indexed stereo sequence comparison passed all 30720000 frames. These are queue measurements, not guest speedups.

Four private overlay cold boots from P5 objects, baseline and C once each per guest. Win95 both 59 batches, 27520 frames including 25990 nonzero, 1219 ms each. Me both 266 batches, 122464 frames including 114441 nonzero, 5531/5532 ms. Per-batch counts match. Accepted, submitted and consumed totals equal, no failure or refill after reported exhaustion. Ended private processes after music. No acoustic, shutdown or manual guest snapshot claim. Read-only batch qualifiers in the final source produced identical Release assembly excluding the file directive.

Audio 1484 to 1486 C/H lines, CC 435 to 433. Worker 15 to 16 for necessary wrap distinction, submit 18 to 16, observation 11 to 10. Tests 1482 to 1488, CC 286 to 287 for both offsets. Existing ownership, symmetric platform signatures and test doubles retained. Initial full run passed 231/232. Package desktop restart stage 16 failed after the second start, cause unconfirmed. Unchanged isolated case passed three times (11.34, 10.49, 10.42 s), followed by the full retry below. No timeout or oracle change.

Lib outward, two cached passes and both publications verified. 20 gates, 193 unit and 19 integration passed. Stage seconds {'configure': 1.685, 'build': 1.952, 'rebuild': 1.988, 'publish': 1.254, 'tests': 26.881}. SHA-256 ad05023b5af5d93ccd8e05517210d46eb3983fed5d449c4da4a41c8fa938f0ba.

## P8 joint presentation contracts

Implementation approved against the P7 tree. UI standardizes host interaction and Machine standardizes guest execution as peers. Session coordinates both. Neither peer depends on the other.
Lib presentation scope is Console, Broker, KVM Base, Console and Window leaves
(5898 lines, CC 1557). Emulator UI adds 533 / 124. Count Machine and Session
edits and tests separately. The 50% Lib target remains unproven.

### Responsibilities and competing approaches

- Keep the boundaries with local cleanup only as the control. Expect about
  25–57 fewer Lib lines and 11–24 fewer decisions. Do not charge identical
  removal twice or count moving code to UI as a saving.
- Reject merging the Broker reader and Console drawing under current locking.
  Replacement holds the native output lock across deactivation and waits for
  reader retirement. A reader doing a frame write could wait for that lock.
  A single blocking presenter also conflicts with presentation_plan.c.
  Running in Console selection with a graphics frame and console_control off
  activates both raw Console and Window. Blocking console output must not
  starve window messages, retirement or acknowledgement.
- Prefer shared component protocols with independent execution. Base owns
  ordinary synchronization. KVM Base owns frame exchange, admission, wake,
  control order, input identity and retirement. Keep Window's native message
  pump, startup-ready versus early-exit wait and exit code. Console uses a
  separately signalled terminal wake. Do not introduce an OS-thread facade
  or lose join failure semantics. Broker owns the native input session.
  Console owns logical callbacks and lifetime. UI owns selection, fullscreen
  preference and restoration. Session routes actions and reconciles the plan.
  Machine publishes the guest's frames independently of that plan.

### Contract and validation order

1. Pin the baseline with blocked reader, stalled frame and failed-switch
   tests. Validate both typed commits and Machine's paired publish before
   restricting the text writer. Keep stream writes UTF-8 checked. Require a
   source boundary check for every direct and indirect writer in the shared
   source and test packages. Only KVM Console maps production cells. Broker
   consumes a borrowed frame and cannot publish one. Preserve the original
   invalid-value tests at the producer before removing Console's second
   value walk. Keep layout, stride, capacity, arithmetic and native limits.
2. Console owns one four-byte logical cell with a BMP code unit, foreground
   in the low nibble, background in the high nibble and one underline byte.
   Prove size and offsets at build time. Replace four views of one allocation
   with one typed array. Keep palette and cursor separate. No CHAR_INFO or
   host aliases outside the provider. Validate the active cells and both
   character banks before publication. Map and compare with the last successful
   mapped image in one pass, before overwrite. A new buffer, changed dimensions,
   failed delivery or missing previous frame forces dirty. Broker can always
   force output after rebinding, native resize, text writes or partial failure.
   Preserve old coverage until a successful retry. Test changed glyph maps,
   differing strides, split cursor, underline and palette-only changes.
3. Represent the Broker's logical lease by Console, mode and generation.
   Prepare the proposed value before switching, commit only after activation.
   Keep the native in-flight identity independent. If activation fails restore
   the previous cooked request. Failed rollback leaves a terminal failure.
   Release the native lock before detaching the retired output and draining
   callbacks. Test A to B to A delayed writers, raw reset, cancellation and
   partial lines, failed join, failed activation, handle and reference balance.
4. Exchange owns the four reusable payload slots. Mailbox borrows the
   exchange and queues copied controls, with separate locks and reserved STOP.
   Keep only the latest pending frame and never coalesce controls or ACKs.
   One SET_FROZEN request takes a boolean. Keep async ACK in FIFO order with
   caller-owned waiting. NTVDM64 window_controller.c directly uses typed
   commit and the freeze barrier. It needs a separate consumer update on
   import. Do not introduce Session in that path. Keep independent terminal
   wake if ordinary notification fails. Exercise saturation, held frame lock,
   pending input reset, failed notification and exactly one retirement.
5. In Window compute source dimensions once per acquired frame. Keep client
   geometry, valid surface extent and frame identity distinct. Resize can
   synchronously deliver WM_SIZE. Revalidate the actual surface after it.
   Unite snap, DPI, scaling and fullscreen size decisions without another
   persistent cache. Keep normal placement, adaptive fullscreen and forced
   capture on entry. UI alone restores fullscreen across CAI. Only CAF from the active Window
   source toggles fullscreen. Ignore Console and stale sources. Test program start, guest
   start/stop/reset, pause, graphics/text transitions, CAI/CAF/CAM and focus
   loss. Preserve I-F-M-P-D-T routing and guest Alt+Enter.
6. Change consumers and doubles atomically with each interface. Verify the
   eight-directory standalone suite, both CPU profiles, native display and
   full delivery. No new Linux implementation. Measure unchanged frames,
   forced redraw, resize, switching and paused shutdown in alternating builds.
   Reject regressions, missed controls, weaker failures, new reverse edges or
   extra copies. Compare peers, CC, source, tests, elapsed time and ownership.

Estimated reduction with this approach is 35–70 lines / 10–23 CC for
Console, Broker and KVM Console, 85–175 / 34–70 for KVM Base and Window,
and 8–20 / 3–8 separately for UI. Treat as experiment budgets, not observed
savings. No assumption that each boundary must change.

## P7 — Share file sizing and exact write accounting

Storage keeps the public reader and writer types distinct. SoftPC extensions stream snapshots, serial flushes and parallel output consumes a partial prefix. NXVM MyNES uses typed streams while FDD and HDD use fill and memory overlays. NTVDM64 has no corresponding public API consumer. Keep existing sharing, exclusive Direct access, truncation, append and platform failure behavior. No performance change claimed. The file owner now checks length and limits once for whole-file reads and media. Callers retain close responsibility even on a size error. One private exact-write operation optionally reports progress. No mode tag, alias or new dependency.

Storage 775 to 770 lines, 44 to 43 functions, CC 202 to 198. Owned read CC 12 to 9, maximum stays 12 in digest traversal. Tests 921 to 926 lines, CC 195 to 196 for invalid buffer progress and exactly one close after a limit error. Production +36/-41 and tests +8/-3 across three files each. Existing Win32 and Linux doubles use the same signature. Seven isolated cases on the sizing candidate preceded the full run. Rechecked the final eight-directory copy independently, Release 125/125 in 9.99 s including desktop and native audio. No native Linux build. P5–P7 together reduce Lib from 10540 to 10537 lines and CC 2484 to 2478. Corresponding tests add 11 lines and 2 CC. No changes to clients or the XP mirror. The half-size challenge remains unmet.

Lib outward, two cached passes and both publications verified. 20 gates, 193 unit and 19 integration passed. Stage seconds {'configure': 1.528, 'build': 7.288, 'rebuild': 1.987, 'publish': 1.309, 'tests': 31.697}. SHA-256 a63d37ed6be151ab555d78ba1ec710daba591b729870f4dfd1112910b3d4c3b4.

## P8 — Unify presentation contracts and enforce frame ownership

Owner approved implementation with UI and Machine as peers below Session. Parallel candidates reviewed and integrated together from db0e5ad2. NXVM still needs the new logical cell and UI consumer on import. NTVDM64 ntcon-exe/window_controller.c should use kvm_window_set_frozen(view, next) within its existing barrier. No changes to either reference.

- Performance. Isolated i686 Release worker mapping plus Console validation with a checksum sink, 20000 frames of 80 by 25. Unchanged samples in ms 338/320/329/338/325 to 104/111/105/104/98. First cell changing 183/203/201/210/192 to 96/102/99/102/101. Excludes native writes and locking. Cell storage 5 to 4 bytes. Isolated 3600 graphics frames 640 by 480 median 474 to 479.5 ms unchanged, 180.5 to 175.5 forced. No stable Window speedup claimed. Six alternating whole fixture processes including startup, median ms for UI composition 22.25 to 21.00, Broker switch suite 20.90 to 18.90, resize/capture 21.70 to 22.65 and retirement 26.70 to 30.15. These include changed assertions and OS scheduling. No end-user latency or manual focus claim.
- Complexity and size. Production C/H by owner, lines / CC delta. Console -7/-9, Broker -7/0, KVM Console -12/-5, KVM Base -12/-1, Window -16/-5 and UI -13/-1. Changed production functions 134 to 137, maximum 30 to 24. Lib 10483 / 2458. Net -67/-21 including UI. Below the estimated reductions. No 50% claim. Test C/H -3/+8 including new failure assertions. Gates and manifests counted separately.
- Boundaries and simplicity. No new files, locks, worker or forwarding API. One mapped array replaces four views. Failure exits the worker, rebinding forces native refresh. Broker commits a single logical lease after activation and detaches after releasing native output. STOP and control share a single unlock path. Exchange already owns four slots. Retain independent terminal wake, native input and display roles for the lock and liveness reasons above. The surface owner checks the live DIB after reentrant resize. Window consumes one asynchronous frozen value with ordered ACK. UI owns selection across guest resets.
- Dependencies and symmetry. Common input/failure options for both leaves. Session and Machine production unchanged. Lib accepts a caller-specified paired publisher, only Emulator designates Machine. The lexical checks cover direct and address references in shared source/tests and app consumers, excluding comments and strings. They do not evaluate token pasting. Existing peer boundaries retained. No new Linux behavior.
- Test correspondence. Reject invalid final-cell attributes and both banks through actual typed commit. Reject invalid Console map before Machine advances either publication. Keep capacity, active stride, palette and cursor checks. Assert rollback lease, reentrant mismatch and retry. First standalone build found a stale white-box lease access. A subsequent failed assertion exposed a fixture restoring its old input instead of recording the last displayed output. Corrected both. Eight directories standalone 125/125 in 10.28 s.
- Execution. First full 231/232 caught an outward path in the new Lib gate. Moved designation into Emulator's verifier, added a negative case and repeated both independent and full runs. Stable caches retained.

Lib outward, two cached passes and both publications verified. 20 gates, 193 unit and 19 integration passed. Stage seconds {'configure': 2.059, 'build': 3.877, 'rebuild': 2.392, 'publish': 1.447, 'tests': 30.624}. SHA-256 da4d99eb2d06f65d5e92ab2e9c5f63390194e65b0617e557d53144bf3407c352.

## P9 — Lib Audio ownership and accounting design

Owner request — 好，在S62里面追加P，深入设计一下lib/audio

Design only against SoftPC 774b0045. Reviewed the working sources of NXVM
ef1c9513a and NTVDM64 0834535988 as read-only consumer references. No
production, build, platform, ABI or test change. Keep the P8 binary.

### Inventory and dependency direction

All ten production C/H files and eight corresponding test C/H files under
Lib Audio, including headers, provider stubs and the PCM probe. P1 lexical
complexity counts each named function and its decisions.

| Owner | Source lines / CC | Test lines / CC | Direction |
| --- | ---: | ---: | --- |
| PCM | 1088 / 298 | 1149 / 208 | Types and Base. Common stream owns order and one worker per stream. WASAPI owns endpoint resources. |
| MIDI | 398 / 135 | 339 / 79 | Types. Common code checks messages. WinMM owns native headers and events, with zero Lib MIDI workers. |

Both have a public contract, a private header, neutral code and sibling
Win32 and Linux providers. The architecture table mentions FM but no such
Lib source directory exists here. Do not invent a third transport. Keep the
two leaves independent and UI and Machine as peers. Audio has no Session,
emulator clock, mixer policy, guest protocol or platform selection branch.
Linux remains unsupported with matching signatures, no new implementation.

Production references outside Lib, excluding test doubles and declarations:

- SoftPC compat/audio.c owns speaker synthesis, a separate task, capacity
  checks and cancellation. Its wait is independent of the endpoint worker.
  compat/sb_pcm.c caches a reusable endpoint and manages gain, notification,
  pause and clear. nt_sbdsp.c uses accepted minus consumed to schedule DMA.
  compat/sb_midi.c serializes complete messages, waits on full SysEx slots,
  cancels waits, saves and restores optional host volume.
- NXVM MyNES queries capacity before pulling PCM. MyRaidenII and MyPC110
  handle partial enqueue, wait and cancel independently of machine stop.
  Preserve the 512-frame submission contract and nonblocking prefix result.
  No external Lib MIDI production calls found there. No matching Lib Audio
  consumer found under NTVDM64 src. Do not require reference checkouts.
- MIDI query_capacity has native, platform and fixture coverage but no
  external production call in the three source trees. Keep it until an
  equivalent observation of all four slots exists and API removal is approved.

### Compare designs

| Candidate | Disposition | Evidence or rejection test |
| --- | --- | --- |
| A. Current P6 FIFO and two accounting updates | Control | Contiguous borrowing and one wrapped batch already work. Preserve P6 as the comparison build. |
| B. One PCM accounting transaction and native writable grant | Preferred isolated experiment | Remove redundant indices and the initial repeated padding query without changing guest producers. |
| C. Direct caller-to-WASAPI or one shared blocking Audio worker | Reject for current contracts | The caller must return without waiting, short tails must drain without further calls, and a blocked speaker or SysEx must not prevent DSP progress or shutdown. A shared scheduler would require independent readiness, cancellation and ordering per output. |
| D. Caller leases two ring spans | Defer | Changes all three NXVM producers and guest conversion lifetime. Two independent submissions already broke the P6 wrap contract. Only consider a single logical two-span commit with measured whole-chain savings. |

### PCM from first principles

Within an epoch let A be frames copied into Lib, S the prefix accepted by
the endpoint, and C processed input frames. Preserve 0 <= C <= S <= A and
A - S <= 4096. Distinguish writable FIFO capacity from device progress.
One queue, one writer, one draining worker. The producer can append while
a worker borrows a batch, since S cannot advance until that borrow ends.

    write = A % capacity
    read = S % capacity
    queued = A - S
    writable = capacity - queued
    endpoint_pending = S - C
    total_outstanding = A - C

For A=5000, S=4095, C=4000, a 905-frame batch starts at the last slot.
If interrupted after 17 accepted frames, S becomes 4112 and the next read
starts at 16. Exactly 888 frames remain in the FIFO. If C stays 4000 the
guest still has 1000 frames outstanding. A full ring has equal read and
write positions, distinguished by the difference of totals. Clear resets
all three totals and advances the epoch together.

Today audio_pcm_stream_submit calls observe_progress, publishes counters
and notifies under the mutex, then locks again to retire head/count and
signal space. A callback can wake a reader between them. This is an
observable ordering opportunity, not a reproduced guest fault. Never derive
indices while keeping that split. Proposed worker transaction:

1. Under lock choose control or batch, pin the prefix by leaving S unchanged.
   Keep 1024-frame batch limit and one scratch copy only on wrap. Unlock.
2. Wait for space and return a fresh writable frame count from the same
   padding query. Check task cancellation after waking. The sole submitter
   uses the grant immediately, capped by remaining frames. Invalidate on
   interruption, clear or endpoint restart. Reacquire before any further
   chunk. Keep the post-write consumption observation separate. No endpoint
   call or blocking wait under the stream mutex.
3. Return the actual released prefix even on interruption or later failure.
   Lock once. Validate against the borrowed length. Advance S by that prefix,
   never by requested length. Commit observed C, FIFO space, flush completion
   and first failure consistently before any external readiness notification.
   Continue on interruption only after checking control and cancellation.
   On terminal error preserve cleanup and wake waiters without replay.
4. Only then retire stored head/count. In a separate variant remove the native
   duplicate submitted total by returning native padding, including a final
   stopped observation before reset. Compute C=max(0,S-padding) to exclude
   priming silence. Preserve monotonicity and native buffer bounds. Never
   report unplayed audio as completed after a failed observation.
5. Keep control semantics distinct. Flush waits for S=A. Pause with limit L
   waits for C>=max(0,A-L), stops output, observes final consumption and
   returns the exact discarded suffix A-C before epoch reset. Clear preserves
   activity. Disable flushes and clears. Gain affects future submissions.
   Caller wait cancellation, worker shutdown and native interruption wake
   different waiters. Do not collapse them into one sticky flag.

Arithmetic probe in memory, separate from executable qualification. For
capacity 8 enumerate every start, queue length and prefix. For 4096 enumerate
every start and lengths 0,1,511,512,513,1023,1024,1025,4095,4096 with unique
prefixes min(length,k) for k in 0,1,511,1024. For both use S=start plus
0, 2^32 or 2^64-2*capacity. Compare derived read, tail and remaining count
against explicit advancement. 1080 and 417792 cases passed. This does not
exercise native timing, counter overflow rejection or concurrency.

### MIDI and common conventions

Keep ordinary short messages behind prior SysEx and let realtime interleave.
Retain four stable 4096-byte slots until successful unprepare, even on send
failure. Test a single reap pass returning free count and first available slot
instead of rescanning in submit. Finish the whole pass to surface a later
unprepare failure. No persistent free list. Reset's pre/post scans observe
different device states. Keep both, interrupted-message termination and
retryable destruction. Preserve device-wide optional volume separately from
per-stream PCM gain. Keep short message length validation readable. A table
is justified only by exhaustive equivalence for all status and data classes.

### Suggested order and acceptance

1. Pin existing producer, cancellation and failure cases in the PCM smoke
   fixture. Replace synthetic head edits with coherent baseline counters and
   matching native observations or real fills. Split the CC 50 test main by
   lifecycle, batch and progress responsibility without losing a fault case.
2. Compare B accounting alone, then the grant alone, then their combination.
   Estimate 15–40 fewer production lines and 5–14 fewer CC for accounting,
   5–15 lines and 2–5 CC for grant reuse. Include both provider contracts
   and mocks. No extra state, new files or public ABI required.
3. Independently measure MIDI slot selection. Budget zero to eight fewer
   lines and zero to two CC. Reject if optional out parameters cost more than
   the second scan. Combined estimate 20–63 lines and 7–21 CC saved, before
   test changes. This does not demonstrate a 50% reduction.
4. Assert exact sample order, partial failure, wrap, concurrent append,
   full FIFO, epoch and count limits, cancellation between wait and release,
   pending progress, failed notification, inactive gain and retryable cleanup.
   Use the existing PCM probe, Win32 doubles and native MIDI suite. Count
   padding queries, wakeups and lock acquisitions, then alternate Release
   runs for Win95 and Me startup music, first DMA, pause/save/load, restart
   and stalled speaker. Check prefixes and completion order, no duplicate
   tail, no missed interrupt or throughput regression. Require standalone
   shared-package and Lib-outward full delivery before adoption.

No benchmark or functional fix claimed. Keep current A until each alternative
passes isolated tests. No product publication for this design record.

## Audio qualification extension

好，批准S62追加P10至P13，按照你的建议采用多agent并行预研，先隔离实测方案B，确认有收益且不影响正确性后再实施。公共Lib仅限本次整改解冻，允许同步整改受影响的外层消费者，严格落实八项质量规范，重新验证Win95和WinMe历史音频问题，老规矩大五件套。

P10 pins the unchanged FIFO behavior. P11, P12 and P13 respectively assess
accounting, native grants and MIDI against the P9 ledger. Reject any candidate
without measured benefit and equivalent behavior. Keep temporary probes only
in build/s62. Preserve original disks and test on disposable overlays.

## P10 — Exercise real PCM wrap and separate worker scenarios

Baseline 962dd732. Isolated tests only. Reuse one fill operation with exact accepted-prefix checks to reach slot 4095 and full capacity, including append while the backend is blocked. Keep both interrupted prefixes, real finite tail and failed cleanup. Seed the 64-bit boundary with an empty FIFO and matching backend counters. Six local test routines added in the existing file. C/H 636 to 673, CC 107 to 114, maximum 50 to 15. Repeated calls became loops. No production, performance, dependency or platform change. Focused stream smoke passed before the full run. Parallel experiments outside the release tree.

Lib outward, two cached passes and both publications verified. 20 gates, 193 unit and 19 integration passed. Stage seconds {'configure': 1.891, 'build': 2.295, 'rebuild': 2.175, 'publish': 1.504, 'tests': 27.363}. SHA-256 4b286029da8d88ee9cb76ae0cb4705dce352b08187edd916208f13126fe8d57c.

## P11 — Commit PCM progress and reclaim the submitted prefix together

Derive FIFO positions and occupancy from accepted and submitted totals. Preserve independent device submission accounting. A fake releasing three frames and reporting two must fail flush, since trusting padding alone duplicated data in isolation. No new lifecycle state or public ABI. Stream source and header -7 lines, lexical CC 175 to 173, maximum 16. Test +17 lines and +2 CC.

Isolated 100k stereo writes, 12 alternating trials per case. Median ms aligned 512 frames 216 to 213.5, wrap 509 frames 218 to 213, partial 351.5 to 342.5. Worker lock entries per backend submit 3.008 to 2.011 and partial 3.001 to 2.001. Scheduling noise limits elapsed-time inference. Verified sample order and prefix. SPC486 cold boot startup PCM and interrupt counts unchanged on Win95 and Me.

Lib outward, two cached passes and both publications verified. 20 gates, 193 unit and 19 integration passed. Stage seconds {'configure': 2.078, 'build': 6.807, 'rebuild': 2.373, 'publish': 1.469, 'tests': 30.08}. SHA-256 0580b8de254224b69792168329bd2634abb984daeec32f3c31856c2c0ec82e3f.

## P12 — Reuse the first writable PCM grant across the worker cancellation check

The sole worker uses the successful wait result once. Later chunks wait again. No persistent grant or new public API. Win32 and Linux private signatures change together, Linux stays a stub. Production LOC flat, CC -2, enqueue 15 to 13. Tests +18 lines, CC +3. Count five padding queries for 4+4+1 frames and six with initial backpressure, including partial failure coverage.

Isolated 48 kHz WASAPI mono, six alternating pairs. Per-run means in ns for wait, enqueue and progress under 100 us, 24k four-frame batches, old 818/879/857/902/842/937, new 745/775/727/728/772/814. Median 868 to 758.5. Playback stayed 1987 ms. At 128 frames median 1724 to 1764 ns with three wins each, 988 ms unchanged. Three million fake calls slowed 146 to 164.5 ms at four frames and 349 to 368 ms at nine. The real small-write saving and removal of one native padding query justify this change. No general throughput claim.

Lib outward, two cached passes and both publications verified. 20 gates, 193 unit and 19 integration passed. Stage seconds {'configure': 1.771, 'build': 6.066, 'rebuild': 2.062, 'publish': 1.235, 'tests': 29.173}. SHA-256 65410e5ddb154ee4ce0266676d0e3d39ff7a93d900f3b90ab3269de63f321812.

## P13 — Select the first free MIDI slot while collecting completed headers

Reuse the first available slot from the capacity pass. Complete the pass even after finding room, so a later unprepare failure still prevents submission. Keep four stable slots, optional volume and reset sequencing. No extra queue, worker or cache. Added a permanent later-failure case. Tested all 16 occupancy masks in isolation. WinMM doubles, i686 Release, four million SysEx calls per sample, six ABBA cycles per link order. Median ms synchronous 137 to 119.5 and four pending 162 to 133. Reverse link order 132.5 to 115.5 and 158 to 134.5. Native integration passed separately. These timings measure slot management only.

### P10–P13 guest evidence

Isolated SPC486 Release machine fixture, 48 MiB, overlay disks, real WASAPI and WinMM, temporary probes only. Compare P9, accounting, accounting plus grant and final. From first PCM acceptance through final DMA completion, single cold samples in ms were 1234/1219/1219/1219 on Win95 and 5531/5531/5532/5532 on Me. All four produced the S45 startup samples and completion counts. Win95 27520 frames, 20 completions, signed little-endian PCM SHA-256 72714d0b2f7440dd5770df2303fc663272477685975ea5a1a13b3363855cb132. Me 122464 frames, 89 completions, ce7928ab19cb51ac3c4ff43899dd723b79ffb102848388a9209620f3e5a540f9.

Final guest input probe also matched both references after four pauses, paused save/stop/load and running save/stop/load. Subtract discarded pending tails, check 55 ms quiet, resume. Separate pre-gain sample collection on successful device releases trimmed by actual discarded device frames. All four Win95 runs and Me cold and running save matched. Me pause differed from cold at samples 48160 and 49536, paused save at 49536, 116960 and 121088. All were first samples of 1376-frame DMA blocks. Two empty refill observations in that paused save run, zero in the other seven. Counts unchanged.

Repeated Me pause and paused save on P9 and final with simultaneous input and release traces. All four matched their own input exactly, with no empty refills. P9 paused save input itself differed from cold at sample 8256, another block start. Both final repeats matched the Me cold hash. This establishes pre-existing variability upstream. Cause of the two transient empty refills remains unassigned. No guarantee under arbitrary scheduling load, analog measurement, MIDI waveform comparison or S28 interactive shell replay. Guest probes cover SPC486, regular delivery covers both CPU profiles.

### Eight checks against 962dd732

- Performance evidence above and in P11–P12. No guest speedup inferred.
- Lexical source CC 433 to 429, peak 20 unchanged. MIDI reap 7 to 9 balanced by simpler submit. Test CC 287 to 302, peak 50 to 27.
- Same ten production and eight test files. PCM worker owns commit, provider owns device capacity, MIDI retains native slot ownership.
- C/H production 1486 to 1478, tests 1488 to 1575. Below the projected savings. Kept independent progress validation and separate cancellation point. No claim of halving.
- No dependency, public ABI, external consumer, XP mirror, snapshot or guest changes.
- Existing fixtures own failure and query-count cases. Standalone eight directories 125/125 including 121 unit and four integration.
- Parallel isolated research followed by ordered candidate checks and full deliveries. Separate guest traces exposed variability hidden by frame totals.
- Provider signatures aligned. Linux remains unsupported, stub checks only on the Windows toolchain. No extra platform path.

Lib outward, two cached passes and both publications verified. 20 gates, 193 unit and 19 integration passed. Stage seconds {'configure': 2.462, 'build': 16.851, 'rebuild': 4.375, 'publish': 2.07, 'tests': 36.949}. SHA-256 7f7dcc4b0666790dfb1f93c2e4411dbd95419bdebb77374360a1cd7d8738b379.

## P14 — WinMe DMA and empty refills

S62追加P14，采用多agent并行调查WinMe的DMA块首样本差异和缓冲见空问题，先隔离实测，确认是否存在性能或功能退化，找到确切原因，给我修复建议，暂不修改生产代码。

Parallel review separated DMA, endpoint and historical timing evidence. Only
disposable builds. Same SPC486 Release machine and native providers as P13,
48 MiB, Me 1 GiB overlay. Link either P9 or P13 Audio. Count completions,
subtract pending tails, compare each accepted sample with the pre-gain input
of successful native releases and the S45 cold hash. Record QPC at DMA
writes, count reads, completion, copy, endpoint progress and release. Count
zero padding only at a noninitial refill within one epoch. No loopback audio.

| Separate runs | P9 changed samples / empty refills | P13 changed samples / empty refills |
| --- | ---: | ---: |
| Four pauses after blocks 3, 6, 9 and 12 | 0 / 0 | 0 / 0 |
| Paused save after block 3, stop and load | 0 / 0 | 0 / 0 |
| One competing thread on same logical CPU, save | 0 / 0 | 0 / 0 |
| Three competing threads, four pauses | 54 / 43 | 54 / 21 |
| Same pressure with count trace | 52 / 43 | 52 / 33 |
| Same pressure with shadow copy before IRQ | 57 / 54 | 52 / 39 |
| Inject 26 ms between low water and completion every third block from 6 through 84 | 0 / 27 | 0 / 27 |

One pair per row, 122464 frames and 89 completion requests each. The
pressure probe limits its own process to one logical CPU. From block four
each contender spins to the next tick and sleeps 1 ms. Scheduling varies.
First-write to last-completion ms at normal load were 5828/5828 with pauses
and 10282/10219 including save and load. No measured P13 regression here.
A separate artificial polling increment of one produced 90 blocks before
the stop check and failed the count assertion. A forced 511 gave one empty
refill and unchanged samples. Neither override is a production fix.

### Mechanism

DspCompleteBlock advances the DMA registers before interrupt delivery.
AutoInitEoiHook copies only on EOI. Me recycles two 1376-byte halves at
FD8000 and FD8560. During the first stress pair every one of the 108
changes was a guest store between completion and copy. 71 were single byte
stores, 37 the high byte of a straddling word. All were at byte zero and
matched the next use of that half, including terminal silence. All matched
the subsequent device submission. In the count-trace pair all 104 changes
followed completion splitting the low and high count reads, with another
complete count read before EOI. Splitting is a frequent trigger, not
required. The shadow pair also had three changes with both reads after IRQ.

Example from the P13 yield trace, block index 6. A 31885 us yield preceded
port 3 low 08. The controller advanced 23 us after that read. The guest read
high 0A then BF/0A. FD8000 held 89 hex before IRQ. 120 us later a guest
byte store at IP 10E9 wrote 85 hex, the sample for block 8. The DSP fetched
85 at 191 us. Another pattern at IP 10E5 writes a word at FD855F. Capturing
whole blocks before IRQ read 1973 stale samples on P9 and 816 on P13,
including unfinished tails. Discard that approach.

### P13 isolation

Skip only the three potential Sleep(0) calls in the large-block branch of
SbGetDMAPosition. Same probe binary, no change to DMA arithmetic, IRQ
policy, EOI or Lib. Order reversed for the two pressure cases.

| Case | Original changes / empty / ms | Skip yields changes / empty / ms |
| --- | ---: | ---: |
| Normal cold | 0 / 0 / 5532 | 0 / 0 / 5546 |
| Pressure, four pauses | 67 / 50 / 9266 | 0 / 11 / 6297 |
| Pressure, paused save | 50 / 31 / 13750 | 0 / 9 / 10625 |

At normal load 1167 yields took 949 us total. Under pressure the pause run
spent 7775136 us in 479 yields, including 193 above 10 ms. Removing those
waits removes the observed block corruption in both trials. It does not
guarantee the host will run the executor promptly.

In the four pressure traces above all 101 empty refills occurred at exact
block boundaries with zero frames left at the completion decision. Median
IRQ-to-refill delay was only 101–212 us across the four trials. The native
endpoint had already drained before the executor signalled completion.
The nominal 441-frame allowance is 20 ms and can shrink on short tails.
A late executor can exhaust it without a byte change. Extra observations
in the shadow trials included mid-block empties. Do not attribute every
empty refill to the same cause or infer audible duration from a zero alone.

Recommend isolating removal of the large-block polling yields and then
retiring unused DspVirtualIncx if no other consumer. Preserve small DMA,
timing policy, count semantics and EOI. Check DOS polling loops, CPU cost,
dual profiles, Windows boots, short tails, shutdown and host pressure before
adoption. Separate residual scheduling study if required. No per-guest,
per-byte or Lib workaround. Source, tests, public ABI, layout, complexity,
platform contracts and publication unchanged. P13 original incidents lack
instruction traces. This establishes the reproduced mechanism, not a
retrospective timestamp for every historical observation.

## P15 — Retire HLT once on live interrupt return

Owner approved P15 and P16 after P14. The isolated DOS IRQ5 auto-init program stopped after one completion on HLT, NOP plus HLT and one count read plus HLT. In the NOP run IP advanced from 017C to 017D at halt and 017E at interrupt instead of 017D. With the instruction start synchronized the same three controls reached 54 completions, with the central 48 intervals in 2990 ms each. No busy loop added.

Ledger, XP c_main.c 3979–3982 and 4312. The common IP update tests p against p_start. Mark the advance before the existing resume label. Restored halts enter with both pointers null. One line in the existing HLT hunk, no new decisions, state, files or dependencies. The checkpoint fixture retains STI shadow and withdrawn interrupt cases and now injects a real IRQ at live HLT and verifies INC after IRET. Old code failed AX/IP. Fixed checkpoint passed on the main CPU and separately linked SPC386 core. Test +6 lines and one decision. No Lib or platform ABI change. Selected audit U0 660 unchanged, +2572/-2498 to +2573/-2498 before ledger exclusions. Effective 654 sites, 4103 to 4104 lines. Used the existing interrupt fixture and cached inner products.

App outward, two cached passes and both publications verified. 20 gates, 72 unit and 15 integration passed. Stage seconds {'configure': 1.514, 'build': 19.368, 'rebuild': 1.812, 'publish': 1.317, 'tests': 25.689}. SHA-256 3fb4b8936a92295c46e936303c944627ae8b9a69c5de447e82e500e24770850b.

## P16 — Remove large Sound Blaster DMA polling yields and unused increment copy

Ledger, XP nt_sbdsp.c 108, 2213–2231 and 2446–2448. Remove three Sleep(0) calls during large block queries and the now unread DspVirtualIncx copy. Keep small block policy, virtual increment, reporting and completion scheduling. No new waiting path, state, public ABI, snapshot or platform change. Git +3/-12 and two fewer decisions. Selected U0 660 to 663, +2573/-2498 to +2574/-2509. Effective 654 sites and 4104 lines to 657 and 4116. The extra XP differences remove host scheduling from repeated port reads.

Existing device contract fixture +16 lines, two decisions, no new target. Check 64 low/high port pairs, 512 step and 1367 plateau. First full run failed because the new case omitted the time constant after closing output. Restored fixture setup, reran sb-dma including separately linked SPC386 and repeated full delivery. Reused cached inner targets.

Isolated DOS D1 IRQ5 polling over 48 intervals used 2812–2828 ms executor CPU before and 2969 ms after in about 2990 ms. With same-core contention elapsed fell from 3853–3904 to 3021–3065 ms. Final DOS check reached 54 completions in both cases. Over the central 2990 ms, HLT used 0 ms measurable executor time, polling used 2922 ms with 27.78 million queries. Busy polling can occupy one core. No general throughput claim.

Instrumented SPC486 real guest overlays compared retained PCM to device input. Win95 20 completions, 27520 frames, SHA-256 72714d0b2f7440dd5770df2303fc663272477685975ea5a1a13b3363855cb132. WinMe normal, four pauses and save/stop/load/resume each 89 completions, 122464 frames, ce7928ab19cb51ac3c4ff43899dd723b79ffb102848388a9209620f3e5a540f9. Matching samples do not guarantee uninterrupted host output under arbitrary load. P14 stress refill risk remains. No change to Lib Audio.

App outward, two cached passes and both publications verified. 20 gates, 72 unit and 15 integration passed. Stage seconds {'configure': 1.453, 'build': 1.864, 'rebuild': 1.777, 'publish': 1.158, 'tests': 24.462}. SHA-256 f493969a407c6320c195fb556c5e41340260efbc972d8c8c95fd689a9ba72086.
