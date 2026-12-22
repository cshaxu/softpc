# M9 T106 S58 Lib Base and presentation

Accepted and closed through P21 (33768d48). T106 remains open. Shared components frozen.

## M9 T106 S58 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S57 through bb993c0f, admitted S58 and then approved P2–P10 with affected callers and P11 for Adaptive presentation, then added P12 for App-selected capture retention. Owner approved P13–P17 for wait results, event ownership, directory output, keyboard delivery and clock composition including contract changes. Owner added P18 for Scale and Adaptive creation options. P19–P21 approved for Types encapsulation, Base binding and production/test enforcement. |
| Objective | Audit and simplify Base contracts, paired providers, tests and build checks. Unify Adaptive display and input geometry. Allow per-window focus loss behavior. Anchor Adaptive images during sizing and settle each axis independently. |
| Non-goals | No Linux target, new Linux implementation, external repository edits or unrelated changes. |
| Reference Baseline | bb993c0f. P11 starts at 44376248. P12 starts at 0e2e8148. P13 starts at a9e60bc7. Prior S46 research remains pending. P18 starts at c757a245. P19 starts at 5fd0122b. |
| Candidate Proposal | Lib Base review below |
| Files And ABI Surface | Lib Base, KVM Window, Win32 Types, tests, source selection and gates. P12 appends a zero-default choice to Window, Emulator UI and IBM PC product creation options. P13–P17 revise event preconditions, directory failure output and the internal decoder result. Window, UI and IBM PC options replace runtime policy commands. P19–P21 change Types include spellings and build exports, not SDK aliases or binary interfaces. |
| Applicable Rules | Execution, documentation, architecture, source layout and coding rules. |
| Verification | Compare declarations, definitions, actual callers, selected sources and test bindings. Isolate performance trials and run Windows full delivery from Lib. |
| Expected Markers | Account for each owner and both platform leaves. Separate evidence from candidates. |
| Asset Needs | Own build/s58 and delivery runs. Two hours, six GiB, five minutes without progress. No guest edits. P18 owns build/s58p18. |
| Reporting Requirements | File inventory, dependency direction, complexity, coverage limits and recommendations. |
| Stop Conditions | Reject unproven gains and any loss of coverage. |
| Exit Criteria | Complete P2–P21, seven-area review, full qualification and push. Await acceptance. |
| Original Owner Request | 好，验收通过，收口S57，保持T106开放。接下来，准入T106 S58，接下来按照同样的标准审计Lib Base。先把内部的文件结构、接口、职责和依赖关系给我梳理一下，包括Linux和Win32的对称性，先只读审计。 好，批准S58追加P2至P10，按照你的建议依次实施。公共Lib仅限本次整改解冻，允许同步整改受影响的外层消费者。采用多agent并行预研，先核实三仓实际消费者，性能优化先隔离实测。保持架构统一、代码极简、圈复杂度最低，特别注意清理防御性编程带来的冗余检查。Linux和Win32保持结构和职责对称，Linux暂不新增实现或编译。自行设定目标持续执行到全部完成，老规矩大五件套。 好，在S58内，追加P，按照方案B正式实施，老规矩大五件套。 好。接下来准入一个新的P提交，要求：增加kvm-window的功能，在app接入初始化kvm-window的时候，设定鼠标自动释放模式。当前，鼠标在窗口失去焦点的时候会自动释放；我们允许配置是否自动释放. AUTO_RELEASE_ON_UNFOCUS = true / false，类似这样 好，批准S58在最新提交上追加P，按照你的建议依次实施这五组整改。采用多agent并行预研，先核实三仓实际消费者，允许调整公共接口契约并同步整改受影响的外层消费者。保持架构统一、代码极简、圈复杂度最低，不降低有效测试覆盖，Linux和Win32保持结构和职责对称，Linux暂不新增实现或编译。老规矩大五件套。 按照这个思路来给我做清楚 1. 初始化指定不可再变的scale/adaptive mode 2. 保持之前scale mode的所有拖拽中和拖拽后、窗口还原和最大化行为 3. 按照我明确的新的统一行为处理 adaptive mode：拖拽中保持画面位置固定，仅处理窗口尺寸和相应的黑边/截短；拖拽后左上角固定（长度刚好或者变小则左对齐，长度扩大则居中；高度同理）。七条质量标准。 |
| Additional Owner Request | 好，批准S58追加P提交，先从Types开始治理平台封装，再统一Base的A/B构建时多态，补齐所有生产和测试门禁。采用多agent并行预研，先核实三仓消费者，允许同步整改受影响的外层组件。保留底层重命名要求，禁止无意义的转发头，Linux和Win32保持结构和职责对称，Linux暂不新增实现或编译。保持架构统一、代码极简、圈复杂度最低，老规矩大五件套。 |
| Similar-Issue Sweep | Compare peer implementations, public and private checks, consumer ownership and test specificity across six capabilities. |

