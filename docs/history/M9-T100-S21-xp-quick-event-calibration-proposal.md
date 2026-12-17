# XP Quick-Event Calibration Research

Owner request: "好，准入S21，调研如何恢复我们softpc的xp校准".
[CURRENT](../states/CURRENT.md) owns T100 S21 admission and status. This proposal
records research and the owner-authorized implementation goal, "调研设计和实现
恢复 XP SoftPC 原有校准". It does not authorize an unrelated timing policy. S19 remains
unclosed; S20 P1 at 27146290 is owner-accepted and closed.

## Objective and boundaries

Determine whether the existing XP quick_ev.c calibration can be restored for
the current CCPU without importing qevnt.c, replacing the queue, adding a timer
or state machine, or hiding a fixed-ratio heuristic behind a correctness claim.
Preserve original device semantics, one executor and current snapshot safety.
The original guest is not modified. Win98 experiments use only the verified
floppy-disabled disposable paired checkpoint; do not re-enable HSFLOP.

Fixed XP reference: a2f6d7c93aa4f11efc51147566d5961c59a8ef89.
NTVDM64 is read-only comparison material (inspected HEAD 5ffdef881); its runtime,
builds and tests are not SoftPC acceptance dependencies. The existing mirror
and independent S20 optimization remain unchanged during research.

## Starting evidence and corrections

- Fixed XP quick_ev.c explicitly disables calibration under CCPU. The current
  host heartbeat calls the recalibrator, but that disabled path returns early.
- Compat host_get_q_calib_val and host_get_jump_restart both return one. Merely
  removing the disable statement does not supply actual execution samples.
- CCPU already decrements the quick-event heartbeat at its execution points.
  NTVDM64 adds a separate accumulated calibration count at these points; its
  qevnt.c uses a different queue/calibration implementation.
- The instruction-event name is not proof of an exact retired-instruction
  contract. Both historical paths interpret it through a time estimate. S19's
  1000-to-100 observation proves a fixed conversion difference, not by itself
  a defect. Its identity candidate remains a diagnostic control, not an
  approved production repair.
- S19's IRQ recursion and near-stage save/reload evidence is retained in its
  [investigation](../history/M9-T100-S19-desktop-startup-investigation-proposal.md). Those runs predate S20's changes;
  do not claim they qualify the newer baseline or dynamic calibration.
- Rechecking reset.c finds soft_reset set to one during BIOS initialization.
  Therefore the recalibrator's !soft_reset guard does not prove the user must
  perform a second/warm boot. Trace the actual initialization order before
  proposing removal of that guard.
- AVERAGED is excluded in the selected quick_ev path. Existing history-buffer
  code does not establish that smoothing is active. Arithmetic and sampling
  stability need explicit examination before enabling the path.

## Finite research ledger

| ID | Question and boundary | Current disposition | Required proof |
| --- | --- | --- | --- |
| C1 | Counter unit, execution points and read/reset ownership | Source tracing started | CCPU/SPC386/SPC486 paths, REP/HLT and no concurrent lost increments |
| C2 | Cold boot, reset and calibration startup | soft_reset assumption corrected | Ordered calls, FIRSTFEW initialization and real sample establishment |
| C3 | Sampling arithmetic and time conversion | Open | Zero samples, multiplication width, wrap, positive ratios and inverse conversion behavior |
| C4 | Pause/resume, state-read, restore, HLT and host stalls | Open | Define sample invalidation/rebaseline using existing lifecycle; no paused-time speed pollution |
| C5 | Queue/event ownership and consumers | Known keyboard/floppy/disk/timer/EOI consumers | Inventory actual paths; remaining delay and event ordering across ratio changes |
| C6 | Controlled candidate comparison | No dynamic candidate yet | Current baseline versus identity control versus original-calibrator wiring, x86/x64 and both supported CPU unit variants |
| C7 | Minimal design and mirror accounting | Preliminary ranges only | Concrete source diff against current and pinned XP, retained state justification, tests and remaining limits |

A ledger item is complete only with source or measured evidence appropriate to
its claim. A failed candidate is a recorded rejection, not a reason to silently
expand the algorithm. All seven need disposition before claiming research
complete; implementation requires the controlled evidence below and full
product qualification before delivery and owner acceptance.

## Proposed investigation order

1. Freeze the current production/build identities and enumerate actual callers.
2. Trace original startup and lifecycle behavior; identify the minimum missing
   counter and host wiring before considering changes to the algorithm.
3. Build task-local fixtures for count/time samples and queue behavior. Exercise
   initialization, stable rate, changing rate, zero/idle intervals and arithmetic
   limits with controlled inputs, not fixed sleeps as correctness evidence.
