# Project Status

## Current Work

M9 T106 S42 P3 compares historical and current guest interaction latency. P4 shared test portability awaits owner acceptance. P6 accepted at ef4155be. P7 investigates publication and Git handoff costs. Shared trees are frozen again. T106 remains open.

## Current Technical Baseline

[S21](../history/M9-T106-S21-debug-transfers.md) accepted at 9f4d22cd.
[S22](../history/M9-T106-S22-guest-profile.md) accepted at 7eed3f51.
[S23](../history/M9-T106-S23-guest-throughput.md) accepted at 6f71205f.
[S24](../history/M9-T106-S24-pit.md) accepted at 7b8b7384.
[S25](../history/M9-T106-S25-pit.md) accepted at 97253c2f.
[S26](../history/M9-T106-S26-me.md) accepted and closed through 3762a972.
[S27](../history/M9-T106-S27-qualification.md) accepted and closed through 2a6668a6.
[S28](../history/M9-T106-S28-win95-navigation.md) accepted and closed through 5ff765d6.
[S29](../history/M9-T106-S29-host-stalls.md) accepted at cf93b6db.

[S30](../history/M9-T106-S30-daily-qualification.md) accepted and closed at d697b936.

Shared components are frozen again after S34 verifier work. XP inventory at S24 was 640 sites and 4025 lines. S25 P1 had 653 sites and 4095 lines. S25 P2 had 652 sites and 4089 lines. S29 P3 had 650 sites and 4086 lines. S37 P1 had 651 sites and 4093 lines. S38 P2 has 652 sites and 4096 lines.

[S31](../history/M9-T106-S31-unit-ownership.md) accepted and closed at 019bbd31.

[S32](../history/M9-T106-S32-delivery.md) accepted and closed at 97f45030.

[S33](../history/M9-T106-S33-layer-selection.md) accepted and closed at 67295361.

[S34](../history/M9-T106-S34-verifier-efficiency.md) accepted and closed at ac7526e3.

[S35](../history/M9-T106-S35-restart-template-timing.md) accepted and closed at b12d539e.

[S36](../history/M9-T106-S36-build-reuse.md) accepted and closed through b1bf79e7.

[S37](../history/M9-T106-S37-physical-word.md) closed at 6ef59f75.

[S38](../history/M9-T106-S38-physical-store.md) accepted and closed through 227cf232.

[S39](../history/M9-T106-S39-test-link-reuse.md) accepted and closed at 4344b877.

[S40](../history/M9-T106-S40-cleanup-batching.md) accepted and closed at d299a1a7.

[S41](../history/M9-T106-S41-qualification-budget.md) accepted and closed through cdfa7f91. Retain C2.

## Recent M9 Closures

| Task | Closure |
| --- | --- |
| T105 | [Completion audit](../history/M9-T105-completion-audit.md) |
| T104 | [Completion audit](../history/M9-T104-completion-audit.md) |
| T103 | [Completion audit](../history/M9-T103-completion-audit.md) through S4 P7 at 39dd22cd. |
| T102 | [Completion audit](../history/M9-T102-completion-audit.md) through S4 P155 at d4a32426. |
| T101 | [Completion audit](../history/M9-T101-completion-audit.md) through S16 at a4783b2b. |
| T100 | [Completion audit](../history/M9-T100-completion-audit.md) through P58 at 9c90597b. |

## Recent Governance

- [Td S33](../history/M9-Td-S33-layer-rules.md) completed at 664ff3d1.

- [Td S32](../history/M9-Td-S32-delivery-rules.md) completed at cca49e63.

- [Td S31](../history/M9-Td-S31-mirror-evidence.md) completed at 80e3befc.
- [Td S30](../history/M9-Td-S30-header-inventory.md) accepted and closed.

- [Td S29](../history/M9-Td-S29-documentation.md) accepted and closed.

- [Td S28](../history/M9-Td-S28-production.md) accepted and closed.
- [Td S27 BIOS record](../history/M9-Td-S27-bios.md) archived.
- [Td S25 maintenance script migration](../history/M9-Td-S25-maintenance-script-migration.md) is accepted and closed.

