# T105 S6 production mirror recount

## Reproduction

At 1fb51c6c run tools/Audit-MirrorDiff.mjs with
--selected-original-repository O:/repos.external/winxpscodes and
--work build/t105-s6. Compare all 442 XP blob IDs and 37 original
template digests to the [frozen universe](m9-t103-s3-files.tsv).
Hash current bytes independently and verify all 479 report identities.
Use the same six disconnected deletion matches as [S5](m9-t105-physical.md).
The selected report gives 628 U0 (+2416/-2452), 444 U3. Removing the
967 deleted lines yields 622 U0 (+2416/-1485), 3901 lines in 82 paths.

[Final inventory](m9-t105-final.tsv) lists the union of nonzero effective
intervals, locally changed files and changed peer references. All 392 omitted
paths have zero effective SoftPC sites and unchanged comparison inputs.
The peer column compares to T103, not to SoftPC. Eight physical paths
lack a peer. The T103 common-arm column is a projection onto the previous
joint configuration, not a new peer build. The only changed physical
files here use those same shared branches. Retain all nine nt_cga sites
and four at_dma sites in that column. The same nine unilateral points
and 37 points without a peer stay outside it. Thus 576 local sites fall
in the earlier common scope. All 622 count towards the SoftPC total.

| Step | Effective sites | Effective lines | Change in sites | Change in lines |
| --- | ---: | ---: | ---: | ---: |
| S1 | 818 | 4952 | 0 | 0 |
| S2 | 814 | 4932 | -4 | -20 |
| S3 | 628 | 3923 | -186 | -1009 |
| S4 | 630 | 3927 | +2 | +4 |
| S5 | 622 | 3901 | -8 | -26 |
| S6 | 622 | 3901 | 0 | 0 |

## Interval reconciliation

- The [admission table](m9-t105-cvid.tsv) has 262 XP coordinates.
  No final interval overlaps any of the 184 unused and two scalar
  exits restored in S3 (+192/-817 removed). Treat insertions as
  occupying their gap. Of 73 original live sites, six returns in
  2631, 2643, 2649, 2667, 2679 and 2685 disappear. Keep 67 live
  sites including the six revised marker calls and three separate
  frame sites. Two new bindings in 017 and 018 at XP 795 and 855
  bring the template total to 72 (+67/-220). See the [entry
  graph](m9-t105-cvid.md), [reentry controls](m9-t105-scalar.md)
  and [retired direct expectations](m9-t105-bulk.md).
- Ordinary 556 sites become 550 (+2349/-1265). The two new edge
  checks in nt_cga (XP 760859e57) replace off-by-one comparisons.
  In at_dma (XP 2216dff40) eight sites disappear and one narrows.
  All other ordinary identities are unchanged. The [batch review](m9-t105-physical.md)
  records build and product reasons and cases to repeat before
  expanding dispatch. No pending interval.

## Peer review

Compared NTVDM64 ef9a9bef65 working files. No change to the reference
trees since f031dc7d47. Of 471 pairs, 437 peer digests match T103
and 34 changed. Review the 27 ordinary deltas against 97da7e86e:

- reset and host_def pair the NT BOP adjustment. No live SoftPC use
  of that host constant. c_main uses NT interlocked delivery there.
  Keep the standalone executor. c_oprnd, c_tsksw, cpu4gen, fpu,
  mov, ntthread and keyba need no new local change. The peer SAS
  guest transfer and ev_glue host bindings do not replace the
  standalone physical memory API.
- gfi_mpty agrees on the empty-drive result. The peer at_dma retains
  word-sized steps. Do not reintroduce them for the byte-only caller.
- ega_prts already uses the XP write table. ega_vide, gfx_updt,
  vga_mode, vga_prts, vga_vide and video retain the appropriate DAC
  owner, text lanes, cursor and dot mapping. nt_cga adopts the same
  edge conditions. Keep runtime stride here. nt_graph has distinct
  console geometry and palette ownership. nt_vga already uses pitch.
- nt_sbdsp, nt_sbfm and nt_sbmxr use NT session and device services
  or existing equivalent mixer logic. No host import.
- Seven changed peer templates. Audit-MirrorDiff.mjs --peer-root
  verifies all original bytes and render.cmake. From local new to
  peer new, two U0 (+4/-2), both measured local exits L21_1if_d and
  L21_69if_d. The peer can benchmark them independently.

Git diff --shortstat 5482705d 1fb51c6c gives src +853/-228
(including restored XP bodies) and test plus tools +105/-413.
No non-mirror production delta. For the changed files the S2 lexical
decision metric gives physical 191 to 191, templates 2422 to 2509
and C tests 1266 to 1151. No production file moves or new dependency.
