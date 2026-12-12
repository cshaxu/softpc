# Project Status

## Current Work

M9 T101 S7 is verified through P4 and awaits acceptance. T101 remains open.
S1 through [S6](../history/M9-T101-S6-joint-review.md) are closed.
Td S25 awaits acceptance.

## M9 T101 S7 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner admitted S7 and the S6 follow-up review. |
| Objective | Remove unneeded mirror annotations, verify unused rule candidates, trim device state and migrate existing binaries. |
| Non-goals | No dual reader, ABI fallback, NTVDM64 edit or media/INI change. |
| Reference Baseline | S6 P6 at 66250fae and the pinned XP SP1 tree. |
| Candidate Proposal | [S7 evidence](../proposals/m9-x86-xp-reduction.md#s7-product-evidence) |
| Files And ABI Surface | Mirror, C-VID, device archive, SCP format, assets, checks and coding governance. |
| Applicable Rules | Execution, architecture, coding, documentation, source research and template comparison. |
| Verification | Full cached x86 twice, timestamp controls, publish, unit and checks per component. Isolated XP controls, byte and snapshot round trips. |
| Expected Markers | Fewer differences, no unsupported production dispatch, migrated binaries read by the single current codec. |
| Asset Needs | S7 owns build/t101-s7 and publish-transaction. Hidden jobs with logs and exits, 4 GiB, two hours, 15 minutes idle. |
| Reporting Requirements | XP and peer deltas, retained reasons, migration, test results, paths and pushes. |
| Stop Conditions | Overlapping edits, unexplained regression or lossy migration. |
| Exit Criteria | Verified and pushed batches with residual risks identified for review. |
| Original Owner Request | 准入下一个S任务执行。快照完全不用考虑兼容。做好新快照格式后只需要把已有快照二进制迁移过来即可。按多数覆盖情况统一镜像注释和编码治理。 |
| Similar-Issue Sweep | All changed mirror bodies, 38 rule candidates and PIT, keyboard and display state consumers. |

## Current Technical Baseline

[S7](../proposals/m9-x86-xp-reduction.md#s7-product-evidence)
published x86 softpc32.exe and passed 198 cases. Keep the 442 ordinary
paths of the [S7 directory ledger](../etc/evidence/softpc/m9-t101-s7-dir.tsv)
and [roles](../etc/evidence/softpc/m9-t101-s7-sites.tsv), excluding the
34 expanded rule rows. Add the complete [template union](../etc/evidence/softpc/m9-t101-s7-templates.tsv)
once. With the checkout list removed, 480 paths, 89 different, +3586/-3786 in 938 U0 and 638 U3.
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
