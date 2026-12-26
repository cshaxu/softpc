# Project Status

## Current Work

M9 T107 S27 P2 delivered for owner acceptance. Shared components refrozen. Production stayed frozen.

[S26](../history/M9-T107-S26-application-platform.md) closed under owner delegation at 10b2b609. Shared components and XP sources frozen.

Owner accepted and closed [S25](../history/M9-T107-S25-test-driver-costs.md) at c7660ab1. Shared components frozen.

Owner accepted and closed [S24](../history/M9-T107-S24-construction-publication.md) at 8d0d13b7. [S23](../history/M9-T107-S23-initial-fullscreen.md) closed under owner authorization at 20ebddec. Owner accepted [S22](../history/M9-T107-S22-dsp-reset.md) at e30acaf9.

## Current Technical Baseline

M9 T107 S27 on Windows x86 SPC386 and SPC486. Global full 250/250 (210 unit, 20 integration, 20 checks), 73.38 s before Git handoff. Both releases verified SHA-256 6fdd11773fece594a058550e56816ab586e3f13e32d18d704e69479bca419347 with INIs preserved.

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

## M9 T107 S27 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved Td rules followed by T107 S27 test ownership review and enforcement. Owner approved P2 to correct all five remaining groups. |
| Objective | Correct the five test ownership groups from Lib Base through App, including proof of coverage and permanent guards. |
| Non-goals | No production source, XP mirror, template, media or peer edits. Only test corrections in shared packages. |
| Reference Baseline | P1 at 4fe36087 with rules at 41887c24. |
| Candidate Proposal | [Test correspondence](../proposals/test-correspondence.md) |
| Files And ABI Surface | Test-only ownership, shared and private test fixtures, test manifests, CMake, repository checks, task records and verified release. |
| Applicable Rules | Task reading set including execution, documentation, architecture and coding. |
| Verification | Five ownership groups resolved. Independent probes, both CPU profiles, full 250/250 and both releases passed. See the proposal for retries and the dependency review. |
| Expected Markers | Unique source owners, matching test privileges and behavior, no coverage loss. |
| Asset Needs | Coordinator owns disposable build/s27* and qualification outputs only, 8 GiB, 30 minutes per job, 5 minutes idle. |
| Reporting Requirements | Scope, findings, corrections, remaining constraints, verification and remote revision. |
| Stop Conditions | Frozen changes, weaker coverage or unresolved failures. |
| Exit Criteria | All five P1 findings have tested receivers, no production changes or lost coverage, public packages refrozen and delivered for owner acceptance. |
| Original Owner Request | 我们最新的test的引用和测试内容范畴和src要严格对应。批准 请你执行。批准S27追加P提交，按照从内层到外层的顺序，把剩余五组测试归属问题全部治理干净。公共十组件仅限本次测试整改解冻，生产代码保持冻结。采用多agent并行执行，严格落实八项质量规范，补齐programmatic门禁，不降低有效测试覆盖，自行设定目标持续执行到全部完成，老规矩大五件套。 |
| Similar-Issue Sweep | Compare ownership across rules, layout, actual test bodies, fixtures and target edges. |
