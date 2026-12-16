# Project Status

## Current Work

M9 T106 S1 compares the standalone and NTVDM64 mirrors.

## M9 T106 S1 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | New |
| Admission And Approval | Owner admitted T106 for investigation. |
| Objective | Identify supported XP restorations, performance and functional imports. |
| Non-goals | No code, build, publication, configuration, media or peer edits. |
| Reference Baseline | SoftPC 540adadc, NTVDM64 4ea64aacf working tree and XP SP1 a2f6d7c93. |
| Candidate Proposal | [Peer mirror review](../proposals/m9-peer-mirror-review.md) |
| Files And ABI Surface | Documentation only. Inspect physical mirrors and template inputs. |
| Applicable Rules | Execution and documentation governance. |
| Verification | Check path identities, shared arms, template and renderer identity, production callers, peer evidence and documentation gate. No runnable change. |
| Expected Markers | Account for all 479 baseline inputs and any new intersection. |
| Asset Needs | In-memory comparisons, no disposable files or external build inputs. |
| Reporting Requirements | State limits of peer evidence and classify candidates by local receiver. |
| Stop Conditions | Flag any untraceable baseline or moving source input before drawing conclusions. |
| Exit Criteria | Deliver reviewed findings and leave T106 open for owner decision. |
| Original Owner Request | 请你准入T106，调查一下你和NTVDM64之间镜像代码部分的差异。然后看看这些差异是否在对方那边已经有可以是直接消除的证据，或者有明确的性能优化值得你从对方导入的，或者有明确的这个功能改进是值得引入的。 |
| Similar-Issue Sweep | Trace corresponding RAM, DMA, display and device dispatch in both trees. |

[S1 findings](../etc/evidence/softpc/m9-t106-s1-mirror.md) are ready for review.

## Current Technical Baseline

T105 closed through S6 P1 at 73415699. Effective XP baseline 622 sites and 3901 lines.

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

- [Td S28](../history/M9-Td-S28-production.md) accepted and closed.

- [Td S26 records review](../history/M9-Td-S26-record-reconciliation.md) is closed.
- [Td S25 maintenance script migration](../history/M9-Td-S25-maintenance-script-migration.md) is accepted and closed.
- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.
- [Td S23 timestamp governance](../history/M9-Td-S23-build-timestamp.md) is closed.