## Lib Base review

## Scope and completion

At bb993c0f inventory each C/header in [Base](../../src/lib/base/) and
[its tests](../../test/lib/base/) by capability. Compare [source selection](../../src/lib/CMakeLists.txt),
[test registration](../../test/lib/CMakeLists.txt), the Base README and actual
call sites. Each row records what to retain or examine. Completion requires
all 27 production and 12 test files assigned, both host mappings explained
and follow-up candidates separated from measured results. P1 changed only task documents
and made no performance claim.

## Source and test ledger

Names below are relative to each Base tree. Paired means both linux and win32.

| Owner | Common files | Native files | Test files | Disposition |
| --- | --- | --- | --- | --- |
| Clock | clock.c, clock.h, clock_interface.h | paired clock.c | clock_smoke.c and paired clock_failure_smoke.c | Keep host monotonic time. Review redundant pointer checks in private providers. |
| Input | input.c, input.h, input_interface.h, input_adapter_interface.h | paired input.c and linux/input.h | paired keyboard_decode_smoke.c and win32/keyboard_layout_smoke.c | Keep neutral records separate from adapters. Review decoding branches and private output checks. |
| Process | process.c, process.h, process_interface.h | paired process.c | process_directory_smoke.c | Preserve untouched output on failure and native root rules. Examine staging and UNC parsing together. |
| Digest | sha256_interface.h | paired sha256.c | sha256_smoke.c | Keep a single public stream contract implemented directly by each host. |
| Sync | sync.c, sync.h, sync_interface.h | paired sync.c | paired sync_smoke.c and linux/sync_fakes.h | Keep shared cancellation priority and lifetime control. Review wait conversion and platform-only forwarding. |
| Text | text.c, text_interface.h | none | base_text_smoke.c | Keep shared UTF-8 validation. Review compound decisions without losing malformed-input coverage. |

## Dependencies and evidence

Base links only Types as a project dependency. Win32 selects user32 and
bcrypt, Linux selects Threads. Linux process uses Base text. Linux sync
uses Types clock vocabulary for deadlines. No outer production include
was found. Callers include SoftPC audio, platform, snapshot and configuration,
Lib Console, Console Broker, KVM, PCM and Storage, and Emulator machine and
session. NXVM machine waiting and runner use scheduling calls even where
SoftPC production has no external caller. No foreign build input is required.

Win32 maps virtual keys through the active layout. Linux terminal keys have
their own private enumeration and may lack a physical identity. The Linux
scalar mapping returns false to let callers deliver text. The Win32 clock
uses performance counters and Linux uses monotonic nanoseconds. The mutex
and digest APIs bind directly to platform definitions. Both wait paths
prioritize cancellation and use the common result contract. Windows-hosted
Linux fixtures do not establish native pthread or Linux digest execution.

## Static quality baseline

Common/Linux/Win32 production C and headers contain 597/398/348 lines.
Tests contain 193/357/395 lines. Lexical production CC estimates are
100/90/102 across 21/27/25 function bodies, counting one per body plus
if, case, for, while, conditional expressions and logical short circuits.
The largest estimates are Win32 directory parsing 23, keyboard decoding 20,
UTF-8 validation and Linux event waiting 17 each, and common wait-any 16.
These are review priorities, not performance or correctness findings.

The standalone peer check explicitly lists clock and sync for Base.
Consider deriving all five peer source pairs from one build list and testing
missing peers. The README and input adapter restrict intended producers.
Review enforcement against actual Console Broker, KVM Base and KVM Window
consumers before prescribing new gates. No implementation is admitted.

## Extension after P1

