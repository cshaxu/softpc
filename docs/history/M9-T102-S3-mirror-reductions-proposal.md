# Hardware interrupt acknowledgement

> 请只读核实并尝试精简 src/app-softpc/compat/platform.c 中 host_set_hw_int() 的 CPU 中断枚举硬编码。
> 当前使用 c_cpu_interrupt((CPU_INT_TYPE)2, 0)，并有三行注释解释为规避 ica.h 的 CPU_HW_INT 宏冲突。
> 但 ica.h 的 CPU_HW_INT=0 受 !CPU_30_STYLE && !CPU_40_STYLE 限制，当前生产与测试配置均应核实是否实际启用了 CPU_40_STYLE。
> 若所有支持配置的预处理结果均确认 CPU_HW_INT 正确解析为 cpuint_c.h 的枚举值 2，请直接恢复符号引用：
> c_cpu_interrupt(CPU_HW_INT, 0);
> 删除已失效的历史解释，不新增宏、别名或兼容分支。
> 同时扩展 hardware_acknowledgement 测试，通过真实 host_set_hw_int() 入口触发事件，验证 -1、0、255 应答的消费与分派行为，覆盖 SPC386 和 SPC486。
> evidgen.h 已与 XP 固定 Git blob 完全一致，无须修改。

Check the event type where the host call is compiled and the request bit
where the CPU consumes it. Preserve the existing acknowledgement and dispatch
observers. Keep the recovered mirror unchanged.

## S1 verification

GCC -E -dD with the MinGW Makefiles and Ninja Release compilation
databases shows CPU_40_STYLE in both platform objects and in
platform_failure_smoke.c, which includes the implementation. Ninja's
cache option changes only the compiler launcher. In each host context
CpuInt_c.h supplies CPU_HW_INT and a scratch static assertion verified
its value is 2. The CCPU switch raises bit zero. The separate profile
fixtures lack CPU_40_STYLE and see ica.h's bit index 0. They observe the
mask and call the host without supplying an event number.

Both platform objects match their pre-change builds byte for byte.
The profile tests observe a clear request, raise it through the host,
then check one acknowledgement and a cleared request. A reply of -1
causes no dispatch. Replies 0 and 255 dispatch once with the exact
vector. Omitting the notification in an isolated object failed the
pending-bit and acknowledgement checks for all three cases on both CPUs.

Searching src and test for numeric CPU_INT_TYPE casts and numeric
c_cpu_interrupt calls found only the replaced site. The XP evidgen.h
blob remains 8507aabad008bd180314e30d07bd175e3e702f7b.
Production +1/-4 in platform.c, tests +5/-2 in cpu_profile_smoke.c.

The full cached x86 build and unchanged repeat passed. The previous
publication failed the stale timestamp control as expected. Both CPU
profiles, IRQ and platform failure passed, followed by 182 units and
16 checks. Published softpc32.exe SHA-256
`cb13a6c1ea8f614dee7100563754fb77a34b5e8e5b66be162ee0d52be490409e`.

## S2 remaining mirror evidence

> 好。回到T102. 收口S1，准入S2，进行多agent并行调查剩余所有镜像diff点位，看是否有过硬证据值得保留或者可以恢复原状。

Freeze b11d70fb against XP a2f6d7c93aa4f11efc51147566d5961c59a8ef89.
Use T101 S10–S15 retained rows keyed by owner path and frozen S9 U0.
Reconcile all 903 points and 7286 lines against the S16 ordinary and S15
template totals. Exclude inactive bodies, error and line directives in
ordinary sources. Count original versus new template bytes once.
Review in parallel by display/hardware, CPU/host/subset, snapshot/audio
and C-VID. Distinguish demonstrated need, structural dependencies, cases
requiring a targeted control and supported restorations. An isolated build
failure can reflect a coupled change. Neither a passing smoke nor an
unexplained exit alone establishes the disposition. Record any candidate
and its verification boundary without modifying production.

