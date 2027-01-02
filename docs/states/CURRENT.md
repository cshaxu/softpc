# Project Status

## Current Work

T107 remains open. S58 P10 awaits owner review. Production and public packages remained frozen. See [scope and limitations](../proposals/package-gates.md).

## M9 T107 S58 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner requested seven inside-out deliveries after S57 closure. |
| Objective | Make each dependency-closed selection own its compliance gates. |
| Non-goals | No product behavior, ABI, media or peer worktree changes. |
| Reference Baseline | 92eecf7f |
| Candidate Proposal | [Package-owned gates](../proposals/package-gates.md) |
| Files And ABI Surface | Public validation and manifests, App and repository gates, records and published pair. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md), [documentation](../rules/DOCUMENT.md). |
| Verification | Focused cases, small per P and global full. P9 targets both technical runs under 25 seconds and aims for 20 seconds warm full. |
| Expected Markers | Independent checks without product checkout, no loss of real coverage. |
| Asset Needs | Preserve INIs and media. Session owns build/s58 and delivery run children, logs and exit files, 480 seconds per job, 120 seconds idle, 4 GiB scratch. |
| Reporting Requirements | Commit, scope, coverage, timings and quality review. |
| Stop Conditions | Investigate failed gates, foreign edits or required behavior changes. |
| Exit Criteria | Seven original deliveries plus P8 through P10, full regression, clean up, refreeze for acceptance. |
| Original Owner Request | 由内向外确保组件复用内层测试基础并检查自身合规，每个 P 跑小全套，最后跑大全套。 |
| Similar-Issue Sweep | Compare standalone and embedded registration, source and build naming, frontend ownership and App checks across all seven owners. |

## P10 App test ownership

Owner authorized App test cleanup after P9. Freeze all twelve shared trees and production at 2ed0fa96. Use real lower components, retain provider isolation and independent App failure checks. Qualify with four slots on an isolated desktop. Measure small, full and warm test time separately.

Owner accepted and closed [S57](../history/M9-T107-S57-window-first-paint.md) at 451bfeca. Shared packages remain frozen.

Owner accepted and closed [S56](../history/M9-T107-S56-shared-import-audit.md) at 0e1701d6. Public packages remain frozen.

Owner authorized [S55](../history/M9-T107-S55-launcher.md) through closure. Windows qualification complete. Shared packages frozen.

Owner accepted and closed [S54](../history/M9-T107-S54-repository-review.md) at d8448f37. Public packages remain frozen.

Owner accepted and closed [S53](../history/M9-T107-S53-shared-contracts.md) at 63d63ae3. T107 remains open.

Owner approved progression from [S52](../history/M9-T107-S52-full-costs.md) at 22475961.

Owner accepted and closed [S51](../history/M9-T107-S51-desktop-vga-costs.md) at ea7c42c0.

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

S57 [Win32 first paint](../history/M9-T107-S57-window-first-paint.md#p3-delivery-and-review) at 451bfeca passed 228/228 in 48.11 s including both releases. The Lib source and test trees now carry the shared fix.

S55 [launcher delivery](../history/M9-T107-S55-launcher.md#p8-qualification) passed 238/238 in 30.961 s including both verified releases. See the observation limits in the record.

S54 [warm full delivery](../history/M9-T107-S54-repository-review.md#p7-acceptance) passed 226/226 in 25.667 s after 238/238 with forced selftests. Both releases verified.

S53 [repository checks](../history/M9-T107-S53-shared-contracts.md#p16-results) with 128 public, 73 local, 17 repository and 20 integration cases. Both publications verified.

S51 at ea7c42c0 passed 240/240 full and 128/128 standalone.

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
