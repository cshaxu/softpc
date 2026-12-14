# Project Status

## Current Work

M9 T104 S6 P1 shared Lib unit coverage is verified and awaiting owner review.

## M9 T104 S6 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Owner-Reopen |
| Admission And Approval | Owner explicitly reopens T104 for independent peer unit cases missing after S5. |
| Objective | Cover right Control, frame dimensions, failed allocation recovery and invalid Window options. |
| Non-goals | No synchronous freeze, production edits, release or sibling changes. |
| Reference Baseline | dae0d50a and read-only NTVDM64 75b18dc47. |
| Candidate Proposal | [Shared Lib regressions](../proposals/m9-shared-component-simplification.md#s6-shared-lib-unit-coverage) |
| Files And ABI Surface | Three existing test/lib units and their manifest. No ABI change. |
| Applicable Rules | Execution, documentation, architecture and coding rules, system architecture and source layout. |
| Verification | Build the three x86 unit targets, run focused tests, full units and checks. |
| Expected Markers | Current tests pass with all added observations and manifest verification. |
| Asset Needs | build/t104-s6 logs and exit status only, 30 minutes maximum, 10 minutes without progress. |
| Reporting Requirements | Report coverage, changed lines and separate scalar policy findings. |
| Stop Conditions | Investigate any behavioral discrepancy before changing scope. |
| Exit Criteria | Verify three test owners with no runtime changes. |
| Original Owner Request | 同意，请你正确引入我们单元测试。同步冻结这个待会再说。重开T104，准入新S。 |
| Similar-Issue Sweep | Compare peer-only cases in the four shared Lib subtrees, excluding path-only changes and freeze. |

P1 extends three existing C tests (+13/-2) and refreshes the test manifest.
Windows x86 passed three repetitions per target, 185 units and 17 checks.
The cleanup selftest needed a rerun outside the sandbox for directory links.
The scalar audit found two direct uintptr_t casts in types_interface.h.
No production or package change.

## Current Technical Baseline

T104 qualified the Windows x86 release at a18ee906 across all four shared components.
The [XP ledger](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-155-mode-13h-pitch)
remains at 818 effective sites and 4952 lines in 84 paths.

## Recent M9 Closures

| Task | Closure |
| --- | --- |
| T104 | [Completion audit](../history/M9-T104-completion-audit.md) through S5 P2 at a18ee906. |
| T103 | [Completion audit](../history/M9-T103-completion-audit.md) through S4 P7 at 39dd22cd. |
| T102 | [Completion audit](../history/M9-T102-completion-audit.md) through S4 P155 at d4a32426. |
| T101 | [Completion audit](../history/M9-T101-completion-audit.md) through S16 at a4783b2b. |
| T100 | [Completion audit](../history/M9-T100-completion-audit.md) through P58 at 9c90597b. |

## Recent Governance

- [Td S26 records review](../history/M9-Td-S26-record-reconciliation.md) is closed.
- [Td S25 maintenance script migration](../history/M9-Td-S25-maintenance-script-migration.md) is accepted and closed.
- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.
- [Td S23 timestamp governance](../history/M9-Td-S23-build-timestamp.md) is closed.
