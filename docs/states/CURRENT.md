# Project Status

## Current Work

No implementation subtask is active. Open task awaiting owner: T101.
S1 through [S5](../history/M9-T101-S5-cvid-templates.md) are closed.
Td S25 awaits acceptance.

## Current Technical Baseline

[S5](../proposals/m9-x86-xp-reduction.md#s5-representation-and-census)
published x86 softpc32.exe and passed 213 cases. Keep the 442 ordinary
paths of the [S4 directory ledger](../etc/evidence/softpc/m9-t101-s4-dir.tsv)
and [roles](../etc/evidence/softpc/m9-t101-s4-sites.tsv), excluding the
34 expanded rule rows. Add the complete [template union](../etc/evidence/softpc/m9-t101-s5-templates.tsv)
once. Total 481 paths, 111 different, +3733/-3890 in 1070 U0 and 785 U3.
Only ordinary mirror paths exclude inactive bodies, #error and #line.
The [comparison rules](../../tools/mvdm-templates/README.md#comparison)
preserve all template bytes.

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
