# Project Status

## Current Work

M9 T107 S29 P1 through P7 delivered for owner acceptance. Shared components refrozen. T107 remains open.

Owner accepted and closed [S28](../history/M9-T107-S28-shared-quality-review.md) at d330d905.

Owner accepted and closed [S27](../history/M9-T107-S27-test-correspondence.md) at c00a30a7. The shared packages remain frozen.

[S26](../history/M9-T107-S26-application-platform.md) closed under owner delegation at 10b2b609. Shared components and XP sources frozen.

Owner accepted and closed [S25](../history/M9-T107-S25-test-driver-costs.md) at c7660ab1. Shared components frozen.

Owner accepted and closed [S24](../history/M9-T107-S24-construction-publication.md) at 8d0d13b7. [S23](../history/M9-T107-S23-initial-fullscreen.md) closed under owner authorization at 20ebddec. Owner accepted [S22](../history/M9-T107-S22-dsp-reset.md) at e30acaf9.

## Current Technical Baseline

M9 T107 S29 P6 Windows x86 SPC386 and SPC486. Full from Lib 253/253 in 109.21 s before Git. Both releases verified SHA-256 6a3434696b2417cabf3aa80de92ea7f98274e759a6fcb5fbd30b49a19a81c31f with INIs preserved. See [eight checks](../proposals/synchronization-contracts.md#p3-through-p6-qualification-and-eight-checks).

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

- [Td S38](../history/M9-Td-S38-unit-ownership.md) completed at 41887c24.

- [Td S37](../history/M9-Td-S37-ledger.md) completed.

- [Td S36](../history/M9-Td-S36-construction-contracts.md) completed at 6e36e368.

- [Td S35](../history/M9-Td-S35-kvm-tier.md) completed at 7d462d8b.

- [Td S34](../history/M9-Td-S34-quality-symmetry.md) completed at 43c25b92.

- [Td S33](../history/M9-Td-S33-layer-rules.md) completed at 664ff3d1.

- [Td S32](../history/M9-Td-S32-delivery-rules.md) completed at cca49e63.

- [Td S31](../history/M9-Td-S31-mirror-evidence.md) completed at 80e3befc.

## M9 T107 S29 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S28 and admitted S29 research. After P1 the owner approved P2 through P6 for Session condition waiting only. Owner appended P7 for isolated comparison only. |
| Objective | Compare the P6 owned condition with embedding one condition per Base mutex. Quantify consumers, size, complexity and performance. |
| Non-goals | No production, permanent tests, build system, package, peer, Machine or ABI edits. |
| Reference Baseline | 8f4a6e6c on main. |
| Candidate Proposal | [Synchronization contracts](../proposals/synchronization-contracts.md) |
| Files And ABI Surface | Read-only Base and Session consumers in three repositories. Disposable overlays only. |
| Applicable Rules | Task reading set, component and platform ownership, coding, documentation and eight quality checks. |
| Verification | Bounded paired timings, provider and queue controls, owner counts, documentation checks. Product regression deferred to implementation approval. |
| Expected Markers | Identify measured and inferred live instances separately, exercise both providers or substitutes, compare waiting and ordinary locks. |
| Asset Needs | Coordinator owns build/s29-root. SoftPC investigator owns build/s29-count. Total 6 GiB, 20 minutes per job, 5 minutes idle. Preserve releases, media, INIs and caches. |
| Reporting Requirements | Alternatives, source and complexity deltas, failure evidence, eight checks and limitations. |
| Stop Conditions | Stop on failed isolated evidence, mixed ownership, data risk or unbounded waits. |
| Exit Criteria | Record alternatives and recommendation, verify and push research only for review. |
| Original Owner Request | 好，验收通过，收口S28，准入T107 S29，采用多agent并行联合预研这两个生产问题，从第一性原理重新审视同步调用、资源所有权和故障传播契约。严格落实八项质量规范，避免过度防御，先隔离实测，给我完整的方案对比、代码规模及圈复杂度变化，暂不实施。好，批准S29追加P2至P6，只处理Session条件变量这一项，Machine保持现状。采用多agent并行预研，先隔离实测，确认有收益且不影响正确性后再实施。相关公共组件仅限本次整改解冻，严格落实八项质量规范，保持架构统一、代码极简，避免过度防御，不降低有效测试覆盖，老规矩大五件套。好，S29追加P7，采用多agent并行预研，核实三仓实际Mutex数量、内存成本及多条件需求，先隔离实测内嵌方案，对比代码规模、圈复杂度、状态复杂度及性能，给我整改建议，暂不实施。 |
| Similar-Issue Sweep | Trace Base mutex creation and notification sets, separate native and multi-event users, check initialization rollback and ordinary mutex costs. |
