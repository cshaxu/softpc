# Project Status

## Current Work

M9 T106 S29 investigates host stalls and guest time progression.

## Current Technical Baseline

[S21](../history/M9-T106-S21-debug-transfers.md) accepted at 9f4d22cd.
[S22](../history/M9-T106-S22-guest-profile.md) accepted at 7eed3f51.
[S23](../history/M9-T106-S23-guest-throughput.md) accepted at 6f71205f.
[S24](../history/M9-T106-S24-pit.md) accepted at 7b8b7384.
[S25](../history/M9-T106-S25-pit.md) accepted at 97253c2f.
[S26](../history/M9-T106-S26-me.md) accepted and closed through 3762a972.
[S27](../history/M9-T106-S27-qualification.md) accepted and closed through 2a6668a6.
[S28](../history/M9-T106-S28-win95-navigation.md) accepted and closed through 5ff765d6.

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

## M9 T106 S29 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved parallel read-only investigation and measurements. |
| Objective | Separate executor stalls from paused work and quantify their effect on guest time. |
| Non-goals | No implementation, publication, source, fixture, configuration or guest changes. |
| Reference Baseline | 6c21b2c3 including S28 delivery 5ff765d6. |
| Candidate Proposal | [Host stalls](../proposals/m9-host-stalls.md) |
| Files And ABI Surface | Inspect Compat, Machine, device timing, storage, audio and presentation. No ABI edits. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [documentation](../rules/DOCUMENT.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md). |
| Verification | Isolated component probes, controlled clock replay, unchanged regression fixtures and documentation checks. No release run. |
| Expected Markers | Latencies, heartbeat counts, estimator inputs and outputs, pause boundaries. |
| Asset Needs | Coordinator owns disposable build/t106-s29 and build/t106-s29-p2 with separate probe workspaces. 2 GiB, 10 minutes per probe. |
| P2 Owner Request | 好，批准S29追加P2，采用多agent并行预研，重新验证S25和S28的历史问题，给我完整的方案对比、镜像diff规模和修复建议，暂不修改生产代码。 |
| P2 Verification | Isolated alternatives only. Compare timing, PIT and navigation controls, CPU profiles and mirror size. Keep originals read-only and use disposable private overlays. |
| Reporting Requirements | Distinguish measurements, production reachability, synthetic controls and open risks. |
| Stop Conditions | Stop probes if user data or the running desktop could be affected. |
| Exit Criteria | Report findings, limitations and ranked recommendations for owner review. |
| Original Owner Request | 好，准入T106 S29，采用多agent并行调查宿主阻塞与虚拟时间推进的问题，先只读审计和实测验证，给我完整汇报和修复建议，暂不实施。 |
| Similar-Issue Sweep | Examine disk, floppy, PCM, MIDI, window, console, snapshot and repeated stalls. |
