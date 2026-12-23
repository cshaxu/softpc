# Project Status

## Current Work

T106 remains open. S62 P1–P16 delivered for owner review. Shared components frozen again.

## M9 T106 S62 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner extended S62 after P4. The Lib exception applied only to P5–P7 and affected clients. Owner approved P8 joint implementation, limited to Lib presentation and Emulator with affected consumers. UI and Machine are peers below Session. Owner approved P10–P13 after design P9. Lib exception only for Audio and affected consumers. Owner approved P14 isolated diagnosis and then P15–P16 for HLT and polling. |
| Objective | Simplify from Types outward and verify eight quality areas. Track the 50% challenge without hiding costs. |
| Non-goals | No edits to reference repositories, guest media or INI. Preserve semantics, test coverage and platform support. |
| Reference Baseline | Extension from SoftPC 4e127a1f. NXVM 6ead06755 and NTVDM64 7156d6f43b are read-only working-tree references. |
| Candidate Proposal | [Four Lib owners](../proposals/lib-contracts.md) |
| Files And ABI Surface | Types and Base retain A. Audio and Storage own production, tests and manifests. P8 starts from db0e5ad2. Console, Broker, KVM Base, Console and Window, Emulator UI and affected consumers, tests, checks and manifests only. P10–P13 start at 962dd732. Audio source, tests, manifests and affected callers only. Preserve both platform contracts. P15–P16 from 580759e9 cover only c_main.c, nt_sbdsp.c, matching tests, ledger, manifests and delivery. |
| Applicable Rules | Execution, documentation, architecture, coding, shared ownership and UI. |
| Verification | Parallel design review, focused checks, standalone package, full cached dual publication and complete tests. Use controlled Git handoff. |
| Expected Markers | Coverage ledger, boundaries, projected deltas, constraints and validation matrix. |
| Asset Needs | Coordinator owns build/s62 and associated delivery run-* logs and exit files. 3 GiB, ten minutes per job, investigate two minutes without progress. |
| Reporting Requirements | Eight review dimensions, net code and test costs, external handoff and coverage limits. |
| Stop Conditions | Reject semantic regressions, unsupported performance claims and out-of-scope edits. |
| Exit Criteria | Record P5 A decision, qualify P6 Audio and P7 Storage, verify publications and remote, qualify P8 with peer boundaries and full delivery. P9 compares Audio contracts, accounting models, migration costs and qualification requirements. P10–P13 require isolated benefit before adoption, Win95/Me rechecks and full delivery. P14 compares 962dd732 and 19b059a6 for WinMe DMA bytes and empty refills, with recommendations and limits. Verify IRQ return after HLT, DOS polling cost and Me playback with isolated probes and separate App-outward full deliveries. |
| Original Owner Request | 好，收口S61，准入T106 S62，按照你的建议采用多agent并行联合审计Types、Base、Console和Console Broker，允许重新设计接口契约和调整组件职责，核实三仓实际消费者，从第一性原理出发，重点消除防御性编程和上下游重复逻辑。先给我完整的精简方案、预计代码规模和圈复杂度变化，暂不实施。我的目标是代码量砍半。 |
| Similar-Issue Sweep | Trace state and failure ownership across native, common and outer layers, including tests that invent failures. |

## Current Technical Baseline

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

- [Td S34](../history/M9-Td-S34-quality-symmetry.md) completed at 43c25b92.

- [Td S33](../history/M9-Td-S33-layer-rules.md) completed at 664ff3d1.

- [Td S32](../history/M9-Td-S32-delivery-rules.md) completed at cca49e63.

- [Td S31](../history/M9-Td-S31-mirror-evidence.md) completed at 80e3befc.
- [Td S30](../history/M9-Td-S30-header-inventory.md) accepted and closed.

- [Td S29](../history/M9-Td-S29-documentation.md) accepted and closed.

- [Td S28](../history/M9-Td-S28-production.md) accepted and closed.
- [Td S27 BIOS record](../history/M9-Td-S27-bios.md) archived.