4. Only if those checks support the candidate, run bounded driver-disabled
   Win98 replay with IRQ nesting and elapsed-time evidence. Reuse the existing
   valid checkpoint rather than creating evidence from an already failed guest.
5. Present the exact candidate diff and any independently necessary adaptation.
   Do not approve the candidate solely because it reaches one desktop stage.

## Preliminary change envelope (not a patch promise)

Likely mirror owners are c_main.c (actual calibration count/provider) and
quick_ev.c (enable and, if proved necessary, calibration adaptation). Both
already have recorded mirror differences. Compat owns host counter/time access;
Machine owns lifecycle transitions. No public shared component change is
currently justified. Earlier +10..20/-2..5 experimental and +30..60/-10..25
qualified estimates are only rough planning ranges, not measured XP deltas or
an authorization to grow the patch to those sizes. Replace them with a concrete
count after a viable candidate exists. Do not weaken checks to meet a line budget.

## Delivery

Return a research report explaining original behavior, missing connections,
recommended single path, actual experiments, mirror and autonomous-code diff,
necessary test changes and unverified boundaries. No release, guest change,
task closure follows from research alone. The extended owner goal authorizes
implementation within CURRENT's scope, followed by dual publication and full tests.

## Initial controlled algorithm experiments

S20 was owner-closed and S21 admitted at 391a436b. The current production code
and releases remain unchanged by this research. The first fixture links the
actual cached quick_ev production object and overrides only existing host
sample callbacks at link time. It sets the existing disable flag false after
queue initialization, supplies 50,000-microsecond intervals and accumulated
execution counts, and invokes the original recalibrator and conversion. No
replacement queue or recalibration algorithm is involved.

Both x86 and x64 independently reproduce:

| Input | Observed result | Interpretation |
| --- | --- | --- |
| 50,000 counts per 50,000 us, restart scale 1 | 0xC0000094 at sample 33 | The initial integer ratio becomes zero; later conversion divides by zero |
| 500,000 counts per 50,000 us, restart scale 1 | 0xC0000094 at sample 33 | Sub-microsecond execution-unit cost cannot be represented at this scale |
| Zero counts, restart scale 1000 | 0xC0000094 at sample 33 | Initial calibration divides by the zero execution sample |
| 500,000 counts per 50,000 us, restart scale 1000 | Runs, but 1000-us conversion yields 1753 | A separate 32-bit intermediate overflow corrupts the conversion |

Finite debugger reads of the scaled x64 fixture establish usecPerIJC=96,
jumpRestart=1000, real_q_rate=500000 and ideal_q_rate=520833. Conversion first
computes 10416, then multiplies by 500000: 5,208,000,000 wraps to 913,032,704.
The resulting quotient is 1753; using the same operands with a wide intermediate
gives 9999. This establishes an arithmetic defect under those controlled inputs,
not a measured production calibration rate. The initial sample also includes
counts preceding its first timestamp; the sample boundary needs explicit
alignment, not an assumption based only on the returned ratio.

An additional x64 controlled two-second host-time gap at sample 50 leaves
500,000 execution counts unconsumed while updating previous_tstamp. Sample 51
then consumes two intervals' counts against one interval's elapsed time; its
conversion doubles from 1753 to 3506 before returning to 1753 at sample 52.
The source's long-gap rejection returns before host_get_q_calib_val, matching
the observed callback read count. This experiment does not claim the values
1753/3506 are correct timings; the overflow defect is independently retained.

These are isolated original-function experiments, not guest or integration
passes. No desktop, original guest image, mirror file or public component was
modified. Two fixture-development mistakes (private-symbol linkage and a local
include-search-order issue in earlier S19 tooling) are not product failures.

## Consequences for the candidate

- Supplying a real counter and enabling calibration alone is rejected.
- Specify the host sample scale and use wide intermediate arithmetic where
  measured values exceed 32 bits; do not pretend the host is permanently slow.
- Initial zero/no-activity samples must retain a usable prior/default ratio,
  not enter division. Counter and timestamp windows must start/end together.
- Existing runtime-heartbeat/clock ownership is the place to investigate
  rebaselining across pause, state-read and restore. No new polling thread or
  global recovery state machine is justified.
- Retain the original queue and distinguish sampled host calibration state
  from serialized guest/device state. Whether pending CPU countdowns require
  rescaling on a changed ratio remains an open ledger item.
- The preliminary mirror ranges are not yet validated. Arithmetic and lifecycle
  findings must be reflected in a concrete candidate before giving a binding
  diff estimate or recommending production approval.

Research remains active. C1-C7 are not all complete, and this report does not
claim the original algorithm can be restored without necessary adaptations.

## Controlled candidate: periodic, pending-event and restore boundaries

