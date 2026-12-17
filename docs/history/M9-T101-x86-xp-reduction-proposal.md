# Reduce differences against XP SP1 on x86

Measure each batch against XP SP1 a2f6d7c93aa4f11efc51147566d5961c59a8ef89
under Source/XPSP1/NT/base/mvdm/softpc.new. The
[ordered ledger](../etc/evidence/softpc/m9-t100-s23-dir.tsv) and
[prior audit](../history/M9-T100-S23-reduction-proposal.md) provide the
starting inventory. Use LF-normalized Git counts on enabled branch bodies
only. Report logical sites separately from context hunks and verify the
full manifest each round.

## First step

The sole SoftPC target is i386 Windows. Remove the x64 package and
its preset family. Refuse non-x86 configuration and deploy only the
x86 candidate with recovery, timestamp and digest checks. Preserve
both guest CPU test profiles. Keep the standalone test supervisor and
shared projects independent of the product target.

## Review leads at admission

S2 covers native-width GDP and pointer adaptations in directory order.
Recheck generated tail calls against surviving same-file parent reads.
Other leads include SAS page counts, quick-event linkage, PIT wire IDs,
VGA dirty spans, the empty-drive diagnostic mapping, mouse and sound
snapshot state, and MIDI prefix ownership. The former dual-host probes
are historical evidence. Re-establish the production caller and XP
metric before touching each site. No further source batch is admitted
with S1.

## S2 coverage

Freeze all 476 paths of the ordered ledger at f94d0bbc. Compare each
XP change with the selected x86 implementation. Classify identical
paths, restored x64-only sites and remaining x86, subset or product
differences. Record mixed files separately. Check generated rule
accesses, pointer carriers, layouts, casts, macros, function contracts
and conditional paths including consumers outside the mirror.
Completion requires a disposition for every path, no remaining
x64-only local change, verified XP hashes and passing x86 gates.

## S2 P2 enabled-branch metric

Owner clarification on 2026-12-12 applies to both sides of S2 P1.
The [ledger](../etc/evidence/softpc/m9-t101-s2-dir.tsv) compares
f94d0bbc and 21ce93d7 separately against pinned XP. The earlier
whole-file figures at 21ce93d7 are superseded for reporting.

| Enabled source | XP before | XP after | U0 before / after | U3 before / after |
| --- | --- | --- | --- | --- |
| All paths | +23761/-24450 | +5156/-5886 | 16205 / 3036 | 5989 / 2715 |
| 34 generated units | +20106/-21731 | +1514/-3173 | 15540 / 2379 | 5582 / 2314 |

The combined difference fell from 48,211 to 11,042 lines, down 37,169
(77.1%). Files with active differences fell from 112 to 110. All 37
changed mirror files contribute. ev_glue.c and insignia.h now match XP
in enabled bodies. The 21,955 removed adaptation sites count expressions
and structural edits separately from line and hunk totals. The 59
low-lane corrections remain in the result.

### Measurement and verification

1. Use the x86 Release compile commands for App, including tests and
   both CPU profiles. In disposable copies instrument file entry and
   each conditional arm with unique pragma markers. Run GCC -E only.
   Union the hits per physical file across translation units. The old
   configuration restores the former include paths, width define and
   GDP targets. Two initial GDP probes used core flags and lacked the
   Lib include directory. Replaying the original machine-compat and GDP
   test flags succeeded. Their 14 markers were already in the union.
2. The 604 prior and 601 current C preprocessing cases reached 470
   paths each, observing 2,277 and 2,275 conditional arms respectively.
   The four ROM/data paths, c-files and the unused sibling evid_c.h
   do not contribute. The selected evid_c.h switched from ccpu386 to
   cvidc. Both copies match XP at their own paths.
3. Pair corresponding XP and SoftPC conditional arms recursively by
   directive and expression in source order. For changed conditions use
   the corresponding XP body selected by the SoftPC arm. Align the
   additional CPU_40_STYLE guard in ica.h to its wrapped XP body.
   Keep new enabled code, common unconditional text and active macros.
   Skip inactive subtrees on both sides, conditional scaffolding,
   #error and #line. There were no unmatched XP arms in selected parents
   and no unmapped observed markers. The raw 2,272 #error and 1,462
   #line directives per version do not enter the metric.
4. Diff the resulting LF-normalized source text with git diff --no-index
   --no-renames at -U0 and -U3. Count each source line once across
   profiles. This measures source inside enabled branches, including
   comments and whitespace, without macro expansion or runtime coverage.
   Check every ledger total and verify no conditional, error or line
   directive in the signed diff. No production, test or package edits.

## S2 P1 x86 mirror review

- In 31 sevid and three sinit units, remove 34 helper includes and
  21,913 slot calls on 18,694 lines. An independent comparison against
  the previous expressions matched all 16,174 fixed offsets and 5,739
  register offsets after stripping whitespace and substituting the XP
  address expression with the same type and register. Outside those
  lines only the 59 low-lane constants changed. Preserve XP whitespace
  including trailing tabs. Keep the T100 S20 invocation frames and zeroing,
  38 continuation transfers, 28 dirty callbacks, odd/even addressing,
  plane masks and shifts. These serve x86 execution.
- In ev_glue.c restore the local Evid_c.h, remove the slot overlay,
  and restore XP host_malloc. The x86 rule word, integer pointer carrier
  and pointers are four bytes. Machine reset zeroes the original 64 KiB
  block before setup_vga_globals. Machine teardown releases it once.
  The old sparse allocation API, macro overlay and width switches have
  no surviving owner. The local headers retain the original ring at
  8/12/16 and VGA settings at 1280. Remaining C-VID changes retain the
  selected !PROD, BIGEND and non-CCPU exclusions or GCC declaration repair.
- The old slot resolver also mapped low-order accesses to the beginning
  of three VGA fields. Direct x86 loads must use 1376 for 1378/1379,
  1380 for 1382/1383 and 1404 for 1407. The layout test checks field
  locations and little-endian values. The real CHAIN4 read vector uses
  unequal bytes in compare and care masks. The generated-source gate
  rejects high-lane constants and retired indirection.
- In host/inc/insignia.h restore IHPE and the sole IUH typedef. In
  base/comms/com.c restore three long conversions for serial ioctl
  pointers. The 95 header paths retain typed VGA interfaces, PHY_ADDR
  matching unsigned long SAS signatures and selected configurations.
  The 299 BIOS, CPU, comms, disk, input, support and system paths retain
  signed register results, timer arithmetic, FPU representation,
  device repairs and snapshots. The 30 video and host source paths
  retain glue signatures, display, input, audio and snapshot behavior.
  Four firmware/data paths match XP. The 48 C-VID paths complete the
  inventory. Inspect both additions and removals and search pointer
  carriers, x64 conditionals, native width, GDP helpers and their users.
  No remaining local mirror edit was identified as x64-only.

Against f94d0bbc, git diff --numstat gives 37 mirror paths +18759/-18803,
five other production paths +4/-1564, five test paths +50/-76 and four
build/check paths +14/-26. Documentation and the EXE are separate.
The [manifest](../etc/evidence/softpc/xp-sp1-current-manifest.tsv)
updates only the 37 reviewed local hashes.

## S2 P1 delivery

