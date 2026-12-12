# Project Status

## Current Work

M9 T101 reduces differences against pinned XP SP1. S1 is [closed](../history/M9-T101-S1-x86.md).
S2 delivered through b0fabf53. Owner admits [S3](../proposals/m9-x86-xp-reduction.md)
and delegates closure after full qualification. Td S25 awaits acceptance.

## M9 T101 S3 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner admits S3 in the main tree and authorizes its closure. |
| Objective | Restore all audited neutral XP differences without changing functionality or performance. |
| Non-goals | Preserve functional fixes, performance paths, wire formats, generated storage and unrelated changes. |
| Reference Baseline | b0fabf53 and pinned XP SP1 a2f6d7c93aa4f11efc51147566d5961c59a8ef89. |
| Candidate Proposal | [XP reduction](../proposals/m9-x86-xp-reduction.md) |
| Files And ABI Surface | Selected mirror, Compat declarations and archive codecs, tests and manifest. |
| Applicable Rules | Execution, coding, architecture, documentation and source research. x86 only. |
| Verification | Each round full cached x86 builds, timestamp controls, publish, all units and gates, commit and push. All background and native integrations for closure. |
| Expected Markers | Enabled U0 and changed lines shrink. DMA, queue, video, sound and CPU profiles pass. |
| Asset Needs | S3 owns build/t101-s3, publish-transaction and uses prior t101-s2 audit as input. Hidden jobs with log and exit files, 4 GiB, two hours, 15 minutes idle. Preserve unrelated scratch. |
| Reporting Requirements | Per-round XP deltas, tests, artifact link and hash, commits and push. |
| Stop Conditions | Unexplained behavior or performance change, XP growth or unrelated modifications to affected files. |
| Exit Criteria | All candidates resolved, regression and delivery verified, independent review and S closure. |
| Original Owner Request | 真实的功能和性能的优化先不要动。然后呢，你把其他的不影响性能和功能的部分撤回的点位，全部能撤回的都撤回，准入一个S任务来执行。做完每一轮呢，提交呢，做一个小五件套，全部做完以后，S任务收口做个大五件套，自行设定目标开始。 |
| Similar-Issue Sweep | Reconcile all 3036 enabled blocks with callers, private state, compiler and ABI requirements. |

## Current Technical Baseline

S3 P3 delivered 109 differing paths +4816/-5884, 3031 U0 and 2713 U3.
The prior [S2 ledger](../etc/evidence/softpc/m9-t101-s2-dir.tsv) covers 476 paths,
110 different in enabled x86 branch bodies, +5156/-5886 in 3036 U0
and 2715 U3 hunks. Exclude inactive XP bodies, #error and #line.
The x86 machine uses
the XP GDP block and direct C-VID offsets. The published target remains
softpc32.exe.

## Recent M9 Closures

| Task | Closure |
| --- | --- |
| T100 | [Completion audit](../history/M9-T100-completion-audit.md) through P58 at 9c90597b. |
| T99 | [Completion audit](../history/M9-T99-completion-audit.md). |
| T98 | [Completion audit](../history/M9-T98-completion-audit.md). |

## Recent Governance

- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.
- [Td S23 timestamp governance](../history/M9-Td-S23-build-timestamp.md) is closed.
- Td S25 script migration is verified, awaiting owner acceptance; see Queue.
