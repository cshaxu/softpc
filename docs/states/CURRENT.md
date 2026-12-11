# Project Status

## Current Work

No implementation subtask is active.
Open task awaiting owner: T100.

Owner accepted and closed [S22](../history/M9-T100-S22-threeway-mirror-audit.md)
on 2026-12-11, confirming that restoring the MIDI-playing snapshot no longer
restarts the machine. Commit the new owner snapshot unchanged with the closure.
T100 remains open for future admission.

[S19](../history/M9-T100-S19-desktop-startup-investigation.md) remains unclosed;
[S21](../history/M9-T100-S21-xp-calibration.md) remains delivered and awaiting
acceptance. The old S22-labelled C-VID change is an accepted S20 supplement,
not a separate S22. Td S25 script migration still awaits owner acceptance.
See [Queue](QUEUE.md) and [TODO](TODO.md) for remaining work.

## Current Technical Baseline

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