The initial run detected a direct stddef include in the new GDP layout
test. Use lib_offsetof from Lib Types. The final run passed all ten
focused checks followed by 204 background cases (182 units, 15 gates,
seven integrations) and eight native integrations (five desktop, three
audio). No skips. Both full cached builds refreshed the timestamp at
23:52:41 and 23:52:45 on 2026-12-11. The previous EXE failed the new
stamp check. Build.cmd published PE32 i386 at 23:52:52, matching the
candidate SHA-256
`295bcd51e1a7f832dd02f60dc576cdab2f91030fc6bc2e545ba0ebac3072c3f4`.
All 476 manifest entries passed. The non-mirror whitespace check passed.
Of the mirror trailing whitespace diagnostics, 18,076 lines occur
verbatim in the corresponding XP files and 22 preserve the original
tabs on low-lane edits. No user media or INI changes.

[S3 delivery and closure](../history/M9-T101-S3-reduction.md) records the neutral restorations.

## S4 parallel review

Freeze all 476 [S3 paths](../etc/evidence/softpc/m9-t101-s3-dir.tsv)
in ledger order. Independently project selected x86 bodies using S2
measurement and match each path before implementation. Assign each U0
block a purpose and concrete reason. Record unchanged, unreached,
retained, simplified or restored results. Reconcile both file and line
counts after each repair, preserving guest behavior and performance.
The coordinator owns all edits and review after delivery.

### S4 P1 audit

The [directory table](../etc/evidence/softpc/m9-t101-s4-dir.tsv) follows
the pinned manifest. Both traces used the S2 projection with 601 successful
preprocessing jobs, 470 reached files and 2275 observed arms. Every pre-edit
file matched S3 P4. Six paths were unreached, 361 matched XP in the
projection, 97 differing files were retained and 12 were simplified.

The [purpose table](../etc/evidence/softpc/m9-t101-s4-sites.tsv) numbers
post-edit Git -U0 blocks from one within each projected file. Commas and
inclusive ranges group blocks with one reason. A mixed block takes its
primary role. Three reviewers covered 213 CPU and device, 229 graphics
and 211 host and sound blocks before edits. The coordinator checked the
2379 generated blocks. These include 34 activation buffers, 1062 bindings,
1062 releases, 38 continuation lifetimes, 58 lane corrections, 33 read,
12 scalar copy and 80 odd/even write blocks. Keep both the performance
work and the corrected guest semantics.

| Selected XP delta | Before | After | Reduction |
| --- | ---: | ---: | ---: |
| Added | 4797 | 4731 | 66 |
| Deleted | 5881 | 5805 | 76 |
| Total lines | 10678 | 10536 | 142 |
| U0 | 3032 | 3011 | 21 |
| U3 | 2712 | 2712 | 0 |

- Remove eight redundant blank lines in com.c, dma.h, quick_ev.c,
  nt_sb.h, nt_sb.c (two), nt_sbfm.c and nt_sbmxr.c. Move three notes
  about DR6, odd/even lanes and PIT IDs to their entries. Keep required
  I/O carrier and endian ABI markers in egacpu.h and cfpu_def.h.
- Restore XP return spelling in calc_q_time_for_inst. The IU32 return
  performs the same conversion after saturation. Keep nonzero rounding.
- Restore DmaDataToDsp declaration layout, parameter spelling and routine
  documentation. Keep static IBOOL and describe the actual result. One
  function realigns surrounding code, accounting for 18 fewer U0 blocks
  and 125 fewer XP lines. No change to DMA access or playback.
- Restore the original coordinate checks in nt_vga_graph_std and
  nt_vga_hi_graph_std. Test sizes, capacity and stride before subtraction
  and division. All predicates use plain values, traces compile out in
  PROD and the same union of rejected inputs returns. Keep all other
  early guards because clipping first could subtract INT_MIN before
  rejecting an empty rectangle. Two fewer blocks and four fewer lines.

These 15 logical edits give a repository source diff of +31/-21.
The optimized assembly matched byte for byte for quick_ev, timer, com,
nt_sb, nt_sbdsp, nt_sbfm and nt_sbmxr. VGA assembly changed. The existing
verify_painter_bounds cases exercise all seven painters with empty and
negative extents, INT_MAX, the last group, capacity and destination edges.
The 363 purpose rows cover all 3011 remaining blocks exactly once and
their added and deleted totals agree with every directory entry.

Two cached x86 test builds stamped 07:53:58 and 07:54:35 on 2026-12-12.
The previous executable failed the new timestamp check as expected.
Build.cmd published at 07:54:44. The package and published binary matched
SHA-256 `093108d13e510fc9f1f706db26f7d1715fcd433417ff2602765e65edf869ec62`.
All 182 units, 15 checks and seven background integrations passed, followed
by five desktop and three native audio integrations. No skips.

### S4 P2 third cleanup round

Freeze the 288b39d3 P1 tables. Verify the nine zero-offset replacements,
34 partial simplifications and two linked sound header blocks. Keep the
2158 frame blocks, 747 other retained blocks, 60 registered callback
blocks without direct CPU use and the mixed text preparation guard.
Retain all algorithms, supported callbacks and tests. Compare generated
mark code, reconcile all paths and deliver the complete x86 suite.

The P1 necessity audit verified all 476 upstream and local hashes. Its
three review groups covered 211 CPU and device, 227 video and 193 host
blocks. The coordinator checked the 2379 generated blocks and the
remaining vglfunc.c prototype block. The callbacks outside the direct
CPU read path occupy 31 blocks in sevid000 and 29 in sevid001. Keep
their 162 lines because the direct VGA and CHAIN2 tests exercise them.
The text guard in nt_cga.c remains with buffer preparation. No negative
coordinate proof justified shortening that mixed block.

| Path | P1 U0 IDs or scope | U0 removed | XP lines removed |
| --- | --- | ---: | ---: |
| gfx_updt.c | 27,31,34,35,37,40,43,47,54 | 9 | 18 |
| c_main.c | 6 | 0 | 8 |
| quick_ev.c | 4 | 0 | 12 |
| vga_prts.c | 12 | 0 | 8 |
| nt_sbmid.c | 6-8 | 0 | 8 |
| sevid016 through sevid020 | 2,5,5,14,2 mark calls respectively | 0 | 28 |
| nt_sb.h | 1 and 4 | 1 | 19 |

The nine literal zero inputs reduce to the XP address. Keep every
dynamic odd/even conversion. The generated calls still assign r21 and
pass four unsigned zeroes. IUH and IHPE are unsigned int on this target.
The discarded inner returnValue shadowed the outer variable. Counts at
GDP 1356, 1360 and 1364 are 5, 1 and 22. Release GCC assembly matched
P1 byte for byte for all five generated units and gfx_updt.c. The sweep
with rg across the mirror found no remaining get_chain2_screen_ptr(0),
local four-zero mark temporaries of this form, snapshot_v7_value,
new_quick_free or new_tick_free.

Both DR/TR arrays and archive fields contain eight 32-bit elements
each. Queue restore builds both lists before switching, then copies
the two hash tables. Its helper never populated a free chain and
q_event_init_structs already clears it. Retain failure disposal for both
lists. V7 capture restores the saved selector once after all 28 reads.
A5, F3, F9 and FE still use raw fields. MIDI copies preserve all three
note bytes and check size and offsets at compile time. No wire change.
All 16 standalone service prototypes moved unchanged to the private
sb_device.h. This adds 26 Compat lines. The final two blank lines in
nt_sb.h exactly match XP and account for the Git blank-at-EOF warning.

