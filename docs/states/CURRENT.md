# Project Status

## Current Work

M9 Td S30 [P1](../etc/evidence/softpc/m9-td-s30-headers.md) awaits owner acceptance.

Open task awaiting owner: T106.

## Current Technical Baseline

M9 T106 [S14](../history/M9-T106-S14-sb-resource-boundary.md) is accepted and closed at ce2be0fb. All 221 cases passed. The effective XP inventory is 630 sites and 3994 lines.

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

## M9 Td S30 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Governance |
| Admission And Approval | Owner accepted S14 and admitted Td S30 for interface rules. |
| Objective | Define direct include ownership and baseline the migration. |
| Non-goals | Source, tests, build changes, releases, mirror and external repositories. |
| Reference Baseline | ce2be0fb |
| Candidate Proposal | [Interface inventory](../proposals/m9-header-inventory.md) |
| Files And ABI Surface | Coding rules, design, history, evidence and queue only. No ABI change. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md) and [documentation](../rules/DOCUMENT.md). |
| Verification | Inventory reconciliation, reference checks, documentation governance and residue checks. |
| Expected Markers | Source and test counts with explicit exclusions and remediation owners. |
| Asset Needs | In-memory inspection of tracked files and existing compilation metadata. No media. |
| Reporting Requirements | Baseline, scope limits, sequence and verification results. |
| Stop Conditions | Conflicting owner or need for product edits. |
| Exit Criteria | One rule authority, linked evidence and ordered implementation proposal, verified and pushed. |
| Original Owner Request | 验收 S14，准入 Td S30。第一阶段，先通过 Td 将规则写入 docs/rules/CODING.md，必要时同步架构和设计文档。明确组件、内部子组件、平台实现与测试夹具的所有权。除 XP 镜像及对应生成模板另行治理外，所有跨组件直接引用的项目头文件必须以 _interface.h 结尾，包括接口头自身的依赖。后缀是必要条件，依赖方向和消费者授权仍须合法。禁止反向依赖、跨组件直接包含实现文件。同组件内部及其自身白盒单测可访问自身私有头。外部单测、集成测试及跨组件共享夹具遵守同一规则。系统和第三方头按来源区分。 |
| Similar-Issue Sweep | Include every non-mirror C source and header, platform and fixture consumers, and direct implementation imports. |
