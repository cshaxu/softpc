# Remaining XP Mirror Diff Reduction

## Request and boundary

Owner: “好，请你准入S23来撤回这些镜像diff。”
Owner explicitly includes DSP function order: “一起啊！只要是减少镜像diff点位和行数的，都一起做！”
Owner approves correcting the invalid-vector IRQ test: “没错，去做！”

The active contract is in [CURRENT](../states/CURRENT.md). T100 remains open.
Baseline: SoftPC 6eced730; XP SP1 a2f6d7c93aa4f11efc51147566d5961c59a8ef89.
Metric: native Git diff against LF-normalized pinned XP blobs, not mirror source size.
No imports, new notices or licensing claims; existing provenance remains unchanged.

## Finite ledger

Universe: the four guard groups and two definition relocations admitted from the
preceding read-only audit. Coverage unit is one group/definition; completion
requires implementation, XP-relative accounting and focused/full unit proof.

| Item | Proof and retained owner | Status |
| --- | --- | --- |
| Interrupt sentinel | c_main and zfrsrvd filter rejected PIC acknowledgements; INT imm8 and architectural exceptions supply valid vectors. Test actual instruction-loop rejection. | Implemented and verified |
| SAS restore | archive_restore checks buffers; redundant length arguments removed from the private definition/declaration/sole caller; retain current-machine dimension comparison. Capture permits a null-buffer size query and remains unchanged. | Implemented and verified |
| Timer action | Null matches no action and already returns zero, the NONE enum value. | Implemented and verified |
| DSP delay | Transfer size at most 65536, minimum completion rate 3921; conservative delay at most 16715000 microseconds. Keep actual size/rate/event/output validation. | Implemented and verified |
| DmaDataToDsp order | Move unchanged definition after GenerateInterrupt, matching original ordering relative to retained definitions. | Implemented and verified |
| DspProcessBlock order | Move unchanged definition before PrepareHeaders, matching XP. | Implemented and verified |

## XP-relative accounting

Count pinned XP blobs under Source/XPSP1/NT/base/mvdm/softpc.new with CRLF
normalized to LF, using git diff --no-index --numstat and --unified=3 (native
Git default algorithm). Before is 6eced730; after is the S23 source change.
Only the four modified mirror paths are counted; unchanged paths contribute
zero to the reduction. Hunks are a reproducible metric, not semantic bug counts.

| Mirror path | Before + / - / hunks | After + / - / hunks |
| --- | --- | --- |
| base/ccpu386/c_intr.c | 25 / 43 / 10 | 23 / 43 / 9 |
| base/ccpu386/ccpusas4.c | 89 / 60 / 19 | 84 / 60 / 19 |
| base/system/timer.c | 615 / 762 / 64 | 614 / 762 / 64 |
| host/src/nt_sbdsp.c | 543 / 1060 / 33 | 540 / 1058 / 33 |
| Total | 1272 / 1925 / 126 | 1261 / 1923 / 125 |

Result: 11 fewer XP-relative added lines, 2 fewer deleted lines, one fewer
context-3 hunk. Two additional added-line reductions versus the initial guard
estimate come from removing the now-unused SAS restore length parameters.
The two DSP definitions are LF-byte-identical, 43 and 16 lines respectively;
relocation contributes 2 fewer additions and 2 fewer deletions against XP.
Source length is not the acceptance metric.

Changed-path accounting (git diff --numstat 6eced730 -- src test): six production
paths +66/-77, net -11; one test path +4/-10, net -6. Within production, the four
mirror paths are +64/-73 and the two Compat paths +2/-4. Documentation, manifests
and published artifacts are excluded. These implementation statistics do not
replace XP-relative accounting.

## Similar-issue sweep and retained contracts

- rg do_intrupt across src/app-softpc/softpc.new enumerates c_main, zfrsrvd,
  c_xcptn, intx and into. c_main filters -1 before dispatch; zfrsrvd filters the
  same NPX PIC result. INT3/imm8, INTO and architectural exception numbers do
  not supply that sentinel. Keep both production PIC checks. Existing CPU
  profile tests cover -1, 0 and 255 as well as NPX accepted/rejected interrupts
  in both SPC486/SPC386 variants. No second interrupt entry was introduced.
- irq_smoke now asserts register/stack preservation through the actual stale
  CPU request loop. It no longer invokes the dispatcher with an invalid vector.
- rg softpc_ccpu_snapshot_restore_sas across src/test finds one caller,
  archive_restore, and the private declaration/definition. That caller still
  validates archive/buffers; restore still validates both current-machine
  dimensions. Capture's null-buffer query is used at archive.c and retained.
- snapshot_timer_action_id compares concrete function addresses, then returns
  zero; SNAPSHOT_TIMER_ACTION_NONE is zero. No callback mapping changed.
- DspScheduleCompletion has only DspArmCompletion and DspCompleteBlock callers.
  DMA length is bounded by the 65536-byte buffer, restore validates size and
  consumed count, and active rate is 3921..44100. The small Auto adjustment
  does not approach the 32-bit bound. Keep 64-bit intermediate arithmetic,
  event allocation checks, host-progress failures and guest-size validation.
- The finite scope contains no unresolved additional hit. The broader mirror
  audit did not prove all other differences unnecessary; no general assertion
  that all remaining differences are essential is made. Runtime tests cover
  the owner boundary; a brittle static test asserting the text of deletions
  would merely mirror this implementation and is not added.

## Verification and delivery

Both complete Ninja/ccache Release builds passed with the persistent x64 and
x86 trees. Per architecture: 182/182 unit tests and 15/15 repository gates
passed (394 total executions), including IRQ, CPU-profile SPC486/SPC386,
checkpoint, timer queue archive and SB device contracts. No failures or unrun
unit/gate cases. No new integration-suite or manual guest acceptance is claimed.