## M9 T106 S42 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | P1–P3 cover investigation only. P4 owner authorizes NXVM import, eight-tree portability and full delivery. Owner approved P6 conditional on four consecutive full trials and busy controls. Owner approved P7 after isolated proof of savings with all checks intact. |
| Objective | Compare Windows 95 and Me interaction latency across S22 and current code. Bisect only a confirmed regression. P4 builds and tests from eight directories alone. P6 starts live restart early with two of eight slots. P7 targets warm global delivery under 60 seconds. |
| Non-goals | No production, guest installation, build policy, release or host scheduling policy changes. These exclusions apply to guest research. P4 changes shared test infrastructure only. |
| Reference Baseline | S22 9f4d22cd, current production tree 227cf232, S26 and S41 timing evidence. P4 starts from d9a2ea5f. P6 starts at 2df305c9. P7 starts at ef4155be. |
| Candidate Proposal | [Me attribution](../proposals/m9-me-variance.md) |
| Files And ABI Surface | P1–P3 research documentation only. No ABI change. P4 authorization covers shared tests and gate updates only. P6 changes CTest scheduling and its documentation only. P7 is confined to delivery tooling, its tests, documentation and release. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [documentation](../rules/DOCUMENT.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md). |
| Verification | Isolated Release replay with markers, CPU time, calibration work and controlled placement. Follow up with runtime service table, stack, interrupt and code counters on an unmodified disk copy up to 36,000 sectors read or a diagnostic budget. Documentation and residue checks. P4 isolated CTest parity and full delivery. P6 compares every registered test, runs forced busy controls and repeats global full delivery. P7 compares independent transactions and reviewed Git transfers against serial controls before full delivery. |
| Expected Markers | Cold trial marker 99 for P2. For P3 require matched desktop and menu pixels from the same snapshots and input sequence. |
| Asset Needs | Own build/t106-s42 only, 3 GiB, 45 minute batch, 150 seconds per guest, inspect after three minutes without progress. Read-only original and private overlays. P4 owns build/eight42 and its delivery runs only. P6 owns build/restart-timing42 and its delivery runs. P7 owns build/p7, p7pub, p7git and its delivery runs. |
| Reporting Requirements | Report complete and incomplete trials, adverse results, causal limits and prioritized options. |
| Stop Conditions | Stop on original media risk or invalid markers. Separate incomplete trials. |
| Exit Criteria | P1–P3 report evidence without publication. P4 requires full publication, testing and remote confirmation. P6 requires no missing or skipped cases, preserved idle detection and verified full delivery. P7 requires verified publication, unchanged qualification and remote confirmation. |
| Original Owner Request | 准入S42，先调研第三项。结合之前S26的调查结论，把WinMe性能波动这么大的根因搞清楚，给我实测证据和优化方案，先别改生产代码。 先原样导入NXVM这四个文件，再统一治理公共八组件的自包含问题，确保空仓库仅复制这八个目录就能独立编译和跑通全部对应测试，加永久门禁。公共八组件仅限本次整改解冻，采用多agent并行执行，老规矩大五件套。抱歉，任务编号依旧是S42。未推送的提交，请你一起推送。 好，批准S42追加P6，按照你的建议将runtime_restart_boot_smoke改为两槽优先并行。先隔离连续跑4 Jia Zhao. 轮全量测试，复核繁忙客体负对照，确认稳定且不降低任何有效验证要求后实施，老规矩大五件套，汇报实际耗时。 好，验收通过，S42追加P7，采用多agent并行预研双发布和Git交付入口优化，目标是全量大五件套稳定在60秒以内。先隔离实测，确认有收益且不降低任何验证要求后实施，保持架构统一、代码极简，老规矩大五件套。 |
| Similar-Issue Sweep | Compare variation in shell, copy, folder and redraw with host placement, wait and I/O observations. |

### S42 P4 shared test portability

The four CMake and manifest files from NXVM 8413f554 in test/lib and
test/x86-ibmpc brought all 319 files into byte agreement before relocation.
Only shared test infrastructure changed after that import. The [standalone
entry](../../test/lib/README.md) needs just the four src/test pairs.
The Windows workflow exports exactly those paths and builds and tests them.

- Performance and reuse. The configured compile database shrank from 526 to
  523 entries. Base input, KVM console and IBM PC entry reuse their owning
  archives. No runtime or product source change. Isolated suite wall times
  were 22.84 and 23.78 seconds. The second build had no work.
- Complexity. Count one per changed CMake file plus if, elseif, while and
  foreach commands. Total 321 to 326, peak 71 unchanged. Root 44 to 42,
  standalone composition adds 3, shared registration adds 1 and boundary
  checks with negative fixtures add 3. Production complexity unchanged.
- Ownership. Eight scripts moved under test/lib/support. One project entry
  assembles four suites. Fixtures and registration stay with each owner.
- Simplicity. No duplicate compiler inputs, helper copies or product stubs.
  Registration owns interactive scheduling instead of a second tree walk.
- Dependency direction. Initial full run passed 224/225. The inward scanner
  mistook forbidden target examples for real links. Limit filtering to
  policy strings and probe inputs. Both scripts reject real outward links.
- Coverage. Isolated GCC x86 Release and embedded CTest names, labels and
  locks agree for Lib 80, Emulator 23, x86-debug 12 and x86-ibmpc 10.
  Both isolated runs passed 121 units plus three desktop and one native
  audio integration. Added legal registration and illegal fixture path probes.
- Execution. Parallel review separated migration, gate design and consumers.
  Targeted inward checks passed 2/2 before repeating full delivery.
  CMake and CTest 4.4.1, configure 4.190 s, builds 6.426 and 6.460 s,
  dual publication 7.665 s, tests 56.895 s. All 189 units, 16 integrations
  and 20 checks passed without skips. Both binaries match SHA-256
  95fbdf2b22bd505deec39a30b394400753ec09421b2df6a258a2511ae15299bb.
  Hosted Windows CI was not run locally.

