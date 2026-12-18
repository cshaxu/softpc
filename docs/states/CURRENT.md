# Project Status

## Current Work

M9 T106 S32 P1 resumed after Td S32 and awaits owner acceptance at 97f45030. T106 remains open.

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

- [Td S32](../history/M9-Td-S32-delivery-rules.md) completed at cca49e63.

- [Td S31](../history/M9-Td-S31-mirror-evidence.md) completed at 80e3befc.
- [Td S30](../history/M9-Td-S30-header-inventory.md) accepted and closed.

- [Td S29](../history/M9-Td-S29-documentation.md) accepted and closed.

- [Td S28](../history/M9-Td-S28-production.md) accepted and closed.
- [Td S27 BIOS record](../history/M9-Td-S27-bios.md) archived.
- [Td S25 maintenance script migration](../history/M9-Td-S25-maintenance-script-migration.md) is accepted and closed.
- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.

## M9 T106 S32 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S31 and admitted S32. T106 remains open. |
| Objective | Separate product, test and delivery commands with a shared cached build and measured release checks. |
| Non-goals | No component, media, INI or guest edits. No implicit Git writes. |
| Reference Baseline | 019bbd31, Kitware 4.4.1, x86 Release. |
| Candidate Proposal | [Entry points](../proposals/m9-delivery.md) |
| Files And ABI Surface | Repository scripts, root CMake, documentation and packaged executable. No ABI changes. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [documentation](../rules/DOCUMENT.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md). |
| Verification | Exercise entry isolation, wrong versions, incomplete results and failed publication. Run full delivery, review diff, commit and push. |
| Expected Markers | Same fresh binary twice published, both INIs unchanged, exact passing CTest inventory. |
| Asset Needs | Coordinator owns build/t106-s32 and build/run-* logs, results and exits, 4 GiB, 20 minutes per job and five minutes idle. |
| Reporting Requirements | Report times, coverage, scope, independent review and remote hash. |
| Stop Conditions | Stop on stale inputs, missing cases, failed release or unrelated edits. |
| Exit Criteria | Complete the ledger, large five and seven reviews. Await acceptance. |
| Original Owner Request | tools/build.cmd负责构建所有发布产物(src)，tools/test.cmd负责构建和执行测试产物(test)，tools/delivery.cmd负责调用构建和发布，跑小/大五件套；中五件套的集成测试部分取决于对应任务，codex 负责选取执行。 |
| Similar-Issue Sweep | Inspect preset filters, cached tools, stale products, failed transactions and skipped tests. |
