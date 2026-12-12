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

## M9 T101 S3 · Neutral XP restorations

> 真实的功能和性能的优化先不要动。然后呢，你把其他的不影响性能和功能的部分撤回的点位，全部能撤回的都撤回，准入一个S任务来执行。做完每一轮呢，提交呢，做一个小五件套，全部做完以后，S任务收口做个大五件套，自行设定目标开始。

### Coverage and exit

The S3 executor owns the 476 paths and 3036 enabled U0 blocks at b0fabf53
in the [S2 inventory](../etc/evidence/softpc/m9-t101-s2-dir.tsv).
Use the [S2 metric](../proposals/m9-x86-xp-reduction.md) for each round.
A block may mix changes. Restore original text, move standalone archive
contracts to Compat, simplify a proven redundant edit or retain for a
named production, ABI, performance or validation constraint. Closure
requires a disposition for each group, a smaller XP delta, delivery and
review of actual changes against this request. T101 remains open.

- Preserve 2158 generated frame blocks including the nine cold files.
  Reintroducing heap allocation breaks the uniform invocation contract.
  Keep 221 generated semantic blocks and 585 previously justified blocks.
- Inspect 3 whitespace omissions, 27 Compat candidates, 23 simplifications,
  5 arithmetic guards and 14 conditional candidates against current callers.
  Do not remove tests to mask a changed public contract.
- First deliver archive boundaries and exact formatting. Then resolve
  declaration duplication and redundant guards. Each round uses small five.
  The coordinator checks the pushed changes and large five before closure.

### S3 P1 delivery

Restore three blank lines in nt_cga.c and nt_sbmid.c. The display line
reset at 474 remains intact. Restore quick_ev.h's enabled XP declarations.
The private quick_snapshot.h follows the XP callback typedef in the
queue, Compat and three direct test clients. Keep the live queue private.
Move both DMA codecs into the existing device archive via dmaGetAdaptor.
Use the original xt.h bit-field declaration and legacy loop syntax after
the initial compile identified those requirements. Preserve all six
word arrays, modes, status, command, temporary, mask, request, first_last
validation and page bytes. No new DMA state. Checkpoint round-trip and
queue archive tests pass. Search src and test for q_event_snapshot,
quick_tick_rebaseline, Q_EVENT_SNAPSHOT and snapshot_*_dma identified
no other consumers needing declarations.

601 preprocess cases, 470 files and 2275 selected arms give 109 differing
paths +5042/-5883, 3030 U0 and 2713 U3. Down 6 U0 and 117 lines.
Full cached x86 timestamps 00:35:54 and 00:36:14 on Dec 12, stale
timestamp rejected, publication at 00:36:23 verified SHA-256
b1396fcf2914f9b330db045142f8841c7a78dfb431edba81400065141edbfd34.
182 units and 7 background integrations passed. All 15 checks passed
including two retries after sandbox symlink denial and moving the active
brief out of closed history. Native tests reserved for final qualification.

### Remaining risk order

> 对，按照风险从低到高开始来做。

P2 changes declarations and comments only. P3 consolidates archive
mappings with a fixed-ID comparison. P4 addresses admitted display and
sound call sites only where reachability and behavior are established.
No direct change to generated execution, guest timing or playback policy.

### S3 P2 delivery

Seven executor and debug declarations now use two references to a
single Compat contract. IBOOL is int. Original NPX and Yoda declarations
remain local. Restoring the XP blank line between includes and those
two declarations splits one U0 block without adding a logical edit.
Three speaker port lines become one include. Only nt_sound and its
Compat implementation include the isolated lock macros. Retain a one-line
reason for each of the typed C-VID carrier and IFN1 prototype repairs.
No executable statement changed.

601 preprocess cases, 470 paths and 2275 enabled arms.
109 differing paths +5029/-5882, 3031 U0 and 2713 U3.
U0 delta +1, combined lines -14. Both cached builds
refreshed timestamps at 00:45:20 and 00:45:59. Stale EXE rejected.
Published at 00:46:07 with candidate SHA-256
036bcdd6e85474e9f50a5eeb7e21efd2bf34463e9abc92e1785432e5a66616e0.
All 182 unit tests and 15 checks passed.

### S3 P3 delivery

Replace nine pairs of queue codecs with a single Compat table indexed
by the unchanged consecutive wire IDs 1 through 16. The device callbacks
remain private. GCC __const__ keeps the exported references immutable
despite base_def.h erasing const. Compare each binding with both the
encoder and decoder at 66d2ff34, including EOI. All 16 match. No other
codec callers remain in src or test. Invalid IDs still return NULL.
Private PIT tables match all eight old states and all 20 wait/gate slots
including null and forbidden actions. Checkpoint tests now reject crossed
IDs 4 and 5 and round-trip the valid pair. The queue capture counts
during copy and appends through the previous link. The membership test
also checks clearing an empty hash bucket. Keep capacity checks and the
SAS copy guard because archive dimensions and live allocation are
separate facts. All changed mirror blocks still contain private state or
callback references. Git pairs two fewer old DSP lines after removing
its codecs.

