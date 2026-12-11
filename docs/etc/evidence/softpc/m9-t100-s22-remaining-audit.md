# T100 S22: remaining three-way differences

## Playing-MIDI snapshot restart investigation

Owner reports a playing-MIDI Windows 95 snapshot restarting after load, unlike
the adjacent ordinary desktop state. No production code or original asset was
changed. Own disposable build/snapshot-midi-investigation; 2 GiB, ten-minute
run budget, sixty-second individual observation, cleanup owned by this inquiry.
The source snapshot SHA-256 is
1d63ca171a35bce2722de1eeced142a9b2dd0ba49e44f6773d8a7df3ba728adc.
The supplied EXE is 8a8c9ad05a2868af23f11d0ed68a25aab0f495f15024d873a15c6ecbacea7f31,
different from P6. Copy it into isolated scratch, use overlay disk access and
load the source snapshot read-only. Wait for the actual loaded/paused response
before arming the reset breakpoint and sending resume; an initial attempt
caught normal restore bootstrap before that synchronization and is excluded.

Repeated synchronized runs catch c_cpu_reset through this guest fault chain:
PUSH -> validate_stack_space -> usr_chk_dword -> lin2phy -> PF -> do_intrupt
-> PF -> DF -> do_intrupt -> PF -> c_cpu_reset. Initial ESP is C13A1E44;
at failure ESP is C139C000 and the PUSH at 0028:C002C558 writes C139BFFC.
PF error 2 reports a supervisor write to a non-present page. Exception-frame
pushes then fault at C139BFF0; no viable exception stack remains. Both saved
and final page tables leave that lower page unmapped. The final kernel stack
contains roughly 230 repeated interrupt frames, including C002C57C; the saved
stack does not. The handler immediately preceding the failed PUSH reads and
writes port 61h. This is timer-handler nesting and stack exhaustion, not a
host process crash or a demonstrated MIDI output-buffer corruption.

At both restore pause and the subsequent fault, debugger reads show:
usecPerIJC=FFFFFFFF, jumpRestart=FFFFFFFF, real_q_rate=ideal_q_rate=1,
firstfew=33 and DisableQuickTickRecal=0. timer_multiple_delay=845 microseconds,
active_int_event=1; more_timer_mult starts at 64 and is zero at failure.
calc_q_inst_for_time's uncalibrated branch maps 845 microseconds to 84 execution
counts via time/10. The restored high-frequency timer starts before the first
calibration interval completes; repeated timer handlers exhaust the stack.
The original desktop control runs sixty seconds without hitting the CPU reset
breakpoint. This is a bounded observation, not indefinite guest stability.

The supplied snapshot is SCP6; the current EXE requires SCP7 and rejects it
before execution. A build-only diagnostic copy inserted the single new
debug_exception_pending u32 as zero, changed the magic and core-section length;
it left all existing payload bytes intact. P6 then reproduced the same
C002C558 fault/reset chain. Zero is an explicit assumption for a field absent
from SCP6, not a general supported converter or proof of lost debug-event state.
No compatibility path or source snapshot conversion was installed.

For causality, one additional original-EXE run seeds only the live process's
usecPerIJC=100 and jumpRestart=1000 before resume, leaving calibration enabled
and guest/device snapshot state unchanged. This diagnostic seed is not a
proposed production constant. It completes the same sixty-second observation
without a CPU reset hit; ordinary handled page faults still occur. This isolates
the startup conversion as a causal factor, not a proposed fixed-rate solution.

The repair direction is to make the existing calibration/bootstrap handoff
valid before restored short-period events use it, retaining a single original
time-to-count conversion and scheduler. Do not fix this by suppressing MIDI,
dropping accepted timer interrupts, enlarging the guest stack, or installing a
new arbitrary multiplier. Exact minimal production changes and fresh current-
format high-frequency snapshot regression still need design and verification;
this investigation does not claim an implemented fix or audible MIDI acceptance.

## P8 calibration handoff design (implemented below in P9)

The follow-up checks q_event_init -> init_q_ratio: every reset clears
usecPerIJC to its unknown sentinel and real/ideal rates to one. The queue
archive saves a microsecond remainder, but none of the four conversion
parameters. Restore immediately converts that remainder using the unknown
ratio. quick_tick_rebaseline already retains a valid ratio during ordinary
resume while restarting host sampling; that existing distinction is useful.

The existing verify_calibrated_archive test explicitly expects a calibrated
1000-us event to change from 10000 counts before capture to 100 counts after
restore. It then supplies FIRSTFEW samples without executing the restored
event. Consequently it verifies eventual recalibration but misses the guest
interrupt storm during that interval.