Commands: cmake --preset ninja-ccache-gcc-<arch>-release; cmake --build --preset
ninja-ccache-tests-<arch>; ctest --test-dir build/.ninja/gcc-<arch>-release -L unit
--output-on-failure -j 8; the same CTest invocation with -R ^checks/ for gates.
Unit suite times: x64 109.92 s, x86 49.76 s; gate suite times: 8.43 s and 7.16 s.

An unchanged-source full cached rebuild refreshed the timestamp-bearing object
on both architectures. The timestamp verifier rejected each old published EXE
as an expected negative control, then accepted both new package EXEs. Compiler
literals: x64 Dec 11 2026 13:48:04; x86 Dec 11 2026 13:48:07. These are literal
artifact metadata, not a separate event timestamp. Publish.cmake deployed the
dual package transactionally and verified SHA-256. Only the EXEs were published;
user INI, snapshots and guest media were preserved. The owner's separate Win95
package received the identical x64 EXE through its existing designated path.

| Artifact | SHA-256 |
| --- | --- |
| softpc32.exe | fa172810c7d8552fc2d8bc97594fade3f2a1b70a1eaa3abc7a7dfe4b79fdf930 |
| softpc64.exe | 70cafdc4873f37871cb666f181b0ca3eb0bc4e9f6093801b5e8aca05b9c2a159 |

Actual-diff self-review confirms the four mirror changes, one private SAS
signature/caller adjustment and IRQ test correction match the admitted scope.
The 476-file mirror hash gate passed. Both moved DSP definitions were compared
byte-for-byte after LF normalization. No shared package or sibling repository
was modified. Task delivery is S23 P1; S23 awaits owner acceptance and T100
remains open. Cleanup retires only this task's joined scratch; independently
owned S19/S21/three-way/Win98 scratch is preserved, so a globally empty disposable
build tree is not claimed.

Implementation preparation encountered a UTF-8 write failure that truncated
CURRENT.md. Read-only comparison established that the worktree was clean before
this session's write and S22 closure was already committed in 6eced730. The file
was restored only after asserting it was still empty and HEAD unchanged, then
the admitted packet was written with UTF-8. No other session's change was lost.

## P2 owner expansion

Owner requests restoration of ccpu386exitthread's XP free(simstack), exact
comment/format and registration removal, removal of post-destruction depth
assertions and any exclusive clear-failure/repeated-destroy tests. Retain the
depth function, real production consumers and valid pre-destruction checks.
Do not modify NTVDM64. If production accesses a destroyed context, stop the
rollback and report that actual chain. Owner then expands scope: “类似情况请你
一并审计和清理干净”; “不局限于这一点，你把所有diff点位拿出来grill一下，看看
是不是防御性编程的结果”.

P2 freezes 2289555f and all 476 manifest paths against the same immutable XP.
Coverage unit is a Git hunk (context 3), with every differing file receiving a
roll-up disposition. Allowed dispositions: unchanged, mechanical ABI/format,
selected-subset exclusion, retained production requirement with reference,
withdrawn unsupported defense, or unresolved requiring production proof.
Generated repeated transforms are grouped by a checked transformation rule,
with semantic residuals reviewed separately. An unresolved entry prevents a
claim that all remaining defenses are necessary; it is not silently accepted.
No test expectation or speculative failure alone establishes product necessity.
Completion requires bounded per-file/family dispositions, per-candidate call
chains, XP-relative accounting and dual small-five delivery. P1 remains intact.

## P2 full-mirror review and decisions

Frozen universe: all 476 manifest files at 2289555f against pinned XP. LF is
normalized, with no whitespace-ignoring option. 258 files match XP; 218 differ,
forming 6,973 context-3 Git hunks. Of these, 4,912 belong to 34 generated
sevid/sinit files; 2,061 are non-generated. The latter screen yields 131
control/failure candidates in 44 files, 235 other semantic hunks and 1,695
hunks without added ordinary C statements. Preprocessor additions were reviewed
separately (33 distinct define/if/elif/undef spellings), not discarded by the
statement screen. A screen match is not a finding of unnecessary defense.

Reproduce with the manifest path set, git show at both frozen revisions, then
git diff --no-index --unified=3 and --numstat on LF-normalized bytes. Hunk IDs
below are one-based within each frozen file; they do not change as cleanup
moves current line numbers. Raw source copies and scripts are task scratch,
not product build inputs or committed fixtures.

### Withdrawn checks and production proof

