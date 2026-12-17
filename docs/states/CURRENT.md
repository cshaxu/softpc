# Project Status

## Current Work

M9 T106 S14 [P1](../etc/evidence/softpc/m9-t106-s14-sb-resource-boundary.md) is verified and awaits owner acceptance.

## Current Technical Baseline

M9 T106 [S13](../history/M9-T106-S13-snapshot-hardware.md) is accepted and closed at ddb4dba9. The x86 package passed all 220 then-registered cases. S14 passed all 221 cases including the additional documentation check. The effective XP inventory is 630 sites and 3994 lines.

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

- [Td S29](../history/M9-Td-S29-documentation.md) accepted and closed.

- [Td S28](../history/M9-Td-S28-production.md) accepted and closed.
- [Td S27 BIOS record](../history/M9-Td-S27-bios.md) archived.
- [Td S26 records review](../history/M9-Td-S26-record-reconciliation.md) is closed.
- [Td S25 maintenance script migration](../history/M9-Td-S25-maintenance-script-migration.md) is accepted and closed.
- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.
- [Td S23 timestamp governance](../history/M9-Td-S23-build-timestamp.md) is closed.

## M9 T106 S14 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner closed Td S29 and admitted T106 S14. |
| Objective | Separate the App resource values from Compat and check real include paths. |
| Non-goals | Device semantics, archive changes, XP mirror and frozen packages. |
| Reference Baseline | 08fa2ff2 |
| Candidate Proposal | [Resource ownership](../proposals/m9-sb-resource-boundary.md) |
| Files And ABI Surface | Product, Compat header, build visibility, configuration tests and x86 boundary checks. Byte layout unchanged. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md) and [documentation](../rules/DOCUMENT.md). |
| Verification | Old and new boundary controls, eight profiles and full cached x86 delivery. |
| Expected Markers | Private imports rejected, valid composition accepted, complete CTest inventory and matching published hashes. |
| Asset Needs | Coordinator owns build/t106-s14, 512 MiB, 30 min per job, 5 min idle. Publish assets/binary and O:/assets/softpc-win95. Preserve INIs and media. |
| Reporting Requirements | Dependencies, code size, complexity, test results and release proof. |
| Stop Conditions | ABI drift, an unverified release or unrelated edits in scope. |
| Exit Criteria | Full delivery verified and pushed, owner acceptance pending. |
| Original Owner Request | 好，验收通过，收口Td S29，准入T106 S14，消除App对Compat的声卡资源依赖，修复对应门禁盲区，保持架构统一、代码极简、圈复杂度最低，老规矩大五件套。 |
| Similar-Issue Sweep | Check production and test includes, short and qualified paths, shared values and VM entry ownership. |
