# M9 T106 S8 P2 VGA source width

SoftPC bf6d33f8, NTVDM64 931ef186e (read-only reference) and Windows XP
SP1 a2f6d7c93aa4f11efc51147566d5961c59a8ef89. No peer inputs in the build
or tests. This supplements the historical P1 inventory with one changed
coordinate against the new peer.

## Receiver and correction

The standard colour table in nt_graph.c binds nt_vga_med_graph_std.
The existing verify_display_stride exercises CHAIN2 256-colour selection
through registers and update_alg.calc_update, with and without wrapping.
The failing rectangle below is an explicit request to that real painter,
not a claim of a particular guest program producing it.

The existing insertion after XP 438 rejected an out-of-range start but
accepted a second group past the last valid one. With pitch 1024,
(-1)/1024 truncates to zero. The later height bound therefore still
admits one source row. Clamp width in groups before bounding rows.
The same width test now handles an exhausted plane. Keep #line 439,
the existing destination clipping, four-byte group expansion, two output
rows and the single InvalidateConsoleDIBits owner. No new branch, state,
helper, coupling or alternate path. One fewer short-circuit term and
one min expression replace the previous offset condition. No speed claim.

## Focused evidence

The same vga_frame_smoke fixture was linked with the real SPC386 and
SPC486 machine archives. SOFTPC_DIB_TRACE recorded the following inclusive
rectangles on both CPUs. N is EGA_PLANE_SIZE (131072 groups).

| Request | bf6d33f8 | P2 |
| --- | --- | --- |
| N-1, 2 by 2 at 0,0, pitch 1024 | 0,0–15,1 assertion failed | 0,0–7,1 |
| N-1, 1 by 1, pitch 1024 | 0,0–7,1 | 0,0–7,1 |
| N-1025, 2 by 2 at 3,4, pitch 1024 | 24,8–39,9 | 24,8–39,9 |
| 100 by 300 groups, pitch 100 | 0,0–799,599 | 0,0–799,599 |

Both corrected fixtures exited zero. The test verifies all destination
bytes inside and outside the expected region, 16 sentinel bytes on each
side, damage or its absence, nonzero origins, the right and bottom edges,
odd display height, zero pitch, empty dimensions and offset N. The old
special case reducing a two-group request to one in the test is gone.

An isolated copy of that fixture also filled the first 120000 source
bytes with (17*i+3) modulo 256. An independent calculation repeated
each byte twice horizontally and each row twice vertically. All four
old/new CPU runs matched all 480000 pixels and 32 guard bytes.
Pixel SHA-256 ca43aed17d5a49ac73f179b834a852f4d767b1302e491a4863a5b229ae62dc24.

## Sweep and accounting

Searching host/src with rg for "EGA_PLANE_SIZE - offset - width" found
three pitch divisions in nt_vga.c. Standard medium now clamps to remaining
groups like standard high. Video Seven packed high already clamps to
remaining bytes. No changes to other modes. The runtime test checks the
actual damaged region rather than prescribing a source spelling.

Git numstat against bf6d33f8 gives production nt_vga.c +2/-2 and test
vga_frame_smoke.c +22/-4. Audit-MirrorDiff at the fixed XP revision
preserves file site 3 (physical XP 438, projected 425, local 443, +4/-0).
File totals stay 9 U0, 6 U3, +21/-5. Over 479 paths, 82 changed, both
runs give 637 U0, 450 U3, +2481/-2482. Excluding the same six disconnected
deletions as P1 leaves 631 effective sites, +2481/-1515 or 3996 lines.

The five Git lines from width through #line 439 match the peer byte for
byte (197 bytes, SHA-256
4a109d92261e5dbb4c830fad38d1b63f1c5aed3a32a90e123ad2df495448e96e).
SoftPC checks out the mirror as CRLF and the peer uses LF. Raw Git U0
against the peer falls from 6 +4/-4 to 4 +2/-2. Only diagnostic directives
remain. selectedBodies now yields identical full current bodies.

## Delivery

Two full cached x86 builds passed and the stale executable failed the
timestamp check as expected. All 217 passing test names matched the
CTest inventory (185 unit, 17 checks, 15 integration). The package
and both published softpc32.exe copies matched the new build stamp
and SHA-256
159e516e1216d05fecdc05964723a21a2884ad61d137e31fe5de5a213c20ed2e.
