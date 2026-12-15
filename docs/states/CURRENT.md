# Project Status

## Current Work

M9 Td S28 sets the production reachability standard.

## M9 Td S28 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Governance |
| Admission And Approval | Owner closed T104 and directed the production-only review. |
| Objective | Align mirror retention and test scope with product entry points. |
| Non-goals | No runtime changes or peer writes. |
| Reference Baseline | 5482705d |
| Candidate Proposal | [Production mirror](../proposals/m9-production-mirror.md) |
| Files And ABI Surface | Coding rules and T104 records only. |
| Applicable Rules | Execution and documentation. |
| Verification | Documentation gate and full x86 regression. |
| Expected Markers | Registration alone cannot justify a change. |
| Asset Needs | Executor owns build/td28 for logs, exit and staging, 1 GiB, one hour, 15 minutes idle. |
| Reporting Requirements | Record baseline and qualification. |
| Stop Conditions | Unclear ABI or ownership. |
| Exit Criteria | Review, verify, publish, commit and push. |
| Original Owner Request | 撤回这项决定 采用ntvdm64的口径 没有生产接入的代码统一恢复xp原样 |
| Similar-Issue Sweep | Both templates and retained physical sources. |

## Current Technical Baseline

T104 closed at 5482705d. XP effective baseline 818 sites and 4952 lines.

## Recent M9 Closures

| Task | Closure |
| --- | --- |
| T104 | [Completion audit](../history/M9-T104-completion-audit.md) |
| T103 | [Completion audit](../history/M9-T103-completion-audit.md) through S4 P7 at 39dd22cd. |
| T102 | [Completion audit](../history/M9-T102-completion-audit.md) through S4 P155 at d4a32426. |
| T101 | [Completion audit](../history/M9-T101-completion-audit.md) through S16 at a4783b2b. |
| T100 | [Completion audit](../history/M9-T100-completion-audit.md) through P58 at 9c90597b. |

## Recent Governance

- [Td S26 records review](../history/M9-Td-S26-record-reconciliation.md) is closed.
- [Td S25 maintenance script migration](../history/M9-Td-S25-maintenance-script-migration.md) is accepted and closed.
- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.
- [Td S23 timestamp governance](../history/M9-Td-S23-build-timestamp.md) is closed.

Td S28 P1 verified the rule against both mirror representations.
No source or test change. Repeat cached x86 build and stale timestamp
control passed. Sandbox link creation failed and three tests timed out.
Normal permissions passed cleanup and two timed cases. Moving the
interrupted sample out of the boundary fixture fixed the last rerun.
185 units, 17 checks and 15 integrations passed. Both publications
match 15b82248ff32e290d259e3ce216651f12fb6eb2fe692be1ff36be409d0afe1d8.
