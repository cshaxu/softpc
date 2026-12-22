# Project Status

## Current Work

T106 remains open. S59 P1 accepted. [P2](../proposals/ui-selection.md#p2-delivery), [P3](../proposals/ui-selection.md#p3-delivery) and [P4](../proposals/ui-selection.md#p4-delivery) await owner acceptance. Shared components frozen again. [Delivery and seven-area review](../proposals/ui-selection.md#p1-delivery).

## M9 T106 S59 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S58 and admitted S59 with affected shared components unfrozen only for this change. |
| Objective | Give Emulator UI process-wide Console and Window selection through Ctrl+Alt+I. |
| Non-goals | No guest, mirror, user configuration or external repository edits. |
| Reference Baseline | f978e933 |
| Candidate Proposal | [UI selection](../proposals/ui-selection.md) |
| Files And ABI Surface | KVM hotkey delivery, Emulator UI and Session, IBM PC and SoftPC composition, commands, tests and documentation. |
| Applicable Rules | Execution, documentation, architecture, source layout and coding rules. |
| Verification | Parallel consumer and input review, lifecycle and desktop tests, full Windows delivery from Lib. |
| Expected Markers | Console on process launch, preference survives guest changes, no synthetic Alt+Enter. |
| Asset Needs | Own build/s59 and delivery runs. Two hours, six GiB, five minutes without progress. Preserve both INIs and media. |
| Reporting Requirements | Seven areas, NXVM migration, limits and timing. |
| Stop Conditions | No regression in guest isolation or input ownership. |
| Exit Criteria | Full qualification, review and push. Await acceptance. |
| Original Owner Request | 好，准入T106 S59，按照方案正式实施，相关公共组件仅限本次整改解冻。采用多agent并行预研，严格落实七项代码质量要求，由emulator/ui独立管理界面选择及初始化，彻底与guest生命周期解耦。仅修改SoftPC，注意NXVM兼容性，老规矩大五件套。 |
| Additional Owner Request | 非常好，接下来准入S59 P2，目标是实现 kvm-window的全屏往返。这里的全屏要求是符合win11的语义，即窗口铺满屏幕、无边框，遮挡任务栏。kvm-window本身需要由合适的接口告诉它要从普通窗口变为全屏，或者从全屏变为普通窗口；而且，变为全屏之后，kvm-window的模式要自动切换为 adaptive; 从全屏返回的话，如果之前窗口化的时候是scale，就要恢复为scale。也就是，全屏状态下要自动忽略kvm-window的scaling mode。建议是kvm-window里面由两个状态flag来定义： full-screen = true/false, scaling-mode = scale/adaptive。对，用Ctrl+Alt+F，仅kvm-window的时候有效（当然了，无论是kvm-console还是kvm-window下，用户按下快捷键，会交给session统一处理，session再交给ui，emulator/ui判定和调用kvm-window设定 full-screen |
| P4 Owner Request | Capture the mouse on fullscreen entry just like a click, hide the host pointer and keep CAM release effective. |
| P3 Owner Request | Align help and dispatch order as I-F-M-P-D-T for emulator, machine and system controls. |
| P2 Follow-up | full-screen下，除了无视 scaling-mode的设定、总是adaptive以外，也无视 keep-mouse-captured-on-unfocus的设定、总是true. kvm-window x text mode -> CAF -> console -> CAF -> still full screen in kvm-window。这个产品行为要记得测试。 |
| P2 Clarification | sorry, 我说错了。我意思是：kvm-console->CAI->kvm-window窗口->CAF->kvm-window全屏->CAI->console->CAF->无效->CAI->kvm-window全屏->CAF->kvm-window窗口。合理吗？ 对啊，emulator/ui是面向用户的kvm状态维护者啊。kvm-console, kvm-window里面只记录当前存活的自己实例的状态。 |
| P2 Scope | 8284cfc8. KVM Window owns borderless monitor placement and effective policy. Types provides SDK names. UI accepts CAF from the current Window via Session. Exercise both policies, release, stale sources, monitor bounds and placement restoration. Use build/s59p2 and full delivery from Lib. No OS display mode changes. |
| Similar-Issue Sweep | Inspect obsolete selection, CAF, help, hotkey repeats, graphics fallback and NXVM adopters. |

## Current Technical Baseline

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

Shared components are frozen again after S34 verifier work. XP inventory at S24 was 640 sites and 4025 lines. S25 P1 had 653 sites and 4095 lines. S25 P2 had 652 sites and 4089 lines. S29 P3 had 650 sites and 4086 lines. S37 P1 had 651 sites and 4093 lines. S38 P2 has 652 sites and 4096 lines. S43 P1 had 653 sites and 4098 lines. S45 P3 and P5 have 654 sites and 4103 lines.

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

- [Td S33](../history/M9-Td-S33-layer-rules.md) completed at 664ff3d1.

- [Td S32](../history/M9-Td-S32-delivery-rules.md) completed at cca49e63.

- [Td S31](../history/M9-Td-S31-mirror-evidence.md) completed at 80e3befc.
- [Td S30](../history/M9-Td-S30-header-inventory.md) accepted and closed.

- [Td S29](../history/M9-Td-S29-documentation.md) accepted and closed.

- [Td S28](../history/M9-Td-S28-production.md) accepted and closed.
- [Td S27 BIOS record](../history/M9-Td-S27-bios.md) archived.
- [Td S25 maintenance script migration](../history/M9-Td-S25-maintenance-script-migration.md) is accepted and closed.

[Library S47–S50](../history/M9-T106-S50-library.md), [S51–S54](../history/M9-T106-S54-library.md) and [S55](../history/M9-T106-S55-library.md) integrated through cf476ae1. T106 remains open. [S46 research](../history/M9-T106-S46-research-handoff.md) awaits owner review.
