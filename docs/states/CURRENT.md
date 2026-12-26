# Project Status

## Current Work

M9 T107 S29 P8 Window clarification verified. P9–P12 lifetime policy pending owner decision. Shared sources frozen pending approval. T107 remains open.

Owner accepted and closed [S28](../history/M9-T107-S28-shared-quality-review.md) at d330d905.

Owner accepted and closed [S27](../history/M9-T107-S27-test-correspondence.md) at c00a30a7. The shared packages remain frozen.

[S26](../history/M9-T107-S26-application-platform.md) closed under owner delegation at 10b2b609. Shared components and XP sources frozen.

Owner accepted and closed [S25](../history/M9-T107-S25-test-driver-costs.md) at c7660ab1. Shared components frozen.

Owner accepted and closed [S24](../history/M9-T107-S24-construction-publication.md) at 8d0d13b7. [S23](../history/M9-T107-S23-initial-fullscreen.md) closed under owner authorization at 20ebddec. Owner accepted [S22](../history/M9-T107-S22-dsp-reset.md) at e30acaf9.

## Current Technical Baseline

M9 T107 S29 P8 Windows x86 SPC386 and SPC486. Small from Lib 232/232 in 48.64 s before Git. Both releases verified SHA-256 cf39f7b7b067bddea0336765d6bd26786923296c9f6adec7b347b42c6fc4ef81 with INIs preserved. See [P8 verification](../proposals/synchronization-contracts.md#p8-through-p16-review-ledger).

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
| Admission And Approval | Owner appended P8–P16 after P7. Report each production diff estimate before edits. P8 covers the Window comment and digest. Production fault policy requires a separate decision. |
| Objective | Clarify initial geometry, resolve borrow lifetime from Machine outward, then review regression coverage, build efficiency and final gates. |
| Non-goals | No process termination without explicit approval. No peer, XP, guest or user configuration changes. Keep the standalone condition. |
| Reference Baseline | ad302e60 on main. |
| Candidate Proposal | [Synchronization contracts](../proposals/synchronization-contracts.md) |
| Files And ABI Surface | Lib Window contract, Machine, Snapshot, Product and IBMPC Entry under review, then corresponding tests and checks. No P8 ABI change. |
| Applicable Rules | Task reading set, component and platform ownership, coding, documentation and eight quality checks. |
| Verification | P8 comment equivalence, manifest and small from Lib. Isolate failure schedules before lifecycle edits. Final full qualification and standalone import. |
| Expected Markers | Preserve normal behavior and independent failures. No release before confirmed end of use. No weakened assertions or timeouts. |
| Asset Needs | Coordinator owns build/s29-root and delivery runs. 6 GiB, 20 minutes per job, 5 minutes idle. Preserve media, INIs and caches. |
| Reporting Requirements | Alternatives, source and complexity deltas, failure evidence, eight checks and limitations. |
| Stop Conditions | Stop on failed isolated evidence, mixed ownership, data risk or unbounded waits. |
| Exit Criteria | Verify corrections and final import, review eight areas and full delivery, refreeze for owner acceptance. |
| Original Owner Request | 好，验收通过，收口S28，准入T107 S29，采用多agent并行联合预研这两个生产问题，从第一性原理重新审视同步调用、资源所有权和故障传播契约。严格落实八项质量规范，避免过度防御，先隔离实测，给我完整的方案对比、代码规模及圈复杂度变化，暂不实施。好，批准S29追加P2至P6，只处理Session条件变量这一项，Machine保持现状。采用多agent并行预研，先隔离实测，确认有收益且不影响正确性后再实施。相关公共组件仅限本次整改解冻，严格落实八项质量规范，保持架构统一、代码极简，避免过度防御，不降低有效测试覆盖，老规矩大五件套。好，S29追加P7，采用多agent并行预研，核实三仓实际Mutex数量、内存成本及多条件需求，先隔离实测内嵌方案，对比代码规模、圈复杂度、状态复杂度及性能，给我整改建议，暂不实施。好 按照这个规划来治理 每个p任务修改生产代码之前给我diff估计 |
| Similar-Issue Sweep | Follow initial geometry, request and shutdown borrowers, platform wait errors, shared probes and isolated failures. |