Additional dynamic control uses the same supplied executable, an isolated
console instance and overlay media. Run the ordinary desktop snapshot until
the existing calibrator yields usecPerIJC=88, jumpRestart=1000,
real_q_rate=562354, ideal_q_rate=571647, firstfew=0. Stop and load the failing
snapshot in that process. At loaded pause, usecPerIJC is unknown again,
real/ideal are one and the pending countdown is four. In the debugger only,
convert that countdown to its remaining 40 us using calc_q_time_for_inst,
restore the four measured parameters and call calc_q_inst_for_time: countdown
becomes 446. Arm c_cpu_reset before resume. More than sixty seconds of resumed
execution produces no reset breakpoint hit. No fixed diagnostic multiplier,
guest/device payload edit or production source change was used. This is a
bounded same-host handoff control, not proof of arbitrary cross-host safety,
new-format serialization, audible MIDI or indefinite Win95 stability.
Own build/snapshot-midi-design used a 2-GiB, ten-minute budget. Its owned
processes were stopped and scratch removed after promoting this evidence.

Recommended minimal implementation, subject to owner approval:

- Add the four existing u32 conversion parameters to Q_EVENT_SNAPSHOT_STATE.
  Keep their ownership in quick_ev.c, with no new timer or app callback.
- Capture them with the queue. Validate known tuples for nonzero divisors;
  preserve the existing uncalibrated state explicitly, without inventing a
  rate or rejecting all early-boot snapshots.
- Finish existing queue allocation/validation before committing any state.
  Restore the parameters before converting quick_delay_us, then restart
  sampling through quick_tick_rebaseline. Do not archive host timestamps,
  partial execution samples or sampling-window progress.
- Extend the existing archive read/write fields and increment the snapshot
  format. Do not add a legacy decoder. No PIT, MIDI or CCPU dispatch changes.
- Correct and extend the existing queue archive fixture: immediate calibrated
  conversion after reset/restore, subsequent faster/slower samples, unchanged
  microsecond remainder, uncalibrated state and invalid divisor rejection.
  Verify a fresh current-format playing-MIDI capture across process restart.

Estimate, not actual diff: four production files, +25 to +40 / -2 to -6;
within that, two mirror files (quick_ev.c and quick_ev.h), approximately
+20 to +30 / -0 to -2. One or two existing test files, +35 to +60 / -2 to -6.
The production files outside the mirror are compat/devices/archive.c and
machine/snapshot_image.c. Documentation, manifest and snapshot assets are
accounted separately. No public eight-component change is planned.

Limits: the measured tuple is an initial estimate, not a portable frequency
promise. Existing calibration must continue replacing it with current-host
samples. Large speed changes and snapshots captured before any valid sample
remain explicit validation boundaries. The supplied old snapshot contains no
such tuple; it cannot be recovered exactly from that file. Any one-off salvage
using a measured current-host tuple must be separately identified as an
assumption, not historical state reconstruction or a production compatibility
path. Merely shortening FIRSTFEW or calling calibration before the first guest
instruction cannot supply a missing execution sample.

The concurrently delivered DMA/CMOS/FDC/PPI cleanup was also reviewed:
098288c1eab4e3fe1f95fbbb78298c50c8de089f removes four internal void-capture
null returns (+0/-8). All production callers pass archive member addresses
after outer archive validation; all direct tests pass concrete objects. No
optional-null consumer was found. Its recorded dual cached builds and each
architecture's 182 unit tests plus 15 gates passed; this inquiry did not rerun
those tests. Remote main was independently confirmed at that commit. The
cleanup is already committed/pushed and needs no duplicate commit.

## P9 calibration snapshot delivery

Owner approves implementing P8 in S22 with large-five verification. The frozen
scope is four production files and two existing tests. Calibration ownership
stays in quick_ev.c; the queue archive carries its four existing u32 values.
Validation and queue allocation precede commit, and the ratio is restored
before converting the pending remainder. Existing rebaseline restarts samples.
There is no new timer, multiplier, callback, CPU loop or PIT/MIDI branch.
SCP8 adds sixteen device-section bytes; only that format is accepted. Existing
user snapshots and configuration are unchanged, including the package's old
snapshot asset. They are not advertised as loadable by the new executable.

Verification ledger:

- Both complete cached Release builds passed, with SPC386/SPC486 units.
- Each architecture covered all 212 registered tests: 182 unit, 15 integration,
  15 checks. Background and native suites were separate; both native suites
  passed all eight tests, including MIDI, audio, package and Console/Window.
- Initial failures were an obsolete SCP7 assertion in checkpoint_smoke on both
  widths, and the x86 mirror gate because the first manifest used raw CRLF
  hashes. Update the current-format assertion and LF-normalized hashes; rerun
  checkpoint plus mirror gate on both widths: all four passed. No failure is
  classified as a pass without this correction. No tests were skipped.
- The updated queue fixture verifies immediate calibrated restoration, faster
  and slower samples, retained microsecond remainder, non-unit fine ratios,
  zero-field rejection without replacing the live queue, and an uncalibrated
  early capture. With the pre-P9 original function body and the same fixture,
  the immediate 10000-count assertion fails (exit 3); P9 passes both widths.
