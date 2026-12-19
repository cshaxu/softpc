# M9 T106 S39 test link reuse

Compare all core-dependent links against fd53f2b9. Group only matching owners, CPU, libraries and fixtures with unique no-argument entries. Preserve source visibility, process boundaries, CTest identities, properties and product code. Reject absent and unknown selectors. Measure isolated core rebuilds before adoption and retain all checks in global delivery.

## Coverage ledger

Freeze the 49 executable links downstream of ccpusas4.c and all 225 CTest identities at fd53f2b9. A link either joins one same-owner suite or retains its existing contract. The product retains its own link. A case must either keep its command or take only its exact case name in a fresh process of its assigned suite. Require unchanged properties and a one-to-one mapping for all cases, unchanged product commands and a full pass. Compare the actual link graph, compiler arguments and CTest JSON before accepting a group.

## Isolated evidence

Use a disposable copy under build, Ninja cached x86 Release, GCC 16.1, CMake 4.4.1 and eight jobs. Warm each graph first. Touch only the isolated ccpusas4.c to force the shared object and both archives through the real incremental graph. The product timestamp refreshes normally. This models invalidation with warm compiler and LTO caches, not an arbitrary changed function body.

| Graph | EXE links | Rebuild seconds | Mean |
| --- | ---: | --- | ---: |
| fd53f2b9 | 49 | 40.438, 36.290 | 38.364 |
| Three suites | 28 | 20.611, 21.806 | 21.208 |

The mean fell 44.7%. Two consecutive samples per graph, baseline first. These timings exclude initial configuration, migration, publication and tests. The first switch compiled the suite entries and linked four EXEs including the product in 32.253 s.

- Group 15 Machine default cases, six SPC386 cases and three runtime integrations, each listed once in its CMake suite. Keep 24 separate translation-unit compilations. Each original body still returns its own status. A single shared source template emits three build-local dispatchers. There is no loop over running tests.
- Keep the other 25 links including the product separate. Retain distinct ownership, wrapped calls, replacement symbols, audio fixtures, profile flags, command arguments and cross-process protocols. Neither the CPU profiles nor unit and integration owners share an executable.
- All 523 original compile commands matched after normalizing roots, object destinations and test entry symbols. Three new commands compile dispatchers. All 340 product commands matched in the same directory. The PE .text SHA-256 was e9ef70175ca2409ccd6f92bcfb5e78d060c2e44bec8901ab94dcb852ffa3e0b2 before and after, including both candidate rebuilds.
- CTest JSON preserved 225 unique names and all properties including working directories, locks, labels, timeouts and restart's eight slots. The registration gate now covers 46 root test programs instead of 67. Only the 24 invocations and the registration manifest changed. Direct launches returned zero in 24 distinct processes. All three suites rejected missing, unknown, extra, batch and partial selectors. The registration check accepted the actual graph and rejected missing, wrong and extra selector arguments in isolated controls.

## P1 global delivery and review

Global scope follows the root build and registration gate edits. Full cached delivery from fd53f2b9 took 2.806 s configuration, 28.272 s initial migration build, 4.513 s timestamp rebuild, 5.911 s publication and 55.208 s testing. The five measured technical stages sum to 96.710 s before Git. Both destinations published the same Dec 19 2026 14:56:52 product with SHA-256 16506c7e017eb1bbfba49b1686c1c9cd824d5e2c444c515ca8eda401eb189d80. Both INIs were preserved and stale candidates rejected. All 225 passed, including 189 units, 16 integrations and 20 checks. Five desktop and three native audio cases ran. Runtime restart took 25.87 s.

1. Performance. Core invalidation saved 17.156 s on average. The previous tracked release and new published PE .text match at d3c83b79d48cb8da050e348d5022e98b5068d841592cfd519a756c71f283d16f. No product speedup is claimed.
2. Complexity. Product and case bodies unchanged. One dispatcher template has McCabe 4 (argument check, loop, comparison). Registration adds one conditional with two short-circuit operators.
3. Ownership. Root assembly owns suite composition. Each executable retains its CPU and fixture set. No shared process, state or new component.
4. Size. Against fd53f2b9, Git numstat counts zero production paths, one test template +18, root CMake +69/-132 and one tool +2. Combined +89/-132, net -43 excluding records and release. No test source removed.
5. Dependencies. Preserve per-source include order, assertion flags, firmware, mock objects, special link options and per-target LTO caches. No product dependency on tests.
6. Correspondence. One list drives each suite's source selection, entry table and CTest calls. Exact selector checking extends the existing registration gate. A case-only edit now relinks its suite, never a different CPU executable unless that CPU compiles the same case.
7. Efficiency. Graph, symbol and registration reviews ran in parallel. Reusing one warmed isolated tree avoided a second cold build. Measure core invalidation separately from first migration or an unchanged delivery. Retain no benchmark tooling in production.

Owner accepted S39 P1 at 4344b877. T106 remains open.

## Admission

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner admitted isolated parallel link research and conditional implementation with full delivery. |
| Objective | Reduce link work after core changes without batching tests. |
| Non-goals | Product changes, public component changes, fewer checks or shared test processes. |
| Reference Baseline | fd53f2b9, S38 accepted. |
| Candidate Proposal | [Test link reuse](#m9-t106-s39-test-link-reuse) |
| Files And ABI Surface | Root CMake, test runner and registration checks, delivery records and binary. No product ABI change. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [coding](../rules/CODING.md), [architecture](../rules/ARCHITECTURE.md), [documentation](../rules/DOCUMENT.md). |
| Verification | Isolated before/after core rebuild and registration comparison, separate processes, product equivalence, global full delivery. |
| Expected Markers | Fewer links and elapsed seconds, unchanged CTest inventory and isolation, full pass, matching releases and remote. |
| Asset Needs | Coordinator owns build/t106-s39 including graph, audit, design and lab plus delivery runs. 10 GiB, 30 minutes per job, five minutes idle. Preserve user media and configuration. |
| Reporting Requirements | Timings, coverage, links, seven quality checks and delivery evidence. |
| Stop Conditions | Coverage loss, product change, shared case process, no measured benefit or failed verification. |
| Exit Criteria | Verified full delivery and owner acceptance. |
| Original Owner Request | 好，准入T106 S39，采用多agent并行预研测试程序链接架构及核心变更增量构建优化，优先研究合并同构测试EXE。先隔离实测，确认有收益且不影响测试覆盖、进程隔离及正式产品性能后实施，保持架构统一、代码极简、圈复杂度最低，老规矩大五件套。 |
| Similar-Issue Sweep | Audit all core-dependent links by CPU, owner, doubles, options, arguments and integration fixtures. |
