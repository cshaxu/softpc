# Project Status

## Current Work

T106 open. S78 accepted and closed at 0c50225a. S79 P9-P15 verified, awaiting owner acceptance. Shared packages frozen.

## M9 T106 S79 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S78 and admitted S79 and approved P2-P8 plus priority PC Hotkey independence. Owner extended S79 for inside-out dependency fixes. |
| Objective | Audit build, test and delivery orchestration, redundant gates, invalidation, cache use and link fanout. |
| Non-goals | No rule, peer, guest, INI, media or mirror changes. |
| Reference Baseline | 06c4121e and the retained Windows Release evidence. |
| Candidate Proposal | [Build and verification audit](../proposals/build-verification-review.md) |
| Files And ABI Surface | PC policy ownership and tests, qualification scripts, build graphs and gates. |
| Applicable Rules | Execution, documentation, architecture, coding and current design. |
| Verification | Inspect source, generated graph and preserved timings. Check documentation governance and links. Prove isolated Hotkey and performance candidates, then shared export and full global delivery. |
| Expected Markers | Distinguish duplicate execution from independent scopes and archive edges from extracted members. |
| Asset Needs | Disposable build/s79* directories and existing qualification assets. |
| Reporting Requirements | Recommendations in priority order with evidence, limitations and all eight quality criteria. |
| Stop Conditions | Reject unproven performance changes and preserve coverage. |
| Exit Criteria | Publish, qualify, review, push and refreeze pending owner acceptance. |
| Original Owner Request | 好，验收通过，收口S78，准入T106 S79，按照既定规划采用多agent并行审计全仓构建、测试及交付脚本，重点调查重复门禁和链接失效范围，严格落实八项质量规范，先给我完整的审计报告和优化建议，暂不实施。好，批准S79追加P2至P8，按照你的建议依次实施。采用多agent并行预研，主会话负责复核、验证和合入。相关公共组件仅限本次整改解冻，严格落实八项质量规范，不降低任何有效验证要求。性能优化先隔离实测，确认有收益且不影响正确性后再实施。自行设定目标持续执行到全部完成，老规矩大五件套。优先解决 Hotkey 对完整 Product 和 Debugger 的源码及构建依赖，Entry 嵌套组装 Command 和 Hotkey。优先级按照内层到外层顺序排列。按照你的发现和建议，多agent并行解决。 |
| Similar-Issue Sweep | Global, layered, standalone and CI workflows, registration, fixtures, gate self-tests, delivery and cleanup. |

## Current Technical Baseline

