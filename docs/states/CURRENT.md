# Project Status

## Current Work

T106 remains open. S64 accepted and closed. S65 P1 accepted. P2–P9 delivered. P10–P15 delivered for shared package migration. P16–P21 delivered. P22–P28 delivered. P29–P35 delivered. P36–P42 delivered. P43–P47 delivered. P48 delivered. P49–P50 delivered. P51–P58 delivered. P59 delivered. P60–P65 delivered. P66–P67 delivered. P68 research delivered. P69–P76 delivered. S65 reopened and P77 delivered. P78–P82 delivered. P83–P89 delivered, shared components refrozen. S65 awaits owner acceptance.

## M9 T106 S65 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved P83–P89 at feb62a2c, isolated candidate before production. Owner approved P78–P82 at b6a183ee as one shared contract delivery, with read-only peers. Owner reopened S65 for P77 at ada421cf in place of a separate S. P69–P76 authorized at 4da0197b with isolated qualification before adoption. P66–P68 approved on eb237ba1. Owner approved P60–P65 on a5039099 for Lib/KVM and test gates. Owner accepted S64 and inserted S65. Owner approved P2–P9 in order, parallel research, coordinator review and full delivery. P10–P15 approved on 30ee8675 with limited shared unfreeze. Owner approved P16–P21 on 2f80747b for this shared boundary change only. P22–P28 approved on a70bb67c with shared changes limited to redundant defenses. P29–P35 approved on f57fa8ca including earlier P34 research and evidence before P32 changes. P36–P42 approved on ee6b49ee with parallel research and coordinator review. Owner approved P43–P47 on 18ef76ed and separate initial fullscreen work with no Lib/KVM changes in the feature commit. Owner approved P48–P50 on 14013b16, KVM Session options first, then shared propagation and product integration. Owner approved P51–P58 on 2039b46e including isolated hotkey research and repeat audit. Owner approved the ddbfcb80d focus import on 6bee17a4. |
| Objective | One KEY contract without TEXT or per-product delivery options. Preserve original Console records through shared hotkey matching and keep separate Console owners isolated. P77 unifies monitor and runtime exit results under Product-owned shutdown. Implement one independent KVM front end with full mouse input, reliable acknowledgement, ordered shutdown and separate Monitor ownership. |
| Non-goals | No Linux enablement, guest changes or peer edits. |
| Reference Baseline | SoftPC e6645bad, NXVM 874baad07 plus working changes, NTVDM64 91d31121be. |
| Candidate Proposal | [KVM front end and owner brief](../proposals/kvm-frontend.md) |
| Files And ABI Surface | Ten shared source/test roots, affected consumers, build, qualification, dependency gates and documentation. Keep default behavior and allow opt-in startup fullscreen. |
| Applicable Rules | Execution, documentation, architecture, coding, UI and shared ownership. |
| Verification | P83–P89 isolated ten roots, focused input and full delivery. P78–P82 negative control, focused input tests, independent ten roots and full repository delivery. P77 full from Emulator, excluding unchanged Lib and KVM. Earlier stages: Focused contracts, standalone closure, full delivery including both publications, all checks, units and integrations. |
| Expected Markers | Input semantics, cursor evidence, STOP decision, ACK protocol, ownership graph, cost, regression matrix and peer impact. |
| Asset Needs | Coordinator owns build/s65*, delivery and test children. Limit 4 GiB and 15 min per run, investigate after two minutes without progress. Preserve configuration and media. |
| Reporting Requirements | Eight quality dimensions, separate source and test scale, evidence limits and explicit approval boundary. |
| Stop Conditions | Stop on failed qualification, cross-repository dependency or loss of coverage. |
| Exit Criteria | Qualify P2–P89 including isolated P68 research and full-frame performance, review eight quality dimensions and submit for acceptance. |
| Original Owner Request | 好，批准S65追加P83至P89，按照你的建议统一为KEY，取消TEXT和两种交付模式。采用多agent并行预研，核实三仓实际消费者及字符合成的必要性，先隔离实测完整候选再合入。公共十组件仅限本次整改解冻，严格落实八项质量规范，不降低有效测试覆盖。NXVM和NTVDM64保持只读，自行设定目标持续执行到全部完成，老规矩大五件套。 好，批准S65追加P78至P82，按照修订后的方案依次实施。公共十组件仅限本次整改解冻，采用多agent并行预研，主会话负责复核、验证和合入。保持Console之间的输入隔离，严格落实八项质量规范，保持架构统一、代码极简，不降低有效测试覆盖。NXVM和NTVDM64保持只读，自行设定目标持续执行到全部完成，老规矩大五件套。 重开S65，加P提交处理。审计并完善 Emulator Session 的统一退出契约，与 NXVM 保持公共组件一致。先整体 code complete，再统一执行一次必要的构建、测试、发布和七项质量自检，按治理规范提交推送。好，批准S65追加P69至P76，按照你的建议采用方案C，采用多agent并行预研，主会话负责复核、验证和合入。P69至P72作为完整架构迁移候选先隔离实测，解决整帧性能退化问题后再合入。公共组件仅限本次整改解冻，严格落实八项质量规范，不降低有效测试覆盖，自行设定目标持续执行到全部完成，老规矩大五件套。好，批准S65追加P66至P68，按照你的建议依次执行。公共组件仅限本次整改解冻，采用多agent并行预研，严格落实八项质量规范。P66、P67直接实施，老规矩大五件套。P68先隔离实测四种方案，核实三仓实际消费者，给我完整的架构设计、性能和内存对比、代码规模及圈复杂度变化，暂不实施。同意你的审计结论 请你转交给主会话负责解决。好，验收通过，收口S64，插入一个新的S65. 给我你的反馈意见，再执行。 Full attached request in the linked proposal. 好，批准S65追加P2至P9，按照你的建议依次实施。公共组件仅限本次整改解冻，采用多agent并行预研，主会话负责复核、验证和合入，严格落实八项质量规范，保持架构统一、代码极简、圈复杂度最低，不降低有效测试覆盖。NXVM和NTVDM64保持只读。自行设定目标持续执行到全部完成，老规矩大五件套。好，接下来，组建新的kvm组件，和lib、emulator平行，构建新的src/kvm, test/kvm两个公共组件，从公共八组件变为公共十组件。lib/kvm-types => kvm/types, lib/kvm-base => kvm/base, lib/kvm-window => kvm/window, lib/kvm-console => kvm/console, emulator/kvm => kvm/session。原 lib/console, lib/console-broker, emulator/control 保持位置不动。通用按键和输入类型应该交回 lib/types。好，按照你的规划来，开始执行，做好组件内外分层严格单向引用，src/test/脚本/门禁对称齐全，按照代码质量8项标准严格执行。准许多agent同时执行加快速度。好，批准S65追加P16至P21，按照你的建议依次实施。采用多agent并行预研，公共组件仅限本次整改解冻，严格落实八项质量规范，平台层只提供操作系统基础能力，业务逻辑统一归属根层，Linux和Win32保持职责对称，Linux暂不新增实现或编译。补齐programmatic门禁，不降低有效测试覆盖，自行设定目标持续执行到全部完成，老规矩大五件套。好，批准S65追加P22至P28，按照你的建议依次实施。公共组件仅限本次整改解冻，采用多agent并行预研，结合上下游生产契约清理冗余防御性编程，严格落实八项质量规范，不降低有效测试覆盖。P27先隔离实测，确认有收益且不影响正确性后再实施。自行设定目标持续执行到全部完成，老规矩大五件套。好，批准S65追加P29至P35，按照你的建议和修正方案依次实施，提前开展P34门禁预研。公共Lib和KVM仅限本次整改解冻，采用多agent并行执行，主会话负责复核、验证和合入，严格落实八项质量规范，不降低有效测试覆盖。P32先实测确认，P35补充审计其余八个热点。自行设定目标持续执行到全部完成，老规矩大五件套。需要你帮我研究。其他的我都支持，请你按照建议自行设定目标，按照规划有序执行，完成后自行进行新一轮审计和迭代，确保真实符合拟定规范。请审计并原样导入 NXVM 已经完成的 Console 焦点管理修复。按 SoftPC 当前治理规范在本S/本P内执行，完成必要验证、发布、提交及推送。无需运行性能对照组。 |
| Similar-Issue Sweep | Track Console and Window, raw and normalized delivery, held keys, release, reset, owner replacement and cancellation. P77 checks all command-result producers and shutdown consumers. Both input paths, stale bindings, concurrent producers, modal shutdown, shared reader and standalone build dependencies. |

## Current Technical Baseline

[S65 P83–P89](../proposals/kvm-frontend.md#p89-quality-audit) unified KEY delivery. Shared 136/136 and full 243/243. Both x86 publications SHA-256 014965379dac0943f38795d35853d237113090cdc7b8e4c8ebd8401e8ccc884b.

[S65 P78–P82](../proposals/kvm-frontend.md#p82-quality-audit) Console records and input isolation. Shared 136/136, full 243/243 after compact Console retry. Both x86 publications SHA-256 2934e907486e8438a1c45137ec395c75d37693d6fd987ac702cf3cd55793d974.

[S65 P77](../proposals/kvm-frontend.md#p77-shared-exit-contract) unified exit. Full from Emulator 153/153. Both x86 publications SHA-256 ac0079ca7da8e7802f7147c286beaf8ba2a52b5d5f1b46509d6df41988f56c7e.

[S65 P69–P76](../proposals/kvm-frontend.md#p69p76-qualification) unified text. Shared 136/136, full x86 243/243, both publications SHA-256 97d367a53379a9fc4aa68af8339c80fcddddaff83ecd83888ee939fc4dadd474.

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
