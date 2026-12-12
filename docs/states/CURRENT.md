# Project Status

## Current Work

M9 T101 S11 is active. T101 remains open.
S1 through [S10](../history/M9-T101-S10-point-review.md) are closed.
Td S25 awaits acceptance.

## M9 T101 S11 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner ordered consecutive execution through S16 with review at each handoff. |
| Objective | CPU profiles, ABI declarations, debugger, host calls and GCC acceptance. |
| Non-goals | No unrelated changes, peer or upstream edits, media or INI changes. |
| Reference Baseline | S10 at e19ec673, S9 frozen IDs and pinned XP SP1. |
| Candidate Proposal | [Sequence and convergence](../proposals/m9-x86-xp-reduction.md#s10-through-s16) |
| Files And ABI Surface | CPU and port boundaries, corresponding tests, evidence and x86 release. |
| Applicable Rules | Execution, architecture, coding, documentation, source research and template comparison. |
| Verification | Per-point review, isolated controls, full cached x86 twice, timestamp rejection, publication, unit and checks. |
| Expected Markers | Account for 160 original U0 points and 415 lines. Preserve proven functionality and performance. |
| Asset Needs | S11 owns build/t101-s11 and publish-transaction. Logged jobs with exit files, 4 GiB, four hours, 15 minutes idle. |
| Reporting Requirements | XP and peer deltas, tests, limitations, paths and push. |
| Stop Conditions | Conflicting edits, unexplained regression or unresolved destructive change. |
| Exit Criteria | Reviewed point dispositions and pushed small five. |
| Original Owner Request | 好，请你更新t任务proposal的s任务序列，然后依次执行。自行设定目标持续执行到S16 |
| Similar-Issue Sweep | cpu abi debug host format across the frozen directory and template ledger. |

## Current Technical Baseline

S11 x86 release. Use the [S7 ordinary ledger](../etc/evidence/softpc/m9-t101-s7-dir.tsv)
with [S10 dispositions](../etc/evidence/softpc/m9-t101-s10-controls.tsv)
and the [S9 template union](../etc/evidence/softpc/m9-t101-s9-templates.tsv).
Count enabled ordinary bodies and all template bytes once, excluding expanded C.
480 paths, 89 different, +3552/-3747 in 909 U0 and 618 U3.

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
