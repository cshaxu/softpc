# Project Status

## Current Work

M9 T101 S5 P1 is verified pending final review. S1 through S4 are closed. T101 remains open. Td S25 awaits acceptance.

## M9 T101 S5 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S4 P3 and admitted the C-VID representation migration and closure. |
| Objective | Share original templates and renderer. Derive adapted templates only from local units. |
| Non-goals | No algorithm, ABI, CPU, guest, runtime or external dependency changes. |
| Reference Baseline | SoftPC 96dbf7f5, NTVDM64 ee92789c2, XP a2f6d7c93aa4f11efc51147566d5961c59a8ef89. |
| Candidate Proposal | [XP reduction](../proposals/m9-x86-xp-reduction.md#s5-c-vid-templates) |
| Files And ABI Surface | 34 C-VID units, templates, CMake, checks and audit ledgers. No ABI change. |
| Applicable Rules | Execution, architecture, coding, documentation and source research with owner-directed template generation. |
| Verification | Exact XP blobs, Git and worktree bytes, negative controls, rebuilds, x86 cached large five and stamp rejection. |
| Expected Markers | 34/34 per tree, identical original and renderer, single template census. |
| Asset Needs | S5 owns build/t101-s5, mingw-gcc-x86-release and publish-transaction. Hidden logs and exits, 4 GiB, two hours, 15 minutes idle. |
| Reporting Requirements | Counts, retained differences, coverage, SHA, commits, residual state. |
| Stop Conditions | Byte drift, divergent renderer, external dependency or conflicting edits. |
| Exit Criteria | Independent review of pushed implementation and all gates, then S closure. |
| Original Owner Request | 收口本s准入新s，在 SoftPC 主工作树实施 C-VID 模板化迁移，与 NTVDM64 保持统一的源码组织、模板语法、生成机制和镜像差异统计规范。完成后要跑大五件套收口。 |
| Similar-Issue Sweep | Search build, metadata, tests, audit and source paths for stale expanded file consumers. |

## Current Technical Baseline

[S5](../proposals/m9-x86-xp-reduction.md#s5-representation-and-census)
published x86 softpc32.exe and passed 213 cases. Keep the 442 ordinary
paths of the [S4 directory ledger](../etc/evidence/softpc/m9-t101-s4-dir.tsv)
and [roles](../etc/evidence/softpc/m9-t101-s4-sites.tsv), excluding the
34 expanded rule rows. Add the complete [template union](../etc/evidence/softpc/m9-t101-s5-templates.tsv)
once. Total 481 paths, 111 different, +3733/-3890 in 1070 U0 and 785 U3.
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
