# Project Status

## Current Work

M9 T101 S6 is verified through P6 and awaits acceptance. T101 remains open.
S1 through [S5](../history/M9-T101-S5-cvid-templates.md) are closed.
Td S25 awaits acceptance.

## M9 T101 S6 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner admitted joint verification and SoftPC repairs by component or ten implementation files. |
| Objective | Verify original marking, continuation and addressing against behavior. Keep proven fixes and converge the two template sets. |
| Non-goals | No peer edits, external dependencies, release architecture changes or unrelated host work. |
| Reference Baseline | 7f6580ad, peer 716f535e0, fixed XP SP1 a2f6d7c93aa4f11efc51147566d5961c59a8ef89. |
| Candidate Proposal | [Joint audit](../proposals/m9-x86-xp-reduction.md#s6-joint-c-vid-review) |
| Files And ABI Surface | C-VID templates, rule tests, LF generation and exact byte gates. No new ABI. |
| Owner Follow-up | 你应该撤掉crlf.txt，统一成LF |
| Applicable Rules | Execution, architecture, coding, documentation, source research and template comparison. |
| Verification | Isolated XP controls, direct reads, dirty ranges and plane vectors. Full cached x86 build, stamp control, publication, all units and checks per P. |
| Expected Markers | Correct bytes, live frames and dirty spans, no unproved original rollback. |
| Asset Needs | S6 owns build/t101-s6 and publish-transaction. Hidden jobs with logs and exits, 4 GiB, two hours, 15 minutes idle. |
| Reporting Requirements | XP and peer deltas, controls, retained reasons, tests, publication and pushes. |
| Stop Conditions | Unexplained regression, new dependency or overlapping edits. |
| Exit Criteria | Verified and pushed SoftPC repairs, remaining peer actions reported to owner. |
| Original Owner Request | 请你一起审计；可以在softpc侧完成的，你直接执行好修复，我让ntvdm64回头补上。自行设定目标执行，每个组件(或者积累满10文件）做好后跑小五件套。 |
| Similar-Issue Sweep | All 1062 entries and all 34 units. Check DWORD paths, local lifetimes, CHAIN2 and CHAIN4 writes, fills and marks. |

## Current Technical Baseline

[S6](../proposals/m9-x86-xp-reduction.md#s6-joint-c-vid-review)
published x86 softpc32.exe and passed 198 cases. Keep the 442 ordinary
paths of the [S4 directory ledger](../etc/evidence/softpc/m9-t101-s4-dir.tsv)
and [roles](../etc/evidence/softpc/m9-t101-s4-sites.tsv), excluding the
34 expanded rule rows. Add the complete [template union](../etc/evidence/softpc/m9-t101-s6-templates.tsv)
once. With the checkout list removed, 480 paths, 89 different, +3592/-3770 in 937 U0 and 636 U3.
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
