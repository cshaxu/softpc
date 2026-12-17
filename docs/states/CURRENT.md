# Project Status

## Current Work

M9 T106 S25 P2 awaits owner acceptance of the historical review and simplified [PIT0 timing and delivery](../etc/evidence/softpc/m9-t106-s25-pit.md). T106 remains open.

## Current Technical Baseline

[S21](../history/M9-T106-S21-debug-transfers.md) accepted at 9f4d22cd.
[S22](../history/M9-T106-S22-guest-profile.md) accepted at 7eed3f51.
[S23](../history/M9-T106-S23-guest-throughput.md) accepted at 6f71205f.
[S24](../history/M9-T106-S24-pit.md) accepted at 7b8b7384. Shared components remain frozen. XP inventory at S24 was 640 sites and 4025 lines. S25 P1 had 653 sites and 4095 lines. P2 has 652 sites and 4089 lines.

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

- [Td S30](../history/M9-Td-S30-header-inventory.md) accepted and closed.

- [Td S29](../history/M9-Td-S29-documentation.md) accepted and closed.

- [Td S28](../history/M9-Td-S28-production.md) accepted and closed.
- [Td S27 BIOS record](../history/M9-Td-S27-bios.md) archived.
- [Td S26 records review](../history/M9-Td-S26-record-reconciliation.md) is closed.
- [Td S25 maintenance script migration](../history/M9-Td-S25-maintenance-script-migration.md) is accepted and closed.
- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.
- [Td S23 timestamp governance](../history/M9-Td-S23-build-timestamp.md) is closed.

## M9 T106 S25 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S24 and approved F including PIT0 port ABI and host integration. Owner approved P2 review of historical and F changes with full qualification. |
| Objective | One running timeline for PIT0 count, latch, expiry, reload and queued IRQ0. |
| Non-goals | No guest workaround, other channel redesign, shared component changes or user media edits. |
| Reference Baseline | P1 7b8b7384, P2 1e872249 |
| Candidate Proposal | [PIT0 delivery](../proposals/m9-win95-startup.md) |
| Files And ABI Surface | timer.c, Quick Event cancellation, Compat platform and archive, corresponding tests, mirror ledger and release. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md), [documentation](../rules/DOCUMENT.md). |
| Verification | Dual CPU PIT controls, archive, cold boot and performance probes, complete cached build, publication and all unit, integration and repository checks. |
| Expected Markers | Stable frozen count, no stale IRQ after reload, correct phase and guest progress. |
| Asset Needs | Coordinator owns build/t106-s25 and publish-transaction, disposable overlays, private links, job logs and exit records. 10 GiB, 120 min per job, 10 min idle. |
| Reporting Requirements | XP sites and lines, code review, guest samples, qualification and remote identity. |
| Stop Conditions | Stop on unexplained regressions or risk to original media. |
| Exit Criteria | Focused controls, large five, reviewed evidence, cleanup and verified push. |
| Original Owner Request | 好，收口S24，准入S25，按照方案F正式实施，统一解决PIT0的时间推进、计数读取和中断交付问题。保持架构统一、代码极简、圈复杂度最低，尽量减少相对XP的镜像diff，做好剩余验证和真实客体性能回归，老规矩大五件套。P2 全面审计和精简历史PIT修复及方案F本身的差异，能恢复XP原版的全部恢复，做好双CPU验证和真实客体性能回归，老规矩大五件套。 |
| Similar-Issue Sweep | Check counter advancement, pending notifications, reset, pause, restore and related channels. |
