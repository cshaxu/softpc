# T106 S28 P2 isolated scheduling comparisons

Follow the [navigation trace](m9-t106-s28-navigation.md) at 05ced949.
All variants used disposable Release links. No product, test source,
media, snapshot format or release changes. Only the private FAT16
copies received a guest program. No host desktop input.

## Treatments and size

Use the pinned XP SP1 a2f6d7c93 tree, selectedBodies and Git U0.
Below, S28 deltas are relative to the current effective 652 sites,
+2557/-1532. Sizes describe experiments, excluding diagnostic counters.
No variant adds a guest-specific branch to a product.

| Variant | Ownership and change | XP site delta | XP added/deleted delta |
| --- | --- | ---: | ---: |
| A | Compat sb_pcm.c reuses the cleared idle stream at equal rate. The instrumented prototype is +24/-7, two extra state values. | 0 | 0/0 |
| B | Compat platform.c +4/-1, one decision, no new state. At host_timer_event use quick_tick_rebaseline when another complete heartbeat remains after the executor charged one, otherwise quick_tick_recalibrate. | 0 | 0/0 |
| B2 | quick_ev.c averages the instantaneous and established rates by assigning half the wide sum of realrate and idealrate to real_q_rate. One replacement, no branch. | +1 | +1/+1 |
| C1 | ica.c saturates master IRQ0 pending count at one. One replacement, one ternary. | +1 | +1/+1 |
| C2 | timer.c uses half the programmed period throughout a deferred batch, no additional shortening when work arrives. Physical +4/-10 including line directives. | +1 | -3/+6 |
| D | B plus C2. No audio or PIC lifetime change. | +1 | -3/+6 |
| D2 | B2 plus C2. | +2 | -2/+7 |

The projection measured ica.c 9 +70/-8 to 10 +71/-9,
quick_ev.c 33 +273/-45 to 34 +274/-46 and timer.c
12 +231/-9 to 13 +228/-15. C2 removes a conditional and a min,
retaining the lower bound of one. B uses the existing running
remainder, including a second host clock read. D adds no files or
interfaces. B plus C1 inherits the C1 failure.

## Navigation and controlled replay

Use the P1 input with 500, 510 and 520 ms additional waits. Capture
the 640 by 480 frame 1050 ms after release. Check the dialog band
(rows 185 through 349) byte for byte. With production audio the
baseline, A, B, B2, C1 and B+C1 all passed 3/3 each. Host load varied,
including concurrent links. These 18 trials cannot distinguish safety.
A reused the second 22050 Hz stream in 0 ms, with peak batches
19, 19 and 30 versus 212, 199 and 300 for the baseline. It leaves
resource teardown, endpoint loss and rate changes unresolved. Initial
open and unrelated stalls remain.

For a controlled stress test, substitute the P1 real/ideal sample
6994/2683092 and usecPerIJC 65 when a normal recalibration accepts
a 125000 to 274724 us sample. This trigger is instrumentation only.
It preserves the live guest, PIC, PCM, varying elapsed periods and
queue. B resets the estimator before that assignment. The first
baseline trial missed the trigger, so repeat it. One triggered run
per eligible variant, not an incidence estimate.

| Treatment | Peak IRQ0 pending | Guest observation |
| --- | ---: | --- |
| Baseline | 246 | Blue screen 06 |
| C1 | 1 | Dialog, 6737 requests vs 6481 acknowledgements |
| C2 | 213 | Blue screen 0D at C000143F |
| B | 1 | Dialog, reset avoided the sample in both runs |
| B2 | 1 | Dialog, sample injected |
| D | 1 | Dialog, reset avoided the sample in both runs |
| D2 | 1 | Dialog, sample injected |

C1 independently failed pit_smoke verify_delivery at line 195.
The existing test masks IRQ0, restores state and expects all three
requests to remain individually acknowledgeable. Merging changes
that contract and does not prevent re-entry after early EOI.
The 0D and 06 screens demonstrate stack-sensitive failures in the
same workload. They are not identical to the owner's 0E address.

## S25 regressions

D passed the two CPU builds of PIT, IRQ, machine and platform failure,
plus Quick Time. The standalone unchanged queue archive check passed
separately. Initially two concurrent fixtures collided on the same
image names. Rerun each in its own directory. The queue test includes
its own implementation and cannot link the complete device override.
The platform fixture includes platform.c directly. Rebuild it with
the isolated source and correct SPC386 target flags. The ordered
ten-test rerun passed. Real Windows guest trials used SPC486 only.

D crossed 9000 sectors in 10/10 Win95 cold boots from fresh 48 MiB
overlays of the unchanged 504 MiB image. The old stall was at 5056.
Baseline and D restored 95, Me and 3.1, ran 1800 ms, paused 300 ms,
resumed 900 ms, published graphics and stopped. A private mode 2
boot floppy counted IRQ0 in vector 8 with EOI and HLT. Two nominal
1880 ms running windows separated by pause produced these counts.
Host scheduling and pause rendezvous affect actual window duration.

| Divisor | Baseline | D |
| --- | --- | --- |
| 65536 | 35, 35 | 35, 35 |
| 16384 | 137, 140 | 140, 140 |
| 1024 | 2242, 2240 | 2248, 2182 |

## Guest clock check

Separate fresh overlays of private Win95 and Me images. A CRT-free
startup application waits for Shell_TrayWnd, waits 2500 guest ms,
copies 4 MiB, checks size and every byte, then waits twice for
10000 ms. Compare GetTickCount to host GetTickCount64 on write-through
markers. Three concurrent builds per group, fixture audio. Single
runs under load test progress and clock drift, not throughput ranking.
No folder or redraw benchmark.

