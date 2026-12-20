# Project Status

## Current Work

M9 T106 S45 P5 bounded PCM pause passed global full qualification and awaits owner acceptance. Shared components are frozen again.

## Current Technical Baseline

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

## M9 T106 S45 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved P1 investigation, P2 comparison and P3 implementation of F with full delivery, P4 research and P5 implementation of E with full delivery. |
| Objective | Keep Win95 and Me startup PCM continuous and preserve DMA and IRQ semantics. |
| Non-goals | No guest edits, global timer policy changes, changes outside Lib PCM in shared code or snapshot format changes. |
| Reference Baseline | 97f011ae, S44 release. P1 evidence at 8f4c8b89, P2 at c82a118b. |
| Candidate Proposal | [Startup audio](../proposals/m9-me-startup-audio.md) |
| Files And ABI Surface | P5 thaws only Lib PCM and its tests. Machine, Compat and DspSetRunning adapt. Main owns build/t106-s45 for disposable probes, 2 GiB, stop stalled trials after 120 s. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [documentation](../rules/DOCUMENT.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md). |
| Verification | Repeat overlay cold boots with PCM and native timing probes, replay Win95 boot and navigation, check device contracts. Check documentation and residue. P3 ran global full delivery with both CPU profiles. P5 adds permanent regressions and repeats global full delivery. |
| Expected Markers | Playback cadence, discontinuities and ownership evidence. |
| Asset Needs | Existing Windows Me and Win95 disks via overlay, read-only Win95 snapshot. |
| Reporting Requirements | Reproduction, measurements, limitations and recommendations, including projected XP changes. |
| Stop Conditions | Stop on altered media, incorrect PCM or IRQ counts, failed gates or unexpected mirror growth. |
| Exit Criteria | Verify no XP growth, historical playback, full qualification and remote identity. Await owner review. |
| Original Owner Request | 准入S45，调研：winme启动开机音乐有明显卡顿。好，批准S45追加P2，采用多agent并行预研基于真实PCM消费进度的DMA完成调度方案，先隔离实测，重新验证Win95/winMe历史问题，给我完整的方案对比、镜像diff规模和修复建议，暂不修改生产代码。非常好！那就采用方案F好了，老规矩，做完跑一次大五件套。好，批准S45追加P4，采用多agent并行预研将音频推进统一绑定到虚拟时间推进的方案，先隔离实测，重新验证Win95和WinMe历史问题，给我完整的方案对比、镜像diff规模和修复建议，暂不修改生产代码。好，批准S45追加P5，正式实施方案E，公共Lib PCM仅限本次整改解冻。保持架构统一、代码极简、圈复杂度最低，XP镜像diff零增长，补齐永久回归测试，重新验证Win95和WinMe历史问题，老规矩大五件套。 |
| Similar-Issue Sweep | Compare first and subsequent buffers, guest and endpoint delays. |