From 6e0fd250 apply P2 clock, P3 text, P4 digest, P5 input, P6 sync ownership, P7 waiting, P8 process, P9 tests and P10 build and gates. Compare three consumer trees. Retain a path if isolation does not establish a better alternative. Use the source/test ledger above, scoped Windows checks and one full cumulative delivery from Lib. No new Linux implementation or native Linux build.

## P2 Clock preconditions

SoftPC 6e0fd250, NXVM cf213559e and NTVDM64 348b30da79 route production requests through the public clock. Private providers require valid outputs. Successful Windows frequency is positive and Linux reports a fixed billion. Keep native failure cases and move null and zero-query assertions to the actual public entry on both Windows-hosted fixtures. The real clock smoke also checks null millisecond output. No guest timing changes claimed.

## P3 UTF-8 lead ranges

The ASCII and low invalid ranges already bound each successive lead category. Use ordered upper limits and keep continuation, shortest-form and scalar checks. Console, Window, Linux Storage and Process consume the contract, with matching uses in NXVM and NTVDM64 Window. Windows x86 GCC O3 isolated comparison agreed for all 2^24 three-byte prefixes with a generated fourth byte. Alternating four pairs of 40,000 checks on a 4 KiB mixed ASCII, two-byte and three-byte buffer in ms: before 419.07/409.78/407.55/432.31, after 307.86/306.60/294.81/309.10. Local throughput only. Added malformed boundary and continuation probes.

## P4 Digest ownership

SoftPC and NXVM Storage finish every opened stream, abandoning partial work with a null digest on read failure. No matching NTVDM64 production call found in its source tree. Keep the direct host implementations and existing disposal semantics. Exercise independence by opening the empty stream during the split abc update and finishing it after a million-byte stream. Reuse all known answers and the discard test without another test executable. Verified Windows CNG only.

## P5 Keyboard decoding

Separate Unicode prefix handling from transitions. Keep public pointer checks and the layout range restriction. Only Base supplies both non-null native mapping outputs across the reviewed trees. Win32 GCC O3 compared every UTF-16 unit, four record kinds and sixteen state combinations. 4,194,304 matching results, output records and decoder states. Peak lexical CC falls from 20 to 13. Add unmapped release, prefix preservation and U+10FFFF coverage. Keep Linux terminal semantics. The KVM Console fixture needs only neutral input declarations.

## P6 Synchronization ownership

Move sleep and yield directly to their native definitions as for mutexes. NXVM waiting and runner need these operations. SoftPC and NTVDM64 use events in frame exchange and mailbox paths. Only successfully created tasks reach disposal and their cancellation events are live. Use the same native signal, join and event disposal operations without rechecking non-null owned resources. Preserve public null contracts and retain the task if cancellation or join fails. Win32 sync fault and lifecycle fixture passed.

## P7 Wait ownership and cancellation

Kept one wait path. Windows x86 QPC zero-timeout probe, warm-up then twelve rotating rounds. Collapsing the two arrays changed cancellation-only and one-event medians from 780.5/787.2 ns to 788.9/809.7 ns. Specializing a single handle lowered those medians to 705.8/746.1 ns but added a dispatch branch, complicated join fault injection and did not establish an application benefit. No alternate wait path. Both fixtures now prove cancellation wins without consuming a simultaneous auto-reset event and the subsequent signal is consumed exactly once. Preserve live task and retry checks on failed joins.

## P8 Executable directory

SoftPC Product and NXVM startup, MyNES and MyRaidenII consume the public API. No external NTVDM64 production consumer found. Keep staging so failed calls never modify output. Convert once into the existing staging buffer on success, use the returned byte length to locate the directory and query required size only to classify failure. Preserve full path capacity and extended UNC roots. Win32 x86 GCC O3, one warm pair then nine alternating pairs of 100,000 public calls at 1024 bytes, median 478.4 to 363.0 ns, ranges 461.9–504.4 and 352.1–401.8 ns. This is a startup microbenchmark. Directory parser peak CC 23 to 11. Single root, extended drive subdirectory and missing separator regressions added.

## P9 Shared character oracles