| Group | Point and production chain | Action / test disposition |
| --- | --- | --- |
| D1 | ntthread ccpu386exitthread: machine executor_thread_leave is consumed only by lifecycle_smoke and bios_access_smoke. Neither continues simulation after leaving; lifecycle alone added a post-destruction query. | Entire exit function equals pinned XP after LF normalization, including the original comment's trailing space and thread-list removal. Remove only lifecycle's post-leave depth assertion. No registered clear-failure-retains-memory or repeated-destroy test exists to delete. |
| D2 | ccpu386UnsimulateOuter: checkpoint, clock failure and dispatch paths first require lifecycle_exit_requested, which requires nonzero original stack depth. The unconditional wait-failure path is reached from CCPU HLT or BIOS keyboard idle through idetect/host_release_timeslice, inside that same simulation frame. | Remove BADID/null/zero-depth diagnostic returns. Preserve the existing outer unwind and original ccpu386Unsimulate behavior. platform_failure exercises failure inside the real CPU loop; no invented invalid-frame test retained. |
| D3 | SAS capture: archive_capture queries dimensions, allocates both buffers, then copies on the single paused executor without any resize or guest execution between calls. | Keep the real null-memory size-query mode; delete duplicate length parameters/checks and the caller's impossible post-copy size-change check. Restore still validates current-machine dimensions. |
| D4 | SbInitializeDMA: production writes SbDmaChannel only from VSB_DMA_CHANNEL, fixed at 1, in VDDInitialize/reinitialization. Restore does not deserialize that configuration. | Remove the invalid-channel guard and failure-only status plumbing; helper returns void. Delete only the artificial channel-4 rejection; preserve real DMA register, direction, channel, wrap, width and ROM assertions. |
| D5 | PIC callback_fn is initialized empty. Only action_interrupt writes a nonempty callback; its only callers are select_int_action, whose add_q_ev_int_action entry has no production or test consumer in this tree. | Remove capture's unsupported callback diagnostic check and its comment. No callback is newly serialized; restore's real file-field checks remain. |
| D6 | PIT capture: timer_init initializes clock/state; assignments in timer.c use the finite state/action maps, copy those states, or restore already validated mappings. No external pointer writer exists. | Remove revalidation of internally owned clock/state/action pointers. Private counter capture returns void; preserve clock sampling, elapsed-time rebasing, external restore validation and all valid capture tests. |
| D7 | Queue capture: device archive measures both queues, resizes backing arrays and immediately captures before any device capture or event dispatch, on the sole executor. Other consumers are bounded valid fixture queues. | Remove capture capacities and duplicate capacity comparison through the one declaration/caller route. Keep restore capacities, callback encoding, allocation failure handling and live-queue replacement validation. Existing queue/checkpoint/DSP tests keep their assertions with the smaller signature. |

ccpu386SimulateDepth remains intact. Production checkpoint, resume and
exit-request consumers remain; tests still check depth before entering, while
executing, and after normal stop before context destruction. The old S22 F13
recommendation to copy TLS hardening to NTVDM64 is explicitly superseded in its
own evidence record. S4's historical P9 admission remains a historical fact,
not current justification. NTVDM64 is not changed or rebuilt.

D4 is reported honestly: Git alignment trades one added line for one deleted
line in nt_sbdsp, so that file's total XP difference does not shrink. Its header
and initialization caller likewise have zero line-count benefit. These are
required signature/caller coherence for removing the proven artificial guard,
not claimed as XP-diff savings. No constant-success branch is introduced to
manipulate the metric.

### Retained families and limits of proof

| Code | Disposition and evidence |
| --- | --- |
| X | Selected-subset exclusions, original conditional frames, #error and #line mappings. These are compile-time subset declarations, not runtime error recovery. Keep per Coding Rules and the existing selected-configuration gates. |
| A | Native pointer/bitfield/declaration/calling ABI and portable arithmetic changes. Includes native GDP carriers, typed pointer returns, x87 widths/page spans, unsigned addresses, correct prototypes and chain addressing. Keep their actual consumer ABI, not imagined nullable inputs. |
| C | CPU instruction, interrupt, debug and lifecycle semantics: EIP taken-target wrapping, CR0.WP TLB invalidation, sticky DR6 versus pending traps, real PIC refusal boundaries, HLT/wake and checkpoint continuation. Production CPU paths and SPC386/SPC486 tests provide the consumer proof; no new graceful-crash behavior. |
| S | Snapshot representation and external restore validation. Restore reads file-supplied lengths/enums/indices/callback IDs; queue restore allocations can actually fail and must not replace the live queue partially. Capture callback encoding identifies representable callbacks rather than pretending unknown callbacks can be restored. D1-D3/D5-D7 remove the proven internal redundancies. Remaining mixed capture checks are separately qualified below. |
| T | Original timing and device behavior: calibrated instruction/time conversions, nonzero timer durations, elapsed-time rebasing, IRQ withdrawal, DMA transfer direction/count/width, guest I/O dispatch. Keep the existing owner and measured S22 calibration correction. |
| V | Guest-controlled display dimensions, pitch/start/plane wrap, split rendering, panning, odd head/tail writes, dirty coverage, palette/cursor and text surface preparation. Register writes in vga_prts/ega_prts/ega_vide feed gfx_updt and nt_* painters. Bounds/clipping serve that rendering contract; allocation failure in text_prepare is real. Compound guards are not all individually proven minimal (see U). |
| H | Host audio/input contracts: actual PCM/MIDI operation results, pause/rebuild transitions, bounded SysEx messages and host scan values. machine/input masks scan to 8 bits, not table length; nt_keycd's 128-entry table boundary therefore remains meaningful. Keep optional volume capability and failure propagation, not silent successful output. |
| G | Generated C-VID: 4,912 hunks grouped by native GDP-slot representation, local storage/continuation changes and guest plane/dirty semantics. Normalized control-flow differences reduce to existing GDP comparisons, 1,062 allocation-to-local-storage sites, continuation dispatch, dirty-mark zero-length handling and odd-tail byte writes. Zero marker length must not dirty a wrapped descending span; odd-tail byte writes prevent writing an extra guest byte. These are not failure diagnostics. Keep accepted S20/S22 storage changes and portable plane behavior. |
| U | Not proven removable: independently minimizing every subcondition in graphics entry guards; queue capture hash-list membership failure; PIT public current-counter range; keyboard capture anomalous-table mapping and held-event clauses. These remain named proof obligations in this active S23 ledger, not assertions that all defenses are necessary. |

