# Project Status

## Current Work

M9 T101 reduces differences against pinned XP SP1. S1 is [closed](../history/M9-T101-S1-x86.md).
S2 P1 removes x64-only mirror adaptations. P2 reports only enabled
branch bodies per owner instruction. S2 awaits owner acceptance.
Td S25 awaits acceptance.

## M9 T101 S2 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S1 and admitted S2. The sole supported SoftPC build is x86. |
| Objective | Restore XP at every site changed solely for x64. Measure against pinned XP. |
| Non-goals | No loss of x86 fixes, selected branch exclusions or product behavior. No NTVDM64 edits. |
| Reference Baseline | f94d0bbc and XP SP1 a2f6d7c93aa4f11efc51147566d5961c59a8ef89. |
| Candidate Proposal | [XP diff reduction on x86](../proposals/m9-x86-xp-reduction.md) |
| Files And ABI Surface | All softpc.new paths, direct x86 consumers, related verification, provenance and package. |
| Applicable Rules | Execution, coding, architecture, documentation and source research rules. Apply the owner-approved x86 matrix. |
| Verification | Full cached x86 builds, timestamp controls, mirror and ABI checks, all unit and integration cases, publication digest. |
| Expected Markers | XP delta decreases. No x64-only mirror adaptations. |
| Asset Needs | S2 owns build/t101-s2 and build/publish-transaction. Hidden logs and exit files, 4 GiB, two hours, 15 minutes without progress. Preserve unrelated scratch and user data. |
| Reporting Requirements | Commit, push, test coverage, package hash and link, changed paths, XP delta inside enabled branches only and limitations. |
| Stop Conditions | Stop on unexplained behavioral change or XP delta growth. Preserve unrelated edits. |
| Exit Criteria | All 476 paths reconciled and verified x86 package delivered for acceptance. |
| Original Owner Request | 好，收口S1，准入S2，请你消除所有x64带来的针对xp原版代码的diff点位改动。这些改动大约占当前所有diff的90%左右。 |
| Similar-Issue Sweep | Compare every pinned path including generated C-VID, native-width storage and pointer ABI. Check consumers and gates. |

## Current Technical Baseline

[S2 ledger](../etc/evidence/softpc/m9-t101-s2-dir.tsv) covers 476 paths,
110 different in enabled x86 branch bodies, +5156/-5886 in 3036 U0
and 2715 U3 hunks. Exclude inactive XP bodies, #error and #line.
The x86 machine uses
the XP GDP block and direct C-VID offsets. The published target remains
softpc32.exe.

## Recent M9 Closures

| Task | Closure |
| --- | --- |
| T100 | [Completion audit](../history/M9-T100-completion-audit.md) through P58 at 9c90597b. |
| T99 | [Completion audit](../history/M9-T99-completion-audit.md). |
| T98 | [Completion audit](../history/M9-T98-completion-audit.md). |

## Recent Governance

- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.
- [Td S23 timestamp governance](../history/M9-Td-S23-build-timestamp.md) is closed.
- Td S25 script migration is verified, awaiting owner acceptance; see Queue.
