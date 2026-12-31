# Project Status

## Current Work

Owner closed [S39 through S45](../history/M9-T107-S45-host-migration.md) at 67da0f8a. T107 open. S46 P1 delivered at 603721c4. P2 delivered, shared fixtures frozen again. S46 P4–P10 delivered at c4b5e241. P11–P13 delivered, pending owner acceptance. Shared packages frozen again.

## M9 T107 S46 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S45 and admitted S46. P11–P13 authorized for isolated proof, scheduling and review. One slot per test. Only the Lib Types layout registration in test/lib and its manifest may change in shared packages. P4–P10 authorized after P3. Isolate P6 and P7 first, study P8 and P9 before decisions. Production changes require separate approval. P2 approval limited to Lib and KVM retirement fixtures and manifests. |
| Objective | Global full technical verification below 30 seconds without redundant I/O or computation. P4–P10 target stable sub-25 s delivery without coverage cuts. |
| Non-goals | No production, other shared Corpus, mirror, configuration or guest changes. Remove redundant probes and repeated stress iterations, retain distinct scenarios. |
| Reference Baseline | 67da0f8a, 53.682 seconds before Git. |
| Candidate Proposal | [Qualification time](../proposals/qualification-time.md) |
| Files And ABI Surface | Repository delivery and test orchestration, product tests and documents. No ABI changes. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md), [documentation](../rules/DOCUMENT.md). |
| Verification | Profile global full, isolate bottlenecks, verify schedule and results on full delivery. |
| Expected Markers | Exact inventory, both profiles, fresh pair, preserved INIs, no duplicate jobs. |
| Asset Needs | S46 owns build/s46 and its run-* evidence. 2 GiB, 5 min without progress per job, named logs and exit files under s46. |
| Reporting Requirements | Timings, work counts, eight checks and residual cost. |
| Stop Conditions | Stop on configuration or media drift, lost coverage or unsafe overlap. |
| Exit Criteria | Report measured full wall time and blocking constraints if above target. Review and verify remote. |
| Original Owner Request | 好，验收通过，收口S45，保持T107开放。准入S46，挑战:技术验证耗时压缩到30s以内，不得增加重复IO、重复计算。第一性原理找出所有没有真正必要性的测试予以删除。该合并的合并 该精简的精简 覆盖真实有意义的测试场景。批准，仅解冻相关测试与清单。好，S46追加P3，采用多agent并行预研如何将全仓大全套技术验证稳定压缩到25秒以内，先隔离实测，不增加重复IO和计算，不降低有效测试覆盖，给我完整的优化方案和预期收益，暂不实施。好，批准S46追加P4至P10，按照你的建议依次执行。采用多agent并行预研，P6、P7先隔离实测，P8、P9先深入调研，涉及生产代码修改另行申报原因和规模。严格落实八项质量规范，不增加重复IO和计算，不降低有效测试和门禁覆盖，自行设定目标持续执行，老规矩大全套。好，批准S46追加P11至P13，按照你的建议依次实施。采用多agent并行预研，保持生产代码和公共十组件冻结，先隔离实测，确认有净收益后再实施。严格落实八项质量规范，保持架构统一、代码极简，不增加重复IO和计算，不降低有效验证覆盖，老规矩大全套。单个测试不得占用多槽。仅解冻该注册和清单，所有入口统一单槽。 |
| Similar-Issue Sweep | Inspect configuration, build, publication, checks, shared and product tests and handoff boundaries. |

Owner accepted and closed [S38](../history/M9-T107-S38-host-probe.md) at 28711cc9.

Owner accepted and closed [S37](../history/M9-T107-S37-test-tiers.md) at e74ecf42. Public packages remain frozen.

Owner accepted and closed [S36](../history/M9-T107-S36-mirror-review.md) at d08d2306. Public packages remain frozen.

Owner accepted and closed [S35](../history/M9-T107-S35-repository-acceptance.md) at c9e44405. Public packages remain frozen.

