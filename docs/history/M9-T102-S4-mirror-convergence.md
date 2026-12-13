# M9 T102 S4 mirror convergence

The owner accepted S4 through P155 and closed T102 on 2026-12-13.
The [archived proposal](M9-T102-S4-mirror-convergence-proposal.md)
retains the request, fixed XP reference, priorities and exit criteria.

## Review against the admitted work

The [round evidence](../etc/evidence/softpc/m9-t102-s4-rounds.md)
records comparisons, failed reversions and joint alternatives. The
[point ledger](../etc/evidence/softpc/m9-t102-s4-points.tsv) contains
894 frozen identities (781 necessary, 107 restored and six excluded)
and 35 later identities (34 necessary and one restored). The 815
necessary identities map to 818 live U0 sites after splits and merges.
There are no pending or temporary identities. The 14 separately
tracked guard changes retain only the required ios.h capability.

The owner also admitted elapsed heartbeat correction, 2 GiB BIOS
geometry, media change, timer and disk continuation and programmed
floppy I/O. See rounds 14, 138, 140, 142–145 and 151. In particular,
round 144 supersedes the earlier incomplete WinME change result.
Registered DMA and C-VID operations with reproducible failures remain
covered even where a current guest uses only the scalar operation.

[P154](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-154-final-convergence)
records two full no-reduction passes. The subsequent owner-approved
[P155](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-155-mode-13h-pitch)
resolved the S3 display TODO. It added five sites and 13 lines relative
to XP. Review of the final source confirms a single source pitch in the
packed painter and one horizontal unit conversion shared at four sites.
EGA keeps group addressing. The permanent test checks actual colours
at the second row and bank seam. Recomputed the full inventory after
P155 and matched all 824 raw sites against the final map.

From c360b92f to d4a32426, git diff --shortstat reports 87 src files
+1987/-2599 (net -612) and 27 test files +2715/-471 (net +2244).
These counts describe tracked code, separate from the XP metric.
The [task audit](M9-T102-completion-audit.md) records the final
full regression, publication and retained ownership.