After the owner resumed S21, both architectures compiled the isolated candidate
against their existing machine archives. The fixture now supplies 230 samples,
covering the original FIRSTFEW=33 startup and IJCPERIOD=91 periodic updates.
This is a task-local candidate, not a production change or guest acceptance.

- Wide arithmetic and aligned initial samples give 10000 execution units per
  1000 microseconds at 500000 units per 50000 microseconds. Idle and unscaled
  inputs no longer divide by zero in either architecture.
- A two-second gap at sample 124 exposes an ordering defect in the first
  candidate: the periodic baseline updates before the gap is rejected, changing
  10000 to 6896 for one sample. Moving the existing periodic update after the
  elapsed-time checks removes that result. Gaps at samples 50, 123, 124 and 125
  are exercised independently. Ordinary integer truncation can produce 9999;
  that is not represented as exact real-time scheduling.
- An actual queued event starts with a 1000-microsecond remainder. Doubling the
  supplied execution rate changes its CPU count from 10000 to 20000 while its
  converted remainder stays 1000. The candidate rescales only when the existing
  calibration coefficients change; it does not traverse or replace the queue.
- Rebaselining after a synthetic 2000000000-microsecond pause retains the
  current usable ratio during the new sampling window. The initial candidate
  incorrectly combined the new baseline with the old fine correction (40000
  instead of 20000); clearing that correction when establishing the new
  baseline yields 20000 on samples 132, 133 and 134 on both architectures.
- The actual queue capture/restore functions expose a snapshot dependency:
  saving the old raw count 20000 and restoring under the startup conversion
  changes a 1000-microsecond remainder to 200000. The isolated candidate saves
  the time-domain remainder and converts it on restore; the same fixture then
  reports 1000 before and after restore on x86 and x64.

The last item requires a clearly named time-domain field and a new snapshot
format identifier if adopted. No compatibility reader, format mutation of
existing assets, or claim that old snapshots remain valid has been made.
Counter wiring to the actual CCPU, lifecycle call placement, permanent assertion
coverage, bounded guest replay, full qualification and publication remain open.
These observations narrow C3-C5; they do not complete C1-C7.

## Implementation in qualification

The integrated worktree now enables the existing CCPU calibration path. One
CCPU-owned counter increments at the two existing QUICK_EVENT_TICK execution
sites; the original host sample callback reads and clears it. The host scale
is 1000, allowing sub-microsecond sample costs without another timing source.
The existing executor-owned clock-start path restarts the sampling window;
the timer callback still only posts work and does not touch CPU state.

The queue archive now names its countdown field quick_delay_us, and SCP6
identifies its changed wire meaning. No legacy reader or original asset
conversion has been added. The shared eight trees are unchanged.

Initial integration rejected an unnecessary include of the whole Compat CPU
ABI header because it conflicts with original declarations already included
by platform.c. The host adapter now declares only its one counter provider.
Tests were updated for the enabled default and SCP6 marker; startup conversion
remains the original fallback until a real sample establishes the ratio.

Both architectures pass the source-local calibration/queue fixture, actual
checkpoint round trips and the SPC386 CPU profile with real counter read/reset
assertions. The full build also compiles the SPC486 assertion. Full background
qualification is in progress, not yet a pass. A first orchestration attempt
selected the old Makefiles test preset and found no tests; it is explicitly
excluded from results. The corrected invocation names the stable Ninja tree,
excludes desktop/native-audio labels and treats zero tests as failure.

Publication, native integration, driver-disabled guest replay, final source
review, permanent dynamic-ratio archive coverage and commit/push remain open.

## Integrated qualification and owner-added cleanup

The earlier research and in-qualification sections record intermediate states;
this section supersedes their open implementation status. The retained path is
the original quick-event queue and calibration algorithm, supplied by the
existing executor heartbeat and a CCPU-owned read/reset sample counter. No
NTVDM queue, second clock thread, polling loop or recovery state machine is
introduced. The necessary mirror changes are explicitly admitted by S21.

| Ledger | Final evidence and boundary |
| --- | --- |
| C1 | Actual SPC386 and SPC486 instruction fixtures assert nonzero samples and read/reset; both widths compile and execute. Counter mutation and collection belong to the executor. The existing REP tick site is also wired. This is not exhaustive instruction coverage. |
| C2 | Initialization resets the original ratio startup window; real guest reads establish a non-default ratio. Reset and snapshot/boot fixtures pass. |
| C3 | Real source-local algorithm tests cover zero samples, positive minimum, wide products, saturation and 230 samples through startup and periodic updates. Original controlled candidates reproduce division/overflow failures. No arbitrary-rate accuracy guarantee is made. |
| C4 | Existing clock start rebaselines samples without discarding a usable ratio. Controlled long gaps and resume clear mismatched sample windows; ordinary checkpoint/lifecycle regressions cover state-read and restart. Host timing remains sampled, not a real-time deadline guarantee. |
| C5 | Actual queue capture/restore and speed doubling preserve a 1000-us pending remainder. Negative controls omitting rescaling or storing raw count fail on both widths. Event queue and callback ownership remain unchanged. |
| C6 | Full background tests pass 196/196 per width; native audio, desktop and package cases pass 8/8 per width. Both CPU variants are covered by unit tests; product remains SPC486. |
| C7 | Actual implementation and fixed-XP comparison reviewed; remaining Win98 faults and snapshot compatibility boundary are explicit below. |

