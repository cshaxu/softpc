# Project Status

## Current Work

M9 Td S32 governs qualification. T106 S32 is suspended.
Open task awaiting owner: T106.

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

Shared components are frozen again after the authorized S31 test work. XP inventory at S24 was 640 sites and 4025 lines. S25 P1 had 653 sites and 4095 lines. S25 P2 had 652 sites and 4089 lines. S29 P3 has 650 sites and 4086 lines.

[S31](../history/M9-T106-S31-unit-ownership.md) accepted and closed at 019bbd31.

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

## M9 Td S32 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Governance |
| Admission And Approval | Owner authorized temporary suspension of T106 S32, separate rules and immediate resumption. |
| Objective | Record the approved entry, test and gate rules. |
| Non-goals | No implementation, package or test edits. |
| Reference Baseline | T106 S32 P1 technical delivery. |
| Candidate Proposal | [Qualification rules](../proposals/delivery-rules.md) |
| Files And ABI Surface | Three rules and lifecycle records only. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [documentation](../rules/DOCUMENT.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md). |
| Verification | Documentation governance, links, rule cross-check and staged diff. |
| Expected Markers | One authority per topic and matching executable scopes. |
| Asset Needs | No new artifacts. |
| Reporting Requirements | Report scope, commit and resumption. |
| Stop Conditions | Stop on conflicting rules or failed checks. |
| Exit Criteria | Commit and push rules, restore T106 S32 for acceptance. |
| Original Owner Request | 做完以后还要把这个测试/门禁规则写入对应的执行/架构/代码规范。授权，规范单独交付后恢复 S32 待验收。 |
| Similar-Issue Sweep | Check all tier names, entry boundaries, coverage and Git authority. |
