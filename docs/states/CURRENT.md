# Project Status

## Current Work

M9 T103 S1 is active. The owner accepted and closed T102 through S4.

## M9 T103 S1 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | New |
| Admission And Approval | Owner closed T102 and admitted T103 for both performance and architecture optimization. S1 establishes the baseline. |
| Objective | Map runtime ownership and measure mouse-driven refresh, frame delivery and snapshot I/O. Identify structural simplifications and costs with reproducible evidence. |
| Non-goals | No production changes in this baseline step. No preselected architecture, second executor, protocol change or relaxation of media verification. |
| Reference Baseline | T102 through d4a32426, x86 release, SPC386 and SPC486. Use the same workload and configuration for paired measurements. |
| Candidate Proposal | [Runtime performance and architecture](../proposals/m9-runtime-performance-investigation.md). |
| Files And ABI Surface | Trace src/app-softpc machine and Compat, src/emulator session and UI, src/lib KVM and storage, relevant tests and build entries. No ABI change. |
| Applicable Rules | Execution, architecture, coding and documentation rules, current system architecture and source layout. |
| Verification | Repeat controlled workloads per profile. Cross-check input, cursor, pixels, snapshot integrity and restore outcomes. Run focused tests for measurements and full applicable gates for any retained tooling. |
| Expected Markers | Named caller and owner, trigger, thread, copies and conversions per path. CPU time, latency, work counts, I/O volume and variation with units and sample counts. |
| Asset Needs | S1 executor owns build/t103-s1, 4 GiB, two hours per run, 15 minutes without progress. Use disposable overlays only. Protect published INIs, media and snapshots. |
| Reporting Requirements | Describe the baseline, ranked causes, alternatives, structural and timing evidence, trade-offs and unresolved questions. Separate architecture and performance outcomes. |
| Stop Conditions | Stop the affected experiment on conflicting changes, mutable source media, measurement interference or unclear state ownership. Record the limitation and continue independent paths. |
| Exit Criteria | Each of the three workloads has a reproducible baseline and ownership map. Each proposed change has a measurable acceptance test or a documented reason to leave the path intact. |
| Original Owner Request | 好，收口S4和T102，准入T103.不过，不是性能优化，是性能+架构优化 |
| Similar-Issue Sweep | Trace equivalent console and window consumers, both CPU profiles, and in-memory and file-backed snapshot paths. Identify shared causes before recommending local changes. |

## Current Technical Baseline

The [T102 completion audit](../history/M9-T102-completion-audit.md) records
the x86 release, both CPU profiles and the final Mode 13h correction.
The [XP ledger](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-155-mode-13h-pitch)
has 818 effective U0 sites and 4952 lines in 84 paths. Preserve the
existing projection and the single-owner architecture during measurement.

## Recent M9 Closures

| Task | Closure |
| --- | --- |
| T102 | [Completion audit](../history/M9-T102-completion-audit.md) through S4 P155 at d4a32426. |
| T101 | [Completion audit](../history/M9-T101-completion-audit.md) through S16 at a4783b2b. |
| T100 | [Completion audit](../history/M9-T100-completion-audit.md) through P58 at 9c90597b. |

## Recent Governance

- [Td S26 records review](../history/M9-Td-S26-record-reconciliation.md) is closed.
- [Td S25 maintenance script migration](../history/M9-Td-S25-maintenance-script-migration.md) is accepted and closed.
- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.
- [Td S23 timestamp governance](../history/M9-Td-S23-build-timestamp.md) is closed.
