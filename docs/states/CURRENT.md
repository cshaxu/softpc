# Project Status

## Current Work

M9 T104 S5 x86-ibmpc active. [Ordered review](../etc/evidence/softpc/m9-t104-s5.md) covers 10/20 paths.

## M9 T104 S5 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner delegated execution through the end of T104 in proposal order. |
| Objective | Simplify hotkey ownership, key sequences, command routing and fixture checks. |
| Non-goals | No outer component changes, NXVM edits, XP edits or new runtime paths. |
| Reference Baseline | 67f20dd9 on main. Path order frozen at 39dd22cd. |
| Candidate Proposal | [Shared component simplification](../proposals/m9-shared-component-simplification.md). |
| Files And ABI Surface | src/x86-ibmpc and test/x86-ibmpc including manifests. Preserve public contracts and inward dependency order. |
| Applicable Rules | Execution, documentation, architecture and coding rules, system architecture and source layout. |
| Verification | Ten ordered paths per P, final remainder separately. Each P gets full cached x86 build, all units, integrations and checks, both publications, commit and push. |
| Expected Markers | 20 ordered paths reviewed. No outward dependencies. |
| Asset Needs | Implementation scratch under build/t104-s5 only, 2 GiB, one hour, 15 minutes without progress. Preserve user configuration and media. |
| Reporting Requirements | Report CCN totals and peaks, line deltas, file restructuring, dependency changes and regression evidence. |
| Stop Conditions | Isolate behavior changes, ownership regressions and dependency violations before delivery. |
| Exit Criteria | Account for each path and verify production and test behavior, manifests, inward dependencies and qualification. |
| Original Owner Request | 这样吧，请你自行设定目标，完成本T规定的所有任务。采用五个 S 的新规划，合并任务书修改。 |
| Similar-Issue Sweep | Check all sibling handlers, failure paths and fixtures for duplicate decisions and missing checks. Simplify hotkey ownership, key sequences, command routing and fixture checks. |

## Current Technical Baseline

[S4 x86-debug](../history/M9-T104-S4-x86-debug.md) qualified the x86 release at 1f3f5735.
[S3 lib](../history/M9-T104-S3-lib.md) qualified the x86 release at 80fb8418.
[S2 emulator](../history/M9-T104-S2-emulator.md) qualified the x86 release at f1c9daaf.
[S1 Lib](../history/M9-T104-S1-lib.md) qualified the x86 release at e89aa6c5.
The [T103 audit](../history/M9-T103-completion-audit.md) records the x86
release with both CPU profiles, executor pending check and private debug binding.
The [XP ledger](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-155-mode-13h-pitch)
remains at 818 effective sites and 4952 lines in 84 paths.

## Recent M9 Closures

| Task | Closure |
| --- | --- |
| T103 | [Completion audit](../history/M9-T103-completion-audit.md) through S4 P7 at 39dd22cd. |
| T102 | [Completion audit](../history/M9-T102-completion-audit.md) through S4 P155 at d4a32426. |
| T101 | [Completion audit](../history/M9-T101-completion-audit.md) through S16 at a4783b2b. |
| T100 | [Completion audit](../history/M9-T100-completion-audit.md) through P58 at 9c90597b. |

## Recent Governance

- [Td S26 records review](../history/M9-Td-S26-record-reconciliation.md) is closed.
- [Td S25 maintenance script migration](../history/M9-Td-S25-maintenance-script-migration.md) is accepted and closed.
- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.
- [Td S23 timestamp governance](../history/M9-Td-S23-build-timestamp.md) is closed.