For keyboard capture specifically, original put_in_buffer admits up to 63
physical bytes while the serialized FIFO has 48 slots. The capacity check
cannot be removed on the assumption that an internal buffer is automatically
snapshot-sized. The held-event clauses share that line; dropping just those
clauses provides no XP line/hunk reduction. Generated source review is grouped
source analysis, not a new dynamic equivalence proof for every C-VID rule.
Audio rendering and all graphics hardware modes were not manually replayed.

The review's completion claim is enumeration and disposition of this frozen
diff set, plus removal of the seven proven internal-defense groups. It is not
proof that every remaining conditional is minimal. U remains owned by the
open S23 packet; no sibling task or silent deferred acceptance is implied.

### Frozen per-file convergence ledger

All hunks of each differing file are covered by its family disposition below.
Candidate numbers identify every one of the 131 screened control/failure
hunks. Noncandidate hunks retain the X/A framing or their file's functional
family; candidate-bearing files are not assumed wholly defensive. Identical
files have no diff points and are covered by the 258-file equality result.

| Mirror path | Hunks | Candidate IDs | Disposition |
| --- | ---: | --- | --- |
| base/bios/bootstra.c | 5 | - | X/A |
| base/bios/cmos_bis.c | 1 | - | X/A |
| base/bios/equipmnt.c | 1 | - | X/A |
| base/bios/mem_size.c | 1 | - | X/A |
| base/bios/reset.c | 31 | - | X/A |
| base/bios/rom_basc.c | 1 | - | X/A |
| base/bios/slave_bs.c | 2 | - | X/A |
| base/bios/tape_io.c | 15 | 5 | S/T/X |
| base/ccpu386/bound.c | 1 | - | X/A/C |
| base/ccpu386/c-files | 3 | - | X/A/C |
| base/ccpu386/c_bsic.c | 3 | - | X/A/C |
| base/ccpu386/c_bsic.h | 1 | - | X/A/C |
| base/ccpu386/c_debug.c | 4 | 2 | C/A/S |
| base/ccpu386/c_debug.h | 1 | - | X/A/C |
| base/ccpu386/c_intr.c | 9 | - | X/A/C |
| base/ccpu386/c_main.c | 72 | 4, 7, 10, 14, 54, 56, 58, 59, 60, 62, 67, 70, 71 | C/A/S |
| base/ccpu386/c_main.h | 3 | - | X/A/C |
| base/ccpu386/c_mem.h | 2 | - | X/A/C |
| base/ccpu386/c_oprnd.h | 10 | 1 | C/A/S |
| base/ccpu386/c_page.c | 12 | 5, 6, 7 | C/A/S |
| base/ccpu386/c_page.h | 1 | - | X/A/C |
| base/ccpu386/c_reg.c | 4 | - | X/A/C |
| base/ccpu386/c_reg.h | 1 | - | X/A/C |
| base/ccpu386/c_seg.c | 3 | - | X/A/C |
| base/ccpu386/c_stack.c | 5 | - | X/A/C |
| base/ccpu386/c_stack.h | 2 | - | X/A/C |
| base/ccpu386/c_tlb.c | 11 | 2 | C/A/S |
| base/ccpu386/c_tsksw.c | 5 | - | X/A/C |
| base/ccpu386/c_xcptn.c | 13 | - | X/A/C |
| base/ccpu386/c_xfer.c | 2 | - | X/A/C |
| base/ccpu386/c_xtrn.c | 1 | - | X/A/C |
| base/ccpu386/call.c | 7 | - | X/A/C |
| base/ccpu386/ccpupig.h | 1 | - | X/A/C |
| base/ccpu386/ccpusas4.c | 19 | 3, 7, 11, 12, 13, 14, 15, 16, 17, 18 | D3; C/A/S |
| base/ccpu386/ccpusas4.h | 1 | - | X/A/C |
| base/ccpu386/cpu4gen.h | 2 | - | X/A/C |
| base/ccpu386/fpu.c | 9 | - | X/A/C |
| base/ccpu386/in.c | 1 | - | X/A/C |
| base/ccpu386/into.c | 1 | - | X/A/C |
| base/ccpu386/intx.c | 1 | - | X/A/C |
| base/ccpu386/iret.c | 1 | - | X/A/C |
| base/ccpu386/jmp.c | 3 | - | X/A/C |
| base/ccpu386/lgdt.c | 3 | - | X/A/C |
| base/ccpu386/lidt.c | 2 | - | X/A/C |
| base/ccpu386/lldt.c | 1 | - | X/A/C |
| base/ccpu386/lxs.c | 5 | - | X/A/C |
| base/ccpu386/mov.c | 2 | 2 | C/A/S |
| base/ccpu386/ntstubs.c | 2 | - | X/A/C |
| base/ccpu386/ntthread.c | 4 | 1, 2, 3, 4 | D1/D2; C/A/S |
| base/ccpu386/out.c | 1 | - | X/A/C |
| base/ccpu386/ret.c | 1 | - | X/A/C |
| base/ccpu386/sgdt.c | 2 | - | X/A/C |
| base/ccpu386/shld.c | 1 | - | X/A/C |
| base/ccpu386/shrd.c | 1 | - | X/A/C |
| base/ccpu386/sidt.c | 2 | - | X/A/C |
| base/ccpu386/zfrsrvd.c | 4 | 2, 4 | C/A/S |
| base/comms/com.c | 69 | 69 | S/T/X |
| base/comms/printer.c | 28 | 28 | S/T/X |
| base/comms/printer_.c | 7 | - | X/A |
| base/comms/rs232_io.c | 5 | - | X/A |
| base/cvidc/ev_glue.c | 3 | - | X/A |
| base/cvidc/j_c_lang.h | 1 | - | X/A |
| base/cvidc/sas4gen.h | 1 | - | X/A |
| base/cvidc/sevid000.c | 80 | - | G/A |
| base/cvidc/sevid001.c | 66 | - | G/A |
| base/cvidc/sevid002.c | 171 | - | G/A |
| base/cvidc/sevid003.c | 203 | - | G/A |
| base/cvidc/sevid004.c | 213 | - | G/A |
| base/cvidc/sevid005.c | 149 | - | G/A |
| base/cvidc/sevid006.c | 212 | - | G/A |
| base/cvidc/sevid007.c | 213 | - | G/A |
| base/cvidc/sevid008.c | 174 | - | G/A |
| base/cvidc/sevid009.c | 102 | - | G/A |
| base/cvidc/sevid010.c | 214 | - | G/A |
| base/cvidc/sevid011.c | 150 | - | G/A |
| base/cvidc/sevid012.c | 158 | - | G/A |
| base/cvidc/sevid013.c | 236 | - | G/A |
| base/cvidc/sevid014.c | 224 | - | G/A |
| base/cvidc/sevid015.c | 215 | - | G/A |
| base/cvidc/sevid016.c | 191 | - | G/A |
| base/cvidc/sevid017.c | 128 | - | G/A |
| base/cvidc/sevid018.c | 142 | - | G/A |
| base/cvidc/sevid019.c | 151 | - | G/A |
| base/cvidc/sevid020.c | 125 | - | G/A |
| base/cvidc/sevid021.c | 145 | - | G/A |
| base/cvidc/sevid022.c | 152 | - | G/A |
| base/cvidc/sevid023.c | 90 | - | G/A |
| base/cvidc/sevid024.c | 110 | - | G/A |
| base/cvidc/sevid025.c | 156 | - | G/A |
| base/cvidc/sevid026.c | 135 | - | G/A |
| base/cvidc/sevid027.c | 126 | - | G/A |
| base/cvidc/sevid028.c | 148 | - | G/A |
| base/cvidc/sevid029.c | 130 | - | G/A |
| base/cvidc/sevid030.c | 92 | - | G/A |
| base/cvidc/sinit011.c | 22 | - | G/A |
| base/cvidc/sinit012.c | 34 | - | G/A |
| base/cvidc/sinit013.c | 55 | - | G/A |
| base/cvidc/vglfunc.c | 1 | - | X/A |
| base/disks/diskbios.c | 25 | - | X/A |
| base/disks/fdisk.c | 17 | 17 | S/T/X |
| base/disks/fla.c | 13 | 5, 13 | S/T/X |
| base/disks/floppy.c | 52 | - | X/A |
| base/disks/floppy_i.c | 11 | - | X/A |
| base/disks/gfi.c | 12 | - | X/A |
| base/disks/gfi_mpty.c | 3 | - | X/A |
| base/inc/base_def.h | 3 | - | X/A |
| base/inc/bios.h | 7 | - | X/A |
| base/inc/cga.h | 3 | - | X/A |
| base/inc/cmos.h | 1 | - | X/A |
| base/inc/config.h | 6 | - | X/A |
| base/inc/cpu4.h | 3 | - | X/A |
| base/inc/cpu_vid.h | 2 | - | X/A |
| base/inc/debug.h | 1 | - | X/A |
| base/inc/dma.h | 10 | - | X/A |
| base/inc/dsktrace.h | 2 | - | X/A |
| base/inc/egacpu.h | 6 | - | X/A |
| base/inc/egagraph.h | 5 | - | X/A |
| base/inc/egamode.h | 1 | - | X/A |
| base/inc/egaports.h | 2 | - | X/A |
| base/inc/egaread.h | 1 | - | X/A |
| base/inc/egavideo.h | 3 | - | X/A |
| base/inc/emm.h | 7 | - | X/A |
| base/inc/equip.h | 1 | - | X/A |
| base/inc/error.h | 3 | - | X/A |
| base/inc/floppy.h | 7 | - | X/A |
| base/inc/gendrvr.h | 1 | - | X/A |
| base/inc/gfi.h | 1 | - | X/A |
| base/inc/gfx_upd.h | 9 | - | X/A |
| base/inc/gispsvga.h | 1 | - | X/A |
| base/inc/gmi.h | 2 | - | X/A |
| base/inc/gvi.h | 9 | - | X/A |
| base/inc/host.h | 3 | - | X/A |
| base/inc/host_com.h | 3 | - | X/A |
| base/inc/host_lpt.h | 3 | - | X/A |
| base/inc/host_sas.h | 1 | - | X/A |
| base/inc/hunter.h | 1 | - | X/A |
| base/inc/ica.h | 7 | - | X/A |
| base/inc/idetect.h | 1 | - | X/A |
| base/inc/ios.h | 7 | - | X/A |
| base/inc/keyba.h | 1 | - | X/A |
| base/inc/mouse.h | 2 | - | X/A |
| base/inc/mouse_io.h | 7 | - | X/A |
| base/inc/ppi.h | 1 | - | X/A |
| base/inc/printer.h | 2 | - | X/A |
| base/inc/quick_ev.h | 3 | - | D7; X/A |
| base/inc/rs232.h | 14 | - | X/A |
| base/inc/sas.h | 16 | - | X/A |
| base/inc/sndblst.h | 2 | - | X/A |
| base/inc/suplib.h | 1 | - | X/A |
| base/inc/tape_io.h | 2 | - | X/A |
| base/inc/timer.h | 4 | - | X/A |
| base/inc/timeval.h | 1 | - | X/A |
| base/inc/trace.h | 2 | - | X/A |
| base/inc/vgaports.h | 30 | 11, 26, 27 | S/T/X |
| base/inc/video.h | 9 | - | X/A |
| base/inc/xt.h | 4 | - | X/A |
| base/inc/yoda.h | 1 | - | X/A |
| base/keymouse/keyba.c | 77 | 67 | S/T/X/U |
| base/keymouse/keybd_io.c | 22 | - | X/A |
| base/keymouse/mouse.c | 16 | 4 | S/T/X |
| base/keymouse/ppi.c | 9 | 9 | S/T/X |
| base/support/ios.c | 22 | - | X/A |
| base/support/time_day.c | 19 | - | X/A |
| base/system/at_dma.c | 35 | 7, 8, 27, 35 | S/T/X |
| base/system/cmos.c | 25 | 25 | S/T/X |
| base/system/dummy_nt.c | 1 | - | X/A |
| base/system/ica.c | 53 | 34, 53 | D5; S/T/X |
| base/system/idetect.c | 12 | - | X/A |
| base/system/illegalp.c | 7 | - | X/A |
| base/system/quick_ev.c | 39 | 26, 27, 30, 31, 33, 34, 35, 38 | D7; S/T/X/U |
| base/system/rom.c | 22 | - | X/A |
| base/system/timer.c | 64 | 43, 44, 47, 48, 64 | D6; S/T/X/U |
| base/system/timestrb.c | 4 | - | X/A |
| base/system/unexp_nt.c | 2 | - | X/A |
| base/video/cga.c | 20 | - | V/A/X |
| base/video/ega_dmmy.c | 1 | - | V/A/X |
| base/video/ega_mode.c | 4 | - | V/A/X |
| base/video/ega_prts.c | 48 | 16 | V/A/X |
| base/video/ega_read.c | 26 | - | V/A/X |
| base/video/ega_vide.c | 64 | 15 | V/A/X |
| base/video/ega_writ.c | 17 | 14 | V/A/X |
| base/video/egawrtm0.c | 17 | - | V/A/X |
| base/video/egwrtm12.c | 20 | 11 | V/A/X |
| base/video/gfx_updt.c | 138 | 8, 9, 14, 36, 56, 57, 65, 78, 137 | V/A/X/U |
| base/video/gvi.c | 11 | - | V/A/X |
| base/video/v7_ports.c | 14 | 11 | V/A/X |
| base/video/v7_video.c | 15 | 10 | V/A/X |
| base/video/vga_mode.c | 26 | 22, 23 | V/A/X |
| base/video/vga_prts.c | 71 | 6, 30, 57, 60, 61, 71 | V/A/X |
| base/video/vga_vide.c | 25 | - | V/A/X |
| base/video/video.c | 74 | 33, 40 | V/A/X |
| base/video/video_io.c | 3 | - | V/A/X |
| host/inc/cfpu_def.h | 4 | - | X/A |
| host/inc/error.h | 3 | - | X/A |
| host/inc/host_cpu.h | 9 | - | X/A |
| host/inc/host_def.h | 4 | - | X/A |
| host/inc/host_hfx.h | 1 | - | X/A |
| host/inc/host_inc.h | 1 | - | X/A |
| host/inc/host_rrr.h | 1 | - | X/A |
| host/inc/insignia.h | 4 | - | X/A |
| host/inc/nt_cga.h | 1 | - | V/A/X |
| host/inc/nt_event.h | 2 | - | X/A |
| host/inc/nt_fulsc.h | 6 | - | X/A |
| host/inc/nt_graph.h | 7 | - | V/A/X |
| host/inc/nt_sb.h | 4 | - | D4; H/S/A |
| host/inc/nt_uis.h | 2 | - | X/A |
| host/src/nt_cga.c | 18 | 9 | V/A/X/U |
| host/src/nt_ega.c | 13 | 7, 9, 11 | V/A/X/U |
| host/src/nt_graph.c | 67 | 38, 45 | V/A/X |
| host/src/nt_keycd.c | 9 | 8 | H/X |
| host/src/nt_munge.c | 5 | 2 | V/A/X |
| host/src/nt_sb.c | 16 | 3, 4, 5, 10 | D4; H/S/A |
| host/src/nt_sbdsp.c | 33 | 8, 11, 16, 25, 26, 28, 29, 31, 33 | D4; H/S/A |
| host/src/nt_sbfm.c | 7 | 2 | H/S/A |
| host/src/nt_sbmid.c | 12 | 4, 5, 6, 7, 8, 9, 11 | H/S/A |
| host/src/nt_sbmxr.c | 5 | 2, 5 | H/S/A |
| host/src/nt_sound.c | 18 | - | X/A |
| host/src/nt_vga.c | 10 | 2, 3, 5, 6, 7, 8, 9 | V/A/X/U |

