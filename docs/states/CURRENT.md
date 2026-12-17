# Project Status

## Current Work

M9 T106 S13 is verified and awaits owner acceptance. See [evidence](../etc/evidence/softpc/m9-t106-s13-snapshot-hardware.md).

## Current Technical Baseline

M9 T106 [S12](../history/M9-T106-S12-quality.md) is closed through cbd0c054. The effective XP inventory is 630 sites and 3994 lines.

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

## M9 T106 S13 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner closed S12 and admitted S13 on the existing T106. |
| Objective | Cold start uses configured hardware. Load uses archived RAM, sound resources and media. Keep output paths and UI local. |
| Non-goals | Frozen components, guest data, INI rewrites, format changes and XP edits. |
| Reference Baseline | cbd0c054. Existing 16 and 48 MiB SCPW images. |
| Candidate Proposal | [Snapshot hardware](../proposals/m9-snapshot-hardware.md) |
| Files And ABI Surface | App Machine, Compat and private archive contract, tests and design. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md), [documentation](../rules/DOCUMENT.md). |
| Verification | Negative controls, alternating loads and restart, cached x86 twice, all CTest classes and two publications. |
| Expected Markers | Restored RAM and ports, pause and resume, original hashes, fresh PE and matching test names. |
| Asset Needs | Existing Win95 and ME overlays. Coordinator owns build/load95 and build/quality-next, 2 GiB, 30 min/job and 5 min idle. |
| Reporting Requirements | Complexity, path ownership, numstat, runtime probes and published hash. |
| Stop Conditions | Guest mutation, changed wire layout or unexplained regression. |
| Exit Criteria | Verified alternating loads, full regression, delivery, push and actual-change review. |
| Original Owner Request | 好，收口S12，准入T106 S13。按照你的建议统一修复，start使用INI的虚拟硬件配置，load完全使用snapshot自己的虚拟硬件配置，宿主配置仍然使用INI。保持架构统一、代码极简、圈复杂度最低，用snapshot.95和snapshot.me交替加载验证，老规矩大五件套。 |
| Similar-Issue Sweep | Trace all startup options through creation, reset, save, restore and teardown. |