Production changes before optional header retirement are +112/-53 (net +59);
three existing test files are +107/-3 (net +104), measured by git diff --numstat
against e69d5e8d. The three changed mirror bodies increase fixed-XP normalized
added lines by 99 and deleted lines by 44, a 143 changed-line increase, not a
net source increase. CCPU supplies the count; quick_ev owns arithmetic, sample
window alignment and pending-count rescaling; Compat owns clock-start wiring.
The archive stores time rather than a host-dependent execution count. These
changes each have a distinct measured dependency; enabling calibration alone
was rejected by the original-algorithm negative controls.

SCP6 intentionally changes the pending-event field meaning to microseconds.
There is no legacy reader and original user snapshots/media/configuration are
untouched. Only a specifically pinned task-owned identity-conversion checkpoint
was adapted for replay; this is not a general old-format migration claim.

The driver-disabled guest replay progressed through sound schemes, WordPad and
CD Player personal settings during a bounded three-minute run. Runtime reads
showed firstfew=0, usecPerIJC=91, jumpRestart=1000, real_q_rate=502431 and
ideal_q_rate=550637. A newly saved SCP6 checkpoint loaded in a new process,
resumed and paused successfully; its newly measured coefficients were 81,
1000, 928426 and 790259. It reached a desktop with taskbar/icons, but Welcome
displayed an application error. This is not complete Win98 acceptance, nor
proof that the dialog has the same cause as an earlier PIT fault. S19 remains
open. Both owned replay processes exited and released their disk handles.

Initial failed integration attempts were corrected: an unnecessary broad CPU
ABI include, stale snapshot/default assertions, the manifest newline hashing
method and a forbidden direct mirror-to-Lib include. The final code uses the
standard uint64_t type. A wrong test preset found zero tests and is excluded
from evidence; final invocations require tests to exist. Existing mirrored
macro-redefinition warnings are not represented as a warning-free build.

Owner additionally includes concurrent cleanup and S19 notes in this delivery.
Retired base/ccpu386/evidfunc.h and base/inc/j_c_lang.h total 761 source lines;
the retained C-VID equivalents continue serving production. The chain2 rule
fixture formerly selected the inc copy of j_c_lang.h, so deletion does affect
its include resolution. Comparison finds identical active definitions, differing
only in historical SccsID text; dual-width rebuilding and full background
regression are repeated after deletion. No include-site patch is needed.
The manifest removes exactly these two rows and changes 478 to 476. Whole-file
retirement is reported separately, not as 761 fewer retained-file XP diff lines.
Combined production accounting is +112/-814 (net -702). The S19 notes are
historical experimental evidence, not an additional production patch or closure.

## Final delivery evidence

After incorporating the header retirements, both full cached builds pass.
Background results are x64 196/196 in 135.68 seconds and x86 196/196 in
84.96 seconds. The exact final candidates then pass native qualification:
x64 8/8 in 15.55 seconds, x86 8/8 in 14.68 seconds. Total: 408/408 distinct
registered cases, no final skips or retries. Ninja dependency records now
select only the retained C-VID headers on both widths. Publication uses the
repository transaction and verifies candidate/deployed SHA-256 equality; no
build follows those final native tests. Fresh compiler literals are checked
in each published EXE.

| Artifact | SHA-256 | Compiler timestamp |
| --- | --- | --- |
| softpc32.exe | c3b5effe70c0d4e1491b614be3bdd3da2fcb2b9696becdaa15cedde67fd5e95d | Dec 11 2026 09:53:23 |
| softpc64.exe | 8a8c9ad05a2868af23f11d0ed68a25aab0f495f15024d873a15c6ecbacea7f31 | Dec 11 2026 09:51:01 |

Executor self-review and coordinator actual-diff review cover all changed
production/test files, the full manifest delta, both header deletions and the
owner-added S19 notes. No blocking discrepancy remains in this bounded S21
delivery. The source-relative addition is not hidden by the larger unused-file
deletion. Shared eight trees, original guest media and user INI are unchanged.
The standalone S19 Welcome/Win98 instability remains an explicit limitation;
S21 awaits owner acceptance and does not close S19 or T100.
