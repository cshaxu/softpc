# Remaining XP Mirror Diff Reduction

## Request and boundary

Owner: “好，请你准入S23来撤回这些镜像diff。”
Owner explicitly includes DSP function order: “一起啊！只要是减少镜像diff点位和行数的，都一起做！”
Owner approves correcting the invalid-vector IRQ test: “没错，去做！”

Owner closed this record at P58. See the [completion audit](M9-T100-completion-audit.md).
Baseline: SoftPC 6eced730; XP SP1 a2f6d7c93aa4f11efc51147566d5961c59a8ef89.
Metric: native Git diff against LF-normalized pinned XP blobs, not mirror source size.
No imports, new notices or licensing claims; existing provenance remains unchanged.

## Owner expansion: all differences

Owner: “除了防御性编程引起的点位，所有diff如果没有必须保留的过硬证据的，也可以一起审计删除干净。”
The revised [active packet](../states/CURRENT.md) extends the ongoing audit to
all current XP-relative differences, not only defensive additions. Existing
historical batch ledgers remain historical; the current inventory remains the
full coverage universe. A retained difference needs concrete production callers,
state sources, build constraints or an exhaustive mechanical proof. Prior
presence, a test added for the difference, and hypothetical usefulness do not
supply that proof. Investigate unresolved members rather than silently accepting
them or deleting unknown behavior without tracing its dependencies. Withdraw
unnecessary differences and their exclusive tests; preserve independently valid
tests. This expansion does not claim any additional completed audit coverage.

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

This historical P2 screening groups hunks by file family below; it does not
prove every retained hunk necessary. Use the current inventory at the end of
this proposal for live counts, and the point-level proofs for dispositions.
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

P3 gives dispositions for the four screened U groups. The earlier assertion
that the frozen all-mirror audit had no pending candidates was too broad:
file-family classification did not prove every retained condition necessary.
The whole-mirror point-by-point audit remains incomplete and active.
This is not a claim of formal behavioral equivalence for every guest program
or permission to remove functional clipping/serialization validation. S23 P3
is an independent implementation delivery; S23 continues with the broader audit
and T100 remains open. P3 scratch is retired after joining owned jobs and recording
these results; other sessions' build children are preserved.

Across S23 P1/P2/P3, XP-added lines decrease by 62 and XP-deleted lines by 2,
for 64 fewer difference lines and two fewer context-3 hunks. The unchanged
source-size preference is not used as the acceptance metric.

## P4 point-level continuation

Owner resets the goal after rejecting the whole-mirror completion claim.
Baseline 6249f72c; all 476 manifest paths remain in scope, including generated
code and each operand of compound conditions. Earlier deliveries stay intact.
The coverage unit is an XP-relative context-3 hunk, refined into individual
semantic conditions when a hunk contains more than one decision. Mechanical
changes may share one proof only when every member is checked against that
exact transformation. File categories and passing tests are not proof.

Permitted final dispositions are withdrawal with production-contract proof,
retention with concrete production callers/state writers, or exact mechanical
transformation with exhaustive membership evidence. Unresolved is an explicit
intermediate state, never completion. Capture callback mappings, archive
boundaries, generated transforms and composite painter checks are reopened
where the previous ledger lacks that evidence. P4 currently has no production
changes or new build/test/publication claim.

### P4 frozen coverage and first point-level findings

Frozen at 6249f72c, with LF-normalized text and unchanged binary bytes against
pinned XP: 476 paths, 258 identical, 218 differing, 6,972 context-3 hunks.
Of these, 4,912 belong to the 34 sevid/sinit generated files and 2,060 to the
other files. Each hunk has a stable baseline ID `relative/path#ordinal`.
All current manifest hashes were checked after the manifest's LF normalization.
The scratch inventory stores each complete hunk and starts every member as
unresolved; previous family labels are not automatically promoted to proof.
Reproduce with pinned `git cat-file --batch`, normalized directory exports,
and `git -c core.autocrlf=false diff --no-index --unified=3`.

The following are audit decisions, not implemented or newly tested changes.
References name current baseline production definitions and their callers.

| Point | Concrete source evidence | Decision / outstanding implementation |
| --- | --- | --- |
| `base/disks/fla.c#13`, encoder `callback_id == NULL` | `compat/devices/archive.c:encode_callback` is its only production caller; its only producer is `quick_ev.c:snapshot_capture_list`, passing `&entries[i].callback_id` after archive measure/resize. | Withdraw this operand. Callback mismatch is a separate, necessary dispatch decision. No XP line saving from operand removal alone. |
| `base/disks/fdisk.c#17`, restore `state == NULL` | `softpc_device_archive_restore` first rejects null archive, then passes `&archive->hdd`; no other production consumer exists. | Withdraw pointer check; separately audit serialized-value checks. |
| `base/keymouse/keyba.c#67`, restore `state == NULL` | Same production archive entry passes `&archive->keyboard`; direct IRQ/checkpoint test calls pass actual local structures. | Withdraw pointer check, without deleting FIFO/table-index validation by association. |
| `base/keymouse/ppi.c#9`, restore `state == NULL` | Same archive entry passes `&archive->ppi`. | Withdraw pointer check; gate-state value is a distinct serialized field. |
| `base/system/cmos.c#25`, restore `state == NULL` | Same archive entry passes `&archive->cmos`. | Withdraw pointer check; selected-index and time conversion need separate dispositions. |
| `base/system/timer.c#64`, public restore `state == NULL` | Same archive entry passes `&archive->pit`. | Withdraw only public argument check. Private `snapshot_restore_timer_counter` has a different local named state: a decoded function pointer. It must not be removed by spelling-based replacement. |
| `base/video/vga_prts.c`, capture/restore argument-null operands | The only production calls are archive capture/restore with `&archive->video_controller`, after their archive-null rejection. | Withdraw these two argument-null operands. `EGA_CPU.globals` initialization and serialized DAC range remain separate unresolved conditions. |
| `base/disks/fdisk.c#17`, capture selected-drive sentinel -2 | Static pseldrv starts null; fdisk_outb assigns only null, drives, or &drives[1]; restore validates -1..1 then assigns null or &drives[index]. No address escapes or other assignments occur. | The second pointer comparison, -2 sentinel and capture rejection have no production state source. Simplify to null/-1 and the two known drives. |
| `base/disks/fdisk.c#17`, capture active-command rejection | Static activecmd starts null. fdisk_outb assigns diagnose/setparams/bad or dispatch[cmd]. All 16 dispatch entries belong to snapshot_active_commands. Restore installs only that table's decoded entry. | Capture's unknown-command rejection is unsupported. Preserve actual pointer-to-ID mapping; do not replace it with another failure framework. Restore's signed-ID checks are a separate external-input boundary. |
| `base/system/quick_ev.c#26`, capture encoder failure | add_event writes func from the three queue add APIs; restore writes only decode_callback results after rejecting unknown IDs. The registration/map inventory below covers every production add call. | No current production unknown callback is identified. Remove capture rejection/propagation after checking the complete signature/caller/test migration, not the component routing comparisons. |

Queue callback inventory from all `src/` references (including references
without an opening parenthesis, to find address-taking): timer_no_longer_too_soon
and timer_multiple_ints (timer.c); rtc_periodic_event, rtc_alarm and
sync_rtc_to_host_time (cmos.c); fla_int_call_back (fla.c); fdisk_pause and
disk_int_call_back (fdisk.c); do_int and allowRefill (keyba.c); recv_char and
do_wait_on_send (com.c); lpr_state_out_event and lpr_state_outa_event
(printer.c); DspCompleteBlock (nt_sbdsp.c); softpc_eoi_release (compat/eoi.c).
These 16 callbacks are all represented in the nine component encoders and
decoders called by archive.c. select_int_action is additionally registered
inside add_q_ev_int_action, but that API has no production caller or
address-taking reference; it is not an extra live callback source. Queue
nodes receive func only through add_event or validated snapshot_restore_list.

The nine component encoder mismatch returns are retained **as routing**, not
as generic error hardening: archive.c invokes encoders in OR order, so an HDD
callback really passes through timer, CMOS and FDC nonmatches before HDD
matches. Removing those nonmatches would serialize the wrong device ID.
The aggregate capture-failure result has a different role and is audited
separately above. Restore decoders consume IDs read by device_archive_read;
file IDs cannot be treated like the finite live function-pointer set.

Current source/test changes: none. Documentation governance and diff whitespace
checks pass for the corrected packet. No new compiler, unit-test or EXE result
is claimed. The remaining 6,972-hunk universe is not declared proved by these
initial findings; broad completion remains explicitly unproven.

### P4 implementation in progress

The eight argument-null operands, HDD impossible-state rejection, and queue
capture failure propagation listed above are now withdrawn in the worktree.
HDD and queue capture return void; all callers and the private queue test call
are migrated. Device encoder nonmatches still route through the existing OR
chain. No new fallback or state is introduced. Full dual cached builds and
unit/gate verification are pending; this is not yet a P delivery. The broader
point-level audit remains active.

P4 working-diff accounting: nine mirror files, with fdisk.c XP-added lines
162 -> 161 and quick_ev.c 375 -> 370; all other touched mirror added/deleted
counts are unchanged. Total gain is six fewer XP-added lines, no change in
XP-deleted lines. Eleven production paths change +25/-31; three test paths
change +10/-10, retaining data/state assertions and dropping obsolete capture
success assertions. These are interim counts, not completed delivery evidence.

Verification attempt 1 failed compilation in three tests because assertion
removal also removed a call-closing parenthesis. All nine affected calls were
corrected and their actual diffs reviewed. The second full verification run
has completed the x64 build and entered unit tests; no final suite pass,
publication, commit or push is claimed yet. No source mutation occurs during
this verification run.

Generated-code follow-up remains open: P97's historical evidence explicitly
notes 21 sinit scalar getters whose narrow write/native return leaves an upper
half indeterminate, while typed IU32 production consumers discard it. The old
"defined-return/ABI" rationale is not automatically a current product need.
Each selected consumer and exact zeroing point must be rechecked, with the XP
line/hunk metric applied; neither a poisoned whole-file test nor the S20 heap
migration proves every zero initialization necessary.

### P4 exact GDP-only hunk proof

A fresh exhaustive matching pass resolves the following 3,373 baseline hunks
as exact native GDP address adaptations, not newly added failure defenses.
For every changed expression it verifies the original constant or register
offset and cast type, requires the helper sizeof type to equal that cast type,
then reverses only that address spelling. The resulting complete removed/added
hunk token streams must agree, ignoring whitespace only. No condition, literal,
branch, arithmetic operation or return is normalized. Mixed hunks fail this
proof and stay unresolved. This proves the selected transformation membership,
not every other change in those functions or complete guest equivalence.

Production storage evidence: compat/cvidc/gdp_state.c:softpc_gdp_create owns a
magic plus slot-record array, not XP's flat byte buffer. softpc_gdp_rule_slot
maps 1280..1432 controller addresses into the native VGAGLOBALSETTINGS aggregate
and other addresses into width-preserving slots; GCRegs/planes/mark_string and
read/write fields share the same owner used by the selected controller. A raw
r1+offset would address slot bookkeeping instead of the selected native field.
Thus these exact dereference adaptations are necessary with the existing owner,
and removing them would not merely remove graceful crash handling. No allocator
failure guard or Compat implementation is declared reviewed by this proof.
The earlier owner-approved uniform ABI for unused generated entries remains
distinct from a claim that those entries are production-reachable.

IDs below are context-3 hunk ordinals in the frozen 6249f72c inventory; ranges
are inclusive. Every member is explicitly enumerated by these ranges.

| Generated path | Proven hunks | Baseline ordinals |
| --- | ---: | --- |
| base/cvidc/sevid000.c | 32 | 5, 17, 19-20, 22, 24-25, 28, 30-32, 35, 52, 54-55, 57, 59-61, 63-69, 71-75, 79 |
| base/cvidc/sevid001.c | 29 | 4-5, 11-12, 14-16, 25-26, 28-32, 41, 45, 48-50, 52, 54, 56-60, 62, 64-65 |
| base/cvidc/sevid002.c | 126 | 4-5, 7, 9-16, 20-24, 27-34, 37-40, 43-50, 54-58, 61-68, 71-76, 78, 80, 83, 85-92, 94-111, 118-125, 127-144, 150, 152, 155, 157-164, 166-170 |
| base/cvidc/sevid003.c | 156 | 4-11, 14-17, 20-27, 29-33, 36-43, 46-51, 53, 55, 58-59, 61-69, 71-75, 78-85, 88-91, 93-94, 96-105, 107-111, 114-121, 124-129, 131, 133, 136-140, 143-150, 153-156, 158-162, 165-172, 175-180, 183-200 |
| base/cvidc/sevid004.c | 167 | 5-22, 29-33, 36-43, 46-49, 51-55, 58-65, 68-73, 76-80, 83-90, 93-96, 98-102, 105-112, 115-120, 125, 127-128, 131, 133-152, 154-157, 159-163, 165-191, 193-196, 198-202, 204-207, 209-212 |
| base/cvidc/sevid005.c | 111 | 5-9, 11-15, 18-19, 21, 23-24, 26, 28-29, 31, 33-34, 36, 38-39, 41, 43-44, 46, 48-56, 58-59, 63-71, 73-74, 76-84, 86-87, 89-97, 99-100, 102-110, 112-113, 115-123, 125-126, 128-132, 135-142, 145-148 |
| base/cvidc/sevid006.c | 161 | 4-8, 11-16, 18-22, 25-32, 35-38, 40-44, 47-52, 54-58, 61-68, 71-74, 76-80, 83-88, 90-94, 97-104, 107-110, 112-116, 119-124, 126-130, 133-140, 143-146, 148-152, 155-160, 162-166, 169-176, 179-182, 184-188, 191-196, 198-199, 201-202, 204-205, 207-208, 210-211 |
| base/cvidc/sevid007.c | 170 | 4-5, 7-8, 10-11, 13-14, 16-17, 19-20, 22-23, 25-34, 36-38, 41, 43-52, 54-56, 58-67, 69-71, 73-82, 84-86, 88-97, 99-101, 103-112, 114-116, 118-122, 125-132, 135-140, 142-146, 149-156, 158-162, 165-172, 175-180, 182-186, 189-196, 198-202, 205-212 |
| base/cvidc/sevid008.c | 129 | 4-9, 11-15, 18-25, 27-31, 34-41, 44-49, 51-55, 58-65, 67-71, 74-81, 84-89, 91-95, 98-105, 107-111, 114-121, 124-129, 131-135, 138-145, 147, 149, 151, 153, 155, 157, 159, 161, 163, 165, 167, 169, 171, 173 |
| base/cvidc/sevid009.c | 67 | 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 36, 38-45, 47-64, 67-74, 76-93, 95, 97, 100-101 |
| base/cvidc/sevid010.c | 169 | 4, 6-7, 9, 11-19, 21-22, 24-32, 34-35, 37-41, 44-51, 54-59, 61-65, 68-73, 75-79, 82-89, 92-97, 99-103, 106-111, 113-114, 116-117, 119-120, 122-123, 125-134, 136-138, 140-149, 151-153, 155-159, 162-169, 172-181, 183-187, 190-197, 199-203, 206-213 |
| base/cvidc/sevid011.c | 109 | 4-13, 15-19, 22-29, 31, 33, 35, 37, 39, 41, 43, 45, 51-52, 54, 56-57, 59, 61-69, 71-72, 74-82, 84-85, 87-91, 94-101, 104-107, 109-113, 116-121, 123-127, 130-137, 140-143, 145-149 |
| base/cvidc/sevid012.c | 117 | 4-9, 11-12, 14-15, 17-18, 20-21, 23-32, 34-36, 38-47, 49-51, 53-57, 60-67, 70-75, 77-81, 84-91, 93-97, 100-107, 110-115, 117-121, 124-131, 133, 135, 137, 139, 141, 143, 145, 147, 153-157 |
| base/cvidc/sevid013.c | 182 | 4-11, 14-17, 19-23, 26-31, 33-37, 40-47, 50-53, 55-59, 62-67, 69-73, 76-83, 86-89, 91-95, 98-103, 105-109, 112-119, 122-125, 127-131, 134-139, 141-145, 148-155, 158-161, 163-167, 170-175, 177-181, 184-191, 194-197, 199-203, 206-211, 213-217, 220-227, 230-235 |
| base/cvidc/sevid014.c | 173 | 4-8, 11-18, 20-24, 27-34, 37-42, 44-48, 51-58, 60-64, 67-74, 77-82, 84-88, 91-98, 100-104, 107-114, 117-122, 124-128, 131-138, 140-144, 147-154, 157-162, 164-168, 171-178, 180-184, 187-194, 197-202, 204-208, 211-218 |
| base/cvidc/sevid015.c | 168 | 11-28, 30-47, 50-54, 57-64, 67-72, 74-78, 81-86, 88-92, 95-102, 105-110, 112-116, 119-124, 126-130, 133-140, 143-152, 154-158, 161-168, 170-174, 177-184, 187-196, 198-202, 205-212 |
| base/cvidc/sevid016.c | 137 | 6-10, 13-20, 23-26, 28-32, 35-40, 42-46, 49-56, 59-62, 64-68, 71-76, 78-82, 85-92, 95-100, 102-106, 109-116, 118-122, 125-132, 135-140, 142-146, 149-156, 170-176, 180-185, 187-190 |
| base/cvidc/sevid017.c | 66 | 6, 8, 12-16, 20-24, 26-29, 33, 37-43, 56-62, 66-71, 73-76, 80, 82, 86-90, 94-98, 100-103, 107, 111-117, 124 |
| base/cvidc/sevid018.c | 82 | 6-12, 16-21, 23-26, 30, 32, 36-40, 44-48, 50-53, 57, 61-67, 80-86, 90-95, 97-100, 104, 106, 110-114, 118-122, 124-127, 131, 135-141 |
| base/cvidc/sevid019.c | 70 | 22, 29, 39, 49-54, 56-59, 63-67, 69-72, 79-84, 86-89, 93-97, 99-102, 109-114, 116-119, 123-127, 129-132, 139-144, 146-149 |
| base/cvidc/sevid020.c | 77 | 4-8, 10-13, 28-29, 32, 35, 38, 41, 44, 47, 50-58, 62, 66-74, 76, 78-86, 88, 90-98, 100, 102-110, 112, 114-122, 124 |
| base/cvidc/sevid021.c | 98 | 4-7, 10-12, 14-17, 20-23, 25-28, 31-33, 35-38, 41-44, 46-49, 52-54, 56-59, 62-65, 67-70, 73-75, 77-80, 83-86, 88-91, 94-96, 98-101, 104-107, 109-112, 115-117, 119-122, 125-128, 130-131, 134-135, 138-139, 142-143 |
| base/cvidc/sevid022.c | 109 | 4-5, 8-9, 12-20, 22, 25, 27-35, 37, 39-47, 49, 51-59, 61, 63-71, 73, 75-83, 85, 87-90, 94-97, 100-103, 105-108, 112-115, 118-121, 123-126, 130-133, 136-139, 141-144, 148-151 |
| base/cvidc/sevid023.c | 51 | 4-7, 9-12, 16-19, 22-25, 27-30, 34-37, 40-43, 45, 47, 49, 51, 53, 55, 57, 59, 61, 63, 65, 67, 69, 71, 73, 75, 77, 79, 81, 83, 85, 87, 89 |
| base/cvidc/sevid024.c | 70 | 4, 18, 20-28, 30-32, 35-37, 39-40, 42-50, 52-61, 63, 65, 68, 73, 78-87, 89-90, 92-101, 103-104, 106-109 |
| base/cvidc/sevid025.c | 108 | 4-8, 10-13, 16-21, 23-26, 29-33, 35-38, 41-46, 48-49, 53, 56-57, 61, 64-74, 76-78, 80-90, 92-94, 96-99, 103-106, 109-116, 118-121, 125-128, 131-138, 140, 142, 144, 146, 148, 150, 152, 154 |
| base/cvidc/sevid026.c | 94 | 7, 10, 13-21, 23, 25-33, 35, 37-40, 43-45, 47-50, 53-56, 58-61, 64-67, 69-72, 75-79, 81-82, 85-86, 89-97, 99, 101-109, 111, 113-116, 120-123, 126-129, 131-134 |
| base/cvidc/sevid027.c | 82 | 5-8, 11-16, 18, 20, 22, 24, 26, 28, 30, 32, 38-41, 44-46, 48-51, 54-57, 59-62, 65-67, 69-72, 75-78, 80-83, 86-88, 90-93, 96-99, 101-104, 107-109, 111-114, 117-120, 122-125 |
| base/cvidc/sevid028.c | 98 | 4-6, 8-11, 14-17, 19-22, 25-27, 29-32, 35-38, 40-43, 47-50, 53-56, 58-61, 65-68, 71-74, 76-79, 83-86, 89-92, 94-97, 101-104, 107-110, 112-115, 119-122, 125-128, 130-133, 137-140, 143-146 |
| base/cvidc/sevid029.c | 86 | 15-17, 20-22, 24-33, 36-39, 42-46, 48-51, 54-59, 61-64, 67-71, 73-76, 79-84, 86-89, 93-96, 99-106, 108-111, 115-118, 121-128 |
| base/cvidc/sevid030.c | 58 | 7-10, 13-15, 17-20, 23-26, 28-31, 34-37, 39-42, 45-49, 51-54, 58-61, 64-67, 69-72, 76-79, 82-87 |
| base/cvidc/sinit013.c | 21 | 30-38, 41-45, 48-54 |

All other baseline hunks remain outside this exact proof.

P4 verification attempt 2 passed 181/182 x64 units but exposed the remaining
exclusive checkpoint test: it registers record_event, which has no product
encoder, and demands capture IO_ERROR. That injected registration, rejection
assertion, event-count assertion and its queue reset were removed together;
real encoded queue ordering/restore tests and malformed-file tests remain.
No product branch was added to satisfy this historical test expectation.
The three final test paths now change +10/-16. Attempt 3 passes x64 182/182
units (46.43 s) and 15/15 gates (6.45 s); x86 verification is pending.

### P4 verified delivery

All final source changes pass full cached Ninja/ccache Release builds on x64
and x86, with 182/182 unit tests and 15/15 required gates per architecture.
Final x64 unit/gate time is 46.43/6.45 s; x86 is 49.22/8.19 s. Final runs have
no failed or skipped cases. Earlier compilation and exclusive-test failures
are recorded above, not hidden by the successful rerun. No integration-suite
or manual guest acceptance is claimed for this small-five delivery.

The nine changed mirror paths total +2253/-3056/318 hunks before,
+2247/-3056/318 after: six fewer XP-added lines, unchanged XP-deleted
lines and context-3 hunk count. Compound-operand removal is not counted as
extra line savings. Eleven production paths +25/-31 and three test paths
+10/-16 exclude documentation and artifacts. Actual-change review checked all
void declaration/caller migrations, exact eight null operands, finite callback
and HDD mappings, and retained external-input checks. All 476 manifest bodies
verify; documentation governance and whitespace checks pass.

An unchanged-source complete cached rebuild refreshes both timestamp objects.
Old published EXEs fail freshness as required; new EXEs pass with x64 compiler
literal Dec 11 2026 14:44:56 and x86 Dec 11 2026 14:45:00. Both EXEs were
transactionally published; the designated Win95 copy is identical to x64.
No INI, guest medium, snapshot or sibling repository changed.

| Artifact | SHA-256 |
| --- | --- |
| softpc32.exe | 150418209e91d10464d2c9fe88030592872cd3ec560b50c17ab68d1cc1ec862a |
| softpc64.exe | 45c2e4fe5d7a385eb4d81d8ed82d6ed4a515355cf0afb7374b13c647d1b35e0d |

P4 is a bounded implementation delivery within the still-active full audit.
The 3,373 exact GDP-only hunk dispositions do not cover mixed generated hunks,
other semantic conditions or excluded-body configurations. Those remain open;
neither the complete goal nor S23/T100 is closed by this delivery.

## P5 continuing point-level proof

Baseline 12461844, delivered P4 preserved. The complete normalized XP inventory
still has 6,972 context-3 hunks. Generated files are unchanged by P4, so their
frozen ordinals remain valid. No production edit or new build result is claimed
in this audit increment.

### Exact automatic-local storage transformations

A fresh exhaustive match resolves another 1,141 generated hunks, disjoint from
the 3,373 GDP-only hunks. For each hunk, GDP reversal still verifies original
offset and cast/sizeof agreement. The only additional permitted changes are:
original `if(N>0) LocalIUH=(IUH*)malloc(N)` to LocalStorage, removal of exactly
`if(LocalIUH) free(LocalIUH)`, and the invocation-owned IUH array declaration.
Every allocation match requires equal original condition/allocation counts,
N divisible by four, and N/4 not exceeding the actual declared file-frame
capacity. Comparison then requires all remaining tokens to agree, ignoring
whitespace only. No memset, branch, condition, arithmetic or continuation goto
is normalized away. Hunks containing any other change fail this proof.

The matching members contain 792 allocation transformations, 841 free-removal
hunks and 34 frame declarations (categories overlap within a hunk). Production
storage is the automatic LocalStorage declared inside each file's crules
function, with the original CopyLocalIUH save/restore retained. Native IUH
indexing needs native-sized slots on x64. Automatic storage implements the
owner-admitted S20 performance change; its former free must not release an
automatic frame. These edits are not allocation-failure rejection or fallback
logic. This disposition does not prove any mixed continuation change or zero
initialization in another hunk. The already reviewed owner boundary remains the
same generated invocation, not a new allocator or second execution route.

| Generated path | Proven hunks | Baseline ordinals |
| --- | ---: | --- |
| base/cvidc/sevid000.c | 2 | 2, 80 |
| base/cvidc/sevid001.c | 3 | 2, 34, 66 |
| base/cvidc/sevid002.c | 41 | 2-3, 6, 8, 17-18, 25-26, 35-36, 41-42, 51-52, 59-60, 69-70, 77, 79, 81-82, 84, 93, 112-117, 126, 145-149, 151, 153-154, 156, 171 |
| base/cvidc/sevid003.c | 41 | 2-3, 12-13, 18-19, 34-35, 44-45, 52, 54, 56-57, 60, 76-77, 86-87, 92, 95, 112-113, 122-123, 130, 132, 134, 141-142, 151-152, 163-164, 173-174, 181-182, 201-203 |
| base/cvidc/sevid004.c | 39 | 2-4, 23-27, 34-35, 44-45, 56-57, 66-67, 74, 81-82, 91-92, 103-104, 113-114, 121-124, 126, 129-130, 153, 158, 192, 197, 203, 208, 213 |
| base/cvidc/sevid005.c | 36 | 2-4, 10, 16-17, 20, 22, 25, 27, 30, 32, 35, 37, 40, 42, 45, 47, 57, 60-62, 72, 75, 85, 88, 98, 101, 111, 114, 124, 133-134, 143-144, 149 |
| base/cvidc/sevid006.c | 39 | 2, 9-10, 23-24, 33-34, 45-46, 59-60, 69-70, 81-82, 95-96, 105-106, 117-118, 131-132, 141-142, 153-154, 167-168, 177-178, 189-190, 197, 200, 203, 206, 209, 212 |
| base/cvidc/sevid007.c | 37 | 2-3, 6, 9, 12, 15, 18, 21, 24, 35, 39-40, 42, 53, 57, 68, 72, 83, 87, 98, 102, 113, 123-124, 133-134, 147-148, 163-164, 173-174, 187-188, 203-204, 213 |
| base/cvidc/sevid008.c | 37 | 2-3, 16-17, 32-33, 42-43, 56-57, 72-73, 82-83, 96-97, 112-113, 122-123, 136-137, 146, 148, 150, 152, 154, 156, 158, 160, 162, 164, 166, 168, 170, 172, 174 |
| base/cvidc/sevid009.c | 34 | 2-3, 5, 7, 9, 11, 13, 15, 17, 19, 21, 23-35, 37, 46, 65-66, 75, 94, 96, 98-99, 102 |
| base/cvidc/sevid010.c | 37 | 2-3, 5, 8, 10, 20, 23, 33, 42-43, 52-53, 66-67, 80-81, 90-91, 104-105, 112, 115, 118, 121, 124, 135, 139, 150, 160-161, 170-171, 188-189, 204-205, 214 |
| base/cvidc/sevid011.c | 35 | 2-3, 20-21, 30, 32, 34, 36, 38, 40, 42, 44, 46-50, 53, 55, 58, 60, 70, 73, 83, 92-93, 102-103, 114-115, 128-129, 138-139, 150 |
| base/cvidc/sevid012.c | 35 | 2-3, 10, 13, 16, 19, 22, 33, 37, 48, 58-59, 68-69, 82-83, 98-99, 108-109, 122-123, 132, 134, 136, 138, 140, 142, 144, 146, 148-151, 158 |
| base/cvidc/sevid013.c | 41 | 2-3, 12-13, 24-25, 38-39, 48-49, 60-61, 74-75, 84-85, 96-97, 110-111, 120-121, 132-133, 146-147, 156-157, 168-169, 182-183, 192-193, 204-205, 218-219, 228-229, 236 |
| base/cvidc/sevid014.c | 39 | 2, 9-10, 25-26, 35-36, 49-50, 65-66, 75-76, 89-90, 105-106, 115-116, 129-130, 145-146, 155-156, 169-170, 185-186, 195-196, 209-210, 219-224 |
| base/cvidc/sevid015.c | 38 | 2-10, 29, 48, 55-56, 65-66, 79-80, 93-94, 103-104, 117-118, 131-132, 141-142, 159-160, 175-176, 185-186, 203-204, 213-215 |
| base/cvidc/sevid016.c | 39 | 2-4, 11-12, 21-22, 33-34, 47-48, 57-58, 69-70, 83-84, 93-94, 107-108, 123-124, 133-134, 147-148, 157-162, 167-169, 177-178, 191 |
| base/cvidc/sevid017.c | 45 | 2-5, 9-11, 17-18, 30-32, 34-36, 44-48, 53-55, 63-64, 77-79, 83-85, 91-92, 104-106, 108-110, 118-122, 128 |
| base/cvidc/sevid018.c | 45 | 2-5, 13-14, 27-29, 33-35, 41-42, 54-56, 58-60, 68-72, 77-79, 87-88, 101-103, 107-109, 115-116, 128-130, 132-134, 142 |
| base/cvidc/sevid019.c | 31 | 2-5, 34, 45-47, 60-61, 73-77, 90-91, 103-107, 120-121, 133-137, 150-151 |
| base/cvidc/sevid020.c | 23 | 2, 14-16, 27, 30, 49, 59-61, 63-65, 75, 77, 87, 89, 99, 101, 111, 113, 123, 125 |
| base/cvidc/sevid021.c | 32 | 2-3, 8, 13, 18-19, 24, 29, 34, 39-40, 45, 50, 55, 60-61, 66, 71, 76, 81-82, 87, 92, 97, 102-103, 108, 113, 118, 123-124, 145 |
| base/cvidc/sevid022.c | 38 | 2, 11, 21, 23-24, 26, 36, 38, 48, 50, 60, 62, 72, 74, 84, 86, 91-93, 98-99, 104, 109-111, 116-117, 122, 127-129, 134-135, 140, 145-147, 152 |
| base/cvidc/sevid023.c | 38 | 2-3, 8, 13-15, 20-21, 26, 31-33, 38-39, 44, 46, 48, 50, 52, 54, 56, 58, 60, 62, 64, 66, 68, 70, 72, 74, 76, 78, 80, 82, 84, 86, 88, 90 |
| base/cvidc/sevid024.c | 28 | 2-3, 5-16, 19, 29, 33, 41, 51, 62, 64, 66, 77, 88, 91, 102, 105, 110 |
| base/cvidc/sevid025.c | 35 | 2, 9, 14-15, 22, 27, 34, 39-40, 63, 75, 79, 91, 95, 100-102, 107-108, 117, 122-124, 129-130, 139, 141, 143, 145, 147, 149, 151, 153, 155-156 |
| base/cvidc/sevid026.c | 30 | 2-5, 12, 22, 24, 34, 36, 41, 46, 51-52, 57, 62, 68, 73-74, 88, 98, 100, 110, 112, 117-119, 124-125, 130, 135 |
| base/cvidc/sevid027.c | 39 | 2-4, 9-10, 17, 19, 21, 23, 25, 27, 29, 31, 33-37, 42, 47, 52-53, 58, 63, 68, 73-74, 79, 84, 89, 94-95, 100, 105, 110, 115-116, 121, 126 |
| base/cvidc/sevid028.c | 47 | 2, 7, 12-13, 18, 23, 28, 33-34, 39, 44-46, 51-52, 57, 62-64, 69-70, 75, 80-82, 87-88, 93, 98-100, 105-106, 111, 116-118, 123-124, 129, 134-136, 141-142, 147-148 |
| base/cvidc/sevid029.c | 40 | 2-14, 18, 23, 34-35, 40, 47, 52-53, 60, 65, 72, 77-78, 85, 90-92, 97-98, 107, 112-114, 119-120, 129-130 |
| base/cvidc/sevid030.c | 31 | 2-6, 11, 16, 21-22, 27, 32, 38, 43-44, 50, 55-57, 62-63, 68, 73-75, 80-81, 88-92 |
| base/cvidc/sinit011.c | 9 | 2, 4-6, 15-17, 21-22 |
| base/cvidc/sinit012.c | 24 | 2-4, 10, 14, 16-34 |
| base/cvidc/sinit013.c | 33 | 2-29, 39-40, 46-47, 55 |

### Exact declaration additions

Each of the 34 generated files' hunk #1 adds only the GDP rule-access header,
and where needed string.h. The checker rejects deleted lines or any other
added line; every member actually references softpc_gdp_rule_slot, and each
added string.h has a memset consumer. gdp_rule_access.h declares the exact
helper defined by gdp_state.c. These are required declarations, not defenses.
This covers sevid000.c through sevid030.c and sinit011.c through sinit013.c,
all under base/cvidc, ordinal #1 in each file.

Combined exact coverage is now 4,548 of the 4,912 generated hunks. The remaining
364 mixed/semantic generated hunks are unresolved, including zeroing, CHAIN2
addressing/dirty propagation and continuation changes. The 2,060 non-generated
hunks are not declared resolved by this generated-only proof.

### Further state-source investigation

VGA capture's remaining globals-null check is not yet withdrawn. Its only
production capture path is vm_driver_snapshot_observe -> snapshot_image_capture
-> ccpu_archive_capture -> device_archive_capture -> capture_video_controller.
Machine initialization calls setup_global_data_ptr then setup_vga_globals before
host screen initialization and executor entry. However GLOBAL_VGAGlobals expands
to softpc_gdp_slot, which may allocate: address-taking syntax alone does not
prove success. Need to finish the actual successful-start prerequisite and
capture admission chain before removing the check.

CMOS ht is written by sync_rtc_to_host_time (host_localtime, immediately
consumed by the original RTC) and by snapshot restore's host_time_valid=false
case (sets null). The latter is real production restore code fed by archive
fields. Thus the restore null case cannot be dismissed merely because rtc_init
usually installs a pointer; the sequence of file validation and subsequent
captures/restores still needs a final disposition.

### P5 VGA capture withdrawal and keyboard capacity disposition

The VGA capture globals check is now withdrawn. Exhaustive `.globals`,
`->globals` and EGA_CPU/address-taking references show this field is written
only by setup_vga_globals and read only by this new capture guard. Other
EGA_CPU address-taking references address individual sr_value members; the
aggregate does not escape as an alternate globals accessor. The selected
capture reads actual state through getVideo* / generated GDP accessors and
controller register owners, never through EGA_CPU.globals. The guard therefore
tests an unused carrier pointer, not a prerequisite used by its capture body.
It cannot make those independent GDP accesses recover from allocation failure.
Capture becomes void; its declaration, sole archive caller, two checkpoint
calls and four frame-test calls are migrated without a replacement failure
route. The original setup_vga_globals assignment and structure are preserved.
No exclusive test injects a null EGA_CPU.globals value. Existing value/restore
assertions remain; build/test/publication are pending for this source change.

Keyboard capture count > BUFF_6805_VMAX is retained with a stronger production
chain than P3's physical-capacity observation: kbd_outb(60h) calls cmd_to_6805;
case EEh enqueues its echo through AddTo6805BuffImm -> add_to_6805_buff. The
latter tests only the 64-slot ring's one-empty-slot capacity (63), not the
48-byte virtual size. do_q_int sets output_full before dispatching do_int; guest writes
without a corresponding port read leave that flag set; codes_to_translate
cannot drain while output_full is true. Further EEh writes can therefore
produce 49..63 buffered responses. Capture copies into state->fifo[48], so its
count check enforces an actually reachable representation boundary. The
same conclusion follows from the original overflow-code enqueue, but that
second route is not needed for this proof. No synthetic pointer/index mutation
or test expectation is used to establish reachability.

P5 implementation accounting before delivery: vga_prts.c changes from XP
+337/-498 to +335/-498. Only two XP-added lines are removed; no source-size
metric is substituted. Three production paths change +3/-7, and two test paths
+8/-8; the tests retain their value/round-trip assertions. Full dual cached
builds, unit tests and gates are running; no final verification result or new
EXE publication is claimed yet.

A subsequent isolation pass partitions 220 of the remaining 364 generated
hunks: after the already-proved GDP/storage transformations, their only extra
change is memset. Each original byte count equals four times the current
native IUH slot count. This is a size/membership check only: all 220 remain
unresolved until narrow-write/native-read and actual consumer use is traced.
The remaining 144 hunks include mixed semantic repairs and are likewise open.

### P5 verification and delivery

Both complete cached Release builds and final 182/182 unit plus 15/15 gate
runs per architecture pass (394 final executions). x64 units/gates take
40.62/7.83 s; x86 51.27/6.40 s. Attempt 1 had 181 passing x64 units and one
extensions_smoke timeout despite its final success message. This test links
emulator-product, not the modified VGA capture implementation. The unchanged
isolated test passes in 0.02 s; the unchanged full rerun passes. The timeout
cause remains undiagnosed; no production workaround or timeout change was made.

An unchanged-source full cached rebuild refreshes the compiler timestamps:
x64 Dec 11 2026 14:59:17, x86 Dec 11 2026 14:59:20. Both old EXEs are rejected
as freshness negative controls; new EXEs pass. Dual publication succeeds, and
the designated Win95 x64 copy matches. No configuration/media or other session
files are changed. Actual-diff review verifies the sole production caller,
void declaration, all six test call migrations, and retained value assertions.
All 476 mirror hashes and documentation governance pass. XP difference for
vga_prts.c shrinks by two added lines (+337/-498 -> +335/-498); no deleted-line
increase. This is a bounded P5 delivery, not completion of the whole audit.

| Artifact | SHA-256 |
| --- | --- |
| softpc32.exe | 508a62996d8a74b857d7b465513bed573a5b2e6e6109c4413334966e55acf2de |
| softpc64.exe | 1c7c5b0b7fd9ae9c1df5949c939a804310c9ec7daf57b6200ec2e327204042e0 |

The generated coverage remains 4,548 proven / 364 unresolved hunks. Of the
unresolved group, 220 isolate zero initialization and 144 contain other mixed
changes. Direct inspection confirms the 21 scalar sinit getters perform an
IU32 local write followed by an IUH read/return; evidgen.h's VideoVector exposes
those fields as IU32, and vglfunc.c installs the functions in C_Video. This
confirms the historical narrow consumer observation, but is not yet a complete
consumer/ABI disposition for removing their zeroing. No generated code changed.
S23 and T100 remain open; the full goal is still active.

## P6 CMOS restore production-chain audit

Baseline fff691e7. P5 delivery is preserved. The earlier unresolved CMOS argument that
a preceding restore can set ht=NULL is insufficient: it omitted the required
reset before every product restore.

Complete production chain: driver.c:vm_driver_run, when restore_pending,
first calls softpc_machine_reset and stops on failure; only then calls
softpc_snapshot_image_restore -> softpc_ccpu_archive_restore ->
softpc_device_archive_restore -> softpc_device_snapshot_restore_cmos. These
are the sole production consumers of the successive restore functions.
softpc_machine_reset sets soft_reset=0 and invokes original reset, which calls
cmos_init -> rtc_init -> sync_rtc_to_host_time. That final function assigns
ht=host_localtime(&bintim) and immediately dereferences ht to populate CMOS.
Thus a completed reset has already consumed the pointer before the new
restore-side null rejection. No intervening production assignment to ht occurs
between that reset and CMOS restore. The previous archive's false-validity
case is superseded by the next mandatory reset; test-only direct restore
sequences do not bypass that product contract in production.

Decision: withdraw only `if (ht == NULL) return FALSE` inside the host_time_valid
branch. The two XP-added lines have no independent product recovery role:
host_localtime failure already reaches original dereferences before restore,
and previous restores do not carry null across the new reset. No replacement initialization,
state holder or compatibility path is proposed.

Distinct external-input boundaries must not be conflated with that pointer:
archive.c:device_read_map copies U32 fields directly from the stream without
semantic range checks; device_archive_read marks the resulting archive valid.
CMOS selected_index then forms &cmos[index], later dereferenced by cmos_inb and
cmos_outb. Its negative/CMOS_SIZE limits therefore protect a concrete file-fed
index, not an impossible internal producer. Retain both index operands.
The four boolean canonicality checks and cmos_count range are still unresolved:
being file-fed alone does not prove that rejecting noncanonical values is
necessary. Their individual consumers and consequences remain to be assessed.
No whole CMOS hunk is declared complete by these two point-level decisions.

P6 implementation: the two-line ht-null rejection is removed with no signature,
caller or state change. No registered test directly requires that rejection;
CMOS value/restore and archive tests remain. Manifest updated; double-architecture
full cached build/unit/gate verification passes. Remaining boolean/count
conditions are unchanged while their independent review continues.


### P6 verified delivery

Accounting: one defensive-check point removed; context-3 XP hunks 25 -> 25 (0 removed). CMOS XP diff +208/-234 -> +206/-234: two total diff lines removed. Each subsequent round reports both logical points and mechanical hunk counts explicitly.

One production path changes, +0/-2 lines; no test source changes. The removed
lines are both XP additions; original XP content and hunk boundaries remain.
Both complete cached builds pass, followed by 182 unit tests and 15 gates per
architecture (394 passes). x64 unit/gates: 111.74s/8.18s; x86: 50.41s/7.97s.
No integration coverage is claimed. Unchanged-source full cached rebuilds
produce Dec 11 2026 15:06:43 (x64) and 15:06:47 (x86); freshness validation
rejects both previous EXEs and accepts both new EXEs. Dual EXEs are published;
the designated Win95 x64 copy matches. User configuration/media are untouched.

| Artifact | SHA-256 |
| --- | --- |
| softpc32.exe | d7edfa0867ebdb731d4b0f73c2bfb06774d1dcd53127a7477401650136bc5c8b |
| softpc64.exe | fbbcaf6f6d43c365937e8ed89f60f2faf3cd0fdeabb4b1ed562d6bf0816a2ad9 |

### Next point-level findings (not yet implemented)

The debug restore count limit duplicates snapshot_read_debug's <=4 validation.
The sole production restore caller is ccpu/archive.c; file loading sets
ccpu.valid only after successful section decoding in snapshot_image.c.
The other producer is capture: setup_breakpoints clears both counts and visits
exactly DR_DAR0..DR_DAR3, choosing one setup function per register; each adds at
most one entry. No independent production count writer was found. Thus the
mirror count rejection and its success-return contract are withdrawal candidates.

TLB valid/dirty rejection likewise duplicates snapshot_read_tlb. Native writers
use FALSE, TRUE, !read_op or masked !=0 expressions; capture copies these native
fields. The next_set range rejection is distinct: the reader copies its array
without checking that range. Do not remove it merely because adjacent operands
are redundant. No direct restore_debug/restore_tlb test callers were found.
These findings do not complete either file or the remaining whole-mirror audit.


## P7 CPU restore duplicate validation

Baseline 2bc214ce. The P6 follow-up chains are confirmed against current source.
Withdraw debug's two count operands and TLB's two valid/dirty operands (two
logical guard points). Debug restore becomes void in its definition, shared
port declaration and sole archive caller; no second route or replacement guard.
No tests directly call either helper or assert their rejected cases; preserve
all checkpoint values and stream-validation tests unchanged.

Retain next_set bounds: snapshot_read_tlb reads the raw U32 array without
semantic checks. c_tlb.c uses next_set[entry] as set, then indexes tlb[set][entry]
in both ordinary refill and diagnostic register paths. Thus this is the single
existing check for a file-supplied array index, unlike the duplicated flags.
Native next_set writers increment/mask by 3; native debug writers initialize
counts to zero and increment at most once for each of four debug registers.
Snapshot_image_read publishes decoded.ccpu.valid only after all decoding has
succeeded; restore rejects invalid archives. Capture is the only other archive
producer. Search of src and test finds no independent debug/TLB restore caller.

Implementation has passed full dual-architecture small-five verification.
Whole-mirror coverage remains open, including CMOS booleans/count and the
364 generated hunks previously listed. No file-wide completion is inferred.


P7 measured mirror accounting: c_debug.c +51/-0/4 hunks -> +47/-0/4;
c_tlb.c +74/-107/11 -> +72/-107/11 (context 3). Two logical guard points
(four condition operands) are withdrawn; six XP-relative added lines disappear,
no deleted-line change and no hunk-count change. Production source scope is
four paths (+4/-10, net -6); tests unchanged. Verification passes.

### Boolean-condition follow-up (source audit only)

- CMOS data_mode_yes and twenty4_hour_clock: base_def.h defines boolean as
  IBOOL, host/inc/insignia.h defines IBOOL as int. Original consumers in
  cmos_outb use truth/negation to select conversion functions; restore does the
  same. reset_alarm is consumed only by rtc_tick's if, then cleared. The archive
  host_time_valid is used only as a truth condition selecting copy versus null.
  Their strict 0/1 rejections have no distinct consumer requirement found.
  Keep selected-index validation separately. cmos_count still needs a separate
  disposition: rtc_tick increments a signed int and uses modulo 18, so it is
  not merely another boolean.
- PPI gate_2_was_low: restore already converts any nonzero value to TRUE; all
  original ppi_outb consumers use truth/negation. The preceding >1 rejection
  has no independent safety/guest requirement. Capture writes 0/1. Removing
  it would also eliminate restore's now-unconditional success result; its
  archive caller, declaration and one checkpoint success assertion must follow.
- Keyboard sent_overrun and anomalous_active: original consumers use !flag,
  if(flag), or flag && key comparison; capture uses a ternary and restore
  uses the same truth semantics. No equality-to-1 consumer was found. Keep
  conditional anomalous index/key/size validation: these select break_arrays
  and their lengths. These are independently necessary, not a reason for 0/1.
- SB prepare mpu_present>1 is algebraically redundant with the immediately
  following mpu_present!=(MpuBasePort!=0), which already rejects every value
  except the configured 0/1. Removing only the first operand preserves the
  complete accepted input set. No additional framework or validation is needed.

These findings are recorded for the next implementation batch; current P7
build sources remain frozen while verification runs. No whole audit completion.


### P7 verified delivery

Both full cached builds and unchanged-source full cached rebuilds pass. x64:
182 unit passes in 103.40s and 15 gate passes in 6.37s; x86: 182 unit passes
in 40.16s and 15 gate passes in 6.38s. Total 394 passes; no integration run is
claimed. Freshness checks reject both old EXEs and accept timestamps Dec 11
2026 15:13:40 (x64) / 15:13:43 (x86). Dual EXEs are published and designated
Win95 x64 copy matches. Only four production paths, three evidence/status
paths and the two EXEs belong to this delivery; no tests/media/config changed.
Actual-diff review confirms the stream validators remain, debug definition/
declaration/caller agree, and TLB next_set validation remains. All 476 mirror
hashes and documentation checks pass. Whole S23/T100 remain open.

| Artifact | SHA-256 |
| --- | --- |
| softpc32.exe | 940d44c6bcc971815830edb4fdc373a9cbb07b94cb90eec0ed3e8d108c9a0a98 |
| softpc64.exe | 1f612428ff5d8035c9d53752a530f5ddebdbe72f103a8d0a618b02190086264b |

Additional retained point: DMA first_last is used directly as the second index
of current_address/current_count/base_address/base_count, each with two byte
slots (at_dma.c port read/write handlers). Its wire U8 is copied without range
validation by device_read_map. Keep restore's >1 check: this protects an actual
file-fed index, unlike the truth-only CMOS/PPI/keyboard candidates above.


## P8 truth-only and redundant flag checks

Baseline ce78c1bb. Implement the P7 boolean follow-up after re-reading all
production consumers: four function locations, eight validation predicates
(CMOS four, keyboard two, PPI one, SB one). Truth-only flags keep their existing
conversion/consumption semantics; SB keeps exact configured-value equality.
No new normalization or fallback is introduced. PPI becomes void because its
sole failure was the withdrawn canonicality check. Split the archive condition
at that call to preserve the exact original restore order and early exits;
update its declaration and one checkpoint call, retaining all captured-state
assertions. No exclusive invalid-boolean tests were found. Keep keyboard's
FIFO rejection, selected CMOS index, anomaly index/key/size and scan-set checks.
CMOS counter checks remain pending independent analysis.

| Mirror path | Before XP +added/-deleted/hunks | After |
| --- | --- | --- |
| base/system/cmos.c | +188/-216/25 | +184/-216/25 |
| base/keymouse/keyba.c | +390/-1195/77 | +389/-1195/77 |
| base/keymouse/ppi.c | +41/-27/9 | +38/-27/9 |
| host/src/nt_sb.c | +147/-376/16 | +147/-376/16 |

Counts use fixed XP, LF-normalized bytes and git -c core.autocrlf=false diff
--no-index --no-ext-diff --no-color --unified=3. The initial Python difflib
absolute counts differed because of repeated-line matching; Git-native
recount replaces this P8 table. Savings remain eight lines and zero hunks.
Earlier Python-counted absolute tables are historical algorithm-specific
counts, not Git-native totals; do not sum their absolute totals with this table. Full dual-architecture cached
builds, units/gates and publication pass; see the delivery record below.
The whole-mirror audit remains open, including the generated ledger.


P8 actual-diff review: six production paths (+8/-15, net -7) and one test path
(+1/-1). Mirror savings are eight added lines, zero deleted lines; four logical
function locations / eight predicates; context-3 hunks 127 -> 127. The Compat
archive gains one line to preserve PPI call order after removing its obsolete
failure return. This does not dilute the primary XP-relative accounting.

### Continuing predicate audit after P8 source freeze

- nt_sbdsp.c: TableMungeFirstByte, bDspActive, bDspPaused,
  SbAnswerDMAPosition, bExitDMAThread, bDspReset, bExitAuto, bHighSpeedMode,
  DspSpeakerEnabled and DspEoiRegistered have only truth/negation consumers.
  DspSpeakerEnabled selects gain with a ternary; TableMungeFirstByte selects
  the existing first/second-byte branch; bExitDMAThread is passed to
  StopDspTransfer, whose reset argument uses a ternary and if. The cross-file
  hits are nt_sb.c's TRUE assignment to bExitDMAThread and two truth/negation
  tests of bHighSpeedMode. EOI restore tests the archived flag, then explicitly
  assigns TRUE after hook registration. No numeric equality, arithmetic/index
  or external flag-value ABI consumer was found. Their ten >1 rejections are
  unsupported canonicality predicates, candidates for the next batch. Keep
  the separate EOI/Auto relationship until its own audit; no decision is made
  here on adjacent transfer bounds, event IDs, rates or enums. Tests contain
  genuine value/restoration checks and invalid size/consumed/write-state/rate
  checks; no exclusive >1 flag rejection requirement was found.
- ica.c master: restore already converts source->master ? TRUE : FALSE;
  original consumers at master/slave interrupt routing use truth/negation.
  ica.h holds the IBOOL field; no other production consumers outside ica.c.
  Its >1 predicate is removable. Keep ISR depth/sequence checks separate.
- mouse.c button_left/right are shifted/added into mouse_status_reg; last
  buttons are compared numerically to current input and copied through half_word.
  Noncanonical values can set unrelated status bits or synthesize transitions.
  mouse_inb_toggle is updated by 1-toggle, then chooses alternating ID bytes;
  outside 0/1 it need not alternate truth. Retain these five canonicality
  predicates, unlike the truth-only flags above. This is consumer evidence,
  not a general rule that every externally supplied boolean requires validation.

The P8 production build remains frozen. These are additional point-level
findings, not another implemented batch or a whole-file completion claim.


### P8 verified delivery

Both full cached builds pass. x64: 182 unit tests in 106.01s and 15 gates in
8.05s; x86: 182 units in 50.30s and 15 gates in 7.99s (394 total passes).
No integration run is claimed. Unchanged-source full cached rebuilds pass;
freshness checks reject both old EXEs and accept Dec 11 2026 15:20:38 (x64)
and 15:20:41 (x86). Dual EXEs are published; designated Win95 x64 copy matches.
No configuration, guest media, sibling repository or unrelated changes belong
to this delivery. Actual-diff review checks all eight predicates, PPI call
order/void ABI, preserved checkpoint state assertions and retained independent
bounds. All 476 manifest hashes and documentation gates pass. Four mirror
locations lose eight predicates and eight XP-added lines; zero deleted-line
or context-3 hunk change. S23/T100 and the complete audit remain open.

| Artifact | SHA-256 |
| --- | --- |
| softpc32.exe | 8a3afb3c0de6d151fe02cabb47c7e8f966cb569fb7e93a4663c631e404c0a587 |
| softpc64.exe | bd69e83da7ed786512ad6378306e22700f82cfa84758ded5b2060cba338547bc |


## P9 DSP and PIC truth-only flags

Baseline d6e3a40a. Rechecked the P8 field-by-field consumer evidence against
current source and all src/test references. Remove only the ten DSP >1
canonicality predicates and PIC master >1 predicate. Two function points,
eleven predicates. The original truth/negation behavior and PIC's existing
ternary normalization remain. No declaration, caller, test or state change.
Keep transfer bounds, enums, EOI/Auto relationship, PIC sequence and ISR-depth
checks for independent review; do not infer a decision from adjacency.

| Mirror path | Before XP +added/-deleted/hunks | After |
| --- | --- | --- |
| host/src/nt_sbdsp.c | +539/-1049/33 | +534/-1049/33 |
| base/system/ica.c | +291/-528/53 | +291/-528/53 |

Method: pinned XP, LF-normalized bytes, Git-native no-index diff context 3.
Two production paths (+1/-6), no tests changed; five XP-added lines removed,
no deleted-line savings. PIC's operand shortens an existing line only.
Full cached dual-architecture build/unit/gate and publication pass; see below.
The full mirror audit remains open; prior generated coverage is unchanged.


### P9 continued audit while verification runs

MIDI restore's discard_sysex, channel sustain/sostenuto and per-note held/
sostenuto are five truth-only predicates. PruneMidiNotes uses negation;
RememberMidiMessage uses truth tests and copies held into sostenuto;
RestoreMidiNotes explicitly compares (note->sostenuto != 0) to the restore
phase and emits fixed pedal value 127, never the raw flag. DiscardSysEx is
only tested as a condition and reset/set as a flag. These are next-batch
withdrawal candidates. sb_midi_smoke's invalid-case 9 (sustain[0]=2) exclusively
requires the added canonicality behavior and should go with that withdrawal.
Cases 0..8 include genuine length/parser/velocity constraints and remain.
Velocity is emitted directly as message[2], so its <=127 check has a concrete
MIDI data-byte consumer, unlike the five flags. No MIDI production edit yet.

A scan of all mirror capture/restore helpers found five additional capture
functions whose only return expression is TRUE: serial_controller (com.c),
parallel_controller (printer.c), inport_mouse (mouse.c), pic (ica.c), pit
(timer.c). Manual body inspection confirms fixed field/array copying only;
PIT delegates to the existing void counter capture. The sole production
consumer of each is compat/devices/archive.c with archive-owned addresses;
its failure arms cannot run. These five success-only return contracts can
become void with declarations, the archive's ordered call sequence and test
call assertions migrated together. Value/state assertions remain independent.
This is a separate proven simplification candidate, not implementation or
whole-domain completion. The automatic scan was only a locator; source-body
and caller inspection supply the evidence.


Additional DSP caller audit: static StartDspTransfer has exactly four callers,
two passing Single and two Auto. Its mode!=Single && mode!=Auto rejection has
no production input source; this operand is a further withdrawal candidate,
independent of its meaningful transfer-status check. Do not remove
DmaDataToDsp's SBBlockSize bound by analogy: restore permits blockSize up to
0xffff, whereas normal low-byte commands assign only data. Restored write
state can subsequently combine that value with a high byte. The final buffer
size check therefore has a concrete restored-state path not excluded by the
current decoder. Keep it until any separately justified contract change;
normal command assignments alone do not prove its redundancy.

### P9 verified delivery

Both full cached builds pass. x64: 182 units in 102.78s, 15 gates in 5.96s;
x86: 182 units in 46.19s, 15 gates in 7.86s. All 394 pass, no integration
coverage claimed. Unchanged-source complete cached rebuilds pass. Old EXEs
are rejected by timestamp validation; new x64/x86 stamps are Dec 11 2026
15:26:47 / 15:26:51. Dual EXEs published; designated Win95 x64 copy matches.
No tests, ABI, configuration, media or unrelated paths changed. Actual source
diff review confirms exactly eleven removed predicates in two functions;
other neighboring checks and flag consumers remain unchanged. Git-native
XP diff loses five added lines, no deleted lines, context-3 hunks 86 -> 86.
All 476 mirror hashes and documentation gates pass. Full S23 audit remains
active, with no S/T closure claim.

| Artifact | SHA-256 |
| --- | --- |
| softpc32.exe | 6e4e36826c2f784017c294bb32d1b06f1509335bfa736f9c0e779089fa46a550 |
| softpc64.exe | 99b9bb2492abc669ea91571902412f00b6b99d12a87abead978b2fede5978e05 |


## P10 capture contracts and remaining proven flag checks

Baseline 4c9f907a. Implement P9's five success-only capture contracts as void
with the shared declarations, archive call sequence and test calls migrated.
Preserve serial host capture's early exit before parallel capture, and every
existing value/state assertion. Remove MIDI's five truth-only predicates and
only invalid-case 9 requiring sustain[0]=2 rejection; retain cases 0..8. Remove
StartDspTransfer's invalid-mode operand: all four static callers pass Single
or Auto. Its real status rejection remains. No alternative runtime path added.
Seven mirror function locations: five success-only contracts plus two guard
locations (MIDI five predicates, DSP one compound mode predicate).

| Mirror path | Before XP +added/-deleted/hunks | After |
| --- | --- | --- |
| base/comms/com.c | +419/-2574/69 | +418/-2574/69 |
| base/comms/printer.c | +217/-432/28 | +216/-432/28 |
| base/keymouse/mouse.c | +113/-223/16 | +112/-223/16 |
| base/system/ica.c | +291/-528/53 | +290/-528/53 |
| base/system/timer.c | +600/-762/64 | +599/-762/64 |
| host/src/nt_sbmid.c | +280/-423/12 | +275/-423/12 |
| host/src/nt_sbdsp.c | +534/-1049/33 | +534/-1049/33 |

Method: fixed XP, LF-normalized bytes, Git-native no-index diff context 3.
Full dual-architecture cached builds, all units/gates and publication pass; see below.
No whole-mirror completion; generated and other unresolved conditions stay open.


### P10 full non-generated line-control investigation (unresolved)

A fresh fixed-XP Git-native context-3 scan covers all 2,060 non-generated hunks.
380 hunks add only literal #line directives; 376 point exactly to the original
next physical XP line. This proves mapping equality only, NOT necessity. Four
nonmatching hunks remain unresolved: com.c#55, printer.c#9, time_day.c#18,
nt_sound.c#3. Do not count the 376 as retained final dispositions solely because
the line numbers match.

A separate whole-C/H scan found 469 candidate redundant #line directives.
Locator rule: parse #if/ifdef/ifndef stack with unique occurrence IDs and
branch ordinals; for two consecutive literal #line directives in the identical
stack (reset on include or nonliteral line directives), compare Ncurrent to
Nprevious + physical_line_distance - 1. Equality means removing the current
line may preserve the following logical line mapping. This is only a locator:
lexical comments/continuations, actual preprocessing configurations and exact
XP diff savings must be verified before any deletion. No line directive was
changed in P10. Frozen candidate positions are the P10 source body below;
proof/implementation stays open rather than declaring a category necessary.

| Path | Candidate physical lines |
| --- | --- |
| base/bios/bootstra.c | 48, 91 |
| base/bios/reset.c | 108, 113, 123, 169, 352, 393, 651, 671, 694, 715, 733, 757, 792, 806, 886, 899, 920, 945, 994 |
| base/bios/tape_io.c | 131, 305 |
| base/ccpu386/c_bsic.c | 309, 339 |
| base/ccpu386/c_main.c | 235, 764, 1482, 2256, 2280, 2322, 3652, 3670, 3683, 3776, 3794, 3807, 3824, 3851, 4245, 4264, 4304, 4389, 4631, 4701, 4721 |
| base/ccpu386/c_reg.c | 1422, 1609 |
| base/ccpu386/c_seg.c | 120, 310 |
| base/ccpu386/c_stack.c | 296 |
| base/ccpu386/c_xcptn.c | 202, 258, 314, 371, 432, 571 |
| base/ccpu386/ccpusas4.c | 1965 |
| base/ccpu386/fpu.c | 264 |
| base/comms/com.c | 182, 472, 497, 595, 644, 733, 775, 844, 854, 860, 887, 915, 938, 974, 991, 1114, 1118, 1135, 1984, 1991, 1999, 2006, 2043, 2124, 2128, 2193, 2220, 2232 |
| base/comms/printer.c | 127, 345, 363, 389, 432, 473, 485, 491, 495, 537, 587, 598, 625, 661, 677, 713, 717, 722 |
| base/comms/printer_.c | 75 |
| base/disks/fdisk.c | 1509, 1557, 1619, 1694, 1702, 1724, 1732, 1765, 1773, 1787, 1795 |
| base/disks/floppy.c | 186, 2049, 3012 |
| base/disks/floppy_i.c | 139, 258 |
| base/inc/base_def.h | 55 |
| base/inc/bios.h | 193, 204, 251, 315, 330, 335, 342, 370, 375, 380 |
| base/inc/config.h | 365, 390, 416 |
| base/inc/cpu4.h | 103 |
| base/inc/dma.h | 235 |
| base/inc/egagraph.h | 42, 92, 118 |
| base/inc/error.h | 308, 321 |
| base/inc/gfx_upd.h | 141, 280, 301 |
| base/inc/gvi.h | 177, 287 |
| base/inc/host.h | 50 |
| base/inc/host_com.h | 230, 240 |
| base/inc/host_lpt.h | 152 |
| base/inc/ica.h | 74, 79, 84 |
| base/inc/ios.h | 380, 397, 416 |
| base/inc/mouse_io.h | 950, 979, 1084, 1112 |
| base/inc/rs232.h | 184, 188, 208, 220, 224, 240, 263, 306, 311 |
| base/inc/sas.h | 466 |
| base/inc/suplib.h | 36 |
| base/inc/video.h | 86, 151, 195, 201 |
| base/inc/xt.h | 44 |
| base/keymouse/keyba.c | 171, 228, 426, 748, 761, 772, 859, 901, 1013, 1044, 1056, 1301, 1325, 1333, 1355, 1481, 1657, 1731, 1749, 1795, 1840, 2000, 2066, 2493, 2504 |
| base/keymouse/keybd_io.c | 172, 668, 674, 746, 946 |
| base/keymouse/mouse.c | 288, 325 |
| base/support/time_day.c | 96, 156, 168, 205, 218, 236, 268, 286, 324 |
| base/system/at_dma.c | 883 |
| base/system/cmos.c | 96, 529, 551, 595, 891 |
| base/system/ica.c | 198, 229, 524, 626, 633, 678, 733, 741, 749, 1091, 1445, 1450, 1832 |
| base/system/illegalp.c | 56, 65 |
| base/system/quick_ev.c | 299, 533, 547, 613, 648, 824, 833, 921, 1007 |
| base/system/rom.c | 455, 608 |
| base/system/timer.c | 79, 115, 120, 770, 1038, 1050, 1297, 1752, 1757, 1781, 1819, 1854, 1878, 2011, 2188, 2191, 2561 |
| base/system/timestrb.c | 118 |
| base/video/cga.c | 413, 612, 624, 647, 665, 732 |
| base/video/ega_prts.c | 1277, 1305, 1326, 1356, 1363, 1380, 1433, 2602, 2651 |
| base/video/ega_read.c | 212, 726, 743 |
| base/video/ega_vide.c | 132, 139, 436, 710, 714, 865, 930, 938, 1001, 1023, 1107, 1309, 1626, 1637, 1674, 1820, 1826, 1902, 2175, 2193, 2231, 2309 |
| base/video/ega_writ.c | 279, 468, 564 |
| base/video/gfx_updt.c | 271, 496, 556, 1125, 1132, 1833, 2497, 2569, 2690, 2836, 2910, 3000, 3111, 3220, 3336, 3365, 3373, 3436, 3478, 3486, 3516, 3524, 3644, 3699, 3728, 3765, 3790, 3806, 3903, 3927 |
| base/video/gvi.c | 188, 223, 263, 284, 295, 310, 340 |
| base/video/v7_video.c | 140, 296, 538 |
| base/video/vga_mode.c | 200, 283, 293, 360, 375, 385, 427, 532 |
| base/video/vga_prts.c | 568, 658, 718, 877, 883, 1272, 1282, 1302, 1312, 1322, 1332, 1342, 1394, 1934, 2314, 2365, 2481, 2634, 2662, 2867, 2881, 2909 |
| base/video/vga_vide.c | 702, 710, 733 |
| base/video/video.c | 106, 113, 136, 338, 360, 371, 403, 647, 756, 761, 774, 794, 809, 889, 898, 909, 913, 1106, 1215, 1228, 1248, 1263, 1314, 1323, 1345, 1801, 1857, 1863, 1873, 1895, 2242, 2303, 2343, 2358, 2564, 2568, 2576, 2750, 2888, 2939 |
| base/video/video_io.c | 57 |
| host/inc/cfpu_def.h | 31, 37, 45, 52, 64 |
| host/inc/error.h | 287 |
| host/inc/host_cpu.h | 39 |
| host/inc/insignia.h | 99, 109 |
| host/inc/nt_event.h | 50 |
| host/inc/nt_fulsc.h | 145 |
| host/inc/nt_uis.h | 118 |
| host/src/nt_cga.c | 51, 97, 122, 228, 236, 246 |
| host/src/nt_graph.c | 119, 441, 597, 770, 808, 877, 891, 895, 897, 914, 935, 1169, 1594, 1672, 1985, 2006, 2090, 2112, 2179, 2235, 2243, 2416, 2425, 2452 |
| host/src/nt_keycd.c | 452 |

P10 sources remain frozen through verification. These 469 candidates contribute zero delivered line/hunk savings in this round.


### P10 verified delivery

Seven mirror function points are simplified: five success-only capture
contracts, MIDI canonicality predicates and the impossible DSP mode rejection.
Git-native XP diff loses ten added lines, no deleted-line change; context-3
hunks 275 -> 275. Nine production paths +20/-33 (net -13); five test paths
+31/-32 (net -1). Thirty capture call assertions become calls while independent
state assertions remain; only the MIDI sustain=2 invalid-case is removed.
Actual-diff review verifies declaration/definition agreement, exact archive
call order and unchanged serial/parallel host failure propagation.

Both full cached builds pass. x64: 182 units in 103.91s, 15 gates in 5.88s;
x86: 182 units in 42.48s, 15 gates in 6.19s (394 passes). No integration run
claimed. Unchanged-source complete cached rebuilds pass. Timestamp checks
reject both old EXEs and accept Dec 11 2026 15:33:28 (x64) / 15:33:31 (x86).
Dual EXEs published; designated Win95 x64 copy matches. All 476 mirror hashes
and documentation checks pass. User media/configuration and unrelated work
are untouched. The 469 line-control candidates remain unimplemented; full
S23/T100 audit remains active.

| Artifact | SHA-256 |
| --- | --- |
| softpc32.exe | fdf7ab6d541d3eccfabf65ed1ed7b2a21012a1dde448978280474a4873c89137 |
| softpc64.exe | 29b7bdc8fc05cad0693bbae761ce1336fdca885bf39d31d45bba5c00719142f7 |


## P11 redundant line-control withdrawal

Baseline 0d6e5c23. Whole-mirror line-control scan identified 469 redundant
XP-added literal directives in 72 files. The comment/string-aware locator
first conservatively admitted 465 and excluded four crossing macro continuations.
Those four were then separately proven against every affected dependency-graph
configuration (60 per architecture). All 120 additional comparisons are equal.
Their P10 physical positions are fpu.c:264, gvi.h:287, mouse_io.h:1084 and
rs232.h:220; no upstream directive or source statement is removed.

The diagnostic before/after copies were preprocessing research inputs only;
production builds use the main worktree. Actual compile databases supplied
1,204 distinct C configurations (602 per architecture), all with identical
nonempty preprocessed lines and effective file/line mappings. This includes
expanded __LINE__/__FILE__, actual defines/includes/language settings, and
inactive-branch effects. Only date/time builtins were frozen; diagnostic roots
were normalized. Both dependency graphs cover all candidate paths.

The initial dispatcher also attempted GCC -E on 120 resource-compiler commands;
windres rejects that option. These are probe errors, NOT C passes. firmware.rc
contains three fixed RCDATA declarations and no includes/preprocessor inputs;
it and all three ROMs were separately verified byte-identical in the source
copies and main tree. No production fix or retry was needed for that mistake.

All 469 deletions were checked as XP-added against the pinned revision. Before
applying, each current main-tree file was byte-checked against the frozen P10
copy, and every after-copy was checked to equal only those literal deletions.
No statements, conditions, comments, includes, ABI or tests change. The removal
manifest is reproducible from the P11 commit's deleted #line lines; the following
table gives Git-native XP counts per path (LF-normalized, context=3).

**469 redundant directive points and 469 XP-added lines removed.** Across the
72 paths: +6791/-29539/1537 -> +6322/-29539/1553. Deleted-original-line count
is unchanged. Context-3 hunks increase by 16 because restored matching context
splits some old hunks; this is not a hunk reduction or a new semantic difference.
The completed build/test/publication evidence is recorded below; the independent
P11 delivery commit carries these changes.

| Path | Before XP +added/-deleted/hunks | After | Removed directives |
| --- | --- | --- | --- |
| base/bios/bootstra.c | +12/-28/5 | +10/-28/5 | 2 |
| base/bios/reset.c | +124/-864/31 | +105/-864/31 | 19 |
| base/bios/tape_io.c | +40/-254/15 | +38/-254/15 | 2 |
| base/ccpu386/c_bsic.c | +4/-1/3 | +2/-1/2 | 2 |
| base/ccpu386/c_main.c | +283/-461/72 | +262/-461/73 | 21 |
| base/ccpu386/c_reg.c | +5/-11/4 | +3/-11/2 | 2 |
| base/ccpu386/c_seg.c | +3/-0/3 | +1/-0/1 | 2 |
| base/ccpu386/c_stack.c | +10/-131/5 | +9/-131/5 | 1 |
| base/ccpu386/c_xcptn.c | +26/-53/13 | +20/-53/13 | 6 |
| base/ccpu386/ccpusas4.c | +80/-60/19 | +79/-60/19 | 1 |
| base/ccpu386/fpu.c | +20/-48/9 | +19/-48/9 | 1 |
| base/comms/com.c | +418/-2574/69 | +390/-2574/70 | 28 |
| base/comms/printer.c | +216/-432/28 | +198/-432/28 | 18 |
| base/comms/printer_.c | +22/-63/7 | +21/-63/7 | 1 |
| base/disks/fdisk.c | +161/-73/17 | +150/-73/17 | 11 |
| base/disks/floppy.c | +117/-2669/52 | +114/-2669/52 | 3 |
| base/disks/floppy_i.c | +54/-895/11 | +52/-895/11 | 2 |
| base/inc/base_def.h | +10/-66/3 | +9/-66/3 | 1 |
| base/inc/bios.h | +46/-256/7 | +36/-256/7 | 10 |
| base/inc/config.h | +13/-9/6 | +10/-9/6 | 3 |
| base/inc/cpu4.h | +9/-36/3 | +8/-36/3 | 1 |
| base/inc/dma.h | +23/-100/10 | +22/-100/10 | 1 |
| base/inc/egagraph.h | +14/-12/5 | +11/-12/5 | 3 |
| base/inc/error.h | +12/-17/3 | +10/-17/4 | 2 |
| base/inc/gfx_upd.h | +24/-32/9 | +21/-32/9 | 3 |
| base/inc/gvi.h | +31/-352/9 | +29/-352/9 | 2 |
| base/inc/host.h | +5/-8/3 | +4/-8/3 | 1 |
| base/inc/host_com.h | +10/-13/3 | +8/-13/3 | 2 |
| base/inc/host_lpt.h | +9/-19/3 | +8/-19/3 | 1 |
| base/inc/ica.h | +22/-59/7 | +19/-59/8 | 3 |
| base/inc/ios.h | +41/-370/7 | +38/-370/7 | 3 |
| base/inc/mouse_io.h | +16/-47/7 | +12/-47/7 | 4 |
| base/inc/rs232.h | +66/-417/14 | +57/-417/16 | 9 |
| base/inc/sas.h | +43/-479/16 | +42/-479/16 | 1 |
| base/inc/suplib.h | +4/-2/1 | +3/-2/1 | 1 |
| base/inc/video.h | +24/-117/9 | +20/-117/10 | 4 |
| base/inc/xt.h | +12/-33/4 | +11/-33/5 | 1 |
| base/keymouse/keyba.c | +389/-1195/77 | +364/-1195/80 | 25 |
| base/keymouse/keybd_io.c | +71/-643/22 | +66/-643/22 | 5 |
| base/keymouse/mouse.c | +112/-223/16 | +110/-223/16 | 2 |
| base/support/time_day.c | +69/-284/19 | +60/-284/19 | 9 |
| base/system/at_dma.c | +185/-121/35 | +184/-121/34 | 1 |
| base/system/cmos.c | +184/-216/25 | +179/-216/25 | 5 |
| base/system/ica.c | +290/-528/53 | +277/-528/53 | 13 |
| base/system/illegalp.c | +20/-233/7 | +18/-233/8 | 2 |
| base/system/quick_ev.c | +370/-179/39 | +361/-179/40 | 9 |
| base/system/rom.c | +73/-259/22 | +71/-259/22 | 2 |
| base/system/timer.c | +599/-762/64 | +582/-762/64 | 17 |
| base/system/timestrb.c | +8/-10/4 | +7/-10/4 | 1 |
| base/video/cga.c | +49/-284/20 | +43/-284/20 | 6 |
| base/video/ega_prts.c | +127/-635/48 | +118/-635/49 | 9 |
| base/video/ega_read.c | +79/-344/26 | +76/-344/28 | 3 |
| base/video/ega_vide.c | +224/-661/64 | +202/-661/66 | 22 |
| base/video/ega_writ.c | +44/-331/17 | +41/-331/17 | 3 |
| base/video/gfx_updt.c | +598/-3560/138 | +568/-3560/139 | 30 |
| base/video/gvi.c | +46/-61/11 | +39/-61/11 | 7 |
| base/video/v7_video.c | +25/-11/15 | +22/-11/15 | 3 |
| base/video/vga_mode.c | +67/-243/26 | +59/-243/27 | 8 |
| base/video/vga_prts.c | +335/-498/71 | +313/-498/72 | 22 |
| base/video/vga_vide.c | +75/-101/25 | +72/-101/25 | 3 |
| base/video/video.c | +329/-2990/74 | +289/-2990/75 | 40 |
| base/video/video_io.c | +9/-54/3 | +8/-54/3 | 1 |
| host/inc/cfpu_def.h | +20/-94/4 | +15/-94/4 | 5 |
| host/inc/error.h | +6/-31/3 | +5/-31/3 | 1 |
| host/inc/host_cpu.h | +18/-182/9 | +17/-182/9 | 1 |
| host/inc/insignia.h | +28/-54/4 | +26/-54/4 | 2 |
| host/inc/nt_event.h | +4/-2/2 | +3/-2/2 | 1 |
| host/inc/nt_fulsc.h | +16/-83/6 | +15/-83/6 | 1 |
| host/inc/nt_uis.h | +4/-2/2 | +3/-2/2 | 1 |
| host/src/nt_cga.c | +69/-2339/18 | +63/-2339/18 | 6 |
| host/src/nt_graph.c | +196/-731/67 | +172/-731/67 | 24 |
| host/src/nt_keycd.c | +24/-534/9 | +23/-534/9 | 1 |

No whole-mirror completion: generated semantic and other unproven differences remain in the continuing audit. S23 and T100 remain open.


## Current mirror-diff inventory (P58 verified)

P58 withdraws 33 difference points in 7 mirror files, reducing XP deltas by 54 lines.
The count covers all 476 paths, 260 identical and 216 differing after LF
normalization. Each row uses native Git -U3 against pinned XP without
whitespace ignoring, external diff or text conversion. Whole inventory
+27656/-62159/7367 -> +27617/-62144/7381. Historical hunk IDs remain frozen.
Individual necessity proofs and unresolved obligations remain separate.
The [ordered directory ledger](../etc/evidence/softpc/m9-t100-s23-dir.tsv)
records all file counts and Git hunk coordinates for this revision.
The deletion total corrects an older counting omission: 18 deleted comment
lines beginning --*/ appeared as ---*/ in the patch and were previously
excluded like file headers. Git --numstat confirms nt_sb.c 381 (was 376),
nt_sbdsp.c 1059 (1049), nt_sbfm.c 147 (145), nt_sbmid.c 424 (423). These
four sources are unchanged in P18; this is a baseline correction, not growth
or reduction from this batch. Earlier frozen point proofs remain separate.

| Mirror path | XP-added lines | XP-deleted lines | Context-3 hunks |
| --- | ---: | ---: | ---: |
| base/bios/bootstra.c | 9 | 28 | 5 |
| base/bios/cmos_bis.c | 2 | 6 | 1 |
| base/bios/equipmnt.c | 2 | 6 | 1 |
| base/bios/mem_size.c | 3 | 7 | 1 |
| base/bios/reset.c | 69 | 864 | 34 |
| base/bios/rom_basc.c | 2 | 6 | 1 |
| base/bios/slave_bs.c | 4 | 8 | 2 |
| base/bios/tape_io.c | 32 | 254 | 15 |
| base/ccpu386/bound.c | 2 | 5 | 1 |
| base/ccpu386/c_bsic.c | 1 | 1 | 1 |
| base/ccpu386/c_bsic.h | 1 | 0 | 1 |
| base/ccpu386/c_debug.c | 47 | 0 | 4 |
| base/ccpu386/c_debug.h | 3 | 0 | 1 |
| base/ccpu386/c_intr.c | 20 | 43 | 9 |
| base/ccpu386/c_main.c | 238 | 461 | 66 |
| base/ccpu386/c_main.h | 4 | 17 | 3 |
| base/ccpu386/c_mem.h | 8 | 18 | 3 |
| base/ccpu386/c_oprnd.h | 29 | 14 | 10 |
| base/ccpu386/c_page.c | 23 | 186 | 12 |
| base/ccpu386/c_page.h | 2 | 23 | 1 |
| base/ccpu386/c_reg.c | 2 | 11 | 1 |
| base/ccpu386/c_reg.h | 2 | 14 | 1 |
| base/ccpu386/c_stack.c | 8 | 131 | 4 |
| base/ccpu386/c_stack.h | 4 | 12 | 2 |
| base/ccpu386/c_tlb.c | 66 | 107 | 5 |
| base/ccpu386/c_tsksw.c | 10 | 9 | 5 |
| base/ccpu386/c_xcptn.c | 20 | 53 | 13 |
| base/ccpu386/c_xfer.c | 3 | 20 | 2 |
| base/ccpu386/c_xtrn.c | 1 | 1 | 1 |
| base/ccpu386/call.c | 12 | 34 | 7 |
| base/ccpu386/ccpupig.h | 1 | 154 | 1 |
| base/ccpu386/ccpusas4.c | 76 | 60 | 19 |
| base/ccpu386/ccpusas4.h | 1 | 1 | 1 |
| base/ccpu386/cpu4gen.h | 435 | 1562 | 2 |
| base/ccpu386/fpu.c | 18 | 48 | 9 |
| base/ccpu386/in.c | 2 | 4 | 1 |
| base/ccpu386/into.c | 2 | 4 | 1 |
| base/ccpu386/intx.c | 2 | 4 | 1 |
| base/ccpu386/iret.c | 2 | 5 | 1 |
| base/ccpu386/jmp.c | 6 | 16 | 3 |
| base/ccpu386/lgdt.c | 6 | 8 | 3 |
| base/ccpu386/lidt.c | 4 | 6 | 2 |
| base/ccpu386/lldt.c | 1 | 1 | 1 |
| base/ccpu386/lxs.c | 10 | 20 | 5 |
| base/ccpu386/mov.c | 5 | 0 | 1 |
| base/ccpu386/ntstubs.c | 6 | 8 | 2 |
| base/ccpu386/ntthread.c | 16 | 0 | 1 |
| base/ccpu386/out.c | 2 | 3 | 1 |
| base/ccpu386/ret.c | 2 | 5 | 1 |
| base/ccpu386/sgdt.c | 4 | 6 | 2 |
| base/ccpu386/shld.c | 1 | 1 | 1 |
| base/ccpu386/shrd.c | 1 | 1 | 1 |
| base/ccpu386/sidt.c | 4 | 6 | 2 |
| base/ccpu386/zfrsrvd.c | 22 | 2 | 4 |
| base/comms/com.c | 298 | 2574 | 71 |
| base/comms/printer.c | 138 | 432 | 31 |
| base/comms/printer_.c | 13 | 63 | 7 |
| base/comms/rs232_io.c | 7 | 18 | 4 |
| base/cvidc/ev_glue.c | 4 | 4 | 3 |
| base/cvidc/j_c_lang.h | 2 | 5 | 1 |
| base/cvidc/sas4gen.h | 108 | 385 | 1 |
| base/cvidc/sevid000.c | 460 | 495 | 110 |
| base/cvidc/sevid001.c | 417 | 446 | 96 |
| base/cvidc/sevid002.c | 573 | 603 | 192 |
| base/cvidc/sevid003.c | 654 | 684 | 222 |
| base/cvidc/sevid004.c | 647 | 677 | 232 |
| base/cvidc/sevid005.c | 636 | 666 | 177 |
| base/cvidc/sevid006.c | 698 | 728 | 227 |
| base/cvidc/sevid007.c | 911 | 941 | 236 |
| base/cvidc/sevid008.c | 666 | 696 | 195 |
| base/cvidc/sevid009.c | 405 | 435 | 133 |
| base/cvidc/sevid010.c | 753 | 783 | 235 |
| base/cvidc/sevid011.c | 546 | 576 | 175 |
| base/cvidc/sevid012.c | 614 | 644 | 183 |
| base/cvidc/sevid013.c | 665 | 695 | 248 |
| base/cvidc/sevid014.c | 779 | 809 | 239 |
| base/cvidc/sevid015.c | 620 | 650 | 234 |
| base/cvidc/sevid016.c | 572 | 645 | 207 |
| base/cvidc/sevid017.c | 440 | 598 | 143 |
| base/cvidc/sevid018.c | 461 | 616 | 157 |
| base/cvidc/sevid019.c | 594 | 912 | 171 |
| base/cvidc/sevid020.c | 599 | 670 | 153 |
| base/cvidc/sevid021.c | 672 | 702 | 164 |
| base/cvidc/sevid022.c | 730 | 760 | 175 |
| base/cvidc/sevid023.c | 461 | 491 | 117 |
| base/cvidc/sevid024.c | 458 | 488 | 140 |
| base/cvidc/sevid025.c | 644 | 674 | 180 |
| base/cvidc/sevid026.c | 573 | 603 | 160 |
| base/cvidc/sevid027.c | 503 | 533 | 148 |
| base/cvidc/sevid028.c | 640 | 670 | 164 |
| base/cvidc/sevid029.c | 508 | 538 | 152 |
| base/cvidc/sevid030.c | 339 | 360 | 106 |
| base/cvidc/sinit011.c | 442 | 460 | 22 |
| base/cvidc/sinit012.c | 706 | 736 | 34 |
| base/cvidc/sinit013.c | 720 | 747 | 55 |
| base/cvidc/vglfunc.c | 5 | 0 | 1 |
| base/disks/diskbios.c | 54 | 924 | 24 |
| base/disks/fdisk.c | 141 | 73 | 15 |
| base/disks/fla.c | 106 | 105 | 11 |
| base/disks/floppy.c | 61 | 2669 | 32 |
| base/disks/floppy_i.c | 30 | 895 | 12 |
| base/disks/gfi.c | 27 | 57 | 12 |
| base/disks/gfi_mpty.c | 26 | 29 | 3 |
| base/inc/base_def.h | 7 | 66 | 3 |
| base/inc/bios.h | 27 | 256 | 8 |
| base/inc/cga.h | 6 | 30 | 3 |
| base/inc/cmos.h | 2 | 10 | 1 |
| base/inc/config.h | 5 | 9 | 3 |
| base/inc/cpu4.h | 6 | 36 | 4 |
| base/inc/cpu_vid.h | 2 | 13 | 1 |
| base/inc/debug.h | 4 | 270 | 1 |
| base/inc/dma.h | 17 | 100 | 9 |
| base/inc/dsktrace.h | 3 | 19 | 2 |
| base/inc/egacpu.h | 20 | 255 | 5 |
| base/inc/egagraph.h | 6 | 12 | 5 |
| base/inc/egamode.h | 2 | 3 | 1 |
| base/inc/egaports.h | 6 | 12 | 2 |
| base/inc/egaread.h | 2 | 4 | 1 |
| base/inc/egavideo.h | 6 | 26 | 3 |
| base/inc/emm.h | 12 | 57 | 7 |
| base/inc/equip.h | 3 | 55 | 1 |
| base/inc/error.h | 10 | 17 | 4 |
| base/inc/floppy.h | 12 | 37 | 7 |
| base/inc/gendrvr.h | 2 | 2 | 1 |
| base/inc/gfi.h | 1 | 1 | 1 |
| base/inc/gfx_upd.h | 14 | 32 | 9 |
| base/inc/gispsvga.h | 1 | 5 | 1 |
| base/inc/gmi.h | 4 | 14 | 2 |
| base/inc/gvi.h | 22 | 352 | 8 |
| base/inc/host.h | 3 | 8 | 3 |
| base/inc/host_com.h | 7 | 13 | 3 |
| base/inc/host_lpt.h | 6 | 19 | 2 |
| base/inc/host_sas.h | 2 | 173 | 1 |
| base/inc/hunter.h | 1 | 596 | 1 |
| base/inc/ica.h | 15 | 59 | 8 |
| base/inc/idetect.h | 2 | 17 | 1 |
| base/inc/ios.h | 32 | 370 | 8 |
| base/inc/keyba.h | 1 | 15 | 1 |
| base/inc/mouse.h | 2 | 14 | 1 |
| base/inc/mouse_io.h | 10 | 47 | 7 |
| base/inc/ppi.h | 2 | 3 | 1 |
| base/inc/printer.h | 5 | 15 | 2 |
| base/inc/quick_ev.h | 41 | 1 | 3 |
| base/inc/rs232.h | 40 | 417 | 17 |
| base/inc/sas.h | 35 | 479 | 18 |
| base/inc/sndblst.h | 2 | 1 | 2 |
| base/inc/suplib.h | 2 | 2 | 1 |
| base/inc/tape_io.h | 2 | 5 | 2 |
| base/inc/timer.h | 5 | 5 | 4 |
| base/inc/timeval.h | 1 | 2 | 1 |
| base/inc/trace.h | 3 | 9 | 2 |
| base/inc/vgaports.h | 157 | 1175 | 30 |
| base/inc/video.h | 13 | 117 | 8 |
| base/inc/xt.h | 9 | 33 | 5 |
| base/inc/yoda.h | 2 | 19 | 2 |
| base/keymouse/keyba.c | 262 | 1195 | 69 |
| base/keymouse/keybd_io.c | 43 | 643 | 18 |
| base/keymouse/mouse.c | 101 | 223 | 16 |
| base/keymouse/ppi.c | 28 | 27 | 7 |
| base/support/ios.c | 44 | 171 | 20 |
| base/support/time_day.c | 34 | 284 | 16 |
| base/system/at_dma.c | 136 | 121 | 19 |
| base/system/cmos.c | 160 | 216 | 23 |
| base/system/dummy_nt.c | 3 | 7 | 1 |
| base/system/ica.c | 234 | 528 | 46 |
| base/system/idetect.c | 18 | 158 | 9 |
| base/system/illegalp.c | 13 | 233 | 7 |
| base/system/quick_ev.c | 350 | 179 | 42 |
| base/system/rom.c | 47 | 259 | 23 |
| base/system/timer.c | 476 | 762 | 60 |
| base/system/timestrb.c | 6 | 10 | 4 |
| base/system/unexp_nt.c | 3 | 8 | 2 |
| base/video/cga.c | 25 | 284 | 15 |
| base/video/ega_dmmy.c | 2 | 6 | 1 |
| base/video/ega_mode.c | 5 | 9 | 4 |
| base/video/ega_prts.c | 41 | 635 | 18 |
| base/video/ega_read.c | 49 | 344 | 18 |
| base/video/ega_vide.c | 119 | 661 | 47 |
| base/video/ega_writ.c | 28 | 331 | 12 |
| base/video/egawrtm0.c | 22 | 81 | 17 |
| base/video/egwrtm12.c | 26 | 84 | 20 |
| base/video/gfx_updt.c | 336 | 3493 | 102 |
| base/video/gvi.c | 33 | 61 | 11 |
| base/video/v7_ports.c | 3 | 7 | 2 |
| base/video/v7_video.c | 7 | 11 | 4 |
| base/video/vga_mode.c | 45 | 243 | 26 |
| base/video/vga_prts.c | 226 | 496 | 39 |
| base/video/vga_vide.c | 40 | 101 | 14 |
| base/video/video.c | 219 | 2990 | 86 |
| base/video/video_io.c | 6 | 54 | 3 |
| host/inc/cfpu_def.h | 15 | 94 | 4 |
| host/inc/error.h | 5 | 31 | 3 |
| host/inc/host_cpu.h | 16 | 182 | 9 |
| host/inc/host_def.h | 6 | 7 | 5 |
| host/inc/host_hfx.h | 2 | 219 | 1 |
| host/inc/host_inc.h | 2 | 43 | 1 |
| host/inc/host_rrr.h | 1 | 1 | 1 |
| host/inc/insignia.h | 23 | 54 | 4 |
| host/inc/nt_cga.h | 1 | 4 | 1 |
| host/inc/nt_event.h | 2 | 2 | 2 |
| host/inc/nt_fulsc.h | 11 | 83 | 6 |
| host/inc/nt_graph.h | 14 | 96 | 7 |
| host/inc/nt_sb.h | 25 | 20 | 4 |
| host/inc/nt_uis.h | 2 | 2 | 2 |
| host/src/nt_cga.c | 54 | 2339 | 16 |
| host/src/nt_ega.c | 46 | 528 | 13 |
| host/src/nt_graph.c | 130 | 731 | 59 |
| host/src/nt_keycd.c | 18 | 534 | 8 |
| host/src/nt_munge.c | 25 | 1 | 5 |
| host/src/nt_sb.c | 147 | 381 | 16 |
| host/src/nt_sbdsp.c | 530 | 1059 | 33 |
| host/src/nt_sbfm.c | 20 | 147 | 7 |
| host/src/nt_sbmid.c | 246 | 424 | 12 |
| host/src/nt_sbmxr.c | 42 | 0 | 5 |
| host/src/nt_sound.c | 16 | 144 | 10 |
| host/src/nt_vga.c | 42 | 568 | 10 |


### P11 five-part delivery evidence

Both complete cached Ninja/ccache production/test builds pass, followed by all
182 unit tests and 15 required gates per architecture (394 passing cases).
No desktop/native-audio or guest-media integration suite is claimed for this
small-five batch. The meaningful focused proof is the 1,204 C preprocessing
comparisons plus 120 separate affected macro-continuation configurations;
these establish unchanged code/source locations, not whole-mirror minimality.

- x64 unit: 114.59 seconds, all passed.
- x64 gates: 8.09 seconds, all passed.
- x86 unit: 61.14 seconds, all passed.
- x86 gates: 8.15 seconds, all passed.

Unchanged-source complete rebuilds refresh both compiler timestamps. The old
published EXEs are rejected as negative controls; new EXEs pass the timestamp
gate. Transactional dual-EXE publication succeeds and the designated Win95 x64
copy is hash-identical. No INI, guest media or other session's changes are part
of this delivery. Actual-diff review verifies 72 production mirror paths,
+0/-469 lines, all literal XP-added #line deletions; zero test paths changed.
Non-mirror production paths are unchanged. The reviewed mirror manifest and
current inventory are updated; 476 mirror hashes and documentation gates pass.
Scratch retirement after delivery is limited to this task's disposable child
after joining its owned jobs; other sessions' build children are retained. S23 and T100 remain open.

| Artifact | SHA-256 |
| --- | --- |
| softpc32.exe | 4c568c9e71b9785f1f500ecac151306cb306cff424d35c7388bc9134b82f05bd |
| softpc64.exe | 07bc6c93b73549af7c6f9738c8947106f1bc9b3f2d2f5f5c3f1bbe5837ec01cd |

Freshness x64: -- Published build timestamp: Dec 11 2026 16:00:02

Freshness x86: -- Published build timestamp: Dec 11 2026 16:00:06


## P12 cross-conditional line-control audit

Baseline 739f6f16. Follow the current mirror inventory, rather than declaring
file families complete. The first-ten-file source review rechecks c-files and
the slave PIC correction: CMakeLists.txt reads c-files into actual CCPU targets;
ccpupig.c, c_getset.c and nop.c are absent from the admitted subset. The retained
three list omissions preserve that existing selection (S13 restored the other
six workers). c_main.c's 90h handler performs NOP directly. These are build
selection differences, not runtime defense. D11_int is installed at BIOS BOP
72h/73h/74h/76h/77h. Its slave ISR path masks the serviced line, then must send
20h to ICA1_PORT_0=A0h. ica_outb consumes odd A1h as OCW1/IMR and even A0h
with value 20h as OCW2 -> ica_eoi. Retain this one repair: reverting it changes
PIC state, not just failure presentation. No sibling project changes.

The CMOS count operand remains a separately unresolved semantic point:
initialization/reset write zero; rtc_tick consumes phases 0/1/17 and advances
modulo 18; archive.c reads raw U32 into the signed field before restore.
The count is not an array index. Whether rejecting noncanonical serialized
phases is a required product contract remains unproved; raw-input possibility
alone is not promoted to a final retention proof. No CMOS edit in this batch.

P11's locator deliberately required identical conditional scope. Ignoring that
filter finds 1,371 arithmetic candidates across 83 files; this is a candidate
set, NOT 1,371 proven redundancies. Testing the first ten candidate C files
against all four actual translation-unit configurations finds some deletions
shift live line mappings. The incremental probe leaves each such directive unchanged for now,
records its first mismatch below, and rechecks the final combined
accepted deletion set against all four baselines. The next three C files
(com.c, printer.c, rs232_io.c) pass their whole candidate sets. Ten files have
accepted deletions; c_stack.c, c_tlb.c and zfrsrvd.c remain unchanged.

Diagnostic copies only, in owned build scratch. Actual compile database
options/include paths are preserved, original source directories supply quoted
includes, date/time builtins are frozen and only the diagnostic main-file path
is normalized. Compare every nonempty preprocessed line and its effective
file/line; expand __LINE__/__FILE__ normally. No included C-file consumers of
these paths exist in src/test. Final combinations match all 52 configurations
(four per each of 13 files, including the three unchanged files). The initial
40-case all-candidate batch had 10 differences; these are diagnosed line-map
counterexamples, not passing results or production failures.

Implementation deletes only 144 verified XP-added literal #line directives in
ten main-tree files. Check each main file against its frozen before bytes,
and each after copy against exactly the approved deletions. No C statements,
conditions, comments, declarations, ABI or tests change. Across affected files,
XP-native counts +1119/-4725/255 -> +975/-4725/261: 144 fewer added lines,
unchanged original deletions, six more context-3 hunks from regrouping. Whole
inventory above is refreshed; the ten-file boundary triggers the small-five evidence below.

| Mirror path | Removed directive points | Before XP +added/-deleted/hunks | After |
| --- | ---: | --- | --- |
| base/bios/reset.c | 30 | +105/-864/31 | +75/-864/34 |
| base/bios/tape_io.c | 5 | +38/-254/15 | +33/-254/15 |
| base/ccpu386/c_intr.c | 1 | +23/-43/9 | +22/-43/9 |
| base/ccpu386/c_main.c | 4 | +262/-461/73 | +258/-461/73 |
| base/ccpu386/c_reg.c | 1 | +3/-11/2 | +2/-11/1 |
| base/ccpu386/ccpusas4.c | 2 | +79/-60/19 | +77/-60/19 |
| base/ccpu386/lgdt.c | 2 | +8/-8/3 | +6/-8/3 |
| base/comms/com.c | 54 | +390/-2574/70 | +336/-2574/72 |
| base/comms/printer.c | 41 | +198/-432/28 | +157/-432/31 |
| base/comms/rs232_io.c | 4 | +13/-18/5 | +9/-18/4 |

### P12 historical unresolved directives requiring XP line calibration

The next-batch calibration section below now resolves these 19 points; this
table preserves the P12 observations rather than overriding current status.

Positions are P11 physical lines; effective lines below are before -> after
removing the directive in an actual x64 compile configuration. Each case
changes a live preprocessed source record. This proves a difference from the
current mapping, NOT that the current mapping is correct or must be retained.

| Mirror path | Physical directive line | Effective source line before -> after | First affected text |
| --- | ---: | --- | --- |
| base/ccpu386/c_main.c | 1106 | 1110 -> 1109 | `break;` |
| base/ccpu386/c_main.c | 1230 | 1234 -> 1233 | `break;` |
| base/ccpu386/c_main.c | 1245 | 1249 -> 1248 | `break;` |
| base/ccpu386/c_main.c | 1539 | 1541 -> 1540 | `break;` |
| base/ccpu386/c_main.c | 1570 | 1572 -> 1571 | `break;` |
| base/ccpu386/c_main.c | 1580 | 1576 -> 1578 | `case 0xb3: instp32328 = BTR; goto TYPE0FAB;` |
| base/ccpu386/c_main.c | 1723 | 1721 -> 1720 | `break;` |
| base/ccpu386/c_main.c | 1756 | 1754 -> 1753 | `break;` |
| base/ccpu386/c_main.c | 1789 | 1787 -> 1786 | `break;` |
| base/ccpu386/c_main.c | 2211 | 2202 -> 2205 | `;;` |
| base/ccpu386/c_main.c | 4641 | 4806 -> 4805 | `CCPU_GR[(3)] = ((0));` |
| base/ccpu386/c_stack.c | 379 | 467 -> 466 | `if ( CCPU_MODE[0] == 0 )` |
| base/ccpu386/c_tlb.c | 284 | 241 -> 240 | `static void deal_with_pte_cache_hit ();` |
| base/ccpu386/c_tlb.c | 370 | 317 -> 318 | `IU32` |
| base/ccpu386/c_tlb.c | 442 | 386 -> 385 | `{` |
| base/ccpu386/c_tlb.c | 512 | 456 -> 455 | `{` |
| base/ccpu386/c_tlb.c | 784 | 728 -> 727 | `{` |
| base/ccpu386/c_tlb.c | 825 | 769 -> 768 | `{` |
| base/ccpu386/zfrsrvd.c | 4877 | 4864 -> 4863 | `if (CCPU_FLAGS[9])` |

The remaining cross-conditional candidates, semantic hunks and generated obligations remain open; no whole-mirror completion is claimed.


P12 counter-review correction: comparing those witnesses to pinned XP rejects
"preserve the current line map" as a sufficient necessity argument. For example,
c_main.c's observed break maps to 1110 before but XP's break is at 1109;
c_stack.c's GET_OPERAND_SIZE condition is XP line 466, not the current 467;
c_tlb.c's deal_with_pte_cache_hit declaration is XP line 240, not 241;
zfrsrvd.c's GET_IF condition is XP line 4863, not 4864. In these witnesses the
candidate deletion moves toward the XP position. Other witnesses (for example
c_main.c's 0xb3 case at XP 1576) move away from the correct original position.
Thus all 19 remain unresolved pending original-location calibration across
both CPU profiles; they are NOT 19 final retention proofs. The delivered
144-deletion set preserves all current records and introduces none of these
pre-existing mapping errors. This correction leaves production changes and
the current inventory counts unchanged; the ongoing full audit must resolve
these mapping differences rather than preserve them merely for compatibility.


### P12 ten-file delivery evidence

Both complete cached Ninja/ccache builds pass. All 182 unit tests and 15 gates
per architecture pass (394 cases); no desktop/native-audio or guest-media
integration run is claimed. Unchanged-source full rebuilds refresh timestamps;
the previous published EXEs fail the negative freshness control and both new
EXEs pass. Transactional dual publication and the designated Win95 x64 copy
are hash-verified. Focused preprocessing proof and its limitations are above.
The 19 counterexamples remain unresolved against XP, not retained-by-test.

- x64 unit: 107.67 seconds, all passed.
- x64 gates: 7.78 seconds, all passed.
- x86 unit: 56.91 seconds, all passed.
- x86 gates: 8.60 seconds, all passed.

Actual-diff self-review: ten production mirror paths, +0/-144 lines, all literal
XP-added #line removals; zero non-mirror production or test paths changed.
Manifest verification covers all 476 bodies. The current inventory's 218 rows
sum to +30150/-62898/6994; 258 paths remain identical after LF normalization.
The independent P12 commit carries this batch. Other sessions, user INI and
media remain untouched; cleanup is limited to joined S23-owned scratch.
S23/T100 remain open and the complete audit is not claimed finished.

| Artifact | SHA-256 |
| --- | --- |
| softpc32.exe | a887b02c7bac96c0464f7de900baabe9199de3233491ff6c570a5174c9a52ac1 |
| softpc64.exe | c223c737660693446d62d0688e25cdce9ea589bcb4a8ff46bd795c92a7cf45e4 |

Freshness x64: -- Published build timestamp: Dec 11 2026 16:20:27

Freshness x86: -- Published build timestamp: Dec 11 2026 16:20:31


## P13 XP calibration: initial four-file stage

Baseline 42d133a5. P12's 19 unresolved directives are now calibrated against
pinned XP source preprocessed with the same actual headers/defines as each
supported CCPU profile on x86/x64. Original XP and diagnostic copies remain
research inputs under build only; production source is changed directly in
this worktree. No generated production source or external build dependency.

The critical distinction is whole-set calibration, not individually preserving
old mappings. Remove all eleven listed c_main.c directives together: their
interactions balance the SPC486/#else arms. Also remove c_stack.c's one and
c_tlb.c's six. Each 386 configuration keeps the relevant current mappings;
each 486 configuration corrects them toward XP. For matching source blocks,
608 c_main, 109 c_stack and 178 c_tlb records per 486 host configuration change
from wrong to exact XP lines; there are no worsened matches. These counts use
exact preprocessed-text matching blocks of at least eight records, not an
assertion that unmatched/new local code has an original XP counterpart.

zfrsrvd.c's isolated deletion was rejected: it shifts the 386 interrupt call
from correct XP 4858 to 4876. Instead replace both #line 4852 and #line 4858
with one #line 4828 immediately before DoNpxException, the exact XP position
of that function. The shared position serves both CPU profiles; SFELLOW's
single excluded statement is replaced by one #error line and needs no extra
line reset at that location. This fixes 23 matched records on each 486 host
configuration and 17 on each 386 host configuration; no matched XP-line
distance worsens. Nine matched records after the existing two-line invalid-IRQ
return still have that older +2 shift; this batch does not claim to repair all
line mappings in the file or to justify that separate runtime check.

A separate final proof compares every nonempty preprocessed line (including
headers, pragmas and expanded __LINE__/__FILE__) after removing only compiler
line-marker records. Both complete before/after token streams match in all
16 actual translation-unit configurations. Date/time builtins are frozen and
only the diagnostic main-source path is normalized. Thus changing diagnostic
locations introduces no code/token or ABI change. Main source bytes are checked
against the frozen baseline before applying exactly the reviewed changes.

| Mirror path | Change | XP before +added/-deleted/hunks | XP after |
| --- | --- | --- | --- |
| base/ccpu386/c_main.c | Remove 11 controls | +258/-461/73 | +247/-461/66 |
| base/ccpu386/c_stack.c | Remove 1 controls | +9/-131/5 | +8/-131/4 |
| base/ccpu386/c_tlb.c | Remove 6 controls | +72/-107/11 | +66/-107/5 |
| base/ccpu386/zfrsrvd.c | Merge two controls into one | +24/-2/4 | +23/-2/4 |

Affected-file totals +363/-701/93 -> +344/-701/79: 19 fewer XP-added lines,
14 fewer context-3 hunks, unchanged original deletions. Twenty old controls
become one replacement (18 pure removals and one two-to-one consolidation):
19 net difference points removed. Four production paths change +1/-20; no
test or other production paths change. The current whole-mirror inventory
above and reviewed hashes are updated. These four files were the initial stage of the owner's ten-file cadence;
the next section completes the remaining six files and triggers small five.
At that initial stage published P12 EXEs remained unchanged. All broader semantic/generated obligations
remain open; this is not S23/T100 closure.


## P13 next-six-file audit and ten-file boundary

The next candidate C files in the current inventory are diskbios.c, fdisk.c,
fla.c, floppy.c, floppy_i.c and keyba.c. Delete 195 additional redundant
cross-conditional literal #line directives. Every deletion is checked against
XP's native diff as locally added; after-copy bytes equal only those expected
deletions. All 24 actual compilation configurations (x86/x64, both CCPU
profiles) produce identical complete preprocessed records, including effective
file/line and expanded __LINE__/__FILE__. There are no direct included-C-file
consumers in src/test. This proof covers the directive changes only, not the
separate HDD predicate simplification below. No file-wide necessity claim.

### HDD duplicate negative-command predicate

Production chain: devices/archive.c restores archive->hdd through
softpc_device_snapshot_restore_hdd. The wire field is a U32 copied into the
signed active_command member; the decoder's valid table has ten entries,
including NULL at index zero. snapshot_decode_active_command already returns
NULL for every negative command before indexing. The enclosing expression
then rejects NULL when active_command != 0; that condition is necessarily true
for every negative integer. Thus the additional outer active_command < 0 is
strictly redundant for the entire signed domain, not only for observed tests.
The decoder is local, reads a const table and has no side effects. Removing
the short-circuit duplicate changes neither rejection nor valid state writing.
Selected-drive bounds and all decoder checks remain unchanged.

Delete that outer predicate and join the remaining selected-drive bounds on
one line. This removes one more XP-added line. The existing checkpoint test
loops over all ten valid command IDs, checks round-trip values, and rejects
-1 and 10; keep every assertion because they verify the independent decoder
boundary, not an exclusive demand for the redundant outer check. No new test,
replacement guard, alternate route or compatibility behavior is introduced.

| Mirror path | Directive points removed | XP before +added/-deleted/hunks | XP after |
| --- | ---: | --- | --- |
| base/disks/diskbios.c | 22 | +80/-924/25 | +58/-924/24 |
| base/disks/fdisk.c | 8 | +150/-73/17 | +141/-73/15 |
| base/disks/fla.c | 6 | +117/-105/13 | +111/-105/11 |
| base/disks/floppy.c | 51 | +114/-2669/52 | +63/-2669/31 |
| base/disks/floppy_i.c | 17 | +52/-895/11 | +35/-895/12 |
| base/keymouse/keyba.c | 91 | +364/-1195/80 | +273/-1195/69 |

Six-file totals +877/-5861/198 -> +681/-5861/162. With the preceding four
files, P13 totals +1240/-6562/291 -> +1025/-6562/241: 215 fewer XP-added
lines, 50 fewer context-3 hunks and unchanged original-line deletions. Net
points: 214 redundant line controls plus one duplicate predicate. Ten production
mirror paths change +2/-217; tests and non-mirror production are unchanged.
The complete current inventory and hashes above are refreshed. Small five
verification at the admitted ten-file boundary is recorded below. All other
unresolved hunks remain open.


### P13 ten-file delivery evidence

Both complete cached Ninja/ccache builds pass. All 182 unit tests and 15 gates
per architecture pass (394 cases). The first x64 unit run timed out in
checkpoint_smoke at 8.02 seconds with no assertion diagnostic; its isolated
rerun passed in 4.11 seconds and the complete unchanged-source rerun passed
(checkpoint 5.73 seconds). This establishes the successful rerun, not a proven
cause for the first timeout. No test threshold or production code was changed
to obtain the rerun. No desktop/native-audio or guest-media integration run
is claimed by this small-five delivery.

- x64 unit: 55.33 seconds, all passed.
- x64 gates: 8.49 seconds, all passed.
- x86 unit: 49.85 seconds, all passed.
- x86 gates: 7.62 seconds, all passed.

Unchanged-source full rebuilds refreshed both timestamp-bearing objects.
The previous published EXEs failed the freshness negative control; new EXEs
passed. Transactional dual publication and the designated Win95 x64 copy
are hash-verified. Source review confirms the ten files exactly match the
reviewed copies: +2/-217, comprising only line controls and the single HDD
predicate above. No test or non-mirror production path changed. The 218-row
current inventory sums to +29935/-62898/6944; all 476 manifest bodies are
verified. User INI/media and other-session work remain untouched.

| Artifact | SHA-256 |
| --- | --- |
| softpc32.exe | 5147e83986ab741daaa6d2b04de04f01d67a724a85a2284b0fdd7644ce9b3e22 |
| softpc64.exe | 91370c19ff8e724ca01c9e3b1a598c3335c9289b8b1ade92ed6749f849db6d3e |

Freshness x64: -- Published build timestamp: Dec 11 2026 16:40:59

Freshness x86: -- Published build timestamp: Dec 11 2026 16:41:03

The independent P13 delivery contains this batch. Owned jobs are joined before
S23 scratch retirement; unrelated build children remain untouched. S23/T100
stay open; this increment does not complete the whole-mirror audit.

### Further predicate investigation after P13 source freeze

fdisk.c selected_drive lower-bound validation remains a separate candidate:
capture derives only -1/0/1 from pseldrv; archive.c reads/writes the signed
member through DEVICE_U32; restore's sole final consumer maps every negative
to NULL and indexes drives only for nonnegative values. The >=2 guard protects
the real two-element index. No other selected_drive consumer was found in
src/app-softpc or test/app-softpc. The < -1 predicate is not changed in P13;
its complete disposition and XP accounting belong to the next batch.

fla.c's four sense-slot full flags, interrupt_line, interrupt_pending, busy
and ndma_enabled checks also remain candidates, not accepted retention proofs.
Observed consumers use truth tests in fla.c; the only external busy consumer
is time_day.c's !fla_busy. Writers and restore copies have been identified.
Complete type/conversion and all-consumer proof is still required before
withdrawing these predicates; no current changes or savings are claimed.


## P14 initial four-file stage: HDD/FDC/MIDI predicate withdrawal

Baseline d45aebc9. Three mirror source paths and one exclusive-test path
are changed; this is four of the owner's ten modified code/test paths before
small five, not a new completed P. No non-mirror production change or new
compatibility route. Published EXEs remain P13.

### HDD selected-drive lower bound (one predicate)

archive.c's restore calls softpc_device_snapshot_restore_hdd(&archive->hdd).
DEVICE_U32 copies the signed selected_drive value without another consumer;
all production capture writers derive -1/0/1 from NULL/drives[0]/drives[1].
The sole restored use is selected_drive < 0 ? NULL : &drives[selected_drive].
Thus every negative is already a safe absent-drive representation; < -1 only
rejects noncanonical encodings. Remove it, leaving >=2 to protect the actual
array index. Decoder checks for active_command remain separate and intact.
Search of src and test finds no other selected_drive use, escape, or test
assertion requiring this rejection. This removes a predicate but zero XP diff
lines, because the remaining upper-bound check occupies the same added line.

### FDC truth-only flags (eight predicates)

Production archive.c restores its fdc member through restore_fdc. The wire map
uses DEVICE_U8 for sense slots, interrupt_line, interrupt_pending, busy and
ndma_enabled. base_def.h defines half_word as IU8 and boolean as IBOOL;
insignia.h defines IBOOL as int. Every possible wire byte therefore converts
exactly; no narrowing changes truth. Whole-src/test searches of fdc_sis_slot,
fdc_int_line, fdc_interrupt_pending, fla_busy and fla_ndma identify all uses:

- Four slot .full members: capture/restore, assignment of 0/1 at reset/seek,
  and the Sense Interrupt Status truth test before consuming its result pair.
  The slot number, not .full, indexes the four-member array.
- fdc_int_line: capture/restore, clear/set writes and !/&& tests gating IRQs.
- fdc_interrupt_pending: capture/restore, TRUE/FALSE writes and the truth test
  controlling ica_clear_int in fla_clear_int.
- fla_busy: capture/restore, TRUE/FALSE assignments and time_day.c's !fla_busy
  before motor-off servicing; no additional external consumer.
- fla_ndma: capture/restore, TRUE/FALSE assignments and !fla_ndma deciding the
  DMA/NDMA command path. No arithmetic, bit packing, address escape or table
  indexing consumes these flags.

Delete all eight >1 predicates (four sense plus four named flags). Preserve
the existing assignments and truth interpretation, with no new normalization.
No dedicated invalid-flag test exists. Keep checkpoint's real SPECIFY/reset/
restore checks and fdc_smoke. Bounds on command/result counts, drive_selected
and NDMA counts/sizes are not withdrawn: actual reads/writes use command_count
and result_count as array subscripts; drive_selected reaches gfi_change;
NDMA count is a buffer subscript and sector_size controls its flush threshold.
This is not a claim that every bound or endpoint is fully validated: inclusive
limits and cross-field relations still require separate point-level review.

### MIDI output duplicates (four check points)

Production restore: archive.c -> restore_sb -> restore_sb_midi. Realtime and
note velocity are stored bytes, never indexes or lengths. RealtimePending's
only active consumer is SendMidiRequest; it calls softpc_sb_midi_write with
one byte before applying its successful-0xff reset. RestoreMidiNotes emits
velocity as byte 2 of a fixed three-byte note message; its other uses are
zero/truth checks and zero writes. RememberMidiMessage's velocity writer
receives successfully validated messages, and channel/key are independent.

Both production emission paths call compat/sb_midi.c ->
lib_audio_midi_output_send_short -> audio_midi_short_pack. The existing Lib
entry rejects invalid statuses/counts and every data byte >=0x80 before any
native send. The explicit one-byte status table excludes F9/FD. A value F0
selects the existing SysEx entry, whose count>=2 check rejects the one-byte
input. Failures return through MidiResult/SbGetStatus; no accepted invalid
native message, buffer index or alternate output path follows these values.

Delete the mirror's early realtime rejection, its complete velocity-only
validation loop and both data-byte validation loops (short and SysEx).
The existing Lib short-pack/SysEx validators reject bytes >=0x80 before native
submission. SendMidiRequest calls RememberMidiMessage only after successful
submission; therefore malformed archived key bytes never index MidiNotes.
While incomplete, these bytes are only retained/copied: appending uses the
separate retained capacity checks, not a data byte as an index. Remove the
now-unused local loop variable i as well. This changes when an invalid snapshot reports failure,
without changing valid snapshots or adding host validation. The three mirror
assertions demanding early failure (realtime FD, velocity 128, SysEx data 80)
are exclusive to those checks: delete those cases, renumber the six remaining parser
cases, and retain all valid message/pause/resume/partial-snapshot tests.
Parser bounds, running-status/length relations and remaining prefix checks remain
unresolved independently; they are not justified solely by remaining tests.

### Current accounting and verification boundary

- base/disks/fdisk.c: +141/-73/15 -> +141/-73/15.
- base/disks/fla.c: +111/-105/11 -> +107/-105/11.
- host/src/nt_sbmid.c: +275/-423/12 -> +264/-423/12.

Totals for these three mirror paths: +527/-601/38 -> +512/-601/38.
Thirteen check points at three functions removed; XP-added lines decrease
by fifteen, deleted-original lines and context-3 hunks do not change. Mirror
source +4/-19; test +4/-7. No other production path changes. Current full
inventory and three manifest hashes are updated. Focused dual-architecture verification passes: FDC and checkpoint (two tests
per architecture), then mirror MIDI, Compat MIDI, Lib MIDI packing and Win32
MIDI output (four tests per architecture after the final loop withdrawal).
Twelve distinct architecture/case results pass. x64 disk checks took 12.63s,
x86 6.17s; final x64 MIDI checks 0.22s, x86 0.21s. Prior MIDI focused checks
also passed before the additional loop withdrawal. No full suite, integration,
EXE publication or P commit is claimed yet; small five awaits ten files.
The whole audit remains open, including generated and composite conditions.


## P14 FM/Mixer withdrawal and ten-file boundary

Whole-src/test searches resolve both remaining restore filters through real
production state owners. FM Status is a BYTE: ResetFM writes 06, data-mask
reset writes 00, timers OR C0/A0, and FMStatusRead copies the byte to the guest.
Its only other production reads test bits 40/20; it never determines a host
array index, length or pointer. Remove the low-bit and high-flag pattern
rejections (two checks) and their temporary flags variable. The production
capture writes only those original reachable states; rejecting other copied
status bytes has no independent product requirement.

MixerState is written by ResetMixer and MixerAddrWrite with the original five
enumerators. Capture/restore copy the selected byte. Its only semantic reads
are MixerDataRead/MixerDataWrite switch dispatches; unmatched values take no
case, with no index or pointer use. Its production I/O caller initializes
*data to FF before dispatch, so an unmatched read retains the original
no-device value rather than exposing uninitialized output. Remove the extra selected-range rejection
(one compound check). Existing reserved-volume-bit and unknown-address tests
remain valid and unchanged. This is neither new mixer emulation nor a host
fallback; all original switch behavior remains intact.

Both restores now only copy fields, so change their single declarations and
all callers to void instead of retaining a meaningless success-only contract.
nt_sb.c preserves mixer -> FM -> MIDI -> DSP restore ordering: first two calls
are unconditional copies, remaining MIDI/DSP failures still propagate before
gain application. No alternate restore path. Whole-src/test search finds only
this production caller and the owning FM/Mixer tests.

Remove FM's final artificial 256-value valid/invalid restore enumeration and
Mixer's artificial invalid-selected enumeration. Preserve the FM transition
matrix (2 low-bit states x 4 timer states x 256 register indices x 256 data
values), live reset and restored-index checks; preserve Mixer gain, register,
reserved-bit and valid snapshot checks. Their successful restore calls become
statements; assertions on the actual restored state remain. No new tests are
needed to mirror the removed conditions.

XP counts for this stage: nt_sbfm.c +30/-145/7 -> +24/-145/7;
nt_sbmxr.c +48/-0/5 -> +45/-0/5; nt_sb.c +147/-376/16 unchanged.
This stage removes three check points and two success-only return contracts,
nine XP-added lines, zero XP-deleted lines and zero context-3 hunks.
The caller/declaration changes are contract coherence, not claimed line savings.

P14 cumulative: sixteen checks in five functions and two success-only return
contracts withdrawn; XP-added diff decreases by 24 lines, deletions and hunks
unchanged. Six mirror sources +9/-33; one non-mirror production declaration
+2/-2; three tests +8/-29. Ten changed code/test paths meet the owner's cadence.
Current full inventory is +29911/-62898/6944, covering 476 paths with 218
differing and 258 identical. Manifest hashes are refreshed. Small-five verification and publication
are recorded below; the independent P14 carries this complete batch. The whole audit,
including generated and unresolved compound conditions, remains open.


### P14 continuing generated-code investigation (no changes)

The sinit011 latch getter illustrates the remaining zero-fill obligation:
its local slot receives an IU32 write, then is read as full IUH into r20 and
returned. The C_Video vector's GetVideolatches member is typed IU32 and the
get_latch macros assign to IU32 latchval, but vglfunc declares the generated
symbol IHPE and the generated symbol itself returns IUH. Direct searches find
its definition, generated j_ address and vector initializer only; this alone
does not close the indirect-register/continuation contract. No zero-fill is
removed or counted by P14. Other scalar getters and mixed generated hunks
still require complete dataflow proof; neither current tests nor a narrowed
public consumer alone prove every native-width read harmless.


### P14 small-five delivery evidence

Both full cached Ninja/ccache builds pass, followed by all 182 unit cases and
15 gates per architecture (394 cases). Initial targeted HDD/FDC/MIDI proof is
recorded above; full-suite FM/Mixer checks retain real transition/restore and
gain semantics. No integration, desktop or native-audio run is claimed.

- x64 unit: 109.14 seconds, all passed.
- x64 gates: 7.63 seconds, all passed.
- x86 unit: 53.93 seconds, all passed.
- x86 gates: 7.69 seconds, all passed.

Unchanged-source full rebuilds refresh both timestamp-bearing objects; old
published EXEs fail the negative freshness control and new EXEs pass. Dual
transactional publication and the designated Win95 x64 copy are hash-verified.
Actual-diff self-review confirms six mirror sources (+9/-33), one Compat
header (+2/-2), three tests (+8/-29); no other production path, user INI/media
or other-session change is included. Six changed mirror XP counts sum
+752/-1122/66 -> +728/-1122/66. Current 218 differing rows sum
+29911/-62898/6944; all 476 local manifest bodies verify. This delivery removes
16 checks and two success-only return contracts; 24 fewer XP-added lines,
no change to XP-deleted lines or context-3 hunks. Ten code/test files satisfy
the owner cadence. Owned terminal jobs/scratch are retired after evidence
promotion; other build children are preserved. S23/T100 remain open.

| Artifact | SHA-256 |
| --- | --- |
| softpc32.exe | e3b26ac48e5579f05780b39f1e6925bb86121476febef0994f5b28a10f5182f7 |
| softpc64.exe | 75609285e7ad9cfe3750b3ed318ee215b37f989617bf573603a4201b72d6adc2 |

Freshness x64: -- Published build timestamp: Dec 11 2026 16:56:55

Freshness x86: -- Published build timestamp: Dec 11 2026 16:56:59


## P15 initial four-file stage: CMOS/PIC/PIT state canonicality

Baseline 4f1966a0. All three production restores are consumed by device
archive restore; their file maps copy values directly (CMOS count/PIC phase
U32, PIT new_count U16 and trigger U32). Whole-src/test searches below resolve
specific consumers rather than treating a file-supplied value as sufficient
reason for arbitrary canonicality checks. No signature, ABI or state owner
changes; four code/test paths accumulate toward the ten-file boundary.

### CMOS negative count (one operand)

The only cmos_count operations are initialization/reset to zero, archive
capture/restore, rtc_tick's switch and (++cmos_count) % 18. No count is an
index or shift operand. For every negative int, increment cannot overflow;
its first remainder is in [-17,0], and at most seventeen further ticks reach
zero. Remove only the <0 predicate; retain the >=18 guard for now. The upper
range includes INT_MAX, whose increment is a real signed-arithmetic issue;
whether rejecting all other noncanonical positive values is necessary remains
unresolved. Do not replace the original arithmetic or add normalization.
The selected_index bounds remain because restore forms &cmos[index], later
used by actual port reads/writes. No dedicated negative-count test exists.
This operand removal changes no XP line count because >=18 shares its line.

### PIC initialization phase (one compound check)

sequence[adapter] is private IS32 state, initialized -1; actual ICW writers
set 2,3,4 or0. The only semantic consumer is ica_outb's switch(sequence[adapter]),
with no array index, pointer, length or arithmetic use. Its original default
performs no work and then follows normal unlock. ICW1 sets sequence=2 before
this switch and can begin a new initialization regardless of prior phase.
Thus the restore-side < -1 / >4 / ==1 rejection only demands a canonical
encoding; it supplies no independent product behavior. Remove its three lines.
Keep ISR depth bounds separately: original code uses those depths in progress
and time-decay array access; their exact configuration/endpoint obligations
remain separate, not automatically discharged by this observation.

checkpoint_smoke's invalid phase {-2,1,5} loop exists only to require that
rejection: remove the array and loop (seven lines). Keep every real ICW-step
archive/write/read/restore sequence, continuation-to-initialized assertion,
base/mask/mode assertions and the legitimate power-on -1 case.

### PIT comparison-only state (three checks)

Search every newCount, trigger and bcd use in timer.c and src/test:
newCount has AVAILABLE/USED writes, capture/restore and only equality tests
against AVAILABLE (including the latch-status ternary). trigger has LEVEL/EDGE
writes, capture/restore and only equality with LEVEL in WtComplete. Neither
is indexed, shifted, dereferenced or used in arithmetic. Their noncanonical
values already follow the existing non-AVAILABLE/non-LEVEL path; no substitute
normalization is needed. Remove both membership checks.

bcd is written from the guest control word's bit zero. Its consumers compare
against BCD to choose conversion/modulo or OR it into the byte latchstatus.
Conversion functions receive counter bytes/counts, not bcd as a pointer or
index. OR plus narrowing to unsigned char is defined for all stored values;
there is no bcd-driven shift or array access. Remove its BINARY/BCD membership
check. All valid archive and timer behavior remains unchanged. No dedicated
new_count/trigger/bcd canonicality assertion was found in App tests.

Retain mode/read_load checks pending separate review: they are left-shifted
in latchStatus. Retain state/action decoder checks and current_counter range;
those consumers select function pointers and the timers array. This stage
claims no complete disposition for their compound conditions.

### Accounting and verification

- cmos.c: +179/-216/25 -> +179/-216/25.
- ica.c: +277/-528/53 -> +274/-528/53.
- timer.c: +582/-762/64 -> +579/-762/64.

Three-file totals +1038/-1506/142 -> +1032/-1506/142. Five check points
(one CMOS operand, one PIC compound check, three PIT membership checks), six
fewer XP-added lines, unchanged original deletions and context-3 hunks.
Mirror source +2/-8; one test +0/-7; no non-mirror production changes.
Current full inventory and manifest hashes are updated. Focused x86/x64
PIT, IRQ, CMOS-device and checkpoint tests pass (four per architecture).
x64 took 14.15s and x86 5.06s, including checkpoint 7.04s/4.66s. Full small five waits
for six further changed code/test files; EXEs remain published P14 and no
new commit/publication is claimed. The whole audit remains open.


## P15 mouse/communications withdrawal and ten-file boundary

Mouse loadsainterrupts has exactly four roles: initialize/reset to five,
capture/restore, compare >0, and decrement only inside that positive branch.
All whole-src/test references are in mouse.c plus snapshot tests. The wire
member is U32 and the original counter int; any supported conversion result
is either positive (decrement cannot underflow) or nonpositive (not decremented).
It is never an index, allocation count or shift. Remove the >5 canonicality
check and only the mouse_smoke assignment-to-six/early-rejection assertion.
Keep the real five-burst limit, reset, count-four archive roundtrip and PIC
pending-count observations unchanged. Button/delta/toggle checks remain
separate unresolved numeric-consumer obligations, not accepted by category.

Printer controller state is assigned only READY/OUT/OUTA by original reset,
port and event transitions; restored int32 narrows into the original IU8
array. Every use is a switch or equality comparison. No state byte is a host
index, pointer or length. Remove its READY..OUTA membership check.
The two event fields have the same signed 64-bit width as q_ev_handle (host_qev.h
LONGLONG) on both supported hosts: no x86 truncation. They are only assigned,
captured/restored or passed to delete_q_event. That original path masks handle
with 0xf to index a 16-bucket table, searches by full handle equality, and does
nothing when absent. Zero has its existing no-op; sign is not a queue tag.
Queue restore itself admits nonzero signed handles. Therefore the two printer
negative-handle rejections add an unsupported sign restriction, not ownership
or range safety. Remove both; no replacement search or cleanup is introduced.

Printer restore now only copies registers/state/handles. Make its declaration,
implementation and all consumers void. archive.c preserves serial controller,
serial host, parallel controller, parallel host order and all host failures;
checkpoint keeps valid port/controller roundtrip assertions after the plain
restore statement. There is no exclusive invalid-printer-state test.

Serial com_critical is private int storage. Its only semantic predicate is
!=0. The only live increment is com_recv_char's guarded !is_com_critical path,
so it always increments zero; reset writes zero. The decrement macro has no
consumer anywhere in src/test. Thus negative values are simply busy and cannot
reach decrement/increment overflow. Remove the restore-side negative rejection;
no normalization is added. Retain baud_index bounds: actual TX_delay/RX_delay
lookups use that index directly. No dedicated negative-critical test exists.

This stage changes six further code/test files (checkpoint was already counted
in the first stage), reaching ten: six mirror sources, two Compat files and
two tests. Additional five checks and one success-only contract withdrawn;
XP-added lines decrease by ten, deleted-original lines/hunks stay unchanged.
mouse.c +110/-223/16 -> +109/-223/16; printer.c +157/-432/31 ->
+149/-432/31; com.c +336/-2574/72 -> +335/-2574/72.

P15 totals: ten checks plus one success-only return contract; six mirror
sources +4/-20, two non-mirror production files +5/-5, two tests +1/-10.
Six affected mirror XP counts +1641/-4735/261 -> +1625/-4735/261.
Full current inventory +29895/-62898/6944, 218 differing/258 identical paths.
Manifest hashes and full inventory are refreshed. Small-five verification and
publication pass as recorded below. All wider audit obligations, including
generated code and the owner-expanded non-defensive differences, remain open.


### P15 delivery evidence

Both complete cached Ninja/ccache builds pass, including the unchanged-source
rebuild. x64: 182/182 units (106.03 s), 15/15 gates (6.48 s).
x86: 182/182 units (47.48 s), 15/15 gates (6.58 s). All 394 cases pass
on the first full run; initial eight focused cases passed separately. This is
small five; no integration-suite or guest-desktop run is claimed.

The unchanged-source rebuild refreshes the product timestamps to Dec 11 2026
17:10:32 (x64) and 17:10:35 (x86). Each old published EXE fails the timestamp
control; each new candidate passes. Both repository EXEs are published and
match their candidates; the designated Win95 x64 copy matches the same x64
hash. User configuration and guest media remain untouched.

- softpc32.exe SHA-256: `8b15e5b2c16114a9c3c2442a77ed7d48a320282ffec7cabd4cb6fecc9bdc3c4e`.
- softpc64.exe SHA-256: `f6eb3f0f964e90a67f5100777d510f7a1c4e2ba9a31c41f7d1434fa697308786`.

Actual-change review covers all ten code/test paths, six manifest rows and
the refreshed inventory. Declaration/implementation/callers agree for the
parallel restore return change; restore ordering and independent failures
remain intact. Only exclusive rejection assertions are removed. Documentation
governance and whitespace checks pass. P15 is the independent implementation
delivery; S23 and T100 stay open and the next ten-file accumulation starts
after this batch. Owned jobs finish before scratch cleanup; other sessions'
changes and build children remain untouched.


## P16 generated local zeroing: first three-file stage

Baseline 88c9d277. This follows the expanded all-difference scope. Current
other-session changes in Compat lifecycle and its test are excluded. The
34 generated files contain 262 memset sites before this stage. A bounded
source scan identifies 21 root entries with no native-width local-slot access;
that is a candidate filter, not proof. Full byte-use/control-flow review proves
14 of those entries do not read any initialized-by-memset byte before writing
it independently. Seven other candidates remain unresolved; no inference is
made for the other 241 zeroing sites from this filter.

### Removed points and concrete byte ownership

| File / root entries | Complete local write-before-read evidence |
| --- | --- |
| sevid000.c S_2095_RdMode0UnchainedByteRead | Slot 0 gets all four offset bytes from r3 before its shift; slot 1 gets its byte from r20 before the byte result read. No other slot byte is read. |
| sevid000.c S_2096_RdMode0UnchainedWordRead | Slot 0 gets its four offset bytes before both shifts. Slot 1 byte 0 and UOFF_15_8 byte 1 are independently written before the final IU16 read. No native-width local read occurs. |
| sevid000.c S_2111_DisabledRAMByteRead, S_2112_DisabledRAMWordRead, S_2113_DisabledRAMDwordRead | Slot 0 is only written. Slot 1 receives -1 through exactly the IU8/IU16/IU32 width subsequently read into r2; the unused remainder is never consumed. |
| sevid000.c S_2115_SimpleByteRead | Slot 0 receives IU32 offset before its IU32 read, explicitly widened into r20. Slot 1 receives the fetched byte before its byte result read. This does not claim the wider SimpleRead family is corrected or qualified. |
| sevid001.c S_2127_CGAMarkByte, S_2128_CGAMarkWord, S_2129_CGAMarkDword | The sole local slot gets IU32 r2 before all low/high dirty-bound branches. Every subsequent local read is IU32 of that same slot; branches cannot bypass its write. |
| sevid001.c S_2130_CGAMarkString | Slots 0/1 get IU32 r2/r3 before all length and dirty-bound reads. All reads are the same four bytes; branching skips no local write. |
| sevid001.c S_2135_Chain4MarkByte, S_2136_Chain4MarkWord, S_2137_Chain4MarkDword | Slot 0 gets IU32 r2 and is read as IU32 back into r2 before the existing UnchainedMark call. No remaining local read follows that call; other allocated slots are unused. |
| sevid001.c S_2138_Chain4MarkString | Slots 0/1 get IU32 r2/r3, then restore those same four-byte values before the existing UnchainedMarkString call. No local read follows the call. |

For each of the 14 exact bodies, enumerate every LocalIUH+index expression,
its byte mask and assignment/read position. Each read mask is covered by prior
writes. Every forward goto target stays within its root body and skips no local
write; there is no backedge. Actual local writes are unconditional statements,
not guarded by preceding conditional assignments to registers. LITTLEND uses
REGBYTE/REGWORD/REGLONG zero and UOFF_15_8 adds one on both supported hosts.
Other LocalIUH uses are only the existing bind/save/restore operations. There
is no slot pointer escape. Nested generated calls preserve the existing caller
frame; all four Chain4 wrappers finish their slot reads before that call.
This establishes the result for both host widths without assuming zero stack
memory or treating a passing test as necessity evidence.

Replace only each proven memset expression with the existing LocalStorage
binding form. Keep invocation-owned frames, caller pointer save/restore,
all original branches/register operations, and every other zeroing site.
The gate's fixed assertion of exactly 262 zeroings tests an implementation
count, not a storage contract: remove that assertion and print the measured
count instead. Keep its 34-frame/1062-entry bounds, per-entry binding checks,
capacity checks, save/restore checks and negative controls. It passes with
248 zeroing sites. No new implementation route or substitute state is added.

### Concrete retained counterexample

S_2088_RdMode0Chain2WordRead is not equivalent to the above entries. The live
read_mode0_evid Chain-2 vector selects it; read_word_ev_glue sets r3 from the
guest offset, sets GDP, and calls c_ev_read_ptr.w_read. The entry writes the
plane offset into slot 1 as IU32. For an even guest offset, L26_0if_f reads
that slot as IUH into r22, then dereferences rplane + r22. On x64, the slot's
upper four bytes participate in an actual host address; they are not masked
or narrowed first. Its existing memset supplies those bytes. This is a
production load chain explaining this specific retention, not a theoretical
invalid-state argument or a reason to retain every memset. x86's narrower
slot does not invalidate the shared x64 requirement.

The 21-candidate scan leaves S_2087, S_2089, S_2097, S_2101, S_2107, S_2108 and
S_2109 unresolved. Some contain narrower writes followed by wider reads;
complete bit-use/branch proof is still needed. The historical 364-hunk frozen
ledger is not mechanically decremented by 14: entry points and context hunks
are different units and compound hunks still need their remaining proofs.

### Current accounting and verification

- Removed semantic XP-difference points: 14 zeroing operations.
- sevid000.c: +497/-531/80 -> +497/-531/80.
- sevid001.c: +450/-478/66 -> +450/-478/66.
- Total XP line reduction: 0 added, 0 deleted; context-3 hunk reduction: 0.
  Required frame binding still differs from XP malloc on the same 14 lines;
  shorter source expressions are not counted as fewer XP-diff lines.
- Source delta: two mirror files +14/-14; gate +1/-2. Three accumulated paths;
  no Compat or unit-test source is changed by this batch.
- Full inventory refreshed: 476 paths, 258 identical, 218 differing,
  +29895/-62898/6944. The two local manifest hashes are updated.
- Existing focused VGA-frame, Chain-2, checkpoint and GDP tests plus storage
  and XP-mirror gates pass on both architectures: 6/6 each, 12 total. x64
  takes 15.91 s and x86 7.24 s. Both focused target builds pass. Documentation
  governance, byte-def/use proof and whitespace review pass. Tests cover the
  existing VGA/Chain-2/snapshot paths; the complete per-entry byte proof above,
  not this runtime subset, establishes all 14 removals. No publication or P16
  commit is claimed before the next ten-file small-five boundary. Owned focused
  job exited zero; its evidence is recorded here. Last published EXEs remain P15.


## P16 continuation: three zeroings and seven prefix line controls

A native-width scan enumerates all 248 remaining entry memsets. It is a
candidate finder, not a necessity classifier. Only S_2087, S_2107 and S_2108
pass its straight-line byte coverage and no-skipped-write filter. All three
are in sevid000.c. Their full body review supplies the missing conditional
write proof:

- S_2087_RdMode0Chain2ByteRead writes slot 0's byte, slot 1's IU32 offset,
  then slot 2's IU32 plane offset before any read of those bytes. The pointer
  conversion reads slot 2 as IU32 and widens explicitly; it does not consume
  the slot's high half. The final byte is written before reading it into r2.
- S_2107_RdMode1UnchainedByteRead writes slot 0's IU32 offset, slot 1's IU32
  latch and masked value, slot 2's IU32 comparison result and slot 3's byte.
  Slot 2's only conditional assignment is preceded immediately by full
  register assignments 24 and 8; the guard 24+8>32 || 8==0 is false. There
  is no intervening call or writer. Every read is within those written bytes.
- S_2108_RdMode1UnchainedWordRead repeats the same defined IU32 calculations
  for two addresses. Slots 2 and 4 have the same constant 24/8 guards. Both
  bytes of slot 3 are assigned before its final IU16 read; all other local
  reads consume already-written IU32 slots. No native-width local read occurs.

Remove these three memsets only; do not modify the original bitfield guards
or introduce new initialization. Together with the prior stage this removes
17 of 262 entry zeroings, leaving 245. The other scan outcomes (narrow-before-
wide read, branch-skipped assignment, unsupported expression) remain unresolved
until their actual value/control consumers are proved. S_2088's retained
pointer-address chain from the first stage remains concrete evidence for that
point alone. The first-stage four remaining narrow-read candidates S_2089,
S_2097, S_2101 and S_2109 are not withdrawn by this continuation.

### Redundant prefix line controls

A whole non-generated text-prefix comparison against pinned XP identifies
18 extra line directives in 15 files before each file's first other difference.
The locator walks exact LF-normalized source lines from file start; it permits
only an extra literal #line whose operand is the current original next-line
number. Removing those additions restores an exactly original prefix,
including comments, includes and conditional structure. Hence there is no
prior source displacement for these directives to repair. This extends the
previous consecutive-directive audit to file-start prefixes; a correct target
line is not evidence that the directive was necessary.

Implement seven C-file points now, reaching the owner ten-file boundary:

| File | Removed directive | XP + / - / hunks before -> after |
| --- | --- | --- |
| base/ccpu386/c_bsic.c | #line 139 | 2/1/2 -> 1/1/1 |
| base/ccpu386/c_seg.c | #line 80 | 1/0/1 -> 0/0/0 |
| base/ccpu386/mov.c | #line 97 | 6/0/2 -> 5/0/1 |
| base/video/cga.c | #line 5 | 43/284/20 -> 42/284/19 |
| base/video/ega_read.c | #line 5 | 76/344/28 -> 75/344/27 |
| base/video/ega_writ.c | #line 5 | 41/331/17 -> 40/331/16 |
| base/video/video_io.c | #line 20 | 8/54/3 -> 7/54/3 |

Both host architectures and both actual compile-command configurations per
file preprocess to identical C token streams: 28 before/after comparisons.
String/character literals are compared intact; scratch source filenames alone
are normalized to the real source name. Prefix equality to XP proves the
original source positions directly for every conditional choice in that
prefix. In mov.c the first directive sits in the non-SPC486 branch; removing
it also stops its inactive physical line from shifting the SPC486 path away
from XP. Later necessary line controls remain unchanged. No compiler flag,
macro, selected code or branch exclusion changes. c_seg.c now has no difference
from the pinned original, and its manifest disposition becomes identical.

Eight other files with eleven prefix directives remain recorded candidates,
not implemented or accepted: cpu_vid.h:93; egamode.h:12; gfx_upd.h:53,58;
rs232.h:22,23; sas.h:95; video.h:4,42; host_inc.h:27; nt_sbmid.c:6. These
numbers are original target operands, not shifted physical positions. Their
header/resource configurations still need direct verification.

### Ten-file accounting and pending delivery

This continuation removes three zeroing points plus seven line-control points:
ten logical points, seven fewer XP-added lines, unchanged XP-deleted lines,
six fewer context-3 hunks. P16 cumulative: 17 zeroings plus seven line controls,
24 points; nine mirror sources +17/-24, one check script +1/-2. All ten paths
are in this batch; unrelated lifecycle production/test and performance-proposal
changes are excluded. Full inventory: 476 paths, 259 identical/217 differing,
+29888/-62898/6938. All nine local hashes and c_seg's identical disposition
are refreshed. The initial 12 focused cases remain evidence for the first
stage; complete cached builds, units/gates, fresh publication and independent
P16 commit/push are pending. Initial process inspection suggested a shared
build tree, but reading its live job script confirms the other session builds
its own source tree. Our full verification now runs in the main worktree. Its
uncommitted lifecycle inputs remain outside our source commit; publication
provenance must be resolved against the final committed source state.


### P16 full verification, publication provenance pending

Both full cached main-worktree builds pass. x64: 182/182 units (119.79 s),
15/15 gates (8.08 s). x86: 182/182 units (59.88 s), 15/15 gates (8.35 s).
All 394 pass on the first full run. The unchanged-source rebuild refreshes
compiler timestamps to Dec 11 2026 17:32:14 (x64) and 17:32:19 (x86);
each old published EXE fails the negative control and each candidate passes.
No integration or desktop run is claimed. Exact-diff review reconstructs
all nine mirror files from 88c9d277 using only the 17 named memset-expression
withdrawals and seven named line deletions; all reconstructed bodies match.
All 476 local manifest hashes and 217 current differing-file totals match.
Documentation governance and whitespace checks pass.

The verification input identities remain unchanged after tests. This includes
the other session's uncommitted lifecycle.c/lifecycle.h/lifecycle_smoke.c
changes already present during the build. Those paths and its performance
proposal are excluded from this P. Do not publish a candidate while claiming
it represents only the committed base plus P16 if those production inputs
remain uncommitted. Its separate validation job has now also exited zero, including its recorded
cross-architecture checks; its source changes are still uncommitted. Our
main-tree verification job has exited zero. Publication/commit/push are still pending,
and the last publication remains P15.

### Next-batch evidence: repeated stdlib inclusion

Read-only follow-up verifies all 34 sevid000..030/sinit011..013 files have the
same complete prefix before their one explicit <stdlib.h> include. All 136
actual compile commands (both host widths and both CPU configurations for
all 34 files) reduce to four identical-option groups of 34 files. For each
group, preprocess the complete include prefix including j_c_lang.h with and
without that explicit stdlib include using -E -dD. Compare C tokens, macro
definitions and emitted pragmas, discarding only line markers. All four are
identical: the prior original host headers have already supplied the include's
contents. No target definition or compiler option is invented for this proof.

This is concrete redundancy evidence for that explicit include across the
34-file group, not a claim that malloc/free declarations are unnecessary or
that all generated header additions can disappear. No production file is
changed for this follow-up while P16 is at its ten-file delivery boundary.
P18 fixed-XP verification corrects this candidate: stdlib.h is original XP
content, so deleting it would increase mirror differences. Keep it. Redundancy
alone does not justify removing original content. The eight prefix-line-control
files remain candidates. Neither group is counted as removed here.


### P16 publication provenance resolved and delivery

The other session committed and pushed fd9889e17798eeac44888b20c2b8e8179b2d9487
as P17. Its changes are precisely the three lifecycle production/test inputs,
its separate performance proposal and its two EXEs. The input hashes match
those already tested in P16; no untested production change is introduced by
adopting that commit as the delivery parent. P16 stages none of those three
source/test files or the separate proposal. P16 retains its previously assigned
number; the next unused batch number is P18.

After the commit and empty index were observed, an unchanged-source full cached
rebuild refreshes timestamps again to Dec 11 2026 17:38:25 (x64) and 17:38:28
(x86). Each previously published EXE fails the freshness negative control and
each new candidate passes. Both repository EXEs are published, match their
candidates, and the designated Win95 copy matches the x64 hash. User INI and
media are untouched. The 394-test verification remains valid because the
recorded production/test inputs are unchanged. This completes the small-five
verification/publication requirements; the independent P16 commits and pushes
these nine mirror sources, one check script, manifest/inventory records and
both EXEs. Owned jobs are terminal before scratch cleanup; no other session's
build child is removed. Whole-mirror completion is still unproved.

- softpc32.exe SHA-256: `0ff0223c5159b61f524e1b5e8f6917ce1da9de9232828621fe91144d161d9838`.
- softpc64.exe SHA-256: `fa1136a89402ada66d192a505f8a4414687f5b63d7347afbca85f546ef6a29f0`.


## P18 redundant generated string includes

Baseline 5cf7cc35. Fixed XP contains stdlib.h, so the P16 redundancy finding
does not make that original include a removal candidate. A trial removal in
sevid000.c was immediately restored exactly to HEAD when the XP assertion
failed; no such deletion enters this batch.

The actual local additions are string.h in 31 generated files. Their entire
preceding include prefix is identical. All 124 real compile commands (31 files,
two host widths, two CPU profiles) reduce to four option groups. Preprocessing
the complete prefix through j_c_lang.h with -E -dD, with and without the added
string.h, yields identical tokens, macro definitions and pragmas after removing
only line markers: x64 860924/860920 tokens, x86 454630/454626. The earlier
original host headers already provide these declarations. No replacement
include, wrapper, conditional path or test-only behavior is introduced.

Remove only this single added include from sevid000..008 and sevid010: ten
source paths, ten logical points, production +0/-10. Native Git comparison
against fixed XP reduces added lines by ten; deleted lines and context-3 hunks
are unchanged. Whole inventory: +29878/-62916/6938, 476 paths, 259 identical
and 217 differing. The ten local manifest hashes and current rows are updated.
The other 21 string includes remain proven candidates for the next batch;
sevid009, sevid023 and sinit013 already have no such addition. Eight prefix
line-control files and the wider unresolved audit remain open. Both full cached
builds, all units/gates, fresh publication and independent P18 push are pending.

The independent full 476-file recalculation validates every fixed-XP and local
manifest hash and finds the historical 18-line counting omission described
in the current inventory. Native Git --numstat independently confirms all
four affected files. Corrected before/after: +29888/-62916/6938 to
+29878/-62916/6938. Thus P18 still removes exactly ten added lines and no
deleted lines or hunks; no change to those four sound sources is included.

### P18 completed verification and publication

Both full cached Ninja/ccache builds pass, followed by every unit and required
gate: x64 182/182 units (122.19 s), 15/15 gates (8.06 s); x86 182/182 units
(80.06 s), 15/15 gates (11.01 s). All 394 pass on the first run. No integration
or desktop coverage is claimed. Unchanged-source full rebuilds refresh compiler
timestamps to Dec 11 2026 17:53:30 (x64) and 17:53:36 (x86). Both old published
EXEs fail the freshness negative control and both candidates pass.

The existing publication transaction updates both repository EXEs. The
designated Win95 x64 copy matches its candidate. Configuration and media are
untouched. Exact-diff review reconstructs each of the ten sources from 5cf7cc35
by deleting only its one string.h line; all ten match. All 476 original/local
hashes and all 217 current differing-file rows are verified, including the
explicit historical counting correction. Documentation and whitespace checks
pass. P18 independently commits these ten sources, the manifest and two task
records, plus the two EXEs; no sibling or unrelated session paths are included.
All owned jobs are terminal before scratch cleanup. S23 and T100 remain open;
21 proven string-include candidates and other unresolved differences remain.

- softpc32.exe SHA-256: `f1e8fc927026f48fc44a55b9bff9dcd8fece43cb3c8024ccdacf25abc51ac733`.
- softpc64.exe SHA-256: `399d6189104472fd3430dbf5ebb4d90c3fcdb6563524de18f0317f9410667b47`.

## P19 generated include audit

From 67f9f20b, remove the single added string.h line in each of
sevid011, sevid012, sevid013, sevid014, sevid015, sevid016, sevid017, sevid018, sevid019, sevid020.
Each file matches the P18 prefix through j_c_lang.h. The four real compiler
option groups already supply the declarations before this redundant include.
Each pinned original has stdlib.h and lacks this added line. No body uses
__LINE__ directly. Reconstructing each file from the parent with that sole
line removed gives exactly its delivered text after LF normalization.

Ten logical points in ten mirror sources, +0/-10. Git -U3 against pinned XP
confirms one fewer added line per file with unchanged deletions and hunks.
All 476 local hashes checked before editing. The 207 untouched differing rows
carry forward from the previous inventory. +29878/-62916/6938 -> +29868/-62916/6938.
11 string.h candidates remain. Other unresolved points stay open.

Both full cached builds and unchanged-source rebuilds passed. Old EXEs failed
the timestamp check as expected. Published binaries match the candidates,
including the designated Win95 copy. No integration run.

- x64 passed 182 units in 136.67 s and 15 gates in 8.45 s. Fresh build Dec 11 2026 18:01:17.
- x86 passed 182 units in 67.17 s and 15 gates in 7.87 s. Fresh build Dec 11 2026 18:01:21.

- softpc32.exe SHA-256 `d365a9a6a37e8a1a142c7180d24cee4119d50cf0f1d50df00614b2396c6014af`
- softpc64.exe SHA-256 `e4e6c3c4ae28b9155cc99601ce4c23674b9343d7db54d1d9c92668367073a1da`

### Standard header and prefix audit

Compare every differing non-generated file against pinned XP for new direct
angle includes of string.h, stdlib.h, stdio.h, stddef.h, stdint.h, limits.h
or memory.h. Two additions match. Keep quick_ev.c's stdint.h because
ijc_calib and the timer conversions consume uint64_t. With the four actual
host/profile flags, GCC -fsyntax-only accepts the original working file and
rejects all four copies missing only this include with unknown type uint64_t.
This establishes the include dependency independently of timer semantics.

Removing vga_prts.c's string.h leaves the complete -E -dD output identical
in all four commands after dropping line markers and blank lines. The same
comparison passes for sinit012.c (four commands) and nt_sbmid.c's first
line control (eight commands). These withdrawals await a later batch.
An independent prefix walk allowing only extra #line directives whose operands
equal the next XP line confirms the eight P16 candidates and eleven directives.
The only compiled resource source, firmware.rc, references three ROMs and
includes none of these headers. Header C consumers still need verification.

## P20 generated include audit

From 25f066d9, remove the single added string.h line in each of
sevid021, sevid022, sevid024, sevid025, sevid026, sevid027, sevid028, sevid029, sevid030, sinit011.
Each file matches the P18 prefix through j_c_lang.h. The four real compiler
option groups already supply the declarations before this redundant include.
Each pinned original has stdlib.h and lacks this added line. No body uses
__LINE__ directly. Reconstructing each file from the parent with that sole
line removed gives exactly its delivered text after LF normalization.

Ten logical points in ten mirror sources, +0/-10. Git -U3 against pinned XP
confirms one fewer added line per file with unchanged deletions and hunks.
All 476 local hashes checked before editing. The 207 untouched differing rows
carry forward from the previous inventory. +29868/-62916/6938 -> +29858/-62916/6938.
One generated string.h candidate remains. Other unresolved points stay open.

Both full cached builds and unchanged-source rebuilds passed. Old EXEs failed
the timestamp check as expected. Published binaries match the candidates,
including the designated Win95 copy. No integration run.

- x64 passed 182 units in 124.95 s and 15 gates in 8.63 s. Fresh build Dec 11 2026 18:06:31.
- x86 passed 182 units in 68.15 s and 15 gates in 8.30 s. Fresh build Dec 11 2026 18:06:35.

- softpc32.exe SHA-256 `e5de49eeb9de5cce9318b7dba7491454b9110fee5c9fad004a02bd2d8364c861`
- softpc64.exe SHA-256 `f7ced4665d34ac907d58e66cd906564949f2e42971006cd06322fa209afda0e6`

## P21 prefix and include audit

Parent 52ccb096. The pinned XP prefix matches exactly through each named
line once the intervening extra directives are removed in source order.
Each removed operand already equals the next original line, before any
excluded body. Later controls after actual omissions remain in place.
The P16 prefix list supplies the original line numbers for all eleven.
The P19 full preprocessing comparisons cover nt_sbmid.c, vga_prts.c and
sinit012.c. Both string.h additions are absent from XP and their removal
leaves all definitions and C text available. All 31 generated string.h
additions are now withdrawn across P18 through P21.

Ninja dependencies account for all 747 C commands per host. For each host,
156 commands include at least one changed header. GCC -E -dD output with
the original and edited include directories agrees after normalizing the
scratch directory, dropping blank lines and removing line markers. Per host
the confirmed hit counts are sas.h 122, gfx_upd.h 54, video.h 34, cpu_vid.h 27,
egamode.h 18, rs232.h 6 and host_inc.h 2. The initial dependency parser missed
CRLF separators and the first trial redirected two uncopied directories.
Both trials were excluded. The corrected run used only the two header roots.
debug_memory.c used backslash include options and was rerun separately on
both hosts with those two directory separators normalized. Its sas.h hits
are included in the totals. The resource source has no affected header.

Thirteen logical points in ten source/header paths, +0/-13. All 476 hashes
checked. Recomputed rows against pinned XP with Git -U3 follow. The other
207 differing rows remain unchanged. A second full pass checked both hashes
for every path and recomputed every one of the 217 differing rows with Git
against the pinned blobs. +29858/-62916/6938 -> +29845/-62916/6934.

| File | Prior added/deleted/hunks | Current added/deleted/hunks |
| --- | --- | --- |
| base/cvidc/sinit012.c | 707/736/34 | 706/736/34 |
| base/inc/cpu_vid.h | 3/13/2 | 2/13/1 |
| base/inc/egamode.h | 4/3/1 | 3/3/1 |
| base/inc/gfx_upd.h | 21/32/9 | 19/32/9 |
| base/inc/rs232.h | 57/417/16 | 55/417/15 |
| base/inc/sas.h | 42/479/16 | 41/479/16 |
| base/inc/video.h | 20/117/10 | 18/117/8 |
| base/video/vga_prts.c | 313/498/72 | 312/498/72 |
| host/inc/host_inc.h | 4/43/1 | 3/43/1 |
| host/src/nt_sbmid.c | 264/424/12 | 263/424/12 |

Both full cached builds and unchanged-source rebuilds passed. Old EXEs failed
the timestamp check as expected. Published binaries match the candidates,
including the designated Win95 copy. No integration run.

- x64 passed 182 units in 126.44 s and 15 gates in 8.84 s. Fresh build Dec 11 2026 18:15:18.
- x86 passed 182 units in 67.46 s and 15 gates in 7.34 s. Fresh build Dec 11 2026 18:15:21.

- softpc32.exe SHA-256 `3ff659ffcfa9ae750a4d2660e5e4fcefb426bcc65ed1e24918b067bef9a9c6ce`
- softpc64.exe SHA-256 `421e692c59ba63a722be8f56cd7b19c1d2451b0efe518032d8a3ee77ed34f7c4`

### DWORD read reachability follow-up

The P30 R0273/R0274 rule-level controls reproduce incorrect values for the
XP DWORD operations. They do not establish that a CPU read invokes d_read.
Search src and test for read_dword_ev_glue, .d_read, ->d_read, each of the
eight generated DwordRead symbols and both mode tables. In evidfunc.c the
registered DWORDs are 2089/2093/2097 for mode 0, 2101/2105/2109 for mode 1,
2113 for disabled RAM and 2117 for simple memory. ev_glue.c copies d_read
into c_ev_read_ptr, but its sole invocation there is read_dword_ev_glue.
Direct uses found are in chain2_rule_smoke and vga_frame_smoke. This gives
no production call proof for those DWORD-only modifications.

The live CCPU video route in ccpusas4.c is c_sas_dw_at -> bios_read_double
-> phy_r32. Lines 649-650 call phyR with read_pointers.w_read at addr and
addr+2. ega_read.c binds read_word_ev_glue, which writes jccc_parm2 from
eaOff minus gvi_pc_low_regen, binds Gdp and calls c_ev_read_ptr.w_read.
CHAIN2 uses S_2088 and S_2100. The word path therefore remains in scope
independently of DWORD reachability. In particular, S_2100's odd byte
selection must respect the actual paired-plane layout.

S_2089 and S_2101 write the low half of slot 2 then extract the upper half
via a 32-bit load before overwriting r20's low word with the second result.
S_2097 also reads slot 2 at 32 bits before inserting the second word.
Removing the zeroing alone would expose a partial initialization even if the
return expression discards those bits. Keep these and S_2109 unresolved
for a coordinated review of the generated operations, callers and specific
tests. No DWORD behavior or test changes count toward this batch.

## P22 DWORD production boundary and prefix controls

Parent 5066f5a4. P21's source trace is confirmed by nm -A -u on both
libsoftpc-machine and its SPC386 test variant on x86 and x64. Only
evidfunc.c.obj imports the eight generated DWORD reads for its tables.
ev_glue.c.obj imports the read-mode tables. No archive member imports
read_dword_ev_glue. ega_read.c.obj imports read_word_ev_glue. objdump -d
on each linked product has no direct call to the DWORD glue. That finding
alone cannot rule out indirect calls. The full source search for d_read,
the table names, individual generated symbols and the glue establishes
that the only production invocation of a d_read member is inside that
unreferenced glue. No other generated rule calls these three DWORD readers.

Restore the following five exact XP lines. Do not generalize the same
decision to WORD handlers, writes, frame lifetimes or the shared GDP.

| Generated operation | Restored XP operations | Production evidence |
| --- | --- | --- |
| S_2089, Chain2 mode 0 | r21 offset 4 and final r2 load from slot 2 | The registered d_read has no CPU caller. phy_r32 uses S_2088 twice via the live word vector. |
| S_2097, unchained mode 0 | r20 offset 8 | The live word vector uses S_2096. The CPU supplies the second address at +2. |
| S_2101, Chain2 mode 1 | r21 offset 4 and final r2 load from slot 2 | The live word vector uses S_2100, including its required odd-address plane selection. |

This deliberately restores the old incorrect values if an internal caller
directly invokes these three DWORD rules. The prior P30 controls demonstrate
the lost high word and skipped source bytes. Do not wire them into the CPU
without repairing those defects first. The CPU path still adds two before
the second WORD. At page offsets above 0xffc, c_sas_dw_at also uses two
bios_read_word calls. The separate zeroing question remains open because
these restored operations themselves read slots wider than their writes.
No changes to S_2109 or to the live WORD implementations.

The rule fixture checks both actual word results at the same offsets, four
unchained planes and both Chain2 modes. It retains the independent plane
values, odd addresses and continuation repeatability tests. The VGA fixture
still checks c_sas_dw_at against all four expected bytes for both mappings,
plus direct CHAIN4 DWORD, byte, word and string checks. Only the dormant
Chain2 direct glue value expectation is excluded there. Direct rule
correctness for the three restored XP entry points is no longer asserted.

### Equal-length prefix changes

Scan all 476 paths for leading line controls whose operand equals the
physical line after removing earlier such controls. Stop at the first
different mapping or original directive. Of 70 candidates in 57 files,
68 in 55 files restore the pinned prefix allowing only one-for-one
unsupported #error lines. The other two need separate review. The seven
listed below precede no earlier displacement. Removing them preserves
every nonblank preprocessed line, its effective file and line number,
macros and pragmas across 28 actual GCC -E -dD comparisons (two CPU
profiles on both hosts per file). The #error bodies remain unchanged.

| Mirror path | Removed #line or restored rule count | XP + / - / blocks before | After |
| --- | --- | --- | --- |
| base/bios/mem_size.c | 19 | 4/7/1 | 3/7/1 |
| base/ccpu386/c_intr.c | 38 | 22/43/9 | 21/43/9 |
| base/ccpu386/c_xtrn.c | 25 | 2/1/1 | 1/1/1 |
| base/ccpu386/lldt.c | 56 | 2/1/1 | 1/1/1 |
| base/ccpu386/shld.c | 117 | 2/1/1 | 1/1/1 |
| base/ccpu386/shrd.c | 119 | 2/1/1 | 1/1/1 |
| base/ccpu386/zfrsrvd.c | 31 | 23/2/4 | 22/2/4 |
| base/cvidc/sevid000.c | 5 rule lines | 496/531/80 | 491/526/80 |

Remaining candidates by P21 physical position, pending direct verification.

base/bios/slave_bs.c 36, base/ccpu386/c_main.c 28, base/ccpu386/c_main.h 131, base/ccpu386/ccpusas4.h 32, base/ccpu386/fpu.c 161, base/comms/com.c 18, base/comms/printer.c 72, base/comms/rs232_io.c 17, base/cvidc/ev_glue.c 775, base/disks/fla.c 49, base/disks/gfi.c 32, base/disks/gfi_mpty.c 26, base/inc/base_def.h 26, base/inc/bios.h 188, base/inc/cga.h 25, base/inc/gendrvr.h 24, base/inc/gfi.h 506, base/inc/gvi.h 61, base/inc/host.h 25, base/inc/ica.h 51, base/inc/mouse_io.h 255,259, base/inc/suplib.h 31, base/inc/timer.h 80, base/inc/trace.h 74, base/keymouse/keyba.c 49, base/keymouse/keybd_io.c 52, base/keymouse/mouse.c 33, base/keymouse/ppi.c 20, base/system/dummy_nt.c 19, base/system/ica.c 135, base/system/rom.c 44, base/system/timer.c 37, base/system/unexp_nt.c 20, base/video/ega_mode.c 110, base/video/ega_prts.c 357, base/video/ega_vide.c 4,121, base/video/ega_writ.c 64, base/video/gfx_updt.c 96, base/video/vga_mode.c 116, base/video/video.c 4,49, host/inc/host_def.h 42,102,106,109,113,117,120,149, host/inc/host_hfx.h 18, host/inc/host_rrr.h 43, host/inc/insignia.h 40, host/inc/nt_event.h 21, host/inc/nt_fulsc.h 17,41,44, host/inc/nt_graph.h 80,112, host/inc/nt_uis.h 94, host/src/nt_cga.c 46, host/src/nt_graph.c 33.

The stricter prefix comparison excludes base/cvidc/ev_glue.c and host/src/nt_cga.c.
No remaining candidate is counted as a withdrawal.

Twelve points reduce XP additions by twelve and deletions by five.
Context-3 blocks stay at 6934. Eight mirror files +5/-12, two test files
+19/-19. The manifest and all 217 differing rows reconcile across 476
paths. The five git diff --check trailing-tab reports are byte-exact XP
restorations at sevid000.c lines 880, 896, 1401, 1783 and 1799. The other
paths pass whitespace checking. Both focused builds and all eight focused
cases pass (VGA frame, Chain2 rules, C-VID local storage and XP mirror on
both hosts).

### P22 verification and publication

Both cached full builds and unchanged-source rebuilds passed. Each older
published EXE failed the timestamp control. All 394 cases passed on the
first run. Integration tests were outside this small-five delivery.
The designated Win95 x64 copy matches the published candidate.

- x86 passed 182 units in 89.33 s and 15 gates in 10.33 s. Built Dec 11 2026 18:26:27. SHA-256 `c7c650ad2bc43d917063053d145e8dd22b34c8a8fd9c4b6f8a73ed8b4a2a9a3b`
- x64 passed 182 units in 150.88 s and 15 gates in 8.33 s. Built Dec 11 2026 18:26:22. SHA-256 `f579e6241057ab05e9f887cc878d537eae744cb8d9b718e7e31d09ac37f13262`

## P23 line-control verification

Parent fc350cb0. At every listed physical position, subtract the earlier
withdrawals in that file. The resulting line number already equals the operand
of the extra directive and no prior line control remains. Removing the directive
puts the following source at that same position. No conditional, excluded body,
declaration or runtime expression changes. The table gives physical positions
in the parent and whole-file XP deltas, including context-3 blocks.

| Path | Lines | Before | After |
| --- | --- | --- | --- |
| base/bios/slave_bs.c | 36 | +5/-8/2 | +4/-8/2 |
| base/ccpu386/c_main.c | 28 | +247/-461/66 | +246/-461/66 |
| base/ccpu386/fpu.c | 161 | +19/-48/9 | +18/-48/9 |
| base/comms/com.c | 18 | +335/-2574/72 | +334/-2574/72 |
| base/comms/printer.c | 72 | +149/-432/31 | +148/-432/31 |
| base/comms/rs232_io.c | 17 | +9/-18/4 | +8/-18/4 |
| base/cvidc/ev_glue.c | 775 | +5/-4/3 | +4/-4/3 |
| base/disks/fla.c | 49 | +107/-105/11 | +106/-105/11 |
| base/disks/gfi.c | 32 | +28/-57/12 | +27/-57/12 |
| base/disks/gfi_mpty.c | 26 | +27/-29/3 | +26/-29/3 |

GCC -E -dD comparisons covered 40 real C compile commands on x86
and x64. Each pair used the same scratch filename and original quote directory.
Nonblank preprocessed content including macros matched. The file and effective
line of each nonblank source line also matched.

ev_glue.c differs earlier in the file. Its original next line after removing
the directive is XP line 775. Both CCPU profiles on each host preserve the
same effective source positions despite those earlier edits.

Ten paths, +0/-10. 10 points removed. XP +29833/-62911/6934 -> +29823/-62911/6934.
All 476 local hashes and 217 row totals checked. The ten rows were recomputed
against pinned XP. The other 207 rows have unchanged local hashes.
53 P22 candidates remain in 40 files. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 72.60 s and 15 gates in 8.43 s. Built Dec 11 2026 18:34:40. SHA-256 `a27baec664308c08ae0707aef0a6fff608fb259e554ac407f079d6816b6d35f8`
- x64 passed 182 units in 143.56 s and 15 gates in 8.75 s. Built Dec 11 2026 18:34:35. SHA-256 `19f64b9049a9e9c4e94add7c80dd6c395a789aa722f91c8f9f383e9273e9cdbf`

## P24 line-control verification

Parent 38e12992. At every listed physical position, subtract the earlier
withdrawals in that file. The resulting line number already equals the operand
of the extra directive and no prior line control remains. Removing the directive
puts the following source at that same position. No conditional, excluded body,
declaration or runtime expression changes. The table gives physical positions
in the parent and whole-file XP deltas, including context-3 blocks.

| Path | Lines | Before | After |
| --- | --- | --- | --- |
| base/keymouse/keyba.c | 49 | +273/-1195/69 | +272/-1195/69 |
| base/keymouse/keybd_io.c | 52 | +66/-643/22 | +65/-643/22 |
| base/keymouse/mouse.c | 33 | +109/-223/16 | +108/-223/16 |
| base/keymouse/ppi.c | 20 | +38/-27/9 | +37/-27/9 |
| base/system/dummy_nt.c | 19 | +4/-7/1 | +3/-7/1 |
| base/system/ica.c | 135 | +274/-528/53 | +273/-528/53 |
| base/system/rom.c | 44 | +71/-259/22 | +70/-259/22 |
| base/system/timer.c | 37 | +579/-762/64 | +578/-762/64 |
| base/system/unexp_nt.c | 20 | +4/-8/2 | +3/-8/2 |
| base/video/ega_mode.c | 110 | +8/-9/4 | +7/-9/4 |

GCC -E -dD comparisons covered 40 real C compile commands on x86
and x64. Each pair used the same scratch filename and original quote directory.
Nonblank preprocessed content including macros matched. The file and effective
line of each nonblank source line also matched.
The first eight-way x64 unit run reported media_snapshot_smoke as timed out
after printing its successful archive checks. Ninja's actual link inputs
are the media test, snapshot_stream, firmware resource, storage and base.
It links none of these changed mirror sources and did not rebuild during
this batch. The same test binary passed three consecutive isolated runs
in 0.21, 0.20 and 0.19 seconds. The full x64 unit suite was repeated at
four-way concurrency. The remaining suites used four workers as well.
No source or timeout setting changed. The timeout cause remains unconfirmed.

Ten paths, +0/-10. 10 points removed. XP +29823/-62911/6934 -> +29813/-62911/6934.
All 476 local hashes and 217 row totals checked. The ten rows were recomputed
against pinned XP. The other 207 rows have unchanged local hashes.
43 P22 candidates remain in 30 files. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 77.98 s and 15 gates in 8.44 s. Built Dec 11 2026 18:41:47. SHA-256 `f01eddd1a19f6198d9124a5e29895140feb3a407ad73617670e9b07d6a0dd236`
- x64 passed 182 units in 75.02 s and 15 gates in 10.69 s. Built Dec 11 2026 18:41:43. SHA-256 `1a7d34ebe2ec3a6e0b2d5c5e42b581dd0ab73ceac853d27cf9b72b938a71a8ee`

## P25 line-control verification

Parent a50d112a. At every listed physical position, subtract the earlier
withdrawals in that file. The resulting line number already equals the operand
of the extra directive and no prior line control remains. Removing the directive
puts the following source at that same position. No conditional, excluded body,
declaration or runtime expression changes. The table gives physical positions
in the parent and whole-file XP deltas, including context-3 blocks.

| Path | Lines | Before | After |
| --- | --- | --- | --- |
| base/inc/gendrvr.h | 24 | +3/-2/1 | +2/-2/1 |
| base/inc/host.h | 25 | +4/-8/3 | +3/-8/3 |
| base/video/ega_prts.c | 357 | +118/-635/49 | +117/-635/49 |
| base/video/ega_vide.c | 4, 121 | +202/-661/66 | +200/-661/66 |
| base/video/ega_writ.c | 64 | +40/-331/16 | +39/-331/16 |
| base/video/gfx_updt.c | 96 | +568/-3560/139 | +567/-3560/139 |
| base/video/vga_mode.c | 116 | +59/-243/27 | +58/-243/27 |
| base/video/video.c | 4, 49 | +289/-2990/75 | +287/-2990/75 |
| host/src/nt_cga.c | 46 | +63/-2339/18 | +62/-2339/18 |
| host/src/nt_graph.c | 33 | +172/-731/67 | +171/-731/67 |

GCC -E -dD comparisons covered 32 real C compile commands on x86
and x64. Each pair used the same scratch filename and original quote directory.
Nonblank preprocessed content including macros matched. The file and effective
line of each nonblank source line also matched.

Header coverage from Ninja dependencies and GCC -E -P -dD -H follows.
The include trace confirms the exact selected headers in each pair.
The initial probe missed the -iquote override in time_day.c. Both profiles
on both hosts were repeated with the correct base/inc/host.h selection.

x64 confirmed 4 commands. base/inc/gendrvr.h 2, base/inc/host.h 2.

x86 confirmed 4 commands. base/inc/gendrvr.h 2, base/inc/host.h 2.

nt_cga.c also has earlier edits. Removing #line 46 returns the following
line to XP line 46. All four source mapping comparisons agree.

### Subsequent line-control candidates

A comment and literal-aware scan finds 39 additional XP-absent controls
in 28 files. Between each candidate and EOF or the next line control there
are only comments, blank lines or closing conditionals. Raw operands below
identify the sites. Verify actual mappings before withdrawal. No such
candidate counts toward the current batch.

- base/ccpu386/cpu4gen.h at 3084.
- base/comms/com.c at 70, 751.
- base/comms/printer_.c at 246.
- base/cvidc/sas4gen.h at 835.
- base/inc/egacpu.h at 154, 532.
- base/inc/egamode.h at 19.
- base/inc/host_lpt.h at 181.
- base/inc/host_sas.h at 200.
- base/inc/ios.h at 706.
- base/inc/printer.h at 75.
- base/inc/rs232.h at 679.
- base/inc/video.h at 384.
- base/inc/yoda.h at 70.
- base/support/time_day.c at 670, 942, 983.
- base/system/cmos.c at 433, 477, 978.
- base/system/rom.c at 746.
- base/system/timer.c at 497, 2945.
- base/video/cga.c at 1515.
- base/video/ega_prts.c at 3557.
- base/video/ega_read.c at 1022.
- base/video/ega_vide.c at 2754.
- base/video/gfx_updt.c at 193, 228, 3911.
- base/video/v7_video.c at 467.
- base/video/video.c at 56, 2782, 4905.
- base/video/video_io.c at 28.
- host/inc/host_cpu.h at 505.
- host/inc/host_inc.h at 75.
- host/src/nt_graph.c at 1007.

Ten paths, +0/-12. 12 points removed. XP +29813/-62911/6934 -> +29801/-62911/6934.
All 476 local hashes and 217 row totals checked. The ten rows were recomputed
against pinned XP. The other 207 rows have unchanged local hashes.
31 P22 candidates remain in 20 files. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 106.55 s and 15 gates in 9.00 s. Built Dec 11 2026 18:48:47. SHA-256 `68440e29030aa68b99a4d7247f82666bc566413f7e001fcf3c2012dbda0b6b9f`
- x64 passed 182 units in 139.68 s and 15 gates in 14.92 s. Built Dec 11 2026 18:48:43. SHA-256 `711510f225011be1238f88757798ba1475c1d6fd7370706f9121407cbaced558`

## P26 line-control verification

Parent 64ef24df. At every listed physical position, subtract the earlier
withdrawals in that file. The resulting line number already equals the operand
of the extra directive and no prior line control remains. Removing the directive
puts the following source at that same position. No conditional, excluded body,
declaration or runtime expression changes. The table gives physical positions
in the parent and whole-file XP deltas, including context-3 blocks.

| Path | Lines | Before | After |
| --- | --- | --- | --- |
| base/ccpu386/ccpusas4.h | 32 | +2/-1/1 | +1/-1/1 |
| base/inc/cga.h | 25 | +7/-30/3 | +6/-30/3 |
| base/inc/mouse_io.h | 255, 259 | +12/-47/7 | +10/-47/7 |
| base/inc/suplib.h | 31 | +3/-2/1 | +2/-2/1 |
| host/inc/host_hfx.h | 18 | +3/-219/1 | +2/-219/1 |
| host/inc/host_rrr.h | 43 | +2/-1/1 | +1/-1/1 |
| host/inc/nt_event.h | 21 | +3/-2/2 | +2/-2/2 |
| host/inc/nt_fulsc.h | 17, 41, 44 | +15/-83/6 | +12/-83/6 |
| host/inc/nt_graph.h | 80, 112 | +18/-96/7 | +16/-96/7 |
| host/inc/nt_uis.h | 94 | +3/-2/2 | +2/-2/2 |

Header coverage from Ninja dependencies and GCC -E -P -dD -H follows.
The include trace confirms the exact selected headers in each pair.
Relative includes in machine/input.c and compat/nt_graph.h bypassed the
first override. The 21 affected commands per host were repeated in a copy
with the original directory layout. Only matched pairs count below.

x64 confirmed 55 commands. base/ccpu386/ccpusas4.h 14, base/inc/cga.h 12, base/inc/mouse_io.h 4, base/inc/suplib.h 2, host/inc/host_hfx.h 3, host/inc/host_rrr.h 8, host/inc/nt_event.h 2, host/inc/nt_fulsc.h 3, host/inc/nt_graph.h 20, host/inc/nt_uis.h 6.

x86 confirmed 55 commands. base/ccpu386/ccpusas4.h 14, base/inc/cga.h 12, base/inc/mouse_io.h 4, base/inc/suplib.h 2, host/inc/host_hfx.h 3, host/inc/host_rrr.h 8, host/inc/nt_event.h 2, host/inc/nt_fulsc.h 3, host/inc/nt_graph.h 20, host/inc/nt_uis.h 6.

Ten paths, +0/-14. 14 points removed. XP +29801/-62911/6934 -> +29787/-62911/6934.
All 476 local hashes and 217 row totals checked. The ten rows were recomputed
against pinned XP. The other 207 rows have unchanged local hashes.
17 P22 candidates remain in 10 files. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 82.77 s and 15 gates in 8.47 s. Built Dec 11 2026 18:55:11. SHA-256 `6ba0bafa3bb92f56cd1c9e894a8f23d6e3b87ffdc7fd3b45e4b0c705b62f7222`
- x64 passed 182 units in 147.79 s and 15 gates in 12.40 s. Built Dec 11 2026 18:55:07. SHA-256 `6c8f68ec7712eef828a41cd96d6f276afff50efcfcb33063183685ac85f74ab7`

## P27 line-control verification

Parent ea8812dd. At every listed physical position, subtract the earlier
withdrawals in that file. The resulting line number already equals the operand
of the extra directive and no prior line control remains. Removing the directive
puts the following source at that same position. No conditional, excluded body,
declaration or runtime expression changes. The table gives physical positions
in the parent and whole-file XP deltas, including context-3 blocks.

| Path | Lines | Before | After |
| --- | --- | --- | --- |
| base/ccpu386/c_main.h | 131 | +5/-17/3 | +4/-17/3 |
| base/inc/base_def.h | 26 | +9/-66/3 | +8/-66/3 |
| base/inc/bios.h | 188 | +36/-256/7 | +35/-256/7 |
| base/inc/gfi.h | 506 | +2/-1/1 | +1/-1/1 |
| base/inc/gvi.h | 61 | +29/-352/9 | +28/-352/9 |
| base/inc/ica.h | 51 | +19/-59/8 | +18/-59/8 |
| base/inc/timer.h | 80 | +7/-5/4 | +6/-5/4 |
| base/inc/trace.h | 74 | +4/-9/2 | +3/-9/2 |
| host/inc/host_def.h | 42, 102, 106, 109, 113, 117, 120, 149 | +14/-7/4 | +6/-7/5 |
| host/inc/insignia.h | 40 | +26/-54/4 | +25/-54/4 |

Header coverage from Ninja dependencies and GCC -E -P -dD -H follows.
The include trace confirms the exact selected headers in each pair.
Paired scratch trees used identical source paths relative to their roots.
The control includes P25 and P26 withdrawals. All source inputs were
compared with the worktree after LF normalization before editing.

x64 confirmed 547 commands. base/ccpu386/c_main.h 249, base/inc/base_def.h 547, base/inc/bios.h 64, base/inc/gvi.h 52, base/inc/ica.h 55, base/inc/timer.h 49, base/inc/trace.h 51, host/inc/host_def.h 538, host/inc/insignia.h 547, base/inc/gfi.h 22.

x86 confirmed 547 commands. base/ccpu386/c_main.h 249, base/inc/base_def.h 547, base/inc/bios.h 64, base/inc/gvi.h 52, base/inc/ica.h 55, base/inc/timer.h 49, base/inc/trace.h 51, host/inc/host_def.h 538, host/inc/insignia.h 547, base/inc/gfi.h 22.

In host/inc/host_def.h, the two NEC_98 substitutions at XP 102 and 110
now have seven unchanged lines between them. Git -U3 splits the previous
combined block in two. Eight actual line controls disappear in the file.

Other candidates under review, separate from the P22 set and excluded
from P27 results. The 39 P25 tail candidates extend to 49 in 30 paths.
Nine more controls precede mutually exclusive branches. When the control
executes, preprocessing skips the other branch, reaching the following
reset before source tokens. The operands and next resets are listed below.
Intermediate resets that are also candidates need joint verification.

- base/inc/ios.h 677 -> 706 -> 707.
- base/inc/rs232.h 45 -> 254 and 669 -> 679 -> 680.
- base/system/illegalp.c 106 -> 121.
- base/system/timer.c 2029 -> 2194.
- base/video/gfx_updt.c 170 -> 193 -> 194, 297 -> 300 -> 304 and 3948 -> 3955.

In base/bios/tape_io.c physical 26 sets the following line to 33.
Physical 36 already maps to 42, the operand of its own directive.
No withdrawal in this list is included in the current inventory reduction.

Independent native Git -U0 cross-check against the same XP blobs, limited
to the ten changed paths per round. P23 607 -> 597, P24 828 -> 818,
P25 1292 -> 1280, P26 67 -> 53, P27 144 -> 127. These fifty distinct paths
go from 2938 to 2875 zero-context blocks. The full inventory retains -U3.

Ten paths, +0/-17. 17 points removed. XP +29787/-62911/6934 -> +29770/-62911/6935.
All 476 local hashes and 217 row totals checked. The ten rows were recomputed
against pinned XP. The other 207 rows have unchanged local hashes.
0 P22 candidates remain in 0 files. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 100.28 s and 15 gates in 8.72 s. Built Dec 11 2026 19:08:38. SHA-256 `00c89bf48710eff247f7df4ddd3695e3864dbe5b86dbb05bd6ea96fbccac40e0`
- x64 passed 182 units in 128.97 s and 15 gates in 10.50 s. Built Dec 11 2026 19:08:34. SHA-256 `1d0eea0afc5505ec8d8a4e9663384ede890a3d28eaad31ea2045b5097f7c5e79`

## P28 line-control verification

Parent ea815d48. Each position below gives the parent physical line and
the reset operand. EOF ends the current file. A closing directive carries
no source token. The next reset supersedes the candidate before any
ordinary source line. A taken arm skips the alternative body. For chained
withdrawals the final surviving reset is shown. No test or runtime change.

| Path | Physical / operand / next reset or reason | Before | After |
| --- | --- | --- | --- |
| base/bios/tape_io.c | 36 / 42 / 26 sets 27 to 33, so 36 maps to 42 | +33/-254/15 | +32/-254/15 |
| base/comms/com.c | 68 / 70 / 0 endif then #line 88, 560 / 751 / 1 endif then #line 755 | +334/-2574/72 | +332/-2574/72 |
| base/comms/printer_.c | 203 / 246 / 1 endif then EOF | +21/-63/7 | +20/-63/7 |
| base/support/time_day.c | 459 / 670 / 1 endif then #line 671, 733 / 942 / 1 endif then #line 948, 776 / 983 / 1 endif then #line 984 | +60/-284/19 | +57/-284/19 |
| base/system/cmos.c | 392 / 433 / 1 endif then #line 434, 429 / 477 / 1 endif then #line 478, 895 / 978 / 1 endif then #line 979 | +179/-216/25 | +176/-216/25 |
| base/system/illegalp.c | 101 / 106 / skip alternative to 121 | +18/-233/8 | +17/-233/8 |
| base/system/rom.c | 560 / 746 / 1 endif then #line 748 | +70/-259/22 | +69/-259/22 |
| base/system/timer.c | 470 / 497 / 1 endif then #line 498, 1930 / 2029 / skip alternative to 2194, 2469 / 2945 / 1 endif then #line 2946 | +578/-762/64 | +575/-762/64 |
| base/video/cga.c | 1272 / 1515 / 1 endif then EOF | +42/-284/19 | +41/-284/19 |
| base/video/ega_prts.c | 3038 / 3557 / 2 endif then EOF | +117/-635/49 | +116/-635/49 |

GCC -E -dD comparisons covered 40 real C compile commands on x86
and x64. Each pair used the same scratch filename and original quote directory.
Nonblank preprocessed content including macros matched. The file and effective
line of each nonblank source line also matched.

Ten paths, +0/-17. 17 points removed. XP +29770/-62911/6935 -> +29753/-62911/6935.
All 476 local hashes and 217 row totals checked. The ten rows were recomputed
against pinned XP. The other 207 rows have unchanged local hashes.
32 P27 follow-up candidates remain in 20 files. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 79.41 s and 15 gates in 8.70 s. Built Dec 11 2026 19:14:42. SHA-256 `49526a8c4d4dda1d2c86db539a747c8a05014bbbdafa2cb7b1d4584454b63419`
- x64 passed 182 units in 143.23 s and 15 gates in 10.59 s. Built Dec 11 2026 19:14:37. SHA-256 `fc3351d8218b1af1a4457d54e13e954285fa352d5ace7e715e5f747696fb8e29`

## P29 line-control verification

Parent 447a8d65. Each position below gives the parent physical line and
the reset operand. EOF ends the current file. A closing directive carries
no source token. The next reset supersedes the candidate before any
ordinary source line. A taken arm skips the alternative body. For chained
withdrawals the final surviving reset is shown. No test or runtime change.

| Path | Physical / operand / next reset or reason | Before | After |
| --- | --- | --- | --- |
| base/ccpu386/cpu4gen.h | 1964 / 3084 / 1 endif then EOF | +443/-1562/2 | +442/-1562/2 |
| base/cvidc/sas4gen.h | 559 / 835 / 0 endif then EOF | +110/-385/1 | +109/-385/1 |
| base/inc/egacpu.h | 116 / 154 / 2 endif then #line 156, 308 / 532 / 1 endif then #line 533 | +33/-255/6 | +31/-255/6 |
| base/video/ega_read.c | 751 / 1022 / 1 endif then #line 1023 | +75/-344/27 | +74/-344/27 |
| base/video/ega_vide.c | 2289 / 2754 / 1 endif then #line 2756 | +200/-661/66 | +199/-661/66 |
| base/video/gfx_updt.c | 149 / 170 / skip alternative to 194, 153 / 193 / 1 endif then #line 194, 188 / 228 / 1 endif then #line 229, 251 / 297 / skip alternative to 304, 255 / 300 / skip alternative to 304, 3920 / 3911 / 1 endif then #line 3912, 3961 / 3948 / skip alternative to 3955 | +567/-3560/139 | +493/-3493/139 |
| base/video/v7_video.c | 472 / 467 / 1 endif then #line 468 | +22/-11/15 | +21/-11/15 |
| base/video/video.c | 51 / 56 / 1 endif then #line 57, 2220 / 2782 / 1 endif then #line 2783, 2911 / 4905 / 1 endif then #line 4907 | +287/-2990/75 | +284/-2990/75 |
| base/video/video_io.c | 23 / 28 / 1 endif then #line 29 | +7/-54/3 | +6/-54/3 |
| host/src/nt_graph.c | 826 / 1007 / 1 endif then #line 1015 | +171/-731/67 | +170/-731/67 |

In gfx_updt.c the exact parent delta is seven removed directives. Native
Git rematches 67 pairs of existing lines against XP, reducing the recorded
addition count by 74 and deletion count by 67. Only seven points are credited.

GCC -E -dD comparisons covered 28 real C compile commands on x86
and x64. Each pair used the same scratch filename and original quote directory.
Nonblank preprocessed content including macros matched. The file and effective
line of each nonblank source line also matched.

The two scratch trees include the preceding batch. The second tree adds
only this batch. The complete control tree is checked against the main
worktree before applying. Ninja dependencies select the affected commands
among 748 C commands per host. GCC -H must find all expected candidate
headers on both sides. GCC -E -P -dD outputs match after root substitution.

x64 matched 145 pairs. base/ccpu386/cpu4gen.h 113, base/cvidc/sas4gen.h 109, base/inc/egacpu.h 46.

x86 matched 145 pairs. base/ccpu386/cpu4gen.h 113, base/cvidc/sas4gen.h 109, base/inc/egacpu.h 46.

An independent comparison read all 476 blobs from pinned XP, verified both sets of hashes and reproduced all 217 rows with directory-wide Git --numstat and -U3.

Ten paths, +0/-19. 19 points removed. XP +29753/-62911/6935 -> +29667/-62844/6935.
All 476 local hashes and 217 row totals checked. The ten rows were recomputed
against pinned XP. The other 207 rows have unchanged local hashes.
13 P27 follow-up candidates remain in 10 files. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 77.84 s and 15 gates in 7.65 s. Built Dec 11 2026 19:21:46. SHA-256 `bfdf5b9b0ff5580485581ebeebaff56c1cdd9536bcf56112e6bd6a99bd4c1f5d`
- x64 passed 182 units in 130.55 s and 15 gates in 10.18 s. Built Dec 11 2026 19:21:42. SHA-256 `cc78ee9edb717f42d2da93831674e169cbac999d97352d3a3c4db80aa7c20d57`

## P30 line-control verification

Parent 01932b91. Each position below gives the parent physical line and
the reset operand. EOF ends the current file. A closing directive carries
no source token. The next reset supersedes the candidate before any
ordinary source line. A taken arm skips the alternative body. For chained
withdrawals the final surviving reset is shown. No test or runtime change.

| Path | Physical / operand / next reset or reason | Before | After |
| --- | --- | --- | --- |
| base/inc/egamode.h | 18 / 19 / 1 endif then EOF | +3/-3/1 | +2/-3/1 |
| base/inc/host_lpt.h | 169 / 181 / 2 endif then EOF | +8/-19/3 | +7/-19/2 |
| base/inc/host_sas.h | 30 / 200 / 1 endif then EOF | +4/-173/1 | +3/-173/1 |
| base/inc/ios.h | 403 / 677 / skip alternative to 707, 407 / 706 / 1 endif then #line 707 | +38/-370/7 | +36/-370/7 |
| base/inc/printer.h | 67 / 75 / 1 endif then EOF | +8/-15/2 | +7/-15/2 |
| base/inc/rs232.h | 39 / 45 / skip alternative to 254, 315 / 669 / skip alternative to 680, 320 / 679 / 1 endif then #line 680 | +55/-417/15 | +52/-417/15 |
| base/inc/video.h | 284 / 384 / 1 endif then EOF | +18/-117/8 | +17/-117/8 |
| base/inc/yoda.h | 54 / 70 / 1 endif then EOF | +4/-19/1 | +3/-19/1 |
| host/inc/host_cpu.h | 339 / 505 / 1 endif then EOF | +17/-182/9 | +16/-182/9 |
| host/inc/host_inc.h | 34 / 75 / 1 endif then EOF | +3/-43/1 | +2/-43/1 |

The two scratch trees include the preceding batch. The second tree adds
only this batch. The complete control tree is checked against the main
worktree before applying. Ninja dependencies select the affected commands
among 748 C commands per host. GCC -H must find all expected candidate
headers on both sides. GCC -E -P -dD outputs match after root substitution.

x64 matched 183 pairs. base/inc/egamode.h 18, base/inc/host_lpt.h 11, base/inc/host_sas.h 122, base/inc/ios.h 98, base/inc/printer.h 6, base/inc/rs232.h 6, base/inc/video.h 34, base/inc/yoda.h 8, host/inc/host_cpu.h 113, host/inc/host_inc.h 2.

x86 matched 183 pairs. base/inc/egamode.h 18, base/inc/host_lpt.h 11, base/inc/host_sas.h 122, base/inc/ios.h 98, base/inc/printer.h 6, base/inc/rs232.h 6, base/inc/video.h 34, base/inc/yoda.h 8, host/inc/host_cpu.h 113, host/inc/host_inc.h 2.

An independent comparison read all 476 blobs from pinned XP, verified both sets of hashes and reproduced all 217 rows with directory-wide Git --numstat and -U3.

P23 through P30 against fc350cb0 remove only 112 literal directives across
72 distinct mirror files. No test changes. XP +29833/-62911/6934 becomes
+29654/-62844/6934. The 67 pairs rematched in P29 count as no extra
withdrawals. The P27 block split and P30 host_lpt.h block removal offset.

Further investigation, no credit in P30. A scan of the differing C and H
paths joined possible effective line offsets at conditional exits, treated
each error directive as ending the arm and excluded operands present in XP.
701 individual equality hits in 65 files are screening results only. A
skipped arm may shift later positions. Removing adjacent candidates
together may also invalidate the equality. The scan does not prove
preprocessor behavior. Compare actual commands before any withdrawal.
First top-level hit per matching C file, in P30 physical / operand order:

- base/bios/reset.c 74 / 78.
- base/comms/com.c 32 / 36.
- base/disks/diskbios.c 25 / 27.
- base/disks/floppy.c 118 / 124.
- base/disks/floppy_i.c 65 / 71.
- base/keymouse/keybd_io.c 83 / 87.
- base/keymouse/mouse.c 374 / 464.
- base/keymouse/ppi.c 42 / 46.
- base/support/ios.c 858 / 940.
- base/support/time_day.c 48 / 50.
- base/system/at_dma.c 144 / 148.
- base/system/cmos.c 670 / 741.
- base/system/ica.c 244 / 304.
- base/system/idetect.c 191 / 195.
- base/system/illegalp.c 43 / 47.
- base/system/quick_ev.c 106 / 107.
- base/system/rom.c 345 / 419.
- base/system/timer.c 108 / 120.
- base/system/timestrb.c 80 / 84.
- base/video/gfx_updt.c 165 / 208.
- base/video/gvi.c 68 / 72.
- base/video/video.c 90 / 94.
- host/src/nt_cga.c 90 / 134.
- host/src/nt_graph.c 88 / 95.
- host/src/nt_sbfm.c 138 / 158.

Ten paths, +0/-13. 13 points removed. XP +29667/-62844/6935 -> +29654/-62844/6934.
All 476 local hashes and 217 row totals checked. The ten rows were recomputed
against pinned XP. The other 207 rows have unchanged local hashes.
0 P27 follow-up candidates remain in 0 files. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 76.61 s and 15 gates in 8.01 s. Built Dec 11 2026 19:29:28. SHA-256 `babcc899f4e3633ab940ecf56b6d8d4fe5262f0a89e592a8d20cc6a04f959026`
- x64 passed 182 units in 125.20 s and 15 gates in 9.03 s. Built Dec 11 2026 19:29:24. SHA-256 `76aec45ec458ca8ce36d3066b77209d16ab371d8acfc458dd2842977053d7dc7`

## P31 conditional line mapping

Parent 2cc8ef83. Each entry is a physical line in the parent. At every
listed directive the incoming logical line equals its operand on all
surviving arms that reach it. Deletion places the next physical line at
that operand. Track both original and shortened offsets, fork at conditionals,
end error arms, union at endif and reset at surviving line directives.
Reject any combination with unequal mappings on a retained body line,
including a sibling reached after skipping a deletion. Each listed directive
is absent from pinned XP. Original conditions and runtime code are unchanged.

| Path | Physical lines removed | Count | Before | After |
| --- | --- | ---: | --- | --- |
| base/bios/reset.c | 74, 82, 87 | 3 | +75/-864/34 | +72/-864/34 |
| base/comms/com.c | 32 | 1 | +332/-2574/72 | +331/-2574/72 |
| base/comms/printer_.c | 30, 49, 66 | 3 | +20/-63/7 | +17/-63/7 |
| base/comms/rs232_io.c | 48 | 1 | +8/-18/4 | +7/-18/4 |
| base/disks/diskbios.c | 25, 52 | 2 | +58/-924/24 | +56/-924/24 |
| base/disks/floppy.c | 118 | 1 | +63/-2669/31 | +62/-2669/31 |
| base/disks/floppy_i.c | 65 | 1 | +35/-895/12 | +34/-895/12 |
| base/keymouse/keybd_io.c | 83, 178, 528, 552, 582, 622, 635, 640, 684, 695, 729, 1021, 1026, 1642, 1682 | 15 | +65/-643/22 | +50/-643/20 |
| base/keymouse/mouse.c | 374, 394, 455 | 3 | +108/-223/16 | +105/-223/16 |
| base/keymouse/ppi.c | 42, 69, 86, 115, 185 | 5 | +37/-27/9 | +32/-27/8 |

GCC -E -dD -dI matched on 40 actual x86/x64 C commands,
including macros and include directives. Both inputs used the same scratch
path with the source directory first in the quote search. Every nonblank
output line matched in content, source name and effective line number after
interpreting preprocessor markers.

P30 screening reproduced 701 hits in 65 files. The joint check selected
588 in 61 files for compiler verification. The following 113 physical
positions failed this combination check. They remain unresolved. Numbers
refer to 2cc8ef83 even where this batch changes the file.

- base/inc/egagraph.h 101, 105, 108, 119, 122.
- base/inc/sas.h 195, 709.
- base/inc/video.h 222.
- base/support/ios.c 456, 535, 609.
- base/system/rom.c 56, 58, 63.
- base/video/cga.c 1192.
- base/video/ega_mode.c 613, 654.
- base/video/ega_prts.c 1385.
- base/video/ega_vide.c 1368, 1381, 1633, 1670, 1678, 2101.
- base/video/egwrtm12.c 248, 272, 1075, 1099, 1154.
- base/video/gfx_updt.c 255, 266, 315, 317, 411, 498, 507, 513, 560, 745, 750, 912, 1010, 1123, 1216, 1331, 1466, 1633, 1800, 1823, 1893, 1960, 2019, 2095, 2183, 2317, 2434, 2469, 2486, 2634, 2664, 2677, 2778, 2810, 2822, 2974, 2984, 3087, 3094, 3195, 3202, 3308, 3312, 3317, 3333, 3347, 3352, 3368, 3380, 3383, 3387, 3415, 3419, 3457, 3462, 3479, 3493, 3498, 3516, 3561, 3563, 3580, 3598, 3620, 3624, 3644, 3648, 3671, 3675, 3699, 3703, 3746, 3754, 3760, 3774, 3786, 3833, 3881, 3890, 3893, 3952, 3985.
- host/inc/nt_graph.h 118.
- host/src/nt_graph.c 911.

Ten mirror paths, +0/-35. No tests or non-mirror sources changed.
35 points removed. XP +29654/-62844/6934 -> +29619/-62844/6931.
Verified all 476 hashes and recomputed all 217 differing rows against XP
with Git --numstat and -U3. 553 of the joint candidates remain in
51 files. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 78.07 s and 15 gates in 8.14 s. Built Dec 11 2026 19:40:16. SHA-256 `950fb3cc3638bb68e820329e4f3c86ee6458835d2d805fef5603a92c3c9c569e`
- x64 passed 182 units in 129.73 s and 15 gates in 10.27 s. Built Dec 11 2026 19:40:12. SHA-256 `832bd5c6fcdec08f1e84aec5a68b59856d9a9b69a2c40953c6287dce21184613`

## P32 conditional line mapping

Parent 46a1ca6e. Each entry is a physical line in the parent. At every
listed directive the incoming logical line equals its operand on all
supported arms that reach it. Deletion places the next physical line at
that operand. Track both original and shortened offsets, fork at conditionals,
end error arms, union at endif and reset at surviving line directives.
Check retained body mappings including skipped siblings. Where the static
join is inconclusive, verify the actual arms as detailed below. Each listed directive
is absent from pinned XP. Original conditions and runtime code are unchanged.

| Path | Physical lines removed | Count | Before | After |
| --- | --- | ---: | --- | --- |
| base/support/ios.c | 456, 535, 609, 858, 880 | 5 | +53/-171/22 | +48/-171/20 |
| base/support/time_day.c | 48, 108, 120, 203, 215, 232, 263, 280, 359, 370, 375, 476, 705, 740, 742, 781 | 16 | +57/-284/19 | +41/-284/18 |
| base/system/at_dma.c | 138, 144, 162, 170, 203, 207, 234, 238, 252, 263, 294, 306, 329, 333, 359, 363, 378, 388, 399, 418, 430, 440, 456, 466, 485, 549, 565, 634, 1020, 1034 | 30 | +184/-121/34 | +154/-121/34 |
| base/system/cmos.c | 353, 388, 424, 625, 634, 670, 881, 889, 1026 | 9 | +176/-216/25 | +167/-216/25 |
| base/system/ica.c | 145, 178, 244, 313, 430, 785, 788, 804, 807, 852, 855, 987, 990, 1019, 1022, 1048, 1051, 1159, 1389, 1398, 1429, 1833, 1859, 1864, 1867, 1874, 1917, 1946, 1951, 1954 | 30 | +273/-528/53 | +243/-528/48 |
| base/system/idetect.c | 191, 200, 229, 270, 313, 329, 345, 355, 360, 394 | 10 | +31/-158/12 | +21/-158/9 |
| base/system/illegalp.c | 43, 95, 126 | 3 | +17/-233/8 | +14/-233/7 |
| base/system/quick_ev.c | 92, 106, 286, 360, 369 | 5 | +361/-179/40 | +356/-179/41 |
| base/system/rom.c | 56, 58, 63, 131, 231, 235, 297, 308, 312, 345, 356, 366, 385, 459, 481, 491, 600, 650 | 18 | +69/-259/22 | +51/-259/25 |
| base/system/timer.c | 108, 180, 245, 370, 374, 382, 390, 396, 405, 458, 466, 516, 538, 550, 584, 587, 613, 616, 627, 630, 639, 642, 648, 651, 690, 693, 710, 714, 726, 729, 745, 766, 812, 815, 929, 997, 1034, 1073, 1298, 1301, 1326, 1733, 1766, 1776, 1798, 1818, 1822, 1829, 1832, 1852, 1856, 1876, 1939, 2090, 2093, 2179, 2192, 2197, 2351, 2423, 2425, 2432, 2447, 2455, 2463, 2489, 2504, 2510, 2519, 2561 | 70 | +575/-762/64 | +505/-762/69 |

GCC -E -dD -dI matched on 40 actual x86/x64 C commands,
including macros and include directives. Both inputs used the same scratch
path with the source directory first in the quote search. Every nonblank
output line matched in content, source name and effective line number after
interpreting preprocessor markers.

Additional branch proof for the P31 deferred positions in this batch.
For each site below, a separate scratch input injected a unique pragma
immediately before its original reset. Both CPU profiles on each host
emitted every marker exactly once. This excludes the skipped-arm case
on the supported commands. The uninstrumented comparison above separately
checks the combined withdrawal in each file. No probe enters the product.

The nine C files in the P31 deferred set contribute 104 more candidates.
All 36 paired commands and the 36 corresponding marker runs matched.
This extends the 588-file-position pool to 692. Nine header positions
remain outside that pool. In ios.c, SPC386 without GISP_CPU defines
VIRTUALISATION at parent line 38. In rom.c, NEC_98 is absent and the
first BIOS2ROM_FILENAME definition selects bios4.rom under CPU_40_STYLE.

- base/support/ios.c at 456, 535 under `#ifdef VIRTUALISATION`.
- base/support/ios.c at 609 under `#ifdef SPC386 / #ifdef VIRTUALISATION`.
- base/system/rom.c at 56, 63 under `#if defined(NEC_98) #else / #ifndef BIOS2ROM_FILENAME`.
- base/system/rom.c at 58 under `#if defined(NEC_98) #else / #ifndef BIOS2ROM_FILENAME / #if defined(CPU_40_STYLE) || defined(ARCX86)`.

Ten mirror paths, +0/-196. No tests or non-mirror sources changed.
196 points removed. XP +29619/-62844/6931 -> +29423/-62844/6928.
Verified all 476 hashes and recomputed all 217 differing rows against XP
with Git --numstat and -U3. 461 of the joint candidates remain in
43 files. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 82.21 s and 15 gates in 8.21 s. Built Dec 11 2026 19:46:05. SHA-256 `780ea0555bc912c9851b71f561a32137dfd914ee8786b3949b692886d98c9cb4`
- x64 passed 182 units in 132.66 s and 15 gates in 10.39 s. Built Dec 11 2026 19:46:01. SHA-256 `49bdb0bfc1b5bd54566098cdc3af5335f2b7e2f2de1a41688098fed1efc8308b`

## P33 conditional line mapping

Parent 5d7498d6. Each entry is a physical line in the parent. At every
listed directive the incoming logical line equals its operand on all
supported arms that reach it. Deletion places the next physical line at
that operand. Track both original and shortened offsets, fork at conditionals,
end error arms, union at endif and reset at surviving line directives.
Check retained body mappings including skipped siblings. Where the static
join is inconclusive, verify the actual arms as detailed below. Each listed directive
is absent from pinned XP. Original conditions and runtime code are unchanged.

| Path | Physical lines removed | Count | Before | After |
| --- | --- | ---: | --- | --- |
| base/system/timestrb.c | 80 | 1 | +7/-10/4 | +6/-10/4 |
| base/video/cga.c | 95, 172, 206, 867, 1077, 1138, 1192, 1245 | 8 | +41/-284/19 | +33/-284/18 |
| base/video/ega_prts.c | 1112, 1223, 1279, 1282, 1298, 1344, 1367, 1375, 1385, 1394, 1558, 1634, 1678, 1710, 1736, 1770, 1799, 2108, 2159, 2185, 2213, 2236, 2261, 2282, 2314, 2330, 2384, 2450, 2500, 2555, 2603, 2650, 2664, 2785, 2838, 2852, 2873, 3010 | 38 | +116/-635/49 | +78/-635/45 |
| base/video/ega_read.c | 158, 162, 246, 248, 273, 307, 335, 353, 378, 387, 422, 429, 497, 502, 522, 534, 571, 705, 741 | 19 | +74/-344/27 | +55/-344/22 |
| base/video/ega_vide.c | 160, 382, 417, 634, 636, 677, 699, 751, 758, 831, 859, 930, 998, 1274, 1284, 1313, 1368, 1381, 1433, 1492, 1582, 1633, 1654, 1665, 1670, 1678, 1726, 1741, 1785, 1804, 1828, 1839, 1841, 1864, 1908, 1955, 2008, 2022, 2058, 2101, 2108, 2133, 2163, 2225, 2312, 2326 | 46 | +199/-661/66 | +153/-661/64 |
| base/video/ega_writ.c | 163, 187, 214, 218, 246, 270 | 6 | +39/-331/16 | +33/-331/15 |
| base/video/egawrtm0.c | 375, 472, 484, 494, 1052, 1062, 1127, 1139, 1219, 1250 | 10 | +32/-81/17 | +22/-81/17 |
| base/video/gfx_updt.c | 123, 165, 170, 180, 255, 266, 315, 317, 411, 498, 507, 513, 560, 621, 630, 646, 745, 750, 912, 1010, 1123, 1216, 1331, 1466, 1633, 1800, 1823, 1893, 1960, 2019, 2095, 2183, 2317, 2434, 2469, 2486, 2634, 2664, 2677, 2778, 2810, 2822, 2974, 2984, 3087, 3094, 3195, 3202, 3308, 3312, 3317, 3333, 3347, 3352, 3368, 3380, 3383, 3387, 3415, 3419, 3457, 3462, 3479, 3493, 3498, 3516, 3561, 3563, 3580, 3598, 3620, 3624, 3644, 3648, 3671, 3675, 3699, 3703, 3746, 3754, 3760, 3774, 3786, 3833, 3881, 3890, 3893, 3952, 3985 | 89 | +493/-3493/139 | +404/-3493/134 |
| base/video/gvi.c | 68, 91, 94, 282 | 4 | +39/-61/11 | +35/-61/11 |
| base/video/v7_ports.c | 89, 109, 160, 485, 675, 755 | 6 | +15/-7/14 | +9/-7/8 |

GCC -E -dD -dI matched on 40 actual x86/x64 C commands,
including macros and include directives. Both inputs used the same scratch
path with the source directory first in the quote search. Every nonblank
output line matched in content, source name and effective line number after
interpreting preprocessor markers.

Additional branch proof for the P31 deferred positions in this batch.
For each site below, a separate scratch input injected a unique pragma
immediately before its original reset. Both CPU profiles on each host
emitted every marker exactly once. This excludes the skipped-arm case
on the supported commands. The uninstrumented comparison above separately
checks the combined withdrawal in each file. No probe enters the product.

host/inc/host_def.h defines EGG and VGG at lines 25 and 26. Both profiles
supply V7VGA and omit NEC_98 and REAL_VGA. The marker observation checks
the nested conditions together, including the selected else arms.

- base/video/cga.c at 1192 under `#if !defined(NTVDM) || (defined(NTVDM) && !defined(X86GFX) ) / #ifndef NEC_98 / #ifndef GISP_CPU / #ifdef JOKER #else / #ifdef A3CPU #else / #ifdef A2CPU #else / #if !defined(EGG) && !defined(C_VID) && !defined(A_VID) #else`.
- base/video/ega_prts.c at 1385 under `#ifndef REAL_VGA / #ifdef EGG / #ifndef NEC_98`.
- base/video/ega_vide.c at 1368, 1381 under `#ifdef EGG / #ifndef NEC_98 / #ifdef VGG / #ifdef USE_CURSOR_END_TABLES #else`.
- base/video/ega_vide.c at 1633, 1670, 1678 under `#ifdef EGG / #ifndef NEC_98 / #ifdef VGG`.
- base/video/ega_vide.c at 2101 under `#ifdef EGG`.
- base/video/gfx_updt.c at 255, 3746 under `#ifndef REAL_VGA`.
- base/video/gfx_updt.c at 266, 411, 1216, 1331, 1800, 1823, 2434, 2469, 2664, 2810, 2974, 3087, 3195 under `#ifndef REAL_VGA / #ifndef NEC_98`.
- base/video/gfx_updt.c at 315, 3308, 3333, 3368 under `#ifndef REAL_VGA / #ifdef VGG`.
- base/video/gfx_updt.c at 317 under `#ifndef REAL_VGA / #ifdef VGG / #ifndef NEC_98`.
- base/video/gfx_updt.c at 498 under `#ifndef REAL_VGA / #ifdef BIGEND #else`.
- base/video/gfx_updt.c at 507, 745, 3479, 3516, 3754 under `#ifndef REAL_VGA / #ifdef EGG`.
- base/video/gfx_updt.c at 513, 560, 750, 912, 1010, 1123, 1893, 1960, 2317, 3881, 3890 under `#ifndef REAL_VGA / #ifdef EGG / #ifndef NEC_98`.
- base/video/gfx_updt.c at 1466, 1633, 3563, 3580, 3598, 3620, 3644, 3671, 3699 under `#ifndef REAL_VGA / #ifdef EGG / #ifndef NEC_98`.
- base/video/gfx_updt.c at 2019, 2095, 2183 under `#ifndef REAL_VGA / #ifdef EGG / #ifdef VGG / #ifndef NEC_98`.
- base/video/gfx_updt.c at 2486, 2677, 2822, 2984, 3094, 3202 under `#ifndef REAL_VGA / #ifndef NEC_98 / #if !defined(NTVDM) || (defined(NTVDM) && !defined(MONITOR))`.
- base/video/gfx_updt.c at 2634, 2778 under `#ifndef REAL_VGA / #ifndef NEC_98 / #ifdef BIGEND #else`.
- base/video/gfx_updt.c at 3312, 3347 under `#ifndef REAL_VGA / #ifdef VGG / #if defined(NEC_98) #else`.
- base/video/gfx_updt.c at 3317, 3352 under `#ifndef REAL_VGA / #ifdef VGG / #if defined(NEC_98) #else / #if !defined(NTVDM) || (defined(NTVDM) && !defined(MONITOR))`.
- base/video/gfx_updt.c at 3380 under `#ifndef REAL_VGA / #ifdef VGG / #ifdef V7VGA`.
- base/video/gfx_updt.c at 3383, 3415 under `#ifndef REAL_VGA / #ifdef VGG / #ifdef V7VGA / #ifndef NEC_98`.
- base/video/gfx_updt.c at 3387, 3419 under `#ifndef REAL_VGA / #ifdef VGG / #ifdef V7VGA / #ifndef NEC_98 / #if !defined(NTVDM) || (defined(NTVDM) && !defined(MONITOR))`.
- base/video/gfx_updt.c at 3457, 3493 under `#ifndef REAL_VGA / #ifdef EGG / #if defined(NEC_98) #else`.
- base/video/gfx_updt.c at 3462, 3498 under `#ifndef REAL_VGA / #ifdef EGG / #if defined(NEC_98) #else / #if !defined(NTVDM) || (defined(NTVDM) && !defined(MONITOR))`.
- base/video/gfx_updt.c at 3561 under `#ifndef REAL_VGA / #ifdef EGG`.
- base/video/gfx_updt.c at 3624, 3648, 3675, 3703 under `#ifndef REAL_VGA / #ifdef EGG / #ifndef NEC_98 / #ifdef GORE #else`.
- base/video/gfx_updt.c at 3760 under `#ifndef REAL_VGA / #ifdef EGG / #if !defined(NTVDM) || (defined(NTVDM) && !defined(X86GFX) )`.
- base/video/gfx_updt.c at 3774, 3786, 3833 under `#ifndef REAL_VGA / #ifdef EGG / #if !defined(NTVDM) || (defined(NTVDM) && !defined(X86GFX) ) / #ifndef NEC_98`.
- base/video/gfx_updt.c at 3893 under `#ifndef REAL_VGA / #ifdef EGG / #ifndef NEC_98 / #if !defined(NTVDM) || (defined(NTVDM) && !defined(X86GFX) )`.
- base/video/gfx_updt.c at 3952 under `#ifndef cursor_changed / #ifndef REAL_VGA / #ifndef NEC_98`.
- base/video/gfx_updt.c at 3985 under `#ifndef REAL_VGA / #if defined(VGG) || defined(EGG)`.

Ten mirror paths, +0/-227. No tests or non-mirror sources changed.
227 points removed. XP +29423/-62844/6928 -> +29196/-62844/6904.
Verified all 476 hashes and recomputed all 217 differing rows against XP
with Git --numstat and -U3. 234 of the joint candidates remain in
33 files. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 79.31 s and 15 gates in 8.17 s. Built Dec 11 2026 19:51:26. SHA-256 `cb46ffdb1796bf30f60042ae294eb7eb4148c323976b6dc240a8f27a693e641d`
- x64 passed 182 units in 132.77 s and 15 gates in 10.58 s. Built Dec 11 2026 19:51:22. SHA-256 `1b6af0d5741347824e2c9bb6f8cc1505e5ab1009106451c46fbdd91a59a5829c`

## P34 conditional line mapping

Parent f949bb47. Each entry is a physical line in the parent. At every
listed directive the incoming logical line equals its operand on all
supported arms that reach it. Deletion places the next physical line at
that operand. Track both original and shortened offsets, fork at conditionals,
end error arms, union at endif and reset at surviving line directives.
Check retained body mappings including skipped siblings. Where the static
join is inconclusive, verify the actual arms as detailed below. Each listed directive
is absent from pinned XP. Original conditions and runtime code are unchanged.

| Path | Physical lines removed | Count | Before | After |
| --- | --- | ---: | --- | --- |
| base/video/v7_video.c | 105, 141, 173, 232, 284, 499, 536 | 7 | +21/-11/15 | +14/-11/10 |
| base/video/vga_mode.c | 162, 184, 218, 260, 273, 403, 412, 440 | 8 | +58/-243/27 | +50/-243/27 |
| base/video/vga_prts.c | 573, 576, 664, 881, 884, 901, 1018, 1049, 1098, 1136, 1190, 1237, 1384, 1387, 1719, 1845, 1921, 1946, 1970, 1992, 2016, 2038, 2067, 2085, 2153, 2206, 2258, 2308, 2361, 2396, 2431, 2536, 2749, 2805, 2848, 2861, 2875, 2888, 2898, 2937, 2977, 3004, 3044 | 43 | +312/-498/72 | +269/-498/68 |
| base/video/vga_vide.c | 66, 112, 126, 147, 210, 273, 299, 343, 387, 403, 426, 435, 447, 605, 660, 687, 738, 807 | 18 | +72/-101/25 | +54/-101/25 |
| base/video/video.c | 90, 112, 134, 209, 213, 216, 345, 557, 564, 771, 800, 875, 887, 912, 920, 944, 952, 1011, 1020, 1105, 1118, 1127, 1146, 1189, 1216, 1245, 1312, 1324, 1342, 1350, 1372, 1380, 1492, 1510, 1522, 1531, 1546, 1666, 1749, 1755, 1767, 1845, 1857, 2185, 2191, 2220, 2294, 2314, 2324, 2414, 2474, 2481 | 52 | +284/-2990/75 | +232/-2990/87 |
| host/src/nt_cga.c | 87, 90, 241 | 3 | +62/-2339/18 | +59/-2339/18 |
| host/src/nt_graph.c | 88, 551, 621, 628, 633, 636, 645, 658, 665, 669, 718, 832, 879, 904, 911, 1109, 1137, 1180, 1382, 1397, 1472, 1508, 1588, 1602, 1798, 1811, 1814, 1827, 2118, 2121, 2182 | 31 | +170/-731/67 | +139/-731/63 |
| host/src/nt_keycd.c | 144, 185 | 2 | +23/-534/9 | +21/-534/8 |
| host/src/nt_sbfm.c | 135, 138, 148, 151 | 4 | +24/-147/7 | +20/-147/7 |
| host/src/nt_sound.c | 203, 238, 266, 359 | 4 | +24/-144/18 | +20/-144/14 |

GCC -E -dD -dI matched on 42 actual x86/x64 C commands,
including macros and include directives. Both inputs used the same scratch
path with the source directory first in the quote search. Every nonblank
output line matched in content, source name and effective line number after
interpreting preprocessor markers.

Additional branch proof for the P31 deferred positions in this batch.
For each site below, a separate scratch input injected a unique pragma
immediately before its original reset. Both CPU profiles on each host
emitted every marker exactly once. This excludes the skipped-arm case
on the supported commands. The uninstrumented comparison above separately
checks the combined withdrawal in each file. No probe enters the product.

host/inc/host_def.h defines EGG and VGG at lines 25 and 26. Both profiles
supply V7VGA and omit NEC_98 and REAL_VGA. The marker observation checks
the nested conditions together, including the selected else arms.

- host/src/nt_graph.c at 911 under `#ifndef NEC_98`.

Ten mirror paths, +0/-172. No tests or non-mirror sources changed.
172 points removed. XP +29196/-62844/6904 -> +29024/-62844/6898.
Verified all 476 hashes and recomputed all 217 differing rows against XP
with Git --numstat and -U3. 62 of the joint candidates remain in
23 files. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 87.59 s and 15 gates in 8.76 s. Built Dec 11 2026 19:57:16. SHA-256 `a8a04ee5adeaa23a73d28f3cadd6bb81cb71d2e54610c546c64d407e19d8eccb`
- x64 passed 182 units in 132.90 s and 15 gates in 10.70 s. Built Dec 11 2026 19:57:11. SHA-256 `1697b6da9d321cad9ed2d72872be9736137f572a12cfe282bea31307cdee4d1f`

## P35 conditional line mapping

Parent b808c09c. Each entry is a physical line in the parent. At every
listed directive the incoming logical line equals its operand on all
supported arms that reach it. Deletion places the next physical line at
that operand. Track both original and shortened offsets, fork at conditionals,
end error arms, union at endif and reset at surviving line directives.
Check retained body mappings including skipped siblings. Where the static
join is inconclusive, verify the actual arms as detailed below. Each listed directive
is absent from pinned XP. Original conditions and runtime code are unchanged.

| Path | Physical lines removed | Count | Before | After |
| --- | --- | ---: | --- | --- |
| base/video/ega_mode.c | 613, 654 | 2 | +7/-9/4 | +5/-9/4 |
| base/video/egwrtm12.c | 248, 272, 1075, 1099, 1154 | 5 | +33/-84/20 | +28/-84/20 |
| base/ccpu386/c_mem.h | 32 | 1 | +10/-18/2 | +9/-18/3 |
| base/inc/dma.h | 258, 261, 317 | 3 | +22/-100/10 | +19/-100/9 |
| base/inc/egagraph.h | 101, 105, 108, 119, 122 | 5 | +11/-12/5 | +6/-12/5 |
| base/inc/egavideo.h | 103 | 1 | +7/-26/3 | +6/-26/3 |
| base/inc/emm.h | 38, 68 | 2 | +14/-57/7 | +12/-57/7 |
| base/inc/floppy.h | 195, 434, 437 | 3 | +15/-37/7 | +12/-37/7 |
| base/inc/mouse.h | 34 | 1 | +3/-14/2 | +2/-14/1 |
| base/inc/printer.h | 47 | 1 | +7/-15/2 | +6/-15/2 |

GCC -E -dD -dI matched on 8 actual x86/x64 C commands,
including macros and include directives. Both inputs used the same scratch
path with the source directory first in the quote search. Every nonblank
output line matched in content, source name and effective line number after
interpreting preprocessor markers.

Additional branch proof for the P31 deferred positions in this batch.
For each site below, a separate scratch input injected a unique pragma
immediately before its original reset. Both CPU profiles on each host
emitted every marker exactly once. This excludes the skipped-arm case
on the supported commands. The uninstrumented comparison above separately
checks the combined withdrawal in each file. No probe enters the product.

host/inc/host_def.h defines EGG and VGG at lines 25 and 26. Both profiles
supply V7VGA and omit NEC_98 and REAL_VGA. The marker observation checks
the nested conditions together, including the selected else arms.

- base/video/ega_mode.c at 613, 654 under `#ifndef REAL_VGA / #ifdef EGG / #ifndef NEC_98 / #ifndef NTVDM / #ifdef GORE #else`.
- base/video/egwrtm12.c at 248 under `#if !defined(NTVDM) || (defined(NTVDM) && !defined(X86GFX) ) / #ifdef EGG / #ifndef NEC_98`.
- base/video/egwrtm12.c at 272 under `#if !defined(NTVDM) || (defined(NTVDM) && !defined(X86GFX) ) / #ifdef EGG / #ifndef NEC_98 / #ifdef BIGEND #else`.
- base/video/egwrtm12.c at 1075, 1099, 1154 under `#if !defined(NTVDM) || (defined(NTVDM) && !defined(X86GFX) ) / #ifdef EGG / #ifndef NEC_98 / #ifdef BACK_M #else`.

Ninja dependencies selected every affected C command among 748 per host.
Paired full source trees were checked against the main worktree before
editing. GCC -E -dD -dI emitted identical nonblank content. Preprocessor
markers confirmed the selected headers and mapped each emitted line.

Mappings matched exactly. The five P31 deferred egagraph.h controls
are inside EGG and VGG, both defined by host_def.h at lines 25 and 26.
NEC_98 is disabled. Both profiles on both hosts keep the nested declarations
at the same positions. Four of the original nine deferred header sites
remain outside the candidate count below.

x64 confirmed 76 pairs. base/ccpu386/c_mem.h 14, base/inc/dma.h 12, base/inc/egagraph.h 38, base/inc/egavideo.h 16, base/inc/emm.h 2, base/inc/floppy.h 6, base/inc/mouse.h 6, base/inc/printer.h 6.

x86 confirmed 76 pairs. base/ccpu386/c_mem.h 14, base/inc/dma.h 12, base/inc/egagraph.h 38, base/inc/egavideo.h 16, base/inc/emm.h 2, base/inc/floppy.h 6, base/inc/mouse.h 6, base/inc/printer.h 6.

Ten mirror paths, +0/-24. No tests or non-mirror sources changed.
24 points removed. XP +29024/-62844/6898 -> +29000/-62844/6897.
Verified all 476 hashes and recomputed all 217 differing rows against XP
with Git --numstat and -U3. 43 of the joint candidates remain in
14 files. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 93.18 s and 15 gates in 8.99 s. Built Dec 11 2026 20:04:45. SHA-256 `2291231e6bb130e8b0d29fdefe868106fefb65c2fc2cabdaa25f5860c3668339`
- x64 passed 182 units in 138.52 s and 15 gates in 11.24 s. Built Dec 11 2026 20:04:40. SHA-256 `834fcf0d0dd3fea1931822d9b811b8b3853ffd0a04661fdcaf7f28162fa79791`

## P36 conditional line mapping

Parent ac9e92e8. Each entry is a physical line in the parent. At every
listed directive the incoming logical line equals its operand on all
supported arms that reach it. Deletion places the next physical line at
that operand. Track both original and shortened offsets, fork at conditionals,
end error arms, union at endif and reset at surviving line directives.
Check retained body mappings including skipped siblings. Where the static
join is inconclusive, verify the actual arms as detailed below. Each listed directive
is absent from pinned XP. Original conditions and runtime code are unchanged.

| Path | Physical lines removed | Count | Before | After |
| --- | --- | ---: | --- | --- |
| base/inc/config.h | 272, 366, 390 | 3 | +10/-9/6 | +7/-9/5 |
| base/inc/egacpu.h | 97, 102, 105, 110, 124, 127, 151, 154, 258, 263 | 10 | +31/-255/6 | +21/-255/5 |
| base/inc/gfx_upd.h | 116, 119, 253, 256, 312 | 5 | +19/-32/9 | +14/-32/9 |
| base/inc/gvi.h | 78, 81, 170, 210, 213 | 5 | +28/-352/9 | +23/-352/9 |
| base/inc/ica.h | 187, 191 | 2 | +18/-59/8 | +16/-59/8 |
| base/inc/ios.h | 363, 493 | 2 | +36/-370/7 | +34/-370/8 |
| base/inc/rs232.h | 131, 135, 138, 190, 240, 248, 266 | 7 | +52/-417/15 | +45/-417/16 |
| base/inc/timer.h | 104 | 1 | +6/-5/4 | +5/-5/4 |
| base/inc/video.h | 202, 222 | 2 | +17/-117/8 | +15/-117/8 |
| host/inc/nt_graph.h | 118 | 1 | +16/-96/7 | +15/-96/7 |

Ninja dependencies selected every affected C command among 748 per host.
Paired full source trees were checked against the main worktree before
editing. GCC -E -dD -dI emitted identical nonblank content. Preprocessor
markers confirmed the selected headers and mapped each emitted line.

The video.h VGG path is enabled by host_def.h. The first x64 comparison
also exposed a mapping change in nt_cga.c. This consumer undefines BIGWIN
after host_def.h, skipping the nt_graph.h reset at parent line 118.
The extra physical line displaced the other arm. Removing it restores
SCALE and MAX_SCALE from 123 and 125 to XP 122 and 124. For BIGWIN users
the two macros remain at 115 and 118. The comparison repeated all x64
exceptions and checked x86 with the same rule. Every changed location must
move back exactly one line into 122-246 of nt_graph.h. The complete interval
in the candidate equals the pinned XP text. No other shift is accepted.
The two deferred sas.h positions remain outside the candidate count.

x64 confirmed 170 pairs. base/inc/config.h 77, base/inc/egacpu.h 46, base/inc/gfx_upd.h 54, base/inc/gvi.h 52, base/inc/ica.h 55, base/inc/ios.h 98, base/inc/rs232.h 6, base/inc/timer.h 49, base/inc/video.h 34, host/inc/nt_graph.h 20.

x86 confirmed 170 pairs. base/inc/config.h 77, base/inc/egacpu.h 46, base/inc/gfx_upd.h 54, base/inc/gvi.h 52, base/inc/ica.h 55, base/inc/ios.h 98, base/inc/rs232.h 6, base/inc/timer.h 49, base/inc/video.h 34, host/inc/nt_graph.h 20.

Ten mirror paths, +0/-38. No tests or non-mirror sources changed.
38 points removed. XP +29000/-62844/6897 -> +28962/-62844/6897.
Verified all 476 hashes and recomputed all 217 differing rows against XP
with Git --numstat and -U3. 7 of the joint candidates remain in
5 files. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 85.91 s and 15 gates in 7.80 s. Built Dec 11 2026 20:12:55. SHA-256 `1b49d6b6c3b5bf5da6f2015f093c3b8a3eeb589b129fb725b614f0e6254504d0`
- x64 passed 182 units in 134.59 s and 15 gates in 10.50 s. Built Dec 11 2026 20:12:51. SHA-256 `37bf5713ddf2153a4ad8064117e0636a20ce204bd89dea3790ad792798bd1161`

## P37 conditional line mapping

Parent d14894ea. Positions are physical lines in the parent. The five
headers finish the 701 P30 hits. Five C files were independently rescanned
after the earlier withdrawals. Removing each listed reset places the next
line at the incoming logical position. The exception is sas.h position 195,
where the reset moves to the common exit with a corrected XP operand.
The table counts removed physical lines. The relocated reset receives no
credit as a removed point.

| Path | Physical lines removed | Count | Before | After |
| --- | --- | ---: | --- | --- |
| base/inc/base_def.h | 49 | 1 | +8/-66/3 | +7/-66/3 |
| base/inc/bios.h | 336 | 1 | +35/-256/7 | +34/-256/7 |
| base/inc/cpu4.h | 81 | 1 | +8/-36/3 | +7/-36/4 |
| base/inc/sas.h | 195, 332, 338, 342, 709 | 5 | +41/-479/16 | +37/-479/18 |
| base/inc/xt.h | 52 | 1 | +11/-33/5 | +10/-33/5 |
| base/keymouse/keybd_io.c | 619, 678, 690, 724 | 4 | +50/-643/20 | +46/-643/18 |
| base/keymouse/ppi.c | 106 | 1 | +32/-27/8 | +31/-27/7 |
| base/support/time_day.c | 206, 215, 261, 449, 760 | 5 | +41/-284/18 | +36/-284/17 |
| base/system/at_dma.c | 163, 174, 210, 239, 246, 256, 329, 357, 364, 373, 383, 401, 412, 421, 436, 445, 464, 541 | 18 | +154/-121/34 | +136/-121/19 |
| base/system/cmos.c | 624, 632, 879 | 3 | +167/-216/25 | +164/-216/23 |

GCC -E -dD -dI matched on 20 actual x86/x64 C commands,
including macros and include directives. Both inputs used the same scratch
path with the source directory first in the quote search. Every nonblank
output line matched in content, source name and effective line number after
interpreting preprocessor markers.

Header proof. Each host had 547 affected commands among 748 C commands.
The two complete scratch trees differed only at the five headers. The
control matched the parent after LF normalization. GCC -E -dD -dI content
and inclusion of the expected headers matched. Mappings matched except
for three corrected macro locations in sas.h.

The CPU_40_STYLE arm bypasses the old reset at physical 195. Removing it
alone in nt_graph.c and nt_cga.c shifted exec_sw_interrupt from 269 to 268,
further from XP 276 in both profiles on both hosts. The candidate instead
moves the reset to immediately after the common endif at physical 260,
setting the next line to 272. Parent physical 261-285 equals XP 272-296.
The following source now maps identically on both arms. The other deferred
sas.h reset at 709 is inside the EGG and non-STINGER arm. host_def.h
defines EGG and the compiler comparisons check this withdrawal together
with the three remaining resets and the relocation.

Of 122 sas.h consumers per host, the 109 compiled with CPU_40_STYLE
each corrected exec_sw_interrupt 269 -> 276, PC_MEM_SIZE 284 -> 291 and
MEMORY_TOP 285 -> 292. The other 13 and the 425 unaffected consumers
had no position changes. No macro text or expansion changed.

x64 confirmed 547 pairs. base/inc/base_def.h 547, base/inc/bios.h 64, base/inc/cpu4.h 113, base/inc/sas.h 122, base/inc/xt.h 387.

x86 confirmed 547 pairs. base/inc/base_def.h 547, base/inc/bios.h 64, base/inc/cpu4.h 113, base/inc/sas.h 122, base/inc/xt.h 387.

Additional pass. Re-evaluating offset joins on the projected 65-file
result and repeating to a fixed point for C files found 231 more sites
in 26 paths. Each file was compared separately with the projected headers.
All 104 GCC command pairs matched, including location data. The five C
files in the table above withdraw 31 of them. The remaining 200 in 21
files still require individual review. The following physical positions
are relative to the unchanged C files at this commit.

- base/system/ica.c 149, 186, 322, 1868.
- base/system/idetect.c 327.
- base/system/illegalp.c 170.
- base/system/rom.c 76, 460, 470.
- base/system/timer.c 250, 380, 392, 407, 515, 529, 547, 720, 751, 898, 964, 1009, 1757, 1927, 2368, 2395.
- base/video/cga.c 351, 1067, 1117, 1257.
- base/video/ega_prts.c 1199, 1259, 1349, 1542, 1617, 1631, 1691, 1716, 1749, 1777, 2085, 2134, 2151, 2183, 2209, 2233, 2253, 2284, 2299, 2352, 2417, 2437, 2626, 2746, 2798, 2811, 2831, 2967, 2994.
- base/video/ega_read.c 258, 292, 335, 476, 547.
- base/video/ega_vide.c 384, 617, 636, 841, 912, 980, 1467, 1556, 1624, 1742, 1794, 1814, 1824, 1866, 1914, 1965, 2013, 2116, 2168.
- base/video/ega_writ.c 255.
- base/video/egwrtm12.c 1131.
- base/video/gfx_updt.c 541, 573, 581, 610, 618, 633, 888, 985, 1097, 1298, 1435, 1602, 1765, 1773, 1789, 1811, 2057, 2146, 2203, 2211, 2427, 2454, 2618, 2642, 2759, 2784, 2924, 2944, 3035, 3052, 3141, 3158, 3249, 3270, 3302, 3333, 3345, 3363, 3375, 3404, 3437, 3506, 3523, 3540, 3566, 3591, 3617, 3640, 3648, 3829, 3983.
- base/video/gvi.c 282.
- base/video/v7_ports.c 97, 128, 454, 646, 724, 781.
- base/video/v7_video.c 115, 145, 178, 255, 468, 501, 536.
- base/video/vga_mode.c 542.
- base/video/vga_prts.c 890, 996, 1083, 1121, 1174, 1220, 1823, 1894, 1916, 1945, 1967, 1990, 2011, 2039, 2056, 2123, 2144, 2353, 2370, 2497, 2552, 2766, 2808, 2820, 2833, 2845, 2854, 2888, 2931, 2957, 2991, 3050.
- base/video/vga_vide.c 116, 129, 261, 410, 428, 581, 641, 666, 999.
- host/src/nt_cga.c 243.
- host/src/nt_graph.c 557, 727, 827, 894, 1456.
- host/src/nt_sound.c 226, 255, 341.

Header candidates from the first repeat scan remain unverified.

- base/inc/bios.h 338.
- base/inc/config.h 375, 392.
- base/inc/video.h 254.

### Generated rule follow-up, no withdrawal credited

S_2109 in base/cvidc/sevid000.c has exactly five accesses to result slot 3.
In order, local lines 2484 and 2530 store bytes 0 and 1 (j_c_lang.h 36-38).
Lines 2554 and 2608 extract bits 16-23 and 24-31, and 2638 reads all 32
bits into r2. The corresponding XP accesses are 2510, 2556, 2580, 2634
and 2664. Neither computed high byte is stored back to slot 3. The local
zeroing at 2430 is the only initializer of the two high bytes. Removing
it alone would expose indeterminate data at all three wide reads.

evidfunc.c 813 registers the rule in the mode-1 unchained table.
ev_glue.c 518 copies the DWORD callback and 432 invokes it from
read_dword_ev_glue. The d_read field is declared in cpu_vid.h 100. All
production C accesses by field name are in ev_glue.c. No product invocation of this glue was found. The CPU path
through ccpusas4.c 797, 1703-1742 and 649-650 uses two w_read calls.
The registration establishes no product use of the DWORD result.
Keep this item unresolved together with the separate direct-rule contract
and partial-write issue. No production necessity is inferred from a test.

Ten mirror paths, +1/-40. No tests or non-mirror sources changed.
39 points removed. XP +28962/-62844/6897 -> +28923/-62844/6879.
Verified all 476 hashes and recomputed all 217 differing rows against XP.
The original 701 controls have 700 withdrawals and one relocation. The
additional C-file pass and the wider point-by-point audit remain open.


Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 78.22 s and 15 gates in 8.24 s. Built Dec 11 2026 20:24:11. SHA-256 `d6ad79641c9899c3f370f99dc8fd8fe6d1d8a3797ce2ee50449aad930dfd3a32`
- x64 passed 182 units in 123.40 s and 15 gates in 10.09 s. Built Dec 11 2026 20:24:07. SHA-256 `dc6421c4dfaa218d7e2c7661f88ab11a950c7571b21a62fd9a432b76b8396930`

## P38 source position verification

Parent 0687e76b. The table identifies physical lines in that parent.
Every entry removes an XP-absent line directive. The preceding mapping
already puts the next retained line at the directive operand after
withdrawal. The comparison checks all withdrawals together within each file.

| Path | Physical lines removed | Count | Before | After |
| --- | --- | ---: | --- | --- |
| base/system/ica.c | 149, 186, 322, 1868 | 4 | +243/-528/48 | +239/-528/46 |
| base/system/idetect.c | 327 | 1 | +21/-158/9 | +20/-158/9 |
| base/system/illegalp.c | 170 | 1 | +14/-233/7 | +13/-233/7 |
| base/system/rom.c | 76, 460, 470 | 3 | +51/-259/25 | +48/-259/23 |
| base/system/timer.c | 250, 380, 392, 407, 515, 529, 547, 720, 751, 898, 964, 1009, 1757, 1927, 2368, 2395 | 16 | +505/-762/69 | +489/-762/60 |
| base/video/cga.c | 351, 1067, 1117, 1257 | 4 | +33/-284/18 | +29/-284/16 |
| base/video/ega_prts.c | 1199, 1259, 1349, 1542, 1617, 1631, 1691, 1716, 1749, 1777, 2085, 2134, 2151, 2183, 2209, 2233, 2253, 2284, 2299, 2352, 2417, 2437, 2626, 2746, 2798, 2811, 2831, 2967, 2994 | 29 | +78/-635/45 | +49/-635/20 |
| base/video/ega_read.c | 258, 292, 335, 476, 547 | 5 | +55/-344/22 | +50/-344/18 |
| base/video/ega_vide.c | 384, 617, 636, 841, 912, 980, 1467, 1556, 1624, 1742, 1794, 1814, 1824, 1866, 1914, 1965, 2013, 2116, 2168 | 19 | +153/-661/64 | +134/-661/53 |
| base/video/ega_writ.c | 255 | 1 | +33/-331/15 | +32/-331/14 |

For the C files, each site emitted its own scratch pragma immediately
before the original reset on every actual GCC command. Separate unmarked
pairs used the same scratch filename and original quote directory.
All 40 x86/x64 command pairs matched under -E -dD -dI, including
macro definitions, include directives, filenames and logical positions of
every nonblank output line after interpreting line markers.

The P37 list still has 117 C positions and four header positions pending.

Ten mirror paths, +0/-83. No tests or non-mirror sources changed.
83 points removed. XP +28923/-62844/6879 -> +28840/-62844/6823.
Verified all 476 hashes and recomputed all 217 differing rows against XP
with Git --numstat and -U3. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 81.79 s and 15 gates in 8.52 s. Built Dec 11 2026 20:34:33. SHA-256 `2f24952328dd846aba9a3ccf7da4b7bfccbc15e543c367a2b759be35812e3569`
- x64 passed 182 units in 131.60 s and 15 gates in 11.22 s. Built Dec 11 2026 20:34:29. SHA-256 `d0fbac82db40fce3a15cf98be1f720320ec30ae765f9459edebaeb195758fd48`

## P39 source position verification

Parent b8d6f5cb. The table identifies physical lines in that parent.
Every entry removes an XP-absent line directive. The preceding mapping
already puts the next retained line at the directive operand after
withdrawal. The comparison checks all withdrawals together within each file.

| Path | Physical lines removed | Count | Before | After |
| --- | --- | ---: | --- | --- |
| base/video/egwrtm12.c | 1131 | 1 | +28/-84/20 | +27/-84/20 |
| base/video/gfx_updt.c | 541, 573, 581, 610, 618, 633, 888, 985, 1097, 1298, 1435, 1602, 1765, 1773, 1789, 1811, 2057, 2146, 2203, 2211, 2427, 2454, 2618, 2642, 2759, 2784, 2924, 2944, 3035, 3052, 3141, 3158, 3249, 3270, 3302, 3333, 3345, 3363, 3375, 3404, 3437, 3506, 3523, 3540, 3566, 3591, 3617, 3640, 3648, 3829, 3983 | 51 | +404/-3493/134 | +353/-3493/102 |
| base/video/gvi.c | 282 | 1 | +35/-61/11 | +34/-61/11 |
| base/video/v7_ports.c | 97, 128, 454, 646, 724, 781 | 6 | +9/-7/8 | +3/-7/2 |
| base/video/v7_video.c | 115, 145, 178, 255, 468, 501, 536 | 7 | +14/-11/10 | +7/-11/4 |
| base/video/vga_mode.c | 542 | 1 | +50/-243/27 | +49/-243/26 |
| base/video/vga_prts.c | 890, 996, 1083, 1121, 1174, 1220, 1823, 1894, 1916, 1945, 1967, 1990, 2011, 2039, 2056, 2123, 2144, 2353, 2370, 2497, 2552, 2766, 2808, 2820, 2833, 2845, 2854, 2888, 2931, 2957, 2991, 3050 | 32 | +269/-498/68 | +237/-498/39 |
| base/video/vga_vide.c | 116, 129, 261, 410, 428, 581, 641, 666, 999 | 9 | +54/-101/25 | +45/-101/17 |
| host/src/nt_cga.c | 243 | 1 | +59/-2339/18 | +58/-2339/18 |
| host/src/nt_graph.c | 557, 727, 827, 894, 1456 | 5 | +139/-731/63 | +134/-731/60 |

For the C files, each site emitted its own scratch pragma immediately
before the original reset on every actual GCC command. Separate unmarked
pairs used the same scratch filename and original quote directory.
All 40 x86/x64 command pairs matched under -E -dD -dI, including
macro definitions, include directives, filenames and logical positions of
every nonblank output line after interpreting line markers.

The P37 list still has 3 C positions and four header positions pending.

Ten mirror paths, +0/-114. No tests or non-mirror sources changed.
114 points removed. XP +28840/-62844/6823 -> +28726/-62844/6738.
Verified all 476 hashes and recomputed all 217 differing rows against XP
with Git --numstat and -U3. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 81.28 s and 15 gates in 8.71 s. Built Dec 11 2026 20:40:11. SHA-256 `00fe95da3eb3b96ad4789ca12e1ff9ff013d782269db4351283f3d8fad485431`
- x64 passed 182 units in 134.59 s and 15 gates in 10.80 s. Built Dec 11 2026 20:40:07. SHA-256 `bc723901fef5e6d53924e9ea6c5b994df2fddd42c553009e5aaff10015da67c7`

## P40 source position verification

Parent 185fe402. The table identifies physical lines in that parent.
Every entry removes an XP-absent line directive. The preceding mapping
already puts the next retained line at the directive operand after
withdrawal. The comparison checks all withdrawals together within each file.

| Path | Physical lines removed | Count | Before | After |
| --- | --- | ---: | --- | --- |
| host/src/nt_sound.c | 186, 226, 255, 341 | 4 | +20/-144/14 | +16/-144/10 |
| base/inc/bios.h | 338 | 1 | +34/-256/7 | +33/-256/8 |
| base/inc/config.h | 375, 392 | 2 | +7/-9/5 | +5/-9/3 |
| base/inc/video.h | 254 | 1 | +15/-117/8 | +14/-117/8 |
| base/support/time_day.c | 719 | 1 | +36/-284/17 | +35/-284/16 |
| base/video/cga.c | 1229 | 1 | +29/-284/16 | +28/-284/15 |
| base/video/ega_prts.c | 1330, 1376, 1654, 2487, 2492, 2544, 2591 | 7 | +49/-635/20 | +42/-635/18 |
| base/video/ega_vide.c | 203, 684, 813, 1166, 1276, 1400, 1699, 2069 | 8 | +134/-661/53 | +126/-661/47 |
| base/video/ega_writ.c | 174, 235, 563 | 3 | +32/-331/14 | +29/-331/12 |
| base/video/vga_vide.c | 283, 326, 370 | 3 | +45/-101/17 | +42/-101/14 |

For the C files, each site emitted its own scratch pragma immediately
before the original reset on every actual GCC command. Separate unmarked
pairs used the same scratch filename and original quote directory.
All 28 x86/x64 command pairs matched under -E -dD -dI, including
macro definitions, include directives, filenames and logical positions of
every nonblank output line after interpreting line markers.

Header proof. From 748 C commands per host, Ninja dependencies selected
111 consumers per host. The control tree matched the parent after LF
normalization. Each header position emitted its own marker in all of
its consumers. Unmarked -E -dD -dI pairs matched in nonblank content,
include paths and logical line numbers after root normalization. The
seven C files were separately checked with the candidate headers.
The initial nt_sound.c probe rejected CRLF input before preprocessing.
The LF-normalized retry matched the parent and covered all four sites.

x64 base/inc/bios.h 64, base/inc/config.h 77, base/inc/video.h 34.

x86 base/inc/bios.h 64, base/inc/config.h 77, base/inc/video.h 34.

This finishes the 200 C positions and four header positions from P37.
A separate marker walk traced literal line controls on actual compiler
paths in 92 C files of the projected result. For each command, compare
the reset operand to the preceding active operand plus the intervening
physical line count, or to its physical position before any reset.
59 further equality candidates appeared in 21 files. The table includes
nt_sound.c position 186 and the six other C files from that walk. The
three previously listed nt_sound.c positions are checked in the same pair.

Remaining equality candidates from the P40 walk, 35 in 14 files. Positions refer to this commit.

- base/keymouse/ppi.c 169.
- base/system/ica.c 1152.
- base/system/idetect.c 246.
- base/system/quick_ev.c 985.
- base/system/rom.c 279.
- base/system/timer.c 1736, 2197, 2310, 2448.
- base/video/ega_read.c 493.
- base/video/gfx_updt.c 356, 396, 483, 585, 597, 1177, 2369, 3418, 3651, 3727, 3732, 3813, 3943.
- base/video/vga_mode.c 416.
- base/video/vga_prts.c 564, 1033, 2202, 2207, 2257, 2306.
- base/video/video.c 318.
- host/src/nt_cga.c 206.
- host/src/nt_graph.c 910, 1615.
- host/src/nt_sbdsp.c 2225.

Ten mirror paths, +0/-31. No tests or non-mirror sources changed.
31 points removed. XP +28726/-62844/6738 -> +28695/-62844/6718.
Verified all 476 hashes and recomputed all 217 differing rows against XP
with Git --numstat and -U3. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 81.04 s and 15 gates in 8.30 s. Built Dec 11 2026 20:47:01. SHA-256 `a858aad83ceb630e3df8a9092736d5cd466c4ed95ebcb6884287a164201abfaa`
- x64 passed 182 units in 134.32 s and 15 gates in 10.75 s. Built Dec 11 2026 20:46:57. SHA-256 `830f574d3e9994e5ede14d3109a9c2186c3beb76e087bb75230c175b595f07b8`

## P41 source position verification

Parent 7a1683fa. The table identifies physical lines in that parent.
Every entry removes an XP-absent line directive. The reset either has no output before the next active reset or
already agrees with the incoming line after earlier withdrawals. The comparison checks all withdrawals together within each file.

| Path | Physical lines removed | Count | Before | After |
| --- | --- | ---: | --- | --- |
| base/bios/bootstra.c | 6 | 1 | +10/-28/5 | +9/-28/5 |
| base/bios/reset.c | 901, 906, 911 | 3 | +72/-864/34 | +69/-864/34 |
| base/ccpu386/c_intr.c | 479 | 1 | +21/-43/9 | +20/-43/9 |
| base/ccpu386/c_main.c | 527, 4307 | 2 | +246/-461/66 | +244/-461/66 |
| base/ccpu386/c_xfer.c | 146 | 1 | +4/-20/2 | +3/-20/2 |
| base/ccpu386/call.c | 254, 310 | 2 | +14/-34/7 | +12/-34/7 |
| base/ccpu386/ccpusas4.c | 297 | 1 | +77/-60/19 | +76/-60/19 |
| base/comms/com.c | 84, 124, 242, 252, 311, 559, 626, 629, 666, 681, 701, 719, 731, 754, 787, 793, 889, 944, 962, 986, 1026, 1040, 1083, 1094, 1409, 1450, 1510, 1938, 2152, 2157 | 30 | +331/-2574/72 | +301/-2574/72 |
| base/comms/printer.c | 186, 190, 510, 515, 587, 590, 808, 813 | 8 | +148/-432/31 | +140/-432/31 |
| base/comms/printer_.c | 195 | 1 | +17/-63/7 | +16/-63/7 |

For the C files, each site emitted its own scratch pragma immediately
before the original reset on every actual GCC command. Separate unmarked
pairs used the same scratch filename and original quote directory.
All 40 x86/x64 command pairs matched under -E -dD -dI, including
macro definitions, include directives, filenames and logical positions of
every nonblank output line after interpreting line markers.

Separate marker runs identified every executed reset in each file under
the two CPU profiles on both hosts. Between each pair in the table below,
the first reset has no nonblank output before the second reset replaces
it. This includes macro definitions and include directives. EOF terminates
the file. Equality entries instead already have the required incoming
position. Joint entries become equal after earlier withdrawals. The
unmarked comparison verifies the combined effect including skipped arms.

| File | Superseded reset -> next active reset | Equal | Joint |
| --- | --- | --- | --- |
| base/bios/bootstra.c | 6 -> 52 | - | - |
| base/bios/reset.c | 901 -> 916, 906 -> 916, 911 -> 916 | - | - |
| base/ccpu386/c_intr.c | 479 -> 483 | - | - |
| base/ccpu386/c_main.c | 527 -> 532, 4307 -> 4312 | - | - |
| base/ccpu386/c_xfer.c | 146 -> 157 | - | - |
| base/ccpu386/call.c | 254 -> 265, 310 -> 321 | - | - |
| base/ccpu386/ccpusas4.c | 297 -> 302 | - | - |
| base/comms/com.c | 84 -> 88, 124 -> 128, 242 -> 257, 252 -> 257, 311 -> 322, 559 -> 565, 626 -> 633, 629 -> 633, 666 -> 670, 681 -> 685, 701 -> 705, 719 -> 723, 731 -> 735, 754 -> 758, 787 -> 797, 793 -> 797, 889 -> 893, 944 -> 948, 962 -> 966, 986 -> 990, 1026 -> 1030, 1040 -> 1044, 1083 -> 1099, 1094 -> 1099, 1409 -> 1414, 1450 -> 1456, 1510 -> 1515, 1938 -> 1943, 2152 -> 2169, 2157 -> 2169 | - | - |
| base/comms/printer.c | 186 -> 219, 190 -> 219, 510 -> 523, 515 -> 523, 587 -> 595, 590 -> 595, 808 -> EOF, 813 -> EOF | - | - |
| base/comms/printer_.c | 195 -> EOF | - | - |

The P40 repeat scan left 35 equality positions. A subsequent pass over
92 C files adds 128 superseded resets and one further equality after
removing intervening controls. All positions in these tables use the
physical numbers of the parent, including the P40 reductions.

Pending from this set, 114 in 31 files.

Ten mirror paths, +0/-50. No tests or non-mirror sources changed.
50 points removed. XP +28695/-62844/6718 -> +28645/-62844/6718.
Verified all 476 hashes and recomputed all 217 differing rows against XP
with Git --numstat and -U3. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 83.44 s and 15 gates in 8.30 s. Built Dec 11 2026 20:52:48. SHA-256 `4047a3658045e1df8e97e4ca501a548aeaf6892f3f3a0d2c9b6cd513002d85f1`
- x64 passed 182 units in 136.90 s and 15 gates in 10.27 s. Built Dec 11 2026 20:52:44. SHA-256 `98298ee7a27c726ef60533ab79124a0b04dbaee4776af41edcbe7d0d9997bdff`

## P42 source position verification

Parent e91b3022. The table identifies physical lines in that parent.
Every entry removes an XP-absent line directive. The reset either has no output before the next active reset or
already agrees with the incoming line after earlier withdrawals. The comparison checks all withdrawals together within each file.

| Path | Physical lines removed | Count | Before | After |
| --- | --- | ---: | --- | --- |
| base/disks/diskbios.c | 429, 433 | 2 | +56/-924/24 | +54/-924/24 |
| base/disks/floppy.c | 141 | 1 | +62/-2669/31 | +61/-2669/32 |
| host/src/nt_cga.c | 122, 206, 604 | 3 | +58/-2339/18 | +55/-2339/17 |
| base/keymouse/keyba.c | 226, 2368, 2474, 2499, 2503, 2599, 2692 | 7 | +272/-1195/69 | +265/-1195/69 |
| base/keymouse/keybd_io.c | 165, 199, 203 | 3 | +46/-643/18 | +43/-643/18 |
| base/keymouse/mouse.c | 210, 458 | 2 | +105/-223/16 | +103/-223/16 |
| base/keymouse/ppi.c | 169 | 1 | +31/-27/7 | +30/-27/7 |
| base/support/ios.c | 44, 161, 190, 931 | 4 | +48/-171/20 | +44/-171/20 |
| base/support/time_day.c | 90 | 1 | +35/-284/16 | +34/-284/16 |
| base/system/cmos.c | 357, 743, 748 | 3 | +164/-216/23 | +161/-216/23 |

For the C files, each site emitted its own scratch pragma immediately
before the original reset on every actual GCC command. Separate unmarked
pairs used the same scratch filename and original quote directory.
All 40 x86/x64 command pairs matched under -E -dD -dI, including
macro definitions, include directives, filenames and logical positions of
every nonblank output line after interpreting line markers.

Separate marker runs identified every executed reset in each file under
the two CPU profiles on both hosts. Between each pair in the table below,
the first reset has no nonblank output before the second reset replaces
it. This includes macro definitions and include directives. EOF terminates
the file. Equality entries instead already have the required incoming
position. Joint entries become equal after earlier withdrawals. The
unmarked comparison verifies the combined effect including skipped arms.

| File | Superseded reset -> next active reset | Equal | Joint |
| --- | --- | --- | --- |
| base/disks/diskbios.c | 429 -> 437, 433 -> 437 | - | - |
| base/disks/floppy.c | 141 -> 150 | - | - |
| host/src/nt_cga.c | 122 -> 126, 604 -> EOF | 206 | - |
| base/keymouse/keyba.c | 226 -> 231, 2368 -> 2373, 2474 -> 2479, 2499 -> 2503, 2599 -> 2605, 2692 -> EOF | - | 2503 |
| base/keymouse/keybd_io.c | 165 -> 174, 199 -> 208, 203 -> 208 | - | - |
| base/keymouse/mouse.c | 210 -> 214, 458 -> 463 | - | - |
| base/keymouse/ppi.c | - | 169 | - |
| base/support/ios.c | 44 -> 67, 161 -> 166, 190 -> 195, 931 -> 936 | - | - |
| base/support/time_day.c | 90 -> 100 | - | - |
| base/system/cmos.c | 357 -> 362, 743 -> 753, 748 -> 753 | - | - |

Pending from this set, 87 in 21 files.

Ten mirror paths, +0/-27. No tests or non-mirror sources changed.
27 points removed. XP +28645/-62844/6718 -> +28618/-62844/6718.
Verified all 476 hashes and recomputed all 217 differing rows against XP
with Git --numstat and -U3. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 91.49 s and 15 gates in 9.06 s. Built Dec 11 2026 20:58:00. SHA-256 `243ad1efb803ccdbe8f487ae320ca55fb4a2b5298b0924baadd0fc06873ac6e1`
- x64 passed 182 units in 139.06 s and 15 gates in 11.01 s. Built Dec 11 2026 20:57:56. SHA-256 `5df1d4fdad936c0eb4573069f0b0e1344577b6d57065c2f00d1a57028940f5f7`

## P43 source position verification

Parent 3a47c828. The table identifies physical lines in that parent.
Every entry removes an XP-absent line directive. The reset either has no output before the next active reset or
already agrees with the incoming line after earlier withdrawals. The comparison checks all withdrawals together within each file.

| Path | Physical lines removed | Count | Before | After |
| --- | --- | ---: | --- | --- |
| base/system/ica.c | 1152, 1601 | 2 | +239/-528/46 | +237/-528/46 |
| base/system/idetect.c | 213, 246 | 2 | +20/-158/9 | +18/-158/9 |
| base/system/quick_ev.c | 63, 221, 985 | 3 | +356/-179/41 | +353/-179/42 |
| host/src/nt_graph.c | 910, 1615, 1747 | 3 | +134/-731/60 | +131/-731/59 |
| base/system/timer.c | 73, 449, 456, 1705, 1736, 1923, 1945, 2197, 2310, 2333, 2338, 2448 | 12 | +489/-762/60 | +477/-762/60 |
| base/video/cga.c | 1120, 1169, 1175 | 3 | +28/-284/15 | +25/-284/15 |
| base/video/ega_read.c | 493 | 1 | +50/-344/18 | +49/-344/18 |
| base/video/ega_vide.c | 139, 152, 259, 644, 1241, 1263 | 6 | +126/-661/47 | +120/-661/47 |
| base/video/ega_writ.c | 206 | 1 | +29/-331/12 | +28/-331/12 |
| base/video/egwrtm12.c | 126 | 1 | +27/-84/20 | +26/-84/20 |

For the C files, each site emitted its own scratch pragma immediately
before the original reset on every actual GCC command. Separate unmarked
pairs used the same scratch filename and original quote directory.
All 40 x86/x64 command pairs matched under -E -dD -dI, including
macro definitions, include directives, filenames and logical positions of
every nonblank output line after interpreting line markers.

Separate marker runs identified every executed reset in each file under
the two CPU profiles on both hosts. Between each pair in the table below,
the first reset has no nonblank output before the second reset replaces
it. This includes macro definitions and include directives. EOF terminates
the file. Equality entries instead already have the required incoming
position. Joint entries become equal after earlier withdrawals. The
unmarked comparison verifies the combined effect including skipped arms.

| File | Superseded reset -> next active reset | Equal | Joint |
| --- | --- | --- | --- |
| base/system/ica.c | 1601 -> 1610 | 1152 | - |
| base/system/idetect.c | 213 -> 230 | 246 | - |
| base/system/quick_ev.c | 63 -> 68, 221 -> 231 | 985 | - |
| host/src/nt_graph.c | 1747 -> 1754 | 910, 1615 | - |
| base/system/timer.c | 73 -> 82, 449 -> 461, 456 -> 461, 1705 -> 1709, 1923 -> 1932, 1945 -> 1950, 2333 -> 2342, 2338 -> 2342 | 1736, 2197, 2310, 2448 | - |
| base/video/cga.c | 1120 -> 1125, 1169 -> 1179, 1175 -> 1179 | - | - |
| base/video/ega_read.c | - | 493 | - |
| base/video/ega_vide.c | 139 -> 145, 152 -> 163, 259 -> 266, 644 -> 648, 1241 -> 1247, 1263 -> 1267 | - | - |
| base/video/ega_writ.c | 206 -> 218 | - | - |
| base/video/egwrtm12.c | 126 -> 151 | - | - |

Pending from this set, 53 in 11 files.

Ten mirror paths, +0/-34. No tests or non-mirror sources changed.
34 points removed. XP +28618/-62844/6718 -> +28584/-62844/6718.
Verified all 476 hashes and recomputed all 217 differing rows against XP
with Git --numstat and -U3. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 89.96 s and 15 gates in 8.89 s. Built Dec 11 2026 21:03:14. SHA-256 `fe609227e12fe9c200284e93bd11db62ff02247f04a65757d2cde7d31d7b07ca`
- x64 passed 182 units in 141.89 s and 15 gates in 10.24 s. Built Dec 11 2026 21:03:10. SHA-256 `8faf79e9a49f756aa8b3d8ab684cfa043ba5fcc764bb7b29ca9f937447c33464`

## P44 source position verification

Parent d8143221. The table identifies physical lines in that parent.
Every entry removes an XP-absent line directive. The reset either has no output before the next active reset or
already agrees with the incoming line after earlier withdrawals. The comparison checks all withdrawals together within each file.

| Path | Physical lines removed | Count | Before | After |
| --- | --- | ---: | --- | --- |
| base/video/gfx_updt.c | 356, 396, 483, 585, 597, 1177, 2369, 3418, 3611, 3651, 3689, 3709, 3727, 3732, 3813, 3943, 3948 | 17 | +353/-3493/102 | +336/-3493/102 |
| base/video/gvi.c | 160 | 1 | +34/-61/11 | +33/-61/11 |
| base/video/vga_mode.c | 126, 260, 322, 416 | 4 | +49/-243/26 | +45/-243/26 |
| base/video/vga_prts.c | 564, 1033, 2202, 2207, 2257, 2306, 3024 | 7 | +237/-498/39 | +230/-498/39 |
| base/video/vga_vide.c | 161 | 1 | +42/-101/14 | +41/-101/14 |
| base/video/video.c | 138, 144, 318, 332, 849, 1275, 2167, 2488, 2779, 2847, 2852, 2859 | 12 | +232/-2990/87 | +220/-2990/86 |
| base/disks/floppy_i.c | 69, 74, 102, 169 | 4 | +34/-895/12 | +30/-895/12 |
| base/system/rom.c | 279 | 1 | +48/-259/23 | +47/-259/23 |
| host/src/nt_keycd.c | 22, 448, 464 | 3 | +21/-534/8 | +18/-534/8 |
| host/src/nt_sbdsp.c | 2217, 2225 | 2 | +534/-1059/33 | +532/-1059/33 |

For the C files, each site emitted its own scratch pragma immediately
before the original reset on every actual GCC command. Separate unmarked
pairs used the same scratch filename and original quote directory.
All 40 x86/x64 command pairs matched under -E -dD -dI, including
macro definitions, include directives, filenames and logical positions of
every nonblank output line after interpreting line markers.

Separate marker runs identified every executed reset in each file under
the two CPU profiles on both hosts. Between each pair in the table below,
the first reset has no nonblank output before the second reset replaces
it. This includes macro definitions and include directives. EOF terminates
the file. Equality entries instead already have the required incoming
position. Joint entries become equal after earlier withdrawals. The
unmarked comparison verifies the combined effect including skipped arms.

| File | Superseded reset -> next active reset | Equal | Joint |
| --- | --- | --- | --- |
| base/video/gfx_updt.c | 3611 -> 3615, 3689 -> 3693, 3709 -> 3713, 3948 -> EOF | 356, 396, 483, 585, 597, 1177, 2369, 3418, 3651, 3727, 3732, 3813, 3943 | - |
| base/video/gvi.c | 160 -> 165 | - | - |
| base/video/vga_mode.c | 126 -> 137, 260 -> 264, 322 -> 326 | 416 | - |
| base/video/vga_prts.c | 3024 -> 3030 | 564, 1033, 2202, 2207, 2257, 2306 | - |
| base/video/vga_vide.c | 161 -> 166 | - | - |
| base/video/video.c | 138 -> 155, 144 -> 155, 332 -> 337, 849 -> 857, 1275 -> 1279, 2167 -> 2171, 2488 -> 2492, 2779 -> 2784, 2847 -> EOF, 2852 -> EOF, 2859 -> EOF | 318 | - |
| base/disks/floppy_i.c | 69 -> 78, 74 -> 78, 102 -> 107, 169 -> 174 | - | - |
| base/system/rom.c | - | 279 | - |
| host/src/nt_keycd.c | 22 -> 41, 448 -> 453, 464 -> 470 | - | - |
| host/src/nt_sbdsp.c | 2217 -> 2221 | 2225 | - |

Pending from this set, 1 in 1 files.

- host/src/nt_sbmid.c 732.

### C source-location witnesses

Physical lines below refer to the files after this batch. A tuple is
directive / retained source / XP line / position without that directive.
The retained line matches the pinned XP bytes in the Git alignment and
emits a nonblank line at this XP position under all indicated GCC commands.
Withdrawing the directive changes that position by incoming minus operand.
This is a concrete source-location dependency under the mirror coding rule.
The command count combines both hosts and the supported CPU profiles.
Unresolved positions have no such common witness yet.

| File | Commands | Directive / retained / XP / without | Unresolved |
| --- | ---: | --- | --- |
| base/bios/bootstra.c | 4 | 51/58/63/57, 72/89/101/93, 104/152/171/163 | - |
| base/bios/cmos_bis.c | 4 | 41/154/158/153 | - |
| base/bios/equipmnt.c | 4 | 26/48/52/47 | - |
| base/bios/mem_size.c | 4 | 23/48/52/47 | - |
| base/bios/reset.c | 4 | 24/92/96/91, 111/127/131/130, 151/163/180/166, 173/195/348/211, 210/253/414/405, 304/305/482/465, 311/358/538/534, 370/546/845/725, 570/580/879/878, 610/617/918/915, 621/622/927/922, 643/650/956/954, 672/673/979/978, 692/699/1017/1004, 739/741/1064/1058, 747/775/1098/1097, 834/887/1227/1209, 913/920/1292/1259, 927/953/1326/1324 | - |
| base/bios/rom_basc.c | 4 | 19/40/44/39 | - |
| base/bios/slave_bs.c | 4 | 40/65/69/64 | - |
| base/bios/tape_io.c | 4 | 4/5/7/4, 26/58/64/59, 63/71/85/76, 99/106/120/119, 139/144/160/157, 149/156/254/171, 162/178/286/275, 191/193/303/300, 208/212/322/321, 273/276/386/385, 282/284/394/393, 306/307/428/416, 314/319/446/439 | - |
| base/ccpu386/bound.c | 4 | 40/69/72/68 | - |
| base/ccpu386/c_debug.c | 4 | 76/78/75/77, 315/388/343/384, 390/404/357/358 | - |
| base/ccpu386/c_intr.c | 4 | 229/241/249/240, 248/249/257/256, 256/278/287/285, 319/320/329/328, 327/345/355/353, 393/405/415/414, 449/467/478/476, 482/486/509/496 | - |
| base/ccpu386/c_main.c | 4 | 213/216/206/215, 221/227/217/216, 301/317/320/306, 330/379/384/381, 507/509/498/513, 531/566/579/554, 592/593/598/605, 597/612/621/616, 624/722/735/730, 764/766/784/779, 792/796/799/813, 803/961/964/963, 1249/1261/1265/1263, 1401/1784/1788/1787, 2315/2317/2363/2320, 2322/2483/2547/2528, 2770/2951/3027/3014, 3243/3245/3325/3320, 3252/3301/3388/3380, 3417/3537/3630/3623, 3584/3587/3682/3679, 3603/3654/3774/3748, 3677/3696/3824/3815, 4074/4090/4217/4218, 4209/4234/4356/4360, 4281/4283/4403/4405, 4310/4312/4488/4431, 4323/4395/4569/4570, 4474/4489/4655/4662, 4494/4517/4705/4682, 4559/4561/4742/4748, 4603/4604/4783/4784, 4636/4656/4835/4834, 4677/4679/4856/4857, 4698/4699/4887/4875, 4704/4720/4937/4907 | 752, 3878, 4263 |
| base/ccpu386/c_page.c | 4 | 72/122/123/121 | - |
| base/ccpu386/c_reg.c | 4 | 42/745/754/744 | - |
| base/ccpu386/c_stack.c | 4 | 33/56/59/55, 260/285/333/287, 302/391/475/438 | - |
| base/ccpu386/c_tlb.c | 4 | 180/298/241/297, 585/590/534/532, 594/743/688/686, 862/867/813/811, 871/895/843/840 | - |
| base/ccpu386/c_tsksw.c | 4 | 30/127/125/126, 291/327/325/324, 343/420/418/417, 509/529/525/526, 569/580/579/575 | - |
| base/ccpu386/c_xcptn.c | 4 | 164/167/169/166, 190/208/214/209, 245/291/302/296, 300/314/330/324, 356/376/397/391, 415/434/461/454, 555/568/601/594 | - |
| base/ccpu386/c_xfer.c | 4 | 156/283/300/282 | - |
| base/ccpu386/call.c | 4 | 45/65/66/64, 90/122/126/122, 197/242/248/245, 264/297/311/302, 319/333/355/346 | - |
| base/ccpu386/ccpusas4.c | 4 | 28/39/43/38, 138/140/140/143, 301/1071/1053/1070, 1300/1301/1285/1282, 1332/1411/1395/1394, 1450/1823/1807/1806 | - |
| base/ccpu386/fpu.c | 4 | 463/917/939/916, 1287/1365/1384/1386, 1739/1753/1783/1771, 1854/1962/1993/1991 | - |
| base/ccpu386/in.c | 4 | 92/95/97/94 | - |
| base/ccpu386/into.c | 4 | 48/51/53/50 | - |
| base/ccpu386/intx.c | 4 | 51/54/56/53 | - |
| base/ccpu386/iret.c | 4 | 107/228/231/227 | - |
| base/ccpu386/jmp.c | 4 | 48/56/57/55, 72/97/105/97, 143/153/163/160 | - |
| base/ccpu386/lgdt.c | 4 | 39/45/46/44, 56/61/63/61 | - |
| base/ccpu386/lidt.c | 4 | 40/46/47/45, 54/59/61/59 | - |
| base/ccpu386/lxs.c | 4 | 44/51/53/50, 65/72/76/73, 86/93/99/96, 107/114/122/119, 128/135/145/142 | - |
| base/ccpu386/mov.c | 4 | 131/145/140/144 | - |
| base/ccpu386/ntstubs.c | 4 | 88/142/144/141 | - |
| base/ccpu386/out.c | 4 | 85/87/88/86 | - |
| base/ccpu386/ret.c | 4 | 89/113/116/112 | - |
| base/ccpu386/sgdt.c | 4 | 40/52/53/51, 61/66/68/66 | - |
| base/ccpu386/sidt.c | 4 | 40/53/54/52, 62/67/69/67 | - |
| base/ccpu386/zfrsrvd.c | 4 | 4845/4850/4832/4849 | - |
| base/comms/com.c | 4 | 22/47/51/46, 58/61/63/64, 103/104/146/142, 126/127/172/168, 141/152/201/196, 253/256/306/304, 266/270/351/319, 317/379/516/459, 417/418/558/554, 440/447/618/586, 461/471/642/641, 527/528/721/714, 541/550/750/742, 559/560/1095/759, 589/593/1131/1127, 625/626/1199/1163, 651/654/1231/1226, 661/668/1259/1244, 675/684/1287/1274, 694/697/1312/1299, 703/704/1325/1318, 711/715/1348/1335, 722/732/1377/1364, 744/759/1437/1403, 781/788/1517/1465, 797/807/1545/1535, 818/829/1571/1566, 839/858/1607/1599, 876/906/1669/1654, 915/919/1689/1681, 930/931/1713/1700, 936/937/1744/1718, 947/948/1767/1754, 956/959/1791/1777, 970/973/1817/1804, 977/981/1829/1824, 996/1000/1855/1847, 1009/1012/1879/1866, 1022/1032/1911/1898, 1075/1109/2215/1987, 1136/1137/2261/2242, 1156/1179/2362/2345, 1288/1296/2492/2478, 1316/1317/2514/2512, 1326/1340/2555/2536, 1345/1346/2561/2560, 1373/1377/2636/2591, 1389/1391/2691/2649, 1417/1419/2719/2718, 1430/1451/2793/2750, 1476/1477/2825/2818, 1481/1482/2835/2829, 1488/1507/2983/2859, 1583/1586/3065/3061, 1593/1602/3106/3080, 1658/1723/3252/3226, 1878/1887/3433/3415, 1915/1918/3528/3463, 1988/1999/3614/3610, 2012/2013/3640/3627, 2026/2027/3657/3653, 2051/2052/3777/3681, 2059/2061/3786/3785, 2067/2086/3817/3810, 2090/2099/3830/3829, 2112/2114/3846/3844 | 87, 488, 950, 1143, 1457, 1943, 2139 |
| base/comms/printer.c | 4 | 76/82/86/81, 88/101/106/104, 110/127/130/131, 143/171/194/173, 261/278/319/318, 305/315/375/376, 334/336/396/395, 343/345/408/404, 350/374/443/436, 382/387/456/455, 395/413/482/481, 424/443/516/511, 450/453/556/525, 460/466/569/568, 472/480/621/582, 486/487/628/627, 491/496/639/636, 519/539/701/681, 550/551/713/712, 571/572/735/733, 589/602/772/764, 652/664/859/833, 670/674/869/868, 682/687/886/881, 692/697/907/895, 703/721/939/930, 726/727/946/944 | 181, 217, 243, 255, 288, 735 |
| base/comms/printer_.c | 4 | 4/6/4/5, 34/61/63/58, 90/108/108/109, 116/167/181/166 | 67, 188 |
| base/comms/rs232_io.c | 4 | 21/42/46/41, 84/138/149/141 | - |
| base/disks/diskbios.c | 4 | 4/5/7/4, 29/71/77/72, 76/112/172/117, 118/130/192/189, 163/176/244/237, 226/250/406/317, 289/348/511/503, 375/384/739/546, 390/399/775/753, 420/425/853/800, 435/447/903/874, 453/458/937/913, 465/479/1006/957, 494/498/1034/1024, 512/514/1065/1049, 527/573/1127/1123, 593/602/1253/1155, 641/667/1414/1317, 691/964/1750/1710, 1113/1124/1929/1909, 1235/1241/2064/2045, 1254/1262/2086/2084 | - |
| base/disks/fdisk.c | 4 | 220/232/236/231, 365/1416/1432/1419, 1503/1513/1546/1528, 1519/1524/1557/1556, 1619/1620/1653/1652, 1631/1793/1826/1825, 1821/1842/1887/1874 | - |
| base/disks/fla.c | 4 | 53/75/79/74, 168/169/171/172, 181/199/211/200, 353/420/361/431, 499/730/674/670, 774/792/736/735, 808/864/878/807, 1124/1146/1164/1159 | - |
| base/disks/floppy.c | 4 | 4/8/10/7, 112/135/141/136, 149/195/273/200, 225/233/354/310, 388/424/984/544, 433/469/1469/1028, 478/524/1961/1523, 537/587/2297/2023, 666/707/2421/2416, 717/873/2587/2586, 910/927/2645/2640, 1095/1229/2947/2946, 1241/1444/3164/3161, 1508/1524/3244/3243, 1545/1547/3271/3266, 1563/1565/3293/3288, 1580/1705/3437/3432, 1713/2137/3907/3868, 2449/2471/4264/4240, 2484/2510/4303/4302, 2540/2575/4368/4367, 2698/2891/4684/4683, 2944/2945/4738/4737, 2968/2969/4762/4761, 2982/2989/4795/4781, 2995/3105/4923/4910, 3203/3229/5051/5046 | - |
| base/disks/floppy_i.c | 4 | 4/8/10/7, 42/61/67/62, 76/79/509/84, 84/94/533/523, 104/110/558/548, 121/131/580/578, 170/187/639/635, 210/211/663/662, 228/230/686/681, 239/240/696/695, 252/284/759/739 | - |
| base/disks/gfi.c | 4 | 36/142/146/141, 154/175/179/178, 186/192/196/195, 200/210/214/213, 219/225/229/228, 247/253/257/256, 262/268/272/271, 276/287/291/290, 293/295/300/298, 304/310/318/314, 315/317/325/324, 326/328/354/335, 334/345/375/370 | - |
| base/disks/gfi_mpty.c | 4 | 30/135/139/134, 151/154/158/157, 158/161/165/164, 165/168/172/171, 172/175/179/178, 179/182/186/185, 186/191/195/194, 211/214/215/217, 218/219/220/219, 224/276/279/276 | 201 |
| base/keymouse/keyba.c | 4 | 53/73/77/72, 83/99/101/102, 106/135/203/136, 149/158/226/225, 210/221/290/288, 230/248/322/316, 256/267/348/340, 274/275/359/355, 281/292/387/375, 297/311/408/405, 330/332/440/428, 340/352/487/459, 360/373/508/507, 409/486/631/620, 518/526/687/670, 537/543/705/703, 644/651/892/812, 660/687/1030/927, 756/758/1102/1100, 764/765/1114/1108, 770/774/1289/1122, 820/822/1338/1336, 863/865/1384/1380, 873/877/1430/1395, 962/973/1542/1525, 979/987/1566/1555, 991/1002/1597/1580, 1021/1071/1682/1665, 1235/1239/1850/1849, 1467/1509/2128/2119, 1546/1666/2289/2284, 1710/1719/2343/2341, 1754/1767/2495/2390, 1778/1783/2514/2510, 1799/1803/2535/2533, 1837/1839/2571/2570, 1845/1862/2661/2593, 1902/1959/2758/2757, 1976/1985/2785/2783, 2045/2055/2853/2854, 2081/2109/2911/2906, 2150/2174/3012/2975, 2191/2202/3041/3039, 2214/2216/3055/3054, 2222/2232/3087/3070, 2371/2378/3136/2430, 2384/2394/3170/3151, 2457/2459/3232/3229, 2476/2499/3280/3271, 2505/2551/3338/3331, 2561/2563/3354/3349, 2580/2589/3417/3379, 2599/2601/3449/3428, 2611/2612/3460/3459, 2618/2621/3472/3468, 2658/2667/3527/3517 | 2244, 2402 |
| base/keymouse/keybd_io.c | 4 | 56/87/91/86, 145/151/158/154, 173/174/242/180, 190/192/265/259, 205/424/521/496, 442/469/593/565, 543/546/673/669, 552/597/731/723, 608/640/806/773, 702/706/874/871, 711/715/886/882, 731/902/1086/1072, 1314/1565/1826/1748, 1626/1628/1893/1888, 1636/1650/1971/1914 | - |
| base/keymouse/mouse.c | 4 | 37/43/47/42, 76/78/80/81, 85/92/102/93, 154/155/139/164, 178/191/177/174, 201/205/193/190, 213/234/313/221, 238/266/347/344, 270/277/360/357, 281/282/366/364, 312/319/404/402, 326/328/414/412, 341/352/441/437, 356/365/456/453, 378/383/478/473, 388/398/493/492, 414/415/514/513, 419/420/528/518, 425/428/540/535, 435/437/551/548, 449/452/567/565, 461/463/583/577 | 332, 411 |
| base/keymouse/ppi.c | 4 | 24/104/108/103, 137/167/181/170, 174/183/201/196 | 189, 198, 207 |
| base/support/ios.c | 4 | 21/38/42/37, 66/68/76/71, 73/92/100/99, 164/180/211/187, 192/207/259/237, 220/259/311/310, 268/291/343/342, 308/330/382/381, 413/437/516/488, 446/454/533/532, 487/499/578/577, 524/539/618/617, 564/576/655/654, 664/764/843/842, 840/841/929/919, 865/898/995/985, 904/916/1017/1012, 932/936/1049/1036 | - |
| base/support/time_day.c | 4 | 4/5/7/4, 52/78/84/79, 99/101/111/106, 110/112/124/121, 133/153/306/164, 158/179/340/331, 185/218/394/378, 228/245/433/420, 273/320/520/507, 336/338/549/537, 352/435/661/645, 671/747/977/972 | - |
| base/system/at_dma.c | 4 | 26/46/50/45, 52/139/144/142, 192/193/199/197, 220/221/228/226, 305/306/315/312, 332/440/451/448, 463/516/534/526, 539/597/626/614, 823/824/859/852, 828/837/872/871, 878/879/929/913, 888/907/973/956, 944/950/1010/1015, 968/971/1031/1030, 983/984/1044/1043 | - |
| base/system/cmos.c | 4 | 17/35/39/34, 69/74/76/77, 82/86/115/87, 91/142/171/170, 324/327/361/355, 332/350/385/383, 361/362/405/396, 390/401/444/443, 425/435/487/477, 459/573/628/624, 642/705/784/759, 750/760/858/838, 829/851/949/948, 880/882/980/979, 888/936/1036/1033, 995/998/1100/1097, 1003/1017/1120/1118, 1025/1026/1134/1128, 1031/1046/1190/1153, 1088/1136/1277/1279 | 1068, 1154 |
| base/system/dummy_nt.c | 4 | 23/25/29/24 | - |
| base/system/ica.c | 4 | 139/146/150/145, 167/181/182/184, 203/206/279/206, 216/338/402/987, 370/380/447/443, 419/504/576/570, 563/569/644/640, 587/600/678/674, 605/615/696/692, 624/628/709/708, 632/659/743/739, 674/687/775/770, 700/712/803/799, 737/763/857/853, 766/768/867/861, 783/794/896/892, 817/840/942/941, 847/864/969/965, 877/881/986/985, 885/892/997/996, 897/901/1009/1005, 906/909/1017/1016, 914/919/1027/1026, 923/926/1037/1033, 931/941/1055/1051, 945/948/1065/1061, 954/959/1076/1075, 963/973/1093/1089, 979/983/1104/1102, 987/1003/1127/1123, 1009/1013/1138/1136, 1017/1030/1158/1154, 1036/1040/1169/1167, 1045/1050/1191/1178, 1054/1068/1210/1208, 1086/1096/1285/1237, 1103/1117/1310/1305, 1122/1139/1336/1331, 1146/1159/1359/1355, 1230/1241/1438/1440, 1255/1321/1518/1517, 1343/1361/1567/1557, 1440/1519/1727/1724, 1533/1572/1783/1779, 1608/1612/1866/1822, 1619/1638/1897/1891, 1658/1662/1926/1921, 1675/1705/1969/1968, 1782/1784/2052/2047, 1789/1791/2061/2058, 1796/1810/2080/2079, 1828/1848/2118/2117, 1871/1874/2147/2143, 1881/1891/2167/2163, 1909/1926/2202/2201 | 209, 1640, 1965, 1971 |
| base/system/idetect.c | 4 | 168/171/175/170, 187/206/210/209, 229/232/275/235, 237/238/294/280, 249/256/342/311, 281/284/414/369, 333/367/501/496, 379/380/520/513 | - |
| base/system/illegalp.c | 4 | 19/45/49/44, 70/73/79/76, 81/89/95/94, 103/153/170/158 | - |
| base/system/quick_ev.c | 4 | 67/112/115/111, 169/175/181/177, 203/207/197/212, 229/230/238/219, 247/264/274/271, 270/320/339/329, 520/557/576/575, 590/607/626/625, 708/716/738/734, 724/773/796/794, 922/926/950/948, 941/995/1023/1018, 1335/1339/1150/1366, 1368/1372/1179/1182, 1536/1542/1339/1348 | - |
| base/system/rom.c | 4 | 49/52/62/51, 80/100/111/109, 107/110/121/120, 116/121/132/131, 135/164/177/174, 180/190/216/202, 241/247/279/272, 258/275/312/306, 286/302/356/338, 320/323/386/376, 330/336/421/398, 341/361/472/445, 377/378/513/488, 383/435/594/569, 493/525/695/683, 542/571/776/740, 575/624/829/828, 658/664/876/868 | - |
| base/system/timer.c | 4 | 41/64/68/63, 81/98/106/101, 103/160/173/167, 175/246/259/258, 407/432/471/444, 458/471/516/509, 484/505/551/549, 594/642/691/687, 652/662/714/710, 667/679/736/730, 683/688/748/744, 694/705/767/764, 714/888/973/949, 1001/1006/1093/1090, 1015/1230/1328/1316, 1255/1261/1366/1358, 1266/1339/1446/1443, 1592/1594/1709/1700, 1599/1681/1799/1795, 1705/1706/1829/1823, 1714/1720/1846/1842, 1725/1755/1883/1880, 1800/1814/1943/1941, 1836/1843/2000/1971, 1849/1853/2012/2009, 1865/1904/2232/2062, 1926/1928/2277/2255, 1933/1934/2287/2282, 1943/1950/2317/2302, 1978/1982/2344/2348, 1993/1994/2492/2355, 2012/2022/2518/2519, 2061/2066/2564/2561, 2090/2095/2589/2592, 2100/2147/2644/2640, 2151/2153/2652/2649, 2163/2177/2678/2675, 2184/2286/2790/2786, 2297/2309/2815/2812, 2314/2315/2824/2820, 2331/2341/2874/2849, 2354/2355/2889/2887, 2376/2387/2956/2920, 2392/2397/2967/2965, 2405/2411/2981/2980, 2427/2445/3024/3014, 2452/2453/3047/3031 | 2469 |
| base/system/timestrb.c | 4 | 34/47/51/46, 55/69/73/72 | - |
| base/system/unexp_nt.c | 4 | 24/70/74/69 | - |
| base/video/cga.c | 4 | 56/111/115/110, 120/157/161/160, 181/809/833/812, 1124/1129/1357/1152, 1137/1160/1388/1387, 1176/1207/1447/1434 | - |
| base/video/ega_dmmy.c | 4 | 29/35/39/34 | - |
| base/video/ega_mode.c | 4 | 128/567/571/566 | - |
| base/video/ega_prts.c | 4 | 394/396/400/395, 408/698/1011/701, 750/1119/1649/1431, 1311/1321/1853/1850, 1351/1360/1907/1891, 1367/1498/2046/2044, 1635/1763/2304/2310, 1837/2115/2656/2655, 2481/2496/3040/3036, 2522/2525/3071/3068, 2530/2559/3107/3104, 2568/2571/3121/3118, 2576/2760/3312/3309 | - |
| base/video/ega_read.c | 4 | 153/161/165/160, 193/412/597/415, 421/429/614/613, 479/482/671/666, 489/490/711/678, 496/549/774/769, 564/566/807/790, 585/590/835/830, 594/596/844/840, 606/618/871/865, 626/630/887/882, 647/657/916/913, 661/667/930/925, 674/683/955/945, 691/695/970/966, 709/713/998/987, 727/728/1023/1012 | - |
| base/video/ega_vide.c | 4 | 125/133/133/132, 144/146/151/145, 161/214/223/218, 263/535/587/543, 587/632/684/683, 644/671/753/722, 695/706/788/787, 729/733/807/814, 738/741/822/814, 754/756/840/836, 761/798/891/881, 990/1001/1117/1093, 1009/1067/1200/1182, 1074/1076/1252/1208, 1086/1088/1277/1263, 1093/1095/1297/1283, 1105/1110/1315/1311, 1114/1117/1322/1321, 1121/1124/1334/1328, 1128/1150/1360/1359, 1162/1190/1425/1399, 1229/1232/1467/1466, 1242/1243/1554/1477, 1249/1254/1569/1564, 1261/1307/1634/1621, 1313/1430/1790/1756, 1533/1545/1905/1904, 1552/1553/1922/1912, 1560/1596/1969/1964, 1607/1608/1991/1980, 1617/1618/2011/2000, 1628/1629/2032/2021, 1652/1776/2263/2178, 1809/1819/2306/2305, 2002/2066/2554/2552, 2157/2175/2663/2662, 2214/2236/2777/2723 | - |
| base/video/ega_writ.c | 4 | 77/83/87/82, 89/98/310/101, 112/120/332/331, 142/155/369/366, 161/164/382/377, 170/171/443/388, 177/196/472/467, 217/324/606/599, 545/554/857/835 | - |
| base/video/egawrtm0.c | 4 | 166/171/179/170, 176/183/191/190, 206/221/280/228, 358/1286/1345/1344 | - |
| base/video/egwrtm12.c | 4 | 150/206/260/205, 233/239/293/292, 282/887/945/940, 1025/1155/1213/1212 | - |
| base/video/gfx_updt.c | 4 | 118/124/128/123, 129/131/135/134, 135/138/148/141, 152/157/198/166, 161/162/206/202, 183/196/241/239, 201/211/256/255, 218/220/267/264, 234/235/288/281, 286/291/347/343, 293/306/362/361, 347/380/463/435, 387/425/508/507, 466/769/854/851, 1165/1275/1350/1359, 1842/1848/1880/1834, 1904/1915/1951/1946, 1960/2098/2132/2133, 2252/2262/2294/2295, 2355/2383/2409/2414, 2456/2521/2547/2546, 2784/2847/2873/2872, 3340/3398/3428/3423, 3435/3540/3660/3569, 3606/3632/3758/3751, 3638/3650/3778/3775, 3655/3661/3791/3788, 3665/3671/3807/3800, 3682/3683/3824/3818, 3701/3723/3869/3863, 3738/3760/3906/3905, 3805/3809/3958/3954, 3825/3872/4240/4020, 3922/3925/5967/4292 | 1797 |
| base/video/gvi.c | 4 | 44/151/155/150, 164/165/181/168, 179/184/201/199, 199/200/218/216, 204/218/236/235, 224/239/259/256, 245/248/272/267, 252/257/282/280, 262/278/304/302, 294/299/326/324, 304/315/343/341, 321/322/350/349 | - |
| base/video/v7_ports.c | 4 | 45/409/413/408 | - |
| base/video/v7_video.c | 4 | 50/318/322/317, 453/459/463/462 | - |
| base/video/vga_mode.c | 4 | 136/205/210/204, 210/220/262/224, 224/225/267/266, 237/238/280/279, 248/249/291/290, 262/283/328/324, 292/293/338/337, 300/301/346/345, 310/311/356/355, 323/325/373/369, 337/338/386/385, 379/381/429/428, 390/395/443/442 | - |
| base/video/vga_prts.c | 4 | 377/384/380/383, 390/435/435/430, 524/530/528/529, 569/575/575/572, 638/651/658/650, 656/1003/1051/1009, 1029/1106/1158/1153, 1441/1606/1667/1657, 1691/1809/1867/1869, 2197/2224/2285/2281, 2236/2239/2302/2299, 2244/2256/2321/2318, 2284/2287/2354/2351, 2292/2338/2407/2404, 2371/2492/2681/2560, 2539/2580/2760/2768, 2684/2714/2889/2893, 2960/2993/3174/3167 | 3023 |
| base/video/vga_vide.c | 4 | 28/102/106/101, 165/186/180/189, 195/200/196/193, 267/285/283/280, 301/327/338/324, 343/347/372/357, 690/693/718/717, 706/715/740/739, 744/754/779/778, 772/788/848/812 | - |
| base/video/video.c | 4 | 52/82/86/81, 97/104/109/107, 115/132/144/136, 153/157/267/168, 164/166/277/275, 187/278/389/388, 288/314/423/424, 333/348/684/456, 408/424/761/759, 461/495/832/831, 549/588/934/924, 751/759/1116/1104, 769/776/1135/1132, 783/796/1155/1154, 815/820/1179/1178, 825/832/1192/1190, 838/841/1202/1200, 852/857/1227/1217, 867/868/1243/1237, 888/889/1264/1263, 897/899/1301/1273, 909/910/1315/1311, 917/919/1324/1323, 927/929/1367/1333, 936/940/1380/1377, 1010/1023/1463/1462, 1047/1101/1544/1540, 1130/1168/1611/1610, 1180/1188/1642/1630, 1198/1205/1661/1658, 1212/1224/1680/1679, 1242/1247/1703/1702, 1252/1255/1712/1710, 1261/1265/1723/1721, 1273/1275/1742/1732, 1288/1289/1761/1755, 1298/1303/1776/1774, 1311/1313/1813/1785, 1321/1322/1825/1821, 1329/1331/1834/1833, 1339/1341/1877/1843, 1348/1352/1890/1887, 1398/1400/1938/1937, 1413/1421/1959/1958, 1515/1540/2078/2077, 1562/1583/2124/2122, 1679/1686/2227/2226, 1693/1694/2244/2234, 1699/1713/2264/2262, 1724/1725/2278/2275, 1729/1735/2301/2287, 1766/1773/2339/2338, 1784/1785/2360/2350, 1790/1801/2378/2375, 1812/1813/2392/2389, 1817/1863/2455/2441, 2113/2142/2740/2733, 2147/2152/2750/2749, 2154/2156/2758/2753, 2164/2169/2784/2770, 2175/2183/2818/2797, 2200/2209/2854/2843, 2235/2237/2889/2881, 2256/2284/2947/2935, 2308/2309/2982/2971, 2335/2345/3030/3017, 2352/2389/3081/3073, 2420/2421/3123/3113, 2440/2445/3148/3146, 2473/2475/3182/3177, 2484/2496/3444/3202, 2775/2791/3767/3738, 2804/2811/3797/3786 | 1557, 2413 |
| base/video/video_io.c | 4 | 24/42/46/41, 47/49/97/52, 58/67/115/114 | - |
| host/src/nt_cga.c | 4 | 54/59/98/58, 63/67/106/105, 72/78/123/116, 97/112/179/156, 125/134/221/200, 169/173/292/259, 182/198/340/316, 223/232/374/373 | 333, 480, 493, 583, 596 |
| host/src/nt_ega.c | 4 | 46/142/142/141, 194/197/203/196, 231/380/398/385, 401/405/425/422, 424/428/451/447, 450/524/551/546 | - |
| host/src/nt_graph.c | 4 | 85/89/96/88, 121/124/132/130, 129/145/163/152, 150/166/194/183, 171/187/225/214, 192/208/256/245, 213/229/287/276, 234/236/304/293, 253/255/373/322, 260/271/399/388, 276/278/416/405, 290/326/475/463, 525/526/682/674, 533/547/707/702, 563/591/756/750, 615/622/787/786, 672/739/927/903, 774/785/979/972, 815/819/1018/1012, 858/862/1064/1060, 874/900/1104/1101, 1086/1093/1295/1296, 1100/1101/1329/1302, 1155/1208/1442/1435, 1223/1226/1546/1459, 1314/1360/1684/1679, 1368/1410/1760/1733, 1457/1465/1820/1814, 1486/1514/1880/1868, 1611/1618/1978/1983, 1643/1644/2038/2003, 1649/1650/2078/2043, 1751/1762/2240/2189, 1784/1907/2387/2384, 1992/2005/2494/2484, 2011/2030/2521/2518, 2135/2152/2648/2642, 2190/2191/2695/2686, 2195/2369/2878/2872 | - |
| host/src/nt_keycd.c | 4 | 10/12/14/11, 40/115/385/116, 139/140/411/409, 166/342/626/612, 433/438/723/721, 451/455/790/739, 467/472/820/806 | - |
| host/src/nt_sbdsp.c | 4 | 2183/2184/2184/2183, 2220/2222/2231/2221, 2227/2228/2268/2236, 2392/2419/2947/2458 | - |
| host/src/nt_sbfm.c | 6 | 80/109/130/108, 181/219/246/239 | - |
| host/src/nt_sbmid.c | 8 | - | 10 |
| host/src/nt_sound.c | 4 | 35/38/47/37, 46/48/53/56, 55/115/121/119, 124/137/183/142, 172/358/431/403, 380/381/455/453 | - |
| host/src/nt_vga.c | 4 | 39/81/81/80, 244/415/408/414 | - |

992 exact witnesses and 43 unresolved positions in 92 C files.

The witness pass projected the pending nt_sbmid.c removal at 732.
Its directive at 10 remains unresolved. No witness is credited for
that file. Other files match the measured sources. The pending
directive has its own empty-output proof and is outside these totals.

#### Short or duplicated witnesses

The 992 rows establish a concrete emitted position change. An exact
line alone need not identify the intended code when similar lines
repeat. Keep the following 29 within that set open for additional
context checks. These are witnesses without a three-character word
or repeated lines with fewer than three nonblank same-offset matches
in the eleven-line window. In particular, nt_sound.c 55 maps the
closing brace at 115 to XP 121 but other earlier statements are
shifted. The 43 positions without a common witness are separate.

- base/bios/reset.c 621.
- base/ccpu386/c_main.c 2315, 4698.
- base/comms/com.c 930, 947, 1136, 1476, 1481, 2012.
- base/keymouse/keyba.c 340, 764.
- base/keymouse/mouse.c 414, 419.
- base/system/cmos.c 1025.
- base/system/rom.c 377.
- base/video/ega_read.c 489, 727.
- base/video/ega_vide.c 754.
- base/video/ega_writ.c 170.
- base/video/gfx_updt.c 286.
- base/video/video.c 909, 1321, 1693, 1724, 1784, 1812, 2154.
- host/src/nt_sound.c 55, 380.

Ten mirror paths, +0/-52. No tests or non-mirror sources changed.
52 points removed. XP +28584/-62844/6718 -> +28532/-62844/6717.
Verified all 476 hashes and recomputed all 217 differing rows against XP
with Git --numstat and -U3. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 87.50 s and 15 gates in 8.79 s. Built Dec 11 2026 21:08:26. SHA-256 `26e28bd10810cbe67c43580b1af5e9f005768e36960285f13741379392ad040d`
- x64 passed 182 units in 142.40 s and 15 gates in 10.52 s. Built Dec 11 2026 21:08:22. SHA-256 `1923c82b47fa87d02d3e74e11d0e3dc733024b563bccbf4952398420ac8cd525`

## P45 source position verification

Parent f3b72ffe. The table identifies physical lines in that parent.
Every entry removes an XP-absent line directive. Sixteen withdrawals remove eleven superseded controls and five incorrect mappings. The comparison checks all withdrawals together within each file.

| Path | Physical lines removed | Count | Before | After |
| --- | --- | ---: | --- | --- |
| host/src/nt_sbmid.c | 732 | 1 | +263/-424/12 | +262/-424/12 |
| base/ccpu386/c_main.c | 4263 | 1 | +244/-461/66 | +243/-461/66 |
| base/comms/com.c | 950, 1457 | 2 | +301/-2574/72 | +299/-2574/71 |
| base/comms/printer_.c | 67, 188 | 2 | +16/-63/7 | +14/-63/7 |
| base/inc/printer.h | 34 | 1 | +6/-15/2 | +5/-15/2 |
| base/inc/rs232.h | 59, 162, 167, 312, 317 | 5 | +45/-417/16 | +40/-417/17 |
| base/inc/host_com.h | 202 | 1 | +8/-13/3 | +7/-13/3 |
| base/inc/host_lpt.h | 142 | 1 | +7/-19/2 | +6/-19/2 |
| base/ccpu386/c_mem.h | 40 | 1 | +9/-18/3 | +8/-18/3 |
| base/inc/equip.h | 26 | 1 | +4/-55/1 | +3/-55/1 |

For the C files, each site emitted its own scratch pragma immediately
before the original reset on every actual GCC command. Separate unmarked
pairs used the same scratch filename and original quote directory.
All 20 x86/x64 C pairs matched under -E -dD -dI for
nonblank preprocessor content. The eight nt_sbmid.c pairs also matched
for every source position. The five corrected mappings are detailed below.

The final P41 candidate at nt_sbmid.c 732 has no output before EOF.
The six headers have only comments, empty text and inactive branches
before the following active controls. The actual per-host Ninja dependency
lists give 47 affected commands each. Separate marker probes observed all
selected sites on every dependent command. All 94 unmarked pairs matched
including file and position after the C corrections. Header pairs are
physical directive -> next surviving control in the parent.

| Header | Pairs |
| --- | --- |
| printer.h | 34 -> 38 |
| rs232.h | 59 -> 64, 162 and 167 -> 171, 312 and 317 -> 326 |
| host_com.h | 202 -> 207 |
| host_lpt.h | 142 -> 147 |
| c_mem.h | 40 -> 44 |
| equip.h | 26 -> 32 |

Five of P44's 43 unresolved C positions shift original output away
from XP. Each withdrawal restores the XP location of every aligned
emitted line until the next reset or EOF. No nonblank preprocessor
content changes. This includes macro values, so no line builtin changes
the resulting tokens. In the 12 C comparison pairs for these three files,
all position changes were confined to the following ranges, with exactly
the inferred delta and no filename change.

| C file | Physical | First position with / without | Next control | XP-aligned emitted source lines restored |
| --- | ---: | --- | --- | ---: |
| base/ccpu386/c_main.c | 4263 | 4387 / 4385 | 4281 | 10 |
| base/comms/com.c | 950 | 1770 / 1769 | 956 | 1 |
| base/comms/com.c | 1457 | 2800 / 2799 | 1476 | 8 |
| base/comms/printer_.c | 67 | 70 / 69 | 90 | 8 |
| base/comms/printer_.c | 188 | 205 / 202 | EOF | 2 |

The initial diagnostic script assumed a following reset in printer_.c.
It stopped before crediting that file. The EOF-aware rerun passed all
four commands. 38 C positions from P44 remain unresolved. The rs232.h
context split adds one hunk and com.c loses one. No net hunk reduction.

Ten mirror paths, +0/-16. No tests or non-mirror sources changed.
16 points removed. XP +28532/-62844/6717 -> +28516/-62844/6717.
Verified all 476 hashes and recomputed all 217 differing rows against XP
with Git --numstat and -U3. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 90.01 s and 15 gates in 8.83 s. Built Dec 11 2026 21:14:18. SHA-256 `0c01ac74eb62f6ac1f3b305ed666a529a9e964ae4e66cabe513635450b7087ed`
- x64 passed 182 units in 138.50 s and 15 gates in 10.73 s. Built Dec 11 2026 21:14:13. SHA-256 `241e2fbdc71ba5bf753cbe91a7d251156177433d500ad935918a99acfc7f664e`

## P46 source position verification

Parent c5762901. The table identifies physical lines in that parent.
The withdrawals cover fourteen superseded directives, one equality and one reset mapping new declarations beyond XP.

| Path | Physical lines removed | Count | Before | After |
| --- | --- | ---: | --- | --- |
| base/inc/bios.h | 291, 296, 301, 306, 315, 320 | 6 | +33/-256/8 | +27/-256/8 |
| base/inc/egacpu.h | 151 | 1 | +21/-255/5 | +20/-255/5 |
| base/inc/gvi.h | 301 | 1 | +23/-352/9 | +22/-352/8 |
| base/inc/ica.h | 216 | 1 | +16/-59/8 | +15/-59/8 |
| base/inc/vgaports.h | 956 | 1 | +158/-1175/30 | +157/-1175/30 |
| base/inc/video.h | 277 | 1 | +14/-117/8 | +13/-117/8 |
| base/inc/yoda.h | 45 | 1 | +3/-19/1 | +2/-19/2 |
| host/inc/nt_fulsc.h | 188 | 1 | +12/-83/6 | +11/-83/6 |
| host/inc/nt_graph.h | 407 | 1 | +15/-96/7 | +14/-96/7 |
| host/inc/nt_sb.h | 331, 336 | 2 | +27/-20/4 | +25/-20/4 |

The header marker pass covered 547 commands on each host. The initial
pass stopped at the explicit gvi.h filename. The rerun recognized
that name and verified all observed include sets against Ninja.
Physical lines below refer to the parent. There is no intervening
nonblank output, including macros and includes, in these active spans.

| Header | Superseded reset -> next active reset or EOF |
| --- | --- |
| bios.h | 291, 296, 301, 306, 315, 320 -> 333 |
| egacpu.h | 151 -> 155 |
| ica.h | 216 -> EOF |
| vgaports.h | 956 -> 962 |
| video.h | 277 -> EOF |
| yoda.h | 45 -> EOF |
| nt_fulsc.h | 188 -> EOF |
| nt_graph.h | 407 -> 412 |
| nt_sb.h | 331 -> 336 |

In gvi.h the named reset at 286 assigns 491 to get_screen_base at 287.
Without the redundant directive at 301 the next line already receives
491 + 301 - 287 = 505. The named reset remains necessary as the earlier
421 at 213 would put get_screen_base at 493 if 286 were withdrawn.
Unmarked pairs from all 158 dependent commands per host for these
fifteen withdrawals matched on every nonblank line including origins.

nt_sb.h 336 targets only sixteen local declarations after the final
XP branch. ResetMidiParser would be reported at 353, beyond the 351-line
XP file. No XP token follows. The second probe initially rejected a
parent coordinate after the earlier withdrawal. Using 335 in the
intermediate tree, all 22 affected commands per host matched in content,
with exactly the sixteen local declarations moving back eleven lines.
The gvi.h hunk reduction offsets a yoda.h context split.

### VGA DAC component operand retained

Physical references use b6960bfb. The serialized DEVICE_U8 entry for
dac_component in compat/devices/archive.c 567 supplies the controller
state directly. softpc_snapshot_image_restore calls softpc_ccpu_archive_restore
and then softpc_device_archive_restore, which passes the controller at
221 to softpc_device_snapshot_restore_video_controller. The latter
assigns DAC_rgb_state at vga_prts.c 3173 after initialization. The
presentation rebuild in compat/video.c 173 selects the restored mode
and calls set_the_vlt. nt_graph.c 1644 reads DAC entries directly
without a guest DAC address write to reset the component.

The next guest IN AL,DX at c_main.c 3741 can resume at DX = 0x3c9
without programming either address register. The input table connected
at vga_prts.c 773-775 reaches vga_dac_data_inb. Only the RGB cases
assign the output. The default arm leaves it unwritten. IN8 in in.c
53-57 then copies its uninitialized local temp to the CPU operand.
Keep the > DAC_BLUE check at 3112 and the checkpoint regression at
checkpoint_smoke.c 907. This is a direct guest input value dependency.
No withdrawal credited.

### Directory order and parallel review

The owner requested an ordered, four-agent audit of every XP-relative
difference. P45 b6960bfb freezes this pass. Sort all 476 present paths
case-insensitively by their slash-separated relative names. The original
T100 file ledger has 472 earlier paths, so it cannot serve as the
current membership list. The four contiguous ranges independently
verified both repositories' blobs against the same pinned baseline.

| Range | First and last | Identical | Differ | XP additions | XP deletions | U3 hunks |
| --- | --- | ---: | ---: | ---: | ---: | ---: |
| 1-287 | base/bios/bootstra.c through base/cvidc/sascdef.c | 225 | 62 | 1850 | 7750 | 402 |
| 288-299 | base/cvidc/sevid000.c through sevid011.c | 0 | 12 | 7658 | 8022 | 1947 |
| 300-357 | base/cvidc/sevid012.c through base/inc/ga_mark.h | 8 | 50 | 13870 | 20441 | 3146 |
| 358-476 | base/inc/gendrvr.h through roms/v7vga.rom | 26 | 93 | 5138 | 26631 | 1222 |

The ordered TSV is regenerated after each delivery. Its last field
contains space-separated Git context-three ranges, each expressed as
XP start,count followed by a slash and local start,count. An equals
sign means identical normalized bytes. These coordinates record
coverage only. A concrete consumer or state dependency is required
to establish retention. Earlier changes under verification keep their
original batch evidence. The new pass reconciles their coordinates
against the current tree.

The first x64 verification overlapped another session changing
machine sources. Its scheduler was stopped before x86. No credit
or publication came from that attempt. Both platforms were verified
again from the stable parent above.

Ten mirror paths, +0/-16. No tests or non-mirror sources changed.
16 points removed. XP +28516/-62844/6717 -> +28500/-62844/6717.
Verified all 476 hashes and recomputed all 217 differing rows against XP
with Git --numstat and -U3. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 81.81 s and 15 gates in 8.42 s. Built Dec 11 2026 21:44:51. SHA-256 `e497068ad2df8c212ea956e1c76a99777e29f8dee5d07dfc70708442128b8493`
- x64 passed 182 units in 132.06 s and 15 gates in 10.81 s. Built Dec 11 2026 21:44:47. SHA-256 `22a1fcbc16f391691d378a995f049dd5cb7b7f5c164a33bcf34794d97f7c4f6f`

## P48 source position verification

Parent f09f652b. The table identifies physical lines in that parent.
Withdraw nineteen superseded controls, a reset targeting only a local declaration and a redundant comment.

| Path | Physical lines removed | Count | Before | After |
| --- | --- | ---: | --- | --- |
| base/ccpu386/cpu4gen.h | 1907, 1922, 1929, 1936, 1943, 1950, 1957 | 7 | +442/-1562/2 | +435/-1562/2 |
| base/cvidc/sas4gen.h | 504 | 1 | +109/-385/1 | +108/-385/1 |
| base/inc/cpu4.h | 89 | 1 | +7/-36/4 | +6/-36/4 |
| base/inc/debug.h | 25, 30 | 2 | +6/-270/1 | +4/-270/1 |
| base/inc/host_sas.h | 23 | 1 | +3/-173/1 | +2/-173/1 |
| base/inc/ios.h | 34, 383 | 2 | +34/-370/8 | +32/-370/8 |
| base/inc/sas.h | 122, 781 | 2 | +37/-479/18 | +35/-479/18 |
| base/inc/xt.h | 76 | 1 | +10/-33/5 | +9/-33/5 |
| host/inc/insignia.h | 93, 102 | 2 | +25/-54/4 | +23/-54/4 |
| base/inc/dma.h | 492, 493 | 2 | +19/-100/9 | +17/-100/9 |

The 547 dependent commands on each host include all affected translation
units from Ninja. Marker runs distinguish executed resets and skipped
arms. The following active spans have no intervening nonblank output.
Locations use the parent. Repeated header inclusion is counted by
occurrence. sas.h 122 is active on 13 commands per host. The other
109 commands using sas.h take CPU_40_STYLE past the skipped body and
reach the reset at 260 before any output after 122.

| Header | Superseded reset -> next active reset or EOF |
| --- | --- |
| cpu4gen.h | 1907 -> 1914 and 1922, 1929, 1936, 1943, 1950, 1957 -> EOF |
| sas4gen.h | 504 -> 511 |
| cpu4.h | 89 -> EOF |
| debug.h | 25, 30 -> 35 |
| host_sas.h | 23 -> EOF |
| ios.h | 34 -> 38 and 383 -> 388 |
| sas.h | 122 -> 144 and 781 -> 786 |
| xt.h | 76 -> 82 |
| insignia.h | 93, 102 -> 112 |

dma.h 492 assigns 577 past XP's 576 lines. The only subsequent output
is the local typed declaration at 494. The added comment at 493
restates its ownership. nt_sbdsp.c calls dmaGetAdaptor to read the
controller through the function in at_dma.c. The declaration and
implementation remain intact. All 1,094 unmarked command pairs matched
on nonblank preprocessor content and source locations except the DMA
declaration at 578 moving to 568. Includes, definitions and line builtin
expansions are included in this comparison.

### Header location ledger

Physical positions refer to this batch after withdrawals. Each entry
is directive / retained source / pinned XP line / line without the
directive. Source bytes at the witness match XP. The compiler command
is identified by host and translation unit. The witness pass used
the projection before the P45, P46 and P48 header withdrawals on both hosts.
It tracked active resets in include order, then recomputed physical
positions and incoming lines after removing superseded resets,
including the named gvi.h transition. Header comparisons verify the
surviving locations independently. In cpu4gen.h the changed return
type is followed immediately by an unmodified macro inside the same
active CCPU arm. Those thirteen rows use that macro. This table only
addresses the reset, without drawing conclusions about type changes.

| Header | Command | Directive / retained / XP / without |
| --- | --- | --- |
| base/ccpu386/c_debug.h | x64 c_debug.c | 20/25/22/24 |
| base/ccpu386/c_main.h | x64 aaa.c | 170/194/202/193 |
| base/ccpu386/c_mem.h | x64 c_addr.c | 28/32/32/31, 43/44/45/43, 55/57/67/57 |
| base/ccpu386/c_oprnd.h | x64 c_main.c | 208/209/202/208, 218/220/211/212, 235/237/226/227, 256/258/245/246, 285/287/272/273, 722/723/708/707, 770/771/756/755, 1072/1073/1058/1057 |
| base/ccpu386/c_page.h | x64 ccpusas4.c | 202/204/225/203 |
| base/ccpu386/c_reg.h | x64 aaa.c | 391/392/404/391 |
| base/ccpu386/c_stack.h | x64 aaa.c | 89/91/95/90, 101/104/112/107 |
| base/ccpu386/cpu4gen.h | x64 debug_memory.c | 193/196/201/195, 201/204/214/208, 209/212/227/221, 217/220/240/234, 225/228/253/247, 233/236/266/260, 241/244/279/273, 249/252/292/286, 257/260/305/299, 265/268/318/312, 273/276/331/325, 281/284/344/338, 289/292/357/351, 297/300/370/364, 305/308/383/377, 313/316/396/390, 321/324/411/403, 329/332/426/418, 337/340/441/433, 345/348/456/448, 353/356/471/463, 361/364/486/478, 369/372/501/493, 377/380/516/508, 385/388/531/523, 393/396/546/538, 401/404/561/553, 409/412/576/568, 417/420/591/583, 425/428/606/598, 433/436/621/613, 441/444/636/628, 449/452/651/643, 457/460/666/658, 465/468/681/673, 473/476/696/688, 481/484/709/703, 489/492/722/716, 497/500/737/729, 505/508/752/744, 513/516/765/759, 521/525/779/773, 529/533/792/786, 537/541/805/799, 545/549/818/812, 553/556/830/824, 561/564/843/837, 569/572/856/850, 577/580/869/863, 585/588/882/876, 593/596/895/889, 601/604/908/902, 609/612/921/915, 617/620/934/928, 625/628/947/941, 633/636/960/954, 641/644/973/967, 649/652/986/980, 657/660/999/993, 665/668/1012/1006, 673/676/1025/1019, 681/684/1038/1032, 689/692/1051/1045, 697/700/1064/1058, 705/708/1077/1071, 713/716/1090/1084, 721/724/1103/1097, 729/732/1116/1110, 737/740/1129/1123, 745/748/1142/1136, 753/756/1155/1149, 761/764/1168/1162, 769/772/1181/1175, 777/780/1194/1188, 785/788/1207/1201, 793/796/1220/1214, 801/804/1233/1227, 809/812/1246/1240, 817/820/1259/1253, 825/828/1272/1266, 833/836/1285/1279, 841/844/1298/1292, 849/852/1311/1305, 857/860/1324/1318, 865/868/1337/1331, 873/876/1350/1344, 881/884/1363/1357, 889/892/1376/1370, 897/900/1389/1383, 905/908/1402/1396, 913/916/1415/1409, 921/924/1428/1422, 929/932/1441/1435, 937/940/1454/1448, 945/948/1467/1461, 953/956/1480/1474, 961/964/1493/1487, 969/972/1506/1500, 977/980/1519/1513, 985/988/1532/1526, 993/996/1545/1539, 1001/1004/1558/1552, 1009/1012/1571/1565, 1017/1020/1584/1578, 1025/1028/1597/1591, 1033/1036/1610/1604, 1041/1044/1623/1617, 1049/1052/1636/1630, 1057/1060/1649/1643, 1065/1068/1662/1656, 1073/1076/1675/1669, 1081/1084/1688/1682, 1089/1092/1701/1695, 1097/1101/1715/1709, 1105/1109/1728/1722, 1113/1117/1741/1735, 1121/1125/1754/1748, 1129/1133/1767/1761, 1137/1141/1780/1774, 1145/1149/1793/1787, 1153/1157/1806/1800, 1161/1165/1819/1813, 1169/1172/1831/1825, 1177/1180/1844/1838, 1185/1188/1857/1851, 1193/1196/1870/1864, 1201/1204/1883/1877, 1209/1212/1896/1890, 1217/1220/1909/1903, 1225/1228/1922/1916, 1233/1236/1935/1929, 1241/1244/1948/1942, 1249/1252/1961/1955, 1257/1260/1974/1968, 1265/1268/1987/1981, 1273/1276/2000/1994, 1281/1284/2013/2007, 1289/1292/2026/2020, 1297/1300/2039/2033, 1305/1308/2052/2046, 1313/1316/2065/2059, 1321/1324/2078/2072, 1329/1332/2091/2085, 1337/1340/2104/2098, 1345/1348/2117/2111, 1353/1356/2130/2124, 1361/1364/2143/2137, 1369/1372/2156/2150, 1377/1380/2169/2163, 1385/1388/2182/2176, 1393/1396/2195/2189, 1401/1404/2208/2202, 1409/1412/2221/2215, 1417/1420/2234/2228, 1425/1428/2247/2241, 1433/1435/2259/2253, 1507/1510/2339/2333, 1515/1518/2352/2346, 1523/1526/2365/2359, 1531/1534/2378/2372, 1539/1542/2391/2385, 1547/1550/2404/2398, 1555/1558/2417/2411, 1563/1566/2430/2424, 1571/1574/2443/2437, 1579/1582/2456/2450, 1587/1590/2469/2463, 1595/1598/2482/2476, 1603/1606/2495/2489, 1611/1614/2508/2502, 1619/1622/2521/2515, 1627/1630/2534/2528, 1635/1638/2547/2541, 1643/1646/2560/2554, 1651/1654/2573/2567, 1659/1662/2586/2580, 1667/1670/2599/2593, 1675/1678/2612/2606, 1683/1686/2625/2619, 1691/1694/2638/2632, 1699/1702/2651/2645, 1707/1710/2664/2658, 1715/1718/2677/2671, 1723/1726/2690/2684, 1731/1734/2703/2697, 1739/1742/2716/2710, 1747/1750/2729/2723, 1755/1758/2742/2736, 1763/1766/2755/2749, 1771/1774/2768/2762, 1779/1782/2781/2775, 1787/1790/2794/2788, 1795/1798/2807/2801, 1803/1806/2820/2814, 1811/1814/2833/2827, 1819/1822/2846/2840, 1827/1830/2859/2853, 1835/1838/2872/2866, 1843/1846/2885/2879, 1851/1854/2898/2892, 1859/1862/2911/2905, 1867/1870/2924/2918, 1875/1878/2937/2931, 1883/1886/2950/2944, 1891/1894/2963/2957, 1899/1902/2976/2970, 1913/1916/3001/2989 |
| base/cvidc/j_c_lang.h | x64 sevid000.c | 45/46/49/45 |
| base/cvidc/sas4gen.h | x64 debug_memory.c | 128/131/136/130, 136/139/149/143, 144/147/162/156, 152/155/175/169, 160/163/188/182, 168/171/201/195, 176/179/214/208, 184/187/227/221, 192/195/240/234, 200/203/253/247, 208/211/266/260, 216/219/279/273, 224/227/292/286, 232/235/305/299, 240/243/318/312, 248/251/331/325, 256/259/344/338, 264/267/357/351, 272/275/370/364, 280/283/383/377, 288/291/396/390, 296/299/409/403, 304/307/422/416, 312/315/435/429, 320/323/448/442, 328/331/461/455, 336/339/474/468, 344/347/487/481, 352/355/500/494, 360/363/513/507, 368/371/526/520, 376/379/539/533, 384/387/552/546, 392/395/565/559, 400/403/578/572, 408/411/591/585, 416/419/604/598, 424/427/617/611, 432/435/630/624, 440/443/643/637, 448/451/656/650, 456/459/669/663, 464/467/682/676, 472/475/695/689, 480/483/708/702, 488/491/721/715, 496/499/734/728, 510/513/759/747, 518/521/772/766, 526/529/785/779, 534/537/798/792, 542/545/811/805, 550/553/824/818 |
| base/inc/base_def.h | x64 debug_memory.c | 40/41/41/40, 119/123/182/122 |
| base/inc/bios.h | x64 c_main.c | 206/208/209/207, 217/219/225/219, 327/328/364/333, 339/340/376/375, 349/363/410/398 |
| base/inc/cga.h | x64 mouse.c | 30/33/47/32, 60/62/76/75 |
| base/inc/cmos.h | x64 cmos.c | 338/347/355/346 |
| base/inc/config.h | x64 c_main.c | 86/87/88/86, 277/282/286/282 |
| base/inc/cpu4.h | x64 debug_memory.c | 69/81/86/80 |
| base/inc/cpu_vid.h | x64 ccpusas4.c | 115/117/128/116 |
| base/inc/debug.h | x64 ccpusas4.c | 33/35/301/34 |
| base/inc/dma.h | x64 at_dma.c | 141/143/156/142, 164/166/189/178, 183/186/238/208, 201/203/262/254, 298/299/360/357, 330/332/408/392 |
| base/inc/dsktrace.h | x64 fdisk.c | 90/91/101/90 |
| base/inc/egacpu.h | x64 ev_glue.c | 25/26/52/25, 94/95/140/120, 114/115/156/159, 154/156/363/196, 265/267/487/473, 297/303/538/522 |
| base/inc/egagraph.h | x64 ega_mode.c | 22/23/29/22 |
| base/inc/egamode.h | x64 ega_mode.c | 15/16/17/15 |
| base/inc/egaports.h | x64 ega_mode.c | 25/27/27/26, 34/35/35/34 |
| base/inc/egaread.h | x64 ega_prts.c | 6/7/9/6 |
| base/inc/egavideo.h | x64 ega_vide.c | 55/59/65/58, 94/95/102/100 |
| base/inc/emm.h | x64 reset.c | 27/28/41/27, 90/92/106/104, 103/127/164/140, 146/147/185/183, 259/262/307/299 |
| base/inc/equip.h | x64 reset.c | 31/33/85/32 |
| base/inc/error.h | x64 ccpusas4.c | 4/6/6/5, 302/303/304/302, 316/321/322/321, 379/381/388/381 |
| base/inc/floppy.h | x64 reset.c | 190/191/193/190, 479/480/483/481, 492/493/507/495, 516/517/532/530, 529/530/548/544 |
| base/inc/gfx_upd.h | x64 timestrb.c | 63/65/67/64, 69/70/83/71, 156/158/176/170, 191/193/211/210 |
| base/inc/gmi.h | x64 ccpusas4.c | 51/59/62/58, 65/66/76/68 |
| base/inc/gvi.h | x64 reset.c | 67/78/102/77, 115/116/199/139, 123/124/208/206, 144/145/231/228, 201/202/310/287, 213/214/421/321 |
| base/inc/host_com.h | x64 com.c | 193/195/195/194, 206/209/215/208 |
| base/inc/host_lpt.h | x64 reset.c | 8/127/139/126, 146/152/165/163 |
| base/inc/ica.h | x64 c_main.c | 60/63/63/62, 102/104/100/103, 121/123/150/118, 193/199/233/225 |
| base/inc/ica.h | x64 irq_smoke.c | 88/91/89/90 |
| base/inc/idetect.h | x64 idetect.c | 30/31/46/30 |
| base/inc/ios.h | x64 in.c | 37/42/305/41, 49/55/318/317, 315/321/586/583, 386/395/672/659, 404/415/717/691, 446/447/749/748, 452/454/769/755, 459/460/780/774, 467/468/788/787, 473/475/808/794, 480/481/819/813, 486/487/825/824, 498/499/837/836 |
| base/inc/mouse.h | x64 reset.c | 25/26/38/25 |
| base/inc/mouse_io.h | x64 reset.c | 759/761/792/760, 786/799/836/829 |
| base/inc/ppi.h | x64 reset.c | 32/33/34/32 |
| base/inc/printer.h | x64 reset.c | 37/38/48/37 |
| base/inc/quick_ev.h | x64 irq_smoke.c | 84/86/46/85 |
| base/inc/rs232.h | x64 reset.c | 42/45/256/44, 63/66/306/276, 80/83/329/322, 99/102/358/347, 117/120/385/375, 141/144/424/408, 168/172/517/451, 199/201/555/545, 228/229/584/582, 236/237/593/591, 248/249/606/604, 260/268/627/624, 293/295/660/653, 321/322/699/686 |
| base/inc/sas.h | x64 debug_memory.c | 98/104/108/103, 259/264/276/267, 287/290/307/301, 324/325/342/341, 349/359/376/375, 370/371/388/387, 390/392/409/408, 730/737/1005/753, 784/787/1086/1054 |
| base/inc/sas.h | x64 bios_access_smoke.c | 113/114/117/113, 143/144/152/146, 164/165/173/172, 203/205/218/212, 225/226/239/238 |
| base/inc/tape_io.h | x64 tape_io.c | 38/45/47/44 |
| base/inc/timer.h | x64 ccpusas4.c | 93/94/94/93 |
| base/inc/trace.h | x64 ccpusas4.c | 127/128/134/127 |
| base/inc/vgaports.h | x64 ega_mode.c | 19/23/397/22, 397/400/1354/773, 418/420/1383/1373, 452/454/1426/1416, 614/616/1615/1587, 638/640/1653/1638, 961/965/1983/1977 |
| base/inc/video.h | x64 ev_glue.c | 66/68/135/67, 199/200/270/266, 212/217/287/286 |
| base/inc/xt.h | x64 aaa.c | 34/36/36/35, 81/84/106/83, 128/129/153/150 |
| host/inc/cfpu_def.h | x64 fpu.c | 24/25/22/24, 74/78/99/74, 107/109/188/129 |
| host/inc/error.h | x64 quick_ev.c | 226/228/245/227, 246/251/277/267 |
| host/inc/host_cpu.h | x64 debug_memory.c | 20/32/124/31, 74/81/185/172, 87/91/197/194, 145/148/258/253, 201/207/320/316, 265/270/387/382, 323/327/447/443 |
| host/inc/host_def.h | x64 debug_memory.c | 218/221/222/220 |
| host/inc/host_inc.h | x64 sascdef.c | 30/32/73/31 |
| host/inc/insignia.h | x64 debug_memory.c | 46/48/48/47, 53/56/62/55, 110/111/111/116, 151/155/186/154 |
| host/inc/nt_fulsc.h | x64 nt_graph.c | 88/89/106/88, 131/132/155/148, 149/150/173/172 |
| host/inc/nt_graph.h | x64 nt_ega.c | 114/115/115/114, 249/250/260/249, 270/271/291/280, 411/413/495/432, 444/446/528/527 |
| host/inc/nt_sb.h | x64 nt_sb.c | 3/10/8/9, 316/318/322/315 |

441 numeric controls verified.

Ten mirror paths, +0/-21. No tests or non-mirror sources changed.
21 points removed. XP +28500/-62844/6717 -> +28479/-62844/6717.
Verified all 476 hashes and recomputed all 217 differing rows against XP
with Git --numstat and -U3. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 86.21 s and 15 gates in 8.49 s. Built Dec 11 2026 21:55:51. SHA-256 `2cbc619f15d3790da74ba831680d341ad8c34a2b29672713d8e47adabefa5a87`
- x64 passed 182 units in 133.76 s and 15 gates in 8.78 s. Built Dec 11 2026 21:55:47. SHA-256 `4e467666ba9ae49c7db79703b5f186bdf204e2e12c58d24e3f4362728bbd9f80`

## P49 source position verification

Parent f0b0127c. The table identifies physical lines in that parent.
The table covers six resets inside local snapshot code and 28 comments previously counted by the CHAIN2 gate.

| Path | Physical lines removed | Count | Before | After |
| --- | --- | ---: | --- | --- |
| base/keymouse/ppi.c | 198, 207 | 2 | +30/-27/7 | +28/-27/7 |
| base/system/ica.c | 1965, 1971 | 2 | +237/-528/46 | +235/-528/46 |
| base/system/cmos.c | 1154 | 1 | +161/-216/23 | +160/-216/23 |
| base/system/timer.c | 2469 | 1 | +477/-762/60 | +476/-762/60 |
| base/cvidc/sevid016.c | 3972, 4259 | 2 | +594/-662/191 | +592/-662/191 |
| base/cvidc/sevid017.c | 1110, 1722, 1993, 2501, 3113 | 5 | +470/-614/128 | +465/-614/128 |
| base/cvidc/sevid018.c | 1060, 1568, 2180, 2464, 2972 | 5 | +494/-632/142 | +489/-632/142 |
| base/cvidc/sevid019.c | 1257, 1314, 1421, 1622, 1691, 1876, 1982, 2221, 2487, 2843, 3109, 3465, 3731, 4087 | 14 | +680/-935/151 | +666/-935/151 |
| base/cvidc/sevid020.c | 798, 1113 | 2 | +637/-698/125 | +635/-698/125 |

In ppi.c 198 and 207 only the local capture function's closing brace
and the restore body follow. The original PPI initializer ends at XP
206, mapped by the separate reset at 189. In ica.c 1965 and 1971
only the local PIC capture tail and restore function remain before
the excluded !PROD block. In cmos.c 1154 and timer.c 2469 all subsequent
output belongs to local callback conversion or snapshot code. These
six resets map local additions onto unrelated XP locations. None
governs any emitted XP statement. The independent 16 command pairs
show identical nonblank content, with changed positions confined to
those local tails. These are six of the 38 unresolved C entries at P45.

The five generated files have no dependency on the comment text.
gfx_updt.c selects the mark set through SetMarkPointers, mapped by
egacpu.h to ev_glue.c setMarkPointers. The latter installs the byte,
word and string callbacks. Compat cvidc/gdp_state.c maps 1356, 1360 and
1364 respectively to those fields. Each listed site loads the slot in
r21 and invokes the function selected through softpc_gdp_rule_slot.
The table records parent comment / assignment / slot. The call is two
lines after the assignment. No accounting, control flow, argument or
dispatch changes. The 20 generated command pairs matched in nonblank
content including macro definitions and expansions. Physical lines
move by the count of preceding removed comments.

| Generated file | Comment / assignment / slot |
| --- | --- |
| base/cvidc/sevid016.c | 3972/3973/1356, 4259/4264/1364 |
| base/cvidc/sevid017.c | 1110/1115/1364, 1722/1723/1356, 1993/1998/1364, 2501/2506/1364, 3113/3114/1356 |
| base/cvidc/sevid018.c | 1060/1065/1364, 1568/1573/1364, 2180/2181/1356, 2464/2469/1364, 2972/2977/1364 |
| base/cvidc/sevid019.c | 1257/1258/1356, 1314/1319/1364, 1421/1426/1364, 1622/1623/1360, 1691/1696/1364, 1876/1881/1364, 1982/1987/1364, 2221/2228/1364, 2487/2494/1364, 2843/2850/1364, 3109/3116/1364, 3465/3472/1364, 3731/3738/1364, 4087/4094/1364 |
| base/cvidc/sevid020.c | 798/805/1364, 1113/1120/1364 |

The existing standalone boundary gate counted comments. It now counts
the selected slot loads followed by their indirect calls and retains
both the inline accounting and retired label checks. Isolated controls
accepted the intact set and rejected a missing slot and a missing
dispatch separately even with a comment restored. This checks the
generated source pattern. It does not establish runtime reachability
of every individual generated rule.

### Follow-up on P44's short or repeated witnesses

These references use P44's frozen positions. Each witness below was
checked against the surrounding condition or statement in XP, in
addition to its emitted position and counterfactual in that table.
The C changes in P45 and P49 leave these witnesses in place. In com.c
the 1476 reset still has a different incoming line after withdrawal
of 1457. nt_sound.c 55 remains open for the mismatch before InitSound's
closing brace.

| File | P44 directive and contextual anchor |
| --- | --- |
| reset.c | 621 closes between the two NTVDM condition ends before the ODI shutdown comment. |
| c_main.c | 2315 cancels the host IP after the indirect conditional jump and before PIG. 4698 closes the longjmp alternative before the PIG frame. |
| com.c | 930 and 947 are the IER and IIR case breaks on opposite sides of the FIFO condition. 1136 closes the DOCUMENTATION portion before the NEC_98 end. 1476 closes the valid divisor case after IRET_HOOKS before the NTVDM else. 1481 closes the NTVDM choice before the NEC_98 end. 2012 closes after IRET_HOOKS before COM3_ADAPTOR. |
| keyba.c | 340 is the initial row of keytypes[127]. 764 closes after the NTVDM marker-buffer loop before the character mask block. |
| mouse.c | 414 closes the IRQ branch after ica_hw_interrupt before the NEC alternative. 419 closes after that alternative before SEGMENTATION. |
| cmos.c | 1025 closes after the !PROD flush before NTVDM recalibration. |
| rom.c | 377 closes between the NEC_98 end and the NEC memory switch array. |
| ega_read.c | 489 closes the EVID and NEC alternatives before the NTVDM monitor end. 727 closes after CPU_40_STYLE and NEC before REAL_VGA and EGG end. |
| ega_vide.c | 754 reads BIOS screen height between the NTVDM virtual dimension declarations and screen size creation. |
| ega_writ.c | 170 closes the CPU_40_STYLE EVID alternative before the NTVDM monitor end and SEGMENTATION. |
| gfx_updt.c | 286 closes immediately after the marked area comment, before NEC_98 and the dirty total return. |
| video.c | 909 and 1321 close the forward and backward row loops after opposite JAPAN pointer adjustments. 1693 and 1784 set the cursor offset in those distinct character operations. 1724 and 1812 increment the corresponding cursor by two after the JAPAN and i386 arm. 2154 reads VID_COLS after the omitted stream operation before the NTVDM monitor test. |
| nt_sound.c | 380 closes after host_ica_unlock and the !NEC_98 end before the NEC beep definition. |

In nt_cga.c the named reset at 297 maps physical 313 to XP 489
instead of 454. Tracking its short filename over four commands gives
480/487/747/661, 493/534/885/793 and 583/590/1014/940 under the P44
convention. The closing brace at 597 after BIGWIN ends
nt_cga_colour_hi_graph_huge at XP 1079 before MONITOR. Directive
596 supplies that location instead of 1020. Directive 333 is pending
withdrawal. The named reset already gives 509 at the next retained line
when 333 is removed. The four unmarked command pairs match including
logical positions. No nt_cga.c withdrawal is counted here.

The first verification overlapped a separate debug binding change.
The publication check stopped before copying EXEs or staging files.
Both architectures were verified again from the stable parent.

Nine mirror paths, +0/-34. One check changed. No test or other production source changed.
34 points removed. XP +28479/-62844/6717 -> +28445/-62844/6717.
Verified all 476 hashes and recomputed all 217 differing rows against XP
with Git --numstat and -U3. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 90.24 s and 15 gates in 8.83 s. Built Dec 11 2026 22:22:28. SHA-256 `75bfd3e7fe8db45671ab49ebdabbd33d4684e54ef7603597f68580ca316b963d`
- x64 passed 182 units in 195.20 s and 15 gates in 11.80 s. Built Dec 11 2026 22:22:23. SHA-256 `d2bda3d2279fef0c0733f1b83a9aa20fdc6c3401833fb18ead63985bbd0a295f`

### Four-agent directory review at b6960bfb

Case-insensitive path order covers 476 files. The four frozen tables
contain 402, 1947, 3146 and 1222 Git hunks respectively, totaling 6717
before subsequent withdrawals. They record physical evidence separately
from the rolling counts above. Do not add overlapping projections.

- [1-287 CPU and BIOS](../etc/evidence/softpc/m9-t100-s23-audit/dir1/README.md)
- [288-299 C-VID rules](../etc/evidence/softpc/m9-t100-s23-audit/dir2/register.md)
  and [unselected entries](../etc/evidence/softpc/m9-t100-s23-audit/dir2/supplement.md)
- [300-357 generated and device paths](../etc/evidence/softpc/m9-t100-s23-audit/dir3/README.md)
- [358-476 devices, host and ROM](../etc/evidence/softpc/m9-t100-s23-audit/dir4/README.md)

The [register analysis](../etc/evidence/softpc/m9-t100-s23-audit/dir2/marker.md)
assumes a callable GDP1332. The independent setter analysis in the
third directory checks whether production actually installs one.
The two assumptions differ. Future withdrawals must identify which
applies. An OPEN entry has no final retention credit. Registration,
a test and a successful build alone do not prove a production call.
The earlier H row should read 133 and 84 scan entries, per directory 4.

## P51 source position verification

Parent 44233b11. The table identifies physical lines in that parent.
Withdraw two line controls and eleven explanatory comments. One comment spans two lines.

| Path | Physical lines removed | Count | Before | After |
| --- | --- | ---: | --- | --- |
| host/src/nt_cga.c | 333 | 1 | +55/-2339/17 | +54/-2339/16 |
| base/system/ica.c | 208 | 1 | +235/-528/46 | +234/-528/46 |
| base/video/vga_prts.c | 3023, 3025 | 2 | +230/-498/39 | +226/-496/39 |
| base/video/video.c | 2153 | 1 | +220/-2990/86 | +219/-2990/86 |
| host/src/nt_graph.c | 813 | 1 | +131/-731/59 | +130/-731/59 |
| base/video/vga_vide.c | 151 | 1 | +41/-101/14 | +40/-101/14 |
| base/video/ega_vide.c | 712 | 1 | +120/-661/47 | +119/-661/47 |
| host/src/nt_sbmxr.c | 354, 355 | 2 | +45/-0/5 | +43/-0/5 |
| base/cvidc/sevid019.c | 1697, 1986, 2082 | 3 | +666/-935/151 | +663/-935/151 |
| host/src/nt_sbmid.c | 258 | 1 | +262/-424/12 | +261/-424/12 |

All 46 unmarked comparisons use actual command lines for both hosts and
CPU profiles with -E -dD -dI. Nonblank content, macros and include
sets match. Only local positions shift. Every withdrawn comment is
absent from XP. The table below carries its rationale outside the mirror.

| File | Reason |
| --- | --- |
| nt_cga.c | The P49 named-file probe verified the redundant 333 reset. Physical and logical origins after preprocessing still match. |
| ica.c | 208 describes shared snapshot access to PIC sequence. The sequence is the original command phase, moved for snapshot access. Reset 860 still binds the declaration to XP. |
| vga_prts.c | Only local V7 selector access and controller snapshots emit after 3023. The reset maps those additions to XP without an original consumer. 3025 repeats the snapshot purpose. The VGG and REAL_VGA frame remains. |
| video.c | 2153 describes the already registered omission of NT stream output. The next reset preserves VID_COLS. |
| nt_graph.c | 813 repeats the corresponding NT stream flush omission. The selected !NEC_98 conditional remains and the next reset preserves display code. Neither omission is a false branch. |
| vga_vide.c | 151 describes the six-bit BIOS DAC tables. Clearing the extension bit still selects six-bit decoding during table application. |
| ega_vide.c | 712 explains the readback through the guest VID_INDEX port. The existing port read and index restoration are unchanged. |
| nt_sbmxr.c | 354-355 describe the XP unsigned gain scale. MixerGain still composes decoded levels inside the SB owner. |
| sevid019.c | 1697 describes the empty fill guard. 1986 describes the empty fill and full DWORD rotation. 2082 describes the remaining byte after the odd head. Keep the actual tests, rotate and byte store. No dispatch or dirty accounting changes. |
| nt_sbmid.c | 258 repeats the snapshot ownership. The parser and voice capture still copy state and leave native output reconstruction to the SB owner. |

The repeated nonblank preprocessor comparison also verifies that the
moved positions do not change line builtin expansions. In nt_cga.c,
ica.c, video.c and nt_graph.c every location matches exactly.
The two vga_prts.c deletions allow Git to align two more original
lines, reducing XP additions by four and deletions by two for that
file. The complete batch reduces XP differences by 18 lines.

Ten mirror paths, +0/-14. No tests or non-mirror sources changed.
13 points removed. XP +28445/-62844/6717 -> +28429/-62842/6716.
Verified all 476 hashes and recomputed all 217 differing rows against XP
with Git --numstat and -U3. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 91.64 s and 15 gates in 8.39 s. Built Dec 11 2026 22:27:48. SHA-256 `80cb892faaf009699f9df31ba020e5dacb3eb8520df5374f062b247a00d65d9e`
- x64 passed 182 units in 136.24 s and 15 gates in 9.83 s. Built Dec 11 2026 22:27:44. SHA-256 `bc5360f40a49f13b0afa7bf847d58c949dd6643806f131fc5dd3d0ad2078b2c2`

## P52 common DMA and CHAIN2 spelling

Parent 6d6e0b52. The owner transferred the in-progress changes to this
session. Only the five requested sites and their location control are
included. No algorithm, test or c_debug.c change. NTVDM64 a33ba7c43
was read only. Its two files were clean. LF-normalized comparison uses
the same native Git numstat and three-line context as the XP ledger.
Each entry below is additions, deletions and Git hunks with SoftPC on
the right.

| Path | XP before | XP after | NTVDM64 before | NTVDM64 after |
| --- | --- | --- | --- | --- |
| base/system/at_dma.c | +136/-121/19 | +136/-121/19 | +84/-16/8 | +82/-14/6 |
| base/video/egwrtm12.c | +26/-84/20 | +26/-84/20 | +5/-6/6 | +1/-2/2 |
| Combined | +162/-205/39 | +162/-205/39 | +89/-22/14 | +83/-16/8 |

The five requested spellings alone give a source delta of +5/-6.
Including the line control gives +6/-6. Five NTVDM64 spelling
differences plus one diagnostic difference disappear. The five corrected sites still differ from XP.
With the required location control the two-file XP zero-context
count increases from 69 to 70 (DMA 43 to 44). There is one new
diagnostic site, no new logic and no XP line or U3 reduction.
NTVDM64 zero-context counts decrease from 19 to 13. The two-line DMA declaration
becomes one line and the missing source location control takes its
place in the XP additions. All 476 hashes, 217 differing rows and
the directory ledger were recomputed. The previous DMA location
record 52/139/144/142 is superseded by 137/138/143/142. The control
at 52 still aligns the active text up to the NEC_98 branch. The other concurrent work was
kept separate.

- at_dma.c 67 retains the fourth size argument. The call at 889
  passes the transfer width to the backward copy at 917. A byte
  transfer and a word transfer have different strides. The declaration
  now matches the single-line XP layout at 72 and the NTVDM64 IPT4
  declaration at 66. The frame at 137 now resets to XP 143 before
  the cascade comparison at 138. The NEC_98 arm removed two lines
  and replaced them with one. The extra declaration line formerly
  hid the displacement. The new control is identical to NTVDM64 136.
- egwrtm12.c 295,329,628,699 retain the four mode 1/2 byte/word
  starts. ega_writ.c 488-496 selects them and video.c invokes the
  BIOS callbacks for CHAIN2 output. Guest offset 2 maps to storage
  offset 8, preserving the plane address gap. The XP shift would
  select 4. Only the repeated inline comments were removed.
- All eight actual GCC commands across x86/x64 and SPC386/SPC486
  were replayed with -E -dD -dI. Includes, definitions and expanded
  tokens matched. The only output spelling changes were the joined
  DMA prototype terminator and four spaces before semicolons. VGA
  locations matched exactly. In each DMA command 28 nonblank output
  lines previously reported as 75 through 138 moved back one line
  into their XP positions, starting with the sibling declaration
  at 74. The join moves its own terminator onto line 72. At the
  cascade comparison the old and new locations both read 143.
  Omitting the reset moved 30 more active outputs one line early,
  up to the next independent reset. Retain the reset.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 91.15 s and 15 gates in 8.70 s. Built Dec 11 2026 22:44:58. SHA-256 `1da565faa941e4def6aeb02022e40f388f2f9afb171e8174cb3487bf61d08096`
- x64 passed 182 units in 142.56 s and 15 gates in 10.36 s. Built Dec 11 2026 22:44:55. SHA-256 `0d02803c6eccbc78772d560ed67117d57111cc51f79fe1bfc26e8190f2d0410f`

## P53 pending keyboard break sequence

Parent f2599647. Owner requested an independent repair with no
additional mirror sites or lines. The XP and NTVDM64 a33ba7c43
keyboard handlers use distinct pointer and length tables. Neither
has SoftPC's snapshot lookup. The change stays inside the existing
keyboard snapshot block. No change to wire fields, input handling,
XP scan tables or external repositories.

The former capture helper scanned 134 pointer slots. keyba.c
1077-1078, 1090-1091, 1099-1100, 1124-1125, 1133-1134 and 1166-1167
pair pointer slots 127-129 with categories 7-9. init_key_arrays
935-945 puts slot 126 before two empty categories, so the pointer
at 126 equals 127. For set 3 all three additions are empty and
share that address. Capture searches only the writer range plus
its earlier alias, in original order. Normalize 126 to NUM_LOCK_ADD_ARRAY
on restore, then check the slot before converting it to a category
for the 13-element break_sizes table. The pending copy at 1047-1053
still needs the length check. The old direct use of index 126 in
break_sizes was incorrect. Supersedes the directory 4 partial note.

Before the repair a real host_key_down(83) with Num Lock active
produced set 2, index 126 and size 3 on x86 and x64. Both restores
returned false. irq_smoke.c now captures the same input plus left
and right Shift cases with Num Lock toggled off, restores an inactive
snapshot between capture and replay, verifies the captured index and
length after replay, and verifies rejection of a changed length.
The same probes pass with the repaired object on both targets.

Withdraw the separate anomalous_key membership check at parent
2329-2330. The stored identifier only participates in equality
comparisons at 1312, 1349 and 1394. Only the slot and size select
the deferred data. No dedicated rejection assertion existed.
Keep fifo_count because restore sets the ring cursor and copies
the supplied bytes. The 64-slot ring can contain more than the
48-byte archive after immediate inserts at 701-713. held_count
is a subscript at 966 and 995 and bounds replay at 1723. scan_set
selects the three table families at 824.

One redundant predicate removed. One incorrect lookup repaired.
Zero-context intervals stay at 157 and U3 stays at 69. keyba.c +265/-1195/69 -> +262/-1195/69.
All 476 hashes and 217 differing rows rechecked against pinned XP.
Total +28429/-62842/6716 -> +28426/-62842/6716.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 93.61 s and 15 gates in 9.80 s. Built Dec 11 2026 22:50:05. SHA-256 `df57a6ab4a488059c2f3441503aa016bc541a683daa73dfd380d6987cf0602f4`
- x64 passed 182 units in 130.94 s and 15 gates in 8.68 s. Built Dec 11 2026 22:50:00. SHA-256 `8d901d806e0e93a557019373eed96b9e228dc29a266dbae7eb8fa80f645328b3`

## P54 directory withdrawals

Parent cccc8e95. The table identifies physical lines in that parent.
For generated units, R restores a GDP store after an unconditional return. S restores one
between switch entry and its first case. Both positions have only
comments before the assignment and no incoming label. Dispatch starts
at the following case or another label. Each replacement is byte-exact
XP, including tabs. Reachable offset-zero accesses retain the GDP adapter.
For R and S the notation gives the local line, kind, XP line and following case number.
The owner permits additional -U3 splits where real points and lines
decrease. Exact XP whitespace is checked against the pinned lines.

| File | Points removed | Before | After |
| --- | ---: | --- | --- |
| base/ccpu386/c-files | 3 | +0/-3/3 | +0/-0/0 |
| base/ccpu386/c_main.c | 4 | +243/-461/66 | +238/-461/66 |
| base/ccpu386/ntthread.c | 5 | +21/-2/3 | +16/-0/1 |
| base/comms/com.c | 1 | +299/-2574/71 | +298/-2574/71 |
| base/comms/printer.c | 2 | +140/-432/31 | +138/-432/31 |
| base/comms/printer_.c | 1 | +14/-63/7 | +13/-63/7 |

- base/ccpu386/c-files 19/list/ccpupig.c, 34/list/c_getset.c, 82/list/nop.c.

- base/ccpu386/c_main.c 246/note/2, 450/quick, 572/note/1, 4280/line.

- base/ccpu386/ntthread.c 126/note/1, 224/note/1, 242/TLS, 248/TLS, 130/depth.

- base/comms/com.c 2137/line.

- base/comms/printer.c 255/pair/243, 735/line.

- base/comms/printer_.c 89/line.

#### CPU and communications

- quick. The sole restore at compat/ccpu/archive.c 167 never reads
  quick_mode. This file-local variable is absent from capture. c_main.c
  4665 enters ccpu(FALSE), whose exception entry at 756 always passes
  the slow-mode assignment at 766 before halt or fetch dispatch.
  SYNCH_TIMERS is excluded. Reads at 4200 and 4203 therefore never
  consume the assignment at 450. Keep start_trap for the checkpoint
  before GET_TF.
- TLS. machine.c reset calls c_cpu_init and ccpu386InitThreadStuff.
  ntthread.c allocates the TLS index at 44 and sets the current
  simulation frame at 53 and 70-80. First entry from machine.c,
  resume through driver.c and lifecycle.c, and host_simulate through
  compat/platform.c converge on c_main.c 4659. The first setjmp
  already obtains the current simulation pointer, checking thread ID
  and TLS before ccpu(FALSE) at 4665. The only exception-pointer
  consumer at 756 is on that same thread with no intervening teardown.
  No consumer uses a null return. Restore both original bare returns
  on these unreachable failures. Four GCC configurations accepted
  the source. Depth and stop behavior stay intact.
- line. Unmarked GCC runs on x86 and x64, both profiles, found no
  changed nonblank preprocessor content or origins for c_main.c
  4280 and printer_.c 89 in isolation. The com.c and printer.c tail
  controls change positions only for the 118 and 61 lines of local
  snapshot output per configuration. The pair at printer.c 243 and
  255 changes the first reset to 287 and removes the second. The
  intervening body now matches XP 287-302 including status macros at
  288 and declarations at 299. The next reset is independent.
  Align com.c 87/488/1142/1941 with XP 126/677/2312/3554 and
  printer.c 181/217/288 with 208/245/350. See the 44 preprocessor
  witnesses in directory 1. The HLT wait condition in c_main.c is
  one line to accommodate a reset after the local wait. Reset 4007
  before dispatch and 4011 after wait restore the XP tick and
  following instruction positions in all four profiles. These
  diagnostic repairs earn no separate reduction credit.
- note. The trailing number denotes length. Remove two surplus gaps
  and two local explanations. The conditional jump still computes
  the full target and wraps only sequential fallthrough. These changes
  can shift local diagnostic lines before the next reset.

#### CCPU source selection

The three list records restore ccpupig.c, c_getset.c and nop.c to
the XP source manifest. The fixed historical subset hash stays intact.
Two consumers formerly applied their own p-prefix filter. Both now use
tools/ccpu_sources.cmake to select the exact 124 ordered absolute paths.
The first relative-path draft changed CMake REMOVE_ITEM semantics and
was rejected before application. The final absolute-path selector
preserves all 174 inputs including duplicates and all 166 normalized
objects in order. Four compile databases for two CPU models on two
architectures matched the selected order. Both before and after source
and mirror gates passed independently. Three build/check paths, one independent test and
six mirror paths form this batch. List positions are insertion points
in the original parent.

The original ntthread.c body is now a byte-exact prefix. Both local
functions follow its final function so XP diagnostics retain their
original positions. The depth query loses only its BADID rejection.
machine.c 180-184 initializes the index once before guest entry or
resume. driver.c resets before lifecycle_resume and binds checkpoints
only around a running CPU. Stop requires a reset machine. Host reset
and MIDI initialization follow c_cpu_init. The TLS slot is not freed
by thread leave. No product query precedes allocation. The independent
observer test probes depth before machine initialization and must be
run after reset to stay within the production lifecycle.


6 mirror files. 1 test and 3 build/check files changed.
16 points removed. XP +28426/-62842/6716 -> +28412/-62837/6711.
Verified all 476 hashes and recomputed all 216 differing rows against XP
with Git --numstat and -U3. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 80.75 s and 15 gates in 9.02 s. Built Dec 11 2026 22:55:09. SHA-256 `ae7647583d19fddc91fb45c0bbb9d5bd2b729a05f0bf3bc139975efc2d114207`
- x64 passed 182 units in 148.94 s and 15 gates in 8.78 s. Built Dec 11 2026 22:55:05. SHA-256 `e770bccb85d4830f36c76fab4fef47bd98728050025cc21b0202c4645cc0089b`

## P55 directory withdrawals

Parent 9e85b75f. The table identifies physical lines in that parent.
For generated units, R restores a GDP store after an unconditional return. S restores one
between switch entry and its first case. Both positions have only
comments before the assignment and no incoming label. Dispatch starts
at the following case or another label. Each replacement is byte-exact
XP, including tabs. Reachable offset-zero accesses retain the GDP adapter.
For R and S the notation gives the local line, kind, XP line and following case number.
The owner permits additional -U3 splits where real points and lines
decrease. Exact XP whitespace is checked against the pinned lines.

| File | Points removed | Before | After |
| --- | ---: | --- | --- |
| base/cvidc/sevid000.c | 31 | +491/-526/80 | +460/-495/110 |
| base/cvidc/sevid001.c | 32 | +449/-478/66 | +417/-446/96 |
| base/cvidc/sevid002.c | 22 | +595/-625/171 | +573/-603/192 |
| base/cvidc/sevid003.c | 19 | +673/-703/203 | +654/-684/222 |
| base/cvidc/sevid004.c | 19 | +666/-696/213 | +647/-677/232 |
| base/cvidc/sevid005.c | 29 | +665/-695/149 | +636/-666/177 |
| base/cvidc/sevid006.c | 16 | +714/-744/212 | +698/-728/227 |
| base/cvidc/sevid007.c | 24 | +935/-965/213 | +911/-941/236 |
| base/cvidc/sevid008.c | 21 | +687/-717/174 | +666/-696/195 |
| base/cvidc/sevid009.c | 32 | +437/-467/102 | +405/-435/133 |

- base/cvidc/sevid000.c 767/R/766/2088, 852/R/853/2089, 907/R/909/2090, 1024/R/1029/2091, 1063/R/1069/2092, 1108/R/1115/2093, 1173/R/1181/2094, 1265/R/1274/2095, 1311/R/1321/2096, 1373/R/1384/2097, 1429/R/1441/2098, 1526/R/1539/2099, 1602/R/1616/2100, 1755/R/1771/2101, 1810/R/1827/2102, 1967/R/1987/2103, 2012/R/2033/2104, 2060/R/2082/2105, 2090/mask/2112, 2130/R/2153/2106, 2228/R/2252/2107, 2303/R/2328/2108, 2424/R/2450/2109, 2649/R/2676/2110, 2816/R/2844/2111, 2848/R/2877/2112, 2880/R/2910/2113, 2912/R/2943/2114, 2918/init/S_2114_DisabledRAMStringReadFwd, 2985/R/3017/2115, 3018/R/3051/2116, 3054/R/3088/2117.

- base/cvidc/sevid001.c 1054/S/1052/2118, 1135/R/1134/2119, 1247/R/1247/2120, 1343/R/1344/2121, 1444/R/1446/2122, 1603/R/1606/2123, 1705/R/1709/2124, 1872/R/1877/2125, 1878/init/S_2125_DisabledRAMStringReadBwd, 1950/R/1956/2126, 1974/R/1980/2127, 2029/R/2036/2128, 2088/R/2096/2129, 2147/R/2156/2130, 2204/R/2214/2131, 2260/R/2271/2132, 2329/R/2341/2133, 2407/R/2420/2134, 2480/R/2494/2135, 2516/R/2531/2136, 2552/R/2568/2137, 2588/R/2605/2138, 2626/R/2644/2139, 2661/R/2680/2140, 2667/init/S_2140_SimpleByteFill, 2713/R/2733/2141, 2719/init/S_2141_SimpleByteMove_Fwd, 2799/R/2820/2142, 2838/R/2860/2143, 2844/init/S_2143_SimpleWordFill, 2897/R/2920/2144, 2903/init/S_2144_SimpleWordMove_Fwd, 3002/R/3026/2145, 3061/R/3086/2146, 3067/init/S_2146_SimpleDwordFill, 3137/R/3163/2147, 3143/init/S_2147_SimpleDwordMove_Fwd, 3274/R/3301/2148, 3280/init/S_2148_SimpleByteMove_Bwd, 3366/R/3394/2149, 3372/init/S_2149_SimpleWordMove_Bwd.

- base/cvidc/sevid002.c 850/S/848/2150, 972/R/971/2151, 1048/R/1048/2152, 1262/R/1264/2154, 1623/R/1628/2157, 1725/R/1731/2158, 1979/R/1987/2160, 2407/R/2418/2163, 2462/R/2474/2164, 2520/R/2533/2165, 2567/R/2581/2166, 2627/R/2642/2167, 2776/R/2792/2168, 3071/R/3090/2171, 3144/R/3164/2172, 3316/R/3337/2173, 3620/R/3644/2176, 3675/R/3700/2177, 3733/R/3759/2178, 3780/R/3807/2179, 3856/R/3884/2180, 4021/R/4050/2181.

- base/cvidc/sevid003.c 1208/R/1208/2184, 1310/R/1311/2185, 1511/R/1513/2186, 1923/R/1928/2189, 1978/R/1984/2190, 2036/R/2043/2191, 2083/R/2091/2192, 2165/R/2174/2193, 2336/R/2346/2194, 2683/R/2696/2197, 2800/R/2814/2198, 3016/R/3031/2199, 3416/R/3434/2202, 3471/R/3490/2203, 3529/R/3549/2204, 3576/R/3597/2205, 3941/R/3965/2208, 4378/R/4405/2211, 4425/R/4453/2212.

- base/cvidc/sevid004.c 1417/R/1416/2215, 1734/R/1736/2218, 1781/R/1784/2219, 2138/R/2144/2222, 2559/R/2568/2225, 2606/R/2616/2226, 2957/R/2970/2229, 3366/R/3382/2232, 3413/R/3430/2233, 3525/R/3544/2235, 3649/R/3670/2237, 3692/R/3714/2238, 4054/R/4077/2239, 4138/R/4162/2240, 4246/R/4271/2241, 4763/R/4789/2242, 4847/R/4874/2243, 4971/R/4999/2244, 5062/R/5091/2245.

- base/cvidc/sevid005.c 743/S/741/2246, 790/R/789/2247, 898/R/898/2248, 1022/R/1023/2249, 1069/R/1071/2250, 1148/R/1151/2251, 1213/R/1217/2252, 1297/R/1302/2253, 1367/R/1373/2254, 1443/R/1450/2255, 1505/R/1513/2256, 1584/R/1593/2257, 1649/R/1659/2258, 1733/R/1744/2259, 1803/R/1815/2260, 1892/R/1905/2261, 1967/R/1981/2262, 2135/R/2150/2263, 2256/R/2273/2265, 2429/R/2447/2266, 2506/R/2525/2267, 2671/R/2691/2268, 2740/R/2761/2269, 2908/R/2930/2270, 2980/R/3003/2271, 3153/R/3177/2272, 3230/R/3255/2273, 3408/R/3434/2274, 3490/R/3517/2275.

- base/cvidc/sevid006.c 1066/S/1064/2278, 1297/R/1297/2280, 1658/R/1661/2283, 1899/R/1904/2285, 2242/R/2250/2288, 2467/R/2477/2290, 2816/R/2829/2293, 3047/R/3062/2295, 3406/R/3424/2298, 3647/R/3667/2300, 4016/R/4039/2303, 4267/R/4292/2305, 4377/R/4403/2306, 4469/R/4496/2307, 4589/R/4617/2308, 4691/R/4720/2309.

- base/cvidc/sevid007.c 850/S/848/2310, 936/R/935/2311, 1046/R/1046/2312, 1138/R/1139/2313, 1258/R/1260/2314, 1360/R/1363/2315, 1490/R/1494/2316, 1602/R/1607/2317, 1811/R/1817/2318, 1964/R/1972/2320, 2183/R/2192/2321, 2291/R/2301/2322, 2494/R/2505/2323, 2586/R/2598/2324, 2795/R/2808/2325, 2893/R/2907/2326, 3112/R/3127/2327, 3220/R/3236/2328, 3449/R/3466/2329, 3567/R/3585/2330, 3975/R/3996/2333, 4267/R/4290/2335, 4695/R/4721/2338, 5007/R/5035/2340.

- base/cvidc/sevid008.c 1037/R/1036/2343, 1317/R/1318/2345, 1721/R/1725/2348, 2013/R/2019/2350, 2437/R/2446/2353, 2749/R/2760/2355, 3193/R/3207/2358, 3525/R/3541/2360, 3580/R/3597/2361, 3635/R/3653/2362, 3690/R/3709/2363, 3745/R/3765/2364, 3800/R/3821/2365, 3855/R/3877/2366, 3910/R/3933/2367, 3965/R/3989/2368, 4020/R/4045/2369, 4075/R/4101/2370, 4130/R/4157/2371, 4185/R/4213/2372, 4243/R/4272/2373.

- base/cvidc/sevid009.c 538/S/536/2374, 596/R/595/2375, 654/R/654/2376, 712/R/713/2377, 770/R/772/2378, 828/R/831/2379, 886/R/890/2380, 944/R/949/2381, 1002/R/1008/2382, 1060/R/1067/2383, 1118/R/1126/2384, 1165/R/1174/2385, 1212/R/1222/2386, 1259/R/1270/2387, 1306/R/1318/2388, 1353/R/1366/2389, 1400/R/1414/2390, 1447/R/1462/2391, 1494/R/1510/2392, 1541/R/1558/2393, 1588/R/1606/2394, 1635/R/1654/2395, 1682/R/1702/2396, 1742/R/1763/2397, 1891/R/1913/2398, 2096/R/2119/2399, 2169/R/2193/2400, 2341/R/2366/2401, 2551/R/2577/2402, 2606/R/2633/2403, 2664/R/2692/2404, 2711/R/2740/2405.

#### Generated read and write paths


The S2105 source at 2088 is a byte shifted by 16. XP mask(16,9)
and mask(16,8) differ only at bit 24, which is clear in the zeroed
slot and the shifted byte. The next store at 2104 writes all of
bits 24-31 before use. Both mask calls are in range in j_c_lang.c.
Restore the first width only. The final 24/8 must remain because
XP 23/9 would overwrite bit 23. The wider mask adds a loop step.

The ten init changes leave the native frame binding on the same
changed line. Count zero XP points and zero lines for removing these
memsets. The table lists slot/byte masks of first writes, branch
targets and x86/x64 explored states, reads and writes. Both analyses
track writes before reads including skipped loops and back edges.
No pointer escapes or nested S calls occur. S2146 evaluates 16+16>32
and 16==0, both false. S2149 skips slot 7 on the jump to 3428 and
only reads it after 3399 on the other path.

| Rule | Binding | First writes | Edges | x86 | x64 |
| --- | ---: | --- | --- | --- | --- |
| S_2114_DisabledRAMStringReadFwd | 2918 | 2929:0/ff,2930:1/0f,2931:2/0f,2932:3/01,2933:4/0f | 2924?2927,2935?2955,2937?2950,2948?2939,2952!2972,2957?2970,2968?2959 | 68/8/9 | 68/8/9 |
| S_2125_DisabledRAMStringReadBwd | 1878 | 1889:0/ff,1890:1/0f,1891:2/0f,1892:3/01,1893:4/0f | 1884?1887,1895?1917,1900?1912,1910?1902,1914!1936,1922?1934,1932?1924 | 73/11/11 | 73/11/11 |
| S_2140_SimpleByteFill | 2667 | 2678:0/0f,2679:1/01,2680:2/0f,2683:3/0f,2687:4/ff | 2673?2676,2689?2702,2700?2691 | 49/7/7 | 49/7/7 |
| S_2141_SimpleByteMove_Fwd | 2719 | 2730:0/0f,2731:1/ff,2732:2/0f,2733:3/01,2736:4/0f,2740:5/ff,2741:6/ff | 2725?2728,2743?2767,2745?2762,2760?2747,2764!2788,2769?2786,2784?2771 | 81/13/13 | 81/13/13 |
| S_2143_SimpleWordFill | 2844 | 2855:0/0f,2856:1/03,2857:2/0f,2862:3/0f,2866:4/ff | 2850?2853,2868?2886,2884?2870 | 56/9/8 | 56/9/8 |
| S_2144_SimpleWordMove_Fwd | 2903 | 2914:0/0f,2915:1/ff,2916:2/0f,2917:3/01,2922:4/0f,2926:5/ff,2927:6/ff | 2909?2912,2929?2962,2931?2957,2955?2933,2959!2991,2964?2989,2987?2966 | 100/17/16 | 100/17/16 |
| S_2146_SimpleDwordFill | 3067 | 3078:0/0f,3079:1/0f,3080:2/0f,3091:3/03,3092:4/0f,3096:5/ff | 3073?3076,3098?3126,3124?3100 | 73/14/11 | 73/14/11 |
| S_2147_SimpleDwordMove_Fwd | 3143 | 3154:0/0f,3155:1/ff,3156:2/0f,3157:3/01,3162:4/0f,3166:5/ff,3167:6/ff | 3149?3152,3169?3220,3171?3215,3213?3173,3217!3263,3222?3261,3259?3224 | 132/25/21 | 132/25/21 |
| S_2148_SimpleByteMove_Bwd | 3280 | 3291:0/0f,3292:1/ff,3293:2/0f,3294:3/01,3297:4/0f,3301:5/ff,3302:6/ff | 3286?3289,3304?3332,3312?3327,3325?3314,3329!3355,3337?3353,3351?3339 | 87/16/16 | 87/16/16 |
| S_2149_SimpleWordMove_Bwd | 3372 | 3383:0/0f,3384:1/ff,3385:2/0f,3386:3/01,3391:4/0f,3395:5/ff,3396:6/ff,3399:7/ff | 3378?3381,3398?3428,3401?3423,3421?3403,3425!3455,3430?3453,3451?3432 | 104/21/14 | 104/21/14 |

The ten init changes use the byte coverage table above. They earn zero XP lines and zero XP points.

10 mirror files. 0 test and 0 build/check files changed.
245 points removed. XP +28412/-62837/6711 -> +28167/-62592/6948.
Verified all 476 hashes and recomputed all 216 differing rows against XP
with Git --numstat and -U3. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 82.21 s and 15 gates in 9.85 s. Built Dec 11 2026 23:00:14. SHA-256 `43166686319f7f937378d005ed83eebf9a01503f4627b3575a4c5615c9ccc591`
- x64 passed 182 units in 141.61 s and 15 gates in 8.33 s. Built Dec 11 2026 23:00:09. SHA-256 `bffe45755189d9c3f75bbe5202d1c0faedfe7b25b23786072f86b21641a7b0ce`

## P56 directory withdrawals

Parent 50e1ffce. The table identifies physical lines in that parent.
For generated units, R restores a GDP store after an unconditional return. S restores one
between switch entry and its first case. Both positions have only
comments before the assignment and no incoming label. Dispatch starts
at the following case or another label. Each replacement is byte-exact
XP, including tabs. Reachable offset-zero accesses retain the GDP adapter.
For R and S the notation gives the local line, kind, XP line and following case number.
The owner permits additional -U3 splits where real points and lines
decrease. Exact XP whitespace is checked against the pinned lines.

| File | Points removed | Before | After |
| --- | ---: | --- | --- |
| base/cvidc/sevid010.c | 22 | +775/-805/214 | +753/-783/235 |
| base/cvidc/sevid011.c | 25 | +571/-601/150 | +546/-576/175 |
| base/cvidc/sevid012.c | 25 | +639/-669/158 | +614/-644/183 |
| base/cvidc/sevid013.c | 12 | +677/-707/236 | +665/-695/248 |
| base/cvidc/sevid014.c | 16 | +795/-825/224 | +779/-809/239 |
| base/cvidc/sevid015.c | 20 | +640/-670/215 | +620/-650/234 |
| base/cvidc/sevid016.c | 20 | +592/-662/191 | +572/-645/207 |
| base/cvidc/sevid017.c | 25 | +465/-614/128 | +440/-598/143 |
| base/cvidc/sevid018.c | 28 | +489/-632/142 | +461/-616/157 |
| base/cvidc/sevid019.c | 67 | +663/-935/151 | +594/-912/171 |

- base/cvidc/sevid010.c 910/S/908/2406, 979/R/978/2407, 1067/R/1067/2408, 1141/R/1142/2409, 1313/R/1315/2410, 1389/R/1392/2411, 1566/R/1570/2412, 1647/R/1652/2413, 2014/R/2022/2416, 2251/R/2261/2418, 2628/R/2641/2421, 2875/R/2890/2423, 2993/R/3009/2424, 3093/R/3110/2425, 3221/R/3239/2426, 3331/R/3350/2427, 3548/R/3568/2428, 3654/R/3675/2429, 3881/R/3903/2430, 3997/R/4020/2431, 4437/R/4463/2434, 4739/R/4767/2436.

- base/cvidc/sevid011.c 997/R/996/2439, 1319/R/1320/2441, 1374/R/1376/2442, 1429/R/1432/2443, 1484/R/1488/2444, 1539/R/1544/2445, 1597/R/1603/2446, 1655/R/1662/2447, 1713/R/1721/2448, 1771/R/1780/2449, 1818/R/1828/2450, 1865/R/1876/2451, 1912/R/1924/2452, 1959/R/1972/2453, 2039/R/2053/2454, 2105/R/2120/2455, 2187/R/2203/2456, 2255/R/2272/2457, 2424/R/2442/2458, 2498/R/2517/2459, 2669/R/2689/2460, 2745/R/2766/2461, 3088/R/3112/2464, 3321/R/3347/2466, 3668/R/3697/2469.

- base/cvidc/sevid012.c 900/R/899/2471, 1013/R/1013/2472, 1108/R/1109/2473, 1225/R/1227/2474, 1324/R/1327/2475, 1536/R/1540/2476, 1638/R/1643/2477, 1854/R/1860/2478, 1960/R/1967/2479, 2352/R/2362/2482, 2648/R/2660/2484, 3048/R/3063/2487, 3352/R/3369/2489, 3407/R/3425/2490, 3462/R/3481/2491, 3517/R/3537/2492, 3572/R/3593/2493, 3630/R/3652/2494, 3688/R/3711/2495, 3746/R/3770/2496, 3804/R/3829/2497, 3851/R/3877/2498, 3898/R/3925/2499, 3945/R/3973/2500, 3992/R/4021/2501.

- base/cvidc/sevid013.c 1458/R/1458/2504, 1693/R/1695/2506, 2058/R/2063/2509, 2303/R/2310/2511, 2650/R/2660/2514, 2879/R/2891/2516, 3232/R/3247/2519, 3467/R/3484/2521, 3830/R/3850/2524, 4075/R/4097/2526, 4448/R/4473/2529, 4703/R/4730/2531.

- base/cvidc/sevid014.c 1066/S/1064/2534, 1367/R/1367/2536, 1804/R/1807/2539, 2125/R/2130/2541, 2526/R/2534/2544, 2815/R/2825/2546, 3228/R/3241/2549, 3529/R/3544/2551, 3962/R/3980/2554, 4283/R/4303/2556, 4736/R/4759/2559, 5077/R/5102/2561, 5124/R/5150/2562, 5171/R/5198/2563, 5218/R/5246/2564, 5265/R/5294/2565.

- base/cvidc/sevid015.c 970/S/968/2566, 1017/R/1016/2567, 1064/R/1064/2568, 1111/R/1112/2569, 1158/R/1160/2570, 1205/R/1208/2571, 1252/R/1256/2572, 1299/R/1304/2573, 1510/R/1516/2574, 1733/R/1740/2575, 1780/R/1788/2576, 2151/R/2162/2579, 2392/R/2405/2581, 2773/R/2789/2584, 3024/R/3042/2586, 3473/R/3494/2589, 3784/R/3807/2591, 4253/R/4279/2594, 4584/R/4612/2596, 4631/R/4660/2597.

- base/cvidc/sevid016.c 1030/S/1028/2598, 1077/R/1076/2599, 1124/R/1124/2600, 1471/R/1474/2603, 1708/R/1713/2605, 2059/R/2067/2608, 2300/R/2310/2610, 2701/R/2714/2613, 3006/R/3021/2615, 3415/R/3433/2618, 3728/R/3748/2620, 3775/R/3796/2621, 3822/R/3844/2622, 3869/R/3892/2623, 3916/R/3940/2624, 4060/R/4109/2626, 4196/R/4247/2628, 4258/save/S_2629_Chain2ModeXFwdByteMove_00000000, 4266/post/S_2629_Chain2ModeXFwdByteMove_00000000, 4267/value/2629.

- base/cvidc/sevid017.c 802/S/800/2630, 911/R/912/2632, 1048/R/1051/2634, 1110/save/S_2635_Chain2ModeXFwdWordMove_00000000, 1118/post/S_2635_Chain2ModeXFwdWordMove_00000000, 1119/value/2635, 1306/R/1338/2636, 1399/R/1433/2638, 1577/R/1613/2640, 1665/R/1703/2642, 1793/R/1856/2644, 1929/R/1994/2646, 1991/save/S_2647_Chain2ModeXFwdByteMove_00000001, 1999/post/S_2647_Chain2ModeXFwdByteMove_00000001, 2000/value/2647, 2190/R/2274/2648, 2299/R/2386/2650, 2436/R/2525/2652, 2498/save/S_2653_Chain2ModeXFwdWordMove_00000001, 2506/post/S_2653_Chain2ModeXFwdWordMove_00000001, 2507/value/2653, 2694/R/2812/2654, 2787/R/2907/2656, 2965/R/3087/2658, 3053/R/3177/2660.

- base/cvidc/sevid018.c 862/S/860/2662, 998/R/998/2664, 1060/save/S_2665_Chain2ModeXFwdByteMove_00000002, 1068/post/S_2665_Chain2ModeXFwdByteMove_00000002, 1069/value/2665, 1259/R/1278/2666, 1368/R/1390/2668, 1505/R/1529/2670, 1567/save/S_2671_Chain2ModeXFwdWordMove_00000002, 1575/post/S_2671_Chain2ModeXFwdWordMove_00000002, 1576/value/2671, 1763/R/1816/2672, 1856/R/1911/2674, 2034/R/2091/2676, 2122/R/2181/2678, 2263/R/2347/2680, 2399/R/2485/2682, 2461/save/S_2683_Chain2ModeXFwdByteMove_00000003, 2469/post/S_2683_Chain2ModeXFwdByteMove_00000003, 2470/value/2683, 2660/R/2765/2684, 2769/R/2877/2686, 2906/R/3016/2688, 2968/save/S_2689_Chain2ModeXFwdWordMove_00000003, 2976/post/S_2689_Chain2ModeXFwdWordMove_00000003, 2977/value/2689, 3164/R/3303/2690, 3257/R/3398/2692.

- base/cvidc/sevid019.c 1150/S/1148/2694, 1238/R/1238/2696, 1293/R/1316/2697, 1299/init/S_2697, 1313/save/S_2697_Chain2ByteFill_Copy, 1321/post/S_2697_Chain2ByteFill_Copy, 1322/value/S_2697, 1398/R/1438/2698, 1419/save/S_2698_Chain2ByteMove_Copy_Fwd, 1427/post/S_2698_Chain2ByteMove_Copy_Fwd, 1428/value/2698, 1600/R/1661/2699, 1667/R/1755/2700, 1673/init/S_2700, 1687/save/S_2700_Chain2WordFill_Copy, 1695/post/S_2700_Chain2WordFill_Copy, 1696/value/S_2700, 1804/R/1912/2701, 1851/R/1960/2702, 1870/save/S_2702_Chain2DwordWrite_Copy, 1872/four/S_2702_Chain2DwordWrite_Copy, 1878/post/S_2702_Chain2DwordWrite_Copy, 1879/value/S_2702, 1955/R/2084/2703, 1961/init/S_2703, 1975/save/S_2703_Chain2DwordFill_Copy, 1983/post/S_2703_Chain2DwordFill_Copy, 1984/value/S_2703, 2014/eight/2162, 2017/eight/2165, 2102/R/2247/2704, 2149/R/2295/2705, 2211/save/S_2706_Chain2ModeXBwdByteMove_00000000, 2216/repeat/S_2706_Chain2ModeXBwdByteMove_00000000, 2221/tail/2706, 2222/value/2706, 2414/R/2577/2707, 2476/save/S_2708_Chain2ModeXBwdWordMove_00000000, 2481/repeat/S_2708_Chain2ModeXBwdWordMove_00000000, 2486/tail/2708, 2487/value/2708, 2681/R/2861/2709, 2769/R/2951/2711, 2831/save/S_2712_Chain2ModeXBwdByteMove_00000001, 2836/repeat/S_2712_Chain2ModeXBwdByteMove_00000001, 2841/tail/2712, 2842/value/2712, 3034/R/3233/2713, 3096/save/S_2714_Chain2ModeXBwdWordMove_00000001, 3101/repeat/S_2714_Chain2ModeXBwdWordMove_00000001, 3106/tail/2714, 3107/value/2714, 3301/R/3517/2715, 3389/R/3607/2717, 3451/save/S_2718_Chain2ModeXBwdByteMove_00000002, 3456/repeat/S_2718_Chain2ModeXBwdByteMove_00000002, 3461/tail/2718, 3462/value/2718, 3654/R/3889/2719, 3716/save/S_2720_Chain2ModeXBwdWordMove_00000002, 3721/repeat/S_2720_Chain2ModeXBwdWordMove_00000002, 3726/tail/2720, 3727/value/2720, 3921/R/4173/2721, 4009/R/4263/2723, 4071/save/S_2724_Chain2ModeXBwdByteMove_00000003, 4076/repeat/S_2724_Chain2ModeXBwdByteMove_00000003, 4081/tail/2724, 4082/value/2724, 4274/R/4545/2725.

This proof includes the sevid020.c portion planned for P57. Only the rows above count in P56.

The 22 save entries reload r2 immediately after saving it to slot 0.
Only saves of other registers intervene. For nine repeat entries, the
two r3 comparisons are byte-identical. The intervening instruction
subtracts count minus one or two from r2 without modifying r3 or
introducing a label. One block now guards both subtraction and dispatch.
The four entry writes 4 to r3 immediately before a nonzero test.
The two eight entries follow a full assignment of 8 to r22. Both
XP 16-bit tests yield the same false and true outcomes as the wider
comparisons. Preserve the 32-bit data read and rotation.

The 13 post entries reload r2 after a forward marker. ega_prts.c 1368
and gfx_updt.c 3639-3702 select the only four registered marker sets
through egacpu.h 247 and ev_glue.c 682-703. evidfunc.c 833-864 supplies
the targets. machine.c and compat/ccpu/facade.c install the Video slot
writer S0423 in sinit013.c. S0443 has no production registration.
S2126 does not touch r2. S2130 and S2134 read it at sevid001.c 2164
and 2424. S2138 restores the saved value before calling S2134 at
2612. Thus both zero-count skips and actual calls preserve r2.
S2729 has no downstream read of r2, including its tail callers.
The eight backward ModeX rules adjust the address. On the RAM path
each nested write sets r2 independently. The only other reader is
after an indirect call to GDP1332. The two string setters are only
registered, never invoked. sinit013.c 402/439 are the only writes to
1332/1336 across the generated units. gdp_state.c initializes these
members to zero. ev_glue.c 508/519/529/539 assigns a distinct vector.
No producer installs the indirect callback. The last eight removals
depend on this product boundary. A future binding requires restoring
the address before that indirect call to recover the XP contract.
See the post8 and fwdaddr records for all writers and callers.

For all 22 value entries, no later read consumes the post-marker r3.
Six rules have no consumer. Sixteen overwrite the exact byte or word
read by each nested write and reload the full value before the indirect
1332 call. None of their generated callers read the returned value of
r3. ev_glue.c overwrites jccc_parm2 at each new entry. Two independent
analyses checked the call graph and byte masks in the directory records.
After removal, every remaining local read in S2697, S2700 and S2703
(15, 28 and 28 reads) has a dominating write including loop and
continuation paths. Remove those three clears at zero XP line credit.
Retain S2702 zeroing because the address reads of slot 3 still consume
bytes 4-7. See the marker and post4 records for witnesses.

10 mirror files. 0 test and 0 build/check files changed.
260 points removed. XP +28167/-62592/6948 -> +27905/-62400/7131.
Verified all 476 hashes and recomputed all 216 differing rows against XP
with Git --numstat and -U3. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 122.72 s and 15 gates in 9.26 s. Built Dec 11 2026 23:06:31. SHA-256 `b7c571a3fc7a670fa6bcaa1567cfbbc06b83337422f567faa9898f79eb63a5ff`
- x64 passed 182 units in 161.79 s and 15 gates in 9.10 s. Built Dec 11 2026 23:06:27. SHA-256 `836ef145b38a8ab285559a9833b112cc313fd7be16d39e2c669a9edf1361d5d8`

## P57 directory withdrawals

Parent 918c8137. The table identifies physical lines in that parent.
For generated units, R restores a GDP store after an unconditional return. S restores one
between switch entry and its first case. Both positions have only
comments before the assignment and no incoming label. Dispatch starts
at the following case or another label. Each replacement is byte-exact
XP, including tabs. Reachable offset-zero accesses retain the GDP adapter.
For R and S the notation gives the local line, kind, XP line and following case number.
The owner permits additional -U3 splits where real points and lines
decrease. Exact XP whitespace is checked against the pinned lines.

| File | Points removed | Before | After |
| --- | ---: | --- | --- |
| base/cvidc/sevid020.c | 36 | +635/-698/125 | +599/-670/153 |
| base/cvidc/sevid021.c | 20 | +692/-722/145 | +672/-702/164 |
| base/cvidc/sevid022.c | 24 | +754/-784/152 | +730/-760/175 |
| base/cvidc/sevid023.c | 27 | +488/-518/90 | +461/-491/117 |
| base/cvidc/sevid024.c | 31 | +489/-519/110 | +458/-488/140 |
| base/cvidc/sevid025.c | 24 | +668/-698/156 | +644/-674/180 |
| base/cvidc/sevid026.c | 26 | +599/-629/135 | +573/-603/160 |
| base/cvidc/sevid027.c | 22 | +525/-555/126 | +503/-533/148 |
| base/cvidc/sevid028.c | 16 | +656/-686/148 | +640/-670/164 |
| base/cvidc/sevid029.c | 23 | +531/-561/130 | +508/-538/152 |

- base/cvidc/sevid020.c 798/save/S_2726_Chain2ModeXBwdWordMove_00000003, 803/repeat/S_2726_Chain2ModeXBwdWordMove_00000003, 808/tail/2726, 809/value/2726, 1003/R/1017/2727, 1091/R/1107/2729, 1112/save/S_2729_Chain2ByteMove_Copy_Bwd, 1117/repeat/S_2729_Chain2ByteMove_Copy_Bwd, 1122/tail/2729, 1123/value/2729, 1297/R/1332/2730, 1377/R/1413/2731, 1424/R/1461/2732, 1488/R/1526/2733, 1539/R/1578/2734, 1608/R/1648/2735, 1664/R/1705/2736, 1724/R/1766/2737, 1771/R/1814/2738, 1834/R/1878/2739, 1884/R/1929/2740, 1952/R/1998/2741, 2007/R/2054/2742, 2080/R/2128/2743, 2140/R/2189/2744, 2363/R/2414/2746, 2471/R/2524/2748, 2650/R/2704/2749, 2714/R/2769/2750, 2884/R/2940/2751, 2939/R/2996/2752, 3112/R/3170/2753, 3170/R/3229/2754, 3348/R/3408/2755, 3411/R/3472/2756, 3594/R/3656/2757.

- base/cvidc/sevid021.c 1114/S/1112/2758, 1338/R/1338/2760, 1542/R/1544/2762, 1777/R/1781/2764, 1992/R/1998/2766, 2207/R/2215/2768, 2402/R/2412/2770, 2624/R/2636/2772, 2826/R/2840/2774, 3058/R/3074/2776, 3270/R/3288/2778, 3513/R/3533/2780, 3736/R/3758/2782, 3830/R/3853/2783, 3896/R/3920/2784, 4000/R/4025/2785, 4076/R/4102/2786, 4163/R/4190/2787, 4222/R/4250/2788, 4315/R/4344/2789.

- base/cvidc/sevid022.c 802/S/800/2790, 905/R/904/2791, 980/R/980/2792, 1093/R/1094/2793, 1178/R/1180/2794, 1368/R/1371/2795, 1499/R/1504/2797, 1699/R/1705/2798, 1785/R/1792/2799, 1968/R/1976/2800, 2037/R/2046/2801, 2226/R/2236/2802, 2301/R/2312/2803, 2500/R/2512/2804, 2585/R/2598/2805, 2794/R/2808/2806, 2889/R/2904/2807, 3023/R/3040/2809, 3269/R/3288/2811, 3403/R/3424/2813, 3671/R/3694/2815, 3805/R/3830/2817, 4033/R/4060/2819, 4167/R/4196/2821.

- base/cvidc/sevid023.c 730/R/729/2823, 864/R/865/2825, 1126/R/1129/2827, 1260/R/1265/2829, 1544/R/1551/2831, 1599/R/1607/2832, 1654/R/1663/2833, 1709/R/1719/2834, 1764/R/1775/2835, 1819/R/1831/2836, 1874/R/1887/2837, 1929/R/1943/2838, 1984/R/1999/2839, 2039/R/2055/2840, 2094/R/2111/2841, 2149/R/2167/2842, 2204/R/2223/2843, 2262/R/2282/2844, 2320/R/2341/2845, 2378/R/2400/2846, 2436/R/2459/2847, 2494/R/2518/2848, 2552/R/2577/2849, 2610/R/2636/2850, 2668/R/2695/2851, 2726/R/2754/2852, 2784/R/2813/2853.

- base/cvidc/sevid024.c 652/S/650/2854, 710/R/709/2855, 757/R/757/2856, 804/R/805/2857, 851/R/853/2858, 898/R/901/2859, 945/R/949/2860, 992/R/997/2861, 1039/R/1045/2862, 1086/R/1093/2863, 1133/R/1141/2864, 1180/R/1189/2865, 1227/R/1237/2866, 1274/R/1285/2867, 1327/R/1339/2868, 1490/R/1503/2869, 1685/R/1700/2871, 1759/R/1775/2872, 1929/R/1946/2873, 2095/R/2113/2874, 2150/R/2169/2875, 2208/R/2228/2876, 2255/R/2276/2877, 2331/R/2353/2878, 2394/R/2417/2879, 2475/R/2499/2880, 2543/R/2568/2881, 2729/R/2755/2882, 2800/R/2827/2883, 2991/R/3019/2884, 3067/R/3096/2885.

- base/cvidc/sevid025.c 981/R/980/2887, 1209/R/1210/2889, 1468/R/1471/2891, 1707/R/1712/2893, 1826/R/1832/2894, 1917/R/1924/2895, 2046/R/2054/2896, 2147/R/2156/2897, 2362/R/2372/2898, 2463/R/2474/2899, 2688/R/2700/2900, 2799/R/2812/2901, 2933/R/2948/2903, 3227/R/3244/2905, 3361/R/3380/2907, 3677/R/3698/2909, 3732/R/3754/2910, 3787/R/3810/2911, 3842/R/3866/2912, 3897/R/3922/2913, 3955/R/3981/2914, 4013/R/4040/2915, 4071/R/4099/2916, 4129/R/4158/2917.

- base/cvidc/sevid026.c 838/S/836/2918, 885/R/884/2919, 932/R/932/2920, 979/R/980/2921, 1043/R/1045/2922, 1094/R/1097/2923, 1160/R/1164/2924, 1213/R/1218/2925, 1387/R/1393/2926, 1447/R/1454/2927, 1623/R/1631/2928, 1685/R/1694/2929, 1909/R/1920/2931, 2113/R/2126/2933, 2342/R/2357/2935, 2551/R/2568/2937, 2647/R/2665/2938, 2715/R/2734/2939, 2815/R/2835/2940, 2887/R/2908/2941, 3079/R/3101/2942, 3158/R/3181/2943, 3354/R/3378/2944, 3437/R/3462/2945, 3571/R/3598/2947, 3817/R/3846/2949.

- base/cvidc/sevid027.c 958/R/957/2951, 1214/R/1215/2953, 1269/R/1271/2954, 1324/R/1327/2955, 1379/R/1383/2956, 1434/R/1439/2957, 1492/R/1498/2958, 1550/R/1557/2959, 1608/R/1616/2960, 1666/R/1675/2961, 1713/R/1723/2962, 1760/R/1771/2963, 1807/R/1819/2964, 1854/R/1867/2965, 2083/R/2098/2967, 2292/R/2309/2969, 2532/R/2551/2971, 2752/R/2773/2973, 2972/R/2995/2975, 3172/R/3197/2977, 3399/R/3426/2979, 3606/R/3635/2981.

- base/cvidc/sevid028.c 1133/R/1132/2983, 1350/R/1351/2985, 1598/R/1601/2987, 1826/R/1831/2989, 1970/R/1977/2991, 2226/R/2235/2993, 2370/R/2381/2995, 2648/R/2661/2997, 2792/R/2807/2999, 3030/R/3047/3001, 3174/R/3193/3003, 3426/R/3447/3005, 3570/R/3593/3007, 3842/R/3867/3009, 3986/R/4013/3011, 4280/R/4309/3013.

- base/cvidc/sevid029.c 850/S/848/3014, 897/R/896/3015, 944/R/944/3016, 991/R/992/3017, 1038/R/1040/3018, 1085/R/1088/3019, 1132/R/1136/3020, 1179/R/1184/3021, 1226/R/1232/3022, 1273/R/1280/3023, 1320/R/1328/3024, 1367/R/1376/3025, 1568/R/1579/3027, 1745/R/1757/3028, 1792/R/1805/3029, 2045/R/2060/3031, 2278/R/2295/3033, 2542/R/2561/3035, 2786/R/2807/3037, 2930/R/2953/3039, 3234/R/3259/3041, 3378/R/3405/3043, 3704/R/3733/3045.

All restored instructions in this batch meet the return or switch proof above.

The marker proof in the P56 record covers the remaining sevid020.c markers here.

10 mirror files. 0 test and 0 build/check files changed.
249 points removed. XP +27905/-62400/7131 -> +27656/-62159/7367.
Verified all 476 hashes and recomputed all 216 differing rows against XP
with Git --numstat and -U3. The wider audit remains open.

Both full cached builds, all 394 unit/gate cases, unchanged-source rebuilds
and old/new timestamp controls passed. Repository EXEs match the candidates.
The designated Win95 copy matches x64. No integration run.

- x86 passed 182 units in 84.00 s and 15 gates in 8.71 s. Built Dec 11 2026 23:11:29. SHA-256 `5715c1f677bc94827ea44e18a1e9d7ffb4e0293364a4a4c2fa39829b98a7aad0`
- x64 passed 182 units in 133.50 s and 15 gates in 9.16 s. Built Dec 11 2026 23:11:26. SHA-256 `5bc62b46d481d79e7db2d61c389582dfd3076237155da6bc207410af7ad5f7ef`

## P58 directory withdrawals

Parent 109b988a. The table identifies physical lines in that parent.
For generated units, R restores a GDP store after an unconditional return. S restores one
between switch entry and its first case. Both positions have only
comments before the assignment and no incoming label. Dispatch starts
at the following case or another label. Each replacement is byte-exact
XP, including tabs. Reachable offset-zero accesses retain the GDP adapter.
For R and S the notation gives the local line, kind, XP line and following case number.
The owner permits additional -U3 splits where real points and lines
decrease. Exact XP whitespace is checked against the pinned lines.

| File | Points removed | Before | After |
| --- | ---: | --- | --- |
| base/cvidc/sevid030.c | 15 | +354/-375/92 | +339/-360/106 |
| base/keymouse/mouse.c | 2 | +103/-223/16 | +101/-223/16 |
| base/system/quick_ev.c | 3 | +353/-179/42 | +350/-179/42 |
| base/video/ega_prts.c | 1 | +42/-635/18 | +41/-635/18 |
| host/src/nt_sbdsp.c | 2 | +532/-1059/33 | +530/-1059/33 |
| host/src/nt_sbmid.c | 9 | +261/-424/12 | +246/-424/12 |
| host/src/nt_sbmxr.c | 1 | +43/-0/5 | +42/-0/5 |

- base/cvidc/sevid030.c 646/S/644/3046, 693/R/692/3047, 740/R/740/3048, 787/R/788/3049, 1016/R/1019/3051, 1225/R/1230/3053, 1459/R/1466/3055, 1673/R/1682/3057, 1817/R/1828/3059, 2073/R/2086/3061, 2217/R/2232/3063, 2483/R/2500/3065, 2530/R/2548/3066, 2577/R/2596/3067, 2624/R/2644/3068.

- base/keymouse/mouse.c 126/snapshot, 127/snapshot.

- base/system/quick_ev.c 1206/note/1, 1224/note/1, 1479/note/1.

- base/video/ega_prts.c 1626/note/1.

- host/src/nt_sbdsp.c 609/snapshot, 616/snapshot.

- host/src/nt_sbmid.c 251/note/2, 383/note/2, 422/note/2, 475/note/2, 494/note/1, 501/note/1, 508/note/2, 571/note/1, 671/note/2.

- host/src/nt_sbmxr.c 48/note/1.

The following four predicates only reject noncanonical snapshot values.
No dedicated rejection assertion was found. Valid captures and the
wire layout remain unchanged.


#### InPort mouse

compat/devices/archive.c maps last_button_left and last_button_right
via DEVICE_U16. The device owner narrows each to the unsigned half_word
previous-button slot. Each is initialized to zero, copied during
capture, compared to the corresponding current button at mouse.c
253 or 258, and overwritten from that current button if different.
Neither previous value is an index or operand of a shift, addition,
subtraction or pointer expression. A noncanonical previous value can
only indicate a change until the next comparison. Remove both membership
tests. Keep the current buttons separate. The signed left shift and
addition at 249 consume those values directly. A negative left operand
or a right operand of INT_MAX with left set makes the expression invalid.
An archive delta at a signed endpoint can overflow the corresponding
addition at 389 or 390 before clamping on the next movement sent by
machine.c. An id_toggle of INT_MIN overflows the subtraction at 191
on ID port read. Keep those guards against the concrete arithmetic
cases. The exact tightness of every range is a separate question.

The keyboard item was delivered separately in P53.

#### DSP reset

archive.c maps ResetState through DEVICE_U8. The DSP owner saves and
restores that value directly. The reset port dispatch in nt_sb.c 545
calls DspResetWrite. A 1 writes Reset1Written unconditionally. A 0
completes reset only when the old value equals Reset1Written. Other
old states behave like ResetNotStarted on that transition. ResetAll
writes ResetNotStarted. There is no table lookup or arithmetic use.
Withdraw the compound ResetState membership check. DSP event,
rate, buffer and transfer contracts stay intact.

The archived DEVICE_U32 TimeConstant is not the output rate.
DspPrepareOutput handles 0xffff by using the separately validated
DspOutputRate. Every other value goes through GetSamplingRate, which
clamps zero to 1 and every value above 0xea to 0xea before computing
1000000 / (256 - TimeConstant). The remaining sampling call site
also uses GetSamplingRate. No other calculation consumes this raw
value. Remove the duplicate byte-domain rejection. Keep output rate
bounds, the nonzero rate for a live transfer and the buffer bounds.

#### Additional retained operands and open questions

- DMA first_last is a DEVICE_U32 restored directly to the flip-flop.
  at_dma.c indexes the two-byte DMA_WORD at 193, 204, 221, 232,
  306-307, 318-319, 333-334 and 345-346 before toggling it.
  Retain the upper bound of one.
- PIT DEVICE_U32 mode and read_load restore into signed int m and rl.
  A guest status latch command selects counters 0, 1 or 2 and calls
  latchStatusValue. It evaluates m shifted by one and rl shifted by
  four. Negative values and INT_MAX are concrete invalid operands.
  Do not remove the range tests. Their exact tightness is still open.
- The DSP write switch includes legacy MIDI opcode cases outside
  the serialized state interval. In particular 0x38 enters MidiOutPoll.
  An invalid read state advertises data while DspReadData's default
  leaves the caller's 0xff intact. The MPU mode defaults ignore even
  the reset transition. Whether every rejected value needs rejection
  remains open. These are separate from ResetState.

The note entries move explanations here. The number after note is
the block length. quick_ev.c restores conversion settings before
rescheduling the queue, uses CCPU execution samples and discards
the matching execution counter when resetting timestamps. ega_prts.c
owns the sequencer reset even for VGA. nt_sbmxr.c restores registers
before applying the combined gains. nt_sbmid.c tracks one logical
voice per channel and key across pause. Rebuild sostenuto before later
notes, sustain before key releases, and begin each retry from silence
to avoid duplicating an accepted prefix. Realtime messages preserve
parser state. F9 and FD are ignored. SysEx reserves EOX and discards
incomplete messages on a new status. Running status is explicitly
prepended for the host. A paused executor treats output service as
idle even when stop unblocks it before CPU exit. The corresponding
code and all independent message tests remain.

7 mirror files. 0 test and 0 build/check files changed.
33 points removed. XP +27656/-62159/7367 -> +27617/-62144/7381.
Verified all 476 hashes and recomputed all 216 differing rows against XP
with Git --numstat and -U3. The wider audit remains open.

The owner requested the large five for this batch alone. Full cached
Ninja/ccache builds, unchanged-source rebuilds and old/new timestamp
controls passed on x64 and x86. Both CTest inventories contain 212
cases each, with 182 units, 15 repository gates and 15 integrations.
All 424 passed. Seven background integrations per architecture covered
snapshot transactions, cross-process restore, runtime, restart boot,
input continuation, command provider and presentation shutdown.
The eight serial native integrations per architecture covered audio
lifecycle, SB MIDI, both package modes, native MIDI output, window
retirement, window modality and console broker display. The verified
candidates match the repository EXEs and the designated Win95 copy
matches x64. No configuration or guest image is included.

Git numstat versus the parent is +16/-40 for seven production files
and no test change. XP-relative credit is 15 unreachable GDP stores,
four snapshot predicates and fourteen comment blocks. No credit for
the additional fourteen context hunks created by splitting deltas.
Only noncanonical mouse history and DSP values have relaxed acceptance.
The rest of S23 stays paused after this delivery.

- x86 passed 182 units in 92.54 s and 15 gates in 9.53 s. Seven background integrations passed in 46.59 s and eight native integrations in 16.27 s. Built Dec 11 2026 23:21:12. SHA-256 `8338baf430beaaaa992ec41d7ec17e0b4efbc007c4a04d97b8acacbd6db507eb`
- x64 passed 182 units in 79.16 s and 15 gates in 9.18 s. Seven background integrations passed in 47.73 s and eight native integrations in 13.30 s. Built Dec 11 2026 23:21:07. SHA-256 `40482a58998b8fc2c04bc15a6ed1a7910217bdf40122ce60563286af2cb86091`
