# Project Status

## Current Work

T106 remains open. S63 P2–P9 qualify Storage and affected consumers. Other shared work remains frozen.

## M9 T106 S63 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S62 and admitted S63 for Storage. Only S63 is active. Owner authorized P2–P9, limited Lib unfreeze and affected consumers including contract changes. |
| Objective | Rebuild and verify file and medium contracts from actual consumers, including error ownership, matching tests and eight review dimensions. |
| Non-goals | No production or test changes in P1. No changes to peers, guest data, configuration or Linux support. |
| Reference Baseline | SoftPC ad4ff7f0, NXVM f0d01fdac and NTVDM64 286cff4621. Peer sources are read-only comparisons. |
| Candidate Proposal | [Storage contracts and following order](../proposals/storage-contracts.md) |
| Files And ABI Surface | Review src/lib/storage, test/lib/storage, Types, Base, manifests and external callers. P2–P9 include Storage implementation, paired providers and tests, registration, gates and required callers only. |
| Applicable Rules | Execution, documentation, architecture, coding and shared component ownership. |
| Verification | Recount tracked C/H, trace all public operations and private callers, check documentation, links and cleanup. Any implementation requires focused tests, independent shared package and full Lib-outward delivery. |
| Expected Markers | Three-repository consumer map, per-owner complexity, retained semantics, candidate costs and negative controls. |
| Asset Needs | Coordinator owns build/s63 and delivery run-* directories, 3 GiB, ten minutes per job, inspect after two minutes without progress. Disposable fixtures only. |
| Reporting Requirements | Report eight quality areas, limits, migration cost, deferred decisions and recommended implementation order. |
| Stop Conditions | No loss of sharing, failure, progress or lifetime contracts. No inferred release or undocumented ABI change. |
| Exit Criteria | Record review and owner decisions. Verify any adopted changes and hand off outstanding items before owner closure. |
| Original Owner Request | 没错，来，搞storage！准入新S63专门搞他，然后S64 解决kvm的所有问题，S65解决 emulator/ui，S66解决emulator/machine，S67解决emulator/session，S68解决 x86-ibmpc，S69解决 x86-debug，S70解决app-softpc。好，批准S63追加P2至P9，按照你的建议依次实施。采用多agent并行预研，从零设计Storage架构，允许调整接口契约及同步整改受影响的外层消费者。公共Lib仅限本次整改解冻，严格落实八项质量规范，特别注意架构和代码的统一对称性，清理防御性编程带来的冗余，性能优化先隔离实测，不降低有效测试覆盖。自行设定目标持续执行到全部完成，老规矩大五件套。 |
| Similar-Issue Sweep | Include both platform providers, file and medium lifetime, zero-length and short operations, test doubles and consumers outside Lib. |

## Current Technical Baseline

[S62](../history/M9-T106-S62-lib-contracts.md) accepted and closed through P16 (f93d6410). Shared components remain frozen.

[S61](../history/M9-T106-S61-lib-console-broker.md) accepted and closed through P9 (c3a5f8ae). Shared components remain frozen.

[S60](../history/M9-T106-S60-lib-console.md) accepted and closed through P7 (47c5558b). Shared components remain frozen.

[S59](../history/M9-T106-S59-ui-selection.md) accepted and closed through P4 (4b40e390). Shared components remain frozen.

[S58](../history/M9-T106-S58-lib-base.md) accepted and closed through P21 (33768d48). Shared components remain frozen.

[S57](../history/M9-T106-S57-types.md) accepted and closed through bb993c0f.

[S56](../history/M9-T106-S56-library.md) accepted and closed through a493281b.

[S21](../history/M9-T106-S21-debug-transfers.md) accepted at 9f4d22cd.
[S22](../history/M9-T106-S22-guest-profile.md) accepted at 7eed3f51.
[S23](../history/M9-T106-S23-guest-throughput.md) accepted at 6f71205f.
[S24](../history/M9-T106-S24-pit.md) accepted at 7b8b7384.
[S25](../history/M9-T106-S25-pit.md) accepted at 97253c2f.
[S26](../history/M9-T106-S26-me.md) accepted and closed through 3762a972.
[S27](../history/M9-T106-S27-qualification.md) accepted and closed through 2a6668a6.
[S28](../history/M9-T106-S28-win95-navigation.md) accepted and closed through 5ff765d6.
[S29](../history/M9-T106-S29-host-stalls.md) accepted at cf93b6db.

[S30](../history/M9-T106-S30-daily-qualification.md) accepted and closed at d697b936.

Shared components are frozen again after S34 verifier work. XP inventory at S24 was 640 sites and 4025 lines. S25 P1 had 653 sites and 4095 lines. S25 P2 had 652 sites and 4089 lines. S29 P3 had 650 sites and 4086 lines. S37 P1 had 651 sites and 4093 lines. S38 P2 has 652 sites and 4096 lines. S43 P1 had 653 sites and 4098 lines. S45 P3 and P5 had 654 sites and 4103 lines. S62 P15 has 654 sites and 4104 lines. S62 P16 has 657 sites and 4116 lines.

[S31](../history/M9-T106-S31-unit-ownership.md) accepted and closed at 019bbd31.

[S32](../history/M9-T106-S32-delivery.md) accepted and closed at 97f45030.

[S33](../history/M9-T106-S33-layer-selection.md) accepted and closed at 67295361.

[S34](../history/M9-T106-S34-verifier-efficiency.md) accepted and closed at ac7526e3.

[S35](../history/M9-T106-S35-restart-template-timing.md) accepted and closed at b12d539e.

[S36](../history/M9-T106-S36-build-reuse.md) accepted and closed through b1bf79e7.

[S37](../history/M9-T106-S37-physical-word.md) closed at 6ef59f75.

[S38](../history/M9-T106-S38-physical-store.md) accepted and closed through 227cf232.

[S39](../history/M9-T106-S39-test-link-reuse.md) accepted and closed at 4344b877.

[S40](../history/M9-T106-S40-cleanup-batching.md) accepted and closed at d299a1a7.

[S41](../history/M9-T106-S41-qualification-budget.md) accepted and closed through cdfa7f91. Retain C2.

[S42](../history/M9-T106-S42-guest-and-delivery.md) accepted and closed through a848ef93 with P3 research through 63d6fa4c. Shared components remain frozen.

[S43](../history/M9-T106-S43-delivery-recheck.md) accepted and closed through 799d3a35.

[S44](../history/M9-T106-S44-unit-link-scope.md) accepted and closed through 91d72164.

[S45](../history/M9-T106-S45-startup-audio.md) accepted and closed through 34268e52. Shared components are frozen.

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

- [Td S34](../history/M9-Td-S34-quality-symmetry.md) completed at 43c25b92.

- [Td S33](../history/M9-Td-S33-layer-rules.md) completed at 664ff3d1.

- [Td S32](../history/M9-Td-S32-delivery-rules.md) completed at cca49e63.

- [Td S31](../history/M9-Td-S31-mirror-evidence.md) completed at 80e3befc.
- [Td S30](../history/M9-Td-S30-header-inventory.md) accepted and closed.

- [Td S29](../history/M9-Td-S29-documentation.md) accepted and closed.

- [Td S28](../history/M9-Td-S28-production.md) accepted and closed.
- [Td S27 BIOS record](../history/M9-Td-S27-bios.md) archived.