P2 residual U entries above are resolved by the P3 decisions below; they are
not an outstanding work queue after P3 verification.

### P2 XP-relative accounting

| Mirror path | Before + / - / hunks | After + / - / hunks |
| --- | --- | --- |
| base/ccpu386/ccpusas4.c | 84 / 60 / 19 | 80 / 60 / 19 |
| base/ccpu386/ntthread.c | 36 / 3 / 4 | 21 / 2 / 3 |
| base/inc/quick_ev.h | 41 / 1 / 3 | 41 / 1 / 3 |
| base/system/ica.c | 296 / 528 / 53 | 291 / 528 / 53 |
| base/system/quick_ev.c | 383 / 179 / 39 | 377 / 179 / 39 |
| base/system/timer.c | 614 / 762 / 64 | 601 / 762 / 64 |
| host/inc/nt_sb.h | 27 / 20 / 4 | 27 / 20 / 4 |
| host/src/nt_sb.c | 147 / 381 / 16 | 147 / 381 / 16 |
| host/src/nt_sbdsp.c | 540 / 1058 / 33 | 539 / 1059 / 33 |

Changed mirror total: +2168/-2992/235 hunks -> +2124/-2992/234 hunks.
Net reduction: 44 XP-added lines and one context-3 hunk; deleted-line total
unchanged. This is raw XP comparison, not source-size accounting.