Run the existing Win32 character and repeat sequence as a single Base fixture from both decoder tests after their own native transitions. Retain Linux ASCII and pair semantics in the shared cases. Keep Windows physical scan, layout and unmapped combined records in their native fixtures. Restrict fixture ownership to the two decoder tests and keep the original executable inventory. Keep platform-specific mutex, clock, process and digest tests where native failure behavior or real execution differs. The additional AB/BA 72-round P7 comparison measured 802.4 to 735.1 ns cancellation and 814.6 to 731.1 ns one-event polling, with no consistent multi-event win. This does not justify a second production wait path.

## P10 Build and boundary enforcement

Use the same five-provider list for source selection and standalone verification. Check both host inventories, neutral Base files and input adapter consumers. Negative cases remove each provider in turn and exercise unauthorized includes. All 20 focused checks passed.

Seven-area review against 6e0fd250:

- Performance evidence is local to text and process calls. Do not specialize waits or infer guest speedups.
- Lexical cyclomatic totals for Base C and headers count one per function plus if, case, while, for, conditional expressions and short-circuit operators outside comments and literals. Production 292 to 275, peak 23 to 17. Tests 199 to 204, peak 25 unchanged.
- Keep 27 production files. One shared character fixture brings Base tests to 13 files.
- Production 1,343 to 1,345 lines, 73 to 74 functions. Remove redundant forwarding and validation while separating path parsing and character transitions.
- Only the public clock validates caller outputs. Base stays below input consumers. Each host provides clock, input, process, digest and sync. No native Linux build or new Linux functionality.
- Tests 945 to 973 lines, 55 to 56 functions. Reuse character cases, exercise native failures independently and retain Windows-hosted Linux fixtures.
- Parallel consumer reviews, isolated measurements and targeted checks preceded a single cumulative full qualification from Lib.

Windows run-22258-31650, two stamped builds, both published copies verified with unchanged INIs. SHA-256 8256cd7ef3f275769e4cab517b3a3f0a43ac4a9a49b244ff0463ca16023d00f8. Passed {'checks': 20, 'unit': 193, 'integration': 19}. Stage seconds {'configure': 1.756, 'build': 11.387, 'rebuild': 2.338, 'publish': 1.778, 'tests': 29.605}.

## P11 Adaptive presentation

Owner extended S58 at 44376248. Review NXVM 35df4c8df as a read-only reference.
Cover all four consumers of display coordinates in the Windows backend
(body, cursor, dirty bounds and raw motion), both policies, margin clearing,
surface changes and policy transitions. Compare the same GDI workloads in
isolation. Extend the existing capture fixture and run full delivery from Lib.
No public ABI, Linux implementation, App policy or external project changes.

### P11 results and seven checks

1. Performance. Windows x86 GCC -O3 LTO, actual paint function and its
   display and cursor routines extracted from each revision, 800x600 source,
   clipped 32-bit memory DC, 250 paints per sample with GdiFlush, QPC.
   Six samples per build in ABBA order repeated three times. Values below
   are microseconds per paint, median [min, max]. These isolate GDI work.
   Fixed scaling and equal-size results overlap. SoftPC defaults to Fixed.
   No RunOS, physical desktop drag or end-to-end guest speed claim.

| Policy and client | 44376248 | P11 |
| --- | --- | --- |
| Fixed 1000x700 | 696.94 [660.45, 778.84] | 678.00 [639.63, 752.90] |
| Adaptive 625x442 | 1019.02 [971.85, 1105.72] | 67.40 [56.40, 72.15] |
| Adaptive 1000x700 | 695.84 [673.11, 722.13] | 118.04 [108.68, 152.83] |
| Adaptive 625x700 | 1143.05 [1045.37, 1268.33] | 94.38 [84.12, 117.93] |
| Adaptive 1000x442 | 1310.67 [1214.88, 1481.28] | 76.97 [72.81, 80.92] |
| Adaptive 800x600 | 88.33 [78.87, 140.58] | 90.93 [79.23, 107.36] |

2. Complexity. Lexical functions plus if, loops, case, logical and ternary
   decisions in the two Windows implementation files total 317 to 325,
   peak 30 unchanged. Peer variant totals 328. Mouse remains 5, display
   5 to 6, paint 10 to 15 for nonoverlapping strips and errors, frame
   consumption 28 to 30 for size change. Fixture 384 to 400, peak 44 to
   46 including assertion decisions.
