# Project Status

## Current Work

M9 T106 S22 P1 awaits owner acceptance. T106 remains open.

## Current Technical Baseline

[S21](../history/M9-T106-S21-debug-transfers.md) accepted at 9f4d22cd.
[S22 results](../etc/evidence/softpc/m9-t106-s22-guest-profile.md) cover measurement only.
Shared components stay frozen. XP inventory 630 sites and 3994 lines.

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

## M9 T106 S22 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S21 and admitted parallel measurement only. |
| Objective | Attribute time in Windows 95 and Me startup, file copies, folder opening and repaint. |
| Non-goals | No production changes, publication, guest source writes, user input capture or desktop automation. |
| Reference Baseline | 9f4d22cd |
| Candidate Proposal | [Profile Windows workloads](../proposals/m9-guest-profile.md) |
| Files And ABI Surface | Documentation and disposable probes only. No ABI changes. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md), [documentation](../rules/DOCUMENT.md). |
| Verification | Repeat timed workloads with checked guest milestones, separate diagnostic samples and review documentation gates. |
| Expected Markers | Per-system results, variability, coverage limits and bottleneck ranking. |
| Asset Needs | Coordinator owns build/t106-s22, private images, guest probes, captures, logs and exit files. 8 GiB, 60 min per job, 10 min idle. |
| Reporting Requirements | Real guest times, hot paths, confidence and proposed next experiments. |
| Stop Conditions | Exclude incomplete operations and interrupted trials. Keep user media untouched. |
| Exit Criteria | Evidence reviewed, documentation checks, clean residue and remote verification. |
| Original Owner Request | 好，验收通过，收口S21，准入S22，采用多agent并行调查Windows 95和ME真实使用场景的性能瓶颈，先实测分析，给我完整汇报和优化建议，暂不实施。 |
| Similar-Issue Sweep | Distinguish guest CPU, address translation, disk, graphics, host and fixed waits. |
