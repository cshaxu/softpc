# M9 T106 S29 host stalls and mirror decisions

Owner accepted cf93b6db. S29 closed with T106 open.

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner authorized P3 after Td S31. |
| Objective | Investigate stalls and apply mirror evidence rules to the option ROM CS and VGA rotation candidates. |
| Non-goals | No new timing policy, firmware, ABI, shared components or user media changes. |
| Reference Baseline | 6c21b2c3 including S28 delivery 5ff765d6. |
| Candidate Proposal | [Host stalls](M9-T106-S29-host-stalls.md) |
| Files And ABI Surface | P3 covers rom.c, ega_writ.c, their tests and ledger. No ABI change. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [documentation](../rules/DOCUMENT.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md). |
| Verification | P3 trace firmware sources and guest rotation use, verify both CPUs, full cached build, publication, all units, integrations and checks, commit and push. |
| Expected Markers | Latencies, heartbeat counts, estimator inputs and outputs, pause boundaries. P3 requires absent ROM signatures, active positive controls, correct planes and XP counts. |
| Asset Needs | Coordinator owns build/t106-s29-p3 for private probes, logs and exit files. 4 GiB, 20 minutes per job, 5 minutes without progress. |
| P2 Owner Request | 好，批准S29追加P2，采用多agent并行预研，重新验证S25和S28的历史问题，给我完整的方案对比、镜像diff规模和修复建议，暂不修改生产代码。 |
| P2 Verification | Isolated alternatives only. Compare timing, PIT and navigation controls, CPU profiles and mirror size. Keep originals read-only and use disposable private overlays. |
| Reporting Requirements | Distinguish measurements, production reachability, synthetic controls and open risks. |
| Stop Conditions | Stop probes if user data or the running desktop could be affected. |
| Exit Criteria | Document both decisions, production coverage and verified delivery for owner review. |
| Original Owner Request | 好，准入T106 S29，采用多agent并行调查宿主阻塞与虚拟时间推进的问题，先只读审计和实测验证，给我完整汇报和修复建议，暂不实施。 |
| Similar-Issue Sweep | Examine disk, floppy, PCM, MIDI, window, console, snapshot and repeated stalls. |
| P3 Owner Request | 好，批准将这套标准写入镜像治理规范。S29追加P3，按照这个标准验证这两个撤回候选，确认没有实际生产消费者或真实客体性能收益就恢复XP原版，老规矩大五件套。 |
| P3 Similar-Issue Sweep | Review ROM installation, reset and snapshot mappings, rotate consumers and writer selection tests. |

## Host stalls and guest time

Inspect the executor critical path for storage, sound, presentation,
snapshot transitions and clock dispatch. Trace each wait to its owner,
measure representative calls or record why a path was not exercised.
Compare single and repeated stalls around heartbeat boundaries with
normal operation and paused recovery. Separate guest observations from
controlled probes. Recommend changes only after reviewing the evidence.

## S29 observations at 6c21b2c3

This investigation used disposable probes linked with cached Release
objects. No candidate repair was built. All delays below are host
milliseconds unless stated otherwise. No customer image was modified.

### Clock and interrupt delivery

Compat platform.c dispatch_clock charges one 54925 us interval per
boundary. host_timer_event tests the remaining duration before calling
time_strobe. At least one more whole interval restarts sampling. Otherwise
quick_ev.c recalibrate_q_ratio uses the elapsed timestamp and CCPU
progress. The ordinary sample can include a wait. The resulting ratio
also rescales queued work. timer.c uses add_q_event_t to space IRQ0
requests when more than one period has elapsed.

Replayed platform_failure_smoke with its controlled clock and a link-time
counter input of 15 units per active microsecond. Warm up for 36 full
intervals. For 1000 us of CPU activity and the following total elapsed
times, calc_q_inst_for_time(1000) returned identical results on both CPUs.

| Total us from zero remainder | Heartbeats | Rebaselines | Converted count |
| --- | ---: | ---: | ---: |
| 54925 with full CPU progress | 1 | 0 | 14999 |
| 54925 | 1 | 0 | 273 |
| 60000 | 1 | 0 | 249 |
| 100000 | 1 | 0 | 149 |
| 109849 | 1 | 0 | 136 |
| 109850 | 2 | 1 | 14999 |
| 175000 | 3 | 2 | 14999 |
| 210000 | 3 | 2 | 14999 |

The threshold applies to accumulated time, including any prior remainder.
After 109849 us, pausing for five seconds preserved the 54924 us fraction
and count 136. After the next boundary, 30 normal intervals and 25 pairs
of accumulated intervals, the count was still 136. Another 33 normal
samples restored 14999. Rebaseline resets the sampling window while
retaining the last conversion. This is a controlled sequence, not a
frequency estimate or proof of corrupted saved state.

