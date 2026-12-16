# M9 T106 S6 P1 shared mirror alignment

SoftPC 3402fa57 and NTVDM64 56c9e1b16 were compared against XP SP1
a2f6d7c93aa4f11efc51147566d5961c59a8ef89. Only SoftPC changed.
The peer serves as a read-only comparison. No build or test consumes it.

## XP accounting

Each cell gives effective U0 and +added/-deleted lines for the affected
blocks in Audit-MirrorDiff. The first DAC route includes the shared scale
declaration. The UART row includes the existing restore block.

| Site | Before | After | Decision |
| --- | --- | --- | --- |
| c_main calibration | 1 +1/-0 | 1 +1/-0 | Unused increment result on a scalar counter. |
| c_main conditional jump | 1 +8/-0 | 1 +7/-0 | Preserve 16-bit wrap and map the next comment to XP 585. |
| c_oprnd x87 | 1 +7/-0 | 1 +6/-0 | Keep cross-page access check and XP 202. |
| nt_graph first RGB path and scale | 2 +4/-3 | 1 +3/-3 | Drop scale and keep eight-bit values. |
| nt_graph second RGB path | 1 +3/-3 | 1 +3/-3 | Same six-bit expansion and eight-bit identity. |
| nt_sbdsp parser and restore | 2 +47/-7 | 2 +48/-7 | Use the existing UART switch case and translate old state 13 once. |
| nt_sbmxr shared gain | 1 +7/-0 | 1 +7/-0 | Explicit silence when either control is zero. |

The five complete files move from 135 +471/-436 to 134 +469/-436.
Physical source edits total +13/-14 including diagnostic mapping.
Across 479 paths and 82 changed files, raw U0 moves from 634 +2479/-2478
to 633 +2477/-2478 and U3 from 448 to 447. The [six inactive
deletions](m9-t105-final.md) still exclude 967 lines. Effective U0 moves
from 628 +2479/-1511 to 627 +2477/-1511, or 3990 to 3988 lines.

## Peer comparison

Text comparison uses LF-normalized git diff --no-index -U0 with the peer
on the left. Counts include inactive branches, comments and line markers.
These are full files, not a claim that every remaining line is necessary.

| File | Before | After | Remaining scope |
| --- | --- | --- | --- |
| c_main.c | 119 +114/-147 | 117 +112/-145 | CPU lifecycle, callbacks, conditional branches and diagnostics |
| c_oprnd.h | 1 +1/-0 | 0 +0/-0 | None |
| nt_graph.c | 52 +40/-171 | 49 +33/-165 | Console graphics, text synchronization and presentation |
| nt_sbdsp.c | 75 +286/-823 | 75 +286/-822 | Device archive, DMA and playback ownership, DspProcessBlock layout |
| nt_sbmxr.c | 10 +33/-9 | 10 +33/-9 | Snapshot and mixer application, shared PCM and MIDI gain vs peer voice only |

No changes to nt_cga.c or nt_vga.c. The UART constant matches.
Only the peer follows it with a #line 171 marker.
The common gain formula uses channel for both callers where the peer uses
voice. Keeping both consumers avoids duplicating the expression.

## Verification

GCC preprocessing from both CPU compile commands places CANCEL_HOST_IP
at 586 and D_E08 at 202. The palette stores begin at 2096 and 2156.
The VGA test writes the real DAC ports with 64 and 256 distinct values
per component, checks each palette route and reads back each component.
The mixer fixture traverses all byte pairs for the 32 voice and 64 MIDI
level combinations. UART 34h through 37h remains in data mode until reset.
Polling command 38h consumes one byte. The fixture checks all 256 data
bytes, reset, invalid encodings and migration. Archive replay covers
both parser states. The state byte retains its layout. Existing files
need no rewrite.

Both cached x86 builds passed. The old binary failed the timestamp check
as expected. All 217 names matched the CTest inventory and passed across
185 unit tests, 17 checks and 15 integration tests. Both publications
in assets/binary and O:/assets/softpc-win95 passed timestamp verification
with SHA-256
56937867ad5bbd817ff528282830aad7c48a1d03914ded203a3d1779969e6fed.
