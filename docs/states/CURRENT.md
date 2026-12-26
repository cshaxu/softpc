# Project Status

## Current Work

M9 T107 S28 P1 through P28 delivered for owner acceptance. Shared components refrozen. T107 remains open.

Owner accepted and closed [S27](../history/M9-T107-S27-test-correspondence.md) at c00a30a7. The shared packages remain frozen.

[S26](../history/M9-T107-S26-application-platform.md) closed under owner delegation at 10b2b609. Shared components and XP sources frozen.

Owner accepted and closed [S25](../history/M9-T107-S25-test-driver-costs.md) at c7660ab1. Shared components frozen.

Owner accepted and closed [S24](../history/M9-T107-S24-construction-publication.md) at 8d0d13b7. [S23](../history/M9-T107-S23-initial-fullscreen.md) closed under owner authorization at 20ebddec. Owner accepted [S22](../history/M9-T107-S22-dsp-reset.md) at e30acaf9.

## Current Technical Baseline

M9 T107 S28 P28 on Windows x86 SPC386 and SPC486. Full from Emulator passed 158/158 in 49.03 s before Git handoff, reusing P27 Lib and KVM. Both releases verified SHA-256 15e26433203d05c7e3cde036016f336a876fdd7b8bf67c750342b617fcc76851 with INIs preserved. See [P28 results and eight checks](../proposals/shared-quality-review.md#p28-results-and-eight-checks).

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

## M9 T107 S28 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S27, requested the ten-directory review, approved P2 and P3 and added P4 through P15, then approved P16–P21 at f2042c61 and P22–P27 at 958e761a. Owner authorized only size-reducing fixes after P27 at 0e9f7a30. |
| Objective | Repair the thaw and clock boundaries, document the registry, measure outstanding hypotheses, enforce actual ownership, align tests and parameter roles. Resolve native retirement and failed PCM controls, prove MIDI cancellation before changing disposal and compare the two Emulator contracts in isolation. Recheck P1–P21 and deliver bounded fault ordering. Report pending delivery faults on synchronous failure while reducing code. |
| Non-goals | P7 to P9 and P14 are experiments only. P19 and P20 are isolated experiments only. P24 solution B approved. P28 requires net production reduction and no wider termination policy. P23 is research only. P25 and P26 start with audit. Report sizes before any further production work. No peer, Linux port or mirror edits. |
| Reference Baseline | P27 0e9f7a30 for this extension. |
| Candidate Proposal | [Shared quality review](../proposals/shared-quality-review.md) |
| Files And ABI Surface | Lib Window, PCM, MIDI and corresponding tests, SoftPC MIDI Compat if needed, Session private queue and tests, manifests, task records and product. |
| Applicable Rules | Task reading set, shared construction, platform and test ownership, naming, governance and qualification rules. |
| Verification | Focused controls, isolated schedules and frame costs, independent ten-directory import and full delivery from Emulator with both CPUs and all selected desktop and audio cases. |
| Expected Markers | No partial character across thaw, exact time bounds, no new registry behavior, offending graphs rejected, original scenarios retained. No false failure after retirement, no stale PCM completion, interruptible MIDI drain. |
| Asset Needs | Coordinator owns build/s28-final and run directories. P23 owns build/s28-p23. 6 GiB total, 20 min per job, 5 min idle. Preserve INIs, media and caches. |
| Reporting Requirements | Eight checks, old and new evidence, separate investigation and production dispositions, delivery and limitations. |
| Stop Conditions | Stop affected work on unapproved production scope, data risk, mixed ownership or unverified failures. |
| Exit Criteria | Approved changes and investigations verified and pushed, packages refrozen for owner acceptance. |
| Original Owner Request | 这样吧，先收口S27，然后准入S28，要求是按照最新各项规范审查公共10组件的代码质量和规范性，包括生产代码。修复需要做多少代码改动。好 按照你的意见来修复。生产代码的改动要先申报改动规模，还要防止防御性编程。其他我没意见。好，批准S28追加P4至P15，按照你的建议依次实施。P6仅完善契约，P13完整统一命名。P7至P9及P14先隔离实测，涉及生产代码修改另行申报。公共组件仅限本次整改解冻，采用多agent并行执行，严格落实八项质量规范，避免防御性编程，不降低有效测试覆盖，自行设定目标持续执行到全部完成，老规矩大五件套。好，批准S28追加P16至P21，按照你的建议依次执行。P16、P17直接实施，P18先隔离验证再实施，P19、P20先给我方案和实测结果，暂不修改生产代码。采用多agent并行执行，相关公共组件仅限本次整改解冻，严格落实八项质量规范，避免过度防御，保持架构统一、代码极简，不降低有效测试覆盖，老规矩大五件套。好，批准S28追加P22至P27，按照你的建议依次执行。采用多agent并行独立复审，P23先隔离预研，P24隔离验证通过后实施，P25、P26先审计，涉及生产代码修改另行申报改动规模。严格落实八项质量规范，避免过度防御，保持架构统一、代码极简，不降低有效测试覆盖，老规矩大五件套。好，批准P24按照方案B正式实施，补齐永久回归测试，保持架构统一、代码极简，避免不直观的位运算技巧。继续执行P25至P27，涉及生产代码修改仍需先申报原因和规模，老规矩大五件套。所有你发现的问题，批准你直接修复能减少代码规模的修复方案。 |
| Similar-Issue Sweep | Check input resets and replay, clock providers, registry constructors, failure schedules, final source and test membership, exact assertion calls and output roles. Trace wake targets, control waits, terminal audio disposal and the two Emulator borrowing and fault contracts. |
