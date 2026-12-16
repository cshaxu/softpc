# Project Status

## Current Work

M9 T106 S6 aligns seven shared mirror sites following [S5](../history/M9-T106-S5-chain2.md).

## M9 T106 S6 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner closed S5 and explicitly approved the seven S6 changes including snapshot state migration. |
| Objective | Align CPU calibration, jump and x87 macro boundaries, two DAC paths, SB UART and mixer semantics. |
| Non-goals | No nt_cga, nt_vga, DspProcessBlock, lifecycle, mapping, locks, peer edits or external dependency. |
| Reference Baseline | SoftPC 3402fa57, NTVDM64 56c9e1b16 read-only and XP SP1 a2f6d7c93. |
| Candidate Proposal | Owner-directed follow-up to [peer review](../proposals/m9-peer-mirror-review.md). |
| Files And ABI Surface | Five mirror files, current digests, VGA and DSP fixtures. The existing DSP state byte accepts old UART encoding. |
| Applicable Rules | Execution, coding, architecture and documentation. |
| Verification | CPU source positions, both DAC widths and routes, UART commands, state rejection and archive replay, voice and MIDI gains. Full cached x86 rebuilds, stale control, units, checks and integration. |
| Expected Markers | XP anchors 585 and 202, six-bit times four, identity at eight bits, UART 34h, silent zero controls. |
| Asset Needs | Executor owns build/t106-s6, 1 GiB, one hour per job and ten minutes without progress. Named logs and exit files. |
| Reporting Requirements | Per-site XP and peer accounting, behavior checks and release evidence. |
| Stop Conditions | Stop publication on semantic regression, stale build or unaccounted changes. |
| Exit Criteria | Verify, publish both copies, commit and push, leave S6 open for review. |
| Original Owner Request | 收口本s准入新s。请在 SoftPC 当前任务体系中准入一个新的 S，执行与 NTVDM64 的 XP 镜像代码差异统一治理。本轮处理以下七组点位。优先恢复 XP 原文，其次统一两项目共有的必要修复。保留确有宿主架构差异的实现。 |
| Similar-Issue Sweep | Inspect all count increments, both macro boundaries, DAC writes, DSP state consumers and gain receivers. |

## Current Technical Baseline

S5 closed at 3402fa57 with 628 effective XP sites and 3990 lines.
[S6 P1 alignment](../etc/evidence/softpc/m9-t106-s6-alignment.md) leaves
627 sites and 3988 lines. UART state 34h reuses the existing snapshot byte.

## Delivery

S6 P1 passed two cached x86 builds, stale timestamp rejection, 185 units,
17 checks and 15 integrations. Both EXE copies match. S6 awaits owner review.

## Recent M9 Closures

| Task | Closure |
| --- | --- |
| T105 | [Completion audit](../history/M9-T105-completion-audit.md) |
| T104 | [Completion audit](../history/M9-T104-completion-audit.md) |
| T103 | [Completion audit](../history/M9-T103-completion-audit.md) through S4 P7 at 39dd22cd. |
| T102 | [Completion audit](../history/M9-T102-completion-audit.md) through S4 P155 at d4a32426. |
| T101 | [Completion audit](../history/M9-T101-completion-audit.md) through S16 at a4783b2b. |
| T100 | [Completion audit](../history/M9-T100-completion-audit.md) through P58 at 9c90597b. |

## Recent Governance

- [Td S28](../history/M9-Td-S28-production.md) accepted and closed.

- [Td S26 records review](../history/M9-Td-S26-record-reconciliation.md) is closed.
- [Td S25 maintenance script migration](../history/M9-Td-S25-maintenance-script-migration.md) is accepted and closed.
- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.
- [Td S23 timestamp governance](../history/M9-Td-S23-build-timestamp.md) is closed.
