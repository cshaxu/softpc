# Project Status

## Current Work

M9 T106 S38 P2 delivered, awaiting owner acceptance. T106 remains open.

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

## M9 T106 S38 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | P1 delivered. Owner approved parallel isolated P2 and conditional adoption. |
| Objective | Unify physical WORD and DWORD load/store eligibility in the existing RAM helper. |
| Non-goals | No byte, device, shared component, host or ABI changes. |
| Reference Baseline | P2 fc048d8a, XP a2f6d7c93. |
| Candidate Proposal | [Physical WORD stores](../proposals/m9-physical-store.md) |
| Files And ABI Surface | App SAS ccpusas4.c and CPU profile fixture, unchanged ABI. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [coding](../rules/CODING.md), [architecture](../rules/ARCHITECTURE.md), [documentation](../rules/DOCUMENT.md). |
| Verification | Compare O/C in isolation, both CPU profiles, micro and guest, app-softpc full and all gates. |
| Expected Markers | Verified output, paired timings, XP delta and two matching releases. |
| Asset Needs | Coordinator owns build/t106-s38p2 subjobs, disposable copies and delivery runs, 8 GiB total, 30 minutes per job, 5 minutes idle. |
| Reporting Requirements | Results, samples, tradeoffs, changed paths, release identity and review. |
| Stop Conditions | Require micro improvement, no reproducible guest regression and unchanged correctness. |
| Exit Criteria | Evidence, large delivery, reviewed push and owner acceptance. |
| Original Owner Request | 好，准入T106 S38，采用多agent并行预研方案A和B，先隔离实测，确认有真实客体性能收益且不影响正确性后再实施。保持架构统一、代码极简、圈复杂度最低，尽量减少XP镜像diff，老规矩大五件套。P2 好，批准S38追加P2，采用多agent并行预研方案C，统一WORD和DWORD读写四条路径。先隔离实测，确认微观性能收益、宏观性能无退化且不影响正确性后实施，保持架构统一、代码极简、圈复杂度最低，尽量减少XP镜像diff，老规矩大五件套。 |
| Similar-Issue Sweep | Check neighboring DWORD fallback, physical, linear and special memory paths. |