3. Ownership. One existing private presentation routine provides bounds
   to the component. The paint DC clips. Raw input still checks capture
   when presentation is unavailable. No new file or production function.
4. Simplicity. Production +28/-11, tests +58/-1 excluding manifests.
   Same frame, backing surface and blit. No extra state or mode dispatch.
5. Dependencies. Native GDI names in Types. No new public ABI, outer
   dependency, mirror change or runtime project requirement.
6. Correspondence. Existing capture test covers policy invalidation,
   resize then one-pixel damage, cursor, both axes and mixed margins,
   failed fill and real WM_INPUT dispatch under both policies. Initial
   fixture needed DPI lookup support and a one-row shrink within its
   64-pixel allocation. Focused rerun passed. Independent 24-bit pixel
   and outside-clip sentinel comparison gave 276248, 699988, 437492,
   441993 and 0 differences on the old adaptive path in table order,
   zero throughout on P11.
7. Efficiency. Reused the existing test process and eight-slot suite.
   First run 27688-14921 stopped after placement on a locked old backup.
   Owner approved closing PID 3528. Publish recovery cleared the committed
   transaction. Full retry run-27900-25440 from Lib through App, stamped
   builds, dual publication, unchanged INIs, passed {'checks': 20, 'unit': 193, 'integration': 19}.
   Seconds {'configure': 1.446, 'build': 2.335, 'rebuild': 2.229, 'publish': 1.574, 'tests': 28.108}. SHA-256 edce51318e1f698bb1879498b21e0df26d3693e115368fe31ea57d893eaa7c1d.

## P12 Mouse capture on focus loss

At 0e2e8148 cover creation from KVM Window, Emulator UI and IBM PC
product options. Preserve the old zero default. Check both focus notifications,
held buttons, input reset, native capture loss and existing explicit release,
freeze and shutdown paths. No new runtime control or configuration grammar.
Qualify from Lib, including the affected outer consumers.

### P12 results and seven checks

1. No frame or raw packet path changed. One choice applies at focus loss.
   No throughput improvement claimed.
2. Lexical complexity of Win32 component.c 231 to 233, peak 30.
   The four affected test files total 629 to 636, peak 46 to 50
   including compound assertions in the existing raw input scenario.
3. KVM Window owns native capture. The existing immutable creation
   options carry keep_mouse_capture_on_unfocus through IBM PC and UI.
   Rebuild consumers for the appended fields. Zero initialization keeps
   automatic release. SoftPC requires no new INI or snapshot field.
4. Production +20/-4, tests +23/-2. Reuse button cleanup in both modes.
   No second capture owner, background input registration or recapture.
5. Existing inward edges only. No change to guest, mirror or Linux backend.
6. The new capture check failed with the old unconditional release, then
   passed on both loss notifications with the opt-in, button and motion
   reset, and mandatory release when another window owns capture. Existing
   fixtures cover default release, native failure, creation, recreation
   and Product forwarding. Host ownership transitions were simulated in
   the Win32 fixture. Retention cannot guarantee continued OS ownership.
7. Reused registered tests. Full run-29742-25461 from Lib through App
   verified stamped builds, both publications and unchanged INIs.
   Passed {'checks': 20, 'unit': 193, 'integration': 19}. Seconds {'configure': 1.657, 'build': 11.658, 'rebuild': 1.965, 'publish': 1.37, 'tests': 26.352}.
   SHA-256 f350140087295b8df1f150d057d5e4578107887a354a48997728c5e83b68736f.

## P13 Single wait outcome

At a9e60bc7, NXVM 256c2bc68 and NTVDM64 c30a727a34, only Base needs the native wait primitive. Return signaled, timeout or fault directly. The common layer owns cancellation priority and restores the caller index. Auto-reset consumes a mutable event. Preserve the last timeout scan and unlock errors. Exercise seven Linux fixture outcomes via the public wait. P14–P17 cover event ownership, directory output, keyboard delivery and clock composition with cumulative full verification.

## P14 Event ownership

Machine partial teardown already guards absent events. PCM, speaker, session, mailbox, console and NXVM runners publish only live events. No production null signal/reset consumer in the three trees. Bind both functions directly on each platform. Retire four null signal/reset assertions with that precondition. Retain nullable destruction, invalid waits, native failures and failed cancellation recovery. Check no event index is returned on timeout or fault.