### Guest experiment

Use the SPC486 snapshot_transaction fixture with its private mode 13h
polling guest and fixture audio. At steady tick 43 schedule a 1000 us
Quick Event to sleep on the executor. On the next recalibration schedule
a second 1000 us callback and measure with QPC. Keep the real CCPU
counter. Interleave requested waits of 0, 65, 175, 65, 0, 175, 65, 175, 0.
With guest interrupts disabled, callback times were 1.167/0.608/1.448,
0.056/0.056/0.057 and 1.382/1.144/1.920 respectively, grouped by delay.

For a separate private boot sector enable interrupts and program PIT0
mode 2 with divisor 1024. Count returns of vector 8 from ica_intack.
The final columns count acknowledgements from the end of the injected
wait. The no-wait control continues execution until the next heartbeat.

| Requested | Actual wait | Count before / at arm | Callback ms | First 1 ms | First 5 ms |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 0 | 0.005 | 54378 / 54367 | 1.300 | 1 | 10 |
| 65 | 79.122 | 61946 / 765 | 0.078 | 87 | 111 |
| 175 | 186.334 | 62767 / 62767 | 1.744 | 1 | 15 |
| 65 | 66.390 | 56087 / 828 | 0.120 | 23 | 95 |
| 0 | 0.003 | 56997 / 61695 | 1.734 | 2 | 10 |
| 175 | 180.620 | 52940 / 52940 | 1.484 | 2 | 19 |
| 65 | 65.547 | 48485 / 720 | 0.093 | 73 | 94 |
| 175 | 182.682 | 59423 / 59423 | 2.121 | 1 | 9 |
| 0 | 0.004 | 54942 / 52536 | 0.931 | 1 | 10 |

Probes add timing overhead. The burst is observable, but the counts are
neither nesting depth nor evidence of lost interrupts. No Win95 crash
claim follows. The 65 ms waits were injected, not attributed to a device.

### Snapshot and reset

Nine polling guest trials and five faster pause requests passed separate
process save/load, including keyboard repaint. In all 14 loads the clock
remainder stayed at zero across a requested 310 ms parked wait. Five
longer traces retained their saved conversion through tick 32 and updated
at tick 33. In the short-stall trials an ordinary calibration intervened
before capture. No extreme ratio was demonstrated in a saved file.
Machine driver stops the clock before restore. Compat restarts after
SbSetRunning. The archive stores the previous calibration ratio.

On SPC386 and SPC486, instrument platform_failure_smoke with native
MIDI creation, suppressing host volume changes. Contrast an unsupported
MIDI device. In reset.c timer_init precedes host_reset, SbInitialize
opens MIDI, then diskette_post runs. Native cold starts consumed 15 and
16 heartbeats before Machine cleared the remainder. Unsupported cold
controls consumed zero. Ten native BIOS warm resets consumed 6 to 16
beats each, eight unsupported controls consumed zero. In four native
warm trials instrumented around diskette_post the count went from zero
to 16, 11, 11 and 6 inside POST. These are heartbeats, not IRQ counts.
Reset timing differs. No guest-visible reset failure was established.

### Host component measurements

- Twelve native audio rounds with silent PCM. Median / maximum in ms
  for first open 171.355 / 196.231, equal-rate reopen 0.039 / 0.061,
  22050 to 11025 Hz switch 170.774 / 187.812, 512-byte write
  0.0065 / 0.0135, pause 10.478 / 14.460, disposal 3.985 / 4.588.
  MIDI create 564.316 / 714.883 and destroy 115.667 / 124.109.
  Short message and reset maxima were 0.527 and 0.375. DSP output
  preparation can open PCM during execution. Shutdown latency alone
  does not establish a guest time advance.
- Storage with local copies and ordinary OS caching. The HDD callback
  reached 1.2153 ms maximum over 113400 single sectors and 1.1502 ms
  over 14400 batches of 63 sectors. 14400 groups of 18 floppy Storage
  calls reached 1.5712 ms. Excludes floppy controller and DMA, BIOS
  transfers and cold or remote storage. Retain Direct write flushing.
- DIB conversion with synthetic input, real frame exchange and Session
  enqueue. 1000 frames per case. 640 by 480 P95 was 0.479 ms normally
  and 0.487 ms holding the second frame. 1280 by 768 reached 5.982 ms
  maximum. Holding the frame did not prevent publishing frame 1000.
  Not draining Session events grew capacity from 64 to 1024 entries
  of 1048 bytes. No observed production backlog. Input push, pop and
  pending over 10000 iterations reached 51 us maximum. No GUI rendering
  or concurrent lock contention measured.

