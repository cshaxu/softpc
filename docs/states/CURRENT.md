# Project Status

## Current Work

M9 T106 S30 P1 awaits owner review. [Daily qualification](../proposals/m9-daily-qualification.md#qualification) passed all 224 cases. The two-minute target remains load-sensitive.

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

Shared components remain frozen. XP inventory at S24 was 640 sites and 4025 lines. S25 P1 had 653 sites and 4095 lines. S25 P2 had 652 sites and 4089 lines. S29 P3 has 650 sites and 4086 lines.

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

- [Td S31](../history/M9-Td-S31-mirror-evidence.md) completed at 80e3befc.
- [Td S30](../history/M9-Td-S30-header-inventory.md) accepted and closed.

- [Td S29](../history/M9-Td-S29-documentation.md) accepted and closed.

- [Td S28](../history/M9-Td-S28-production.md) accepted and closed.
- [Td S27 BIOS record](../history/M9-Td-S27-bios.md) archived.
- [Td S25 maintenance script migration](../history/M9-Td-S25-maintenance-script-migration.md) is accepted and closed.
- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.
- [Td S23 timestamp governance](../history/M9-Td-S23-build-timestamp.md) is closed.

## M9 T106 S30 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S29 and approved parallel research, isolated measurement then implementation. |
| Objective | Target repeatable two-minute daily large-five delivery. |
| Non-goals | No reduction in coverage, freshness, compiler optimization, resource safety or timeouts. No guest changes. |
| Reference Baseline | cf93b6db and S27 qualification evidence. |
| Candidate Proposal | [Daily qualification](../proposals/m9-daily-qualification.md) |
| Files And ABI Surface | Build tools, validation and qualification guidance only. No runtime ABI change. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [documentation](../rules/DOCUMENT.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md). |
| Verification | Isolated paired controls, stable warm samples, full cached build, unchanged rebuild, publish, all units, integrations, checks, commit and push. |
| Expected Markers | Same 224 names and labels, failure controls, both CPU profiles and verified fresh PE hashes. |
| Asset Needs | Coordinator owns build/t106-s30, 4 GiB, 20 min per job with log and exit file, five minutes without progress. |
| Reporting Requirements | Separate transition, warm and end-to-end times and review seven quality areas. |
| Stop Conditions | Reject loss of coverage, user input changes or inconclusive speedups. |
| Exit Criteria | Verified measured improvements, delivery and explicit target comparison for owner review. |
| Original Owner Request | 好，验收通过，收口S29，准入T106 S30，按照你的建议采用多agent并行预研，先隔离实测，确认有收益后实施。目标是日常大五件套稳定在2分钟，不降低任何验证要求，保持架构统一、代码极简、圈复杂度最低，老规矩大五件套。其他优化手段 如某些中间产物放内存而不要写磁盘 也可以考虑 |
| Similar-Issue Sweep | Review process launches, cache routing, repeated disk work, exclusive tests and release checks. |
