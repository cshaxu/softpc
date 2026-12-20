# M9 T106 S45 Sound Blaster startup and pause

## Closure

Owner accepted P5 and closed S45. T106 remains open with no active step.
P1 8f4c8b89 and P2 c82a118b identified and compared scheduling fixes.
P3 869f7ab3 adopted consumption-based completion. P4 8dd63a17 and
P5 34268e52 established and implemented bounded pause. The final delivery
passed 232/232. Shared components are frozen again.

Git diff --numstat from 97f011ae to 34268e52 under src and test, excluding
MANIFEST.sha256, gives 10 production files +82/-46 (net +36) and eight
test files +113/-26 (net +87). The DSP retains DMA ownership and the
existing PCM worker owns the output boundary. P3 added one effective XP
site and five lines. P5 kept the total at 654 sites and 4103 lines.

## Admitted packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved P1 investigation, P2 comparison and P3 implementation of F with full delivery, P4 research and P5 implementation of E with full delivery. |
| Objective | Keep Win95 and Me startup PCM continuous and preserve DMA and IRQ semantics. |
| Non-goals | No guest edits, global timer policy changes, changes outside Lib PCM in shared code or snapshot format changes. |
| Reference Baseline | 97f011ae, S44 release. P1 evidence at 8f4c8b89, P2 at c82a118b. |
| Candidate Proposal | [Startup audio](#startup-audio) |
| Files And ABI Surface | P5 thaws only Lib PCM and its tests. Machine, Compat and DspSetRunning adapt. Main owns build/t106-s45 for disposable probes, 2 GiB, stop stalled trials after 120 s. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [documentation](../rules/DOCUMENT.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md). |
| Verification | Repeat overlay cold boots with PCM and native timing probes, replay Win95 boot and navigation, check device contracts. Check documentation and residue. P3 ran global full delivery with both CPU profiles. P5 adds permanent regressions and repeats global full delivery. |
| Expected Markers | Playback cadence, discontinuities and ownership evidence. |
| Asset Needs | Existing Windows Me and Win95 disks via overlay, read-only Win95 snapshot. |
| Reporting Requirements | Reproduction, measurements, limitations and recommendations, including projected XP changes. |
| Stop Conditions | Stop on altered media, incorrect PCM or IRQ counts, failed gates or unexpected mirror growth. |
| Exit Criteria | Verify no XP growth, historical playback, full qualification and remote identity. Await owner review. |
| Original Owner Request | 准入S45，调研：winme启动开机音乐有明显卡顿。好，批准S45追加P2，采用多agent并行预研基于真实PCM消费进度的DMA完成调度方案，先隔离实测，重新验证Win95/winMe历史问题，给我完整的方案对比、镜像diff规模和修复建议，暂不修改生产代码。非常好！那就采用方案F好了，老规矩，做完跑一次大五件套。好，批准S45追加P4，采用多agent并行预研将音频推进统一绑定到虚拟时间推进的方案，先隔离实测，重新验证Win95和WinMe历史问题，给我完整的方案对比、镜像diff规模和修复建议，暂不修改生产代码。好，批准S45追加P5，正式实施方案E，公共Lib PCM仅限本次整改解冻。保持架构统一、代码极简、圈复杂度最低，XP镜像diff零增长，补齐永久回归测试，重新验证Win95和WinMe历史问题，老规矩大五件套。 |
| Similar-Issue Sweep | Compare first and subsequent buffers, guest and endpoint delays. |

## Startup audio

Compare cold boots on the installed overlay configuration. Correlate guest DMA blocks,
completion timing, queued audio and native endpoint padding before proposing any change.
Keep all probes and captures disposable. Check ordinary playback and repeatability.

## Cold boot evidence

Reused the S44 release object graph and flags. Relinked disposable probes with
copies of nt_sbdsp.c and the Win32 PCM worker, leaving product files untouched.
Used the installed 48 MiB console configuration, Windows Me 1 GB disk via
overlay, and the package fixture's console input method to issue start.
A redirected stdin attempt produced no playback and was excluded. Counted
frames and sampled the performance counter at native submissions, including
the padding queried before the write. Excluded initial empty padding. In the
two detailed repeats also recorded the PCM input to the renderer, completion
arming, callback entry after the progress query and auto-init EOI service.

| Run | Completion request | Completed blocks | Empty refills | Longest estimated gap | Last native write after final callback |
| --- | --- | --- | --- | --- | --- |
| Initial | Normal | 89 | 4 | 42.7 ms | 79.1 ms |
| Repeat 1 | 63 ms | 89 | 20 | 44.9 ms | 37.5 ms |
| Repeat 2 | 63 ms | 89 | 25 | 33.0 ms | 33.7 ms |
| Diagnostic only | 31.5 ms | 91 | 0 | None observed | 187.6 ms |

Normal runs submitted 122464 mono frames at 22050 Hz. Both detailed repeats
had identical pre-gain PCM and non-silent opening blocks. For a refill with
zero padding, subtract the preceding write's padding and accepted frames
divided by the sample rate from the elapsed time between writes. These are
estimates subject to endpoint update granularity and probe overhead. No analog
or loopback recording was taken. Empty padding alone need not be audible.

All 45 detailed empty refills followed exact 1376-frame boundaries and
were within 0.26 ms of auto-init EOI service. The first five scheduled
completions took 86.94, 99.44, 97.93, 97.07, 75.57 ms and 71.71, 90.31,
85.36, 82.69, 70.01 ms respectively. The callback to EOI medians were
0.051 and 0.049 ms, maxima under 0.45 ms. Empty refills ended at 2.68
and 3.00 seconds. Later blocks continued without empty refills.

## Interpretation and next experiment

DspArmCompletion schedules a whole block after enqueue. DspScheduleCompletion
rounds 62.40 ms to 63 ms. The quick event queue converts time to calibrated
CPU work. Real playback drains independently. DspCompleteBlock raises the
IRQ, then AutoInitEoiHook invokes DmaDataToDsp for the next block. With no
lead, late dispatch leaves the renderer dry. Exact causes of individual
dispatch delays within the CPU and host workloads remain unpartitioned.

Halving the delay only in the disposable probe eliminated empty refills but
changed the PCM from zero-based frame 2753 and produced 126177 frames.
Estimated drain after the last completion rose from about 54-55 ms to
208 ms including final padding. Reject this timing shortcut.

Evaluate pacing auto-init completion on the executor with existing accepted
and consumed frame counters and wake notifications. Bound lead in frames,
respect DMA ownership and never raise guest interrupts from the audio worker.
Verify wake frequency, progress accounting across blocks, lack of duplicate
completion and excessive buffering before selecting a design. Keep single
DMA, pause, reset, snapshot and IRQ ordering under regression, including
Windows 95 and both CPU profiles. No implementation or full regression in
this investigation.

## P2 isolated scheduling comparison

The owner approved parallel experiments only. The comparison covers the S44
product at 8f4c8b89 with P1 instruments, six auto-init variants, Win95 S25
and S28 replays and the focused test matrix below. All variants replaced only
the DSP object in private links. For the Me trials the renderer and DSP also
carried the same observation probes. A console sender failed before starting
one baseline guest. Discarded that attempt and corrected the disposable sender.

### Playback and costs

The worker reads WASAPI padding after submissions and on progress wakes.
Consumed frames are submitted frames less padding, clamped at zero. This
measures endpoint consumption, not sound at the speakers. The existing
notification wakes the executor. SbService calls DspServiceTransfer there.
Use accepted minus consumed for the whole stream. DspPendingSamples alone
caps the result at the current block and can hide earlier backlog.

| Variant | Auto completion criterion | Empty refills | Final callback count | PCM frames | Original tests passed | DSP Git delta |
| --- | --- | ---: | ---: | ---: | ---: | ---: |
| Baseline | Calibrated event | 17, 0, 10 | 89 each | 122464 | 23/23 | 0 |
| A | All consumed | 88 | 88 | 122464 | 21/23 | +5/-0 |
| B | Low water | 0 | 88 | 122464 | 21/23 | +5/-0 |
| C | All submitted to native endpoint | 0 | 88 | 122464 | 20/23 | +5/-0 |
| D | Earlier of existing event and low water | 0 | 88 | 121088 | 23/23 | +13/-1 |
| E | Low water with pause and exit handling in service | 0 | 89 | 122464 | 20/23 | +12/-1 |
| F | Same policy inside existing completion arming | 0, 0, 0 | 89 each | 122464 | 21/23 | +10/-3 |

Low water means at most half the remaining block and at most 20 ms of
audio. At 22050 Hz and 1376 frames that is 441 frames. In F the three
ranges at completion were 223–441, 223–439 and 223–439 frames. Estimated
native drain after last callback was 12.36, 14.32 and 13.11 ms compared
with 22.95, 84.49 and 39.02 ms in the baseline. The initial screen was
followed by two alternating baseline/F pairs. The six uninterrupted PCM
outputs were identical, SHA-256
`ce7928ab19cb51ac3c4ff43899dd723b79ffb102848388a9209620f3e5a540f9`.
Parallel workloads varied. These are continuity checks, not speed benchmarks.
Only one cold boot per rejected variant. An empty refill is not necessarily
an audible gap. No output loopback capture was used.

A waited too long. A through C lost the last completion when the guest
paused a fully submitted block. C could also complete before any consumption
in the synchronous fixture. D kept the old early IRQ problem, with 45 callbacks
reporting a full block pending. Its PCM diverged at frame 99072 and lost
1376 frames in total. E failed to reset PreviousWaveOutPos after single DMA.

### Recommended prototype F

- Let paused partial blocks stay paused. A previously submitted block may
  finish. Keep output suspension and an existing completion event as guards.
- In DspArmCompletion retain the existing progress query and reset of
  DspCompletionChecks and PreviousWaveOutPos. For Auto when bWriteBurstStarted
  is true or bExitAuto is false, mark the burst started. Complete once via
  DspCompleteBlock only when total pending frames reach the bounded threshold.
  Otherwise wait for the next executor service. No second completion timer.
- For single DMA or the last newly submitted exit block, keep the existing
  timed path. Remove the auto hook only once the final event is armed.
  No extra thread, snapshot field, Lib change or guest recognition.
- The 20 ms ceiling is a tested candidate, not a device constant. Before
  release compare small blocks, other sample rates, delayed wakes, a stalled
  endpoint and pause near EOI. Preserve the last block and avoid a second IRQ.
  Investigate collapsing the two writes to the burst flag without introducing
  additional state. Decision count including entry, ternaries and short
  circuits rises from 6 to 10 in arming and 13 to 14 in transfer service.

Compared the tracked DSP blob to XP a2f6d7c93 with the repository's
selectedBodies and zero-context diff functions. Counts below are for
host/src/nt_sbdsp.c, with original and selected bodies shown separately.

| Variant | Raw U0 and lines | Selected U0 and lines | Change in total lines |
| --- | --- | --- | ---: |
| Baseline | 81 +336/-801 | 74 +329/-743 | 0 |
| A, B, C | 82 +340/-800 | 75 +333/-742 | +3 |
| D | 82 +347/-800 | 75 +340/-742 | +10 |
| E | 82 +346/-800 | 75 +339/-742 | +9 |
| F | 82 +342/-800 | 75 +335/-742 | +5 |

F would take the current 653 sites and 4098 lines to 654 and 4103.
These are projections only. No change to the mirror register.

### Regression evidence and limits

The 23 focused cases covered both PIT profiles, audio lifecycle, sound,
delivery, DMA, IRQ, EOI, SB DMA, commands, executor, device archive, media
snapshot, transaction, cross-process snapshot and SB archive, snapshot
bounds, sound state, PCM, mixer, quick time, queue archive and audio failure.
The baseline and independently relinked baseline passed all 23.

The two F failures were sb-commands and sb-archive. The fixture advanced
only the event queue. In a private device_contract_smoke.c at 681, 694,
703, 708, 750 and 1517 advance simulated PCM consumption and call SbService
instead. At 2175 also service automatic playback before dispatch. No assertion
removed. Both failures then passed. Separate SPC386 and SPC486 links passed
six checks each covering SB DMA, commands, archive, executor, IRQ and EOI.
Rechecked archives twice each. Separate run directories resolved an initial
concurrent fixture reset failure. Ordinary, paused after submission and
STOP_AUTO trials remained active at 934 frames consumed and completed at
935. Continued progress and stale timer dispatch did not complete twice.
Final 53000 us deadline and recovery assertions held.

For S28 use snapshot.95 with real MIDI and PCM, injected guest mouse input
and three delays of 510, 4550 and 500 ms. All seven builds reached the same
expected dialog in 21/21 runs. For S25, six overlay boots passed the old
5056-sector stall point. Three continued to identical Win95 welcome desktops
(baseline, E, F). This does not rule out rare hangs. No S26 throughput
benchmark or full product qualification was attempted.

Two additional Me boots paused during music, saved, stopped, reloaded and
resumed. The native submission trace included 715 repeated frames in the
baseline and 278 in F immediately before reload. Removing that exact duplicate
restored the reference PCM in each trial. After reload the remaining PCM was
identical to the corresponding suffix. The pause position differed. Submitted
audio can be cleared before playback. Check clear and drain timing separately
before attributing an audible repeat or claiming snapshot continuity.

No production file, user configuration, original medium or existing snapshot
was edited. Keep S45 open for review.

## P3 implementation and qualification

The owner approved F and full delivery. The S45 P2 candidate was also checked
on the Win95 startup sound before adoption. Four baseline / F cold boots each
had 20 SB interrupts. Baseline empty refills were 9, 18, 8 and 6 against
zero throughout F. One baseline process exited with code 1 after the audio
and before the scripted pause. Its cause was not established. The remaining
runs exited normally.

### Production and mirror ledger

The owner of auto-init completion remains the existing DSP executor service.
At host/src/nt_sbdsp.c DspArmCompletion samples the preexisting burst flag
before setting it once. A block already playing can finish after PAUSE or
STOP_AUTO. A paused partial submission still waits. Only the newly submitted
exit block takes the original timed path before releasing the hook.
DspServiceTransfer keeps single DMA timed and does not run a second timer
for streaming auto-init. Both guest traces below exercise the shared path.
The old calibrated deadline could outlast the whole playable block or issue
an IRQ while it was still queued. Preserve the existing executor wake,
progress counters, interrupt, DMA copy and snapshot owners.

Relative to c82a118b the DSP file changes +11/-4. Against the pinned XP
blob raw U0 changes from 81 +336/-801 to 82 +342/-800 and selected U0
from 74 +329/-743 to 75 +335/-742. This adds one site and five lines to the
effective repository count. No other mirror file or template changes.

### Verification and seven checks

- Performance and correctness. Fresh 48 MiB overlay boots with the final
  DSP source and disposable observation probes gave zero empty refills.
  Win95 produced 27520 frames in an estimated 1247.6 ms and 20 IRQ calls,
  matching the 27459 samples of TADA.WAV plus 61 silent frames.
  Me produced 122464 frames in 5550.0 ms and 89 IRQ calls, matching P2.
  Remaining frames at completion ranged from 240 to 433 and 223 to 441.
  Win95 pre-gain SHA-256 was
  `72714d0b2f7440dd5770df2303fc663272477685975ea5a1a13b3363855cb132`.
  Excluded an initial harness attempt that inherited a Win98 disk selection.
  The retest pinned both disk paths in disposable configurations.
- Complexity. Entry plus decisions and short circuits changes from 6 to 10
  in arming and 13 to 14 in servicing. No extra timer or polling loop.
- Boundaries. One existing device file and its existing contract fixture.
- Size. One local streaming predicate consolidates the burst assignment.
  No new production function, persistent field or public interface.
- Dependencies. Reuses the existing Compat PCM owner. No Lib, clock,
  PIC, operating system detection or snapshot format changes.
- Tests. The permanent fixture advances consumption, checks half of a small
  block, the 442/441 transition, pause after enqueue and lack of extra IRQ.
  The old object failed the no-deadline assertion. Private SPC386 and SPC486
  links each passed SB commands, DMA, archive, executor, IRQ and EOI.
- Execution. Reused the release object graph for focused checks. Explicit
  overlay paths keep future comparisons independent of the active user INI.
  The P2 pause/save tail observation remains outside the startup repair.

Full delivery verified the timestamp refresh and stale-release rejection,
both EXE digests and unchanged INIs. All 193 units, 19 integrations and
20 checks passed, zero skips. Technical wall time was 92.18 s including
31.51 s build, 5.22 s rebuild, 3.52 s publication and 39.86 s test phase.
Release SHA-256
`2c7687bec6786d0d418d9345f436965e24f5df7d393c661e7ee05dbb2e95f0f8`.

## P4 virtual time and output boundaries

Research only against 869f7ab3. Main compared disposable release links and
owned the Me boots. Independent reviews traced clock ownership, PCM worker
semantics and Win95 regression fixtures. No product, public header, medium,
distribution or existing snapshot changes.

### Which transition owns the sound

A search for set_clock_running, set_runtime_heartbeat, SbSetRunning,
host_timer_init and dispatch_clock found four timer transitions. Compat
platform.c starts the bootstrap timer and handles runtime heartbeat edges.
Machine snapshot.c stops time when capture reaches the outer checkpoint.
Machine driver.c stops bootstrap time before applying a restored image.
HLT, idle and timer rearming do not stop virtual time. These must not mute
normal playback. The separate PC speaker worker is outside SbSetRunning.

In a counted Me pause/save replay the CPU calibration increment probe stayed
at 375612094 while a clock dispatch occurred. The clock remainder grew from
22002 to 29560 us between timer edges. The 233 frames submitted in that
interval were all still pending at Stop. An enabled heartbeat, retired
instructions and actual PCM consumption measure different things.
The restored guest is parked before the next decode. Old output must not
restart when Emulator enables heartbeat before vm_driver_run resets the
previous machine. Bootstrap execution does not advance the saved guest.

### Experiments

Use 48 MiB overlay cold boots on the installed Win95 504 MiB and Me 1 GB
images, console commands in independent directories and separate QPC logs
for the executor and native worker. Record mono renderer input before gain.
For each epoch subtract padding sampled after WASAPI Stop before Reset
from submitted frames, excluding priming silence. Concatenate these prefixes
and compare every byte with uninterrupted playback. Count completion IRQ
requests across the entire process, including discarded machine instances.
No loopback capture. Across save/load, replay of legitimate execution after
the capture point would be expected. Here the executor parked after save.

| Me experiment | Reconstructed frames | IRQ calls | Observation |
| --- | ---: | ---: | --- |
| P3 boot | 122464 | 89 | Reference |
| P3 paused save, stop, load, resume | 122684 | 90 | 220 repeated at frame 62842, cached pending 674 vs 454 at Stop |
| P3 running save, stop, load, resume | 122697 | 90 | 233 repeated, old-device completion before reset |
| Clock only plus accurate Stop, running save/load | 122685 | 89 | Old device wrote 359 at load, 138 discarded and 221 repeated |
| Guarded clock and flush, boot, pause, both save/load sequences, nine pauses and eight boundary pauses | 122464 each | 89 each | All match |
| Guarded immediate clear, nine pauses | 122464 | 89 | Matches, insufficient proof |
| Guarded immediate clear, eight boundary pauses | 122330 | 89 | Exact 134-frame gap at 20506 |
| Guarded immediate clear, paused save/load | 122284 | 89 | Exact 180-frame gap at 61740 |

P3 fires the auto-init IRQ with up to 20 ms pending. At the first failing
boundary 1510 frames were outstanding but only 1376 were reproducible from
the current DSP block. In the other failure the block had already retired
with 180 outstanding and no current data. Counting interrupts or clamping
to the current block cannot recover either tail. The existing flush sends
the entire FIFO to the endpoint, without waiting for audible completion.
On this host the endpoint held 552 frames. With flush the eight boundary
pauses took 9.48 to 50.19 ms from timer stop to final padding sample.
Immediate clear took 0.69 to 1.06 ms there but lost data. Timing varies with
host load and the phase of each pause.

### Bounded handoff candidate

The DSP supplies the number of current frames it can reconstruct. Let the
worker consume until accepted minus consumed fits that window. Stop, sample
the endpoint before Reset and return old accepted minus final consumed.
This includes FIFO frames and excludes priming silence. Use that amount to
resume from the current block. No second sample buffer or saved field.
The private probe used progress signals, an experimental wait with a 1 s
failure timeout, and worker-local measurements. Those are diagnostic
mechanisms. Keep stream state private and the existing flush contract intact
in a product design. Do not poll, wait under the stream lock or introduce a
second executor. An explicit freeze operation can reuse existing worker
control and wakeups. Check cancellation, failure, idle reuse and epoch reset.
A native write already in flight can overshoot the threshold. The experiment
does not establish instantaneous silence or a worst-case latency bound.

Eight pauses targeted 2 ms after observing completion calls 15, 21, 28,
35, 42, 49, 56 and 63 via the normal console. Me reproduced the reference.
Three pauses waited for prior output, the others did not. Timer stop to
endpoint samples in ms were 22.96, 0.59, 29.58, 0.69, 0.62, 0.63, 30.84,
0.56. Running save/load waited with 1690 outstanding against 1376 recoverable
and took 33.52 ms. Paused save/load and nine ordinary pause cycles also matched. All five Me runs had 89 completions each. Prefer this contract if
preserving the whole stream matters. Treat pause completion as a handoff,
not a promise of zero elapsed time after the request. A stricter freeze
would require preserving the irreproducible tail across load or changing
when blocks retire. Neither was evaluated.

### Regression and scope

P3, guarded flush and bounded handoff each booted both systems with no
empty refill after first write and identical PCM per system. Win95 had
27520 frames, 20 completions and the P3 hash. Me had 122464 frames, 89
completions and SHA-256
`ce7928ab19cb51ac3c4ff43899dd723b79ffb102848388a9209620f3e5a540f9`.
S28 navigation via snapshot.95, MIDI and PCM and guest mouse input at
510, 4550 and 500 ms delays reached the expected top-level dialog 9/9.
All frame hashes started 0e23b2b7668d, with 26144 PCM frames and 19
completions. No independent MIDI waveform verification. These are release
profile samples, not dual CPU qualification, a rare hang exclusion or a
published build. Discarded a baseline probe link with duplicate archive
symbols and an early copy before the executable finished linking. Only
completed links and clean guest exits count.

Recommend using the existing Compat clock transition for SB, skipping
pre-reset startup in the Machine driver and consuming restore_pending on
entry so actual resume remains enabled. Preserve error propagation and
test restart failures and repeated MIDI edges. No new timer or guest
specific rules. Keep control and wait policy in Lib PCM, mapping in Compat
and the reconstructible window in DspSetRunning. Reuse device contract,
platform failure, snapshot and PCM tests. Check zero recoverable frames,
previous block spill, FIFO, priming, duplicate calls and device removal.

Clock binding alone changes no mirror code. Projecting the bounded contract
with lib_u32 pending initialized from queued minus consumed, one set_active
call and consumed set to queued minus pending gives Git +3/-3 in nt_sbdsp.c.
The official selectedBodies and U0 comparison against XP a2f6d7c93 give
raw 82 +342/-800 and selected 75 +335/-742 before and after, repository
654 sites and 4103 lines. This is a projected contract, not a production
patch. No shared component thaw, publication or full qualification in P4.

## P5 bounded pause and qualification

Implemented E against P4 at 8dd63a17. Scope was Lib PCM only in shared
code, plus SoftPC Machine, Compat and DspSetRunning. Shared code freezes
again after delivery. No change to saved data, guest media or timer policy.

### Ownership and similar cases

- Machine consumes restore_pending on entry and suppresses the preceding
  start of the old machine. The first real resume can start the new device.
  Compat joins the clock before suspension and restores sound before timer
  creation. A failed create rolls playback back. BIOS timer setup runs before
  SB initialization and only starts the producer.
- The DSP supplies its recoverable suffix length. The existing PCM worker
  defers clear until the consumed position covers the older prefix. Native
  Stop, progress and Reset occur on the same worker. Accepted minus final
  consumed includes the FIFO and excludes priming silence. The two private
  counters record the threshold and result, never PCM data or guest state.
  Ordinary clear, flush and set_active retain their distinct contracts.
- Searched for set_clock_running, set_runtime_heartbeat, SbSetRunning,
  DspPlayedSamples, stream_set_active and platform_clear in src and test.
  Capture uses the clock edge, live reads still use progress, idle reuse
  uses activation, teardown discards and HLT keeps time. PC speaker synthesis
  remains independent. No other shared layer or mirror file changed.

### Verification and seven checks

- Performance and behavior. Repeated P4 release probes in disposable overlay
  boots, logging pre-gain PCM and old submitted minus final consumed per
  reset. Me cold boot, eight completion-edge pause cycles, paused save/load
  and running save/load submitted 122464, 126738, 123568 and 122937 frames.
  All reconstructed the P4 122464 frames byte for byte, 89 IRQ requests and
  no empty refill within an epoch. Win95 boot gave the P3 27520 frames and
  20 completions without empty refills. Excluded a first Win95 attempt
  which used the Me executable directory configuration. Pinned the Win95
  image beside its own probe and verified the expected hash. S28 snapshot.95
  replay with three P4 delays matched the P4 dialog and PCM hashes 3/3,
  26144 frames and 19 calls each. No analog or MIDI waveform measurement,
  instantaneous mute guarantee or exhaustive timing claim.
- Complexity. Entry plus if, loop, case, conditional and short-circuit
  operators gives DspSetRunning 9 to 7, stream worker 39 to 40, control
  request 12 to 15, clock transition 7 to 9 and bootstrap start 4.
  The extra decisions handle prefix ownership, failure and restore ordering.
  Reuse existing control completion and native readiness. No polling loop.
- Boundaries and size. Git numstat against P4 gives 10 production paths
  +71/-42 and eight test paths +81/-20. Existing files only. Manifest hashes add +5/-5 and +4/-4 respectively. Mirror Git
  +3/-3. Fixed XP raw 82 +342/-800 and selected 75 +335/-742 in nt_sbdsp.c
  unchanged. Total selected 654 sites, 4103 lines.
- Dependencies. Lib exposes one bounded pause operation without device
  knowledge. Compat maps SB activation and the Linux stub retains its
  unsupported contract. No reverse dependency or second worker.
- Test ownership. Existing host, worker, adapter, platform and DSP tests
  cover native consumption at stop, zero and partial recovery, prior output,
  stale pre-stop progress, epoch transitions, timer failure, retry and rollback.
  First runs caught MIDI cleanup with the timer already off and stale device
  failure at BIOS reset. Preserved both assertions. Archive tests now run
  active playback before checking rejected restore, then stop and resume via
  the real clock. All ten focused checks and SB executor passed. PCM worker
  repeated 15/15. Both CPU archives passed commands, DMA, archive, executor,
  IRQ and EOI in standalone links.
- Efficiency. Reused cached product objects and the existing snapshot
  transaction fixture with actual host output. No new test executable,
  persistent trace or second qualification entry.

The first full run passed all integrations but failed three Lib manifest
checks. Updated the nine changed source/test digests only. The focused
manifest checks and a complete second global run passed with 193 unit,
19 integration and 20 checks, no skips. CMake 4.4.1 configure, cached
build, timestamp rebuild, dual publication and tests took 2.034, 3.784,
3.499, 2.890 and 30.577 seconds respectively (42.784 s summed stages,
excluding orchestration, prior work and Git). Both INIs preserved.
Published SHA-256
`d0c7ac9a9c5c341b015be51fdd037eb82c38846b3e3b1f987cd683e7d2848475`.