### Disposition

First compare calibration policies using the same single-beat, backlog,
pause and repeated-stall sequences. Preserve actual PIT progression,
masked requests, idle transitions and adaptation to sustained slow CPU
execution. Then isolate host-only initialization cost during reset and
compare BIOS time, boot and restore. Keep PCM reuse. Characterize repeated
format switches before changing ownership. No asynchronous disk rewrite,
frame policy, PIC, snapshot format or shared library change is justified
by these measurements.

Unchanged Release fixtures passed 9/9 in private working directories.
Platform failure, PIT and IRQ ran on both CPUs. Quick time, queue archive
and snapshot transaction ran once each. No release or full qualification
was requested. Review remains open.

## P2 isolated policy comparison

At 6c21b2c3 the coordinator linked disposable Release probes from
compile_commands and Ninja link commands. Neither shared components
nor product inputs changed. All numeric samples below are measurements,
not acceptance thresholds. The owner requested research only.

### Policy and XP accounting

Use selectedBodies and Git -U0 against XP SP1 a2f6d7c93. The original
quick_ev.c delta was 33 sites +273/-45. The project total was 652
sites +2557/-1532. All B variants below except the first prototype
insert a local predicted count before the periodic usecPerIJC update
(XP 1264) and adjust realrate after the unfiltered accumulation
(XP 1325). That gives 34 sites +275/-45 in the file, 653 sites
+2559/-1532 overall. The file gains two lines across two locations,
one inside an existing difference. No new persistent state or ABI.
The tested sources retain the existing downstream #line 1334.

- A doubles the remaining duration in the existing backlog comparison.
  Compat +1/-1. Controlled 386 and 486 runs shifted the discontinuity
  to 82388 us. With the wait fixed at 65000 us the conversion jumped
  from 3165 to 14999 when prior work rose from 17387 to 17388 us.
- B0 averages this sample with the prediction after updating the
  long-term conversion. The tested assignment reorder gives 35 sites
  +274/-46 in quick_ev.c, or 654 sites and 4091 lines overall.
  An equivalent insertion would cost one site and one line. Reject
  both because the old ratio and new scale can be mixed on tick 91.
- B1 computes the prediction before the update and averages counts
  using a 64-bit sum. B1-alone also removes the S28 sampling guard
  in Compat (+1/-4). B0-alone is an additional negative control.
- B2 limits only the downward adjustment. In recalibrate_q_ratio,
  compute IU32 predicted = calc_q_inst_for_time(tdiff) before the
  periodic update, then realrate = max(predicted / 2, realrate)
  immediately after ijc_calib += realrate. B3 divides by four instead.
  One conversion per eligible sample and one comparison in max.
  No new control-flow path or device hook. Keep S28 in B2 and B3.
- C replaces host_q_write_timestamp with GetThreadTimes in Compat
  (+9/-2, one error branch). A, C and the guard-only removal control
  have zero XP delta. CPU time quantized at 15.625 ms. In 23 of 24
  short trials, 1 ms of work plus 65 ms sleep recorded zero CPU time.
  Sleep alone returned zero in 24/24. The original quick time fixture
  passed, C failed 4/4. CPU time also charges CPU-intensive host work.

### Real CPU and PIT trials

Private SPC486 polling guest, mode 2 divisor 1024 and vector 8,
same trigger as P1. Each row below represents eight independent runs.
Wait order was 0, 65, 175, 65, 65, 55, 210, 0 ms.
IRQ entries are counts during the first five milliseconds after return.
Callback times are measured milliseconds for the next 1 ms event.
Runs had concurrent host load. Use these to compare burst behavior,
not as a package throughput ranking.

| Variant | IRQ0 counts, in order | 65 ms callback samples | 65 ms actual waits |
| --- | --- | --- | --- |
| Current | 10, 103, 14, 94, 95, 93, 20, 10 | 0.0690, 0.0703, 0.0657 | 74.125, 66.757, 67.662 |
| A | 10, 85, 15, 94, 96, 93, 20, 11 | 0.0777, 0.0695, 0.0660 | 66.572, 66.516, 68.057 |
| B0 | 8, 31, 17, 18, 21, 22, 21, 11 | 0.4628, 0.7619, 0.5785 | 73.671, 66.341, 65.580 |
| B0-alone | 11, 22, 35, 21, 23, 16, 42, 12 | 0.6069, 0.5665, 0.5637 | 67.924, 78.318, 70.232 |
| B1 | 8, 18, 18, 20, 21, 21, 20, 11 | 0.6613, 0.6886, 0.5754 | 74.029, 65.178, 65.479 |
| B1-alone | 10, 19, 35, 19, 21, 18, 65, 14 | 0.6511, 1.0701, 0.6138 | 67.836, 76.597, 70.554 |
| B2 | 5, 14, 17, 21, 24, 18, 17, 11 | 0.6792, 0.5955, 0.5562 | 66.188, 71.756, 65.840 |
| B3 | 12, 40, 19, 48, 41, 34, 12, 10 | 0.3992, 0.3360, 0.3731 | 66.638, 67.304, 81.224 |
| C | 14, 9, 15, 11, 12, 9, 15, 10 | 1.3235, 1.1037, 0.9082 | 68.116, 67.588, 69.283 |
| S28 guard removed | 10, 95, 233, 108, 95, 97, 269, 11 | 0.0761, 0.1041, 0.0791 | 68.344, 78.422, 68.798 |

