# Project Status

## Current Work

M9 T106 S2 measures Windows Me workloads after the [S1 investigation](../history/M9-T106-S1-review.md).

## M9 T106 S2 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner admitted isolated performance validation only. |
| Objective | Compare XP SAS loops with page copies for Windows Me startup, file copy and folder use. |
| Non-goals | No product edits, guest source media writes, publication or peer changes. |
| Reference Baseline | aa91c3f3, XP a2f6d7c93, NTVDM64 aff24b38a. |
| Candidate Proposal | [Peer mirror review](../proposals/m9-peer-mirror-review.md) |
| Files And ABI Surface | Documentation and disposable guest and machine probes. No ABI change. |
| Applicable Rules | Execution, documentation, coding and architecture rules. |
| Verification | Use an isolated x86 machine and identical overlays. Compare alternating trials and data checks. Documentation gate. Full regression before any future production adoption. |
| Expected Markers | Guest completion milestones, wall time, transfer volume and sample variability. |
| Asset Needs | Executor owns build/t106-s2, disposable disk copy and overlays, logs and exit files by probe name. 4 GiB, 60 minutes per job, 10 minutes without progress. |
| Reporting Requirements | Report samples, medians and missing evidence separately. |
| Stop Conditions | Reject invalid outputs or inconclusive speedups. |
| Exit Criteria | Recommend adoption only with clear repeatable user-visible benefit. |
| Original Owner Request | 对，准入S2。我的目标是你先验证好所有XP的性能，改善你的那些差异点位。要有实测证据，比如说启动Windows ME啊，比如说Windows ME里面进行文件复制操作，或者打开这个文件夹等等这种常用操作。你给我测一下这个性能是否有明显改善。如果没有的话，就不应该准入。 |
| Similar-Issue Sweep | Separate linear SAS, physical transfers, device dispatch and PIO. |

[Windows Me measurements](../etc/evidence/softpc/m9-t106-s2-windows-me.md)
support reviewing large linear RAM transfers. No production change.

## Current Technical Baseline

T105 closed through S6 P1 at 73415699. Effective XP baseline 622 sites and 3901 lines.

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
