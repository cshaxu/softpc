# Project Status

## Current Work

M9 T103 S4 remains open after [P6 memory and translation decision](../etc/evidence/softpc/m9-t103-s4-throughput.md#p6-memory-and-translation-decision). The owner accepted and [closed S3](../history/M9-T103-S3-mirror-review.md) at 79878b49. T103 remains open.

## M9 T103 S4 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved P6 isolated memory and TLB measurements, conditional implementation and large delivery. |
| Objective | Measure translation and memory traffic. Preserve permissions, page crossing, TLB invalidation and device semantics. |
| Non-goals | No unrelated XP, public ABI, timer cadence, media or shared component changes. No desktop speed claim from isolated loops. |
| Reference Baseline | 405e8e57 cached x86 release, SPC486 production and SPC386 control. |
| Candidate Proposal | [Runtime performance and architecture](../proposals/m9-runtime-performance-investigation.md). |
| Files And ABI Surface | Private memory and TLB trials, scoped build settings and CPU profile controls. Preserve the executor as sole consumer. |
| Applicable Rules | Execution, architecture, coding and documentation rules, current system architecture and source layout. |
| Verification | Full cached build, repeat and stale rejection, all units, integrations and checks, both publications, commit and push. |
| Expected Markers | Completed operations, elapsed time, CPU cost, observed spread and explicit measurement limits. |
| Asset Needs | S4 owns build/t103-s4 with delivery.json and per-stage logs. 2 GiB, one hour, 15 minutes without progress. Preserve INIs, snapshots and guest media. |
| Reporting Requirements | Rank measured opportunities separately from hypotheses and give validation requirements. |
| Stop Conditions | Discard invalid measurements and isolate failed candidates. |
| Exit Criteria | Verify cross-page word access, full regression and matching artifacts. Keep S4 and T103 open. |
| Original Owner Request | 好，收口S3，保持T103开放。接下来S4，我要你开始做性能优化调查，看看怎样可以让我们虚拟机跑得更快。赞，请你作为P1修复+大五件套。非常好！我测了没问题，你继续下一个性能优化 好，批准P4，重新精简P3的架构，保持性能收益，实测对比圈复杂度、代码行数和性能变化，老规矩大五件套。 好，批准P5。先隔离实测验证，确认有收益并且不影响正确性后实施，保持架构统一、代码极简、圈复杂度最低，老规矩大五件套。 好，批准P6，调查内存访问、地址转换和TLB热路径。先隔离实测，确认有收益且不影响正确性后实施，保持架构统一、代码极简、圈复杂度最低，老规矩大五件套。 |
| Similar-Issue Sweep | Compare register, memory and video activity and account for idle versus running time. |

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
