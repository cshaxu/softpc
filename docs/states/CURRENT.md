# Project Status

## Current Work

M9 T107 S19 P1 through P15 delivered for owner acceptance. Owner accepted [S18](../history/M9-T107-S18-ten-directory-split.md) at b482d1c2.

## Current Technical Baseline

M9 T107 S19 from b482d1c2. Windows x86 SPC386 and SPC486. Global full 246/246 in 50.29 s including 40.14 s of verification tests. Both releases verified SHA-256 730a85a4be7c364bac7b4cd72c91c1c703e9f34d397769cb5ab09cb68e20e56f with INIs preserved. Shared ten directories and XP sources unchanged.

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

## M9 T107 S19 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S18 at b482d1c2 and approved S19 P1 through P15. |
| Objective | Govern App-owned code, tests, targets and tools under the eight quality rules. |
| Non-goals | Keep the five shared pairs, recovered production and test sources, templates, media and user configuration frozen. No peer changes. |
| Reference Baseline | S18 b482d1c2, Windows x86 with SPC386 and SPC486. |
| Candidate Proposal | [App ownership](../proposals/app-ownership.md) |
| Files And ABI Surface | App Compat, Machine, Product and fixtures, integration, repository tooling, build and documentation. Preserve release names and binding contracts. |
| Applicable Rules | Task reading set, architecture, coding, execution and documentation. |
| Verification | Negative controls for names and dependency direction, equivalence and build probes, cached build, dual publish and global full. |
| Expected Markers | Both CPU profiles, same test inventory, exact binding exceptions, no unowned targets or changed frozen paths. |
| Asset Needs | No new media. Coordinator owns build/t107-s19 and delivery run directories, four GiB, 20 minutes per run and four minutes idle. |
| Reporting Requirements | Record eight-area review, evidence, exceptions and delivery hashes. |
| Stop Conditions | Unexplained behavior or coverage changes, frozen changes or unresolved delivery failures. |
| Exit Criteria | Reviewed remote delivery, cleanup and owner acceptance. |
| Original Owner Request | Apply all nonshared audit findings in a new S, maintaining the public ten-directory freeze. |
| Similar-Issue Sweep | Trace all App providers and consumers, root builds, registrations and tools including alternate CPU and failure tests. |
