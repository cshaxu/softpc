# Project Status

## Current Work

M9 T106 S26 P1 reports [Windows Me timing attribution](../etc/evidence/softpc/m9-t106-s26-me.md) for owner review. T106 remains open.

## Current Technical Baseline

[S21](../history/M9-T106-S21-debug-transfers.md) accepted at 9f4d22cd.
[S22](../history/M9-T106-S22-guest-profile.md) accepted at 7eed3f51.
[S23](../history/M9-T106-S23-guest-throughput.md) accepted at 6f71205f.
[S24](../history/M9-T106-S24-pit.md) accepted at 7b8b7384.
[S25](../history/M9-T106-S25-pit.md) accepted at 97253c2f. Shared components remain frozen. XP inventory at S24 was 640 sites and 4025 lines. S25 P1 had 653 sites and 4095 lines. P2 has 652 sites and 4089 lines.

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

## M9 T106 S26 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S25 and admitted parallel read-only investigation. |
| Objective | Attribute Me timing variation and test for a P2 regression. |
| Non-goals | No tracked code, package, user media, configuration or system setting changes. |
| Reference Baseline | 1e872249 and 97253c2f |
| Candidate Proposal | [Me timing](../proposals/m9-win95-startup.md) |
| Files And ABI Surface | Documentation and disposable measurement fixtures only. No ABI change. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md), [documentation](../rules/DOCUMENT.md). |
| Verification | Crossed and repeated runs, independent timer and workload reviews, documentation gates. No product regression or release in this investigation. |
| Expected Markers | Shell, verified copy, list readiness, redraw and completion. |
| Asset Needs | Coordinator owns build/t106-s26 with disposable images, links, job logs and exit files. 6 GiB, 120 min per job, 10 min idle. |
| Reporting Requirements | Results by version and host placement, counterevidence, remaining uncertainty. |
| Stop Conditions | Stop a trial on any risk to original media or ambiguous identity. |
| Exit Criteria | Explain observations and limits with controlled comparisons, review, clean up and verify record. |
| Original Owner Request | 好，收口S25，准入S26，采用多agent并行调查Windows Me的性能波动，确认S25 P2是否真的引入了性能退化，找到确切原因，先只读调查，暂不实施。 |
| Similar-Issue Sweep | Check S22 and S23 evidence, test harness overhead and thread placement. |
