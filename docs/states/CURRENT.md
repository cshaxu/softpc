# Project Status

## Current Work

M9 T106 S21 P1 delivered for owner acceptance. T106 remains open.

## Current Technical Baseline

[S21 qualification](../etc/evidence/softpc/m9-t106-s21-transfers.md)
covers four debugger commands, all 223 cases and both x86 publications.
Shared packages frozen again. XP inventory 630 sites and 3994 lines.
[S20](../history/M9-T106-S20-contract-review.md) accepted at bcd7598a.
Remaining proposals await separate admission.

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

## M9 T106 S21 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S20 and admitted the queued debugger proposal with parallel execution. |
| Objective | Reduce paused executor round trips for XD, XC, XM and XF with measured evidence. |
| Non-goals | No mirror, template, other applications, guest tuning, raw memory shortcuts or new executor. |
| Reference Baseline | bcd7598a |
| Candidate Proposal | [Debugger transfers](../proposals/m9-debug-transfers.md) |
| Files And ABI Surface | x86-debug copied protocol and commands, SoftPC Machine adapter, matching tests and manifests. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md), [documentation](../rules/DOCUMENT.md), [debugger](../design/UI.md#debugger). |
| Verification | Compare baseline and candidate on the paused executor, verify order, boundaries, failure and lease semantics, large five. |
| Expected Markers | Fewer crossings, equivalent commands, all registered cases and both x86 publications. |
| Asset Needs | Coordinator owns build/t106-s21 probes, logs and exit records. 1 GiB, 20 min per job, 5 min idle. |
| Reporting Requirements | Timing, request counts, complexity, coupling, test coverage, release identities. |
| Stop Conditions | Reject candidates changing successful prefixes, bus order or without demonstrated benefit. |
| Exit Criteria | Verified delivery, clean residue, push and remote confirmation. |
| Original Owner Request | 收口S20，准入S21，自行安排多agent高效执行。 |
| Similar-Issue Sweep | Review linear byte loops, XS, ordinary block reads and real-mode command isolation. |