### P2 verification, review and delivery

Final frozen-source full cached Ninja/ccache Release builds passed on x64 and
x86. Each passed 182/182 unit tests and 15/15 required gates: 394 final test
executions. Unit times were 50.00 s and 48.90 s; gate times 8.49 s and 7.62 s.
Lifecycle, BIOS access, checkpoint, queue archive, platform failure, IRQ, PIT
and all SB device-contract cases are included. Integration suites and manual
guest acceptance were not run for this small-five delivery.

Preparation had two failed runs, neither published or counted as final proof.
First, editing the queue signature while the initial build was in flight left
x86 test objects using the new call shape with the old queue object: SB command
and checkpoint failed. The build log contained the new test objects but no
quick_ev object rebuild. A fixed-source rebuild resolved those failures.
Second, the queue fixture directly invoked its private capture helper at three
sites missed by the public-API search. GDB identified the old capacity value 2
being used as the new count pointer. All three calls were migrated without
removing the valid hash assertions; the next complete dual run passed. No
production fallback or guard was reintroduced to mask either preparation error.

After the final suites, an unchanged-source complete cached rebuild refreshed
both product timestamp objects. The old published EXEs failed the freshness
verifier as expected; the new artifacts passed. Literal compiler timestamps:
x64 Dec 11 2026 14:12:07; x86 Dec 11 2026 14:12:11. Transactional dual publication
verified SHA-256, and the owner's designated Win95 package received exactly
the published x64 EXE. No INI, guest media or snapshot was changed.

