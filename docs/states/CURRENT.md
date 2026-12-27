# Project Status

## Current Work

M9 T107 S30 P1 delivered for owner acceptance. Shared tests refrozen. Production unchanged.

Owner accepted and closed [S29](../history/M9-T107-S29-synchronization-contracts.md) at 6fdc0fdd. T107 remains open.

Owner accepted and closed [S28](../history/M9-T107-S28-shared-quality-review.md) at d330d905.

Owner accepted and closed [S27](../history/M9-T107-S27-test-correspondence.md) at c00a30a7. The shared packages remain frozen.

[S26](../history/M9-T107-S26-application-platform.md) closed under owner delegation at 10b2b609. Shared components and XP sources frozen.

Owner accepted and closed [S25](../history/M9-T107-S25-test-driver-costs.md) at c7660ab1. Shared components frozen.

Owner accepted and closed [S24](../history/M9-T107-S24-construction-publication.md) at 8d0d13b7. [S23](../history/M9-T107-S23-initial-fullscreen.md) closed under owner authorization at 20ebddec. Owner accepted [S22](../history/M9-T107-S22-dsp-reset.md) at e30acaf9.

## Current Technical Baseline

M9 T107 S30 P1 Windows x86 SPC386 and SPC486. Full 254/254 in 59.53 s before Git. Both releases verified SHA-256 232377b14f1abb5d3ad0492d8899bef17c2f4915145fc33286fc29f3e8868080 with INIs preserved. See [qualification](../proposals/shared-unit-ownership.md#p1-verification-and-eight-checks).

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

## M9 T107 S30 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved S30 including scoped rule edits and shared test changes. |
| Objective | Assign each shared unit to one production owner. Retain real desktop and audio coverage outside the shared unit suites. |
| Non-goals | No production, peer, media or configuration changes. No native desktop or audio units. |
| Reference Baseline | 6fdc0fdd on main. |
| Candidate Proposal | [Shared unit ownership](../proposals/shared-unit-ownership.md) |
| Files And ABI Surface | Shared tests, host integration drivers, build registration, gates and corresponding documentation. No ABI change. |
| Applicable Rules | Task reading set, test correspondence, architecture, coding, documentation and eight quality checks. |
| Verification | Registration and boundary probes, isolated shared import, full from Lib including all host checks and both releases. |
| Expected Markers | Every former native scenario retained, no public integration suite, no real desktop or audio in units. |
| Asset Needs | Coordinator owns build/s30-root, agent scratch build/s30-* and delivery runs. 6 GiB, 20 minutes per job, five idle. Preserve INIs, caches and media. |
| Reporting Requirements | Assertion destinations, selection, eight checks, delivery evidence and limits. |
| Stop Conditions | Stop on lost coverage, mixed work, unsafe host interaction or timeout. |
| Exit Criteria | Full delivery and independent review, refreeze for owner acceptance. |
| Original Owner Request | 好，验收通过，收口S29，准入T107 S30，按照你的建议治理公共十组件的单元测试所有权，特批本S一并修改对应规范。生产代码保持冻结，采用多agent并行执行，严格落实八项质量规范，补齐programmatic门禁，不降低有效测试覆盖，老规矩大五件套。单元测试确实禁止使用真实桌面或音频，这点没有改变。 |
| Similar-Issue Sweep | All five shared test packages, fixtures, configured links, script registrations and delivery selectors. |
