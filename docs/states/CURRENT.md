# Project Status

## Current Work

M9 T106 S4 Sound Blaster DMA and resource selection follows [closed S3](../history/M9-T106-S3-sas.md).

## M9 T106 S4 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner closed S3 and admitted S4. P2 aligns two at_dma.c line directives only. Owner request “好，批准S4追加P2，把这两组#line向NTVDM64看齐，不跑五件套”. |
| Objective | Decode the byte count port by channel and select the eight requested SB profiles at machine creation. |
| Non-goals | No hot reconfiguration, guest environment editing, peer dependency or XP reinitialization service. |
| Reference Baseline | eace188c, XP SP1 a2f6d7c93, read-only peer 2992a3131. |
| Candidate Proposal | Owner request below, following [peer review](../proposals/m9-peer-mirror-review.md). |
| Files And ABI Surface | Product INI to machine options to original SB attachment, device archive identity, at_dma.c, tests, ledger and x86 publications. |
| Applicable Rules | Execution, architecture, coding and documentation. |
| Verification | P1 covered D0–3, DOS D1/D3, reset, collisions, snapshots and full delivery. P2 checks both CPU preprocessors, XP source locations, peer diff and ledger only. |
| Expected Markers | Intermediate address and count progress independently and completion IRQ on chosen line. |
| Asset Needs | Executor owns build/t106-s4, 2 GiB, one hour per job, ten minutes without progress, named logs and exits. Disposable DOS copies only. |
| Reporting Requirements | Explain IRQ sharing and guest BLASTER, XP deltas, DOS evidence and delivery. |
| Stop Conditions | No publication on default regression, missing playback evidence or resource misrouting. |
| Exit Criteria | P1 published. Commit and push P2 after focused checks, leave S4 open for review. |
| Original Owner Request | 收口s3 准入s4。请在 SoftPC 当前任务体系中准入 Sound Blaster DMA 兼容性修复及硬件资源动态配置任务。请先审计现状、规划实施范围和预计代码规模，然后按 SoftPC 自身执行规范完成任务。 |
| Similar-Issue Sweep | Audit both DMA controllers, port registration and release, DSP progress, PIC, EOI, MPU, printer and restore. |

## Delivery

S4 P1 is ready for owner review. Eleven DOS comparisons, two cached
x86 builds, stale timestamp rejection, 185 units, 17 checks and 15
integrations passed. Both x86 publications match. S4 and T106 remain open.

P2 aligns the two line controls with NTVDM64. Both CPU profiles
preserve preprocessed content and locations. P1 binaries remain current.

## Current Technical Baseline

S3 closed at eace188c with 627 effective XP sites and 3977 lines.
The [S4 resource and DMA audit](../etc/evidence/softpc/m9-t106-s4-sb.md)
records 630 sites and 3996 lines. Default A220 I5 D1 remains unchanged.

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
