# M9 T106 S8 P3 unilateral XP review

SoftPC 18306b5d, NTVDM64 9f7bccbfa and XP SP1
a2f6d7c93aa4f11efc51147566d5961c59a8ef89. The peer advanced from
9a4d4f8e1 by deleting an extra copy of DspVirtualIncx. SoftPC has
the original XP assignment in DspProcessBlock. Do not delete it.

## Acceptance method

Review each candidate against the producer range, consumer units and
observable output. Check whether an upstream or downstream correction
can replace the edit. Separate failed fixture assumptions from behavior
and measured work. A failed isolated restore only identifies a dependency.

Use the [P1 coordinate method](m9-t106-s8-convergence.md) and fixed XP
blobs. The starting 282 unilateral groups cover 44 files, +1685/-698.
Display, CPU/SAS and audio were reviewed independently. The coordinator
checked test controls, production consumers and the final diff. Cases
below are the new experiments. Other groups received source and prior
evidence review, not 282 independent rebuilt variants.

## Accepted change

Restore the exact XP 444 condition in nt_vga_med_graph_std. Normal
graphics width comes from the character count and eight-pixel width,
or the CGA default. The packed Video Seven override has a different
painter. gfx_updt supplies bounded group indices from dirty spans,
split runs and plane remainders. In 256-colour mode paint_x returns
groups. For that range comparing eight times X against the width
equals comparing X against width divided by eight. The earlier
height cap already rejects the first incomplete doubled row.
This argument excludes arbitrary integer coordinates outside the
producer contract. The existing extreme X/Y pair exits on height.

Add a right-edge test with valid Y to exercise horizontal rejection.
The extended VGA fixture on both machine archives passed before and
after. It checks pixels, damage and guards. The five-line source limit
and diagnostic anchor from [P2](m9-t106-s8-p2-vga.md) retain SHA-256
4a109d92261e5dbb4c830fad38d1b63f1c5aed3a32a90e123ad2df495448e96e.
The file now matches the peer apart from diagnostic directives.
Only the medium standard painter had this unilateral X rewrite.
No new helper, state or fallback. Restoring XP adds one short-circuit
term in source. No runtime speed claim.

## Display controls retained

Four additional single-site XP variants failed on both CPU archives.
Check the following mechanisms independently of the assertion results.

- gfx_updt.c XP 1931. CR09 double scanning produces two scanlines per
  logical row. The full update divides height and split by pixel height.
  The incremental search consumes logical row indices and feeds
  paint_records, which clears marks after painting. Changing its unit
  globally would break other callers already supplying rows. Clipping
  at DIB height alone cannot repair the search range. In an isolated
  SPC486 BIOS mode 12h run, CRTC origin FFF0h, pitch 80, double scan
  and line compare 1 selected ega_wrap_split_graph_update without a
  forced painter. The 640x480 DIB had 240 logical rows and split at
  logical row 1. SAS writes at A0000h plus 238 and 239 strides both
  marked memory. Both builds published row 239 for the former. Only
  XP published an extra rectangle (0,240)–(31,240) for the latter.
- vga_prts.c XP 2835 and 2801. A separate SPC486 mode 12h run set line
  compare 1 and stored 80h at A0000h. After the timer drained dirty
  state, write AC13=1 and then AC10=21h from 01h. Sample pixel zero of
  rows 0 and 2 after four timer events per step. No direct paint,
  manual dirty flag or extra VRAM write between steps. Register storage
  alone cannot reach ega_get_pel_panning because a clean update returns
  before painting. The paired restore also fails, as shown below.
- vga_prts.c XP 1673. A CR14 port write changes the underline without
  changing character bytes. With no new dirty frame, driver copy_frame
  cannot publish compat/video.c's underline_row. Moving the correction
  to the consumer would require polling or a second state comparison.

| AC refresh removed | Initial | After AC13 | After AC10 |
| --- | --- | --- | --- |
| None | 15,15 | 0,0 | 0,15 |
| AC13 | 15,15 | 15,15 | 0,15 |
| AC10 | 15,15 | 0,0 | 0,0 |
| Both | 15,15 | 15,15 | 15,15 |

## Other controls retained

- ccpusas4.c XP 939, 1598, 1791. Restore the original byte function
  layouts and call them on translation failure, removing two declarations.
  This would save two sites and twelve lines. sas_transfer has already
  called xtrn2phy. Both byte functions repeat it. The paired variant
  failed 10 of 160 cases per CPU but passed all six ROM cases. Changing
  only the temporary expected translation count from three to six for
  denied three-byte requests made every case pass. This is duplicate
  work, not a demonstrated functional failure or a measured Windows Me
  slowdown. Keep the single translation and [S3 batch path](m9-t106-s3-sas.md).
- nt_sbdsp.c XP 689. VsbByteOut feeds MPU-401 bytes to BufferMidi.
  Routing DSP 38h data into that same parser can complete a pending
  MPU note with an unrelated byte. This conflicts with the supported
  route in the architecture. Both CPU controls passed sb-commands,
  both restored variants issued a MIDI write. An independent parser
  would introduce another device path.
- nt_sbdsp.c XP 1056. The normal reset pulse clears its state, but
  CleanUpWave and SbInitialize through ResetAll also invoke ResetDSP.
  An incomplete pulse survives device replacement without the shared
  reset. Writing zero to 226h after reattach gave an unexpected response
  at 22Eh on both CPUs. Updating the callers would duplicate that reset.
- Disk and PIC ownership checks retain the phase before fdisk_pause,
  the paired FDC sector table limits before the raw backend checks N,
  and standalone cascade lock markers. NT uses its own critical section.
  Existing build-sensitive header differences retain their declarations
  and GCC macro arity. No host architecture was imported.

## Accounting

Git numstat against 18306b5d gives nt_vga.c +1/-1 and the existing
vga_frame_smoke.c +1/-0. No Compat changes. Audit-MirrorDiff at fixed
XP over 479 paths gives 82 changed, 636 U0, 450 U3, +2480/-2481.
Excluding the six disconnected whole deletions leaves 630 effective
sites, +2480/-1514 or 3994 lines, down one site and two lines.
nt_vga.c moves from 9 +21/-5 to 8 +20/-4. Shared counts are 281
identical including 70 template edits, 23 overlapping but different,
85 peer only and 281 SoftPC only (43 files, +1684/-697).
Both sets of 37 templates and the renderer match byte for byte.

## Verification

Two cached x86 builds passed, including stale timestamp rejection.
All 217 passing names matched the CTest inventory (185 unit, 17 checks
and 15 integration). The package and both published softpc32.exe files
matched the new timestamp and SHA-256
00cb7a0c72b748eea03e4efdd6cda243ccde2dc7f976a9e87907a872105ce839.
