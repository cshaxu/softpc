# Project Status

## Current Work

M9 T107 S25 isolated research complete, awaiting owner review. Candidate 246/246. No implementation or release. Shared packages remain frozen.

Owner accepted and closed [S24](../history/M9-T107-S24-construction-publication.md) at 8d0d13b7. [S23](../history/M9-T107-S23-initial-fullscreen.md) closed under owner authorization at 20ebddec. Owner accepted [S22](../history/M9-T107-S22-dsp-reset.md) at e30acaf9.

## Current Technical Baseline

M9 T107 S23 from 79f42565. Windows x86 SPC386 and SPC486. Global full 246/246 (206 unit, 20 integration, 20 checks), 51.81 s. Both releases verified SHA-256 745d427270ecb2149b18ae3dc6f0f19f01a0ff9c9a7fbfe5898c89e23ebb4e67 with INIs preserved. Shared components frozen again.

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

- [Td S37](../history/M9-Td-S37-ledger.md) completed.

- [Td S36](../history/M9-Td-S36-construction-contracts.md) completed at 6e36e368.

- [Td S35](../history/M9-Td-S35-kvm-tier.md) completed at 7d462d8b.

- [Td S34](../history/M9-Td-S34-quality-symmetry.md) completed at 43c25b92.

- [Td S33](../history/M9-Td-S33-layer-rules.md) completed at 664ff3d1.

- [Td S32](../history/M9-Td-S32-delivery-rules.md) completed at cca49e63.

- [Td S31](../history/M9-Td-S31-mirror-evidence.md) completed at 80e3befc.
- [Td S30](../history/M9-Td-S30-header-inventory.md) accepted and closed.

## M9 T107 S25 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved parallel research and disposable probes. |
| Objective | Quantify test-driver optimization and Windows SDK costs without weakening coverage. |
| Non-goals | No implementation in the main tree, deployment, peer changes or XP mirror edits. |
| Reference Baseline | b911ccec, x86 Release, S24 accepted. |
| Candidate Proposal | [Test driver costs](../proposals/test-driver-costs.md) |
| Files And ABI Surface | Documentation only. Isolate source and build variants, keep production flags and both guest CPUs. |
| Applicable Rules | Task reading set, execution, architecture, coding, documentation and UI. |
| Verification | Compare compile inputs, flags, closures, timings, tests and XP content against baseline. No release qualification. |
| Expected Markers | Measured samples, explicit exclusions, unchanged assertions and checks, zero mirror growth. |
| Asset Needs | Coordinator owns build/t107-s25, disposable copies only, 8 GiB, 30 min per job, 5 min idle. |
| Reporting Requirements | P1–P5 evidence, coverage limits, tradeoffs and recommendations. |
| Stop Conditions | Stop on live tree writes by a candidate, weaker coverage, changed production options or mirror growth. |
| Exit Criteria | Submit research findings for owner decision. |
| Original Owner Request | 好，准入T107 S25，按照你的建议采用多agent并行预研P1至P5，重点调查测试驱动与生产代码编译优化等级分离，以及消除不必要的Windows SDK依赖。先隔离实测，确认构建效率收益且不降低任何有效测试覆盖，给我完整的方案对比和整改建议，暂不实施。还有，要确保不要增加镜像diff点位和行数 |
| Similar-Issue Sweep | All configured translation units, embedded production sources, native fixtures, declarations and actual link consumers. |