> 还有：那些“恢复xp后测试失败”的案例，你也要审计；因为不是单纯随便恢复一下就完了，你得要看context啊，得要知道对应的适配代码为什么导致了fail啊，如果确实有机会恢复的话，不应该错过的。

### Evidence and coverage

The [point review](../etc/evidence/softpc/m9-t102-s2-review.tsv) joins
the retained S10–S15 records by path and S9_U0. Use current U0 for the
new comparison and line_anchor for the first local line or insertion
boundary. Numbers below use S9_U0. A dash indicates that the review
already contains the context. Prior observations describe the original
control, including invalid experiments.

Reconstructed the changed ordinary paths from pinned blobs and local
source by matching conditional arms, skipping rejected bodies and
directive scaffolding, with CRLF normalized for ordinary files. Compared
the complete template union without normalization. Used Git no-index,
no renames, U0 and U3. Matched every retained U0 addition/deletion pair
and cross-checked per-path totals against 442 ordinary and 38 template
records. Only 75 ordinary (+3067/-2603) and 14 template (+480/-1136)
paths differ. Total 903 U0, 615 U3 and 7286 lines. The audit changes none.

| Review scope | Points | Observed | Contract | Probe | Restore | Prior adverse |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| S10 display and hardware | 259 | 79 | 172 | 3 | 5 | 170 |
| S11 CPU, host and ABI | 160 | 64 | 96 | 0 | 0 | 92 |
| S12 snapshot | 57 | 5 | 50 | 2 | 0 | 54 |
| S13 audio and timing | 116 | 33 | 77 | 3 | 3 | 110 |
| S14 subset | 16 | 0 | 16 | 0 | 0 | 16 |
| S15 templates | 295 | 228 | 51 | 16 | 0 | 226 |
| Total | 903 | 409 | 462 | 24 | 8 | 668 |

Observed means an existing or new distinguishing control supports the
point or its coupled group. Contract means a concrete consumer, data
invariant or build dependency supports retention. Neither establishes
minimality of every line. Probe identifies a remaining question, including
partial reversions. Restore identifies participants in a tested change.
All rows have a review. Historical evidence was re-read with producers
and consumers and challenged with selected scratch builds, without
replaying all 903 mutations individually.

Of 198 compilation rejects, 68 link rejects, 295 abnormal exits, 103
earlier rule failures and four timeouts, 386 now have observed support,
269 contract support, 11 need a probe and two participate in restoration.

### Recoverable groups

| Path and points | Before U0 and lines | Trial U0 and lines | Scope |
| --- | --- | --- | --- |
| base/video/gfx_updt.c 105–108 | 109 +205/-185 | 105 +198/-178 | Restore the four upward scroll calculations together. |
| base/system/quick_ev.c 3, 16, 17 | 25 +282/-43 | 24 +281/-41 | Return macros and their first consumers to the XP location. |
| base/system/at_dma.c 5 | 13 +31/-17 | 12 +30/-16 | Restore the split predicate alone, retaining 6. |

The only bound nt_scroll_up returns FALSE before using the rectangle.
BIOS upward scroll and clear reached it twice and passed both ways.
The clock trial moved FIRSTFEW, IJCPERIOD, firstfew, ijc_tstamp,
ijc_recount, ijc_calib and quick_tick_rebaseline after calc_q_time_for_inst.
The earlier declaration is available. Snapshot access still requires
jumpRestart and usecPerIJC early. Both guest profiles compiled. Quick-time,
checkpoint and queue-archive passed. Object layout changed. The DMA trial
passed port-driven transfers. At offset + 1 equal to munch it adds a
zero-unit second call whose descending loops skip all copies. This is a
possible cost and the lowest-priority candidate.

The first two trials save five points and 17 lines. All three together
project to 897 U0 and +3538/-3729 (7267 lines), six fewer points and
19 fewer lines. Eight participating rows do not mean eight removed points.
There was no combined release qualification.