- Existing cross-process tests passed on both architectures. Additionally,
  x86 writer/x64 reader passed the existing nonempty/empty media and mismatch
  cases. No new test framework or test-only production API was introduced.

Live control uses the supplied playing-MIDI state in disposable overlay scratch.
As documented in P8, its old format lacks calibration and a debug flag. The
build-only diagnostic input uses the previously measured tuple and assumes
zero for the absent debug flag; it is not a production converter or exact
recovery of missing historical state. P9 loads that input with no debugger
writes: 88/1000/562354/571647 and countdown 446. After roughly 48 seconds,
normal monitor save succeeds and parks the machine. The program-written SCP8
file contains newly sampled 85/1000/611466/566741; SHA-256:
eeeac7146ea3741384ddd3863a2e8c68164c6a5c9ad9b3b85d6ff7e6c917bde5.
A new process loads that actual save, restoring the exact tuple and countdown
8871 without any state injection. The reset breakpoint is armed only after
loaded pause; normal bootstrap is not counted as a failure. The new process
runs about 48 seconds, completes an ordinary pause/resume, then runs over
sixty continuous seconds without a reset breakpoint hit. It exits normally.

Limits: this is same-host bounded replay, not indefinite guest stability or
audible MIDI acceptance. Controlled tests cover speed changes, not every
physical host or extreme slowdown. Early uncalibrated captures retain their
existing semantics; P9 does not claim to repair their original cold-start
estimate. Missing calibration in old snapshots cannot be reconstructed exactly.
No user asset was silently rewritten using assumed values.

Actual counted diff (git numstat against 1263a786): production +21/-2, net +19;
tests +29/-2, net +27. Two mirror files add 15 lines and remove none; no new
mirror file is introduced. LF-normalized git no-index against pinned XP:

| Mirror file | Before | After |
| --- | --- | --- |
| base/system/quick_ev.c | +379/-179 | +392/-179 |
| base/inc/quick_ev.h | +39/-1 | +41/-1 |
| Total | +418/-180 | +433/-180 |

These raw XP totals include existing exclusions; P9 changes none of them.
Manifest hashes were updated. Source review covers every changed line and
all calibration capture/reset/rebaseline/restore callers; only the queue
snapshot had the identified missing-state handoff. No shared eight-component
file changes, new runtime state owner, duplicated conversion or legacy decoder.

Owned probe processes exited and build/t100-s22-p9 was cleaned after evidence
promotion. A global residue check also lists pre-existing S19/S21/S22 and
side-investigation directories; they are preserved, not claimed as this P
being globally build-clean. S22/T100 remain open awaiting owner acceptance.

Both EXEs were transactionally published and the actual destinations checked
against the fresh build object's embedded compiler date/time:

| EXE | Compiler timestamp | SHA-256 |
| --- | --- | --- |
| softpc32.exe | Dec 11 2026 13:08:08 | d516caa5654b4c76cd222756621bb22e6c202c01e83034bbd65b30503fcd9e2d |
| softpc64.exe | Dec 11 2026 13:08:13 | 6c44f01b037918f37ba458f715464736104e45664204386155bdf4df1c1fc9ff |

## P11 owner-requested snapshot migration

Owner requests converting the two named external Win95 snapshots and the
package snapshot to the current format for manual acceptance, without adding
legacy handling to production. This is an asset-only P9 follow-up; source and
test code are unchanged. Disposable build/t100-s22-p11 is limited to 2 GiB,
ten-minute jobs and sixty seconds per load; remove its scripts and copies.

Read-only debugger sampling of the existing calibrator after ordinary desktop
execution gives 90/1000/519249/548366 with firstfew=0. Use this measured tuple
as the new initial estimate in all three files; it is not a reconstruction of
missing historical calibration. The two SCP6 inputs also lack the later CPU
debug-pending field, which is explicitly initialized to zero. SCP7 already
contains that field and preserves it. Existing guest and device payload bytes
are unchanged: undo only the added fields and header/length changes and each
result is byte-for-byte identical to its original input.

| Asset | Size before | Size after | New SHA-256 |
| --- | --- | --- | --- |
| External desktop snapshot | 18975247 | 18975267 | d83a5cbb0fe14ffd4b1d717504078d53be1c1a39a9b1e42fa431e0c9bf4c019e |
| External playing-MIDI snapshot | 18979355 | 18979375 | 676022ca1fd4daa9bace6d016642533c39bbd78f12f85da6971b110b2ebbe891 |
| assets/binary/snapshot | 18700036 | 18700052 | f7a0b97a57efdaa35f9f04e2d8e50ae703e087fe229e1f5c1a8914e64866f22f |