601 preprocess cases, 470 paths and 2275 enabled arms.
109 differing paths +4816/-5884, 3031 U0 and 2713 U3.
U0 delta +0, combined lines -211. Both cached builds
refreshed timestamps at 00:48:51 and 00:49:07. Stale EXE rejected.
Published at 00:49:14 with candidate SHA-256
23fb2d3e797ee7ae06a73b48db79e568101d9225fa157abc478ed04fbf73e504.
All 182 unit tests and 15 checks passed.

### S3 P4 delivery

Restore nt_start_update and nt_end_update. Bind the existing DIB hooks
at the sole working_video_funcs assignment. The begin hook calls the
original idle notification after V7 pointer clearing. Use one DAC scale
per palette. Keep EGA width rejection after clipping. Bound VGA width
by source capacity before the XP sum, then bound height with final width
and stride before the XP vertical sum. The 1280 by 768 surface limit
and maximum 524288-byte source bound sums and the planar shift.
Restore all five XP comparisons without changing vga_frame_smoke or
its INT_MAX checks. A separate comparison used 120000 seeded dimension
draws and 512 channel/depth pairs. All evaluated results matched.

EOI dispatch indexes the registered IRQ. All four StartDspTransfer
callers ignore the result. Cancellation or zero-size EOI admission
excludes pending completion and service requires positive size. The
outer SbGetStatus checks status before DSP capture. Share the played
sample calculation between pause and snapshot without advancing live
state on snapshot. Preserve epoch, count, block limits, error status,
completion scheduling and transfer policy. DSP alignment splits four
U0 blocks with unchanged combined XP line count and U3. VGA drops
two U0 and eleven lines. nt_graph drops one U0 and eleven lines.
The three EGA prechecks were in mixed blocks.

601 preprocess cases, 470 paths and 2275 enabled arms.
109 differing paths +4797/-5881, 3032 U0 and 2712 U3.
U0 delta +1, combined lines -22. Both cached builds
refreshed timestamps at 00:52:19 and 00:52:41. Stale EXE rejected.
Published at 00:52:51 with candidate SHA-256
56c8837f1f40bef90f1ba689d1ba19c424062e5ef5ec15f9221f2539d23ad82c.
All 182 unit tests and 15 checks passed.

### S3 P5 qualification

The coordinator reviewed changes from b0fabf53 through 7e0c968e in the
main worktree and compared the four shipped images to their recorded
digests. No shared component, firmware, INI, guest media or generated
sevid/sinit body changed. No guest benchmark was run. This qualification
covers the supplied regression suite, source equivalence checks and
retention of the performance paths.

The [round ledger](../etc/evidence/softpc/m9-t101-s3-dir.tsv) reconciles
all 476 paths and excludes inactive arms, #error and #line. Of 3036
initial U0 blocks, 2379 generated and 585 established functional and
ABI blocks were screened for retained behavior. The final git diff
overlaps five of the latter where a neutral relocation was possible.
Two DSP mapping blocks moved to the shared table and three VGA source
clamps moved ahead of the XP comparisons. Among 72 candidates, changes touched the
three whitespace cases, five VGA comparisons, 15 of 27 Compat candidates
and 16 of 23 simplification blocks. Together with the five overlaps
this counts 44 original source blocks with at least a partial change.
Five companion blocks retain three post-clip EGA checks, the DSP failure
cleanup and capture signature. The remaining 28 have these dispositions.

| Initial blocks | Retention evidence |
| --- | --- |
| 8 nt_sbmid | Pedals and held notes share parser reset, message admission and archive state. Relocation would move the MIDI state owner and replay protocol. |
| 1 nt_sb archive | MPU state is private. Preparation stops active DSP work and restore applies mixer gains after both devices. |
| 1 mouse | The 32-bit archive carries button, delta and toggle values outside register domains. Keep validation on restore including direct checkpoint use. |
| 1 vga_prts | DAC component, addressing and protected register replay order belong to the private VGA controller. |
| 1 nt_cga | The DIB initializes to 80 by 25 while text dimensions are computed independently. Keep live allocation verification before dereferencing textBuffer. |
| 1 ccpusas4 | Stream-size validation can precede reset. Only the SAS copy sees actual target allocation dimensions. |
| 1 nt_sb admission | The T93 attachment contract preserves mixer and FM state on repeat attachment. Removing the check changes successful admission into a port collision. |
| 11 gfx_updt | Shared dirty groups must be examined across both rows before clearing. Keep packed unaligned, odd final row and span handling. |
| 2 nt_sb teardown | Failed PCM destruction retains a stream. Removing the second close changes recovery and return status. |
| 1 c_main | The saved start_trap field is private and participates in retirement and resume. Dropping it would change the archived CPU state. |

The large x86 delivery rebuilt twice at 00:56:10 and 00:56:13,
rejected the previous timestamp and published at 00:56:21 on 2026-12-12.
Candidate and published PE32 i386 SHA-256
4b1d3bdb7a2c07a5a6c46491fd249d22bb5380dc3f5871ed5d05b58ccecc47f9.
204 background tests passed, comprising 182 units, 15 checks and seven
integrations. Eight serial native integrations passed, five desktop
and three audio. No skips. All 476 manifest entries passed.