| Artifact | SHA-256 |
| --- | --- |
| softpc32.exe | f73356f78aaae4175c571470b668e8b80f21a41c092b0ad9870d1ca3c9b44920 |
| softpc64.exe | 5a0c52b9c288dd1c06bb538a8ac1a8f9e144f6d6b9dc4eef8ec23a3cfb4433ff |

Changed-path accounting (git diff --numstat 2289555f -- src test): 12 production
paths +21/-70, net -49; four test paths +15/-18, net -3. Nine production paths
are mirror files; three are their existing private Compat declarations/callers.
No new route, state, framework or shared-component change. The XP-relative
44-line/one-hunk reduction above is the primary result, not these source totals.

Actual-diff review checked every edited call/declaration, all exclusive test
removals, unchanged restore boundaries and exact XP exit-function equivalence.
The manifest verifies all 476 current bodies. Default diff --check flags only
the original trailing space in XP's free(simstack) comment, deliberately kept
as requested. With blank-at-eol disabled for this check, no whitespace issue
remains; repository rules/configuration were not changed to suppress it.

S23 P2 is an independent implementation delivery; the whole-mirror screening
is complete but U remains explicitly unresolved in this open S23 ledger.
Neither S23 nor T100 is owner-closed. No claim of all remaining defenses being
necessary is made. Only joined S23 scratch is retired after promoting this
record; other sessions' build directories and worktree files remain untouched.

## P3 completion of the four residual groups

Owner directs continuation and sets the active goal: audit and withdraw all
XP-relative mirror differences caused by unsupported defensive programming.
Baseline 751c57be. The finite continuation universe is every U subcondition
listed by P2: queue membership; PIT capture current-counter range; keyboard
capture mapping/held count; and graphics/text entry conditions. No new mirror
feature or fallback is admitted. P3 gives each a final source-backed decision,
with the owner still controlling S/T closure.

| Residual | Production proof | Disposition |
| --- | --- | --- |
| Queue membership | add_event inserts the same allocated node into the hash and ordered lists; dispatch_event unlinks both before invoking the callback; delete_event unlinks both before reuse; initialization clears both; restore constructs hash links only into its node array after validating indices. All run on the sole executor. | Delete capture's ptr==NULL failure branch. Delete only the test's orphan-node injection and its two rejection assertions; retain valid hash-chain capture, calibration and external archive validation tests. |
| PIT current counter | timer_init connects port 43h as write-only. Read ports are counters 0..2. SWTMR_outb sends control-port writes to controlWordReg; its read-back command handles counters individually and normal select excludes 3. timer_post initializes the current pointer; timer_gate and other setters use existing counters. Restore already checks the serialized index. | Delete capture's null-state/current-pointer range check; keep file-input restore validation and all valid PIT tests. |
| Keyboard mapping/count | All active anomalous_array assignments select break_arrays; restore validates the index and matching size before installing the table entry. held_event_count is reset, bounded on insertion, or restored from a validated count. | Delete active-map rejection and repeated held-count clauses. Remove the test-only unregistered pointer injection and its unused declarations. Keep FIFO capacity: physical ring capacity 64 exceeds archive's 48 slots; keep file-input restore checks. |
| Text entry | EGA/CGA mode selection installs allocated screen buffers before painting; text dirty producers pass one row or positive dirty spans, and cursor erasure passes 2 bytes/1 row. text_prepare already owns zero dimensions, capacity and allocation failure. | Delete the source-null/empty-call guard and duplicate dimension clauses. Remove only the synthetic height-zero text-call requirement. Keep text_prepare result and negative coordinates: cursor offset -1 can give x=-1/y=0 under C division, so an off-origin erasure is a real caller case. |
| Graphics negative coordinates/offset | search_video_copy clamps the first dirty byte to zero; paint_records reconstructs source offsets from bounded video-copy offsets plus residue, and emits nonnegative dirty columns/lines. Full, split and wrap producers use register-derived starts, nonnegative row counts/positions and modulo remainders; graphics does not use text cursor-erasure coordinates. | Delete negative x/y/offset clauses from seven selected painters; remove the three synthetic negative-position calls per painter. Keep the existing positive-region, empty-region and clipping assertions. These clause removals have zero XP line/hunk savings and are not reported as such. |
| Graphics empty rectangles | ega_wrap_graph_update directly calls the painter with ht1=(plane_limit-start)/pitch: start=limit-1 and pitch=80 yields height 0. It also emits a width-zero wrap fragment when left_over==0. Split producers may emit screen_split==0. | Retain width/height <=0. The original do/while painters cannot consume an empty rectangle. This is a production region contract, not merely a synthetic invalid call. |
| Graphics destination/source clipping | Guest CRTC dimensions/start/pitch feed painters. Original wrap and sparse dirty routes can end at the last plane byte; shifted/extended geometry can partially overlap the current DIB. EGA byte painters emit eight pixels at once, so clipping a final partial group can produce width 0. | Retain actual surface/plane upper bounds, positive pitch before the added row-span division, destination/source span clipping and post-clipping empty-width check. Retain pixel/plane coverage and dirty-alignment tests. Original XP ScreenBufHandle checks are unchanged and are not local defensive diffs. |
| gfx_updt text geometry | vga_frame_smoke.verify_text_geometry_capacity programs real CRTC/extension ports for 25/400/768/769 rows, large pitch, start 40000 and mismatched visible width; it invokes ega_text_update through those computed values. Snapshot restore likewise validates external controller/memory dimensions. | Retain plane-span and dirty-array geometry boundaries. These protect actual guest-programmable geometry; they are not revalidation of an impossible internal pointer. |

