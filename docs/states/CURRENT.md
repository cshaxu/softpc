# Project Status

## Current Work

M9 T107 S22 delivered for owner acceptance. Owner accepted and closed [S21](../history/M9-T107-S21-independent-features.md) at ab197a78 and [S20](../history/M9-T107-S20-hotkey-ownership.md) at 1714b9d1.

## Current Technical Baseline

M9 T107 S22 from 810fb1c7. Windows x86 SPC386 and SPC486. Global full 246/246 (206 unit, 20 integration, 20 checks), 51.31 s. Both releases verified SHA-256 97045b6f2288c30eafa91c0ab086ebd6f5009967593cb72ee8840b6c356234ce with INIs preserved. Shared components remain frozen.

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

## M9 T107 S22 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved option four for DSP and MIDI isolation. |
| Objective | Restore XP MPU independence when resetting DSP. |
| Non-goals | No new hardware, audio backend or snapshot format. |
| Reference Baseline | 810fb1c7 and XP SP1 a2f6d7c93. |
| Candidate Proposal | [DSP reset](../proposals/dsp-reset.md) |
| Files And ABI Surface | Existing nt_sb.c port adapter, device tests and manifest. No ABI change. |
| Applicable Rules | Task reading set, mirror, architecture, coding, execution and documentation. |
| Verification | Failing and passing port tests, Win95 and Me overlays, global full. |
| Expected Markers | MIDI traffic continues through DSP reset. MPU reset remains effective. |
| Asset Needs | Read-only snapshots and overlay media. Coordinator owns build/t107-s22 and delivery runs, four GiB, 20 minutes per run, four minutes idle. |
| Reporting Requirements | Eight-area audit, mirror delta and release evidence. |
| Stop Conditions | Unexpected disk writes, regression or unresolved validation failure. |
| Exit Criteria | Verified delivery, cleanup and owner acceptance. |
| Original Owner Request | Move MPU initialization out of DSP reset and verify both Windows guests. |
| Similar-Issue Sweep | Device reattach, explicit reset, parser and archive lifetime. |