## P15 Directory ownership

SoftPC Product, NXVM MyNES, MyRaidenII and x86 startup all stop on failure. NTVDM64 has no production caller. Output is now unspecified on error. Preserve full path capacity, native errors and root semantics. Test capacity canaries on both providers. Remove the common staging allocation, length scan, copy and two files. Isolated Win32 GCC x86 O3 matched status and successful output for capacities 2–1024. After warmup, nine alternating pairs of 100,000 queries in ns per call: 241.2/152.6, 311.8/296.0, 469.4/379.9, 316.6/131.2, 214.9/176.8, 241.3/148.7, 227.1/135.7, 235.0/141.2, 232.6/138.6. Medians 241.2 and 148.7. No end-to-end claim.

## P16 Decoder delivery

All three trees route keyboard records through KVM. SoftPC and NXVM Console Broker also inferred delivery by inspecting two payload fields. Make Base the sole owner of CONSUMED versus EMITTED. KVM skips the sink for incomplete characters. Preserve UNMAPPED for Window fallback and the separate neutral input entry. Test ignored releases, empty records, buffered prefixes and actual delivery.

## P17 Clock composition and cumulative review

Both public clock operations now validate their own outputs and call the same provider. Snapshot and platform consumers use raw units, audio uses milliseconds. NXVM uses both forms. No external NTVDM64 production clock call found. The prior optimized x86 build already bypassed redundant validation. No speedup claimed. Test both native failures, unchanged millisecond output on failure and exact query counts.

Seven-area review against a9e60bc7 using the P10 counting method:

- Performance: P15 improved the isolated query. No guest, Linux or other speed claim.
- Complexity: Base production total 275 to 269, peak 17 unchanged. The directory preconditions now reside in both providers. Base tests 204 to 200, peak 25 to 24.
- Boundaries: 27 to 25 production C/header files, 74 to 71 functions. Both hosts retain clock, input, process, digest and sync. No Linux target or new Linux feature.
- Size: Base production 1,345 to 1,302 lines, Base tests 973 to 970. Removed staging and two event forwarders.
- Dependencies: keep Base below Console Broker, KVM Base and Window. Import all affected input consumers together. External trees read only.
- Tests: retain 13 Base test files and adapt assertions to the revised contracts. Targeted sync, directory, keyboard, KVM delivery and clock checks passed. Linux checks use Windows fixtures.
- Execution: parallel three-tree review, targeted build per group and cumulative Windows full delivery from Lib. Run 31754-27343, two timestamp checks and dual publication with unchanged INIs. SHA-256 68c38a95711c4774077f735472ed689a27faf532dad1bba557b9e26206416482. Passed {'checks': 20, 'unit': 193, 'integration': 19}. Stage seconds {'configure': 2.283, 'build': 37.29, 'rebuild': 2.856, 'publish': 2.225, 'tests': 37.924}.

## P18 Immutable sizing policy

At c757a245 audit Window, Emulator UI, Session and IBM PC creation and
control paths. Cover Scale default and existing snap/zoom behavior,
Adaptive edges, corners, translation, settle, frame changes, viewport,
cursor, input and damage. No INI, guest switch, external changes or new
Linux implementation. Use existing Windows fixtures and full delivery.

### P18 verification and review

1. Performance. Windows memory DC probe with the two paint bodies, same
   policy storage and simulated screen origins. Six alternating batches
   per build, 100 paints each, median microseconds per paint. Scale
   800x600 into 1000x700 went from 717 to 707 with identical checksum.
   Native exact size went from 84 to 83. Centering with four margins
   took 121 versus 116 for two margins. Mixed 1000x442 took 83 versus
   77. No claim about interactive latency. Eight Adaptive images checked
   every pixel including black and untouched exterior. Six distinguished
   the old behavior. All eight passed.
2. Lexical cyclomatic estimate across changed production C and headers
   (function plus branches, cases, ternaries and logical operators)
   787 to 784, peak 30 unchanged. Display rectangle 6 to 10 and paint
   15 to 18 pay for the anchor and two additional edges. Tests 796 to 795.
3. Boundaries. No new files. Window owns immutable policy and native
   presentation owns one screen anchor. Scale geometry bodies unchanged.