The existing verify_ega_dirty_alignment matrix covers real full/sparse update
producers, residues 0..3, pitch 80..96, bank/scale/panning and split/wrap routes,
comparing final pixels with an independent row/address oracle. Existing text
geometry tests use actual register writes. Together with the source call-chain
proof these support retained functional checks; tests that only manufacture
invalid internal states have been removed. No alternative error handling is
introduced. P3 resolves the four U groups rather than moving them to another
queue or claiming every check in the program should be deleted.

### P3 XP-relative accounting

| Mirror path | Before + / - / hunks | After + / - / hunks |
| --- | --- | --- |
| base/keymouse/keyba.c | 391 / 1195 / 77 | 390 / 1195 / 77 |
| base/system/quick_ev.c | 377 / 179 / 39 | 375 / 179 / 39 |
| base/system/timer.c | 601 / 762 / 64 | 600 / 762 / 64 |
| host/src/nt_cga.c | 72 / 2339 / 18 | 69 / 2339 / 18 |
| host/src/nt_ega.c | 46 / 528 / 13 | 46 / 528 / 13 |
| host/src/nt_vga.c | 42 / 568 / 10 | 42 / 568 / 10 |

Total for the six changed mirror files: +1529/-5571/221 hunks becomes
+1522/-5571/221 hunks. Seven fewer XP-added lines; no change to XP-deleted lines
or context-3 hunk count. Clause-only pruning is deliberately not counted as
line/hunk savings. Six production paths +16/-23 (net -7); three test paths
+2/-24 (net -22), excluding documentation and artifacts. No non-mirror
production code or private signature changed in P3.

### P3 verification and delivery

Both complete cached Ninja/ccache Release builds pass. Each architecture passes
182/182 unit tests and 15/15 required gates, 394 total final executions with no
failed or skipped unit/gate cases. x64 unit/gate times: 121.10/8.91 s; x86:
49.51/8.20 s. Coverage includes original DIB/text geometry and full/sparse
pixel oracles, queue archive/calibration, PIT, keyboard checkpoint/archive,
CPU lifecycle and SB contracts. No new integration-suite or manual guest
acceptance is claimed for the small-five delivery.

An unchanged-source complete cached rebuild refreshes both timestamp-bearing
objects. The old published EXEs are rejected as negative freshness controls;
new package EXEs pass with compiler literals x64 Dec 11 2026 14:26:22 and x86
Dec 11 2026 14:26:26. Transactional dual publication verifies SHA-256; the
owner's designated Win95 package receives the identical x64 EXE. Only executable
files are published: no INI, disk image or snapshot mutation.

| Artifact | SHA-256 |
| --- | --- |
| softpc32.exe | 017c862a4fa61c578e27101ca7829ae87b226dacab66539f3ac03ee5b2fdd756 |
| softpc64.exe | e9384c9389cde9a3af706050f673efa538d486f762c72811b76c570e8d5f8708 |

Actual-change review confirms only the six admitted mirror files, three test
files, provenance/packet/evidence and two EXEs change. No shared or sibling
repository code is modified. All 476 mirror hashes verify, documentation
validation and diff --check pass. P3 introduces no replacement state, handler,
framework or second path. Original XP checks and legitimate guest/input
boundaries remain distinguishable from the withdrawn local defenses.

The frozen all-mirror audit and all four U groups now have final dispositions;
no unsupported-defense candidate remains pending in this admitted ledger.
This is not a claim of formal behavioral equivalence for every guest program
or permission to remove functional clipping/serialization validation. S23 P3
is an independent implementation delivery; S23 awaits owner acceptance and
T100 remains open. S23 scratch is retired after joining owned jobs and recording
these results; other sessions' build children are preserved.

Across S23 P1/P2/P3, XP-added lines decrease by 62 and XP-deleted lines by 2,
for 64 fewer difference lines and two fewer context-3 hunks. The unchanged
source-size preference is not used as the acceptance metric.
