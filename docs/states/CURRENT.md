# Project Status

## Current Work

S39 through S44 complete. S45 P1 qualified at 237fe0be. P2 delivered at f0b3ee94. P3 delivered at ee99e7a2. P4 delivered at 5a81c583. P5 audit complete. P6 through P11 delivered at 04f10fd7. P12 delivered at 9dbc5b74. P13 accepted at 169113c4. P14 through P21 verified in run-128-16200. P22 verified in run-3504-21700. P23 audit complete at 3aef6eed. P24 through P27 verified in run-11002-25737. P28 verified in run-11887-22203. All ten shared directories refrozen. S45 awaits owner acceptance. T107 open.

## M9 T107 S45 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner authorized S39 through S45 in order, including rule changes and conversion of both original INIs. Owner added P2 through P12 for verifier I/O and measurement, then P13 to audit and import NXVM T623 S6. Owner approved P14 through P21 for test I/O and redundant checks. P22 removes repeated checks within this invocation. P23 covers measurement only. Owner approved P24 through P27 to retire repeated consumer builds and P28 to remove the synthetic front end and narrow policy and link tests. |
| Objective | Qualify both releases, old guests, shared imports and the final change ledger. P2 uses memory for non-filesystem unit inputs and outputs and reduces unnecessary file work. |
| Non-goals | No new CPU, XP changes, peer edits, media writes or unrelated shared edits. |
| Reference Baseline | SoftPC 28711cc9 and read-only NXVM 48aafd0e55. |
| Candidate Proposal | [Host migration](../proposals/host-migration.md) |
| Files And ABI Surface | Product, host imports, tests, scripts, docs and release pair. P13 ABI 0.5.623.6 from NXVM 02a2b3b610 against SoftPC 9dbc5b74, IBMPC Product, host, DLL adapter, tests and gates. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md), [documentation](../rules/DOCUMENT.md). |
| Verification | Targeted checks per step, final full suite for the coordinated candidate. Isolate each candidate before adoption, preserve coverage and run full delivery. P5 reconciles all 143 L0 commands with four-slot job counters and isolated probes. |
| Expected Markers | i386 pair, clean service maps, unchanged firmware and working guests. |
| Asset Needs | Convert adjacent INIs once. Overlay only. Disposable build/host-import. P14 through P21 own build/s45-io for local measurements and probes, limited to 1 GiB and 10 min without progress. P22 uses build/s45-once under the same limits. P23 owns build/s45-p23 and P24 through P28 own build/s45-final under those limits. |
| Reporting Requirements | Eight areas, measured tests, change scope, failures and limitations. |
| Stop Conditions | Stop on unexpected changes to user data or frozen code. Preserve real filesystem cases, meaningful link controls, independent import and functional coverage. |
| Exit Criteria | Record focused proof, review final pair and verify main. |
| Original Owner Request | 审计最新公共十组件看看是否可以原样导入 然后导入exe-nxum，并且开始按照你的路线适配实现重构。授权整轮推进并同步规范。现有的softpc.ini不用保留了，直接给我转换成新的nxvm.ini。P2 我的目标是：非文件系统的单元测试，输入输出应当使用内存而不是文件系统；文件系统的单元测试也应当删减不必要的文件读写。对；然后，文件系统的真实操作，全部使用ramdisk，不要写入我的真实本地磁盘。准入新P任务治理。后续修订：算了别搞RAM盘了，就和现在一致。真要验证单独编译的能力，为什么非要复制？不能直接原地测试？你把它改成这个方案。P3 生产代码保持冻结，不降低任何有效测试和门禁覆盖，目标是每轮创建文件数降至仅文件系统必要的测试。严格落实八项质量规范，实测优化前后的文件读写和耗时变化，老规矩大全套。P4 在S45追加P任务，按照你的建议从内到外依次治理这七项问题。先隔离实测，确认有收益且不降低任何有效验证要求后再实施，严格落实八项质量规范，避免引入额外的缓存框架和状态复杂度，老规矩大全套。P5 采用多agent并行进行公共十组件测试的I/O归因审计，查清楚这34858次读取和88.80MB到底用在哪里，哪些属于重复和不必要的读取，给我完整的实测报告和优化建议，暂不实施。P6至P11 采用多agent并行执行，生产代码保持冻结，先隔离实测，确认有收益且不降低任何有效测试和门禁覆盖后再实施。严格落实八项质量规范，避免引入额外的缓存框架和状态复杂度，实测优化前后的I/O和耗时变化，老规矩大全套。P12 删除公共测试的工具二进制摘要检查，保留源码、编译配置和链接契约。你把它给我处理干净。P13 还有，nxvm的S6对公共十组件和exe-nxvm做了改动，需要你审计并导入。P14–P21 按照你说的做。彻底清理防御式编程的遗毒。保留独立验证进程，清理各进程内部的重复读取和计算，严格落实八项质量规范，不降低有效验证覆盖，老规矩大全套。完成后将公共十组件认定为Corpus基线并重新冻结。P22 前一个阶段验证过的内容，后一个阶段不得再验；对于热执行，如果本次未验过，才能再验。加入P任务去做！仅解冻 test/lib 对应脚本和清单。好。不仅公共组件，外层所有组件一起纳入审计！S45追加P23，采用多agent并行调查四个独立消费端的冷启动成本，重点核实ccache命中情况、重复编译和I/O来源，看看能否直接复用已有构建图。先隔离实测，给我完整的调查报告和优化建议，暂不实施。好，批准S45追加P24至P27，按照修订后的方案依次实施。相关公共组件仅限本次整改解冻，生产代码保持冻结，采用多agent并行执行，严格落实八项质量规范，删除不必要的重复验证和缓存管理，保留必要的功能及依赖门禁覆盖，实测整改前后的冷热运行时间和I/O变化，老规矩大全套。好，授权你转交主会话，S45追加P28，按照你的建议删除Frontend Link，重新划分Hotkey Policy和Entry Policy的测试职责，精简两项Forbidden Link，保留必要的依赖门禁覆盖，严格落实八项质量规范，老规矩大全套。 |
| Similar-Issue Sweep | Inspect registrations, path and symbol owners, exports, loaders, stamps, configuration, packaging and service imports. P6 through P11 trace verifier reloads, per-layer scans, fingerprints and standalone fail paths. P2 covers native files, CRT streams, verifier fixtures, CTest scratch and nested consumer builds. |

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

M9 T107 S45 P1 [Host and backend](../proposals/host-migration.md#s45-qualification) full 261/261 in 67.16 s. Use nxvm32.exe, softpc32.dll and nxvm.ini together.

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
