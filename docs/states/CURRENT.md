# Project Status

## Current Work

M9 T106 S33 P1 delivered, awaiting owner acceptance. T106 remains open.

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

Shared components are frozen again after the authorized S31 test work. XP inventory at S24 was 640 sites and 4025 lines. S25 P1 had 653 sites and 4095 lines. S25 P2 had 652 sites and 4089 lines. S29 P3 has 650 sites and 4086 lines.

[S31](../history/M9-T106-S31-unit-ownership.md) accepted and closed at 019bbd31.

[S32](../history/M9-T106-S32-delivery.md) accepted and closed at 97f45030.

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

## M9 T106 S33 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner requested layered qualification and App-supplied build time. |
| Objective | Layered build and test commands |
| Non-goals | No guest, INI, media or mirror changes. Shared edits limited to timestamp propagation, tests and manifests. |
| Reference Baseline | 664ff3d1 |
| Candidate Proposal | [Layered build and test commands](../proposals/m9-layer-selection.md) |
| Files And ABI Surface | Root build, tools, App product and shared product definitions. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [documentation](../rules/DOCUMENT.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md). |
| Verification | Exercise each layer, refused inner rebuilds, test filtering, then full two-build delivery including both CPUs and native integrations. |
| Expected Markers | Explicit coverage boundary and no implicit inner rebuild. |
| Asset Needs | Coordinator owns build/t106-s33 and build/run-* under a 4 GiB budget, 20 minutes per job, five minutes idle. |
| Reporting Requirements | Report scope, omissions, checks and remote identity. |
| Stop Conditions | Stop on missing dependencies, coverage mismatch or stale publication. |
| Exit Criteria | Verify ledger, submit and push, then await acceptance. |
| Original Owner Request | 等等。追加一个新的部署治理规范：如果修改了某一层组件，但是它的内层没有修改，那么内层组件对应的编译、测试统统不要再跑。按照这个规范，治理一下我们当前所有脚本，提供分层的构建和测试选项，供codex agent任务合理调用。对，时间戳要改成参数，放在app层作为参数传入。 |
| Similar-Issue Sweep | Inspect all repository entries, presets, product stamps and CTest owner labels. |
