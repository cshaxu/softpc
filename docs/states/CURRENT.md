# Project Status

## Current Work

M9 T106 S24 P3 [PIT0 candidate comparison](../etc/evidence/softpc/m9-t106-s24-sizing.md) awaits owner review. T106 remains open.

## Current Technical Baseline

[S21](../history/M9-T106-S21-debug-transfers.md) accepted at 9f4d22cd.
[S22](../history/M9-T106-S22-guest-profile.md) accepted at 7eed3f51.
[S23](../history/M9-T106-S23-guest-throughput.md) accepted at 6f71205f. Shared components remain frozen. XP inventory 640 sites and 4025 lines.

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

- [Td S30](../history/M9-Td-S30-header-inventory.md) accepted and closed.

- [Td S29](../history/M9-Td-S29-documentation.md) accepted and closed.

- [Td S28](../history/M9-Td-S28-production.md) accepted and closed.
- [Td S27 BIOS record](../history/M9-Td-S27-bios.md) archived.
- [Td S26 records review](../history/M9-Td-S26-record-reconciliation.md) is closed.
- [Td S25 maintenance script migration](../history/M9-Td-S25-maintenance-script-migration.md) is accepted and closed.
- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.
- [Td S23 timestamp governance](../history/M9-Td-S23-build-timestamp.md) is closed.

## M9 T106 S24 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S23 and admitted parallel investigation, extended to PIT0 accounting and IRQ delivery. |
| Objective | Reproduce and explain the intermittent pre-Shell stall and specify one time, counter and IRQ0 design. |
| Non-goals | No production, test, package, configuration or original media changes. |
| Reference Baseline | 6f71205f for P1, 5e4396f9 for P2, 0e29dd33 for P3 |
| Candidate Proposal | [Windows 95 startup](../proposals/m9-win95-startup.md) |
| Files And ABI Surface | Documentation and disposable probes only. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md), [documentation](../rules/DOCUMENT.md). |
| Verification | Compare matched cold starts, guest and device state, controls and documentation gates. P2 exercises both CPU archives and reads current snapshot state. No product regression run for investigation alone. |
| Expected Markers | Disk progress, guest execution and independent successful startup evidence. |
| Asset Needs | Coordinator owns build/t106-s24 with boot and history investigators, private media, probes, job logs and exit records. 10 GiB, 120 min per job, 10 min idle. |
| Reporting Requirements | Evidence, limitations, remedy and verification plan. P3 compares private candidates, file sizes and effective XP differences. |
| Stop Conditions | Preserve original media. Never infer cause from timeout alone. |
| Exit Criteria | Causal findings with controls or explicit unresolved limits, reviewed report, cleanup and verified push. |
| Original Owner Request | 好，验收通过，收口S23，准入S24，采用多agent并行调查Win95偶发启动卡住的问题，先复现并找到确切原因，给我汇报和修复建议，暂不实施。 Follow-up: 你帮我调查。我同意把目标提升为 **统一解决 PIT0 的时间推进、计数读取和中断交付问题** |
| Similar-Issue Sweep | Check both baseline and current boot reports, timer, IRQ, storage and guest waits. |
| Owner Scope Extension | 我要你预研清楚，并且告诉我镜像diff的改动情况，哪些组件/文件/改动规模。 |
