# Project Status

## Current Work

M9 T107 S20 P1 delivered for owner acceptance. Owner accepted [S19](../history/M9-T107-S19-app-ownership.md) at 6bfbb8dd.

## Current Technical Baseline

M9 T107 S20 from 6bfbb8dd. Windows x86 SPC386 and SPC486. Global full 246/246 (206 unit, 20 integration, 20 checks), 73.99 s including 6.38 s build, 1.79 s rebuild, 1.47 s dual publication and 47.44 s testing. Both releases verified SHA-256 80301eb98a6b9c046bc8f07984152f850528711b86c8c4bce5e4471c5365c5f0 with INIs preserved. All shared pairs frozen again.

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

- [Td S37](../history/M9-Td-S37-ledger.md) completed.

- [Td S36](../history/M9-Td-S36-construction-contracts.md) completed at 6e36e368.

- [Td S35](../history/M9-Td-S35-kvm-tier.md) completed at 7d462d8b.

- [Td S34](../history/M9-Td-S34-quality-symmetry.md) completed at 43c25b92.

- [Td S33](../history/M9-Td-S33-layer-rules.md) completed at 664ff3d1.

- [Td S32](../history/M9-Td-S32-delivery-rules.md) completed at cca49e63.

- [Td S31](../history/M9-Td-S31-mirror-evidence.md) completed at 80e3befc.
- [Td S30](../history/M9-Td-S30-header-inventory.md) accepted and closed.

## M9 T107 S20 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner closed S19 and approved S20 PC policy separation. |
| Objective | Independently build and consume PC Hotkey including policy. |
| Non-goals | Preserve user behavior and leave peer trees, other public components and mirrors untouched. |
| Reference Baseline | S19 6bfbb8dd, Windows x86. |
| Candidate Proposal | [Hotkey ownership](../proposals/hotkey-ownership.md) |
| Files And ABI Surface | Temporarily open src and test ibmpc-product only, with corresponding design notes. |
| Applicable Rules | Task reading set, architecture, coding, execution and documentation. |
| Verification | One global full with standalone policy, header, graph and behavior checks. |
| Expected Markers | No Debug or Command in standalone Hotkey and no duplicate policy compilation. |
| Asset Needs | No new media. Coordinator owns build/t107-s20 and delivery run directories, four GiB, 20 minutes per run and four minutes idle. |
| Reporting Requirements | Record eight-area review, evidence, exceptions and delivery hashes. |
| Stop Conditions | Unexplained behavior or coverage changes, frozen changes or unresolved delivery failures. |
| Exit Criteria | Reviewed remote delivery, cleanup and owner acceptance. |
| Original Owner Request | Move Policy into Hotkey, preserve composition and document peer adoption. |
| Similar-Issue Sweep | Check both peer policies, optional Floppy, aggregate Entry, injection-only consumers and RunOS display selection. |
