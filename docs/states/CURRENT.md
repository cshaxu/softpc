# Project Status

## Current Work

M9 T107 S1 P1 is active and awaiting owner acceptance. The owner authorized a direct architecture rule update for this S only.

## M9 T107 S1 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | New |
| Admission And Approval | Owner admitted T107 and S1 with the architecture rules exception. Open only relevant shared governance, tests, build inputs and manifests. |
| Objective | Make App Utils and IBMPC Product independent branches with portable enforcement for six source and test pairs. |
| Non-goals | No S2-S12 implementations, peer changes, guest changes, INI edits or production stubs. |
| Reference Baseline | b87e8198 after T106 and Td S37. |
| Candidate Proposal | [Shared capabilities](../proposals/shared-capabilities.md) |
| Files And ABI Surface | Shared package checks, CI, build and delivery selection, docs and scoped architecture authority. No new runtime ABI. |
| Applicable Rules | Execution, documentation, architecture, coding and corresponding system design. |
| Verification | Owner and peer negative controls, standalone export, both CPU profiles and full global qualification for gate changes. |
| Expected Markers | Six registered pairs, no reverse edges, exact owner selection, complete passing inventory and two identical releases. |
| Asset Needs | Coordinator owns build/t107-s1* and delivery run-* only. 45 minutes, 5 minutes without progress, 8 GiB. |
| Reporting Requirements | Eight quality areas, tests, changed paths and remote proof. |
| Stop Conditions | Unexpected product changes, unverified release or illegal dependency. |
| Exit Criteria | Verified implementation and evidence pushed to main for owner review. |
| Original Owner Request | 好，准入T107，按照修订后的方案将S1至S12写入proposal，app-utils和ibmpc-product互不依赖，介质模式解析归Lib Storage。先执行S1，采用多agent并行预研，严格落实八项质量规范，做好公共十二组件的架构、依赖和门禁治理。特批你在本T本S直接治理规范文档。 |
| Similar-Issue Sweep | Cover all six pairs, helper targets, both branches, independent tests and integrated selection. |

## Current Technical Baseline

M9 T107 S1 P1 qualified from b87e8198. Windows x86 SPC386 and SPC486, standalone 142/142 and global 246/246. Both publication destinations verified SHA-256 71063880fbc8fcb0a3283173b09b3016e4fdfb9dea21ceb97db24ae5d178b5b1 with user INIs preserved. Public packages are frozen again. T106 S46 remains research only. Last recorded effective mirror inventory at S62 P16 was 657 sites and 4116 lines.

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
