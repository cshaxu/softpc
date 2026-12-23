# Project Status

## Current Work

T106 remains open. S65 accepted and closed through P89. S66 P1–P9 accepted. S66 P10 delivered. Shared components refrozen pending owner acceptance.

## M9 T106 S66 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | P1–P9 accepted. Owner reopened S66 and authorized P10 implementation after review. |
| Objective | Delegate Window close policy to Product through Session. |
| Non-goals | No guest changes, peer edits, Lib or KVM changes, or automatic host exit. |
| Reference Baseline | SoftPC ff11cf8b, NXVM d7a6b5d747 plus uncommitted RunOS changes read-only. |
| Candidate Proposal | [Shared quality sequence](../proposals/shared-quality.md) |
| Files And ABI Surface | Emulator Session command provider gains an optional callback. Rebuild Product consumers. Update owning tests, manifests and the SoftPC package desktop test. |
| Applicable Rules | Execution, architecture, coding, documentation, shared ownership and UI. |
| Verification | Focused Session and PC policy checks, full delivery from Emulator outward, both publications and remote verification. |
| Expected Markers | PC pause, absent or NONE no-op, no implicit exit. |
| Asset Needs | Own build/s66 and delivery runs, investigate after two minutes idle. Preserve INIs and media. |
| Reporting Requirements | Alternatives, compatibility, scope and tests. |
| Stop Conditions | Unexpected lifecycle, delivery or coverage failure. |
| Exit Criteria | Verify, push, refreeze and await owner acceptance. |
| Original Owner Request | 好，验收通过；重开S66，追加一个P，增加新功能：用户点击kvm-window的X的时候，要求emulator/session收到这个事件后，调用 product传入的callback处理。对于本项目和nxvm的大部分PC apps，由product的callback写明，要求处理成pause；而对于隔壁nxvm项目的app-runos，它会处理成ACPI关机电源事件。帮我调查如何实现。 |
| Implementation Approval | 好，批准S66 P10按照你的建议正式实施，采用返回 emulator_session_request 的回调，由Product明确决定关闭策略，如果callback未定义，则session也执行noop。相关公共组件仅限本次整改解冻，NXVM保持只读，严格落实八项质量规范，老规矩大五件套。完成后给我一个prompt，我转交给NXVM同步。 |
| Similar-Issue Sweep | Shared PC entry, RunOS, MyNES and MyRaidenII, including repeated, pending and paused close. |

## Current Technical Baseline

[S66](../proposals/shared-quality.md) P10 pending acceptance, full from Emulator 153/153. Both x86 releases SHA-256 952dd82ee0c4b373c8544f549946d322d31f512e050fd78f3cbd01ca22f0a1f2.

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
