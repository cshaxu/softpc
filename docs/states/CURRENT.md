# Project Status

## Current Work

M9 T103 S3 is ready for owner acceptance. The owner accepted and [closed S2](../history/M9-T103-S2-test-tools.md) at e127f509.

## M9 T103 S3 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner admitted autonomous ordered three-way comparison and delivery. |
| Objective | Review only jointly compiled conditional paths including comments. Skip clean pairs. Decide which overlapping changes to keep, unify, retire or port in either direction. |
| Non-goals | No implementation changes, peer writes, profiling or new build dependencies. |
| Reference Baseline | SoftPC e127f509, NTVDM64 911444610 refreshed at 97da7e86e, fixed XP SP1 a2f6d7c93aa4f11efc51147566d5961c59a8ef89. |
| Candidate Proposal | [Runtime performance and architecture](../proposals/m9-runtime-performance-investigation.md). |
| Files And ABI Surface | softpc.new and mvdm-templates. Preserve both implementations and ABIs. |
| Applicable Rules | Execution, architecture, coding and documentation rules, current system architecture and source layout. |
| Verification | Full cached build, repeat and timestamp rejection, both publications, all units and checks each P, all integrations every tenth P and final remainder. Commit and push each P. |
| Expected Markers | Frozen hashes, XP coordinates, dispositions and qualification evidence. |
| Asset Needs | S3 executor owns build/t103-s3 until final reconciliation and build/t103-s3-run per round. 4 GiB, two hours per round, 15 minutes without progress. Preserve media, INIs and snapshots. |
| Reporting Requirements | Ten changed paths per round in SoftPC order with final remainder. Report both, SoftPC only and NTVDM64 only, actions and qualification. |
| Stop Conditions | Resolve failed gates, isolate peer drift, keep unrelated changes out. |
| Exit Criteria | Every shared path accounted for, all differences reviewed, final large delivery verified. |
| Original Owner Request | 收口S2、准入S3，审计本项目和NTVDM64的softpc.new 和 mvdm-templates 的重合部分的diff，找出双方修复是否值得统一、消除、恢复或引入。以本项目的dir文件顺序执行审计和整理；自行设定目标连续执行，每一轮（10个文件）给我一次对比汇报和处理结果；每一轮跑小五件套，每10轮跑大五件套） |
| Similar-Issue Sweep | Trace adjacent declarations, equivalent edits at different positions, callers, device tests and host boundaries. |

S3 progress through P9 covers 85/85 changed pairs in the [comparison record](../etc/evidence/softpc/m9-t103-s3-batches.md).

## Current Technical Baseline

The [T102 completion audit](../history/M9-T102-completion-audit.md) records
the x86 release, both CPU profiles and the final Mode 13h correction.
The [XP ledger](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-155-mode-13h-pitch)
has 818 effective U0 sites and 4952 lines in 84 paths. Preserve the
existing projection and the single-owner architecture. See the
[ordered S1 ledger](../etc/evidence/softpc/m9-t103-s1-files.tsv).

S1 review progress through [P15](../etc/evidence/softpc/m9-t103-s1-batches.md) covers 134/134 files plus one new test header. All 15 batches qualified. [Final reconciliation](../etc/evidence/softpc/m9-t103-s1-batches.md#final-reconciliation-against-6bee2520) records production and test CCN, code size and ownership changes.

S2 review progress through [P11](../etc/evidence/softpc/m9-t103-s2-batches.md#p11) covers 109/109 [paths](../etc/evidence/softpc/m9-t103-s2-files.tsv) and one new fixture helper. All 11 batches qualified. See [final reconciliation](../etc/evidence/softpc/m9-t103-s2-batches.md#reconciliation-against-f876d165).

## Recent M9 Closures

| Task | Closure |
| --- | --- |
| T102 | [Completion audit](../history/M9-T102-completion-audit.md) through S4 P155 at d4a32426. |
| T101 | [Completion audit](../history/M9-T101-completion-audit.md) through S16 at a4783b2b. |
| T100 | [Completion audit](../history/M9-T100-completion-audit.md) through P58 at 9c90597b. |

## Recent Governance

- [Td S26 records review](../history/M9-Td-S26-record-reconciliation.md) is closed.
- [Td S25 maintenance script migration](../history/M9-Td-S25-maintenance-script-migration.md) is accepted and closed.
- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.
- [Td S23 timestamp governance](../history/M9-Td-S23-build-timestamp.md) is closed.
