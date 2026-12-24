# Project Status

## Current Work

M9 T107 S5 P1 active.

## M9 T107 S5 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner delegated sequential execution. Prior S reviewed and closed. Open only affected owners for this step. |
| Objective | Own initial and notified Machine-to-Session conversion in one place. Retire map_state and its Product context. Preserve driver input reset and generation contracts. Supply peer migration notes for MyNES, including Turbo. |
| Non-goals | No peer writes, XP edits, guest media or settings changes. |
| Reference Baseline | c5712790 |
| Candidate Proposal | [Shared capabilities](../proposals/shared-capabilities.md) |
| Files And ABI Surface | Emulator Product state mapping, IBMPC Entry borrowing and corresponding consumers, tests, gates |
| Applicable Rules | Execution, documentation, architecture, coding and corresponding system design. |
| Verification | Focused controls and scoped small five. Final global large five at S12. |
| Expected Markers | Complete passing selection and matched publications. |
| Asset Needs | Coordinator owns build/t107 and run-* under build. 45 minutes per S, 5 minutes idle, 8 GiB. |
| Reporting Requirements | Eight quality areas, tests, changed paths and remote proof. |
| Stop Conditions | Unexpected product changes, unverified release or illegal dependency. |
| Exit Criteria | Verified delivery on main, reviewed diff and evidence. |
| Original Owner Request | 请你自行完成所规划的所有S任务，最后严格按照8条代码质量规范审计整改迭代。每个S任务跑小五件套，最终收口T任务前跑大五件套。 |
| Similar-Issue Sweep | Review callers, tests and parallel owners for Emulator Product. |

## Current Technical Baseline

S5 P1. Six states, initial STOPPED and generation validated. Entry borrows the const descriptor. Peer RunOS and MyRaidenII can remove their mapping. NXVM PC startup must accept const. MyNES must move input reset on paused, stopped and error to its runtime owner before Turbo consumes input. Disabling heartbeat also occurs for Turbo and internal snapshots, so is not a substitute. NTVDM64 had no mapping consumer. No peer writes. run-13231-8300 from emulator, x86-debug, ibmpc-product, app-utils, app-softpc. { checks: 20, unit: 122, integration: 1 } in 30.61 s technical wall time. Both releases verified e1d66aca2872b3cfdc4213f48ef7541fdf98247cfce736ba6ad5d60e2a864874 with INIs preserved.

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