All three candidates actually load and reach the machine's paused rendezvous
under P9 and again under the current P10 published x64 EXE. The second-run
harness initially expected the wrong message for an already-stopped machine;
correct its disposable matcher and rerun all three successfully. This is not
a new production failure. No resumed MIDI/audio acceptance is claimed by this
migration; the original paused guest state is retained for the owner's test.
After validation, check each input still matches its recorded hash, stage
beside its destination, replace and verify the final hash. The external older
EXE is replaced by the matching published P10 x64 file, SHA-256
1c6ac961a7ffd3f24d8207888916120fe4c27ba92a21c4821d73af97ca434af3.
Configuration and original guest media are not migration outputs. No legacy
reader or permanent conversion tool is installed. No new build/full-suite run
is needed for this asset-only operation; the actual load checks and document
gate are its focused verification. Owned instances exit before scratch cleanup.

## P6 video glue declaration delivery

Owner approves the four-line declaration-only correction after the read-only
audit, then selects medium delivery and explicitly requests the three delivery
tier definitions in EXECUTION.md. Baseline a4634d5e. The finite production
scope is ega_read.c's three returns and ega_writ.c's one value parameter.

The existing ev_glue.c definitions return IU32, IU32 and void respectively;
fill_word_ev_glue defines eaVal as IU16. The local declarations now agree.
Current IPT parameters expand to (), so the fill declaration correction is
source consistency, not evidence of a previously truncated WORD. This does
not strongly type every interface or demonstrate a guest runtime failure.
XP's local ega_read_dot declaration matches its definition and stays intact.

Actual source review reconstructs each file from HEAD plus precisely the four
approved substitutions and compares every byte after newline normalization;
both files retain CRLF. No body, table, header, macro, ANSI selection, snapshot,
guest or public-eight component changes. Production +4/-4, net zero; tests
unchanged. Normalized raw XP diff for ega_read.c changes from +76/-341 to
+79/-344; ega_writ.c from +43/-330 to +44/-331. Thus XP-relative incremental
diff is +4/-4 (eight added-plus-deleted lines), not a reduction. Existing
excluded bodies are untouched; the two current manifest hashes are refreshed.

The bounded same-class sweep checks all references to these four names in src
and test, the adjacent byte/word write and move declarations, and their actual
ev_glue definitions. The existing fixture declarations already use the correct
return types. No additional correction is made outside the approved four lines.
NTVDM64 has the same four source inconsistencies; its minimal suggested patch
is the same IU32/IU32/void return additions and IU8-to-IU16 value correction.
It is comparison material only: no downstream write, build or synchronization
is claimed.

Verification uses full cached builds, every unit-labelled test, every checks
gate and two integration-labelled cases per architecture: runtime_smoke and
runtime_restart_boot_smoke. The existing vga_frame_smoke unit exercises actual
glue reads; composed integrations exercise execution, boot and frame delivery.
Native audio, desktop/package and other integration cases are outside this
medium delivery, not represented as passed.

Both complete cached builds passed. Each architecture passed all 182 unit
tests, 15 checks and both named integrations on the first run: 398 test/gate
executions total, no retries or skips. Existing original-mirror warnings remain;
this is not a warning-free-build claim. A separate manual mirror-gate invocation
using a relative source root failed to locate its manifest; the absolute-root
rerun passed, as did both registered checks/xp_mirror tests. Documentation and
whitespace/diff checks pass. No runtime-fault negative control was invented for
this declaration correction.

Transactional publication and fresh-object/compiler-timestamp verification
passed against the actual assets/binary files, preserving the user INI:

| EXE | Compiler timestamp | SHA-256 |
| --- | --- | --- |
| softpc32.exe | Dec 11 2026 12:21:18 | caf3ff6b31db5c80f47219038df5751b3ff448051102e77a1d45f8927c4d3dac |
| softpc64.exe | Dec 11 2026 12:22:58 | 0e206e771f5296cc6cf74b291657c8de149b00974c075575ff79f6e298243ef6 |

Self-review confirms exactly the requested four production substitutions and
no second path or additional interface. Governance additions implement the
owner's explicit three-tier definitions; manifest and task records accompany
the repair. Only this P's finished scratch is removed; the open S22 comparison
material is preserved. Await owner acceptance; S22 and T100 remain open.

## Independent rescan after P4

Rescan baseline: SoftPC `c7bb45f0cc0f205dcf6a255fc1dcb5febec779e9`;
NTVDM64 `b54be4ae76d0792c4d03581396010a15e5d2a09a` plus compared worktree;
fixed XP unchanged. All 476 SoftPC files and 468 peers were rescanned. A final
hash pass found no changed input during this scan. NT has 165 dirty peer files;
none changes remaining tokens after removing comments, whitespace and complete
line/error directives. This is a source screening fact, not qualification of
NT's altered diagnostic locations or preprocessor behavior. NT was not built.

