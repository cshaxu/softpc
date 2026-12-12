# Project Status

## Current Work

M9 T102 S3 is verified and awaits owner review. [S2](../history/M9-T102-S2-mirror-review.md) is closed.

## M9 T102 S3 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted the audit and admitted three reductions and follow-up investigations. |
| Objective | Restore XP scroll, calibration placement and DMA split. Resolve snapshot field ownership and test continuation costs. |
| Non-goals | No new compatibility path, unrelated edits, reference edits or guest execution. |
| Reference Baseline | c7d61605, XP SP1 a2f6d7c9, S2 U0 projection, x86. |
| Candidate Proposal | [S3 reductions](../proposals/m9-hardware-acknowledgement.md#s3-mirror-reductions) |
| Files And ABI Surface | Mirror, device archive and keyboard fixture, snapshot format and supplied images, C-VID controls, publication and evidence. |
| Applicable Rules | Execution, architecture, coding, documentation, source research and template comparison. |
| Verification | Reproject XP, grouped controls, archive round trip and overlay restore, paired C-VID trials, cached repeat, stale rejection, publish, all units and checks. |
| Expected Markers | Three groups remove six U0 and 19 lines. Count additional changes separately. |
| Asset Needs | Coordinator owns build/t102-s3, 2 GiB, two hours, 15 minutes idle. Preserve INIs and disks. |
| Reporting Requirements | Totals, field and call evidence, binary hashes, tests and open limits. |
| Stop Conditions | Unexplained diffs, unexplained retired state, source or asset conflicts, unverified conversion. |
| Exit Criteria | Verified evidence, independent P, clean residue and owner review. |
| Original Owner Request | 准入 S3，实施上述三组已验证的精简，并继续攻克快照字段和 C-VID continuation 的剩余疑点。 |
| Similar-Issue Sweep | Check producer, archive, restored consumers, 17 calls including five mixed points. |

## Current Technical Baseline

T102 S3 x86 release with SPC386 and SPC486 profiles, SCPA snapshot.
12 focused checks, 182 units and 16 checks passed.
Apply the [S3 changes](../proposals/m9-hardware-acknowledgement.md#s3-p1-evidence)
to the [S2 baseline](../etc/evidence/softpc/m9-t102-s2-review.tsv).
Count enabled ordinary bodies and all template bytes once, excluding expanded C.
480 paths, 89 different, +3533/-3729 in 897 U0 and 614 U3.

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
