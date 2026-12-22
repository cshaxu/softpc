# Project Status

## Current Work

T106 remains open. S60 P2–P7 approved. Work proceeds from tests to ownership and implementation.

## M9 T106 S60 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved P2 through P7 after P1. Unfreeze Lib only for this work and adapt affected consumers. |
| Objective | Strengthen Console coverage and ownership, simplify synchronization and output, and isolate event-copy experiments. |
| Non-goals | No external repository edits, new Linux implementation, guest changes or manual INI edits. |
| Reference Baseline | SoftPC 916287b8. NXVM 77dfb902 and NTVDM64 2a1ec8ba are read-only references. |
| Candidate Proposal | [Lib Console audit](../proposals/lib-console.md) |
| Files And ABI Surface | Logical Console and tests, shared include checks, affected consumers and contract documentation. |
| Applicable Rules | Execution, documentation, architecture, coding and source layout. |
| Verification | Parallel research, focused cases, isolated before/after performance and behavior for optimizations, full delivery from Lib including desktop and audio. |
| Expected Markers | Disposition for every Console file and operation, with direct and indirect consumers separated. |
| Asset Needs | Own build/s60 and delivery runs. Four hours, six GiB and five minutes without progress. Preserve both INIs and media. |
| Reporting Requirements | First-principles design, dependencies, seven areas, evidence limits and staged recommendations. |
| Stop Conditions | Reject unmeasured optimization, semantic regression, lost coverage or unrelated changes. |
| Exit Criteria | Complete P2–P7 with evidence, seven-area review, publication and remote verification. Await acceptance. |
| Original Owner Request | 好，准入T106 S60，采用多agent并行审计Lib Console，按照S57、S58的标准，从第一性原理重建的角度，根据架构、接口、职责、依赖关系及七项代码质量，核实三仓实际消费者，给我完整的审计报告和整改建议，先不实施。 |
| Implementation Request | 好，批准S60追加P2至P7，按照你的建议依次实施。公共Lib仅限本次整改解冻，允许同步整改受影响的外层消费者。采用多agent并行预研，性能优化先隔离实测，确认有收益且不影响正确性后再实施。保持架构统一、代码极简、圈复杂度最低，不降低有效测试覆盖，自行设定目标持续执行到全部完成，老规矩大五件套。 |
| Similar-Issue Sweep | Compare all event kinds, adapters, output paths, test substitutes, negative checks and ownership gates. |

## Current Technical Baseline

[S59](../history/M9-T106-S59-ui-selection.md) accepted and closed through P4 (4b40e390). Shared components remain frozen.

[S58](../history/M9-T106-S58-lib-base.md) accepted and closed through P21 (33768d48). Shared components remain frozen.

[S57](../history/M9-T106-S57-types.md) accepted and closed through bb993c0f.

[S56](../history/M9-T106-S56-library.md) accepted and closed through a493281b.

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

Shared components are frozen again after S34 verifier work. XP inventory at S24 was 640 sites and 4025 lines. S25 P1 had 653 sites and 4095 lines. S25 P2 had 652 sites and 4089 lines. S29 P3 had 650 sites and 4086 lines. S37 P1 had 651 sites and 4093 lines. S38 P2 has 652 sites and 4096 lines. S43 P1 had 653 sites and 4098 lines. S45 P3 and P5 have 654 sites and 4103 lines.

[S31](../history/M9-T106-S31-unit-ownership.md) accepted and closed at 019bbd31.

[S32](../history/M9-T106-S32-delivery.md) accepted and closed at 97f45030.

[S33](../history/M9-T106-S33-layer-selection.md) accepted and closed at 67295361.

[S34](../history/M9-T106-S34-verifier-efficiency.md) accepted and closed at ac7526e3.

[S35](../history/M9-T106-S35-restart-template-timing.md) accepted and closed at b12d539e.

[S36](../history/M9-T106-S36-build-reuse.md) accepted and closed through b1bf79e7.

[S37](../history/M9-T106-S37-physical-word.md) closed at 6ef59f75.

[S38](../history/M9-T106-S38-physical-store.md) accepted and closed through 227cf232.

[S39](../history/M9-T106-S39-test-link-reuse.md) accepted and closed at 4344b877.

[S40](../history/M9-T106-S40-cleanup-batching.md) accepted and closed at d299a1a7.

[S41](../history/M9-T106-S41-qualification-budget.md) accepted and closed through cdfa7f91. Retain C2.

[S42](../history/M9-T106-S42-guest-and-delivery.md) accepted and closed through a848ef93 with P3 research through 63d6fa4c. Shared components remain frozen.

[S43](../history/M9-T106-S43-delivery-recheck.md) accepted and closed through 799d3a35.

[S44](../history/M9-T106-S44-unit-link-scope.md) accepted and closed through 91d72164.

[S45](../history/M9-T106-S45-startup-audio.md) accepted and closed through 34268e52. Shared components are frozen.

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

[Library S47–S50](../history/M9-T106-S50-library.md), [S51–S54](../history/M9-T106-S54-library.md) and [S55](../history/M9-T106-S55-library.md) integrated through cf476ae1. T106 remains open. [S46 research](../history/M9-T106-S46-research-handoff.md) awaits owner review.
