# Project Status

## Current Work

M9 T106 S8 follows the [S7 closure](../history/M9-T106-S7-interrupts.md).

## M9 T106 S8 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner continued S8 with parallel investigation and coordinator implementation and acceptance of supported restorations. |
| Objective | Review unilateral mirror edits and restore proven XP equivalents, starting at nt_vga.c XP 444. |
| Non-goals | No peer writes or dependencies, project macros, redundant wrappers or NT host architecture. |
| Reference Baseline | SoftPC 18306b5d, NTVDM64 9f7bccbfa read-only and XP SP1 a2f6d7c93 via Git blobs. |
| Candidate Proposal | [Peer review](../proposals/m9-peer-mirror-review.md) expanded by the owner for implementation. |
| Files And ABI Surface | Selected shared mirror arms, affected tests, digests and evidence. Preserve independent services, ABI, guest media and ROM. |
| Applicable Rules | Execution, coding, architecture and documentation. |
| Verification | Isolated variants on both CPU archives, VGA pixels, damage and guards, complete cached build and regression. |
| Expected Markers | Retain XP 438 clipping and odd-height behavior, reduce effective XP differences and verify release hashes. |
| Asset Needs | Executor owns build/t106-s8, 2 GiB, one hour per job, ten minutes without progress, named logs and exit files. |
| Reporting Requirements | XP and peer results, host differences, architecture, complexity, test limits and handoff. |
| Stop Conditions | Do not ship unproved behavioral changes or failures. |
| Exit Criteria | Record individual dispositions, build, test, publish, commit and push for review. |
| Original Owner Request | 请你采用多agent并行执行调查；你作为主agent负责执行和验收可以撤销的改动 |
| Similar-Issue Sweep | Compare standard painter bounds and review unilateral display, CPU, SAS, audio and device sites against production owners. |

## Current Technical Baseline

S8 has 630 effective XP sites and 3994 lines. S7 closed at 21e2c775.

## Delivery

[S8 convergence and release](../etc/evidence/softpc/m9-t106-s8-convergence.md)
records the seven work items, both inventories, 217 passing tests and
verified publication of P1.

[P2 VGA width](../etc/evidence/softpc/m9-t106-s8-p2-vga.md) records the
XP 438 boundary case, both CPU archives, 217 passing tests and verified
publication.

[P3 unilateral review](../etc/evidence/softpc/m9-t106-s8-p3-restoration.md)
records the XP 444 restoration, producer and consumer controls, 217
passing tests and verified publication. Awaiting owner acceptance.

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
