# Project Status

## Current Work

M9 T106 S5 restores the two CHAIN2 terminal calls after [S4](../history/M9-T106-S4-sb.md).

## M9 T106 S5 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner closed S4 and admitted S5. Follow-up approved direct restoration and waived comparative performance experiments. |
| Objective | Restore XP L21_69if_d then L21_1if_d using the local original templates. |
| Non-goals | No four-way guest timing or instrumentation, bulk admission, frame, tail, renderer or peer edits. |
| Reference Baseline | f35860f8 and fixed XP SP1 a2f6d7c93. NTVDM64 a90eb67ab is read-only context. |
| Candidate Proposal | Owner request following [peer review](../proposals/m9-peer-mirror-review.md). |
| Files And ABI Surface | Two new C-VID templates, current output hashes, obsolete goto check and x86 publications. No ABI change. |
| Applicable Rules | Execution, architecture, coding and documentation. |
| Verification | Compare XP calls and peer templates. Owner specified “只要跑小五件套。” Run cached x86 builds, stale control, CHAIN2 on both CPUs, checks and units. Skip integration. |
| Expected Markers | Two fewer XP sites and six fewer changed lines. No other generated changes. |
| Asset Needs | Executor owns build/t106-s5, 1 GiB, one hour per job, ten minutes without progress, named logs and exit files. |
| Reporting Requirements | Report template differences, code impact, regression and publications. |
| Stop Conditions | Stop release on semantic regression or unintended generated changes. |
| Exit Criteria | Publish, commit, push and leave S5 open for review. |
| Original Owner Request | 收口s4 准入s5。请在 SoftPC 当前任务体系中准入 CHAIN2 两处显存写入优化的独立复核及 XP 原版恢复任务。那我们就不用再重新复核了，请你直接恢复XP原版代码，使得它和XP NTVDM64保持一致即可。 |
| Similar-Issue Sweep | Review both tail targets, remaining goto requirements, scalar marker and bulk dispatch checks. |

## Delivery

S5 P1 is ready for owner review. Both CPU profiles passed the CHAIN2
fixture. Full cached x86 builds, 185 units and 17 checks passed.
Both publications match. Integration was omitted by owner request.
S5 and T106 remain open.

## Current Technical Baseline

S4 closed through f35860f8 with 630 effective XP sites and 3996 lines.
[S5 CHAIN2 restoration](../etc/evidence/softpc/m9-t106-s5-chain2.md)
reduces the total to 628 sites and 3990 lines.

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
