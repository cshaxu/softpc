# Project Status

## Current Work

M9 T106 S16 P4 delivered [snapshot load optimization](../etc/evidence/softpc/m9-t106-s16-snapshot-load.md). Awaiting owner acceptance. T106 remains open.

## Current Technical Baseline

M9 T106 [S15](../history/M9-T106-S15-header-migration.md) is accepted and closed at 0ff23afa. S16 P2–P3 updated Lib and its tests for contiguous reads and SHA-256. Shared packages are frozen again. Full cached x86 build, 223 checks and both publications passed. XP inventory 630 sites and 3994 lines.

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

## M9 T106 S16 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S15 and requested S16 investigation, then approved contiguous reads and verified lease transfer. Shared edits limited to approved work. |
| Objective | Measure and reduce snapshot.me latency while preserving media integrity and ownership. |
| Non-goals | No external project writes, mirror, wire format, user configuration or media changes. |
| Reference Baseline | 0ff23afa |
| Candidate Proposal | [Load latency](../proposals/m9-snapshot-load-time.md) |
| Files And ABI Surface | Lib Types, Base, Storage and matching tests plus Compat media snapshot ownership. Keep the archive ABI. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md), [documentation](../rules/DOCUMENT.md). |
| Verification | Repeated real archive loads to paused state, stage timings and media preservation. Focused controls for each layer, full cached qualification and publication on the final candidate. |
| Expected Markers | Successful loads and reproducible attribution. |
| Asset Needs | Coordinator owns build/t106-s16 and job logs, 512 MiB, 15 min per job, 3 min idle. Read O:/assets/softpc-win95 overlay inputs only. |
| Reporting Requirements | Timing samples, limits, cause and recommended next step. |
| Stop Conditions | Unexpected media writes, unstable input or wrong state. |
| Exit Criteria | Measured improvements, integrity and ownership tests, clean publication and remote verification. |
| Original Owner Request | 批准收口准入s16 调查为什么加载smapshot.me太慢 执行效率有严重问题 |
| Follow-up | 赞成优先审计usecase再决定最小api设计 包括nxvm项目下的各app。统一 Lib Storage 连续读取路径批准。批准照此原则修复。还有 代码中十分存在类似的浪费已经读取和计算的资源导致的性能问题 我要你加入proposal作为下一个s任务统一审计 全体组件包括公共八组件都要审计。Direct 不是问题。 |
| Digest scope | nxvm当然是只读。lib base增加sha 256接口，lib storage增加介质摘要api调用lib base的sha 256 api，要求达到后续nxum可以原样导入的标准。 |
| Similar-Issue Sweep | Compare snapshot.95 and review capture and restore media scans. |