S79 [P9-P15 dependency review](../proposals/build-verification-review.md#p9-p15-dependency-review) at d9b664e4 passed 138 standalone and 242 global registrations with dual publication.

S79 [P2-P8 verification](../proposals/build-verification-review.md#p2-p8-verification) passed 242 global and 138 independent registrations.

S78 [P9-P13 verification](../history/M9-T106-S78-test-review.md#p9-p13-symbol-alignment) passed 138/138 independently and 245/245 globally with dual publication. Production unchanged.

S78 [test ledger](../history/M9-T106-S78-test-review.md#coverage-ledger) at ef926776. 245 registrations and 260 tracked test paths reviewed. [P2-P8 verification](../history/M9-T106-S78-test-review.md#p2-p8-verification) passed 138/138 standalone and 245/245 globally with dual publication.

S77 [P9 shared symbols](../history/M9-T106-S77-product-review.md#p9-shared-symbol-ownership) verified 138/138 standalone and 245/245 globally. [P8 rename](../history/M9-T106-S77-product-review.md#p8-rename) verified independently and globally. [P2-P7 verification](../history/M9-T106-S77-product-review.md#p2-p7-verification) passed 245/245 with dual publication. Owner rejected temporary files. Keep existing streaming overwrite.

S76 [P1 audit](../history/M9-T106-S76-machine-review.md#p1-audit) at 838c026e. [P2-P9 verification](../history/M9-T106-S76-machine-review.md#p2-p9-verification) passed 245/245 with dual publication. Historical restart CLS remains unresolved.

S75 [P1 delivery](../history/M9-T106-S75-pc-policy.md#p1-delivery). Global 245/245 and independent PC package 10/10. Both releases verified.

S74 [P2-P8 verification](../history/M9-T106-S74-compat-review.md#p2-p8-verification) completed after P1 approval. Full from app-softpc passed 107/107 with dual publication. XP mirror and templates unchanged.

S73 [P2-P7 verification](../history/M9-T106-S73-pc-product-review.md#p2-p7-corrections-and-verification). Full from Emulator run-9877-14479 passed 153/153. Both releases match and INIs preserved.

S73 P1 [audit](../history/M9-T106-S73-pc-product-review.md#p1-findings-and-decisions) completed. Existing Release selection 11/11. Isolated probes confirmed cancellation order, prompt mismatch and two missing link rejections. No product changes.

[S72](../history/M9-T106-S72-debug-product-review.md) accepted and closed at 3ad2a917. S72 P2-P6. [Delivery review](../history/M9-T106-S72-debug-product-review.md#p2-p6-delivery-and-eight-area-recheck) at run-6004-13621 passed 129/129 from x86-debug. Both releases SHA-256 82b0ff76a8381817be23479545d370a8df0fca2cd24cb7afeb4f8c3c9626f3b5. Both INIs preserved.

S72 P1. [Review evidence](../history/M9-T106-S72-debug-product-review.md#p1-findings-and-consumer-evidence) includes three Product unit passes and one command-provider integration pass, with separate fixture discrepancies. P1 research only.

[S71](../history/M9-T106-S71-xasm32-review.md) P1-P2 accepted and closed at ca7f0c61. S71 P2. Owner approved test/lib checker and manifest only, plus joint P1-P2 delivery to main. Full run-1758-32629 passed 245/245 (20 gates, 205 unit, 20 integration). Configure 2.395 s, cached builds 2.899 and 2.757 s, publication 2.028 s, tests 39.151 s. Both releases SHA-256 4e74098f5f7134c7e63eee268b20a5d5411ca88ee02c0ee93b058e211f37fcdc. Both INIs preserved. See the [P2 review](../history/M9-T106-S71-xasm32-review.md#p2-verification-and-eight-area-review).

S71 P1. Three existing xasm32 Release tests passed. Separate public API probes exposed length, unsupported dispatch and paragraph handling discrepancies. A registration probe identified a unit link ownership gap. See the [audit and design](../history/M9-T106-S71-xasm32-review.md#p1-findings-and-consumer-evidence). No product change.

[S70](../history/M9-T106-S70-emulator-review.md) P1-P22 accepted and closed at 61d562fa. Public packages frozen. See the [remaining sequence](../history/M9-T106-S70-emulator-review.md#owner-approved-sequence) for S71-S79. P15-P22 verification follows. Independent export 138/138. Full run-22888-31100 passed 245/245 (20 gates, 205 unit, 20 integration). Configure 1.915 s, cached builds 33.609 and 2.543 s, publication 1.671 s, tests 50.080 s. Both releases SHA-256 68b540b1ff92089f3960bae9998331aab7d54dd3c3d5584cdc0ca8067bb27c93. Both INIs preserved.

S70 P14. Exact symbol checks and negative controls. Independent export 138/138. Full run-15883-11673 passed 245/245 (20 gates, 205 unit, 20 integration). Configure 1.861 s, cached builds 2.483 and 2.358 s, publication 1.683 s, tests 37.485 s. Both releases SHA-256 0d6ab6d941004699b8dc65c6c0366babcf6920eb159594bd94181f461e3ac620. Both INIs preserved. No production source changes.

S70 P10-P13. Origin and frame publication contracts require joint import and rebuild. See the proposal for eight-area review, measured size and peer migration. Independent export 138/138. Full run-12402-22671 passed 245/245 (20 gates, 205 unit, 20 integration). Configure 1.931 s, cached builds 29.654 and 2.396 s, publication 1.696 s, tests 45.091 s. Both releases SHA-256 0c3a3c32117af3a969411ec0fa083f974870e4ebd7f5091db32cd955c86fc305. Both INIs preserved.

S70 P1-P9. KVM routes host surfaces. Session coordinates Machine and Control with one delivery contract. See the S70 record for eight-area review and migration evidence. Isolated P2-P6 and final ten-directory export both passed 138/138. Full run-7050-2449 passed 245/245 before refinement. Final full run-7954-30638 passed 245/245 (20 gates, 205 unit, 20 integration). Configure 1.706 s, cached builds 8.783 and 2.140 s, publication 1.657 s, tests 38.328 s. Both releases SHA-256 404501ef1656115d302f0fe87325ca113e7458fb8151fbf87826902e9a8a85a6. Both INIs preserved. No later S admitted.

[S69](../history/M9-T106-S69-platform-boundaries.md) accepted and closed at bfa5ff06. Public packages frozen. P5-P10 full run-27441-29381 passed 245/245 (20 gates, 205 unit, 20 integration).
Configure 1.875 s, cached builds 2.461 and 2.333 s, publication 1.653 s, tests 38.254 s.
Both releases SHA-256 9edb2ddf7bc1047440bfe7d987e9867a49f62bd0fe7f419da54b5799b113645e. Both INIs preserved.

S69 full run-22533-29150 passed 245/245 including 20 gates, 205 unit and 20 integration tests.
Configure 1.943 s, cached builds 2.949 and 2.455 s, publication 1.725 s, tests 37.649 s.
Both releases SHA-256 6c4761996faf91a25039ad91e9abd350758c761993b812415eba08c22f73b27f. Both INIs preserved.

[S68](../history/M9-T106-S68-emulator-quality.md) P12-P13 full from KVM 192/192 and independent export from KVM 85/85. Both releases SHA-256 dd1d000d1b3f20c6570c37a24f11b14eb879246fc12515e1e1be618bba5405ed.

S68 P7-P11 full from Emulator 153/153 and independent Emulator 24/24. Both releases SHA-256 86adca45de77e9f2b27fd6010a86841a237183b14b06b32a5efc981a462ac5dc.

S68 P1-P6 full from Emulator 153/153 and independent Emulator 24/24. Both releases SHA-256 008f55476d7cfff39fa869cffcd3f742a0c21cb6ecd98d4bd34c6587f9406444.

[S67](../history/M9-T106-S67-kvm-quality.md) accepted through P18 at f24801f8. Full 243/243 and isolated export 136/136.

[S66](../history/M9-T106-S66-lib-quality.md) accepted through P11 (8e49b485), full 243/243.

[S65](../history/M9-T106-S65-kvm-frontend.md) accepted through P89 (b1e72c7b), shared 136/136 and full 243/243.

[S64](../history/M9-T106-S64-kvm-contracts.md) accepted and closed through P18 (e6645bad). Shared components remain frozen.

[S63](../history/M9-T106-S63-storage-contracts.md) accepted and closed through P9 (61ff3c96). Shared components remain frozen.

[S62](../history/M9-T106-S62-lib-contracts.md) accepted and closed through P16 (f93d6410). Shared components remain frozen.

[S61](../history/M9-T106-S61-lib-console-broker.md) accepted and closed through P9 (c3a5f8ae). Shared components remain frozen.

[S60](../history/M9-T106-S60-lib-console.md) accepted and closed through P7 (47c5558b). Shared components remain frozen.

[S59](../history/M9-T106-S59-ui-selection.md) accepted and closed through P4 (4b40e390). Shared components remain frozen.

[S58](../history/M9-T106-S58-lib-base.md) accepted and closed through P21 (33768d48). Shared components remain frozen.

[S57](../history/M9-T106-S57-types.md) accepted and closed through bb993c0f.

[S56](../history/M9-T106-S56-library.md) accepted and closed through a493281b.

[S21](../history/M9-T106-S21-debug-transfers.md) accepted at 9f4d22cd.
[S22](../history/M9-T106-S22-guest-profile.md) accepted at 7eed3f51.
[S23](../history/M9-T106-S23-guest-throughput.md) accepted at 6f71205f.
[S24](../history/M9-T106-S24-pit.md) accepted at 7b8b7384.
[S25](../history/M9-T106-S25-pit.md) accepted at 97253c2f.
[S26](../history/M9-T106-S26-me.md) accepted and closed through 3762a972.
[S27](../history/M9-T106-S27-qualification.md) accepted and closed through 2a6668a6.
[S28](../history/M9-T106-S28-win95-navigation.md) accepted and closed through 5ff765d6.
[S29](../history/M9-T106-S29-host-stalls.md) accepted at cf93b6db.

[S30](../history/M9-T106-S30-daily-qualification.md) accepted and closed at d697b936.

Shared components are frozen again after S34 verifier work. XP inventory at S24 was 640 sites and 4025 lines. S25 P1 had 653 sites and 4095 lines. S25 P2 had 652 sites and 4089 lines. S29 P3 had 650 sites and 4086 lines. S37 P1 had 651 sites and 4093 lines. S38 P2 has 652 sites and 4096 lines. S43 P1 had 653 sites and 4098 lines. S45 P3 and P5 had 654 sites and 4103 lines. S62 P15 has 654 sites and 4104 lines. S62 P16 has 657 sites and 4116 lines.

[S31](../history/M9-T106-S31-unit-ownership.md) accepted and closed at 019bbd31.

[S32](../history/M9-T106-S32-delivery.md) accepted and closed at 97f45030.

[S33](../history/M9-T106-S33-layer-selection.md) accepted and closed at 67295361.

[S34](../history/M9-T106-S34-verifier-efficiency.md) accepted and closed at ac7526e3.

[S35](../history/M9-T106-S35-restart-template-timing.md) accepted and closed at b12d539e.

[S36](../history/M9-T106-S36-build-reuse.md) accepted and closed through b1bf79e7.

[S37](../history/M9-T106-S37-physical-word.md) closed at 6ef59f75.

[S38](../history/M9-T106-S38-physical-store.md) accepted and closed through 227cf232.

[S39](../history/M9-T106-S39-test-link-reuse.md) accepted and closed at 4344b877.

[S40](../history/M9-T106-S40-cleanup-batching.md) accepted and closed at d299a1a7.

[S41](../history/M9-T106-S41-qualification-budget.md) accepted and closed through cdfa7f91. Retain C2.

[S42](../history/M9-T106-S42-guest-and-delivery.md) accepted and closed through a848ef93 with P3 research through 63d6fa4c. Shared components remain frozen.

[S43](../history/M9-T106-S43-delivery-recheck.md) accepted and closed through 799d3a35.

[S44](../history/M9-T106-S44-unit-link-scope.md) accepted and closed through 91d72164.

[S45](../history/M9-T106-S45-startup-audio.md) accepted and closed through 34268e52. Shared components are frozen.

## Recent M9 Closures

| Task | Closure |
| --- | --- |
| T105 | [Completion audit](../history/M9-T105-completion-audit.md) |
| T104 | [Completion audit](../history/M9-T104-completion-audit.md) |
| T103 | [Completion audit](../history/M9-T103-completion-audit.md) through S4 P7 at 39dd22cd. |
| T102 | [Completion audit](../history/M9-T102-completion-audit.md) through S4 P155 at d4a32426. |
| T101 | [Completion audit](../history/M9-T101-completion-audit.md) through S16 at a4783b2b. |
| T100 | [Completion audit](../history/M9-T100-completion-audit.md) through P58 at 9c90597b. |

## Recent Governance

- [Td S36](../history/M9-Td-S36-construction-contracts.md) completed at 6e36e368.

- [Td S35](../history/M9-Td-S35-kvm-tier.md) completed at 7d462d8b.

- [Td S34](../history/M9-Td-S34-quality-symmetry.md) completed at 43c25b92.

- [Td S33](../history/M9-Td-S33-layer-rules.md) completed at 664ff3d1.

- [Td S32](../history/M9-Td-S32-delivery-rules.md) completed at cca49e63.

- [Td S31](../history/M9-Td-S31-mirror-evidence.md) completed at 80e3befc.
- [Td S30](../history/M9-Td-S30-header-inventory.md) accepted and closed.

- [Td S29](../history/M9-Td-S29-documentation.md) accepted and closed.