The P1 projection is available at 288b39d3. The S4 tables at 6486ed36 keep
the S3 starting columns and report P2 in the result columns. Replaying
601 contexts reached the same 470 files and 2275 arms. The 362 groups
cover 3001 blocks exactly once. P1 +4731/-5805 became +4639/-5796.
That removes 101 lines and ten U0 blocks with U3 unchanged at 2712.
Eleven mirror files changed +73/-156 in Git. No shared or test changes.

Cached x86 builds stamped 08:25:00 and 08:25:24 on 2026-12-12. The
previous image failed the fresh stamp check. Build.cmd published at
08:25:33 with package and published SHA-256
`b736c11b9f9995d6a59384d8170ba883f9c62dfc437941b32164baab8e51fa06`.
The first background run passed 203 of 204. The CHAIN2 source gate
still required four local variable names. Match the new exact direct
call after the selected GDP slot while retaining the 28-call count,
retired-label checks, inline-accounting ban and continuation checks.
A negative control changing the final zero to one in the in-memory
sevid016 input failed the marker count as intended. No product change
followed publication. The complete rerun passed all 182 units, 15
checks, seven background integrations, five desktop integrations and
three native audio integrations. No skips.

### S4 P3 scroll and device snapshots

Freeze the P2 tables at 6486ed36. Restore only gfx_updt.c blocks 109
through 118 after the two unsuccessful host calls. Preserve the live
address checks and BIOS fallback. Simplify the HDD, FDC, CMOS and PIT
archive paths without changing validation or wire formats. Verify all
five enabled projections, reconcile other paths by hash and run the
full x86 delivery before review.

Both bound host scroll callbacks return FALSE. Recheck CHAIN2 addressing
before enabling a successful host scroll. Restoring the unused XP code
removed 10 U0 blocks and 32 lines. The HDD, FDC, CMOS and PIT reductions
removed 15, 6, 16 and 15 lines respectively. Compile-time probes in both
x86 contexts verified all six array sizes and the dense HDD and PIT
table lengths. HDD accepts 0 through 9. PIT requires 1 through 8 for
the current state and also accepts zero for both optional states.

Reconciled all 476 path identities and reprojected both revisions of
the five changed files in ten contexts each. The 109 different paths
now total +4571/-5780, down 84 lines from +4639/-5796. U0 fell from
3001 to 2991 and U3 from 2712 to 2706. Each U0 has one role. The Git
source change against P2 is +44/-96.

Full cached x86 builds stamped 08:58:10 and 08:58:22. The previous
publication failed the fresh timestamp check as expected. The package
and 08:58:29 publication share SHA-256
`02a4261a4eb2a1c6046d7557f55d45c9465fa821382c10216066b605e0e36081`.
All 182 units, 15 checks, seven background integrations, five desktop
integrations and three native audio integrations passed without skips.

Owner accepted S4 through 96dbf7f5. Its ledgers freeze the expanded measure.

## S5 C-VID templates

The owner authorized importing NTVDM64 ee92789c2b7de64cb35b62c12026bda18799cf43
src/mvdm-templates/original and tools/mvdm-templates at identical paths.
Preserve the existing XP source notices and the shared project tooling.
No separate license notice accompanies these two trees. No redistribution
grant is inferred. Only documentation may differ in the tooling directory.

Freeze the 31 sevid and three sinit units at 96dbf7f5. Match each XP
blob and both Git and checkout SHA-256 values before removing old sources.
Derive new templates locally. Require identical original bytes and renderer
before any peer comparison. Replace those 34 rows once by the complete
template union, retaining the other 442 positions. Require no stale reads,
build recovery, controls, publication and full tests before closure.

### S5 representation and census

The [34 unit identities](../etc/evidence/softpc/m9-t101-s5-units.tsv)
precede source removal. Each original expansion matched its fixed XP Git
blob. Each new expansion matched its 96dbf7f5 Git SHA-256. Each compiler
input separately matched the recorded working copy SHA-256. The initial
Windows staging attempt doubled CR on 22 files. Explicit CRLF checkout
fixed that before deletion. The list of 22 names counts as an addition.
The other 12 files retain LF. No token, directive, comment or algorithm
changed. Comparing the mixed checkout directly to LF XP blobs outside
Git attributes yields 802 U0 and +85440/-87127. This diagnostic mixes
checkout policy and source edits. The historical S4 series uses Git bodies.

| Scope | Paths | Different | U0 | U3 | Added | Deleted |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| S4 enabled total | 476 | 109 | 2991 | 2706 | 4571 | 5780 |
| Expanded Git bodies removed | 34 | 34 | 2379 | 2314 | 1486 | 3173 |
| Unchanged scope | 442 | 75 | 612 | 392 | 3085 | 2607 |
| Template union added | 39 | 36 | 458 | 393 | 648 | 1283 |
| S5 total | 481 | 111 | 1070 | 785 | 3733 | 3890 |
| NTVDM64 new to SoftPC new only | 39 | 33 | 449 | 387 | 633 | 1270 |

The [template ledger](../etc/evidence/softpc/m9-t101-s5-templates.tsv)
replaces exactly the 34 sevid and sinit rows in the S4 directory and
purpose ledgers. Other activated branches retain their S4 counts.
The tool and independent Git U0 comparisons agree. This saves 1921
points and 2728 lines by representation only. Both original trees match
on 37 files. The renderers match with SHA-256
`76e484679f94a9ee2d644d0570ac06510bcfe9a7f6ffa6a8a22d420b6e9e4b6c`.
Deliberately mismatching each prerequisite stopped the peer comparison.

Local extraction covered 34 frames, 830 ordinary entries, 232 explicit
clears and 1062 leaves. Slot counts, SAVED and CopyLocalIUH ownership,
GDP addresses, lane selection, WORD/DWORD, fill and dirty paths remain
in the rule bodies or explicit fragments. The peer has seven clears.
The five sevid016 through sevid020 CHAIN2 units alone account for
149 peer points and +278/-931, including selected GDP marker calls,
odd/even addressing and jumps preserving parent activations. Three
fragments are identical. The frame differs by its source comment.
Future joint work can align comments, then qualify partial reads and
CHAIN2 state with common vectors before changing either implementation.

The source sweep covered CMakeLists, tools, src and test for cvidc,
sevid and sinit. CPU targets and storage and continuation checks use the
same build output. No separate sinit metadata extractor exists here.
Five handwritten C files and sibling headers remain tracked. All 34
ignore checks and 17 negative controls passed. The full mirror audit
checked 442 ordinary paths and the complete template union.

Against 96dbf7f5, git diff --no-renames --numstat gives 43 production
paths (new templates and build wiring) +126950/-6, three checks +110/-7
and the audit tool +58/-25. The original witness contributes 127490
lines. Retired generated files account for 130044 deleted lines. These
repository counts are separate from XP reduction and exclude package,
documentation and Git policy.

### S5 large delivery

Ninja compiled all 68 rule objects for SPC486 and SPC386 with and
without ccache. A clean MinGW Makefiles build and six selected cases
passed. Cached full builds succeeded from absent C units, after deleting
sevid016.c alone (33 other timestamps unchanged) and with no input
changes (34 unchanged). Eight focused checks passed. Isolated fixtures
tested input edits, missing units and fragments, invalid placeholders
and forced renderer failure. No other generator or sinit path exists.

