# Project Status

## Current Work

M9 T107 S23 active. Owner accepted and closed [S22](../history/M9-T107-S22-dsp-reset.md) at e30acaf9, [S21](../history/M9-T107-S21-independent-features.md) at ab197a78 and [S20](../history/M9-T107-S20-hotkey-ownership.md) at 1714b9d1.

## Current Technical Baseline

M9 T107 S23 from 79f42565. Windows x86 SPC386 and SPC486. Global full 246/246 (206 unit, 20 integration, 20 checks), 51.81 s. Both releases verified SHA-256 745d427270ecb2149b18ae3dc6f0f19f01a0ff9c9a7fbfe5898c89e23ebb4e67 with INIs preserved. Shared components frozen again.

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

## M9 T107 S23 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved initial fullscreen changes through closure. |
| Objective | Settle native geometry before first show and publish only the final viewport. |
| Non-goals | No delays, guest policy, peer edits or extra preference state. |
| Reference Baseline | 79f42565, Windows x86. |
| Candidate Proposal | [Initial fullscreen](../proposals/initial-fullscreen.md) |
| Files And ABI Surface | Open only shared Window, Session and affected consumers and tests for this task. Rebuild consumers. |
| Applicable Rules | Task reading set, architecture, coding, execution, UI and documentation. |
| Verification | First show, placement, viewport, capture, freeze, rebuild, global full. |
| Expected Markers | One initial adaptive viewport, no startup control. |
| Asset Needs | Existing desktop, coordinator-owned delivery runs, 4 GiB, 20 minutes per run and four minutes idle. |
| Reporting Requirements | Eight-area audit, migration and delivery. |
| Stop Conditions | Unexpected presentation changes or unresolved verification failures. |
| Exit Criteria | Verified remote, cleanup and authorized closure. |
| Original Owner Request | Initialize fullscreen through Window options for shared consumers. |
| Similar-Issue Sweep | Startup, CAF, CAI, frozen startup, failure and recreation. |