### Challenges to earlier failures

- Restoring the declaration, calls and implementation of descending DMA
  together eliminates the invalid argument mismatch behind two timeouts.
  It still fails device_contract_smoke.c at 1553. Restoring 5 and 6
  together fails at 1480. Keep the corrected first segment length.
- Restoring quick_ev 17 and 25 together compiles and passes quick-time,
  but queue_archive_smoke.c at 61 misses the 19998–20000 countdown.
  Recalibration must preserve the pending interval. Restoring timer 4–6
  together raises an unexpected IRQ at pit_smoke.c at 49.
- At the halted checkpoint, a sentinel immediately after the observer
  at IP 0x505 is unreachable on the passing baseline. Removing c_main
  27 reaches it (exit 93) before the observer can request stop. The
  fourth timeout concerns ROM entry segment narrowing.
- Replacing directly linked MIDI, FM and mixer objects instead of
  appending duplicates reclassified 18 historical link rejects into
  ten behavioral failures, three compilation rejects, three link rejects
  and two passes. All three unchanged controls passed. PPI 3 now compiles
  but still expects host_enable_timer2_sound alongside HostPpiState.
- Removing pending debug state across producers, consumers and snapshot
  references fails 16 of 22 TSS cases on each CPU. Restoring XADD as a
  group identifies the SPC486 same-register case. Page access controls
  need command-provider to observe x87 reads and writes.
- BIOS mode 03h, CRTC start low 1, cursor low 2 then 0, text update,
  cursor low 3 and another update reach old-cursor repaint with X=-1.
  A sentinel before textBuffer indexing fires only without the coordinate
  guard. Start 80 instead gives Y=-1 with a hidden cursor. Keep X and
  surface preparation. This trial does not independently require Y.
- Real split 1 divided by two produces zero upper rows for seven painters.
  Artificial end-of-source fixtures cannot justify all clipping. For
  nt_vga 2, 4 and 7 trace a last-row register-driven source boundary.
  Separate source and destination constraints inside 9 as well.
- Twelve grouped save/consume reversions fail plane comparison, including
  five previously passing rule controls. Two unchained groups fail the
  four-plane oracle. Under all 16 by 16 legal CHAIN2 masks the byte,
  word, forward and reverse trials respectively miss 684/1024, 1404/2048,
  4348/6144 and 4348/6144 bytes. Baseline has zero mismatches.

### Partial opportunities and limits

- keyba 3 has identical break pointers at 126 and 127 because both
  intervening sizes are zero. Start capture at NUM_LOCK_ADD_ARRAY and
  omit the 126 translation. The original IRQ assertion at 214 checks
  the slot itself. Updating only the probe expectation to 127 passes the
  remaining IRQ checks. Checkpoint passes. This saves one line, no point.
  Migrate any stored active 126 when adopting the representation.
- ica 7 has no runtime reader of iretHooksEnabled and no live producer of
  a nonzero iretHookMask beyond restore. Omitting their four mirror
  assignments passes IRQ, checkpoint and device IRQ/EOI. Keep
  iretHookActive, used by the PIC. The trial leaves the serialized fields
  in place and cannot validate a revised archive. A coherent change must
  remove both fields from the schema and migrate affected saved data.
  Potential four lines, no point. Neither snapshot trial ships here.
- nt_sbdsp 28 would reinstate a misleading heading. nt_sbmid 15 inserts
  device closure inside replay. Point 30 adds redundant modulo work to
  short messages. Both passing MIDI controls need a cost or ownership
  justification before reintroducing those operations.
