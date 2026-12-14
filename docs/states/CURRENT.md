# Project Status

## Current Work

M9 T103 S4 is open with [first measurements](../etc/evidence/softpc/m9-t103-s4-throughput.md). The owner accepted and [closed S3](../history/M9-T103-S3-mirror-review.md) at 79878b49. T103 remains open.

## M9 T103 S4 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner admitted a performance investigation into faster guest execution. |
| Objective | Measure guest throughput and isolate the cost of instruction callbacks and display work. |
| Non-goals | No shipping source, ABI, timing, package or media changes. No desktop performance claim from isolated loops. |
| Reference Baseline | 79878b49 cached x86 release, SPC486 production and SPC386 control. |
| Candidate Proposal | [Runtime performance and architecture](../proposals/m9-runtime-performance-investigation.md). |
| Files And ABI Surface | Observe CCPU, machine and presentation using disposable probes and private links only. |
| Applicable Rules | Execution, architecture, coding and documentation rules, current system architecture and source layout. |
| Verification | Repeat identical guest operations with output checks, compare paired measurements, check documentation and residue. |
| Expected Markers | Completed operations, elapsed time, CPU cost, observed spread and explicit measurement limits. |
| Asset Needs | S4 executor owns build/t103-s4 including run.log and exit.txt, 1 GiB, one hour, 10 minutes without progress. Preserve all user media. |
| Reporting Requirements | Rank measured opportunities separately from hypotheses and give validation requirements. |
| Stop Conditions | Discard invalid measurements and isolate failed candidates. |
| Exit Criteria | Review bounded baseline and candidate results with a recommendation for the next product experiment. |
| Original Owner Request | 好，收口S3，保持T103开放。接下来S4，我要你开始做性能优化调查，看看怎样可以让我们虚拟机跑得更快。 |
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
