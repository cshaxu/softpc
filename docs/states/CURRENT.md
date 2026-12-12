# Project Status

## Current Work

M9 T101 reduces differences against pinned XP SP1. S1 P1 delivers
x86-only compilation and publication and awaits owner acceptance. The remaining mirror
review awaits further admission. Td S25 still awaits acceptance.

## M9 T101 S1 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | New |
| Admission And Approval | Owner closes T100 and admits T101 S1 on 2026-12-11. The supported SoftPC build matrix is now x86 alone. This instruction supersedes previous dual-width delivery requirements for this product. |
| Objective | Stop building x64 SoftPC. Keep a single x86 build and publish only softpc32.exe. |
| Non-goals | No mirror edits, shared library changes, guest ABI changes, external installation cleanup or removal of user data. |
| Reference Baseline | 8cd05142 with last dual release 9c90597b. XP SP1 a2f6d7c93aa4f11efc51147566d5961c59a8ef89. |
| Candidate Proposal | [XP diff reduction on x86](../proposals/m9-x86-xp-reduction.md) |
| Files And ABI Surface | Root CMake project and presets, build and publication tools, preset gate, package and current operating documentation. Same SPC486 product and SPC386 unit coverage. |
| Applicable Rules | Execution, coding, architecture, documentation and source research rules. Apply the owner-approved x86 matrix. |
| Verification | Full cached x86 build, unit and gate suites, background and native integration suites, timestamp controls, publication digest, recovery and negative architecture checks. |
| Expected Markers | Only x86 presets. PE32 i386 softpc32.exe. No tracked x64 EXE or SoftPC x64 build. |
| Asset Needs | S1 owns build/t101-s1 and build/publish-transaction only. 2 GiB, two hours, 15 minutes without progress. Hidden jobs write logs and exit results there. Preserve all other scratch, caches, media and INI. |
| Reporting Requirements | Commit, push, test coverage, package hash and link, changed paths, XP delta and limitations. |
| Stop Conditions | Preserve unrelated changes and interrupted journals. Stop publication on failure or digest mismatch. |
| Exit Criteria | Verified x86-only delivery pushed and presented for owner acceptance. |
| Original Owner Request | 收口本S和本T。准入一个新的T任务，目标是减小和XP之间的镜像diff。它的S1目标是停止x64编译；仅发布x86版本 "softpc32.exe" |
| Similar-Issue Sweep | Check direct configure, old cache configuration, configure/build/test presets, publisher, package tests, distribution, documentation and governance fixtures. |

## Current Technical Baseline

[Last XP ledger](../history/M9-T100-S23-reduction.md) at 9c90597b
covers 476 paths, 216 different, +27617/-62144 in 7381 context hunks.
S1 changes only the supported host and package surface.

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