- Restoring only the calls in 17 continuations passes chain2-rule and
  vga-frame with stride 7 retained in five mixed hunks. The historical
  failure at four of those mixed sites cannot justify the call change.
  For sevid017 49 (S_2661), two link orders each gave 21/24 slower odd
  pairs with median penalties 9.51% and 8.46%. Even inputs bypassing the
  change also slowed 10.72% and 5.99%. Preserve the measured build for
  now. Layout confounds attribution. The other 16 need paired timing
  before selecting a restoration. No speculative savings counted here.

The unchanged x86 tree passed IRQ, both CPU profiles, quick-time,
checkpoint, queue-archive, C-VID local storage, documentation governance
and XP mirror checks. No production, test, asset, or reference edits.

## S3 mirror reductions

Use the S2 point ledger. Restore the three measured groups. Test two
PIC fields and the keyboard alias against the current codec and saved
images. Require offline migration and verified restore for schema changes.
For the 17 calls isolate control flow from addressing and distinguish
measured cost from code placement. Preserve working behavior when
equivalence or performance remains uncertain.

### S3 P1 evidence

Apply the S2 ordinary-source projection to the same XP blobs and count
all adapted template bytes once. The following replaces only these five
SoftPC versus XP rows in the S2 baseline. Historical comparisons stand.

| Path | Before U0 +/− U3 | After U0 +/− U3 | Disposition |
| --- | --- | --- | --- |
| base/keymouse/keyba.c | 4 +93/-0 4 | 4 +92/-0 4 | Enumerate the three real pending break sources starting at 127. |
| base/system/at_dma.c | 13 +31/-17 8 | 12 +30/-16 8 | XP condition with corrected first split size. Equality permits an empty second transfer. |
| base/system/ica.c | 7 +105/-13 7 | 7 +101/-13 7 | Keep active IRQ gating. Retire two archive fields. |
| base/system/quick_ev.c | 25 +282/-43 14 | 24 +281/-41 15 | XP macro location with their dependent state and rebaseline. Keep the earlier archived fields and countdown conversion. |
| base/video/gfx_updt.c | 109 +205/-185 59 | 105 +198/-178 57 | XP upward rectangle. The bound host declines scrolling without consuming it. |

Three approved groups remove six U0 and 19 lines. The two snapshot
reductions remove five more lines in existing hunks. Ordinary 602 U0
+3053/-2593, templates 295 U0 +480/-1136. Total 897 U0 +3533/-3729
and 614 U3. The XP delta falls by 24 lines. Separately, Git numstat
across eight production paths is +24/-31 and two tests +4/-4.

#### SCPA state

Reviewed all uses of iretHooksEnabled, iretHookMask, iretHookActive,
the PIC wire map, anomalous_array assignments and the scan-set tables.
Initialization sets enabled to TRUE. The old stream stored 1, contrary
to the initial zero assumption. The flag has no runtime consumer.
The mask starts at zero and its control is a no-op. All three old
snapshots contained 1 and 0 respectively. The active mask still gates
interrupt delivery and stays on the wire. Capture no longer selects
slot 126 through a zero-length alias. Num Lock and both shifts use
127–129 directly. IRQ tests capture and restore all three.

Checked byte-exact SCP9 decode/re-encode before offline conversion.
All keyboard indexes were -1. The new SCPA codec rejects SCP9 at byte
four. The first focused run caught the stale version assertion. The
fixture now explicitly rejects its predecessor. In each image only the
tag, device length (617638 to 617632) and six bytes at device offset
1082 changed. Core, media and entry match. New images round-tripped
byte for byte and restored to a reset machine with overlay media,
without advancing guest execution. Only the new codec ships.

#### Continuation controls

[Per-site timings](../etc/evidence/softpc/m9-t102-s3-continuations.tsv)
cover 17 transfers in 12 rules. Source IDs refer to S9 U0. Render the
current units and, in scratch only, gate each local jump against the
corresponding last two XP lines (call and return). Retain stride 7 in
all five mixed sites. A volatile bitmap records actual visits. Select
one XP edge at a time, keeping nested edges local. Both alternatives
share the same dispatcher within each executable. A uses normal release
alignment, B reverses the source condition and requests function/label
alignment of 64/16. Both instrumented layouts are diagnostic.

