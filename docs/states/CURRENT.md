# Project Status

## Current Work

M9 T106 S28 P1 [Win95 navigation investigation](../etc/evidence/softpc/m9-t106-s28-navigation.md) and [P2 isolated comparisons](../etc/evidence/softpc/m9-t106-s28-options.md) are complete. P3 combined PCM reuse and clock calibration awaits owner acceptance. T106 remains open.

## Current Technical Baseline

[S21](../history/M9-T106-S21-debug-transfers.md) accepted at 9f4d22cd.
[S22](../history/M9-T106-S22-guest-profile.md) accepted at 7eed3f51.
[S23](../history/M9-T106-S23-guest-throughput.md) accepted at 6f71205f.
[S24](../history/M9-T106-S24-pit.md) accepted at 7b8b7384.
[S25](../history/M9-T106-S25-pit.md) accepted at 97253c2f.
[S26](../history/M9-T106-S26-me.md) accepted and closed through 3762a972.
[S27](../history/M9-T106-S27-qualification.md) accepted and closed through 2a6668a6.

Shared components remain frozen. XP inventory at S24 was 640 sites and 4025 lines. S25 P1 had 653 sites and 4095 lines. P2 has 652 sites and 4089 lines.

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

- [Td S30](../history/M9-Td-S30-header-inventory.md) accepted and closed.

- [Td S29](../history/M9-Td-S29-documentation.md) accepted and closed.

- [Td S28](../history/M9-Td-S28-production.md) accepted and closed.
- [Td S27 BIOS record](../history/M9-Td-S27-bios.md) archived.
- [Td S26 records review](../history/M9-Td-S26-record-reconciliation.md) is closed.
- [Td S25 maintenance script migration](../history/M9-Td-S25-maintenance-script-migration.md) is accepted and closed.
- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.
- [Td S23 timestamp governance](../history/M9-Td-S23-build-timestamp.md) is closed.

## M9 T106 S28 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner admitted S28 investigation and P2 parallel isolated trials. P3 approved A and B together in one commit. |
| Objective | Prevent Win95 navigation faults during MIDI playback. Reuse idle equal-rate PCM and exclude catch-up from speed estimation. |
| Non-goals | No mirror, shared component, snapshot format, guest or user configuration edits. |
| Reference Baseline | 05ced949 and the S27 release |
| Candidate Proposal | [Win95 navigation](../proposals/m9-win95-navigation.md) |
| Files And ABI Surface | Compat PCM lifetime and platform clock, Machine teardown, corresponding fixtures and evidence. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [documentation](../rules/DOCUMENT.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md). |
| Verification | Private snapshot and overlay, guest input, captured frames, controlled comparisons. Dual CPU regressions, cached full build, two publications, complete CTest, commit and push. |
| Expected Markers | Desktop, Recycle Bin, Up command and resulting frame or exception. |
| Asset Needs | Coordinator owns build/t106-s28 with probe logs and exit files. 4 GiB, 15 min per run, 5 min idle. |
| Reporting Requirements | Reproduction, causal evidence, limits and recommendations. |
| Stop Conditions | Stop unsafe or ambiguous media access. |
| Exit Criteria | Verify the combined candidate, report seven review areas, clean up and verify remote. |
| Original Owner Request | 准入S28，调查softpc-win95/snapshot.95：resume后，打开桌面回收站，然后点击向上一层按钮，稳定出现蓝屏死机。 |
| P3 Owner Request | 那太好了，我建议呢是我们这个这个方案A和B同一个提交里面一起交付吧。完了以后跑大五件套 |
| Regression Request | 这些相应的单元测试呢，按照执行规范来说，就是我们每当发现了一个新的 bug，进行修复之后，我们需要做一定的这个单元测试来覆盖它。如果你只是用了一些一次性的专项测试，很难保证下次不回退啊。 |
| Test Scope | 当然另一方面我们也不希望单元测试的规模过度膨胀，所以你还要审计、检查已有的单元测试能不能进行少量的扩展来覆盖新的这些边界的情况。 |
| Similar-Issue Sweep | Compare alternate navigation, saved state and device or CPU evidence as appropriate. |
