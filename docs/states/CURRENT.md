# Project Status

## Current Work

T107 S51 P13 through P21 review at 5e18070c. Test and gate delivery 878ae6f7 verified. Owner approved P13 and P14. Full verification complete, awaiting owner acceptance. P15 unchanged. Public packages refrozen.

## M9 T107 S51 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved P6 through P11 after P1 through P5. Owner added P12 to simplify local adapters. Owner authorized P13 through P21 with advance production estimates and isolated performance checks. Four slots and private desktops. |
| Objective | P6 coverage audit, P7 import, P8 desktop integration, P9 package policies, P10 obsolete wiring, P11 delivery, P12 outer gate consolidation. P13 task retirement, P14 paths and CRT, P15 tracing, P16 config fixtures, P17 large tests, P18 registration, P19 lexical checks, P20 scan reuse, P21 verification. |
| Non-goals | XP and external repositories remain frozen. No unrelated changes to public packages or guest behavior. |
| Reference Baseline | b955b968, S51 P5 full 254/254. NXVM 70fbdb6bd7. |
| Candidate Proposal | [Desktop and VGA timing](../proposals/desktop-vga-costs.md) |
| Files And ABI Surface | Six shared packages, local CI, tests, scripts and records. No product ABI change. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md), [documentation](../rules/DOCUMENT.md). |
| Verification | In-place independent 128/128, small 220/220, full 240/240. See proposal for P5 baseline and P11, P12, P21 and final P13/P14 evidence. |
| Expected Markers | Passing assertions, phase timings and cost attribution. |
| Asset Needs | Coordinator owns build/s51-check, build/s51-config, build/s51-sym and qualification runs. Four slots maximum, 120 s inactivity stop per probe, 2 GiB scratch limit. |
| Reporting Requirements | Separate measured causes, uncertainty and potential savings. |
| Stop Conditions | Fixture failure, changed baseline, or invalid measurement. |
| Exit Criteria | Measure both tiers by stage, review eight areas and verify remote delivery. |
| Original Owner Request | 好，验收通过，收口S50，准入T107 S51，采用多agent并行调查Console Broker偶发5秒异常和VGA脏区对齐验证的计算成本，保持生产代码、公共十二目录和XP镜像冻结，先隔离实测，找到确切原因，给我完整的调查报告和优化建议，暂不实施。随后批准 P2 至 P5，公共十二目录仅解冻必要的测试夹具及清单，实测小全套和大全套各阶段槽秒及墙钟耗时。追加 P6 至 P11 原样导入 NXVM 公共 AB 十二目录，适配外围，生产逻辑和 XP 镜像零修改，四并发隔离桌面，不降低有效覆盖。P12 清理外围重复验证和不合理适配。 |
| Similar-Issue Sweep | Separate supervisor, console and test work. Compare full and dirty routes on both CPUs. |

Owner accepted and closed [S50](../history/M9-T107-S50-local-test-costs.md) at a18a9c42.

Owner accepted and closed [S49](../history/M9-T107-S49-foundation-costs.md) at 886d63dd. Public packages remain frozen.

Owner accepted and closed [S48](../history/M9-T107-S48-half-cold-links.md) at 843db9e5.

Owner accepted and closed [S47](../history/M9-T107-S47-contract-review.md) at 7f8beb09.

Owner closed [S39 through S45](../history/M9-T107-S45-host-migration.md) at 67da0f8a.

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

S50 at a18a9c42 passed 234/234 small and 254/254 full.

S49 [full delivery](../history/M9-T107-S49-foundation-costs.md) at 886d63dd, 254/254 in 35.741 s before Git.

S47 P29 [full delivery](../history/M9-T107-S47-contract-review.md#p29-fit-the-restart-viewport) at 7f8beb09, 254/254.

S47 [P23 review](../history/M9-T107-S47-contract-review.md#p23-verification-and-eight-areas) at 259/259 full in 28.047 s before Git. Independent shared suite 145/145. Production sources unchanged.

S47 [P16 test ownership audit](../history/M9-T107-S47-contract-review.md#p16-layered-test-audit) is documentation only. The executable baseline remains 985afe5c.

M9 T107 S47 P10–P15 [host review](../history/M9-T107-S47-contract-review.md#p15-eight-areas) 259/259 full in 25.189 s before Git.

M9 T107 S47 P1–P9 [review](../history/M9-T107-S47-contract-review.md#p9-eight-areas) 259/259 in 27.909 s before Git. Independent shared suite 145/145.

M9 T107 S46 P14 [Full delivery](../history/M9-T107-S46-qualification-time.md#p14-verification-and-review) 259/259 in 26.526 s before Git. Single-slot tests throughout. Use nxvm32.exe, softpc32.dll and nxvm.ini together.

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
