# Project Status

## Current Work

M9 T101 S9 is verified through P1 and awaits acceptance. T101 remains open.
S1 through [S8](../history/M9-T101-S8-point-controls.md) are closed.
Td S25 awaits acceptance.

## M9 T101 S9 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner closed S8 and admitted S9. |
| Objective | Reproduce and minimally fix the S_2729 odd-destination video copy count. |
| Non-goals | No change to XP originals, renderer, peer, dispatch, media or INI. |
| Reference Baseline | S8 P2 at 01e07bd8 and fixed XP SP1. |
| Candidate Proposal | [S9 count](../proposals/m9-x86-xp-reduction.md#s9-backward-copy-count) |
| Files And ABI Surface | Adapted sevid020, rule fixture, hashes, comparison records and x86 EXE. |
| Applicable Rules | Execution, architecture, coding, documentation, source research and template comparison. |
| Verification | Pre-fix negative control, full plane checks, full cached x86 twice, stale stamp rejection, publication, units and checks. |
| Expected Markers | Exact count at either parity and no writes for zero. |
| Asset Needs | S9 owns build/t101-s9 and publish-transaction. Background jobs with logs and exit files, 2 GiB, one hour, 15 minutes idle. |
| Reporting Requirements | Cause, XP and peer deltas, tests, publication and push. |
| Stop Conditions | Overlap, unrelated edits or unexplained regression. |
| Exit Criteria | Reviewed minimal fix and small five pushed. |
| Original Owner Request | 好，收口S8，准入S9，调查并极简修复 S_2729 反向显存复制的奇地址计数错误，老规矩小五件套。 |
| Similar-Issue Sweep | CHAIN2 Copy loops, RAM and video branches, byte, word and DWORD callers. |

## Current Technical Baseline

[S9 P1](../proposals/m9-x86-xp-reduction.md#s9-backward-copy-count)
published x86 softpc32.exe and passed 182 units and 16 checks. Keep the 442 ordinary
paths of the [S7 directory ledger](../etc/evidence/softpc/m9-t101-s7-dir.tsv)
and [roles](../etc/evidence/softpc/m9-t101-s7-sites.tsv), excluding the
34 expanded rule rows. Add the complete [template union](../etc/evidence/softpc/m9-t101-s9-templates.tsv)
once. With the checkout list removed, 480 paths, 89 different, +3555/-3745 in 909 U0 and 618 U3.
Only ordinary mirror paths exclude inactive bodies, #error and #line.
The [comparison rules](../../tools/mvdm-templates/README.md#comparison)
preserve all template bytes.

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
