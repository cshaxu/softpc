# Project Status

## Current Work

M9 T106 S8 follows the [S7 closure](../history/M9-T106-S7-interrupts.md).

## M9 T106 S8 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner closed S7 and admitted three-way XP convergence. |
| Objective | Verify seven work items, audit peer-only common arms, hand off S7 and implement justified changes. |
| Non-goals | No peer writes or dependencies, project macros, redundant wrappers or NT host architecture. |
| Reference Baseline | SoftPC 21e2c775, NTVDM64 6b52b4d02 read-only and XP SP1 a2f6d7c93 via Git blobs. |
| Candidate Proposal | [Peer review](../proposals/m9-peer-mirror-review.md) expanded by the owner for implementation. |
| Files And ABI Surface | Sound Blaster DSP, mixer, CPU calibration, SAS, display, associated tests and mirror digests. Preserve device owners. |
| Applicable Rules | Execution, coding, architecture and documentation. |
| Verification | Production receivers and XP coordinates, speaker lifecycle and archive, gain matrix, DMA and EOI, CPU profiles and full cached delivery. |
| Expected Markers | Reproducible common-arm counts, explicit design costs, no duplicated paths, verified release hashes. |
| Asset Needs | Executor owns build/t106-s8, 2 GiB, one hour per job, ten minutes without progress, named logs and exit files. |
| Reporting Requirements | XP and peer results, host differences, architecture, complexity, test limits and handoff. |
| Stop Conditions | Do not ship unproved behavioral changes or failures. |
| Exit Criteria | Record individual dispositions, build, test, publish, commit and push for review. |
| Original Owner Request | 收口S七，准备S八。开始执行：请在 SoftPC 当前任务体系中准入一个新的 S 任务，继续开展 SoftPC、NTVDM64、Windows XP SP1 三方镜像差异收敛。 |
| Similar-Issue Sweep | P1 speaker, P2 callback text, P3 calibration, P4 DMA organization, P5 EOI, P6 two gain consumers, P7 CPU/SAS/display anchors, common-arm peer-only sites. |

## Current Technical Baseline

S8 has 631 effective XP sites and 3996 lines. S7 closed at 21e2c775.

## Delivery

[S8 convergence and release](../etc/evidence/softpc/m9-t106-s8-convergence.md)
records the seven work items, both inventories, 217 passing tests and
verified publication. Awaiting owner acceptance.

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
