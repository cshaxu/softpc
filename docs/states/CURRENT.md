# Project Status

## Current Work

M9 T107 S29 P1 isolated research delivered for owner review. All packages frozen. T107 remains open.

Owner accepted and closed [S28](../history/M9-T107-S28-shared-quality-review.md) at d330d905.

Owner accepted and closed [S27](../history/M9-T107-S27-test-correspondence.md) at c00a30a7. The shared packages remain frozen.

[S26](../history/M9-T107-S26-application-platform.md) closed under owner delegation at 10b2b609. Shared components and XP sources frozen.

Owner accepted and closed [S25](../history/M9-T107-S25-test-driver-costs.md) at c7660ab1. Shared components frozen.

Owner accepted and closed [S24](../history/M9-T107-S24-construction-publication.md) at 8d0d13b7. [S23](../history/M9-T107-S23-initial-fullscreen.md) closed under owner authorization at 20ebddec. Owner accepted [S22](../history/M9-T107-S22-dsp-reset.md) at e30acaf9.

## Current Technical Baseline

M9 T107 S28 P28 on Windows x86 SPC386 and SPC486. Full from Emulator passed 158/158 in 49.03 s before Git handoff, reusing P27 Lib and KVM. Both releases verified SHA-256 15e26433203d05c7e3cde036016f336a876fdd7b8bf67c750342b617fcc76851 with INIs preserved. See [P28 results and eight checks](../history/M9-T107-S28-shared-quality-review.md#p28-results-and-eight-checks).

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
| Admission And Approval | Owner closed S28 and admitted S29 for parallel investigation only. |
| Objective | Separate synchronous borrow lifetime, worker retirement and delivery of latched queue failures. |
| Non-goals | No tracked code, test, tool, ABI, peer, release or behavior changes. No process termination policy. |
| Reference Baseline | d330d905 on main. |
| Candidate Proposal | [Synchronization contracts](../proposals/synchronization-contracts.md) |
| Files And ABI Surface | Read only Lib Base, Emulator Machine, Snapshot, Session, Product and callers. Research overlays only. |
| Applicable Rules | Task reading set, component and platform ownership, coding, documentation and eight quality checks. |
| Verification | Controlled x86 schedules with bounded waits, comparison and documentation gates. Full product regression deferred to approved implementation. |
| Expected Markers | Separate accepted and withdrawn commands, actual and unconfirmed retirement, parked and future queue consumers. |
| Asset Needs | Coordinator owns build/s29-root and delegates build/s29-machine, build/s29-wake and build/s29-product to their respective investigators. Total 6 GiB, 20 minutes per job, 5 minutes idle. Preserve releases, media, INIs and caches. |
| Reporting Requirements | Alternatives, source and complexity deltas, failure evidence, eight checks and limitations. |
| Stop Conditions | Stop on uncertain ownership, production edits, unbounded waits or asset risk. |
| Exit Criteria | Compare isolated results, record open decisions, verify and push documentation for owner review. |
| Original Owner Request | 好，验收通过，收口S28，准入T107 S29，采用多agent并行联合预研这两个生产问题，从第一性原理重新审视同步调用、资源所有权和故障传播契约。严格落实八项质量规范，避免过度防御，先隔离实测，给我完整的方案对比、代码规模及圈复杂度变化，暂不实施。 |
| Similar-Issue Sweep | Check save and load, command cancellation, graphics lifetime, outer teardown, runtime and frame notifications, KVM and control failures. |
