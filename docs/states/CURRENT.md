# Project Status

## Current Work

M9 T107 S31 P2 test repair verified for owner review. Shared packages frozen. T107 remains open.

Owner accepted and closed [S30](../history/M9-T107-S30-shared-unit-ownership.md) at ece3e8ed. Shared packages remain frozen.

Owner accepted and closed [S29](../history/M9-T107-S29-synchronization-contracts.md) at 6fdc0fdd.

Owner accepted and closed [S28](../history/M9-T107-S28-shared-quality-review.md) at d330d905.

Owner accepted and closed [S27](../history/M9-T107-S27-test-correspondence.md) at c00a30a7. The shared packages remain frozen.

[S26](../history/M9-T107-S26-application-platform.md) closed under owner delegation at 10b2b609. Shared components and XP sources frozen.

Owner accepted and closed [S25](../history/M9-T107-S25-test-driver-costs.md) at c7660ab1. Shared components frozen.

Owner accepted and closed [S24](../history/M9-T107-S24-construction-publication.md) at 8d0d13b7. [S23](../history/M9-T107-S23-initial-fullscreen.md) closed under owner authorization at 20ebddec. Owner accepted [S22](../history/M9-T107-S22-dsp-reset.md) at e30acaf9.

## Current Technical Baseline

M9 T107 S31 P2 [App qualification](../proposals/win31-echo.md#p2-repair-and-review) 114/114 from app-softpc with unchanged shared packages.

Previous global baseline M9 T107 S30 P1 Windows x86 SPC386 and SPC486. Full 254/254 in 59.53 s before Git. Both releases verified SHA-256 232377b14f1abb5d3ad0492d8899bef17c2f4915145fc33286fc29f3e8868080 with INIs preserved. See [qualification](../history/M9-T107-S30-shared-unit-ownership.md#p1-verification-and-eight-checks).

## Recent M9 Closures

| Task | Closure |
| --- | --- |
| T106 | [Completion audit](../history/M9-T106-completion-audit.md) through S80 at e9b6fc80. |
| T105 | [Completion audit](../history/M9-T105-completion-audit.md) |
| T104 | [Completion audit](../history/M9-T104-completion-audit.md) |
| T103 | [Completion audit](../history/M9-T103-completion-audit.md) through S4 P7 at 39dd22cd. |
| T102 | [Completion audit](../history/M9-T102-completion-audit.md) through S4 P155 at d4a32426. |
| T101 | [Completion audit](../history/M9-T101-completion-audit.md) through S16 at a4783b2b. |

## Recent Governance

- [Td S38](../history/M9-Td-S38-unit-ownership.md) completed at 41887c24.

- [Td S37](../history/M9-Td-S37-ledger.md) completed.

- [Td S36](../history/M9-Td-S36-construction-contracts.md) completed at 6e36e368.

- [Td S35](../history/M9-Td-S35-kvm-tier.md) completed at 7d462d8b.

- [Td S34](../history/M9-Td-S34-quality-symmetry.md) completed at 43c25b92.

- [Td S33](../history/M9-Td-S33-layer-rules.md) completed at 664ff3d1.

- [Td S32](../history/M9-Td-S32-delivery-rules.md) completed at cca49e63.

- [Td S31](../history/M9-Td-S31-mirror-evidence.md) completed at 80e3befc.

## M9 T107 S31 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S30 and admitted S31 investigation, then approved the P2 repair. |
| Objective | Prevent the first C echo timeout after the Win3.1 DOS mode switch. |
| Non-goals | No production edits, guest changes or relaxed qualification. |
| Reference Baseline | 3af33003 and the P1 findings. |
| Candidate Proposal | [Win3.1 echo investigation](../proposals/win31-echo.md) |
| Files And ABI Surface | Runtime restart integration driver, isolated probes and task records. Public ten directories frozen. |
| Applicable Rules | Task reading set, ownership, isolation, evidence and eight quality checks. |
| Verification | Isolated normal, contention and missing-C probes on overlays, then full delivery from app-softpc with global gates and dual publication. |
| Expected Markers | Confirm successive prompt frames with guest cursor activity before one C, original echo and later transitions. Missing C must fail. |
| Asset Needs | Coordinator owns build/s31, per-run output and exit logs, 4 GiB, 20 minutes per batch, 4 minutes idle. Preserve caches and media. |
| Reporting Requirements | Evidence, causal scope, alternatives, recommendation and limitations. |
| Stop Conditions | Unsafe writes, unexpected input changes, unbounded waits or budget exhaustion. |
| Exit Criteria | Focused proof, regression, review, push and clean scratch. Await owner acceptance. |
| Original Owner Request | 好，保持公共十组件冻结，准入T107 S31，采用多agent并行调查Win3.1重启后首字符回显偶发超时的问题，先隔离实测，找到确切原因，给我完整的调查报告和修复建议。 P2 批准修复 |
| Similar-Issue Sweep | Compare other prompt waits, input and rendering transitions. |
