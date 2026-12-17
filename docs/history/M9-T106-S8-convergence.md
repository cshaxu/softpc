# M9 T106 S8 three-way mirror convergence

The owner accepted and closed S8 through 887c4518. T106 remains open.
The starting product baseline was [S7](M9-T106-S7-interrupts.md) at 21e2c775.

| Commit | Accepted result |
| --- | --- |
| bf6d33f8 | [P1](../etc/evidence/softpc/m9-t106-s8-convergence.md) aligned speaker state, isolated PCM and MIDI gain changes and consolidated declarations. |
| 18306b5d | [P2](../etc/evidence/softpc/m9-t106-s8-p2-vga.md) bounded the last VGA source group at XP 438. |
| 887c4518 | [P3](../etc/evidence/softpc/m9-t106-s8-p3-restoration.md) restored XP 444 after checking coordinate producers and retained P2 clipping. |

Each delivery passed 217 tests. At closure both published files matched
the P3 hash. Git numstat from 21e2c775 to 887c4518 shows four production
files +20/-19 (net +1) and three tests +62/-7 (net +55). The effective
XP inventory went from 631 sites to 630, with 3994 lines at both ends.
P3 records the limits of the review. The 281 remaining unilateral groups
did not each receive an independent runtime experiment.
