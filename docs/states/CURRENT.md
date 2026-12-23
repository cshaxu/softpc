# Project Status

## Current Work

T106 remains open. S64 P1–P8 accepted. P9 delivered. P10–P18 admitted for Lib platform ownership. Only the affected Lib providers and their consumers are open for this work.

## M9 T106 S64 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S63, admitted S64 and approved parallel implementation of P2–P7 after P1. Owner approved P9 with Window root owning transition policy. |
| Objective | Implement the approved KVM proposal with Machine depending only on KVM types within that family. |
| Non-goals | No XP edits, external repository changes, guest media changes or unrelated redesign. |
| Reference Baseline | SoftPC 61ff3c96, NXVM f1e2666f5, NTVDM64 286cff4621. Compare working source only. |
| Candidate Proposal | [KVM contracts and ownership](../proposals/kvm-contracts.md) |
| Files And ABI Surface | Lib platform providers, KVM contracts and workers, Emulator publication and consumers, impacted outer callers, verification and documentation. |
| Applicable Rules | Execution, documentation, architecture, coding, UI and shared ownership. |
| Verification | Full cached Lib outward delivery, dual publication, unit and integration, standalone shared check, isolated performance experiments. |
| Expected Markers | Source and test counts, real peers, responsibility split, migration order, risks and controls. |
| Asset Needs | build/s64 and delivery run directories, 3 GiB, ten minutes per job, investigate after two minutes without progress. Preserve INIs and media. |
| Reporting Requirements | Eight review areas, alternatives, limitations and recommended next decisions. |
| Stop Conditions | No assumption of one active reader, no producer-dependent KVM, no unapproved implementation. |
| Exit Criteria | Complete P2–P18 with evidence and eight-area review for owner acceptance. |
| Original Owner Request | 好，验收通过，收口S63，准入T106 S64，采用多agent并行联合深度审计KVM Base、KVM Console、KVM Window，从第一性原理重新审视架构、职责划分及上下游接口契约，核实三仓实际消费者，严格按照八项质量规范，特别注意统一性、对称性及防御性编程。先给我完整的审计报告和整改建议，暂不实施。注意了：“真正值得优先解决的是 Machine 对 kvm-window 和 kvm-console 的直接依赖，这可能是进一步消除重复代码、内存和计算的架构突破口”。目前machine对 kvm-base, kvm-window, kvm-console的依赖，我认为，我们应该拆分，这样emulator/machine只需要依赖 kvm-types。我们可以有 kvm-types, kvm-base, kvm-window, kvm-console四个子组件，然后让emulator不要依赖于kvm的实现部分，wdyt 好 按你说的来 自行设定目标 多agent并行实施。P9 从任何其他状态，切换到 全屏且解冻，那么就自动捕获鼠标。冻结或非全屏不自动捕获。这个捕获逻辑应该在 kvm-window，不可以在kvm-window/win32里！好，批准S64追加P10至P18，依次实施。公共Lib仅限本次整改解冻，允许同步整改受影响的外层消费者。采用多agent并行预研，严格落实八项质量规范，平台层只提供操作系统基础能力，业务逻辑统一归属子组件root。Linux暂不新增实现或编译，不降低有效测试覆盖，自行设定目标持续执行到全部完成，老规矩大五件套。关键是还要有programmatic门禁 防止此类现象再次发生 |
| Similar-Issue Sweep | Include non-Emulator publishers, observers, raw commits, callback order, private helpers, lifecycle, redraw and frame release. |

## Current Technical Baseline

[S63](../history/M9-T106-S63-storage-contracts.md) accepted and closed through P9 (61ff3c96). Shared components remain frozen.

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