4. Simplicity. Production 15 files +83/-104, 119 to 117 functions.
   Removed the control kind, setters, result fields and reset override.
5. Dependencies. IBM PC product passes App choice through Emulator UI
   to Window creation. No reverse call. External consumers using runtime
   commands must migrate to creation options before importing.
6. Coverage. Seven test files +114/-61. Independent native windows,
   capture contract for four sides and corners, move, release, cursor,
   damage and relative motion, viewport, UI, Session and product tests.
   Fixed missing owner in the white-box fixture after its context reset.
7. Execution. Five focused checks then one cached Windows full run
   7796-26864 from Lib. Configure 2.122 s, build 1.844 s, rebuild 1.847 s,
   publish 1.531 s, tests 27.660 s. Both timestamp checks and both releases
   passed with INIs preserved. SHA-256
   e594992dad0d3f5cfa9769d8ca29c3de153f9569dc06d60e288b1ee1307089c3.
   Passed 20 checks, 193 unit and 19 integration tests. Linux unbuilt.

## P19 Build-selected Types declarations

At 5fd0122b the SoftPC tree had 48 production and 81 test direct references across the Types platform boundary. NXVM 2c38f6b82 had 63 and 85. NTVDM64 f7fb922643 used an older aggregate layout. Keep SDK and POSIX aliases unchanged. CMake copies only the selected declaration groups to the Types target include root. No forwarding header or runtime dispatch. Private platform paths no longer form the consumer API. Keep the six shared groups paired and the six Windows-only SDK groups without empty Linux counterparts. P20 covers Base bindings and P21 enforces ownership and qualifies the cumulative candidate.

## P20 Base A/B binding

Three-tree review found no external production callers of private platform primitives. All five paired providers use 12 direct public operations and nine private primitives per host. Shared code retains argument validation, event cancellation priority, nullable cleanup, result translation and input normalization. No pure platform forwarding function remained. Match signatures to the declarations, reject trivial direct forwarding and test both failures. Exercise both event modes and nullable destruction through the public boundary on Windows and the hosted Linux fixture. Linux production changes here only align parameter spelling.

## P21 Platform ownership and cumulative qualification

Production and tests use the selected os_<group>_interface.h declarations through the Types target. Reject foreign direct includes into Types and Base platform directories, including same-host, relative and mixed-case paths, interface headers and fixtures. Retain owner white-box tests. Shared CMake checks canonical paths and the repository scanner resolves search paths for product and integration sources. Reject source headers shadowing the selected Types groups.

Seven-area review from 5fd0122b:

- Performance: no new runtime path. The initial full build had a broad include-root change. No steady-state speedup claimed.
- Complexity: P10 lexical method, Base production 269 (peak 17), tests 200 (peak 24), unchanged. The signature check covers the project's conventional C signatures and direct simple wrappers, not arbitrary C semantics.
- Ownership: 25 Base production and 13 test C/H files. Both platforms provide the same five implementation groups. Keep aliases and private implementation ownership within Types. No original SDK spelling exposed through a new alias.
- Size: Base production 1,302 lines unchanged, tests 970 to 972. All production C/H +64/-64, test C/H +86/-89. Build and verification scripts +119/-45 including negative controls.
- Dependencies: 48 production and 81 test cross-owner direct Types platform includes to zero. No external Base platform references. Consumers outside this tree must adopt the Types target and updated paths together.
- Coverage: 12 selected Windows headers matched their sources byte for byte. The 16 focused checks passed. Fresh standalone test/lib configured and built clock, directory and synchronization tests, 3/3. Windows-hosted Linux fixtures only, no new Linux behavior or Linux build.
- Efficiency: parallel consumer and gate review. Initial native_ naming failed the operation-name check. Switched to os_ and repeated qualification without relaxing that check. Full Windows delivery from Lib run 10298-2607, consecutive timestamp verification, matching publications and unchanged INIs. SHA-256 a5628a08cb528beb52af0943d1abf36582a552678ae4ce95589ba5c711274814. Passed {'checks': 20, 'unit': 193, 'integration': 19}. Stage seconds {'configure': 2.441, 'build': 51.74, 'rebuild': 2.718, 'publish': 1.518, 'tests': 29.777}.
