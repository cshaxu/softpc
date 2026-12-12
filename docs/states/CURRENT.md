# Project Status

## Current Work

M9 T101 S4 P3 is verified and awaits owner acceptance. T101 remains open. S1 through S3 are closed. Td S25 awaits acceptance.

## M9 T101 S4 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved the five audited mirror files and a separate P3 with large five. |
| Objective | Implement the audited neutral reductions and update enabled XP counts and roles. |
| Non-goals | No functional or performance rollback, NTVDM64 or shared changes. |
| Reference Baseline | 6486ed36 and XP SP1 a2f6d7c93aa4f11efc51147566d5961c59a8ef89. |
| Candidate Proposal | [XP reduction](../proposals/m9-x86-xp-reduction.md) |
| Files And ABI Surface | gfx_updt, fdisk, fla, cmos, timer and indexed ledgers. No ABI change. |
| Applicable Rules | Execution, architecture, coding, documentation and source research. x86 only. |
| Verification | Validate all paths and enabled U0 totals, full cached build, stamp control, publish, all units and gates per delivery, full integration for final verification. |
| Expected Markers | Unique classification of each active diff. Decreased XP delta with no new product behavior. |
| Asset Needs | S4 owns build/t101-s4 and publish-transaction. Hidden jobs with log and exit records. 4 GiB, two hours, 15 minutes idle. |
| Reporting Requirements | Roles, retained reasons, per-round XP line and site deltas, tests, package and pushed commits. |
| Stop Conditions | Unexplained regression, divergent baseline or conflicting edits. |
| Exit Criteria | Every file accounted for and every neutral repair verified and pushed for owner review. |
| Original Owner Request | 批准实施 加p提交 大五件套 |
| Similar-Issue Sweep | Verify both host scroll callbacks, array extents and dense ID tables. Reconcile P2 and rerun checkpoint, VGA and device tests. |

## Current Technical Baseline

[S4 P3](../proposals/m9-x86-xp-reduction.md#s4-p3-scroll-and-device-snapshots) published
softpc32.exe for x86 only. All 212 cases passed. The
[directory ledger](../etc/evidence/softpc/m9-t101-s4-dir.tsv) covers
476 paths, 109 different, +4571/-5780 in 2991 U0 and 2706 U3 blocks.
The [purpose ledger](../etc/evidence/softpc/m9-t101-s4-sites.tsv) assigns
each enabled block one primary role. Exclude inactive bodies, #error
and #line. Keep direct XP GDP offsets and invocation-owned C-VID storage.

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
