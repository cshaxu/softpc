# Project Status

## Current Work

M9 T106 S29 P3 verifies two XP restorations following the host stall study.

## Current Technical Baseline

[S21](../history/M9-T106-S21-debug-transfers.md) accepted at 9f4d22cd.
[S22](../history/M9-T106-S22-guest-profile.md) accepted at 7eed3f51.
[S23](../history/M9-T106-S23-guest-throughput.md) accepted at 6f71205f.
[S24](../history/M9-T106-S24-pit.md) accepted at 7b8b7384.
[S25](../history/M9-T106-S25-pit.md) accepted at 97253c2f.
[S26](../history/M9-T106-S26-me.md) accepted and closed through 3762a972.
[S27](../history/M9-T106-S27-qualification.md) accepted and closed through 2a6668a6.
[S28](../history/M9-T106-S28-win95-navigation.md) accepted and closed through 5ff765d6.

Shared components remain frozen. XP inventory at S24 was 640 sites and 4025 lines. S25 P1 had 653 sites and 4095 lines. S25 P2 had 652 sites and 4089 lines. S29 P3 has 650 sites and 4086 lines.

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

- [Td S31](../history/M9-Td-S31-mirror-evidence.md) completed at 80e3befc.
- [Td S30](../history/M9-Td-S30-header-inventory.md) accepted and closed.

- [Td S29](../history/M9-Td-S29-documentation.md) accepted and closed.

- [Td S28](../history/M9-Td-S28-production.md) accepted and closed.
- [Td S27 BIOS record](../history/M9-Td-S27-bios.md) archived.
- [Td S25 maintenance script migration](../history/M9-Td-S25-maintenance-script-migration.md) is accepted and closed.
- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.
- [Td S23 timestamp governance](../history/M9-Td-S23-build-timestamp.md) is closed.

## M9 T106 S29 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner authorized P3 after Td S31. |
| Objective | Investigate stalls and apply mirror evidence rules to the option ROM CS and VGA rotation candidates. |
| Non-goals | No new timing policy, firmware, ABI, shared components or user media changes. |
| Reference Baseline | 6c21b2c3 including S28 delivery 5ff765d6. |
| Candidate Proposal | [Host stalls](../proposals/m9-host-stalls.md) |
| Files And ABI Surface | P3 covers rom.c, ega_writ.c, their tests and ledger. No ABI change. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [documentation](../rules/DOCUMENT.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md). |
| Verification | P3 trace firmware sources and guest rotation use, verify both CPUs, full cached build, publication, all units, integrations and checks, commit and push. |
| Expected Markers | Latencies, heartbeat counts, estimator inputs and outputs, pause boundaries. P3 requires absent ROM signatures, active positive controls, correct planes and XP counts. |
| Asset Needs | Coordinator owns build/t106-s29-p3 for private probes, logs and exit files. 4 GiB, 20 minutes per job, 5 minutes without progress. |
| P2 Owner Request | 好，批准S29追加P2，采用多agent并行预研，重新验证S25和S28的历史问题，给我完整的方案对比、镜像diff规模和修复建议，暂不修改生产代码。 |
| P2 Verification | Isolated alternatives only. Compare timing, PIT and navigation controls, CPU profiles and mirror size. Keep originals read-only and use disposable private overlays. |
| Reporting Requirements | Distinguish measurements, production reachability, synthetic controls and open risks. |
| Stop Conditions | Stop probes if user data or the running desktop could be affected. |
| Exit Criteria | Document both decisions, production coverage and verified delivery for owner review. |
| Original Owner Request | 好，准入T106 S29，采用多agent并行调查宿主阻塞与虚拟时间推进的问题，先只读审计和实测验证，给我完整汇报和修复建议，暂不实施。 |
| Similar-Issue Sweep | Examine disk, floppy, PCM, MIDI, window, console, snapshot and repeated stalls. |
| P3 Owner Request | 好，批准将这套标准写入镜像治理规范。S29追加P3，按照这个标准验证这两个撤回候选，确认没有实际生产消费者或真实客体性能收益就恢复XP原版，老规矩大五件套。 |
| P3 Similar-Issue Sweep | Review ROM installation, reset and snapshot mappings, rotate consumers and writer selection tests. |
