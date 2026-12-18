# Project Status

## Current Work

M9 T106 S31 implements the [unit audit](../proposals/m9-unit-ownership.md) in provider order. T106 remains open.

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

The eight shared components are unfrozen only for S31 remediation. Shared production changes need separate owner approval. XP inventory at S24 was 640 sites and 4025 lines. S25 P1 had 653 sites and 4095 lines. S25 P2 had 652 sites and 4089 lines. S29 P3 has 650 sites and 4086 lines.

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

## M9 T106 S31 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S30 and approved S31 audit then P2 through P10 in provider order. |
| Objective | Account for unit behavior, ownership, density and dependencies from inner providers to outer consumers. |
| Non-goals | No production edits, no coverage reduction or changes to user configuration or media. |
| Reference Baseline | d697b936, configured Windows x86 Ninja Release with both CPU profiles. |
| Candidate Proposal | [Unit ownership review](../proposals/m9-unit-ownership.md) |
| Files And ABI Surface | Unit tests, fixtures, manifests, assembly, gates and records. No ABI change. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [documentation](../rules/DOCUMENT.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md). |
| Verification | Reconcile CTest identities with Ninja, fixture commands, sources and checks. Verify documentation, links and diff. Focused controls per change, then full cached build and rebuild, both releases, all units, integrations and checks, commit and push. |
| Expected Markers | 189 unique unit entries reconciled. Identify any gaps outside this configured inventory. |
| Asset Needs | Coordinator owns build/t106-s31 including parallel lib, compat and mirror scratch. 4 GiB, 20 minutes per job, five minutes without progress, log and exit files. |
| Reporting Requirements | Keep, merge, move, delete and add proposals with reasons, receivers and proof limits. |
| Stop Conditions | Stop any affected change on lost coverage, production changes or mismatched evidence. |
| Exit Criteria | All ledger decisions resolved, final large five and owner review. |
| Original Owner Request | 好，验收通过，收口S30，准入T106 S31，按照你的建议采用多agent并行审计全组件单元测试的覆盖密度、职责归属和依赖关系，公共八组件仅限本次整改解冻。先给我完整的保留、合并、迁移、删除、补充清单，暂不实施。按照组件内层到外层的顺序来执行治理。 好，批准S31追加P2至P10，按照你的建议从内层到外层依次实施。采用多agent并行执行，主会话负责复核、验证和合入，公共八组件仅限本次整改解冻。保持架构统一、代码极简、圈复杂度最低，不降低有效测试覆盖，老规矩大五件套。自行设定目标持续执行到全部完成。如果要修改生产代码公共四组件，需要严格审批，由我批准。 |
| Similar-Issue Sweep | Compare direct includes, linked objects, assertion ownership, wrappers, profiles, fixtures, platform variants and integration witnesses. |