Use the chain2-rule fixture after BIOS initialization and normal checks.
Input bits 0 and 1 subtract one from destination 0x101 and source 0x701.
Bit 2 supplies r5. Use a centered RAM buffer for RAM moves and read
output, 0xab for the scalar byte. Seed 8192 plane bytes and reset dirty
counters per batch. Time with fenced RDTSC, alternating order and
discarding two pairs. Count four uses 25 pairs of 160000 calls, count
one uses 41 pairs of 120000. S_2661 is scalar in both. Compare hashes of
plane and output bytes combined with dirty total and extrema. All paired
checks matched. Positive percentages are median additional ticks for XP.

All 34 short-case medians favored local jumps (2.07%–16.76%).
For count four, 32 of 34 did. S_2102 site 47 and S_2635 site 11
each reversed sign in one layout. Small individual differences are
noisy. S_2661 was slower with re-entry in all four runs (6.34%–8.21%).
Retain the uniform local transfers. These measurements support avoiding
extra dispatcher calls in short operations. They do not quantify machine
throughput or establish an independent functional defect at every site.
No template or renderer changes.

#### Delivery

Full cached x86 build and unchanged repeat passed. The stale EXE
failed timestamp verification as expected. Published the matching
x86 executable and converted images to the repository package and
the supplied Windows 95 package. Both INIs unchanged. Passed all
12 focused controls, 182 units and 16 checks. No full integration run.

| Artifact | SHA-256 |
| --- | --- |
| Both softpc32.exe copies | `a1c6b2687b0ab262ab725027d1d5ef0724bf3c4a0c27072bf7beb72e8991f847` |
| Packaged snapshot | `cfb4e19a6470b6c6f4a8e1f6a379201ac353867c7f5b73bc1962eb13dacdb38b` |
| Windows 95 snapshot | `789f45c87b9bd91722625bcbb7d9cce79910e69c3f74e00609ebc16a0c64090a` |
| Windows 95 snapshot.1 | `15cdd5f930bbcee5e9df3a0bae1a996ce0d21f8303049147e19ee52a1a1ae7f7` |

### S3 P2 remaining host points

At f2293537 review the six outstanding S2 host probes by S9 U0.
For nt_vga 2, 4 and 7 trace production register paths independently
of direct painter fixtures. For nt_sbmid 15 and 30 distinguish buffer
and device ownership from accidental diff alignment. Check the original
subject of nt_sbdsp 28. Record a decision for each and recompute XP
differences for any source change. No changes to reference trees.

#### VGA scanout evidence

At f2293537, instrument the x86 release vga-frame fixture in scratch.
Reset the machine, select BIOS mode 13h, program the sequencer and CRTC
through ports, and let host timer events call the selected update routine.
Record source and destination clipping separately. No guest instructions
or direct painter calls enter these observations.

| S9 U0 | Observed production dispatch | Decision |
| --- | --- | --- |
| nt_vga 2 | A 1280 by 768 surface requested 640 by 384 source pixels at start 65535. All 384 rows survived. | Restore after the partial-update and boundary controls below. |
| nt_vga 4 | Dirty records reached offsets 131056 and 131071 with widths 16 and 1 already. The full-frame reduction from 320 to 80 came from destination width. | Restore after bank and chain-transition controls below. |
| nt_vga 5 | With start 65335 and stride 332 the medium painter reduced 200 source rows to 198 before doubling to 396. | Independent evidence for the source height limit. |
| nt_vga 7 | With V7 sequential addressing, start 65535, stride 200 and 80 groups per row, the high painter reduced 400 rows to 328. The zero-start control at stride 160 kept 400. | Retain the height limit. |

