# Native host research handoff

S46 was allocated on the main checkout at 312e4595. Its researcher
recorded the P1 research result in the staged native-host-study proposal
(blob ab4764c377675bc1a3746e387cac80d227be51a3). No production adoption
or owner acceptance is claimed here. The independent library branch
preserves this allocation and starts its work at S47. The main checkout
owns the study and its final record.

T106 S46 P1 research is ready for owner review. No product change was adopted.

## M9 T106 S46 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved parallel research only after S45. |
| Objective | Measure native x64 CCPU port cost, testing fixed-width GDP first. |
| Non-goals | No production, template, shared component, release or WHP changes. |
| Reference Baseline | 312e4595, XP SP1 a2f6d7c93, historical f94d0bbc. |
| Candidate Proposal | [Native host study](M9-T106-S46-native-host-study.md) |
| Files And ABI Surface | Documentation only. Disposable copies of the product, C-VID, ABI and test fixtures. |
| Applicable Rules | Execution, architecture, coding, documentation and source research rules. |
| Verification | Trace GDP and pointer carriers, compare x64 compile, link, boot and device evidence. Run documentation gates. Full qualification deferred to an admitted implementation. |
| Expected Markers | PE32+ identity, actual guest marker or first failure, measured mirror deltas. |
| Asset Needs | Read-only fixed ROMs and local disposable guest fixtures. Coordinator owns build/s46, history reviewer build/s46-history. Limit 90 minutes, 4 GiB and five minutes without progress. |
| Reporting Requirements | Distinguish compilation, boot, correctness, measured cost and remaining uncertainty. |
| Stop Conditions | Stop a probe on unsafe media access, scope breach or budget exhaustion. |
| Exit Criteria | Compare A–D with evidence and migration advice. Return to owner before product changes. |
| Original Owner Request | 好，准入T106 S46，采用多agent并行预研x64迁移，重点审计C-VID的16个GDP偏移和宿主指针传递，优先验证方案C。先隔离实测，尝试编译链接并启动x64 CCPU，给我完整的方案对比、XP镜像diff规模和迁移建议，暂不修改生产代码。 |
| Similar-Issue Sweep | Include indirect GDP operands, local frames, callback addresses, serial and other pointer conversions. |