Final full cached builds stamped 09:30:41 and 09:30:53. The previous
image failed the new timestamp check as intended. Publication stamped
09:31:04 with package and published SHA-256
`81ae076bae97bae3cccc359858807d7d38f8566b8da1439a10164a2fa00b66b4`.
The first background suite passed 203/205. Added the missing S4 history
record and reran outside the sandbox to permit the existing cleanup
junction test. All 182 units, 16 checks, seven background integrations,
five desktop and three native audio integrations passed without skips.
No production or test input changed after publication.

## S6 joint C-VID review

Freeze S5 and peer 716f535e0. Cover every template path, all 1062 entries,
the seven partial reads and the 225 other clears. Compare direct DWORDs
to independent expected bytes. Test original control transfers, address
steps and inline marking separately against the local rule matrix.
Restore equivalent XP bodies, retain demonstrated repairs and identify
peer-only follow-up. Each component or ten implementation files triggers
a separate small delivery. Keep historical S5 hashes immutable.

### S6 P1 Direct DWORD and frame audit

Match the peer frame and restore 42 entries with no partial reads in 000–004.
Retain the seven partial reads in 000. The original probe disagreed on 32/48
DWORD pairs. Cover 84 plane and lane vectors including the upper word.
Restoring XP read re-entry alone broke odd forward mode 0. Reverting write
continuations alone faulted. Reverting address steps broke adjacent planes.
XP inline marking missed 120 cells across 64 fills. S5 overmarked 16 spans.

Templates against XP +613/-1248, 423 U0, 358 U3. Against peer +583/-1220, 399 U0.
Cached x86 twice, stale stamp rejected, published, 182 units and 16 checks passed.
SHA-256 `7e007f59de54342bce40dc23f32879691f0f910008e11f32914a38216a42e195`.

### S6 P2 Restore direct entry in ten units

Remove 72 redundant clears in 005–008 and 010–015. Both project dataflow
records show no partial reads in these entries. No change to frame capacity.

Templates against XP +541/-1176, 351 U0, 286 U3. Against peer +511/-1148, 327 U0.
Cached x86 twice, stale stamp rejected, published, 182 units and 16 checks passed.
SHA-256 `313884914aa9be914402ef7d9f31c22d7608d4b77e58b04c0181edea8ea44d30`.

### S6 P3 Restore direct entry and original assignment spelling

Remove 64 redundant clears in 021–022, 024–030 and sinit011.
Restore XP assignment prefixes on 12 lines in 024 and 025. Their
right-hand sides stay intact. Both units now match peer bytes.

Templates against XP +477/-1112, 287 U0, 222 U3. Against peer +435/-1072, 251 U0.
Cached x86 twice, stale stamp rejected, published, 182 units and 16 checks passed.
SHA-256 `d8337ddb527c679aa72a9748d7bcc3a437f5aa5cfd3744f1fb96a42a54b98786`.

### S6 P4 Exact dirty spans and final direct entries

Restore 47 direct entries. Gate seven remaining clear sites in 1062 entries.
S_2134 takes a byte count. End on the last touched byte and take the normal
leave label for an empty span. Require exact bounds and neighbor bytes
across both banks. The same 64 fills now have zero missing or extra cells.
Retain marker dispatch. XP inline CGA updates bypass the selected bitmap.

Templates against XP +432/-1066, 241 U0, 176 U3. Against peer +390/-1026, 205 U0.
Cached x86 twice, stale stamp rejected, published, 182 units and 16 checks passed.
SHA-256 `8af372b0d2f7c4fcde369c71a09facc5c3022272e331df22dd218b3d047e56d8`.

### S6 P5 Preserve CHAIN2 width and odd fill order

Keep WORD and DWORD inputs intact in modes 0–3. Use consecutive guest
bytes, with plane selection only in the byte rule. An odd fill consumes
the first byte and the last byte at start + width * original count - 1.
For ABCD, the next whole aligned DWORD is DABC. Form DA from the two
halves and BC from the rotated full input. In S_2702 the last physical
step is seven on odd starts and one on even starts.

Replacing only L21_19if_d with XP function re-entry faults (0xc0000005).
The new invocation starts CopyLocalIUH at zero and bypasses enter.
Keep the in-frame continuation. The old stride-four replay missed a
truncated value. The new 560 whole-plane comparisons fail before this
repair and pass after. Isolated runs passed 2240 more near the aperture
end and 1080 dirty-span cases for writes and fills.

Peer 4179f7562 retains the same 37 original files and renderer. Compare
seven rule files and the checkout ending manifest independently. Carry
the direct read, continuation, stride and marker behavior through peer
tests before adopting. Do not stack a second offset conversion on S_2134.
The standalone run neither builds nor changes NTVDM64.

Templates against XP +529/-1163, 326 U0, 245 U3. Against peer +487/-1123, 290 U0.
Cached x86 twice, stale stamp rejected, published, 182 units and 16 checks passed.
SHA-256 `eb072b933fe57f8caf187976a285a0a570088613b8ae3e00c48d7a3e417e42f8`.

### S6 P6 LF input and production evidence review

The owner took over the pending LF change for audit and delivery.
Remove the checkout list and second materialization pass. P5 Git hashes
match all 34 compiler inputs. The 22 former CRLF bodies reconstructed
from those bytes match the P5 checkout hashes. GCC preprocessing with
the release flags yields identical output for each pair. The remaining
12 inputs already used LF. Original blobs and renderer stay pinned.

All 442 ordinary bodies match the manifest. Since S4 only the 34 expanded
units left that tree. Reuse the selected-arm projection. Its 240 purpose
rows cover 612 U0 blocks once each with matching per-file line counts.
Recount all 38 template paths. Against XP +507/-1163, 325 U0 and 244 U3.
Against peer 99f58576d +465/-1123, 289 U0 and 213 U3. Both comparisons
lose one point and 22 lines. This is a build representation change.

#### Evidence limits

The two CPU archives reference three read and six write glue functions.
See ega_read.c 197–205 and ega_writ.c 94–107. Neither references DWORD
or backward glue. For each template U0 use its enclosing rule. Start
with every non-DWORD, non-backward rule and follow named rule references
transitively, including forward calls into backward helpers. Check direct
references outside generated units and evidfunc tables separately.

| Rule group lacking a demonstrated product path | IDs | U0 | Lines |
| --- | --- | ---: | ---: |
| DWORD reads | 2089, 2093, 2097, 2101, 2105, 2109, 2117 | 15 | 32 |
| ModeX DWORD writes and fills | 2636–2639, 2654–2657, 2672–2675, 2690–2693 | 44 | 104 |
| Copy DWORD | 2702–2703 | 17 | 101 |
| Backward string reads | 2119, 2122–2124 | 29 | 74 |
| Backward moves | 2706, 2708, 2712, 2714, 2718, 2720, 2724, 2726, 2729 | 31 | 353 |

These 136 points and 664 lines are review scope. Direct rule tests
demonstrate behavior but bypass product dispatch. Of the 97 P5 template
line replacements, 53 are DWORD changes. Before any rollback decide
whether the entire vector is a supported contract. Recheck indirect
bindings and nested continuations. Keep the seven partial entry clears
while their consumers remain. No device rule changes in P6.

