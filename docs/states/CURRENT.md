# Project Status

## Current Work

M9 T106 S8 follows the [S7 closure](../history/M9-T106-S7-interrupts.md).

## M9 T106 S8 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner continued S8 with P2 after P1 at bf6d33f8. |
| Objective | Clip standard medium VGA source groups before computing rows at XP 438. |
| Non-goals | No peer writes or dependencies, project macros, redundant wrappers or NT host architecture. |
| Reference Baseline | SoftPC bf6d33f8, NTVDM64 931ef186e read-only and XP SP1 a2f6d7c93 via Git blobs. |
| Candidate Proposal | [Peer review](../proposals/m9-peer-mirror-review.md) expanded by the owner for implementation. |
| Files And ABI Surface | Only nt_vga.c XP 438, VGA fixture, mirror digest and evidence. No ABI, ROM or guest changes. |
| Applicable Rules | Execution, coding, architecture and documentation. |
| Verification | Before and after on both CPU archives, pixels, damage, guards, empty and full frames, cached delivery. |
| Expected Markers | Damage 0,0–7,1 for the last group, unchanged XP totals, identical peer block, verified release hashes. |
| Asset Needs | Executor owns build/t106-s8, 2 GiB, one hour per job, ten minutes without progress, named logs and exit files. |
| Reporting Requirements | XP and peer results, host differences, architecture, complexity, test limits and handoff. |
| Stop Conditions | Do not ship unproved behavioral changes or failures. |
| Exit Criteria | Record individual dispositions, build, test, publish, commit and push for review. |
| Original Owner Request | 好 重开本s 追加p提交处理：请在 SoftPC 当前任务体系中准入一次小范围镜像差异收敛，采用 NTVDM64 已验证的 VGA 中分辨率绘制边界修复。 |
| Similar-Issue Sweep | Check source width before pitch division across standard VGA painters. |

## Current Technical Baseline

S8 has 631 effective XP sites and 3996 lines. S7 closed at 21e2c775.

## Delivery

[S8 convergence and release](../etc/evidence/softpc/m9-t106-s8-convergence.md)
records the seven work items, both inventories, 217 passing tests and
verified publication of P1.

[P2 VGA width](../etc/evidence/softpc/m9-t106-s8-p2-vga.md) records the
XP 438 boundary case, both CPU archives, 217 passing tests and verified
publication. Awaiting owner acceptance.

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
