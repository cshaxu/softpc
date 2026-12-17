# T106 S2 accepted at d8aff7da

## M9 T106 S2 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner admitted isolated performance validation only. |
| Objective | Compare XP SAS loops with page copies for Windows Me startup, file copy and folder use. |
| Non-goals | No product edits, guest source media writes, publication or peer changes. |
| Reference Baseline | aa91c3f3, XP a2f6d7c93, NTVDM64 aff24b38a. |
| Candidate Proposal | [Peer mirror review](M9-T106-S1-peer-mirror-review-proposal.md) |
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