### Adaptation and pending events

The existing platform clock fixture provided controlled samples on
both CPUs. After 36 warm-up beats, reduce active work to one quarter
for 91 beats and restore it. B0 converted a stable 3749 to 2379 and
14997 to 34520 at periodic updates. B1 held the scale, but took six
beats to reach 5% of the slower target and four to recover. B2 went
14999, 7499, 3749, then recovered to 14997 on the first normal sample.
Do not claim a minimum safe rate. Eight consecutive 54925 us samples
with 1000 us work reduced B1 to 330 and B2 to 273. B2 followed with
14999 on the next normal sample. No count-only policy can distinguish
all recurring waits from sustained slow execution.

B1 and B2 each passed PIT, IRQ, Machine and platform failure on both
CPUs, plus quick time and snapshot transaction on SPC486. The original
queue archive test passed on current code and failed for B0 at line 54,
B1 at 62, B2 and B3 at 135. B1-alone failed the S28 backlog assertion
at platform_failure_smoke.c line 310. These failures are retained.
Diagnostics traced B2 to an assumed one-sample rate change. A private
fixture checked a remaining microsecond at counts 5, 2 and 1 across
three slow samples and a remaining millisecond at 10000 counts across
archive restoration before converging to 5000. All assertions passed
on B2. Current code failed the new first-step count. This proof does
not remove the obligation to review the intended rate change contract.

### S25 and S28 history rechecks

Use the [S24 cold-start criterion](../etc/evidence/softpc/m9-t106-s24-win95.md)
with a fresh 48 MiB process, fixture audio and a private overlay on the
read-locked 504 MiB image. Count successful host_fdisk_rd sectors.
All 32 launches crossed the original 5056-sector stop and reached
9010 to 9050 sectors. Six each for current, B1, B1-alone and B2,
two each for A, B0, B3 and C. This is initialization progress only.
No desktop throughput, Me copy or boot reliability estimate.

Replay the [S28 input sequence](../etc/evidence/softpc/m9-t106-s28-navigation.md)
on the unchanged snapshot.95 hash via a private copy, native PCM and
MIDI with host MIDI volume writes suppressed. Keep equal-rate PCM reuse
in all variants. Extra delay before navigation / wait inserted after
the second PCM open in ms were 500/0, 510/175, 520/65 and 4550/210.
Capture after 1050 ms plus the injected wait. For current, B2 and
guard removal add 4550/65 and repeat 4550/210. Compare the full RGB
band hash from P3. One duplicate baseline output name was rejected
during archival. Count the successful preflight frame once.

Current and B2 matched the dialog 6/6 each. A, B0, B1, B1-alone, B3
and C each matched 4/4. With only the S28 backlog guard removed,
5/6 matched. At 4550/210 the first run showed fatal exception 0D in
VMM(01) + 00000444 at 0028:C0001444. Full frame SHA-256
474775faef67edc256a155c6b555b6a2999a2666b2dea327749db30716bc6949.
The repeat reached the dialog. This is a stress counterexample.
The owner's original 0E address did not recur.

### Recommendation

Keep the existing catch-up gate and PCM reuse. B2 is the leading
bounded mitigation for isolated stalls, subject to explicit approval
of a changed rate response and permanent queue tests. Do not claim
a complete solution to consecutive blocking. The factor of two is
an empirical policy. It keeps normal speedups immediate and produced
less burst traffic than the factor of four. A matched next experiment
should measure repeated native waits versus sustained CPU slowdown
and Win95 and Me clock drift before release. No change to PIT, PIC,
snapshot format, audio lifecycle or BIOS initialization in this study.

## P3 pinned XP restorations

Apply the [mirror evidence rules](../rules/CODING.md#xp-production-reachability)
to exactly two candidates from the 6c21b2c3 audit. Decide each by its
production consumer, independent controls and actual guest evidence.
No changes to the P2 policies. See the [decision ledger](../etc/evidence/softpc/m9-t106-s29-mirror.md).
