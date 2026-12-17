# Project Status

## Current Work

M9 T106 S27 P6 reports [qualification results](../etc/evidence/softpc/m9-t106-s27-qualification.md) for owner review. T106 remains open.

## Current Technical Baseline

[S21](../history/M9-T106-S21-debug-transfers.md) accepted at 9f4d22cd.
[S22](../history/M9-T106-S22-guest-profile.md) accepted at 7eed3f51.
[S23](../history/M9-T106-S23-guest-throughput.md) accepted at 6f71205f.
[S24](../history/M9-T106-S24-pit.md) accepted at 7b8b7384.
[S25](../history/M9-T106-S25-pit.md) accepted at 97253c2f.
[S26](../history/M9-T106-S26-me.md) accepted and closed through 3762a972.

Shared components remain frozen. XP inventory at S24 was 640 sites and 4025 lines. S25 P1 had 653 sites and 4095 lines. P2 has 652 sites and 4089 lines.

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

## M9 T106 S27 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S26 and approved S27 P1 through P6. |
| Objective | Reduce measured qualification cost while preserving all checks. |
| Non-goals | No runtime, mirror, guest, configuration or public ABI changes. |
| Reference Baseline | 2a9a5b39 |
| Candidate Proposal | [Qualification cost](../proposals/m9-qualification-cost.md) |
| Files And ABI Surface | Build and verification tools, Types layout tests, documentation only. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md), [documentation](../rules/DOCUMENT.md). |
| Verification | Compare cold and cached work, positive and negative cases, final large five. |
| Expected Markers | Complete inventory, fresh published EXE, equal test names and passing checks. |
| Asset Needs | Coordinator owns build/t106-s27 including per-job logs and exit files. 5 GiB, 60 min per job, 10 min idle. |
| Reporting Requirements | Timings, limits, coverage, seven-area review and remote identity. |
| Stop Conditions | Stop affected trial on fixture collision, media risk or unproven equivalence. |
| Exit Criteria | Retain measured improvements only, review and deliver full qualification. |
| Original Owner Request | 好 批准执行s27 |
| Similar-Issue Sweep | Inspect repeated verifier scans, subprocesses, dependency work and serial fixtures. |
