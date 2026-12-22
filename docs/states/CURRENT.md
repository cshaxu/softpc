# Project Status

## Current Work

Shared library quality on feature/window-viewport. S55 is active.
[Scope and coverage](../proposals/lib-quality.md). Main's S46 research
remains with its owner.

## M9 T106 S55 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner authorized peer shared component maintenance and independent execution in this worktree. |
| Objective | Reduce repeated Lib control transactions across PCM, Console Broker and Window. P2 separates native reader, output, geometry and presentation responsibilities. P3 isolates native window management from input and frame delivery. Keep caller and transport contracts unchanged. |
| Non-goals | No main checkout edits, guest drivers, platform expansion, XP mirror changes or T closure. |
| Reference Baseline | 56550fe4, S54 local Windows qualification |
| Candidate Proposal | [Library quality](../proposals/lib-quality.md). |
| Files And ABI Surface | Lib private implementation, matching tests, manifests and branch records. Preserve all public contracts. |
| Applicable Rules | Execution, documentation, architecture, coding, UI and qualification rules. |
| Verification | Local only per owner. Windows test.cmd from lib through all consumers, both profiles, unit, checks and integration. Check exact diff and links. |
| Expected Markers | Stable Fixed behavior, settled viewport only, no lost frame, capture, audio or console lifecycle evidence. |
| Asset Needs | Existing media read-only. Executor owns build/current and generated run directories. 45 minutes, 2 GiB, five minutes without progress per job. Keep Ninja and ccache. |
| Reporting Requirements | Report changes, tests, failures, costs, remaining risk and Git state. |
| Stop Conditions | Peer mismatch, regression, unsafe writes, missing evidence or budget exhaustion. |
| Exit Criteria | Matching inventory, local build, component boundaries, functional checks, review and cleanup. |
| Original Owner Request | 请结合上下游判断组件结构和责任 进行一次lib代码量精简治理的P任务。没错 还有子组件的拆分请你自行设定目标继续执行 找出合理文件边界并实施 |
| Similar-Issue Sweep | Review all ten library owners, both leaves, peer exports and corresponding white-box tests using the ledger. |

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

Shared components are frozen again after S34 verifier work. XP inventory at S24 was 640 sites and 4025 lines. S25 P1 had 653 sites and 4095 lines. S25 P2 had 652 sites and 4089 lines. S29 P3 had 650 sites and 4086 lines. S37 P1 had 651 sites and 4093 lines. S38 P2 has 652 sites and 4096 lines. S43 P1 had 653 sites and 4098 lines. S45 P3 and P5 have 654 sites and 4103 lines.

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

[S42](../history/M9-T106-S42-guest-and-delivery.md) accepted and closed through a848ef93 with P3 research through 63d6fa4c. Shared components remain frozen.

[S43](../history/M9-T106-S43-delivery-recheck.md) accepted and closed through 799d3a35.

[S44](../history/M9-T106-S44-unit-link-scope.md) accepted and closed through 91d72164.

[S45](../history/M9-T106-S45-startup-audio.md) accepted and closed through 34268e52. Shared components are frozen.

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

[S47 through S50](../history/M9-T106-S50-library.md) locally verified through 5ef7dd5f. Owner requested no push. T106 remains open.

[S51 through S54](../history/M9-T106-S54-library.md) locally verified through d1c82099. Owner requested no push. T106 remains open.
