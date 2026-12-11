# Project Status

## Current Work

M9 T100 S23 is implemented and verified, awaiting owner acceptance after P1 delivery.

Owner accepted and closed [S22](../history/M9-T100-S22-threeway-mirror-audit.md)
on 2026-12-11, confirming that restoring the MIDI-playing snapshot no longer
restarts the machine. Commit the new owner snapshot unchanged with the closure.
T100 remains open for future admission.

[S19](../history/M9-T100-S19-desktop-startup-investigation.md) remains unclosed;
[S21](../history/M9-T100-S21-xp-calibration.md) remains delivered and awaiting
acceptance. The old S22-labelled C-VID change is an accepted S20 supplement,
not a separate S22. Td S25 script migration still awaits owner acceptance.
See [Queue](QUEUE.md) and [TODO](TODO.md) for remaining work.


## M9 T100 S23 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner admits S23 on 2026-12-11; explicitly includes both DSP function relocations and correction of the invalid-vector test. |
| Objective | Withdraw four proven redundant guard groups and restore two DSP definitions to XP-relative order; minimize XP-relative added/deleted lines and hunks. |
| Non-goals | No guest behavior change, new fallback, host-policy move, shared-component change, or sibling repository modification; preserve other sessions and user media/configuration. |
| Reference Baseline | SoftPC 6eced730; XP SP1 a2f6d7c93aa4f11efc51147566d5961c59a8ef89, Source/XPSP1/NT/base/mvdm/softpc.new. External source is read-only comparison, never build input. |
| Candidate Proposal | [Admitted reduction](../proposals/m9-xp-redundant-diff-reduction.md) holds the finite ledger. |
| Files And ABI Surface | Four mirror files: c_intr.c, ccpusas4.c, timer.c, nt_sbdsp.c; irq_smoke.c; SAS restore private declaration/caller if removal makes lengths unused; mirror manifest. No second path or public ABI. |
| Applicable Rules | Execution, Coding, Architecture and Documentation rules; design/CODING and design/ARCHITECTURE; source/research policy. |
| Verification | Small five: both full cached Ninja/ccache builds, all unit tests and required gates, dual EXE publication with timestamp/hash verification, independent P commit and push. Focused IRQ, checkpoint, queue and DSP units included. |
| Expected Markers | No sentinel guard in do_intrupt; actual PIC acceptance boundaries retained; SAS restore machine-size checks retained; timer null falls through to zero; DSP event/size/rate validation retained; relocated DSP bodies byte-identical. |
| Asset Needs | Existing package/ROM inputs only. Scratch owner S23: build/t100-s23, 2 GiB, 2 hours, 15 minutes without log progress; owned background jobs write logs and exit files there and are joined before cleanup. Preserve all other build children. |
| Reporting Requirements | XP added/deleted/hunk counts before and after, source/test changed-path accounting, exact test coverage, EXE hashes/links, commit/push result and limitations. |
| Stop Conditions | Unexpected production caller, changed invariant, XP diff growth, regression, conflicting edits or publication lock; investigate within scope before delivery. |
| Exit Criteria | Every finite-ledger item implemented and reviewed, both full cached builds and unit/gate suites pass, EXEs published and verified, one complete implementation P pushed; leave S23 awaiting owner acceptance and T100 open. |
| Original Owner Request | 好，请你准入S23来撤回这些镜像diff。一起啊！只要是减少镜像diff点位和行数的，都一起做！ Invalid-vector test correction: 没错，去做！ |
| Similar-Issue Sweep | Enumerate do_intrupt and SAS restore callers, timer action returns, DSP scheduling callers and bounds; retain capture query guards and necessary runtime validations. No blanket rollback of all mirror changes. |

## Current Technical Baseline

S23 P1 withdraws the admitted four guard groups and restores two DSP definitions
to XP-relative order: 11 fewer added lines, 2 fewer deleted lines and one fewer
context-3 hunk. Both full cached builds, 182 unit tests and 15 gates per
architecture pass; dual EXEs are published with verified fresh timestamps and
hashes. [S23 evidence](../proposals/m9-xp-redundant-diff-reduction.md) records
accounting and coverage. S23 awaits owner acceptance; T100 remains open.

S22 P9 (4a187af0) preserves measured quick-event calibration in SCP8 snapshots
and uses existing recalibration. No fixed multiplier, second timer or old-format
compatibility. Both architectures passed all 212 registered tests/gates.
P10 (20571525) removes 42 XP-relative added guard lines without changing P9;
both full cached builds and all unit tests/gates passed and both EXEs were
published. P11 (55240886) migrated acceptance snapshots and verified actual loads.
The owner now accepts the delivery and supplies a new SCP8 package snapshot.
Exact asset hashes, delivery scope and limitations are in the
[S22 closure](../history/M9-T100-S22-threeway-mirror-audit.md).

The [retained audit](../etc/evidence/softpc/m9-t100-s22-remaining-audit.md)
separates necessary boundaries, shared repairs and unverified runtime paths.
NTVDM64 remains read-only; no downstream synchronization is claimed.
Product design and source ownership remain in design/, not historical packets.
User configuration and guest media are preserved. S22 scratch is retired;
S19/S21 and independent investigation inputs remain owned by those tasks.

## Recent M9 Closures

- [S22 three-way mirror audit and calibrated snapshots](../history/M9-T100-S22-threeway-mirror-audit.md).
- [S20 C-VID local storage](../history/M9-T100-S20-cvid-local-storage.md), including its completion supplement, is owner-closed.
- T100 S1-S18 are closed; their records remain in history/ and Queue.

| Task | Closure |
| --- | --- |
| T99 | [Completion audit](../history/M9-T99-completion-audit.md). |
| T98 | [Completion audit](../history/M9-T98-completion-audit.md). |

## Recent Governance

- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.
- [Td S23 timestamp governance](../history/M9-Td-S23-build-timestamp.md) is closed.
- Td S25 script migration is verified, awaiting owner acceptance; see Queue.
