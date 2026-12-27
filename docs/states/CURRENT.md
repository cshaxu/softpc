# Project Status

## Current Work

M9 T107 S32 [P4 keyboard handoff investigation](../proposals/restart-pressure.md#s32-p4-keyboard-handoff) delivered. [P5 driver repair](../proposals/restart-pressure.md#s32-p5-driver-repair) accepted. [P6 guest fault investigation](../proposals/restart-pressure.md#s32-p6-guest-fault-investigation) delivered. [P7 timer pacing investigation](../proposals/restart-pressure.md#s32-p7-irq0-pacing) delivered. [P8 focused pacing verification](../proposals/restart-pressure.md#s32-p8-focused-pacing-verification) delivered for review. D-half rejected. Shared packages frozen. T107 remains open.

Owner accepted and closed [S31](../history/M9-T107-S31-win31-echo.md) at ee824a51.

Owner accepted and closed [S30](../history/M9-T107-S30-shared-unit-ownership.md) at ece3e8ed. Shared packages remain frozen.

Owner accepted and closed [S29](../history/M9-T107-S29-synchronization-contracts.md) at 6fdc0fdd.

Owner accepted and closed [S28](../history/M9-T107-S28-shared-quality-review.md) at d330d905.

Owner accepted and closed [S27](../history/M9-T107-S27-test-correspondence.md) at c00a30a7. The shared packages remain frozen.

[S26](../history/M9-T107-S26-application-platform.md) closed under owner delegation at 10b2b609. Shared components and XP sources frozen.

Owner accepted and closed [S25](../history/M9-T107-S25-test-driver-costs.md) at c7660ab1. Shared components frozen.

Owner accepted and closed [S24](../history/M9-T107-S24-construction-publication.md) at 8d0d13b7. [S23](../history/M9-T107-S23-initial-fullscreen.md) closed under owner authorization at 20ebddec. Owner accepted [S22](../history/M9-T107-S22-dsp-reset.md) at e30acaf9.

## Current Technical Baseline

M9 T107 S32 P3 [App qualification](../proposals/restart-pressure.md#p3-qualification) 114/114 from app-softpc, shared packages unchanged.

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

## M9 T107 S32 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner closed S31 and approved P1 and P2 research, then P3 D3 implementation in the existing PIT port ABI. P3 accepted, P4 isolated investigation approved. Owner accepted P5 and authorized isolated P6, P7 and P8 investigations. |
| Objective | Check short callback gaps, PIC debt and long-run PIT counts under controlled delays. |
| Non-goals | No production, guest or shared component changes. |
| Reference Baseline | f16bc432 and P6-P7 CPU traces. |
| Candidate Proposal | [Restart pressure](../proposals/restart-pressure.md) |
| Files And ABI Surface | Records and isolated build/s32 probes only. No ABI change. All ten shared directories frozen. |
| Applicable Rules | Task reading set, isolation and evidence rules. |
| Verification | Isolated pressure, IRQ0, clock, lifecycle and historical controls. |
| Expected Markers | Distinguish late progress, missing keys, incorrect guest state and stale images. |
| Asset Needs | Coordinator owns build/s32 with per-run logs and exits. 4 GiB, 20 minutes per batch, 4 minutes idle. |
| Reporting Requirements | Findings by stage, controls, limitations and repair proposals. |
| Stop Conditions | Budget, unsafe writes or media drift. |
| Exit Criteria | Evidence delivered and probes cleaned. Await owner review. |
| Original Owner Request | 好，验收通过，收口S31，准入T107 S32，保持公共十组件冻结，采用多agent并行调查Win3.1重启压力测试中剩余的POST、模式切换及返回桌面超时问题，先隔离实测，找到确切原因，给我完整的调查报告和修复建议，暂不实施。 P2 好，批准S32追加P2，采用多agent并行预研方案C和D，重点研究方案D。先隔离实测，重新验证S25和S28的历史问题，给我完整的方案对比、XP镜像diff规模、性能和圈复杂度变化及修复建议，暂不修改生产代码。 P3 好，批准S32追加P3，按照方案D3正式实施，补齐四组永久回归测试，重新验证S25和S28的历史问题，保持公共十组件冻结，严格落实八项质量规范，XP镜像diff点位零增长，老规矩大五件套。 P4 好，验收通过，S32追加P4，采用多agent并行调查剩余的键盘交接和命令输入时序问题，先隔离实测，区分生产代码问题和测试驱动问题，给我完整的方案对比、XP镜像diff规模和修复建议，暂不实施。 P5 这个问题跟前面修复过的很像呢，我要你进行同类问题审计和统一修复，你来执行。 P6 好，验收通过，S32追加P6，采用多agent并行调查这六次Win3.1客体异常，先隔离实测，捕获首次异常现场，确认是否存在共同根因，给我完整的调查报告、XP镜像diff规模和修复建议，暂不修改生产代码。 P7 好，按照你的建议将这份反馈修订后写入proposal，作为S33的规划。先继续S32追加P7，采用多agent并行预研方案C和D，重点研究方案D，先隔离实测，重新验证历史问题，给我完整的方案对比、XP镜像diff规模和修复建议，暂不修改生产代码。 P8 行，继续 |
| Similar-Issue Sweep | P5 scanned test and tool input observers, with guest faults tracked in TODO. P1 restart phases and P3 IRQ0 producer, service, callback, reload and archive review in the proposal. |
