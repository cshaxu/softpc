# Project Status

## Current Work

M9 T106 S7 follows the [S6 closure](../history/M9-T106-S6-alignment.md).

## M9 T106 S7 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner closed S6 and admitted shared XP mirror review and repair. |
| Objective | Verify interrupt consumption 15/17 and graphics blink 72, evaluate DSP comments 78 and service placement 79. |
| Non-goals | No other groups, peer changes, new callbacks, host synchronization or second palette state. |
| Reference Baseline | SoftPC cdfd43b8, read-only NTVDM64 56c9e1b16 and XP SP1 a2f6d7c93. |
| Candidate Proposal | [Peer review](../proposals/m9-peer-mirror-review.md) with owner scope above. |
| Files And ABI Surface | c_main.c, ica.c for reproduced cascade loss, nt_graph.c, nt_sbdsp.c review, IRQ and VGA tests, mirror digests. No ABI or archive change. |
| Applicable Rules | Execution, coding, architecture and documentation. |
| Verification | Actual CCPU and VGA guest fixtures on both CPUs, DSP lifecycle, XP accounting and full cached build with all tests. |
| Expected Markers | Exactly one delivery per queued request, RGB by attribute bit, stable DSP service. |
| Asset Needs | Executor owns build/t106-s7, 1 GiB, one hour per job, ten minutes without progress, named logs and exits. |
| Reporting Requirements | XP and peer coordinates, controls, six review dimensions, releases and limitations. |
| Stop Conditions | Withhold any functional patch without reproduction and any DSP cleanup increasing XP differences. |
| Exit Criteria | Classify each group by evidence, verify, publish, commit and push for owner review. |
| Original Owner Request | 收口S6准入S7，按照以下方案审计和整改。请在 SoftPC 当前任务体系中准入一轮与 NTVDM64 的 XP 原始镜像差异收敛审计及整改。 |
| Similar-Issue Sweep | Check PIC reassertion, VGA state writers and archive, DSP callers and return paths. |

## Current Technical Baseline

S6 closed at cdfd43b8 with 627 effective XP sites and 3988 lines.
[S7 P1 audit](../etc/evidence/softpc/m9-t106-s7-delivery.md) records the
two interrupt failures, controller-bit decision, DSP controls and 631
effective XP sites with 3994 changed lines.

## Delivery

S7 P1 passed two cached x86 builds, the stale executable control, 185
unit tests, 17 checks and 15 integrations. Both releases match. S7
remains open for owner review.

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