Question the archive-only reads of Currently_emulated_video_mode,
reset_was_by_kbd, current_light_pattern and real_mode_ticks_in_a_row.
The current mode has direct test observers. The keyboard fields have
writers and the timer counter has no increment in selected sources.
Also distinguish pending_8042 and pending_8042_value. The consumer
in keyba.c exists but no selected non-restore producer sets the flag
true. Likewise timer.c reads hack_active but only restore can enable it.
Verify stream compatibility before changing capture or restore. Several
assignments share a line or block with live state, so they cannot be
counted as independent removable U0 blocks.

Restoring the original IFN1 use in vglfunc.c fails GCC declaration
parsing. Removing the local BIGWIN undef in nt_cga.c selects excluded
bodies. Keep both. The prior [array measurements](../history/M9-T100-runtime-performance-evidence.md#measured-stack-array-candidate)
support local storage in the measured access paths. They do not establish
an individual speedup for each rule or a guest-wide performance gain.

Two cached x86 builds, stale stamp rejection and publication succeeded.
All 182 units and 16 checks passed. Published SHA-256
`f387e734fe13b69bd22e43d8acaf87df557ce13f4c006adac2fa509c88d9a12b`.

## S7 product evidence

S6 accepted at 66250fae. Check the S6 candidates on the main tree.
Use the ledger for mirror rationale when most changes have no annotation.
Test XP substitutions independently of direct-only rules. Rebuild snapshots
once, validate new streams and keep one production codec.

### S7 P1 Ledger-owned annotation policy

Compare comment tokens with the upstream multiset per changed file.
Only 136 added or changed comment occurrences across 937 U0 points,
including a structural ENTER_SECTION marker and an updated DSP return
contract. Keep those two. Remove 13 ordinary annotations in nine files,
including one excluded directive suffix. Template annotations follow.
Ordinary +3081/-2607, 611 U0. Total 936 U0 and 7358 lines. The first
run passed 197 cases. Recording S6 closure fixed the documentation
gate and its focused rerun passed.

Cached x86 build and repeat, stale stamp rejection and publication passed.
182 units and 16 checks passed. EXE SHA-256
`cb0b636bfbf6183ebebab002a53dd00ad1776e64cc4bcd59e399a03dd93b269b`.

### S7 P2 Rule controls and template annotations

Remove 121 inline annotations from seven adapted units. Verify continuation
jumps and absence of re-entry calls directly. Match the hand-written Copy
address expression to the other odd/even writers. The original section
marker and accurate DSP function contract stay. XP remains 325 U0 and
1670 template lines, 936 U0 and 7358 total. During review the peer working
tree on 3baf181b0 matched the P1 template bytes. Its difference from P2
is exactly the 121 comments, 116 U0 and 242 lines.

In isolated objects, substitute the 38 S6 candidates from XP per unit.
000 fails paired WORD against DWORD. 001 fails the backward string at
even parity. 017 and 018 fail whole-plane comparison with byte writes.
019 fails Copy DWORD fill. 020 passed the old replay check but fails
64/64 backward Copy cases against physical addresses. The retained
implementation passes 64/64. Keep the coherent vector contract and add
the stronger oracle. These are rule-level counterexamples, with no claim
of guest dispatch or individual necessity of every hunk.

Cached x86 build and repeat, stale stamp rejection and publication passed.
182 units and 16 checks passed. EXE SHA-256
`dbca94d0ddda58f78cf49d020a94b4a4073e75b28abc2d02a186cfd7fb36b7fd`.

### S7 P3 Single SCP9 codec and binary migration

Drop the four keyboard, two PIT and one display fields identified in
the S6 review. Retain actual video register and presentation checks.
Update the IRQ fixture's initialization of the deleted keyboard flag,
found by the first compile. No old-format branch remains. The offline
conversion first required byte-identical SCP8 decode and re-encode and
inactive pending_8042 and hack_active. All three binaries lost exactly
21 device bytes, from 617659 to 617638. Core, media and entry bytes match.
The new codec rejected SCP8 and round-tripped each SCP9 image. Offline
machine restore succeeded in overlay mode for the package Windows 3.1
image and the two external Windows 95 snapshots. No guest steps or INI
changes. The external package received the matching x86 EXE.

Ordinary mirror +3071/-2607 in 611 U0. Total +3578/-3770 in 936 U0.
The ten lines removed shared existing archive blocks.

Cached x86 build and repeat, stale stamp rejection and publication passed.
182 units and 16 checks passed. EXE SHA-256
`be52708bab041c825e123d29858ec2fab801a5f2fa008e3b0363dee0591e85de`.

### S7 P4 Compare all four planes for unchained string reads

The S6 candidate review exposed a read mode 1 mismatch in unchained
S_2110 and S_2124. The forward path is dispatched in production. The
backward rule is checked through the vector. Start at the four-plane
group without a mapped-plane offset (GDP 1372). Apply compare and care
to the full IU32 before combining lanes. No renderer changes.

Check 64 combinations of plane, start offset, source and destination
direction against both scalar reads and an independent six-byte oracle
(~plane0 & plane1 & ~plane2), with output guards. The previous code,
forward-only and backward-only fixes each failed. Both fixes together
passed the rule, frame and local storage tests.

Templates +515/-1179 in 327 U0 and 246 U3. P4 adds 2 U0 and 24 lines.
Whole mirror +3586/-3786, 938 U0 and 638 U3. Net from S6 +1 U0 and
+10 lines. The peer working tree on 93dc70124 included uncommitted
edits. Original templates and renderer matched and new had zero diff.
Git against 66250fae shows 22 src files +153/-183, four test files
+50/-5 and two tools/checks files +2/-2.

Cached x86 build and repeat, stale stamp rejection and publication passed.
182 units and 16 checks passed. EXE SHA-256
`defe8d0f953d17c525bf273baa4549300e967628a2b1b4a5e1c63c8adf47b242`.

## S8 point controls

Freeze the 38 rule IDs in the S6 table at 9e4870da. Enumerate Git -U0
differences from original within each rule. Test one XP substitution at
a time. Require a restoration or concrete functional or measured performance
evidence for each member and verify the resulting set together.

### S8 P1 Isolated rule controls

The [point ledger](../etc/evidence/softpc/m9-t101-s8-points.tsv) numbers
Git -U0 hunks per S7 template. The S7 backward four-plane fix increased
the S6 scope to 137 points and 676 lines. Substitute just one original
span in an isolated input, render with the shared CMake renderer, compile
with Ninja's x86 flags, link the object before the archive and exercise
the vector. Repeat with both directions, scalar data, latch and physical
plane checks, nontrivial mode 3 masks, dirty ends and bitmap checks.
Point 13 timed out once and failed the DWORD assertion on isolated retry.
The 107 assertion failures include four synthetic CHAIN4 mask results
(37–40) superseded by the owner's P2 register-contract review.

Five additional truncations failed the plane comparison with GCC
-ftrivial-auto-var-init=pattern. Both baseline and combined restorations
passed under that option. Seven clears have structural evidence only.
Each named slot is initialized by byte or WORD stores before a wider read
of still indeterminate bytes at the recorded line. Retain the initialization
without claiming observed pixel corruption or speedup.

Restore six changes in mode 1. S_2643 writes the latch regardless of the
data operand, so paired XP byte stores and loads and original fill data
selection are sufficient. Keep address steps. Inspect calls to S_2706
through S_2729 in 019 and 020. After the selected backward continuations,
callers only leave or transfer to a final leave. No later access needs
the discarded parent pointer. Restore 12 tail transfers while keeping
the gate for live callers. Combined x86 controls passed. The new VRAM
Copy oracle checks the common prefix. See [odd count](#s9-backward-copy-count).

Against S7, 18 fewer U0 and 50 fewer lines. Git diff --numstat gives
three production templates +31/-19, one test +70/-1 and two checks
+3/-4. XP templates +496/-1148 in 309 U0 and 232 U3. Peer working tree
on 93dc70124 differs by 30 U0 (+43/-31), including 12 mask points.

Full cached x86 build and repeat, stale timestamp rejection, publication,
182 units and 16 checks passed. Published SHA-256
`8cb667f6051b5e89fe8347669d3fd522141155f19899102c6bb883aeb4a7b59f`.

### S8 P2 CHAIN4 mask offsets

Owner extends P1 by eight points and reopens four synthetic results.
Use the XP template offsets only in S_2103, S_2104, S_2106 and S_2123.
Compare XP producer plus XP reads (A), full masks plus P1 reads (B)
and full masks plus XP reads (C). Require an A counterexample and B/C
agreement with port-driven independent byte expectations. Leave S_2105,
other chains, generator and original unchanged. Only C is authorized.

Trace the mask setters and the direct GDP fields with
`rg -i 'colour_comp|dont_care' src test` and inspect offsets 1376–1383
in the new templates. VGA GC 2/7 writes, mode and chain changes and
snapshot register replay feed ega_read_routines_update. Its CHAIN4 path
uses bit zero to produce 0 or 0xffffffff. CHAIN2 and unchained retain
the per-plane lookup. sinit012/013 expose the GDP accessors. On the
supported x86 target IUH is four bytes. The fields at 1280 + 96 and
1280 + 100 are both full words. The layout test uses nonuniform sentinel
bytes only to check storage. setReadPointers(1) binds the five operations
in evidfunc.c. The high byte and high WORD of a replicated mask equal
the low byte and low WORD. S_2105 uses full words and retains assembly.

Render isolated inputs, use the build's x86 object flags and link each
variant into the VGA frame fixture. A substitutes exactly the two XP
0xff producer lines from the pinned tree. C keeps the P1 producer and
restores the 12 reads. B is P1 unchanged. BIOS modes 12h, 03h and 13h
select unchained, CHAIN2 and CHAIN4. GC writes cover 16 x 16 register
combinations. At offsets 100h through 107h derive each expected CHAIN4
byte from the plane data and register bits. Ignore yields ff, compare
one yields data and compare zero yields its complement.

| CHAIN4 operation | Checks | A errors | B errors | C errors |
| --- | ---: | ---: | ---: | ---: |
| BYTE | 2048 | 1536 | 0 | 0 |
| WORD | 2048 | 1536 | 0 | 0 |
| SAS DWORD | 2048 | 1536 | 0 | 0 |
| Direct DWORD | 2048 | 1536 | 0 | 0 |
| Forward string, both destination orders | 16384 | 12288 | 0 | 0 |
| Backward string, both destination orders | 16384 | 12288 | 0 | 0 |

All three passed 256 unchained and 22528 CHAIN2 read checks. Each of
12 single-offset restorations also passed the register matrix. P1's
nonuniform CHAIN4 fixture violated the producer contract. Replace that
expectation with port tests. Recheck points 16–36 separately with legal
CHAIN2 plane masks. Every substitution failed a byte or latch check.
The old local-storage check rejected C as a blanket high-lane ban.
Require the exact CHAIN4 sequences by operation and reject other high
offsets, including the negative width and rotation controls.

S_2103, 2104 and 2106 remove eight XP points and 16 lines in 000.
S_2123 removes four and eight in 001. Only the two-line replacement in
ega_read.c remains for CHAIN4 mask adaptation. S8 totals against S7
are 30 fewer points and 74 fewer lines. Within the 38 original rules
22 of 137 points return to XP, saving 58 of 676 lines. Eight new
controls extend the ledger to 145. Of 115 retained points, 103 have
normal-build failures, five have pattern-stack failures and seven have
partial initialization evidence. No retention relies on inferred speed.

Peer original and render.cmake matched. Against the working tree on
855ce9848 the only remaining differences are the P1 restorations.
For 017 recheck the six latch-only value changes in S_2654/2656/2657.
For 019 check the seven tails in S_2706/2708/2712/2714/2718/2720/2724.
For 020 check S_2726 and four S_2729 tails. Prefer XP after peer ABI
and caller tests. Keep the forward live-frame transfers. See the point
ledger for each original and adapted location.

Git diff --numstat against 9e4870da counts five src templates +43/-31,
two test sources +100/-12 and three checks +14/-5. Template totals
are +484/-1136 in 297 U0 and 226 U3. Ordinary paths remain unchanged.

All seven background integrations passed. The first native run passed
seven of eight. Compact Console received elipause at stage 16 while
the child was still running. The same binary passed the isolated retry
and all eight native integrations. Input origin remains open in TODO.

Full cached x86 build and repeat, stale timestamp rejection, publication,
182 units and 16 checks passed. Published SHA-256
`a0d6f5f6433e0c657f508c35a95d566122aa63b4e1c96b900db056becbee3730`.

## S9 backward Copy count

Freeze S_2729 at 01e07bd8. Compare the entire plane buffer against
independent backward byte addresses for both source and destination
parities. Include zero after removing any pre-loop unsigned underflow.
Verify the source paths and the word and DWORD delegates.

The XP odd video destination branch decrements LocalIUH[4] before any
byte is copied. The loop at L21_248w_t then decrements once per byte.
With count zero the first decrement would wrap the unsigned counter.
Remove only XP sevid020.c.in lines 1225–1226 (S8 lines 1187–1188).
The next bit extraction defines r21 before use. The loop owns the count.
Keep the plane steps, RAM branch, dirty callback and delegates unchanged.

Search `rg 'Chain2ByteMove_Copy|S_2729_|move_byte_bwd_ev_glue' src`
and inspect the CHAIN2 vector and the two copy bodies. The glue passes
the count unchanged. No guest dispatch was demonstrated. The isolated
S8 vector failed all 16 odd destination cases and passed all 16 even
ones for sources 700h/701h, destinations 108h/109h and counts 1–8.
Count six at 109h wrote five. S_2698 forward reproduced the same result
and passed to P2. The RAM loop has no extra decrement.

The permanent test replaces the five-byte prefix check with full-buffer
comparisons at both parities, counts 0–8, 36/36 passed. A separate
probe passed 72/72 S_2730 and S_2731 calls at both parities and counts
0–8 using their existing word-to-byte and DWORD-to-byte conversions.
The word path starts the byte copy one byte higher. Existing RAM
regression coverage stays in place.

Git diff --numstat against 01e07bd8 gives one production template +0/-2,
one test +12/-11 and one check +1/-1 for the new hash manifest.
All 34 build outputs matched the [hashes](../etc/evidence/softpc/m9-t101-s9-units.tsv).
XP [template differences](../etc/evidence/softpc/m9-t101-s9-templates.tsv)
are +484/-1138 in 298 U0 and 226 U3. Ordinary paths are unchanged.
Total +3555/-3745 in 909 U0 and 618 U3, up one point and two lines.
NTVDM64 on 855ce9848 still has the decrement. Original and renderer
match, adapted templates differ by 19 U0 and 52 lines.

Full cached x86 build and repeat, stale timestamp rejection, publication,
182 units and 16 checks passed. Published SHA-256
`00d3ffd2205ec6aa6a3ae796c7d689244c68d24cfea5313d2052834a93a836aa`.

### S9 P2 forward Copy and related rules

Owner extended S9 after 2a47eb53. Enumerate all 34 adapted rule units,
group parity-branch decrements by the work done before rejoining the loop,
and retain only counts paired with real operations. Require independent
plane comparisons for both Copy directions, parities and zero through
eight bytes plus delegate probes.

Scan the S_ case bodies in all 34 new inputs at 2a47eb53 (1063 cases,
582 names containing Move or Copy). Normalize whitespace for inspection
only. Match parity branches followed by loading one and subtracting it
from the same LocalIUH slot. Of 45 sites, 12 ModeX fill and 32 ModeX
move paths actually call Chain2ModeXByteWrite before rejoining. Removing
those decrements would double-count the alignment work. Only S_2698
consumes a byte without a write. The repaired S_2729 and RAM Copy loops
do not. Check the other one-step subtractions separately for loop steps,
address and span adjustments. This sweep addresses skipped bytes, not
a claim that every ModeX entry accepts an empty input.

The forward glue in ega_writ.c and ev_glue.c passes the count unchanged
to the selected vector. Remove the two instructions at sevid019.c.in
1485–1486 (XP 1550–1551). The bit extraction overwrites r21. Leave
the actual decrement in L21_150w_t. No changes to dirty marking or ABI.
The pre-fix bidirectional control failed exactly 16/64 nonempty cases,
all forward odd destinations. The permanent oracle maps logical source
cells and destination cells independently and checks the complete buffer.
Both directions passed 72/72 including empty copies. Isolated calls
through S_2701, S_2704, S_2730 and S_2731 passed 144/144 count cases.

Git diff --numstat against 2a47eb53 gives one production template +0/-2
and one test +6/-3. All 34 rendered hashes match. XP templates +484/-1140
in 299 U0 and 226 U3. Total +3555/-3747 in 910 U0 and 618 U3, up one
point and two lines from P1. Against the NTVDM64 working tree on 855ce9848
including uncommitted edits, original and renderer match. Only the two
S9 deletions differ in new (two points, four lines).

Full cached x86 build and repeat, stale timestamp rejection, publication,
182 units and 16 checks passed. Published SHA-256
`48e116c57e0c7c6d232ca170b2ed98c48cd7e8e1a9f3186fe1f2da8b8891354e`.

## S10 through S16

The owner admitted the sequence on the main tree. Freeze 6e7de3da against
XP a2f6d7c93aa4f11efc51147566d5961c59a8ef89. Ordinary points use
[S7 roles](../etc/evidence/softpc/m9-t101-s7-sites.tsv) and the enabled
branch metric above. Count the [S9 template union](../etc/evidence/softpc/m9-t101-s9-templates.tsv)
once, byte for byte. Do not count expanded C.

| Step | Scope | U0 | Lines | Verification focus |
| --- | --- | ---: | ---: | --- |
| S10 | Display and hardware | 260 | 1160 | VGA planes, dirty spans, devices and interrupt contracts |
| S11 | CPU and port boundaries | 160 | 415 | CPU profiles, ABI declarations, debugger, host calls and GCC acceptance |
| S12 | Snapshot state | 57 | 1669 | Capture, validation, resume consumers and reconstruction |
| S13 | Audio and timing | 118 | 1805 | Audio routing, DMA progression, PIT and scheduling |
| S14 | Selected product subset | 16 | 629 | Supported paths versus unavailable host and excluded services |
| S15 | C-VID templates | 299 | 1624 | All adapted template points, rule semantics and measured storage changes |
| S16 | Three-way qualification | 910 | 7302 | XP and peer overlap, delivery audit and T101 closure |

S10–S15 partition 910 points and 7302 lines. S16 reconciles the same
universe plus any newly introduced points. Key each disposition by
frozen path and U0 ordinal. Restore XP where safe. For retention name
a concrete compiler, linkage, product, hardware, state or measured cost
constraint. Distinguish single substitutions, coupled changes, historic
tests and static evidence. A passing test alone is insufficient proof
of equivalence. Track unresolved results explicitly. Avoid shifting
complexity to Compat. Review actual changes, qualify and push each step
before continuing. S16 includes background and native integration,
peer and XP comparison, and the T-level completion audit.

## S10 Display and hardware

Reconstructed the enabled stream from pinned XP and the checkout by pairing
conditional arms, skipping excluded bodies and directives. All 75 changed
files match the S7 counts. The [controls](../etc/evidence/softpc/m9-t101-s10-controls.tsv)
cover 260 points and 1160 lines. Substitute one contiguous U0 at a time in
scratch, compile with the matching Ninja command and link ahead of the
machine archive for the named smoke. Exit codes describe variants only.
A compile or link rejection can indicate coupling. A pass, timeout or
split region requires the independent contract in the last column. The
three timeouts are inconclusive. In particular a three-argument DMA call
omits the transfer width and a narrowed option ROM CS loses the segment.

Remove host/src/nt_sbdsp.c point 44 only. DBG is excluded in nt_sb.h,
so default consumes UART data without changing state. Both SPC386 and
SPC486 objects are byte identical. The commands test includes 34h–38h.
Keep the UART enum, transition and snapshot range. Source +0/-3, tests
unchanged. XP 910 to 909 U0, 7302 to 7299 lines. Raw peer file 82 U0
unchanged, +227/-861 to +227/-864. The peer may independently verify
its default diagnostic before adopting the same reduction.
19 focused tests passed. The first full run passed 197/198. Correcting the
manifest from raw CRLF to canonical LF resolved the only failure in a
focused mirror rerun. No executable changes after testing.

Cached x86 build and repeat, stale stamp control, publication, 182 units
and 16 checks passed. Published SHA-256 `207cea353308affebddd31f09812c128a7a9628f86b35d18850632ecf1534322`.

## S11 CPU and port boundaries

[160 controls](../etc/evidence/softpc/m9-t101-s11-controls.tsv) cover 415 lines.
52 compile and 11 link rejections, 29 nonzero smoke exits, 39 unchanged
test outcomes, 26 matching objects, two changed header consumer objects
and one split declaration region. Header comparisons identify the selected
consumer, not every includer. Keep all 160 contracts. XP and peer deltas
zero. Production and tests +0/-0.

Three branch controls failed the checkpoint EIP oracle. XADD final stores
failed all three aliased widths when omitted. Restoring only the old stores
would write the destination twice. In zfrsrvd, removing the x87 page macro
failed linkage, four call sites failed page tests and both span changes
failed the saved-state test. The main dispatch object alone missed all seven.
Differential GCC diagnostics on c_main identify load_pseudo_descr,
TakeNpxExceptionInt and force_yoda as implicit without declarations, and
both original setjmp calls pass an incompatible pointer. Equal object bytes
do not repair C type mismatches. The local segment setter results are long,
distinct from unsigned int even on x86. 16 focused release tests passed.

Cached x86 build and repeat, stale stamp control, publication, 182 units
and 16 checks passed. Published SHA-256 `93d0c8418119084968c5394a088ff66c786eae9eeb2228ff0b0a7121b21d208a`.

## S12 Snapshot state

[57 snapshot points](../etc/evidence/softpc/m9-t101-s12-controls.tsv), 1669 lines.
27 compile and 22 link rejections, four nonzero exits, two split regions,
one matching object and one inconclusive HLT timeout. Retain the halted
checkpoint for the lifecycle entry consumed before fetching. Inspect the
private state and callback bindings for both capture and restore. All
226 distinct file and state-member pairs have a corresponding token in
Compat C sources. This lexical check alone does not establish correctness.
SAS archive input checks requested sizes, whereas restore copies into the
actual allocated SAS area. TLB next_set is consumed as an index before
masking. Keep both constraints.

Restoring either DSP function-local static hides the state used by the
archive. The existing block-size assertion caught one. The other
passed even though the captured fields no longer represented active
state. Strengthen the same parser test by clearing the destination and
checking the actual second DMA byte at 0x21001. After the saved 0x4b,
the 0x32 input yields 0xe2. The XP shadow now fails this assertion.
Six focused release tests passed. Production +0/-0, tests +6/-0 in
device_contract_smoke.c. XP and peer deltas zero. Archive format unchanged.

Cached x86 build and repeat, stale stamp control, publication, 182 units
and 16 checks passed. Published SHA-256 `0a9d27527fe2d8e0f5917b078203cd30498d083bda044e59f3216a3883faa9d6`.

## S13 Audio and timing

[118 audio and timing points](../etc/evidence/softpc/m9-t101-s13-controls.tsv),
1805 lines. Restore the guarded PPI declaration without enabling the old
speaker calls. The unused XP declaration emits no storage. Restore the
original MIDI condition and spacing inside the same status-byte branch.
All six Ninja objects across both files match before and after. Production
+4/-1, tests unchanged. XP 909 to 907 U0, 7299 to 7294 lines. Against
the peer, PPI stays at 13 raw U0 with one more line. MIDI drops from
37 to 36 raw U0 with four fewer lines.

The isolated queue harness includes quick_ev.c directly. Controlled
samples distinguish nonzero deadlines and wide arithmetic. At 1000 jumps
per 100 us with ideal/real 2:1, 0x80000000 instructions must yield
429496729 us. With five million elapsed us and one million counted jumps
the period must be 5000. The unmodified control passes. Both individual
DMA port reversions fail the one-query assertion for SB channel reads.
The product selects channel 1 and the device test also exercises 3.
Keep the shared port calculation. Eleven focused release tests passed.

Cached x86 build and repeat, stale stamp control, publication, 182 units
and 16 checks passed. Published SHA-256 `6899452e64feb2c056b1ca9843dd52af1f83ec62b5f8bc570675957865334b86`.

## S14 Selected product subset

[16 subset controls](../etc/evidence/softpc/m9-t101-s14-controls.tsv)
cover 629 lines. All single reversions failed. Eleven require private
headers, undeclared stream state, VDD types or explicitly excluded
configurations. Five fail at link time. Missing symbols include the DOS
mouse driver lifecycle pair, stream_io_update, RtlOemToUnicodeN and
InitDevices for both sound hooks. The latter also depends on
VDM_PM_CLI_DATA when restored separately. No extra host dependencies
or alternate paths. Production and tests +0/-0. XP and peer deltas zero.
Eight focused release tests passed.

Cached x86 build and repeat, stale stamp control, publication, 182 units
and 16 checks passed. Published SHA-256 `7b7bc30710f7b9a1de4509d53e8ec21d2822fbad0dffe3a91ab7b17cb138b502`.

## S15 C-VID templates

[299 controls](../etc/evidence/softpc/m9-t101-s15-controls.tsv) cover
1624 lines. Match 115 S8 controls by unit, rule, XP coordinates and
span lengths. Render and compile each of the other 180 rule reversions.
The stock oracle rejects 86. Vary compare and care masks, direction,
counts 1–6, address parity, WORD reads and final latch contents against
scalar bytes. This rejects another 32. Five byte stores leave a WORD
partially initialized and fail with GCC pattern initialization. The
remaining 57 include four restorations. Retention also uses the
[T88 parent-frame probes](../history/M9-T88-win31-file-manager-vga-width-transition.md),
S6 dirty spans, physical addressing and GDP access widths. Review the
four shared fragments together with [T100 S20](../history/M9-T100-S20-cvid-local-storage.md)
and S7 partial reads. Do not mix heap ownership with automatic frames.

Restore S_2648 and S_2650 paired byte saves and loads. Both end in
S_2643, which stores latch data independently of the incoming byte.
Whole-plane comparisons pass together with latch 9b37ad21h and pattern
initialization. Only sevid017.c of 34 rendered units changes.
[Hashes](../etc/evidence/softpc/m9-t101-s15-units.tsv) and
[comparison](../etc/evidence/softpc/m9-t101-s15-templates.tsv) updated.
Four original lines retain their XP trailing tabs. Template +4/-4,
test gate path +1/-1. Six focused tests passed.
XP 907 to 903 U0 and 7294 to 7286 lines. Peer original and renderer
match. Peer new was identical before restoration and now differs by
four U0, +4/-4, pending independent verification there.

Cached x86 build and repeat, stale stamp control, publication, 182 units
and 16 checks passed. Published SHA-256 `896cfabbd19282b87d5a69cbe2ba15a1b5a8a0f286a4abc83d52d8f03d0cb1ff`.

## S16 Three-way qualification

Reconcile the [ordinary comparison](../etc/evidence/softpc/m9-t101-s16-controls.tsv)
and [template union](../etc/evidence/softpc/m9-t101-s15-templates.tsv)
against the frozen 910 records. Key by path and original ordinal and sum
each retained span. Each file agrees with the independent U0, additions
and deletions. Seven restorations, no new sites. Ordinary 608 U0
+3067/-2603, templates 295 U0 +480/-1136. Total 903 U0, 615 U3,
+3547/-3739. No S16 source or test changes.

Peer d63ddfdb853df655861f79cf5490ca8ea1c52a98, clean mirror inputs.
Pair XP conditional arms separately with each project's retained bodies.
For each parent, preserve the text between child conditionals in order.
Compare the intersection of corresponding enabled segments after excluding
directives, excluded arms and six unreached SoftPC paths. Seven reached
paths have no same-path peer. Of 429 paired ordinary paths, 342 have
matching selection and 87 use the common subset. This is a source
comparison, not an NTVDM64 build or runtime verification.

| Common ordinary scope | U0 | Added | Deleted |
| --- | ---: | ---: | ---: |
| SoftPC vs XP | 563 | 2687 | 2531 |
| NTVDM64 vs XP | 325 | 1221 | 427 |
| SoftPC vs NTVDM64 | 485 | 2287 | 2925 |

352 paired files match XP on that intersection. 15 share identical
changes, 24 differ on SoftPC alone, six on NTVDM64 alone and 32 have
different adaptations on both sides. These file categories include host
ABI and snapshot differences. They are not a count of conflicting fixes.
Compare templates separately. The original tree and generator match.
The only peer template delta is the pair of Mode 1 saves and loads
in sevid017.c.in, four U0 +4/-4. No peer edits.

Six focused tests and both integration tiers passed.

Cached x86 build and repeat, stale stamp control, publication, 182 units
and 16 checks passed. Published SHA-256 `74bfb0a64589c10fe00ec6311b1d356439669d55351afdc894e03161c8362ed7`.