For a stable 256-colour mode set through the VGA ports, the byte-wide
horizontal display count is halved and recalc_screen_params multiplies
by at most eight. Thus the ordinary full-frame painter advances at most
1016 bytes per row. With a 16-bit start and at most 384 visible source
rows, the exclusive end is at most 455679 of 524288 bytes. This also
covers full split segments starting at zero. Dirty records calculate
their own origins from CRTC pitch, so the same start bound cannot be
assumed for them. For point 4, paint_wrapped_split explicitly divides
each row at the display bank boundary. Ordinary merged records cap the
right edge at bytes per line, which alone gives no proof about the
remaining plane width. Neither point changed the visible rectangle in
the following matrix.

#### VGA redraw comparison

Use both chain 4 and unchained (sequencer register 4 set to 6), CRTC
offsets 40, 41 and 42, starts 16, 17, 8192, 54000 and 56000, and either
the default line compare or a split at scanline 200. Confirm ordinary,
split, wrapped and wrapped split dispatch through update_alg.calc_update.
After the initial refresh, write eight bytes on each of three rows via
c_sas_store at A0000h plus start plus row times get_offset_per_line(),
using values 31h, 32h and 33h. After timer delivery copy the 640 by 400
indexed pixels, request screen_refresh_required(), tick again and compare
every pixel. All 60 cases changed pixels during the incremental update.

| Configuration | Different incremental and full frames |
| --- | --- |
| Current medium painter | 0 of 30 |
| Current ordinary painter | 16 of 30 |
| Ordinary scratch control using CRTC pitch for the positive stride check, height limit and row advance | 4 of 30, all wrapped without split |
| Same control with paint_records passing cur_start in source pixels for these ordinary painter trials | 0 of 30 |

At start 16 and offset 41, the ordinary painter advances 320 bytes
while the dirty rows are 328 bytes apart. The full repaint places the
second and third colours at host columns 16 and 32. The partial repaint
omits them. The pitch control places both at column zero. XP also advances
by bytes per line. The wrapped path uses the shared EGA conversion
cur_start shifted left three bits. The second control isolates that
conversion only for these trials. Other painters require their own units.
Frame agreement alone cannot establish hardware fidelity. Track the
separate rendering issue in the [review ledger](../states/TODO.md).

#### P2 joint review and reductions

The owner admitted all pending source and documentation changes together for
large-five delivery. Review the three source files and five documentation
files; include the updated mirror identity manifest and VGA test correction. README and Goal clarify
the existing product boundary. Current records this admission. TODO preserves
the independently reproduced pitch/partial-update issue without silently
claiming its repair. No ring-buffer or initialization-wrapper prototype ships.

For VGA #2, let B be bytes_per_line and O the CRTC pitch. For an in-range
viewport and B <= O, the last dirty-record read is bounded by the viewport
footprint S + H*O. For B > O, it is bounded by S + H*B. The ordinary display
limits S <= 65535, H <= 384 and B <= 1016 give 455679 bytes, below 524288.
For #4, in-plane dirty writes bound the final column by the remaining plane;
merging later rows cannot enlarge that maximum beyond the first row's
remaining extent. Wrapped rows split upstream. The separate height bound
remains. These statements concern supported, in-range layouts, not arbitrary
over-capacity CRTC states or complete hardware fidelity.

The independently reviewed VGA probe records actual painter arguments after
BIOS mode selection, register writes, memory writes and timer dispatch. The
joint #2/#4 candidate passed 224 paired cases; 220 entered a target painter.
Thirty additional pairs cover corrected bank/chain transitions and exact or
near-capacity layouts. Requests match and no invalid extent was reported.
Retain #7: sequential addressing at start 65535, stride 200, width 80 and
400 rows requests endpoint 145415 in a 131072-group plane without that limit.
The current bound reduces height to 328. Retain medium height fix #5 too.

