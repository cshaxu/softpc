# Project Status

## Current Work

T106 remains open. S58 through P21 awaits owner acceptance. Shared components are frozen again.

## M9 T106 S58 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S57 through bb993c0f, admitted S58 and then approved P2–P10 with affected callers and P11 for Adaptive presentation, then added P12 for App-selected capture retention. Owner approved P13–P17 for wait results, event ownership, directory output, keyboard delivery and clock composition including contract changes. Owner added P18 for Scale and Adaptive creation options. P19–P21 approved for Types encapsulation, Base binding and production/test enforcement. |
| Objective | Audit and simplify Base contracts, paired providers, tests and build checks. Unify Adaptive display and input geometry. Allow per-window focus loss behavior. Anchor Adaptive images during sizing and settle each axis independently. |
| Non-goals | No Linux target, new Linux implementation, external repository edits or unrelated changes. |
| Reference Baseline | bb993c0f. P11 starts at 44376248. P12 starts at 0e2e8148. P13 starts at a9e60bc7. Prior S46 research remains pending. P18 starts at c757a245. P19 starts at 5fd0122b. |
| Candidate Proposal | [Lib Base review](../proposals/lib-base.md) |
| Files And ABI Surface | Lib Base, KVM Window, Win32 Types, tests, source selection and gates. P12 appends a zero-default choice to Window, Emulator UI and IBM PC product creation options. P13–P17 revise event preconditions, directory failure output and the internal decoder result. Window, UI and IBM PC options replace runtime policy commands. P19–P21 change Types include spellings and build exports, not SDK aliases or binary interfaces. |
| Applicable Rules | Execution, documentation, architecture, source layout and coding rules. |
| Verification | Compare declarations, definitions, actual callers, selected sources and test bindings. Isolate performance trials and run Windows full delivery from Lib. |
| Expected Markers | Account for each owner and both platform leaves. Separate evidence from candidates. |
| Asset Needs | Own build/s58 and delivery runs. Two hours, six GiB, five minutes without progress. No guest edits. P18 owns build/s58p18. |
| Reporting Requirements | File inventory, dependency direction, complexity, coverage limits and recommendations. |
| Stop Conditions | Reject unproven gains and any loss of coverage. |
| Exit Criteria | Complete P2–P21, seven-area review, full qualification and push. Await acceptance. |
| Original Owner Request | 好，验收通过，收口S57，保持T106开放。接下来，准入T106 S58，接下来按照同样的标准审计Lib Base。先把内部的文件结构、接口、职责和依赖关系给我梳理一下，包括Linux和Win32的对称性，先只读审计。 好，批准S58追加P2至P10，按照你的建议依次实施。公共Lib仅限本次整改解冻，允许同步整改受影响的外层消费者。采用多agent并行预研，先核实三仓实际消费者，性能优化先隔离实测。保持架构统一、代码极简、圈复杂度最低，特别注意清理防御性编程带来的冗余检查。Linux和Win32保持结构和职责对称，Linux暂不新增实现或编译。自行设定目标持续执行到全部完成，老规矩大五件套。 好，在S58内，追加P，按照方案B正式实施，老规矩大五件套。 好。接下来准入一个新的P提交，要求：增加kvm-window的功能，在app接入初始化kvm-window的时候，设定鼠标自动释放模式。当前，鼠标在窗口失去焦点的时候会自动释放；我们允许配置是否自动释放. AUTO_RELEASE_ON_UNFOCUS = true / false，类似这样 好，批准S58在最新提交上追加P，按照你的建议依次实施这五组整改。采用多agent并行预研，先核实三仓实际消费者，允许调整公共接口契约并同步整改受影响的外层消费者。保持架构统一、代码极简、圈复杂度最低，不降低有效测试覆盖，Linux和Win32保持结构和职责对称，Linux暂不新增实现或编译。老规矩大五件套。 按照这个思路来给我做清楚 1. 初始化指定不可再变的scale/adaptive mode 2. 保持之前scale mode的所有拖拽中和拖拽后、窗口还原和最大化行为 3. 按照我明确的新的统一行为处理 adaptive mode：拖拽中保持画面位置固定，仅处理窗口尺寸和相应的黑边/截短；拖拽后左上角固定（长度刚好或者变小则左对齐，长度扩大则居中；高度同理）。七条质量标准。 |
| Additional Owner Request | 好，批准S58追加P提交，先从Types开始治理平台封装，再统一Base的A/B构建时多态，补齐所有生产和测试门禁。采用多agent并行预研，先核实三仓消费者，允许同步整改受影响的外层组件。保留底层重命名要求，禁止无意义的转发头，Linux和Win32保持结构和职责对称，Linux暂不新增实现或编译。保持架构统一、代码极简、圈复杂度最低，老规矩大五件套。 |
| Similar-Issue Sweep | Compare peer implementations, public and private checks, consumer ownership and test specificity across six capabilities. |

## Current Technical Baseline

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