Current screening: 248 XP-identical text files, four identical binaries,
99 exclusion/text candidates, 16 shared-patch token matches, 30 SoftPC-only,
65 two-sided, six NT-only and eight missing-peer files. The review categories
now total 101 files. Reset moved to the shared-patch category; video.c still
has other differences. Counts in the initial baseline section below remain
historical, not current totals.

The rescan independently checked actual worker composition rather than relying
only on corresponding filenames. NT tools/build/worker/CMakeLists.txt rejects
non-MSVC or non-32-bit toolchains. source-groups.cmake takes original SOURCES
membership for CCPU, system, disks and C-VID; those lists select ntthread.c,
at_dma.c, diskbios.c, gfi_mpty.c and SEVID000.c. Compilation membership is not
proof that every guest execution reaches a function. In particular, there is
still no new NT guest reproduction in this audit.

| Rescan item | Result and correction to the prior report |
| --- | --- |
| F1/F2 | Already repaired and verified by SoftPC P4; no longer pending implementation. Their selected statements now agree with NT. P4 acceptance remains the owner's decision. |
| Full TSS ESP | Both c_intr.c versions use SET_ESP(new_sp), as do the relevant call/new-stack paths. NT commit 21c171e43 is not an outstanding SoftPC import. No broad replacement of set_current_SP is justified: other stack operations have different semantics. |
| Pointer/GDP boundaries | NT CCPU worker is explicitly x86-only; SoftPC builds native x86 and x64. This strengthens B5/E7 rather than creating a new portability patch for SoftPC. |
| EGA_ROM_END | NT uses C8000h to reserve its expanded video ROM in nt_umb.c. SoftPC retains C5000h but has no production reference to that macro; its ROM loading is a different path. Record this as an NT UMB boundary, not a missing SoftPC ROM fix. |
| cpu4gen.h declarations | Four segment setters and nine flag getters differ. SoftPC uses ISM32, matching definitions in c_reg.c; NT still declares IUH/IBOOL. Recommend NT align all 13 declarations with the definitions (+13/-13 candidate), after checking its selected headers. Equal x86 return-register width does not establish C type compatibility; no visible NT failure was reproduced. This was insufficiently explicit under E7 and is now a separate declaration-consistency item. |
| F3/F5-F13 | Current source asymmetries remain; whitespace/exclusion cleanup has not implemented them. Actual source membership is confirmed as above, but downstream execution and acceptance remain unclaimed. |
| F4 | Treat the FPH representation copy as compiler-portability cleanup. NT's admitted MSVC x86 profile is not SoftPC's GCC profile; do not infer an existing NT strict-aliasing runtime failure. |
| F14-F18 | Cursor/pixel/DMA-reset semantics still require the recorded per-feature proof. A common textual origin does not authorize copying GDP offsets, renderer ownership, host queue sentinels or NT EOI callbacks. |
| E4/E5/E6 | Trace stream initialization, explicitly narrowed IRQ sentinel and mixer arithmetic conclusions remain valid; no new repair is justified by these differences. |

No additional confirmed SoftPC production defect was established in this
rescan beyond the now-fixed F1/F2. This does not claim that all 101 residual
files are dynamically proved correct. The remaining generated video rules and
downstream feature paths retain their explicit verification requirements.
No production/test/binary changes or new runtime tests were made for this
source audit. Documentation validation and actual-diff review are the applicable
checks. The previous per-point recommendations below remain unless superseded
by this section.

## Baseline and limits

SoftPC baseline: `fe4d5d7101e77e62f916a86421333e9c05462049` (owner accepted P2).
XP baseline: `a2f6d7c93aa4f11efc51147566d5961c59a8ef89`, original XP SP1
softpc.new blobs. NTVDM64 HEAD: `21c171e43934c214d0b9ee87ef242dc6a9c3a114`,
including its compared worktree files. No NTVDM64 file was modified or built.
Its other dirty assets/Compat work is not an approved upstream delivery.

The refreshed dir-order inventory contains 476 files: 248 text and four binary
files identical to XP in both projects; 99 exclusion/text-only candidates;
15 common-patch token matches; seven NT-only, 30 SoftPC-only and 65 two-sided
review candidates; eight without a same-path NT counterpart. The last three
review categories total 102 files, not 102 bugs. These are analytical screening
categories, not acceptance of all branches. Existing excluded bodies are not
reviewed. Compound conditions, ABI mappings and macro behavior need source
review beyond the screen. The accompanying [frozen inventory](m9-t100-s22-remaining-inventory.tsv)
records compared content hashes, order and screening class.

This report distinguishes source proof, existing SoftPC regression evidence,
and verification still required. It does not report new runtime tests, new
Win98 acceptance, or completed NTVDM64 qualification. No production change is
made in this audit. P1's executed tests remain prior evidence, not fresh runs.

## Necessary runtime boundaries: preserve, do not synchronize blindly