For MIDI #30, restore the XP ToBufferIndex after the short-message increment.
That route has at most three bytes; SysEx returns through its separate bounded
route, and restored parser state validates the short-message length. Thus
modulo 4096 is an identity for valid input. This is source restoration, not
a performance optimization. The separate ring prototype passed focused cases
but added eleven U0 sites, more storage and measured fixture cost; it does not ship.

For MIDI #15, failure cleanup belongs to the actual Compat/Lib output owner.
Restoring InitializeMidi as a status-preserving Compat forwarding entry was
compiled for both CPU profiles and passed the adapted Compat smoke. Across
its three files it saves ten XP diff lines but adds four U0 sites and a
permanent forwarding function. Retain the current direct initialization.
The unrelated RestoreMidiNotes loop is not a reason to keep or restore that
old failure-cleanup call; the old HMidiOut is not the current output owner.

For DSP #28, place SbInitializeDMA at the XP initialization block with the
original assignments and comment shape. Keep the unique standalone startup
call. Remove its redundant snapshot call: dmaGetAdaptor returns the static
adaptor; DMA archive restore mutates that object without reallocating it;
the product uses the fixed VSB_DMA_CHANNEL. Tests selecting other channels
explicitly bind them before use. No DMA algorithm or snapshot format changes.

| Selected-body XP diff | Before U0 +/− U3 | After U0 +/− U3 |
| --- | --- | --- |
| host/src/nt_vga.c | 9 +29/-9 5 | 7 +26/-9 5 |
| host/src/nt_sbmid.c | 34 +234/-385 12 | 33 +234/-384 12 |
| host/src/nt_sbdsp.c | 87 +456/-925 35 | 87 +454/-920 36 |

The fixed XP paired conditional projection excludes #error bodies and counts
all retained text. Three fewer U0 sites and eleven fewer changed lines;
one additional U3 hunk is alignment only. The resulting global baseline is
894 U0, +3528/-3723 (7251 changed lines), 615 U3; 480 paths and 89 differing
paths remain. Production worktree patch: three files, +12/-11. Counts measure
XP differences, not production-code size.

The first full unit run passed 181 of 182 tests. The remaining VGA fixture
directly passed INT_MAX dimensions, outside the producer bounds above; the
ordinary and medium painter arithmetic overflowed after the redundant clamps
were removed. Its tail case also required an ordinary multi-row request past
the final source byte and a medium row crossing the plane boundary. Keep
the real source/host checks and other painters' independent cases. For these
two painters, test destination-edge clipping with a bounded 2-by-2 request,
the ordinary final source row with height one, and the medium final source
column with width one. The medium multi-row height check remains. The full
VGA fixture then passed. No production guards were added to satisfy synthetic
inputs. Repeat the entire delivery qualification after this fixture correction.

#### P2 delivery

The corrected tree passed full cached x86 compilation and the unchanged repeat,
including both supported CPU profiles. The timestamp gate accepted the current
executable and rejected the preceding build. All 182 units and all 15 integration
tests passed without skips, including native MIDI, desktop lifetime and both
package-console modes. Fifteen of sixteen governance checks passed in the
sandbox. The cleanup selftest was blocked only by EPERM while creating its
temporary directory junction; its unmodified unsandboxed rerun passed.

Published identical softpc32.exe files to the repository and supplied Windows 95
packages. SHA-256: `b63669dbd35856ca228b08bcbd02b5d6ad9c3f08c4f5bce47f9e16a70f2d0392`.
Both existing INIs remained byte-identical. No snapshot or guest medium changed.
The four production/test paths have +20/-13 lines; three production paths
account for +12/-11 and the VGA fixture +8/-2. The mirror reduction remains
three U0 sites and eleven lines. All six host questions now have a retained
or restored disposition above. The owner subsequently accepted and
[closed S3](../history/M9-T102-S3-mirror-reductions.md), keeping T102 open.
Completed investigation scratch was removed after promoting its conclusions;
the global build-residue check passed, retaining only the reusable caches.
