# Project Status

## Current Work

M9 T106 S9 is active.

## Current Technical Baseline

M9 T106 [S8](../history/M9-T106-S8-convergence.md) is accepted and closed
through 887c4518. The effective XP inventory is 630 sites and 3994 lines.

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

- [Td S28](../history/M9-Td-S28-production.md) accepted and closed.

- [Td S26 records review](../history/M9-Td-S26-record-reconciliation.md) is closed.
- [Td S25 maintenance script migration](../history/M9-Td-S25-maintenance-script-migration.md) is accepted and closed.
- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.
- [Td S23 timestamp governance](../history/M9-Td-S23-build-timestamp.md) is closed.

## M9 T106 S9 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved four ordered stages and delegated review and integration to the coordinator. |
| Objective | Repair configure invalidation, shared CI triggers and test registration coverage. |
| Non-goals | Frozen shared trees, guest content and XP runtime changes. |
| Reference Baseline | 0f3f0dc3 on main. S8 established the prior product baseline. |
| Candidate Proposal | [Quality review](../proposals/m9-quality-followup.md) |
| Files And ABI Surface | Root CMake, CI and test ownership checks. No public ABI change. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [coding](../rules/CODING.md), [architecture](../rules/ARCHITECTURE.md), [documentation](../rules/DOCUMENT.md). |
| Verification | Dependency graph, rejected ROM and missing test probes. Cached x86 build, unchanged rebuild, publication and full CTest by environment. |
| Expected Markers | Fresh PE timestamp, matching hashes and passing unit, integration and check inventories. |
| Asset Needs | Preserve INI and media. Coordinator owns build/quality-next for staged proposals and qualification, 2 GiB, 30 min/job and 5 min idle limit. |
| Reporting Requirements | Evidence, complexity, coupling, numstat, exceptions and remote commit. |
| Stop Conditions | Unrelated edits in scope, changed public contract or unexplained regression. |
| Exit Criteria | Focused probes and regression pass, self-review and pushed delivery, followed by coordinator review. |
| Original Owner Request | 批准。请你按照多agent执行；主会话负责推进、验证、合入和审计每subagent预研成果 |
| Similar-Issue Sweep | Check sibling inputs and consumers for Root CMake, CI and test ownership checks and record disposition. |