| ID | Files / owner | Actual difference and reason | Minimal disposition |
| --- | --- | --- | --- |
| B1 | c_main.c, c_debug.c, ccpusas4.c, c_page.c, c_tlb.c, zfrsrvd.c; device sources and quick_ev.h | SoftPC captures/restores whole-machine CPU, SAS, debug, PIC/PIT/DMA, storage, serial, video and audio state. NTVDM64's host execution/context facilities are not this snapshot contract. | Retain capture/restore at the state owner; do not copy the snapshot schema to NTVDM64 or delete fields to force matching text. |
| B2 | c_main.c, ntthread.c/h | SoftPC lifecycle checkpoints return to its executor for pause/stop/restore and DEBUG trace. NTVDM64 has completed-host-instruction unwinds, host interrupt hooks and debug-context handoff. | Keep each existing entry/exit contract. Neither completion flags nor outer unwinds can be copied in isolation. F13 below supersedes the earlier unsupported TLS-cleanup recommendation. |
| B3 | c_main.c, keyba.c, ica.c | NTVDM64 atomically raises/takes CPU event bits. SoftPC's platform pending atomics deliver events on the executor; its mirror CPU bitmap is executor-owned. Keyboard-origin history and host interrupt interception are also NT-side contracts. | Do not add a second atomic bitmap/queue/history to SoftPC. Preserve its existing platform-to-executor handoff. |
| B4 | ccpusas4.c, c_bsic.c | NTVDM64 adds physical remaps, checked guest-memory leases, guest-location copies and descriptor access for its host services. SoftPC has its own contiguous machine/SAS ownership. | Keep these host-facing providers separate; do not import their API/framework to minimize textual differences. |
| B5 | insignia.h, egacpu.h, ev_glue.c, sevid/sinit, vglfunc.c | SoftPC has native-pointer-sized generated carriers and typed GDP slots; NTVDM64 retains original offset/vector binding. Width, slot byte lanes and compiler declaration rules differ. | Preserve correct native-pointer/guest-width boundaries. Normalize them only for analysis, never as a source rewrite. A constant such as 1407 versus 1404 is not independently a transferable bug fix. |
| B6 | nt_graph.c, nt_cga.c, nt_ega.c, nt_vga.c, nt_keycd.c | SoftPC publishes owned dynamic frames; NTVDM64 retains console/native publication and keyboard provenance paths. | Preserve allocation, stride, ownership and publication checks. Share hardware-address fixes only after removing the host-buffer assumptions from their test oracle. |
| B7 | nt_sb*, nt_sound.c, ppi.c | SoftPC uses Lib PCM/MIDI, executor service, pause/snapshot reconstruction and failure returns; NTVDM64 includes native driver/thread/service paths and different quick-event failure handles. | Do not copy thread code, return types or event-handle sentinels between projects. Protocol parsing and DMA arithmetic need separate review from host lifetime. |
| B8 | ica.c ICW1 / EOI cancellation | NTVDM64 cancels prior IRR/ISR device waits through count=-1 hooks. SoftPC's actual AutoInitEoiHook ignores negative counts; it has no corresponding NT timer waiter. | Do not transplant cancellation/locking merely because files match. Require a real SoftPC device waiter before changing this contract. |
| B9 | quick-event calibration | Both count executed work and use host time, but SoftPC restored its non-NT XP queue calibration; NTVDM64 exposes its own calibration provider through C-VID bindings. | Agree on units and reset/pause semantics; do not unify the surrounding queue or host service. No same-path quick_ev.c counterpart exists in the overlap inventory. |

## Shared defect repairs: current asymmetry and proposed receiver

All paths below are relative to softpc.new. A proposed NTVDM64 receiver must
confirm its selected build and use its own tests; SoftPC results do not prove
NTVDM64 runs the affected path.

