# Project Status

## Current Work

M9 T102 S4 has met its delivery criteria and awaits owner acceptance. The owner accepted and closed
[S3](../history/M9-T102-S3-mirror-reductions.md).

## M9 T102 S4 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner admitted the persistent mirror-convergence goal, iterative P deliveries and automatic continuation; also explicitly approved the WinME elapsed-heartbeat Compat repair in the main worktree, small five, no defensive additions and reduced cyclomatic complexity. Owner approved P138 in the main tree: traditional BIOS CHS through 2 GiB, minimal unit tests and small five. Preserve verified device interface fixes even without current guest dispatch. Owner approved separate minimal fixes for HDD read continuation, queue cancellation and floppy non-DMA data transfer, including necessary new sites. Owner assigned P140 to audit and integrate floppy media change, including snapshot migration. Owner approved P151 as a separate one-line correction for wrapped handle dispatch with regression tests. Owner added the Mode 13h pitch and wrapped coordinate repair to S4 as P155 with a focused pixel test and small five. |
| Objective | Re-audit every effective XP mirror difference; restore all unnecessary adaptations and prove the minimum retained implementation. Repair the admitted Compat heartbeat mismatch without changing XP timer code. P138 translates only the BIOS parameter block and honors full DH, preserving controller and ROM. |
| Non-goals | No reference edits, statistical hiding, duplicated implementations, unapproved guest-media changes or features beyond admitted device work. |
| Reference Baseline | c360b92f; XP SP1 a2f6d7c93aa4f11efc51147566d5961c59a8ef89; accepted S3 projection, x86 SPC386/SPC486. |
| Candidate Proposal | [Mirror convergence](../proposals/m9-xp-minimal-diff-convergence.md). |
| Files And ABI Surface | All tracked softpc.new bodies and original/new templates; their real Compat, build, caller and test dependencies. |
| Applicable Rules | Execution, architecture, coding, documentation, source research and template comparison. |
| Verification | P138: both CPU profiles, BIOS geometry, seeks and last-sector transfer. Frozen per-point ledger; original/current/candidate controls; full cached build, publish, all units and gates per P; affected integrations; final large five. Heartbeat: both CPU-profile fixtures, real WinME initialization and before/after complexity measurement. |
| Expected Markers | Reproduce 894 U0 and 7251 lines first. Report source reductions separately from exclusions and accounting corrections. |
| Asset Needs | Coordinator owns build/t102-s4, 4 GiB, two hours per round, 15 minutes without progress; the heartbeat repair owns build/winme-setup-investigation, 2 GiB, two hours, 15 minutes without progress, disposable overlay only. P138 owns build/bios-chs, 4 GiB, two hours, 15 minutes without progress, disposable media only. Preserve reusable caches, INIs and guest media. |
| Reporting Requirements | Per-round audited paths/sites, source and non-mirror deltas, remaining counts and necessity states, proof, delivery and next group. |
| Stop Conditions | Stop only the affected candidate for unresolved behavior, conflicting edits or reference identity; record disputed items and continue independent work. |
| Exit Criteria | Every effective point justified or restored; all testable candidates disposed; two full no-reduction scans; final large five passes. |
| Original Owner Request | 在 T102 S4 下持续追加 P 提交，自主、迭代地审计和精简全部镜像差异，直到每一处剩余差异都有充分的必要性证据。 Full request retained in the proposal. |
| Similar-Issue Sweep | Re-scan the entire corpus after each related group; investigate failed restorations and test assumptions; compare shared fixes with read-only NTVDM64. |

## Current Technical Baseline

T102 S4 P14 repairs Compat's elapsed heartbeat accounting without XP mirror
changes. [Root cause and verification](../etc/evidence/softpc/m9-t102-s4-heartbeat.md)
record real WinME initialization, both CPU-profile fixtures, 184 units,
17 checks, seven affected integrations and both publications. Production
net is +6 lines; aggregate cyclomatic complexity falls from 156 to 153.
The owner-approved repair is delivered; S4 verification is recorded below.

T102 S4 P155 fixes Mode 13h pitch and wrapped paint coordinates. The S3 display TODO is resolved.
Apply the [P1 changes](../history/M9-T102-S3-mirror-reductions-proposal.md#s3-p1-evidence)
and [P2 reductions](../history/M9-T102-S3-mirror-reductions-proposal.md#p2-joint-review-and-reductions)
to the [S2 baseline](../etc/evidence/softpc/m9-t102-s2-review.tsv).
Count enabled ordinary bodies and all template bytes once, excluding expanded C.
479 paths, 84 different, +2629/-3290 in 824 U0 and 603 U3 give 5919 lines.
The [S4 point ledger](../etc/evidence/softpc/m9-t102-s4-rounds.md) has
894 frozen identities (781 necessary, 107 restored, 6 excluded) and 35 later identities (34 necessary, 1 restored). No pending or temporary identities.
The separate 14 conditional guards have 13 restored and one necessary.
The 815 retained identities account for 818 effective U0 sites after splits and merges.
Raw totals are 70 U0 and 1332 lines below entry. P35 identifies six
unconnected whole-function deletions separately. Effective projection
after those exclusions is 818 U0, +2629/-2323 or 4952 lines.
S4 delivery is ready for acceptance. T102 stays open.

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