Owner accepted and closed [S34](../history/M9-T107-S34-lib-layout-cost.md) at 07079726. Public packages frozen.

Owner accepted and closed [S33](../history/M9-T107-S33-shared-contracts.md) at 60497a38. Public packages remain frozen.

Owner accepted and closed [S32](../history/M9-T107-S32-restart-pressure.md) at a84f729a.

Owner accepted and closed [S31](../history/M9-T107-S31-win31-echo.md) at ee824a51.

Owner accepted and closed [S30](../history/M9-T107-S30-shared-unit-ownership.md) at ece3e8ed. Shared packages remain frozen.

Owner accepted and closed [S29](../history/M9-T107-S29-synchronization-contracts.md) at 6fdc0fdd.

Owner accepted and closed [S28](../history/M9-T107-S28-shared-quality-review.md) at d330d905.

Owner accepted and closed [S27](../history/M9-T107-S27-test-correspondence.md) at c00a30a7. The shared packages remain frozen.

[S26](../history/M9-T107-S26-application-platform.md) closed under owner delegation at 10b2b609. Shared components and XP sources frozen.

Owner accepted and closed [S25](../history/M9-T107-S25-test-driver-costs.md) at c7660ab1. Shared components frozen.

Owner accepted and closed [S24](../history/M9-T107-S24-construction-publication.md) at 8d0d13b7. [S23](../history/M9-T107-S23-initial-fullscreen.md) closed under owner authorization at 20ebddec. Owner accepted [S22](../history/M9-T107-S22-dsp-reset.md) at e30acaf9.

## Current Technical Baseline

M9 T107 S46 P11–P13 [Full delivery](../proposals/qualification-time.md) 259/259 in 29.485 s before Git. Single-slot tests throughout. Use nxvm32.exe, softpc32.dll and nxvm.ini together.

M9 T107 S37 P12 [Two suites](../history/M9-T107-S37-test-tiers.md#p12-two-suites-and-early-l0-trial) small 233/233 and full 254/254. Keep P11 scheduling after the isolated comparison.

M9 T107 S36 P2 [PIC poll](../history/M9-T107-S36-mirror-review.md#p2-pic-ocw3-poll) full from app-softpc 114/114, 46.97 s technical delivery.

M9 T107 S35 P8 [full from Lib](../history/M9-T107-S35-repository-acceptance.md#p8-delivery-and-review) 254/254, 31.42 s tests and 46.67 s technical delivery.

M9 T107 S34 P9 [shared acceptance](../history/M9-T107-S34-lib-layout-cost.md#p9-shared-acceptance) standalone 143/143 in 18.50 s median including setup with four slots. Full 254/254 from Lib.

M9 T107 S34 P8 [full from Lib](../history/M9-T107-S34-lib-layout-cost.md#p8-qualification) 254/254, standalone 143/143, serial hot selftest median 1.99 s and maximum 2.33 s.

M9 T107 S33 P5 [full from Lib](../history/M9-T107-S33-shared-contracts.md#p5-qualification-and-eight-area-review) 254/254 and standalone import 143/143.

M9 T107 S32 P5 [App qualification](../history/M9-T107-S32-restart-pressure.md#s32-p5-driver-repair) 114/114 from app-softpc, shared packages unchanged.

Previous M9 T107 S31 P2 [App qualification](../history/M9-T107-S31-win31-echo.md#p2-repair-and-review) 114/114 from app-softpc with unchanged shared packages.

Previous global baseline M9 T107 S30 P1 Windows x86 SPC386 and SPC486. Full 254/254 in 59.53 s before Git. Both releases verified SHA-256 232377b14f1abb5d3ad0492d8899bef17c2f4915145fc33286fc29f3e8868080 with INIs preserved. See [qualification](../history/M9-T107-S30-shared-unit-ownership.md#p1-verification-and-eight-checks).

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