| ID | Point and concrete failure | Current state / evidence | Smallest unification |
| --- | --- | --- | --- |
| F1 | bios/reset.c, BLOCK_MOVE and JMP_DWORD_NOICA: saved return IP is adjusted by HOST_BOP_IP_FUDGE=-2 | SoftPC excludes only CPU_30_STYLE; CPU_40 uses CCPU BOP dispatch, which already updates IP before calling BIOS and cancels cached host IP afterward. NTVDM64 excludes both CPU styles. A stored 1234h would become 1232h on SoftPC's selected branch. This is source proof, not a newly executed reset regression. | SoftPC: change the two conditions to exclude CPU_40_STYLE too (+2/-2 body lines). Verify both shutdown routes with real reset/BOP and exact CS:IP/SP assertions before merging. Do not change the global fudge for unrelated CPU families. |
| F2 | video/video.c, sensible_text_scroll_down: source below get_screen_base skips assignment to screen_updated, then uses it | NTVDM64 initializes FALSE; SoftPC still has an uninitialized local. The guarded assignment and two later reads are directly visible. No new guest reproduction performed. | SoftPC: initialize the existing local to FALSE (+1/-1). Use the real BIOS scroll entry with logical/physical base mismatch and confirm memory fallback; retain normal accelerated case. |
| F3 | ccpu386/ccpusas4.c, phyR: memory-end validation | SoftPC uses addr >= length or size > length-addr. NTVDM64 retains addr+size+1 >= length, rejecting valid trailing reads and permitting arithmetic wrap in the check. | NT: reuse the one subtraction-based predicate. Verify last valid byte/word/dword and out-of-range inputs; do not import guest-memory leases. |
| F4 | ccpu386/fpu.c, CVTFPHI64 | SoftPC copies representation into FPHOST with memcpy; NT aliases FPH through an incompatible structure pointer. The numerical conversion is otherwise the same. | NT: adopt only the representation copy if its optimizer/aliasing contract requires it. This is portability, not proof of a visible NT x87 crash. |
| F5 | cvidc/sevid000.c, mode 0/1 CHAIN2 DWORD reads | SoftPC reads the second word at +2 and explicitly combines high/low words; current NT counterpart still has +4 and does not combine the second result correctly. SoftPC chain2_rule_smoke directly asserts DWORD values. | NT: apply the same two function-body fixes, excluding GDP adapter changes. Four bytes 11 22 33 44 must yield 44332211h. Historical sibling claims do not override the current file contents. |
| F6 | cvidc/sevid000.c, mode 0/1 unchained DWORD reads | SoftPC uses the next word's guest offset +2; NT still uses +8. Existing SoftPC test includes independent byte expectations at multiple addresses. | NT: change only the two second-read offsets after verifying its word-reader address units. |
| F7 | video/egwrtm12.c, ega_mode2_chn_b_write | SoftPC tests plane 2 enable with bit 4; NT tests bit 8 before writing plane 2. | NT: one literal replacement, verify plane-2-only and plane-3-only masks using actual controller/write path. |
| F8 | disks/diskbios.c, read_dasd | SoftPC returns a 32-bit sector count in CX:DX using /65536 and %65536. NT uses /256, %256 and UCHAR casts. For 12345678h sectors these yield 0056:0078 rather than 1234:5678. | NT: adopt the two assignments. SoftPC device_contract_smoke already exercises capacity and missing-drive dispatch. |
| F9 | system/rom.c, do_search_for_roms | NT casts the option-ROM segment to UCHAR; C000h becomes 00h. SoftPC removed the truncation. | NT: remove this cast only. Existing SoftPC fixture executes a ROM which records CS, rather than only checking a helper's arithmetic. |
| F10 | system/at_dma.c address/count reads | NT compares I/O port numbers directly to SbDmaChannel. SoftPC converts address/count register ports to channel index. | NT: adopt the two index expressions, check channel 0-3 and the byte flip-flop. Do not import snapshot accessors. |
| F11 | system/at_dma.c decrement boundary and copy units | SoftPC includes offset zero in the first descending span and copies one controller transfer unit at a time. NT excludes the last unit and its old from-memory loop advances source while decrementing destination; 16-bit byte order is also not represented by the old byte loop. | NT: adopt offset+1 split and size-aware descending copies as one coherent change. Existing SoftPC device tests cover both controllers, both directions, wrap, ROM behavior and transfer widths. |
| F12 | disks/gfi_mpty.c, SENSE DRIVE STATUS | SoftPC returns selected unit/head and SUCCESS for an absent drive; NT counterpart does not. This reports controller status, not successful media I/O. | NT: three assignments only if this empty-drive provider is selected; test all drive/head combinations and no-media flags. SoftPC's prior Win98 diagnosis is not a new NT reproduction. |
| F13 | ccpu386/ntthread.c exit and error returns | Superseded by S23 P2: no production consumer requires TLS clearing or post-destruction depth access. SoftPC restores the fixed XP exit function. Typed null returns remain a separate compiler correction. | Do not import TLS clearing, repeated-close semantics or related tests into NTVDM64. Review pointer-valued error returns independently; retain NT thread exit ownership. |
| F14 | video/vga_prts.c cursor | SoftPC uses inclusive end (+1), honors disable/start-out-of-range, and hides VGA end<start. NT keeps exclusive height and old end==0/full-tail and wrap interpretation. | Align VGA hardware semantics and test start==end, end==0, disable, end<start. Do not flatten distinct EGA behavior or import shared-library cursor state. SoftPC verify_cursor_metadata is the existing consumer check. |
| F15 | video/vga_prts.c underline and pan changes | SoftPC requests refresh when underline scanline, pel-panning or pan-reset mode changes; NT lacks those invalidations. A register-only change need not modify VRAM. | NT: carry over only changed-state invalidation plus its necessary renderer data flow. Existing SoftPC panning refresh/pixel tests provide the portable cases. |
| F16 | gfx_updt.c / nt_ega.c / nt_vga.c / nt_munge.c | SoftPC fixes odd pitch/start alignment, V7 dirty coverage, wrap/split rendering, pan neighbours, and source-span clipping. NT retains quarter-stride/sentinel assumptions and several fixed-size rendering limits. | This is a coherent pixel/dirty contract, not a two-line patch. Preserve SoftPC; port one tested feature at a time on NT with raw VRAM-to-pixel oracles. Do not replace NT publication or copy the whole file. |
| F17 | CHAIN2/CHAIN4 C-VID byte lanes, fills and dirty marking | sevid000/001/004/016-020/024/025 and ev_glue differ in logical offsets, latch lanes, mask width and dirty spans; SoftPC CHAIN4 compare masks use all 32 bits, NT uses 0xff. Some literal offsets encode different GDP representations. | Unify the guest-visible byte/plane result with chain2_rule_smoke and vga_frame_smoke-style tests first. Transfer expressions through each GDP mapping; never copy numeric offsets independently. Full per-rule NT dynamic equivalence is still unverified. |
| F18 | device reinitialization and canceled IRQ | SoftPC mouse_init resets device fields; timer_post drives gate 2 low; ppi_init resets gate history; SWPIC_clear_int withdraws a stale CPU assertion when appropriate. NT differs in all four locations. | Separate repeated standalone reset requirements from common controller correctness. Port only a failed hardware-contract case, not SoftPC's snapshot/lifecycle machinery. No new NT runtime failure is claimed. |

