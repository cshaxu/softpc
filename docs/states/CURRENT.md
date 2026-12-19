# Project Status

## Current Work

M9 T106 S39 P1 delivered, awaiting owner acceptance. T106 remains open.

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

## M9 T106 S39 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner admitted isolated parallel link research and conditional implementation with full delivery. |
| Objective | Reduce link work after core changes without batching tests. |
| Non-goals | Product changes, public component changes, fewer checks or shared test processes. |
| Reference Baseline | fd53f2b9, S38 accepted. |
| Candidate Proposal | [Test link reuse](../proposals/m9-test-link-reuse.md) |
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
