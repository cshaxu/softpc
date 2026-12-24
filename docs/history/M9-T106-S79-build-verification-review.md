# Build and verification audit

Review the [approved sequence](../history/M9-T106-S75-pc-policy.md#remaining-plan) at 0c50225a. P1 records the read-only audit.

## Scope and evidence

Owner accepted S78 through 0c50225a. Three parallel reviews covered registration and verifiers, linking and build inputs, and delivery. Reconciled them against the retained gcc-x86-release Ninja graph, PE symbols, CTestTestfile metadata and LastTest.log. No new configuration, compilation, qualification, publication or fault experiment. Timings below are observations from [S78](../history/M9-T106-S78-test-review.md#p13-review) except where identified. Graph counts describe invalidation after an output actually changes. They are not timings or proof that each archive member is used.

The tracked script inventory has 114 paths and 10085 lines excluding trailing blank lines. Two root files (CMakeLists and presets), 39 under src, 30 under test, 42 under tools and one workflow. Count CMake lists, presets, cmake, mjs, command/shell scripts and workflow YAML. Also follow layers.txt, suite.c.in, forbidden fixtures, manifests and C-VID inputs as data dependencies. Inventory is broader than the hot path. Media creation and the separate mirror audit are not routine qualification stages.

## Correctness first

1. tools/qualify.mjs inputs, previousRun and transfer protect the working inputs and built candidate across phases. tools/handoff.mjs staged compares the full index to the explicit list but checks unstaged changes only on listed paths. If A and B both affect the tested build and only A is staged and listed, B can stay in the workspace through every digest check while the commit omits B. Static counterexample only. No evidence of a past incorrect release. Before review and commit, require no unrepresented modified, deleted or untracked build inputs using the same input roots. Compare through Git with its line-ending and filter semantics. Allow unrelated documentation, never stage other work implicitly. Exercise a disposable repository with A only, omitted B, deleted B, untracked input, partially staged A, unrelated docs and a changed index after review.
2. tools/coverage.mjs selection trusts --from. tools/checks/layers.cmake checks excluded source and test directories and prepared source products. Neither rejects a changed repository-wide entry or root CMake file solely because it requires global qualification. A test registration or script change can leave every inner archive fresh. Enforce the existing global rule at admission to a layered run. Cover staged, unstaged and untracked inputs, missing or stale inner artifacts and phase resume. Keep explicit full runs when impact is unknown. This is an enforcement gap, not a reason to rebuild clean inner layers for local work.
3. Retain the two real cached builds, forced App stamp, freshness checks, PE validation, two independent publication transactions, INI checks, candidate rechecks, precise paths, tree and parent checks, remote pre/post checks and cleanup validation. Failure at either destination fails the batch. Do not assume cross-directory atomicity. Test one-sided failure and recovery only in isolated destinations.

## Gate execution

All 245 registrations were retained in the baseline. Matching verifier, normalized input roots, selected flags and role is more useful than matching script names.

| Path | Evidence in full | Disposition |
| --- | --- | --- |
| CMakeLists.txt 673 and test/kvm/CMakeLists.txt 100 | checks/kvm_naming 0.76 s and kvm.naming 0.84 s run the same verifier over the same four shared roots | One positive scan per selected scope. Keep standalone KVM and the global check when KVM units are excluded. |
| tools/checks/standalone_source_boundary.cmake 67-69 and test/lib/CMakeLists.txt 106 | 4.42 s composite includes the same Lib layout as lib.types-layout 1.15 s | Keep the composite including data needed later. Avoid repeating the positive scan in the combined run. |
| src/lib/verify_types_layout.cmake 5 and test/lib/CMakeLists.txt 118 | Each layout scan executes the DAG check. lib.component-dag adds 0.33 s. Three positive visits globally, two in standalone shared tests. | One canonical dependency check per root. Keep all distinct invalid include probes and direct script use. |
| App scan around line 711, forbidden KVM names, corpus, manifests, negative controls, test ownership and system links | Different roots, commands, mutations or dependency directions | Retain. The 15.80 s Lib layout self-test already uses in-process dependency probes. Do not multiply by 128 process launches. |
| .github/workflows/lib.yml | Explicit lib-verify-manifest followed by lib.manifest within Lib build. Separate isolated export also exercises Lib. | Evaluate only same-root positive work. Keep project-alone configuration and isolated ten-directory construction independently. CI time not measured. |

Prefer one registration owner when composing projects. No result reuse across runs or silent skipping in reconcile. Before consolidating, prove standalone Lib, shared export, global and every --from scope including integration-only keep required positives and negatives. If independent registrations are required, leave them until equivalence can be demonstrated. Avoid wrapper tests that merely report success.

Potentially redundant durations total 2.32 process seconds (0.84 + 1.15 + 0.33). These are overlapping durations. Nine interactive lock holders occupied 38.16 seconds of 38.27 CTest seconds in the retained run. Six desktop cases sum to 35.22 s and three native audio cases to 2.94 s. Package normal and compact took 11.23 and 7.63 s, KVM frontend 9.19 s, retirement 5.55 s, modal 0.60 s and Broker 1.02 s. Rounding applies. The two-slot runtime restart took 25.00 s in parallel. Keep eight slots, locks, priorities, CPU profiles, independent processes, real audio, prompt checks and deadlines. Investigate readiness, process startup and teardown inside the long interactive cases before changing scheduling. Never subtract gate seconds directly from wall time.

## Invalidation and linkage

Release has 143 executable link rules. The Machine libraries contain 253 objects apiece, 238 shared and 15 specific to each profile. Seven softpc-vm objects enter 25 executables (19 default including product, six SPC386). nt_graph.c, ccpusas4.c and platform.c compile once each into both archives. c_main.c has two profile builds. The 25 linked images all show graphics, clock and Machine symbols. A real graph change is necessary to narrow nt_graph fanout. [S44 controlled timings](../history/M9-T106-S44-unit-link-scope.md#incremental-timings-in-seconds) are historical only.

| Input | Current reach | Candidate and limit |
| --- | ---: | --- |
| Emulator Machine | 48 | 28 if the 20 surplus edges from softpc-vm are removable |
| KVM Base | 70 | 50 for the same 20 images. Do not count twice in a combined edit. |
| Firmware resource | 40 | 25 if all 15 non-Machine consumers prove unnecessary |
| Shared Machine graphics | 25 | First try 24 by sharing an existing driver. At most 23 with a second, cross-owner candidate. |
| Base, Storage, Lib Window | 118, 59, 33 | Investigate the actual member extraction map before changing these wider public contracts. |

- CMakeLists.txt 74-85 and 484-505 propagate Emulator Machine and KVM Base even to SPC386 drivers. Compare external definitions from the built archives and executables. The same 20 of 25 images lacked both sets. The five apparent consumers are the product, snapshot transaction, runtime tests, command provider and presentation shutdown. Check inline/header use, usage requirements, aliases, replacements, optimization and real linker maps. Bind actual callers directly or through existing higher owners. This candidate does not reduce nt_graph relinking.
- CMakeLists.txt 918-922 attaches the firmware object by exclusion. The 15 non-Machine candidates show no FindResource, LoadResource or LockResource symbols. They are parallel-failure, media-snapshot, snapshot-boundary, x87-layout, host-environment, gdp-state, queue-archive, sound-state, audio-first-tone, audio-first-delivery, sb-pcm, sb-mixer, sb-midi, sb-midi-output and sb-midi-native. Prove resource independence including indirect lookups and negative firmware tests before switching to positive consumer binding. Only affects resource invalidation.
- CMakeLists.txt 345-371 and 424-430 allow studying text_console_compat in the existing Machine suite. Keep the Compat probe scoped to its source and preserve the CTest selector. quick_time and sb_fm have matching non-case link inputs but different owners. Reject joining them if it complicates ownership or fixture isolation. The platform clock failure path requests CPU exit. Do not stub it. Preserve wrapped, native and fault-injected links separately.
- Keep the single C-VID generation command and file(CONFIGURE) output stability. One dependency rescan is not 34 recompiles. Keep cache roots, preset tools and stamp isolation. The last rebuild log shows the stamp, entry and product link, not a second full source compile.

## Eight-area review and proposed sequence

1. Performance. The five recorded technical stages sum to 64.193 s. Tests account for 38.358 s including the runner. Entry checks, some inventory and digest work, review, Git and independent qualification are outside this sum. Record end-to-end time separately. Five independent read-only repetitions of the input digest covered 1126 paths at 259, 236, 245, 242 and 248 ms. Median 245 ms. Keep cross-phase checks.
2. Complexity. Structural screen counts lines beginning with if, elseif, foreach or while in CMake. Root 42, standalone source boundary 119, documentation verifier 70, Lib layout self-test 40. Named JS function control-keyword screening flags checkBoundary, cleanBuild, main and classify. These are review signals, not compiler-derived cyclomatic complexity. No code delta.
3. Boundaries. Preserve the product-only build path, nonpublishing test path and formal delivery path. Keep preset, layer list and CTest identities authoritative. Do not import App policy into shared projects.
4. Simplicity. On an App-only success path, layers.cmake currently launches five status and five dry-run commands. Try one path-union status and one multi-target dry run with individual diagnostics on failure. No savings measured.
5. Dependencies. Prefer narrowing unnecessary inherited links before merging tests. Only measured extraction and actual incremental builds can justify a change. Do not infer a test's owner from an archive alone.
6. Correspondence. Keep 205 unit, 20 integration and 20 check identities as baseline. Require a receiver for every consolidation, including standalone and negative fixtures, and keep complete planned versus actual reconciliation. Preserve both profiles.
7. Efficiency. Compare matched warm builds in alternating order for no change, test-only, nt_graph, shared RAM, CPU-specific, KVM Base, Emulator Machine and firmware. Separate commands, relinks, cache hits, process time and wall time. Report samples and medians. Measure at least four full desktop runs before claiming a stable target. No new runtime measurements in this audit.
8. Consistency. Use one ownership and path convention across both profiles, source and test, standalone and combined builds. Preserve CMake and CTest 4.4.1 and current tool checks. Keep the same cleanup and failure rules. No workflow or rule edit proposed as part of this audit.

Suggested order pending approval. P2 qualify the tested input set against the reviewed tree and enforce layered scope. P3 add complete timing and isolated phase controls. P4 isolate the 20 common link candidates. P5 test the 15 resource edges. P6 measure the same-owner driver option. P7 consolidate proven repeated positives and batch layer probes if justified. P8 measure interactive setup and teardown, then independently verify the final candidate with full delivery. Decline optimizations without measured benefit or equivalent coverage. Keep rule changes under separate Td authority. S80 remains the T106 acceptance step.

## P2-P8 verification

Owner approved implementation against 06c4121e including priority Hotkey isolation. S79 P1 above records the original baseline. Peer trees, guest policy, media, configuration and XP sources are unchanged.

### Ownership and dependencies

Entry composes separate Command and Hotkey contexts. Command owns Debugger, prompt and state. Hotkey owns registration and help. Entry supplies Monitor to dispatch and checks its first-member contract at compile time. Neither leaf requires Entry layout. The standalone Hotkey build used Lib, KVM, Emulator, the PC build list, hotkey.c, hotkey_interface.h and the Hotkey smoke driver without x86-debug sources. All 68 build steps and the driver passed. The PC suite passed 10/10. Permanent checks cover the leaf-only configuration and reject forbidden header edges.

Rebuild consumers. Set IBMPC_PRODUCT_BUILD_COMMAND=OFF for the independent ibmpc-product-hotkey target. The handle API remains available. Full PC consumers keep the default ON and assign extensions through command and hotkey subobjects with separate contexts. SoftPC registers its command extension only. No peer build is required or claimed.

### Correctness and timing

P2 reproduced an omitted dirty build input outside the reviewed path list. Qualification and handoff now share the input roots. The index must cover changed inputs including partial staging, deletions and untracked files. Disposable Git and layered configuration probes cover failures and legal narrower runs. Layered reuse checks local inputs and actual inner target freshness. P3 records time from entry evidence allocation through final recheck, excluding final report serialization and separate review and Git actions. Publication failure and recovery controls operate on isolated files.

P4 and P5 used an isolated Release copy, 25 GNU maps and the same 143 executable targets. The same 20 consumers extracted neither Emulator Machine nor KVM Base members. Five real consumers retained both. Direct link counts fell from 48 to 28 and 70 to 50 respectively. Firmware follows Machine objects, reducing 40 links to 25. All 25 correspond to Machine. The nt_graph fanout remains 25. No archive ordering shortcut or executable grouping is required.

Warm eight-job seconds for affected subsets only. Touching the Emulator Machine archive caused 20 relinks in 2.468 and 2.306 versus zero in 0.153, 0.143, 0.127 and 0.116. Touching firmware caused 15 relinks in 0.963 and 1.100 versus zero in 0.094, 0.104, 0.090 and 0.081. These measure invalidation, not compiler throughput or overall delivery savings.

P6 retained separate drivers. Alternating the P4/P5 build with the merged text console driver reduced Machine relinks from 18 to 17. The four pairs took 2.300/2.284, 2.568/2.146, 2.380/2.369 and 2.345/2.384 seconds. Median savings of 36 ms with one slower pair did not justify coupling fixtures. All three variants passed the 72 App units.

P7 alternated five repeated positive scans against two equivalent scans in isolation. Elapsed milliseconds were 2490/1114, 1295/1137, 1307/1142 and 1331/1237. Median fell from 1319 to 1139.5 ms. One Git scope query and one multi-target Ninja probe replace repeated per-layer processes. Isolated app scope comparisons in milliseconds were 963/233, 733/225, 674/180 and 691/185. No desktop, audio, CPU or negative control was removed.

### Coverage and execution efficiency

The S78 list differs only by lib.types-layout and lib.component-dag now covered by checks/standalone_source_boundary and kvm.naming by checks/kvm_naming. Both checks were present in all 30 layer and scope plans. Independent shared registration retains the three names. The ten-directory export passed 138/138 in 25.46 s of CTest time.

P8 ran three full test entries and one full delivery. Each passed 20 checks, 202 units and 20 integrations including both CPUs, six desktop and three native audio tests. Test phases took 35.226, 33.962, 34.324 and 34.481 s. Interactive sums were 34.88, 33.80, 34.20 and 34.35 s. The final package, compact console, retirement and frontend tests consumed 11.14, 7.77, 5.38 and 5.74 s respectively. Preserve the desktop lock, condition deadlines and independent frontend build. Measure readiness separately from launch and teardown before changing those tests.

Entry totals were 53.749, 39.660, 39.878 and 43.427 s. Only run-25175-16369 included formal publication. Its cached builds took 1.617 and 1.940 s and publication took 1.177 s. Both destinations rejected stale output, preserved their own INI and received SHA-256 54c5c4f1ae1a06dc8b975f9527271201004aa9dbd9f61ee3c05482ca5239cdc9. This warm run does not establish a stable end-to-end time including Git.

### Eight quality checks

1. Performance. Measured link and gate savings above. No guest speed claim.
2. Complexity. PC production functions 23 to 25 and lexical CC 81 to 83 with peak 10. The two function bases account for the increase. PC tests remain 31 functions with CC 221 to 225 and peak 24.
3. Boundaries. Entry owns composition and adapters. Removed the private aggregate header.
4. Simplicity. Kept separate drivers and removed explicit firmware duplication.
5. Direction. Hotkey builds without Command or Debugger. Machine carries its own resources.
6. Test ownership. Standalone positives and negative fixtures remain with their owners. Global scans have mandatory receivers.
7. Efficiency. Shared export and four full runs distinguish repeated tests from release cost.
8. Consistency. Both policy contexts use typed owner contracts. Shared and embedded builds use the same checks with separate registration scopes. Public changes end with this delivery. S79 awaits acceptance.

## P9-P15 dependency review

At d9b664e4 review the nine reported edges in dependency order. P9 Storage mode and digest exposure, P10 Session results and KVM options, P11 standalone xasm32, P12 Command and Hotkey contracts and Entry linking, P13 App configuration, P14 full Release graph and P15 permanent controls and qualification. Each edge needs a removal or justified retention and a consumer or build check. Reconcile active object dependencies and executable link edges, independent import and global registrations.

### Inside-out disposition and evidence

1. P9. Machine, VM, platform and App configuration consume Storage mode through mode_interface.h. Storage owns the enum. The extensions smoke uses actual file operations and now links Storage explicitly. In a clean shared export both Emulator variants passed 24/24. Touching the Storage archive in ABBAABBA order on Release Ninja with eight jobs gave 801, 746, 686, 688 ms before and 67, 35, 40, 41 ms after. Median 717 to 40.5 ms, 15 to zero Emulator relinks. The medium header probe fell from 23 compilations and 17 links to zero in that subset.
2. Keep the medium digest signature tied to the Base SHA-256 byte count. Consumers of mode no longer see the digest API. No duplicate constant or additional digest package.
3. P10. Session owns result_interface.h containing state, request and result values. Monitor and the Product machine descriptor consume these without Session presentation. The callback provider remains in the full interface because it includes viewport events and binds the session.
4. Keep KVM Session leaf options by value. Selection, startup and creation require the actual options. No KVM implementation or option duplication.
5. P11. Default x86-debug still builds both targets. With X86_DEBUG_BUILD_PRODUCT=OFF the assembler builds with only sibling Types headers. The old isolated configure required Emulator. Both the bare and parent-provided Types variants built six steps and passed the assembler smoke in 0.12 to 0.13 s.
6. P12. Command holds debugger state. The shared extension contract exposes neither debugger nor Entry. A dedicated UI contract holds the KVM options. Full consumers may still include Entry. Rebuild consumers that relied on incidental imports and include the owning contract directly.
7. The independent Hotkey target uses Machine and Types. Entry compiles hotkey_policy.c for registration, dispatch and Monitor. With the original Machine graph the isolated Hotkey test fell from 68 to 21 build actions and 14 to four archives, 75493 to 58403 bytes. After P9 only three archives remain. The eight Monitor and five KVM Base global implementation symbols are gone. Both drivers passed. Use IBMPC_PRODUCT_BUILD_COMMAND=OFF and hotkey_interface.h for the sequence API. The complete PC suite passed 10/10.
8. Entry directly declares both policies. The aggregate links Entry. Of the 17 former Machine consumers without Storage implementation symbols, 16 lost the archive. The Entry white-box driver still inherits it through the real Command and Debugger targets despite replacing calls. Preserve the self-contained production target.
9. P13. Config parses paths and values. App main composes UI by value using an existing valid configuration. Eliminated the nullable output and redundant failure branch. Retained configuration and shutdown assertions. The isolated compile identified an implicit scalar include, now explicit.

### P14-P15 review and delivery

The Release sweep used Ninja deps restricted to live build outputs, executable linker rules and nm global symbols. Both graphs contain 143 executables. Storage link inputs fell from 59 to 43. Object counts for fully qualified headers fell from 125 to 23 for Base SHA-256, 123 to 21 for Storage medium, 60 to 47 for KVM Window, 38 to 24 for Emulator Session, 22 to 12 for Debug Product and 16 to six for PC Entry. Counts overlap. GCC dependency files on matched sources show 22 to six headers for Monitor, 32 to nine for config, 30 to 12 for machine composition and 29 to 14 for extensions. App main intentionally includes the assembled contracts and grew from 30 to 34.

Eight checks cover measured build efficiency above, lexical complexity, boundaries, simplicity, direction, test correspondence, delivery efficiency and symmetry. In changed production C and headers 17 files and 1453 lines became 24 and 1492. With column-zero body braces and decisions if, for, while, case, logical operators and conditional expressions, 41 functions stayed at 41, CC 198 to 195, peak 21. The two changed C tests grew from 351 to 353 lines, CC 51 and peak 15 unchanged. The extra headers trade 39 production lines for independently consumable contracts. Entry remains the sole PC policy assembler. Tests exercise both complete and isolated targets. Source and build negative controls cover forbidden dependencies, including App configuration reaching PC policies and Machine reaching Storage implementation. No peer, platform, mirror or guest behavior changes. No guest speed claim.

The independent ten-directory copy passed 138/138 in 31.14 s. Global delivery run-27902-12856 passed 20 checks, 202 units and 20 integrations with both CPUs, desktop and native audio. Technical time 74.843 s included 30.524 s for the changed-header build, 1.792 s rebuild, 1.169 s dual publication and 35.384 s tests. This is a different workload from the P8 warm build. Both destinations rejected stale output and retained their INIs. Published SHA-256 1433bb08f3378bf7d9de0327db374423f7dd4b0ff51c2cc9d92d2fa91ccde60e. Git review and push are separate. Shared changes end here pending owner acceptance.
