# Project Status

## Current Work

M9 T102 S4 is active. The owner accepted and closed
[S3](../history/M9-T102-S3-mirror-reductions.md).

## M9 T102 S4 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner admitted the persistent mirror-convergence goal, iterative P deliveries and automatic continuation. |
| Objective | Re-audit every effective XP mirror difference; restore all unnecessary adaptations and prove the minimum retained implementation. |
| Non-goals | No reference edits, statistical hiding, duplicated implementations, unapproved guest-media changes or new feature scope. |
| Reference Baseline | c360b92f; XP SP1 a2f6d7c93aa4f11efc51147566d5961c59a8ef89; accepted S3 projection, x86 SPC386/SPC486. |
| Candidate Proposal | [Mirror convergence](../proposals/m9-xp-minimal-diff-convergence.md). |
| Files And ABI Surface | All tracked softpc.new bodies and original/new templates; their real Compat, build, caller and test dependencies. |
| Applicable Rules | Execution, architecture, coding, documentation, source research and template comparison. |
| Verification | Frozen per-point ledger; original/current/candidate controls; full cached build, publish, all units and gates per P; affected integrations; final large five. |
| Expected Markers | Reproduce 894 U0 and 7251 lines first. Report source reductions separately from exclusions and accounting corrections. |
| Asset Needs | Coordinator owns build/t102-s4, 4 GiB, two hours per round, 15 minutes without progress; preserve reusable caches, INIs and guest media. |
| Reporting Requirements | Per-round audited paths/sites, source and non-mirror deltas, remaining counts and necessity states, proof, delivery and next group. |
| Stop Conditions | Stop only the affected candidate for unresolved behavior, conflicting edits or reference identity; record disputed items and continue independent work. |
| Exit Criteria | Every effective point justified or restored; all testable candidates disposed; two full no-reduction scans; final large five passes. |
| Original Owner Request | 在 T102 S4 下持续追加 P 提交，自主、迭代地审计和精简全部镜像差异，直到每一处剩余差异都有充分的必要性证据。 Full request retained in the proposal. |
| Similar-Issue Sweep | Re-scan the entire corpus after each related group; investigate failed restorations and test assumptions; compare shared fixes with read-only NTVDM64. |

## Current Technical Baseline

T102 S4 P11 removes MOV's separate SPC486 guard using the original CR0 valid-bit
mask. Both CPU profiles retain byte-identical assembly; original/no-guard controls
prove the write-protect repair and avoided cache invalidation respectively.
Full cached x86 build/repeat, publication, 183 units and 17 checks passed with
stale EXE rejection. Both INIs are unchanged. P10 remains the latest full
15-integration result and restores the original non-NT simulation stack.
Apply the [P1 changes](../history/M9-T102-S3-mirror-reductions-proposal.md#s3-p1-evidence)
and [P2 reductions](../history/M9-T102-S3-mirror-reductions-proposal.md#p2-joint-review-and-reductions)
to the [S2 baseline](../etc/evidence/softpc/m9-t102-s2-review.tsv).
Count enabled ordinary bodies and all template bytes once, excluding expanded C.
480 paths, 88 different, +3509/-3707 in 892 U0 and 613 U3: 7216 lines.
The [S4 point ledger](../etc/evidence/softpc/m9-t102-s4-rounds.md) has
24 necessary, 868 pending and four restored body identities. Outside the inherited
body statistic, twelve conditional records are restored (24 directive lines),
two are necessary and none remain pending. P11 removes one conditional point/two
lines, with no body count or non-mirror production change. S4 body totals remain
two points/35 lines lower than entry; no new exclusion is claimed as a saving.
Next: the snapshot-field minimum, starting with CPU/TLB capture, serialization
and installation, followed by remaining initialization/validation candidates.

## Recent M9 Closures

| Task | Closure |
| --- | --- |
| T101 | [Completion audit](../history/M9-T101-completion-audit.md) through S16 at a4783b2b. |
| T100 | [Completion audit](../history/M9-T100-completion-audit.md) through P58 at 9c90597b. |
| T99 | [Completion audit](../history/M9-T99-completion-audit.md). |

## Recent Governance

- [Td S26 records review](../history/M9-Td-S26-record-reconciliation.md) is closed.
- [Td S25 maintenance script migration](../history/M9-Td-S25-maintenance-script-migration.md) is accepted and closed.
- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.
- [Td S23 timestamp governance](../history/M9-Td-S23-build-timestamp.md) is closed.
