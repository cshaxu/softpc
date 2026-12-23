# M9 Td S35 Independent KVM tier

Completed at 7d462d8b. Documentation and link checks passed.

## M9 Td S35 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Governance |
| Admission And Approval | Owner approved the governance step before S65 P10–P15. |
| Objective | Require an independent KVM layer and inward-only contracts. |
| Non-goals | No production or peer changes. |
| Reference Baseline | 30ee8675 |
| Candidate Proposal | [KVM scope](../proposals/kvm-frontend.md) |
| Files And ABI Surface | Architecture rules and task records. |
| Applicable Rules | Execution, documentation and architecture. |
| Verification | Documentation governance, link and diff checks. |
| Expected Markers | Five paired shared owners with a separate KVM tier. |
| Asset Needs | None. |
| Reporting Requirements | Rule delta and push confirmation. |
| Stop Conditions | No product changes in Td. |
| Exit Criteria | Push the rules and restore S65. |
| Original Owner Request | 好，接下来，组建新的kvm组件，和lib、emulator平行，构建新的src/kvm, test/kvm两个公共组件，从公共八组件变为公共十组件。lib/kvm-types => kvm/types, lib/kvm-base => kvm/base, lib/kvm-window => kvm/window, lib/kvm-console => kvm/console, emulator/kvm => kvm/session。原 lib/console, lib/console-broker, emulator/control 保持位置不动。通用按键和输入类型应该交回 lib/types。好，按照你的规划来，开始执行，做好组件内外分层严格单向引用，src/test/脚本/门禁对称齐全，按照代码质量8项标准严格执行。准许多agent同时执行加快速度 |
| Similar-Issue Sweep | Search active rules for component order, frame ownership and layer scope. |
