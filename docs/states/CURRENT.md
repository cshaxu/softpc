# Project Status

## Current Work

M9 T102 S2 is active, awaiting owner review of the [903-point audit](../etc/evidence/softpc/m9-t102-s2-review.tsv). [S1](../history/M9-T102-S1-hardware-acknowledgement.md) is closed.

## M9 T102 S2 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S1 and admitted a parallel investigation. |
| Objective | Challenge retained XP differences and identify safe restorations. |
| Non-goals | No production, test, release, media, reference tree or configuration edits. |
| Reference Baseline | b11d70fb, pinned XP SP1, T101 S16 projection. |
| Candidate Proposal | [Remaining mirror evidence](../proposals/m9-hardware-acknowledgement.md#s2-remaining-mirror-evidence) |
| Files And ABI Surface | Enabled SoftPC mirror and adapted C-VID templates, documentation only. |
| Applicable Rules | Execution, documentation, source research and mirror comparison. |
| Verification | Reconstruct U0, verify prior evidence against source and consumers, isolated controls, nine focused CTests, governance and build residue. No runnable changes or full release regression. |
| Expected Markers | 903 unique points, +3547/-3739, with dispositions and limits. |
| Asset Needs | Coordinator owns build/t102-s2, isolated agent subdirectories, 2 GiB, two hours, 15 minutes idle. |
| Reporting Requirements | Counts, candidate evidence and missing proof. |
| Stop Conditions | Conflicting edits or unexplained inventory mismatch. |
| Exit Criteria | Reviewed point ledger, reconciled totals and owner review. |
| Original Owner Request | 好。回到T102. 收口S1，准入S2，进行多agent并行调查剩余所有镜像diff点位，看是否有过硬证据值得保留或者可以恢复原状。 还有：那些“恢复xp后测试失败”的案例，你也要审计；因为不是单纯随便恢复一下就完了，你得要看context啊，得要知道对应的适配代码为什么导致了fail啊，如果确实有机会恢复的话，不应该错过的。 |
| Similar-Issue Sweep | All six retained control sets, including coupled reversions, fixture assumptions and failure causes. |

## Current Technical Baseline

T102 S1 x86 release, both SPC386 and SPC486 guest profiles.
The four focused tests, 182 units and 16 checks passed. See the
[ordinary comparison](../etc/evidence/softpc/m9-t101-s16-controls.tsv) and
[template union](../etc/evidence/softpc/m9-t101-s15-templates.tsv).
Count enabled ordinary bodies and all template bytes once, excluding expanded C.
480 paths, 89 different, +3547/-3739 in 903 U0 and 615 U3.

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
