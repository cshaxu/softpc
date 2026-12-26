# Project Status

## Current Work

M9 T107 S28 P2 and P3 active. Only the two reviewed fixes in Emulator Machine and Lib Win32 Console, their tests and manifests are unfrozen.

Owner accepted and closed [S27](../history/M9-T107-S27-test-correspondence.md) at c00a30a7. The shared packages remain frozen.

[S26](../history/M9-T107-S26-application-platform.md) closed under owner delegation at 10b2b609. Shared components and XP sources frozen.

Owner accepted and closed [S25](../history/M9-T107-S25-test-driver-costs.md) at c7660ab1. Shared components frozen.

Owner accepted and closed [S24](../history/M9-T107-S24-construction-publication.md) at 8d0d13b7. [S23](../history/M9-T107-S23-initial-fullscreen.md) closed under owner authorization at 20ebddec. Owner accepted [S22](../history/M9-T107-S22-dsp-reset.md) at e30acaf9.

## Current Technical Baseline

M9 T107 S27 at c00a30a7 on Windows x86 SPC386 and SPC486. Global full 250/250 (210 unit, 20 integration, 20 checks), 73.38 s before Git handoff. Both releases verified SHA-256 6fdd11773fece594a058550e56816ab586e3f13e32d18d704e69479bca419347 with INIs preserved.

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

## M9 T107 S28 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S27, requested the ten-directory review and approved the proposed Machine and Console repairs as separate commits with one combined large qualification. |
| Objective | P2 close paused-only admission when leaving pause. P3 distinguish cooked cancellation, read failure and committed delivery. |
| Non-goals | No other review findings, guest timing investigation, API or ABI changes, new runtime state, mirror or peer changes. |
| Reference Baseline | P1 ec092e6e reviewing c00a30a7. |
| Candidate Proposal | [Shared quality review](../proposals/shared-quality-review.md) |
| Files And ABI Surface | Machine machine.c, Win32 Console reader.c, corresponding existing white-box tests, four manifests, task records and the published product. |
| Applicable Rules | Current reading set including test ownership, contract regularity, layered construction, execution and documentation rules. |
| Verification | P1 standalone 145/145. P2 and P3 use focused before/after tests and a combined full delivery from Lib through both CPU profiles, desktop, native audio, all checks, dual publication, Git and remote review. |
| Expected Markers | Reject media and fresh debug leases during departure, preserve snapshots. No phantom completed line. Keep RAW input and real cancellation behavior. |
| Asset Needs | Coordinator owns build/s28-fix and associated delivery run directories, 5 GiB, 20 minutes per job and 5 minutes idle. Preserve both INIs, media and caches. |
| Reporting Requirements | Eight quality checks, exact changes, before/after evidence, full delivery results and limitations. |
| Stop Conditions | Stop on unapproved scope, unsafe release or unrelated changes in owned paths. Report failed and inconclusive checks. |
| Exit Criteria | Two fixes and owner tests verified, released and pushed, shared files refrozen for acceptance. |
| Original Owner Request | 这样吧，先收口S27，然后准入S28，要求是按照最新各项规范审查公共10组件的代码质量和规范性，包括生产代码。修复需要做多少代码改动。好 按照你的意见来修复 |
| Similar-Issue Sweep | Inspect all synchronous Machine registrations, lease and lifecycle paths, Console RAW and cooked exit, cancellation, rearm and rollback. |
