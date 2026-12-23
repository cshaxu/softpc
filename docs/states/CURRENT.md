# Project Status

## Current Work

T106 open. S68 accepted and closed at 6035d409. S69 P1-P4 delivered at bac681fc. P5-P10 delivered for owner acceptance. Public packages frozen again.

## M9 T106 S69 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S68 and inserted S69. Public packages thawed only for platform boundaries. |
| Objective | Confine native implementations to Lib and Lib tests. |
| Non-goals | No guest changes, peer changes or new Linux implementations or Linux builds. |
| Reference Baseline | SoftPC 6035d409. |
| Candidate Proposal | [Platform boundaries](../proposals/platform-boundaries.md) |
| Files And ABI Surface | Public ten directories, corresponding checks, build and documentation. |
| Applicable Rules | Execution, architecture, coding, documentation, shared ownership and UI. |
| Verification | Owner and negative tests, independent export, full global delivery and dual publication. |
| Expected Markers | Preserve input, shutdown, ACK, focus, frame and capture behavior. |
| Asset Needs | Own build/s69, s69-window, s69-wtest, s69-console and delivery runs. Investigate after two minutes idle or 2 GiB. Preserve INIs and media. |
| Reporting Requirements | Eight quality areas, scope and tests. |
| Stop Conditions | Unexpected lifecycle, delivery or coverage failure. |
| Exit Criteria | Verify, push, refreeze and await owner acceptance. |
| Original Owner Request | 好，验收通过，收口S68，插入T106 S69，原有任务顺延。按照你的建议采用多agent并行实施公共组件平台边界统一，只有Lib允许平台相关实现，src和test一起治理，补齐programmatic门禁。公共十组件仅限本次整改解冻，严格落实八项质量规范，Linux暂不新增实现或编译，不降低有效测试覆盖，自行设定目标持续执行到全部完成，老规矩大五件套。 |
| Similar-Issue Sweep | Native headers, symbols, directories, build selection, links and fixtures across all five packages. |

## Current Technical Baseline

S69 P5-P10 full run-27441-29381 passed 245/245 (20 gates, 205 unit, 20 integration).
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
