# Project Status

## Current Work

M9 T107 S13 is active. Owner reopens the shared import after divergence of three pairs.

## Current Technical Baseline

M9 T107 S12 delivered 1a4a3aea. Windows x86 supports SPC386 and SPC486. Both releases verified SHA-256 b6c7e2c5031bfa3e2649f7702df3a54e488b21a020b6b1097b98c375bcf757ca with INIs preserved. Twelve shared directories frozen. Independent 145/145 and global 249/249. XP mirror and template trees unchanged from T106.

## Recent M9 Closures

| Task | Closure |
| --- | --- |
| T107 | [Completion audit](../history/M9-T107-completion-audit.md) through S12 at 1a4a3aea. |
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

## M9 T107 S13 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Owner-Reopen |
| Admission And Approval | Owner explicitly reopens T107 for sequential S13 through S17. The B interfaces diverged after S12. |
| Objective | Drive A help contract and static table proof. |
| Non-goals | No legacy dialect, XP, public A, peer edits or peer build dependency. |
| Reference Baseline | SoftPC 2aba1cd4 plus preceding steps. Reviewed B source 28cb82cafb83022d0478930e643c411ce915e155. |
| Candidate Proposal | [Import brief](../proposals/b-sync.md) |
| Files And ABI Surface | B pairs and necessary application consumers, tests, build, docs and package only. |
| Applicable Rules | Task Reading Set including UI, coding, architecture, execution and documentation. |
| Verification | IBMPC Product outward small, repository gates and double publication. |
| Expected Markers | Selected inventory passes, both hashes match and INIs unchanged. |
| Asset Needs | Existing assets only. Coordinator owns build/delivery*, t107-ini, t107-debug and t107-review scratch, 15 minutes per run, 4 GiB and 4 minutes idle limit. |
| Reporting Requirements | Diff, owners, tests, release and Git proof, eight-area review at closure. |
| Stop Conditions | Unexpected drift, changed media, missing checks or failed qualification. |
| Exit Criteria | Reviewed delivery pushed to main and verified. |
| Original Owner Request | Reopen T107, import B verbatim, unify INI without legacy syntax, remove duplicate implementations, small per S and final large. |
| Similar-Issue Sweep | Check all input records, help counts, linear handlers and build consumers across selected roots. |
