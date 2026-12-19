# Project Status

## Current Work

M9 T106 S35 P1 delivered, awaiting owner acceptance. T106 remains open.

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

Shared components are frozen again after S34 verifier work. XP inventory at S24 was 640 sites and 4025 lines. S25 P1 had 653 sites and 4095 lines. S25 P2 had 652 sites and 4089 lines. S29 P3 has 650 sites and 4086 lines.

[S31](../history/M9-T106-S31-unit-ownership.md) accepted and closed at 019bbd31.

[S32](../history/M9-T106-S32-delivery.md) accepted and closed at 97f45030.

[S33](../history/M9-T106-S33-layer-selection.md) accepted and closed at 67295361.

[S34](../history/M9-T106-S34-verifier-efficiency.md) accepted and closed at ac7526e3.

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

## M9 T106 S35 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S34 and authorized S35 parallel isolated trials and measured optimizations. |
| Objective | Restart and template test timing |
| Non-goals | No changes to runtime behavior, shared components, mirror, template inputs, renderer, timeouts or media. |
| Reference Baseline | ac7526e3 |
| Candidate Proposal | [Restart and template test timing](../proposals/m9-restart-template-timing.md) |
| Files And ABI Surface | App restart integration test and repository C-VID fixture. No ABI changes. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [documentation](../rules/DOCUMENT.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md). |
| Verification | Isolated paired times and coverage review before editing, then full global delivery. |
| Expected Markers | Preserved restart proof and template round-trip controls, or no implementation change. |
| Asset Needs | Coordinator owns build/t106-s35 with boot and cvid worker folders and build/run-* under 4 GiB, 20 minutes per job, five minutes idle. |
| Reporting Requirements | Samples, coverage, seven review areas, publication and remote identity. |
| Stop Conditions | Reject ineffective candidates or any lost proof. Stop delivery for a missing gate or stale artifact. |
| Exit Criteria | Publish verified results, commit, push, then await owner acceptance. |
| Original Owner Request | 好，验收通过，收口S34，准入T106 S35，采用多agent并行调查并优化 runtime_restart_boot_smoke 和 cvid_templates，先隔离实测，确认有收益且不降低任何有效测试覆盖后再实施。保持架构统一、代码极简、圈复杂度最低，老规矩大五件套。 |
| Similar-Issue Sweep | Check duplicate rendering, launches, waits, resets and resource coupling in both paths. |