All times in milliseconds. All twelve reached marker 99 with a
verified copy. B also passed the unchanged-image 9000-sector check
on 10/10 fresh boots.

| OS | Group | Build | Shell | Copy + verify | Guest wait | Host wait | End |
| --- | --- | --- | ---: | ---: | ---: | ---: | ---: |
| 95 | 1 | D | 13813 | 2734 | 20018 | 20000 | 39047 |
| 95 | 1 | B | 13906 | 2563 | 20018 | 20016 | 39063 |
| 95 | 1 | Base | 14156 | 2687 | 20016 | 20000 | 39375 |
| Me | 1 | D | 32921 | 5125 | 20014 | 20016 | 60687 |
| Me | 1 | B | 34187 | 4891 | 20006 | 20000 | 61578 |
| Me | 1 | Base | 34093 | 5235 | 20009 | 20015 | 61843 |
| Me | 2 | Base | 35282 | 5500 | 20034 | 20031 | 63313 |
| Me | 2 | D2 | 35391 | 5328 | 20016 | 20016 | 63266 |
| Me | 2 | B2 | 37203 | 4750 | 20010 | 20016 | 64516 |
| 95 | 2 | Base | 13672 | 2844 | 20017 | 20015 | 39047 |
| 95 | 2 | B2 | 13844 | 2750 | 20032 | 20031 | 39125 |
| 95 | 2 | D2 | 13657 | 2968 | 20027 | 20016 | 39141 |

## Decision

Advance B for qualification. A heartbeat still overdue after servicing
one means the executor is catching up. The host already knows this.
Keep accounting for device time, but do not use that interval to infer
normal execution speed. Both B and D kept the peak at one. C2 alone
failed and adds an XP site without a demonstrated benefit over B.
Keep the current PIC contract. B2 also survived, but its equal weighting
has no independent justification and changes every ordinary sample.

Limits include sensitivity to stalls shorter than a heartbeat, old
rates carried into the reset, and repeated re-baselining delaying the
33-sample startup window. Test near-boundary stalls, repeated load,
idle wake and snapshot timing before shipping. No proof of a general
nesting bound or performance improvement. The probes did not compare
all guest applications. The final candidate would require its own
dual-CPU tests and qualification.

Parallel review covered endpoint lifetime, rate conversion and
delivery. Separating unit working directories and recognizing tests
that include implementation files up front would have avoided the
initial fixture and link retries. Disposable instrumentation and guest
images are excluded from production size and release artifacts.

## P3 combined delivery and review

- Performance. In four SPC486 Win95 MIDI runs the Recycle Bin Up
  command reached the normal highest-level dialog. Extra delays were
  500 ms uninstrumented and 510, 520 and 4550 ms instrumented.
  First opens measured 157, 156 and 156 ms. All three equal-rate
  22050 Hz reopens finished within one GetTickCount64 tick. The last
  two runs also injected 175 and 210 ms waits. Dialog rows 185 to 349
  matched in all four. Cold Win95 reached Welcome in about 32 seconds.
  Me and 3.1 resumed, paused and resumed again. All seven runs shut
  down cleanly. No general throughput or interrupt depth bound follows.
- Complexity. Counting one per function plus decisions and short
  circuits in the three production C files gives 244 to 254, peak 16
  unchanged. PCM open goes from 6 to 10, close from 4 to 1, finish
  and dispose add 6 and 1. Heartbeat and Machine teardown add one each.
- Ownership. Compat keeps at most one stream. Closing detaches the wake
  callback and clears playback. Reuse restores activity, gain and wake.
  Rate changes or a failed reactivation require a fresh stream. Machine
  disposes the idle endpoint after successful Sound Blaster termination.
- Size. Four production files +56/-25. No new files in src or test.
  Existing clock remainder determines whether another heartbeat is due.
  All devices advance. Only calibration skips the backlog samples.
  First opens can still stall and repeated stalls can delay calibration.
- Dependencies. Machine uses one additional Compat lifecycle operation.
  No shared component, snapshot ABI, PIT, PIC or mirror changes.
  XP remains 652 effective sites, +2557/-1532.
- Permanent tests. Three files +44/-9. The existing PCM smoke test
  exercises suspended close, detached wake, equal-rate reuse, changed
  rate, lost endpoint and retry after failed disposal. The existing
  platform heartbeat test counts real calibration calls on both CPUs.
  Three accumulated intervals rebaseline twice and calibrate once.
  The device contract fixture only supplies the teardown stub.
  Against 05ced949 the PCM test failed on premature destruction
  (dispose bound to close for linkage) and the clock test failed on
  the first catch-up calibration. The combined candidate passed 14/14
  focused tests. The private guest snapshots stay outside the suite.
- Execution. Reused fixtures and cached x86 Release build. Both old
  publications failed the timestamp check after the unchanged rebuild
  advanced from 16:47:32 to 16:47:48 on Dec 17 2026. Both updated
  copies passed with SHA-256
  99F0906083A2FF8067424311C816AAA6177835102319F85CCCFC2AF0C71234A2.
  The sandbox denied symlink creation in the cleanup self-test.
  The full local rerun passed 216 background and eight serial desktop
  or native audio tests. JUnit names matched all 224 registered tests
  (189 unit, 16 integration, 19 checks) with no skips. Both INI hashes
  and the original Win95 snapshot and fault capture remained unchanged.