## Same fix or non-issue: avoid artificial extra repair

| ID | Point | Finding / minimal direction |
| --- | --- | --- |
| E1 | c_oprnd.h, c_debug.c/h, c_tsksw.c, mov.c, ega_vide.c | P1 aligned x87 widths/page spans, signed bit addressing, sticky DR6/pending separation, CR0.WP flush and virtual CRTC reads. Remaining snapshot/context edges and explanatory text do not mean these bugs remain unfixed. |
| E2 | c_main.c conditional transfer macro | Both separate sequential EIP from taken branch targets. SoftPC passes handler and operand; NT uses ops[0] internally and expands LOOP address-size selection at the caller. This is the same fix written differently. Prefer the smaller explicit SoftPC call shape if agreeing on common spelling; no new counter or execution path. |
| E3 | c_debug.c pending assignment; v7_ports.c boolean ordering | Assignment order for independent pending/DR6 fields and pure getter order differ. No demonstrated semantic defect. Restore common XP-near placement rather than inventing additional logic. |
| E4 | c_xcptn.c trace_file guard | NT adds a guard; SoftPC machine initialization explicitly sets trace_file=stderr before c_cpu_init. The nullable definition alone does not prove a normal SoftPC crash. No import recommended for the supported machine path. |
| E5 | c_main.c/zfrsrvd.c IRQ sentinel | SoftPC checks narrowed IU16 against (IU16)-1; NT checks IS32 against -1 before narrowing. Both distinguish valid 0..255 from refusal. P1 tested rejection, zero and 255. Keep existing SoftPC form; host_hwint_hook remains an NT boundary. |
| E6 | nt_sbmxr.c zero gain | The two expressions look different, but current unsigned 32-bit arithmetic followed by IU16 conversion gives the same zero output when either channel gain is zero. Existing exhaustive SoftPC mixer coverage passes. Do not call this a missing correctness patch. |
| E7 | com.c intptr_t, timeval.h time_t, vglfunc.c prototypes | SoftPC's native pointer/time width and compiler-correct declarations must remain. A 32-bit-only consumer need not acquire these changes merely for visual identity. Any shared portability change must include its declaration/caller ABI. |

## Recommended next delivery

Update: owner approved F1/F2 as S22 P4. The three-line repair and same-fixture
x86/x64 negative/positive controls are recorded in the
[P4 delivery](m9-t100-s22-p4-reset-scroll.md). F1 excludes CPU_40 only from
the legacy IP compensation, not from the product's enabled CPU implementation.
The original source-only findings below remain the audit-time record.

First verify F1/F2 using existing reset/video fixtures. If their negative
controls fail and the minimal changes pass, SoftPC production changes are
only two reset conditions and one initializer: approximately +3/-3, before
necessary diagnostic line control. Tests should extend current fixtures,
not add a second BIOS implementation. No snapshot or public-eight ABI change
is required. These are candidates, not silently approved source edits.

Send F3/F5-F12/F14-F15 and only F13's typed-return correction as independent review
items, preserving this report's build/reproduction limitations. F4 is compiler
portability; F16/F17 require feature-level pixel/plane comparison before a
larger import. B1-B9 remain intentionally different. F18 must be split by
actual reset/IRQ ownership. Do not turn this source audit into blanket
permission to import SoftPC's full video/audio/lifecycle implementation.

The 102-file review universe is accounted for by the frozen screening ledger,
but this report does not mark every residual generated-rule expression or
every compound conditional dynamically qualified. Remaining proof obligations
are named above, rather than being classified as necessary merely by default.
