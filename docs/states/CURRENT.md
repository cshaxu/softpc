# Project Status

## Current Work

M9 T107 S8 P1 active.

## M9 T107 S8 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner delegated sequential execution. Prior S reviewed and closed. Open only affected owners for this step. |
| Objective | Add optional snapshot file adaptation to Machine streams. Confirm lazy truncation, failure, close, pause and resume behavior. No temporary snapshot files or format policy. |
| Non-goals | No peer writes, XP edits, guest media or settings changes. |
| Reference Baseline | 369fb13d |
| Candidate Proposal | [Shared capabilities](../proposals/shared-capabilities.md) |
| Files And ABI Surface | Optional App Utils snapshot stream adapter, SoftPC extensions and regression gates |
| Applicable Rules | Execution, documentation, architecture, coding and corresponding system design. |
| Verification | Focused controls and scoped small five. Final global large five at S12. |
| Expected Markers | Complete passing selection and matched publications. |
| Asset Needs | Coordinator owns build/t107 and run-* under build. 45 minutes per S, 5 minutes idle, 8 GiB. |
| Reporting Requirements | Eight quality areas, tests, changed paths and remote proof. |
| Stop Conditions | Unexpected product changes, unverified release or illegal dependency. |
| Exit Criteria | Verified delivery on main, reviewed diff and evidence. |
| Original Owner Request | 请你自行完成所规划的所有S任务，最后严格按照8条代码质量规范审计整改迭代。每个S任务跑小五件套，最终收口T任务前跑大五件套。 |
| Similar-Issue Sweep | Review callers, tests and parallel owners for App Utils. |

## Current Technical Baseline

S8 P1. Preserved deferred truncation, format, product policy and inline stream lifetimes. Verified round trip, missing file, empty writes, close failure, primary error precedence and existing product coverage. Partial output remains possible after write failure. No temporary snapshot or backup. MyNES currently truncates earlier. Validate pause behavior before peer adoption. run-14054-29923 from lib, kvm, emulator, x86-debug, ibmpc-product, app-utils, app-softpc. { checks: 20, unit: 208, integration: 0 } in 34.53 s technical wall time. Both releases verified 36d5cc90bed6d7c3f8cbc76a2e779d1f3b542e3808693235987138cc4fc7e446 with INIs preserved.

## Recent M9 Closures

| Task | Closure |
| --- | --- |
| T106 | [Completion audit](../history/M9-T106-completion-audit.md) through S80 at e9b6fc80. |
| T105 | [Completion audit](../history/M9-T105-completion-audit.md) |
| T104 | [Completion audit](../history/M9-T104-completion-audit.md) |
| T103 | [Completion audit](../history/M9-T103-completion-audit.md) through S4 P7 at 39dd22cd. |
| T102 | [Completion audit](../history/M9-T102-completion-audit.md) through S4 P155 at d4a32426. |
| T101 | [Completion audit](../history/M9-T101-completion-audit.md) through S16 at a4783b2b. |

## Recent Governance

- [Td S37](../history/M9-Td-S37-ledger.md) completed.

- [Td S36](../history/M9-Td-S36-construction-contracts.md) completed at 6e36e368.

- [Td S35](../history/M9-Td-S35-kvm-tier.md) completed at 7d462d8b.

- [Td S34](../history/M9-Td-S34-quality-symmetry.md) completed at 43c25b92.

- [Td S33](../history/M9-Td-S33-layer-rules.md) completed at 664ff3d1.

- [Td S32](../history/M9-Td-S32-delivery-rules.md) completed at cca49e63.

- [Td S31](../history/M9-Td-S31-mirror-evidence.md) completed at 80e3befc.
- [Td S30](../history/M9-Td-S30-header-inventory.md) accepted and closed.
