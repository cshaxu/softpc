# Project Status

## Current Work

T107 S50 P8 through P14 delivered for owner review. Frozen production and public packages unchanged.

## M9 T107 S50 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | P1 through P7 accepted for publication. Owner approved P8 through P14 with isolated trials before adoption. |
| Objective | Reduce redundant L1 and L2 work with demonstrated benefit and retained coverage. |
| Non-goals | No production, public package or XP changes. P13 research only. |
| Reference Baseline | d1b6cec0 with S49 executable baseline 886d63dd. |
| Candidate Proposal | [Local test costs](../proposals/local-test-costs.md) |
| Files And ABI Surface | Local test drivers, local scheduling and evidence. No ABI changes. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md), [documentation](../rules/DOCUMENT.md). |
| Verification | Measure isolated variants, small and full qualification with four jobs and private desktops. |
| Expected Markers | 73 unit and 20 integration identities per baseline run. |
| Asset Needs | Existing media and disposable build/run-* and build/s50-* owned by this session. Stop on 120 s test inactivity or unexpected growth above 4 GiB. Remove after evidence extraction. |
| Reporting Requirements | Identify coverage, costs, overlap and realistic savings. |
| Stop Conditions | Unexpected drift, missing coverage or invalid measurement. |
| Exit Criteria | P13 report, both suite timings, eight-area review and verified full delivery. |
| Original Owner Request | 好，准入T107 S50，按照你的建议采用多agent并行审计L1和L2的测试效率及必要性，保持生产代码、公共十二目录和XP镜像冻结，先隔离实测，给我完整的保留、合并、删除、补充清单及预期收益，暂不实施。 Subsequent approval: 好，批准提交推送这两份审计文档，S50追加P8至P14，按照你的建议依次执行。采用多agent并行执行，保持生产代码、公共十二目录和XP镜像冻结，性能优化先隔离实测，确认有收益且不降低有效测试覆盖后再实施。P13先给我专项调查报告和优化建议。严格落实八项质量规范，保持四并发和隔离桌面，最后实测小全套和大全套各阶段槽秒及墙钟耗时。 |
| Similar-Issue Sweep | Review shared boot work, repeated waits, fixture ownership and scheduling across both tiers. |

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