### S42 P6 live restart scheduling

On the P5 build, a private CTest tree changed only restart PROCESSORS
from 8 to 2 and COST to 100. The four consecutive eight-slot runs passed
225/225 each without retries or skips. Times in seconds, CPU in ms.

| Run | Suite | Restart | DOS idle CPU over 2 s |
| --- | ---: | ---: | ---: |
| 1 | 33.35 | 25.29 | 0 |
| 2 | 29.37 | 25.47 | 0 |
| 3 | 30.07 | 25.25 | 15.62 |
| 4 | 29.65 | 25.31 | 0 |

Median suite time was 29.86 s versus P5's 57.04 s. All four console
broker display runs passed. An isolated copy of the platform object
polled the executor event without blocking. Under concurrent Types,
Emulator, C-VID and VGA load, both runs failed only the unchanged
500 ms idle bound at 2000.00 and 1968.75 ms. Each companion passed.
The four runs establish local repeatability, not immunity to overload.

The formal inventory matched the isolated one in all commands, working
directories and properties. The restart launched first and ran for
25.59 s with 0 ms idle CPU. All 189 units, 16 integrations and 20 gates
passed without skips. Configuration, cached build, rebuild, publication
and tests took 3.077, 4.050, 3.574, 5.588 and 28.241 seconds. Technical
wall time was 50.574 s including entry overhead, before Git. Both releases
match 6dcaab57cc5d20efa0cb14238ea1aa3fabd11b21a86c913d63b823f125dc4b18.

The review found no change in production performance, dependency direction,
source/test ownership, public interfaces or test assertions. One existing
registration now owns labels and scheduling together. Root CMake removed
three net lines and changed no decisions (42 before and after using the
P4 method). No new fixtures, timeouts, retries or locks. The eight-slot
budget is unchanged. Overlap reduced test time by 28.952 s against P5.
Other stage timing differences are not attributed to the scheduling change.

### S42 P7 delivery measurements

Compare ef4155be with two independent publication transactions and explicit
review followed by commit-push. Keep all 225 configured identities. Require
exact JUnit reconciliation, two fresh builds, stale rejection and identical
release digests with both INIs intact. Bound the local experiments to private
destinations and bare remotes.

- Performance. Matched ABBAAB publication including final verification took
  8.157, 8.154, 8.396 s serial and 4.077, 4.061, 4.069 s concurrent.
  Separate review, commit and push to a local bare remote took 11.787,
  12.064, 11.500 s vs 9.587, 10.068, 10.038 s with review and commit-push.
  A final local rehearsal took 10.537 s.
- Complexity. File baseline one plus lexical decisions and short circuits.
  qualify.mjs 24 to 27, handoff 5 unchanged. CMake decisions include
  loops. Publisher 42 to 43 for transaction lock redirection, timestamp
  4 to 5 for proof emission. No product or guest code changes.
- Ownership and simplicity. The existing CMake publisher retains staging,
  backup, recovery and PE checks. Locks serialize a common work directory
  or destination. Both workers finish before validation. No log parsing.
  Compare terminated literals and SHA-256 on the same bytes. No second
  publisher, independent review remains mandatory.
- Dependencies. Only delivery coordinates the two releases and explicit Git
  steps. Re-read build inputs, product and both releases after commit.
  Verify actual commit, parent and tree together and verify remote twice.
- Tests. Invalid PE, missing NUL, stale conflict, one-sided failure, journal
  recovery, conflicting locks and altered INIs or digests are checked by
  fixtures or delivery. Same-target and shared-work contention serialized.
  The host did not provide a distinct DOS short alias for that path.
  Wrong tree, extra staged path, changed index, changed second binary,
  post-commit source change and moved remote blocked the local Git trials.
  Phased build, publish and test passed 225/225.
- Efficiency. Twenty consecutive warm global technical runs on the same
  inputs used isolated destinations, without Git pushes. All 4500 cases
  passed and every build digest differed. Wall seconds in order:
  53.005, 52.092, 50.061, 52.745, 53.290, 55.790, 54.505, 56.202,
  58.359, 50.990, 46.835, 53.564, 57.507, 54.101, 56.506, 51.112,
  48.300, 46.474, 51.589, 53.150. Median 53.078, nearest-rank p95
  57.507, maximum 58.359. Adding the simulated Git median would put
  only 3/20 below 60 s. Stable end-to-end 60 s was not achieved.
  Owner accepted the measured gains and ended further optimization.

Formal full technical wall 54.106 s. Configure 3.185, build 5.404,
rebuild 4.425, publish 3.221, tests 31.783. Passed 189 units, 16
integrations and 20 gates. Published SHA-256 at both destinations
977466432594461565d951721cb237c7753073b401fb25f540dcef833def4ab3.
