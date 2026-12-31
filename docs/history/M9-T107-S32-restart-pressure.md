# Win3.1 restart pressure

## T107 S32 P1 scope and method

Baseline ee824a51. No implementation or release. All ten shared paths
frozen. Three parallel reviews covered the DOS waits, mode switching and
desktop detection. The coordinator ran isolated processes on Windows
using the cached x86 Release runtime test selector
`integration/app-softpc/runtime_restart_boot_smoke`. Per-process overlay
media and working directories. Installed image SHA-256 before and after
2DE4B03A68B1E1AC23D482C3A3402726A853A8520B7ACC370DB694053DFFA3A4.

Ledger units are the five boots, both PIFs, their six Alt+Enter
transitions each, both exits and initial WIN. Classify each observed
failure by its first failed predicate. Later steps after failure are
unrun. Correlate the failing phases with the last image and available
guest events. Keep early exits and diagnostic controls separate.

| Runs | Load | Full passes | First failure |
| --- | --- | --- | --- |
| b original | 3 unrestricted | 3/3 | none, 24.93/24.95/25.15 s |
| a original | 9 on mask 0x1500 | 3/9 | one boot, one stage 3, four window exits |
| q traced | 18 in groups of 9 on 0x1500 | 11/18 | six initial WIN, one window exit |
| k traced | 16 in groups of 8 on 0x55 | 15/16 | one stage 7 |
| l traced | 12 on 0x55 after 14 s | 9/12 | one stage 7, two text exits |
| y traced | 16 on 0x55 after 14 s | 12/16 | one stage 3, one stage 7, two window exits |

Full-path runs total 53/74. The a and q batches overlapped on three
logical CPUs. The first six q WIN timeouts were awaiting initial Program
Manager, before either PIF. They cannot be counted as desktop returns.
Other batches also shared resources. These are stress reproductions, not
an estimate of field frequency. No S31 first-C timeout recurred.
The traced variants used disposable copies compiled with cached build
commands, actual keyboard controller, BIOS, executor and guest, recording
monotonic milliseconds in memory. Instrumentation can change scheduling.
No host desktop keystrokes or product-specific input workarounds.

## Boot wait

The original line 410 failure a8 lacks the run/state diagnostic, pointing
to the third wait. The first two waits require RUNNING and a frame of the
new generation. The third requires C:\> within 10 seconds. It is not a
test of firmware completion alone. See the [driver](../../test/integration/dll-softpc/runtime_restart_boot_smoke.c#L158).

Isolated boot-only copies retained the initial boot and idle check, ran
up to 12 pause/stop/start cycles, omitted WIN and stopped at first failure.
After the original deadline, record the failed frame and allow 12 seconds
of observation without a wake or pass override. Each number below counts
one prompt wait, not one executable. Batch labels identify the probes.

| Batch | Clients / affinity | Waits | Misses | Prompt observed after failure, total ms |
| --- | --- | ---: | ---: | --- |
| p heartbeat | 12 / 0x55 | 156 | 0 | none |
| w heartbeat | 12 / 0x2aa00 | 156 | 0 | none |
| j heartbeat | 18 / 0x1500 | 203 | 3 | 10766, 10465, 11803 |
| e plus BDA | 18 / 0x1500 | 152 | 9 | 10952, 10391, 11003, 10043, 10864, 18607, 11159, 16480, 16969 |
| h plus PIT dispatch | 18 / 0x1500 | 232 | 4 | 10913, 12067, two absent at 22043 and 22096 |
| u plus PIT dispatch | 20 / 0x1500 | 256 | 2 | 11733, 15539 |
| c plus CCPU countdown | 22 / 0x1500 | 264 | 2 | 18407, 19661 |

All 20/1419 misses (120 processes) reached Starting MS-DOS. 18 were
late and two remained there through the extra observation. No proof of
permanent hang. Only the deeper probes identify the delivery mechanism.
A discarded diagnostic build redeclared the CCPU counter with the wrong
type. The final probe uses the existing declaration.

In c3, times relative to starting the DOS wait, the PIT wrapped twice
at 672 ms. One IRQ0 generation followed, the remainder was queued.
The CCPU quick count was 2694 at 752 ms, 2148 at 3190, 1707 at 5843,
1160 at 8211, 699 near the deadline, and 258 at 13160. IF was set at
these samples. Host heartbeats continued while BDA 0040:006C stayed
at 1179396 from at least 2367 through 13199 ms. The last sampled PIT
request before 10 s saw 168 further ticks already pending. The next
IRQ0 generation came at 14036 ms, 13364 ms after the preceding one.
The first deferred callback then saw 243 additional ticks. Prompt at
19661 ms. Control c0 reached the first prompt in 2020 ms.
In h12 the corresponding gap was 1102 to 20754 ms. The backlog reached
273 and the prompt was still absent at 22096 ms.

The chain is [PIT wraps](../../src/dll-softpc/softpc.new/base/system/timer.c#L1784),
[issueIREQ0](../../src/dll-softpc/softpc.new/base/system/timer.c#L1929),
[timer_multiple_ints](../../src/dll-softpc/softpc.new/base/system/timer.c#L1892),
[quick queue](../../src/dll-softpc/softpc.new/base/system/quick_ev.c#L550)
and [CCPU countdown](../../src/dll-softpc/softpc.new/base/ccpu386/c_main.c#L476).
Once active, the pending callback collects later wraps instead of
issuing another immediate IRQ0. Its nominal time is converted to CPU
progress. Repeated samples at F000:E83F are the INT 16h keyboard poll
stub (bios4.rom offset 082E onward), consistent with
[empty keyboard polling](../../src/dll-softpc/softpc.new/base/keymouse/keybd_io.c#L1440)
and [idle yielding](../../src/dll-softpc/softpc.new/base/system/idetect.c#L250).
Time-based interrupt delivery can therefore starve while the CPU makes
little progress. This explains the long gaps without requiring stale
generation, a stopped machine or a missing host clock. No internal
trace is available for the historical S31 t3 or unmodified a8.

## Mode and desktop

[Roundtrip](../../test/integration/dll-softpc/runtime_restart_boot_smoke.c#L290)
uses a title and prompt prefix or text and palette, then immediately
types CLS and proceeds after the tap pacing. The unchanged row 1 prefix
cannot show whether a repeated CLS was executed. On the final pass the
driver copies one frame before typing EXIT. The waits report the later
symptom. The sequence below distinguishes controller port 60h reads,
BIOS scan entry and consumed words. Times relative to starting CLS.

- Stage 3, windowed start. In y6 the physical Alt release B8 was read
  at -533 ms. BIOS subsequently handled 38, B8, 38 at -274, -269, -264.
  At 0 ms BIOS flags were 28h instead of 20h. DOS consumed 2E00 2600
  1F00 1CF0 instead of 2E63 266C 1F73 1C0D. The following physical Alt
  down was only read at +337 ms. Thus the prior switch left Alt active
  before the next chord. The switch back to graphics succeeded, title
  40af62c5 and prompt ddf72305 on row 13, not row 1. Same image signature
  in a2. Passing y2 ended with B8 and flag 20h at C.
- Stage 7, text start. k6, l10 and y12 still showed graphics when
  text was required. In y12 port 60h read CLS, Enter and the next
  Alt+Enter, but DOS consumed two 1C0D words and no CLS letters. The
  final window showed prompts on rows 1, 2 and 3. In l10 DOS received
  Enter, l, Enter. Handoff overlapped the next chord. No evidence for
  fixing the graphics predicate.
- Stage 8, text start. l4 and l5 ended in full-screen text. BIOS flags
  28h made both CLS and EXIT Alt combinations. Consumed EXIT words
  1200 2D00 1700 1400 1CF0. No graphics frame was due.
- Stage 8, windowed start. q3 port E down at +1332 ms relative to
  preceding CLS, before the BIOS Alt sequence ended at +1556. DOS
  consumed 2D78 1769 1474 1C0D (xit), also visible in the image.
  y0 yielded xeit and y1 yielded xi, Enter, t, Enter. The DOS window
  stayed active with title 40af62c5. All four uninstrumented window exit
  failures also retained that title. The expected desktop hash dc71b0df
  was correctly rejected. Individual untraced key histories are unknown.

## Recommendations and limits

1. Separate production timing research first. Compare a bounded PIT0
   debt service driven by existing virtual time deadlines with an
   executor-side idle wake for due timer work. Prefer keeping PIT
   accounting in its current owner. Do not duplicate pending IRQs,
   dispatch on another thread, disable idle, globally change Quick
   Events or shorten the keyboard poll by product name. Gate on the
   10 s prompt, idle CPU limit, BDA/IRQ0 progression, EOI and snapshot
   behavior, both CPUs, S25/S28 regressions and Win95/Me audio. Obtain
   approval for production scope and mirror cost before implementation.
2. Separately qualify Alt release after observing the destination
   mode instead of timing it against Enter. Compare port and BIOS
   sequences under contention. Check whether actual interactive use
   reproduces the stale Alt. A harness-only workaround must not conceal
   a production keyboard bug. Do not add extra releases.
3. In the driver, validate typed command echo and after Enter a new
   empty prompt before the next chord or EXIT. Repeated row 1 requires
   proof of intervening input. Keep exact captions and deadlines, no
   replay. Text publication is dirty-driven and cannot assume a blinking
   graphics cursor. Separate WIN startup and desktop failure diagnostics.
4. The six initial WIN timeouts need their own focused startup trace
   before assigning a cause. Do not relax the desktop gate.

Eight checks. Stress timings above measure diagnosis only. No shipping
performance, source size, complexity, API, owner, test mapping, platform
or dependency changes. Used existing targets and isolated parallel
overlays. Earlier task records archived. No production patch, test
patch, release or full qualification. Preserve the S31 release baseline.

## T107 S32 P2 PIT0 scheduling experiments

Research only at 408c7271. Disposable copies under build/s32. No
tracked implementation, test, ABI, snapshot, release or shared path
changes. Parallel reviews examined idle semantics, debt and historical
controls. Release compile commands and the existing runtime and machine
link graphs were reused, replacing only probe objects. No deadline was
relaxed for a pass.

### Candidates and cost

B is the current build in the following tables. The D variants are
alternatives, never stacked. All use the existing executor.

| Probe | Action | Git delta | XP timer.c points +added/-deleted | CC change |
| --- | --- | --- | --- | ---: |
| B | Original | 0 | 12 +231/-9 | 0 |
| C | Skip idle wait while active_int_event exists | platform.c +2/-1 | 12 +231/-9 | +1 |
| D1 | On another wrap with a queued event generate one now and add n minus one | timer.c +2/-1 | 12 +232/-9 | 0 |
| D2 | Replace new quick scheduling with a PIT clock countdown and one request per due service | timer.c +16/-60 | 14 +240/-62 | +5 |
| D3 | After updateCounter in softpc_pit_service, if active_int_event and more_timer_mult, subtract one from that supplement and generate one | timer.c +4/-0 | 12 +235/-9 | +2 |

Compared uninstrumented LF copies with XP SP1 a2f6d7c93
base/system/timer.c using mirror_projection selectedBodies and the
auditor's zero-context Git diff. No other mirror file is needed.
Count decisions in the same preprocessed device translation units,
including short circuits and ternaries. Function count unchanged.
Timer branch tokens 223/223/223/228/225, platform 106/107/106/106/106.
D3 changes service CC 3 to 5. These are deltas, not summed file CC.
No extra persistent allocation. C couples idle directly to a timer
handle and could keep a runnable CPU busy. D2 repurposes the saved
microsecond delay as PIT clocks, a semantic change even with the old
callback present. No legacy migration was validated. D3 preserves the
queued callback, its argument and timebase. It cannot retire the last
queued unit by itself. An additional service can run near a callback.

### DOS pressure

Eight boots per process including the first, stop at first miss.
Concurrent clients on mask 0x1500 started in batches of 18. The clock
starts at the prompt wait after RUNNING and a new frame. Quantiles use
the recorded duration including deadline misses, index floor(0.95 N)
for P95. Record arrivals and generation calls separately from PIC
acceptance. Maximum gap includes wait edges and excludes late observation.
Normal batch has three clients on unrestricted CPUs per build.

| First batch | Misses/waits | Median/P95/max ms | Max gap ms | Idle CPU median/max ms per 2000 | Normal median/max ms |
| --- | --- | --- | ---: | --- | --- |
| B | 2/130 | 2402/4199/10004 | 8942 | 62.5/109.38 | 2031/2047 |
| C | 0/144 | 2038/2849/4122 | 1291 | 70.31/140.62 | 2040.5/2050 |
| D1 | 0/144 | 2232/2876/3919 | 1243 | 46.88/187.5 | 2034/2040 |
| D2 | 0/144 | 2135/3986/5438 | 925 | 46.875/203.12 | 2035/2043 |
| D3 | 0/144 | 2080.5/2775/3619 | 934 | 15.62/78.12 | 2030/2054 |

B clients 13 and 14 remained at Starting MS-DOS at the deadline.
Prompts arrived at 10598 and 19871 ms. The longer case includes
15583 ms between generation calls and 273 accumulated additions.
In B/C/D1/D3 the largest addition count seen entering issueIREQ0
was 273/0/11/7. C rarely encountered an already queued callback
(8 entries versus B 1304 and D3 617). None of the 120 normal waits
missed. In three extra unrestricted runs per B/C/D3 a single injected
175 ms stall in host_release_timeslice after reaching idle gave 0 ms
reported CPU at process accounting resolution in each 2 s sample.
This does not establish a worst case bound for C.

Reverse round on the same mask, D3 then C then B. No misses in
144 waits each. Median/P95/max ms, max gap ms, max queued additions
and median/max idle CPU ms were respectively

- D3 2168.5/2782/3016, 569, 10, 0/93.75.
- C 2072/2508/3651, 1456, 0, 0/156.25.
- B 2067/3734/9153, 7307, 132, 93.75/234.38.

The first batch included concurrent diagnostics during D3. Second
round followed the full-selector runs. Per-process observations are
correlated, so zero misses do not establish zero failure probability.
Win3.1 image SHA-256 still matches P1.

### Historical controls

[T106 S25](../etc/evidence/softpc/m9-t106-s25-pit.md).
Unmodified pit_smoke and irq_smoke plus their SPC386 counterparts
passed 4/4 each for B, C and D3. Covers modes, heavy polling, count
phase after 70000 heartbeats, reload, queued handle reuse, half writes,
masking and archive restore. D1 and D2 passed both IRQ selectors but
failed both PIT selectors at the single initial request assertion
after two heartbeats. No later PIT assertions are credited for them.

A private mode 2 boot floppy installed vector 8 with a word counter
and EOI, masked all other master IRQs and halted between interrupts.
Guest counter deltas in two nominal 1880 ms resume windows follow.
Wall time includes pause rendezvous, so counts need not match P1 exactly.

| Build | 65536 | 16384 | 1024 |
| --- | --- | --- | --- |
| B | 35/35 | 136/137 | 2227/2185 |
| C | 33/36 | 140/140 | 2184/2240 |
| D3 | 34/35 | 136/137 | 2201/2240 |

Earlier probe read only the low byte, excluded. One D2 exploratory
run failed the pause check before measurement. No cause assigned.
Win95 cold boot with 16 MiB and overlay passed sectors 5056/9000/14000
at the following ms. B 5814/7806/11633, C 6036/8136/12311,
D1 5686/7844/12045, D2 5422/7626/11804, D3 5661/7795/11779.
All five read 14680 sectors and the same 640x480 frame band at 30 s.
One sample each, overlapping other diagnostics, not a throughput ranking.

[T106 S28](../etc/evidence/softpc/m9-t106-s28-navigation.md).
Production PCM and MIDI, snapshot.95, saved overlay. Resume 1200 ms,
move (-62,-35), wait 200 ms, double click with 65 ms transitions,
wait 2000 ms, move (122,14), wait 250 ms, Up. Force 175 or 210 ms
on the actual 22050 Hz reactivation, wait 3 s after button release.
All ten runs reused the stream and matched B dialog rows 185 through
349 (RGB SHA-256 prefix 41d3204b2929). No blue screen. D2 issued
only 760/770 generation calls for 8602/8589 elapsed periods across
the run. B and D3 issued about 8600 calls. Saved work and startup
make these totals unsuitable for inferring exact losses. The host
wake granularity cannot guarantee a sub-millisecond service per period.

Additional independent instrumented replays measured master IRQ0
pending peak at ica_count increment and counted accepted IRQ0 at
ica_accept from just before Up to shutdown. Same dialog hashes.

| Probe | 175 ms peak / accepted | 210 ms peak / accepted |
| --- | --- | --- |
| B | 1 / 3630 | 1 / 3619 |
| C | 1 / 3610 | 1 / 3620 |
| D2 | 4 / 442 | 2 / 433 |
| D3 | 2 / 3618 | 2 / 3628 |

The injected delay is after reactivation and before stream handoff.
It models executor blocking, not a real endpoint failure. No forced
calibration corruption, no archived crash replay, no bound on interrupt
nesting, no listening test. Existing S28 estimator reset remains intact.
The peak of two in D3 is a scheduling difference. It does not reproduce
the historical stack fault or prove general safety.

### End-to-end and decision

Unmodified Win3.1 restart selector with uninstrumented object substitution
passed both parallel unrestricted clients per build. B 25.17/25.18,
C 25.33/25.63 and D3 25.50/25.50 seconds. D3 additionally passed
9/9 clients sharing 0x1500 in 31.59, 33.65, 38.88, 38.92, 40.43,
40.99, 41.82, 41.90 and 42.35 s. This includes PIF transitions and
the two returns. It cannot establish that the independent Alt handoff
and typed-command races observed in P1 have been fixed.

Eight checks and next decision. Performance is measured above, including
host idle, guest progress and contention. Do not rank throughput from
overlapping diagnostics. Complexity and size favor C and D3 over D2.
Keep PIT accounting in timer.c, retain a single callback and existing
storage, avoid a second independent scheduler or idle-to-handle coupling.
No new files, ownership boundary or public dependency needed for D3.
Pair any implementation with the existing PIT fixture on both CPUs.
Specifically hold the Quick Event, advance two periods then another
period, service once, prove exactly one supplement is removed, drain
the queue and compare total requests and EOI. Repeat with no new time,
reload and archive restore. Check the callback adjacent to service
with the PIC masked and after unmask. Use the production executor
for end-to-end idle. No new test framework or timeout increase.
Reuse the compiled libraries and isolate probes from release targets.
Both CPU selectors use the shared device implementation. Guest timing
runs used the default Release CPU only. Do not infer a second CPU
guest run or a full release qualification.

Prefer D3 for a guarded implementation trial. Preserve the original
initial dispatch and reload contract. Reject D1 and D2 as tested.
Keep C as a comparator only. Require the targeted conservation and
adjacent-delivery tests before adopting D3. Continue the P1 keyboard
and initial WIN investigations separately. No product change approved.

## T107 S32 P3 supplemental IRQ0 delivery

Approved D3 against 39befd87. The executor already calls
[softpc_pit_service](../../src/dll-softpc/softpc.new/base/system/timer.c#L2498)
when settling the sub-heartbeat phase. After updateCounter, service one
additional earned request while a callback is pending. Decrement the
supplement before dispatch. The callback still owns its original batch and
merges only the remainder. No time is advanced by delivery itself.

### Regression and same-class review

The [PIT test](../../test/dll-softpc/machine/pit_smoke.c#L171) uses the
real ports, masked PIC, archive round trip and actual callback. At
divisor 16384 one heartbeat earns three periods, two earn seven.
The latter leaves four additions before the service. Against the old
timer both pit_smoke and pit_spc386 failed the new three-remaining
assertion, both IRQ controls passed. With D3 all four passed.

- Account one supplement, check the live handle, remaining balance and
  actual PIC count before any callback. Retain the no-supplement case.
- Dispatch the callback next, drain exactly the expected queued work,
  service again at fixed time and check no residual queue or supplement.
- Unmask, accept and EOI exactly three or seven requests, then check no
  extra request. Reload after restore must cancel both sets of requests.
- Preserve the existing real executor restart and two-second idle checks.
  On mask 0x1500, 18 clients completed 144/144 waits, median 2017 ms,
  P95 2453 ms, maximum 3080 ms. Longest generation gap inside the wait
  1374 ms. Median/max idle CPU 46.88/312.5 ms, below the 500 ms gate.

Sweep with rg for active_int_event, more_timer_mult, timer_multiple_ints
and softpc_pit_service under src/app-softpc. One producer issueIREQ0,
one Quick Event callback, one executor service. Keep reprogramming,
initialization, queue binding and archive paths unchanged. No other
channel uses this supplemental IRQ0 mechanism. A behavioral test can
distinguish conservation and progress where a source pattern cannot.
P1 keyboard and initial WIN timing remain separate within S32.

### Historical checks

Repeat P2 overlay protocols with the actual P3 timer. S25 mode 2 HLT
guest resume counts for divisors 65536, 16384 and 1024 were 34/34,
139/140 and 2189/2243. Win95 reached 5060/9004/14006 sectors at
6876/9750/16741 ms during parallel diagnostics. S28 snapshot.95
Recycle Bin Up with production audio and injected 175/210 ms blocks
on real stream reuse gave PIC peaks 2/1 and 3633/3626 IRQ0 accepts.
Both dialog bands matched P2 (41d3204b2929). No blue screen.
These exercise the real guest on SPC486. Dual CPU coverage is the
machine suite. No general interrupt-depth bound is claimed.

Repeat cold boot serially with identical probe and media. At the same
three milestones the old timer took 6490/8785/13650 ms and P3 took
6216/8447/12748 ms. Both reached 14680 sectors with P2 frame band
6a84c52d17cf. Single pair only. Win3.1 media SHA-256 still matches P1.

### Eight checks

1. Performance. See the matching P2 pressure controls and P3 timing
   above. Unmodified restart selector with P3 alone on the same mask
   passed 9/9, 29.72, 30.94, 31.11, 31.96, 32.82, 32.85, 34.74,
   35.57 and 35.57 s. Host load varies. No throughput claim.
2. Complexity. GCC Release preprocessed primary-file bodies, one per
   function plus if, loop, case, ternary and short-circuit decisions,
   including assertion expansions. timer.c 34 functions 128 to 130,
   peak 17 unchanged, service 3 to 5. Both a queued owner and a positive
   balance are required. pit_smoke.c 10 functions 91 to 102, peak 30
   unchanged. Delivery 10 to 20 for the supplement scenario and live
   PIC, pending and drained assertions, main 8 to 9 for reload coverage.
3. Files. Existing PIT port extension and owning machine test, no split.
4. Simplicity. git diff --numstat against 39befd87 gives timer.c +4/-0
   and pit_smoke.c +22/-5. No new state, timer, helper or fallback.
   Same P2 XP projection on the actual file, 12 +231/-9 to 12 +235/-9.
5. Dependencies. Executor still enters PIT via its existing service.
   No direct handle access from Compat or new include.
6. Correspondence. Same two registered CPU fixtures, existing restart
   driver for real idle and overlays for external guest controls.
7. Execution. Reused cached link inputs, isolated measurement from
   release, kept a single writer for the Ninja tree. Serial cold check
   separated concurrent workload noise. No shared tree changes.
8. Consistency. Preserve the timer's phase update and existing PIC
   generation path for both CPU profiles, original XP block placement
   and snapshot fields. Only channel zero owns IRQ0.

### P3 qualification

run-21238-6727 full from app-softpc. Unchanged inner providers reused.
Build/rebuild 9.917/1.922 s, timestamp verified, publication 1.399 s.
114/114 passed without retry or skip (73 units, 21 integrations,
20 checks, including 7 desktop and 3 native audio). Restart 25.2851 s.
CTest 31.63 s, technical wall 54.754 s. Both published EXEs SHA-256
e295911182f1e5bab38e8e4ecc26c159e59eda2925a0e4e49d850f65068a8d07.
Both user INI hashes unchanged. LTO warned about unlocked cache,
single Ninja writer retained.

## S32 P4 keyboard handoff

Owner accepted P3. Baseline c3002ec6. Three parallel reviews traced the
driver, controller and guest handoff. All probes were isolated under
build/s32 with separate process directories and overlays. No tracked
implementation, release, guest or public package changes.

### Distinguishing delivery from readiness

The integration driver enqueues directly on Machine, bypassing host KVM
and Session. It performs five boots and six Alt+Enter switches per PIF
(twelve switches total).
runtime_restart_boot_smoke.c lines 305-332 wait for the expected mode
and prompt prefix. Only the first windowed transition checks a cursor
cycle and the first c echo. A prefix can survive a missed command.
The next transition can begin before DOS finishes the previous command.
Stage 8 desktop can therefore report a much earlier input failure.

The probe compared submitted scans against fresh controller reads
(port 60h, output buffer full), virtualized IN results, BIOS input and
buffer words, frame sequences and prompt pixels or text cells. In 111
input-reaching traces out of 112 in a-f, h and repeat, all submissions
matched fresh reads in order after excluding 55 FA FA controller replies
after the eight WIN key edges. One b process failed before input.
Reading from the controller does not establish consumption by DOS.

- c2, DOSPMPTW.PIF stage 2. Physical 38 1C 9C B8 arrived in order.
  Virtualized IN still returned 38 after the physical B8. BIOS delivered
  2E00 2600 1F00 instead of 2E63 266C 1F73. The prompt remained visible.
- c11, DOSPRMPT.PIF stage 4. The controller read 2E AE while the
  virtualized path was still delivering Alt transitions. DOS received
  266C 1F73 without the leading c. Both fail at the echo check.

These observations locate the race after physical delivery. They do not
independently assign fault to Win3.1 or the emulated V86 path. No basis
to patch keyba.c, base/keymouse/keybd_io.c, ios.c or PIT0.

### Isolated matrix

Each row used 14 concurrent clients restricted to three logical CPUs.
Some batches overlapped other diagnostics. Times in seconds are for
successful whole runs only. Failure counts include unrelated stages.
No retries of keys, no extension of existing deadlines. Each additional
probe observation had its own 10 s bound, process cutoff 144 s.

- H holds Alt until the target mode and prompt check completes. Enter
  make and break occur once. The existing 50 ms interval remains.
- E requires a newer frame in the right mode with complete cls or exit
  before Enter, then a newer row 1 prompt and blank command cells for
  CLS. Text uses cells, graphics uses calibrated glyph hashes excluding
  the cursor. The S31 initial c check remains.
- B requires visible then hidden cursor at each graphics handoff,
  using the actual prompt row (13 or 1). It guards the start of typing.

| Probe | Affinity | Checks | Pass | Min / median / max | Failures |
| --- | --- | --- | --- | --- | --- |
| a | 0x1500 | traced original | 2/14 | 56.53 / 59.79 / 63.04 | 12 desktop |
| b | 0x1500 | H | 9/14 | 33.73 / 53.95 / 57.16 | 3 desktop, 1 launch, 1 before input |
| c | 0x1500 | E | 2/14 | 53.14 / 53.26 / 53.37 | 12 cls echo |
| d | 0x1500 | E repeat | 1/14 | 47.31 / 47.31 / 47.31 | 13 cls echo |
| h | 0x150000 | H E | 1/14 | 34.98 / 34.98 / 34.98 | 13 cls echo |
| e | 0x150000 | E B | 11/14 | 71.18 / 74.73 / 76.90 | 2 cls echo, 1 CLS |
| f | 0x150000 | H E B | 14/14 | 44.03 / 58.33 / 62.64 | none |
| repeat | 0x1500 | H E B | 14/14 | 46.56 / 66.99 / 70.45 | none |
| g | 0x1500 | E B plus per-letter checks | 13/14 | 61.66 / 90.60 / 96.55 | 1 initial WIN |

The d binary did not consume the blink flag and counts only as an E
repeat. H alone retains the weak oracle. The combined runs recorded
336 completed CLS checks. Two concurrent clients on 0x55 using cached
production objects took 26.99 and 28.12 s stock versus 32.19 and
33.36 s with combined driver diagnostics. This includes instrumentation
and observation time. It does not measure product speed or prove a
reliability bound. P3 official restart time was 25.2851 s.

### Controls and disposition

Omit the entire fifth CLS in DOSPRMPT.PIF. Both original runs still
passed (24.87 and 25.36 s). Both combined runs reached the omission
marker and rejected it at stage 6 cls-echo. An earlier echo-only trial
failed before the marker and is excluded. With E B, omitting S failed
at stage 2 cls-echo, omitting the CLS Enter at stage 4 cls-done and
omitting E of EXIT at exit-echo before assigning stage 8. The intact
control passed in 30.31 s. Discarded launch attempts before link
completion contributed no samples.

Recommend H E B in the existing driver only, estimated +45 to +75
and -10 to -20 lines. Ensure Alt release on every failure exit as well
as success (probe teardown alone is insufficient for permanent use).
Bound total waits, preserve both PIFs, busy negative control, mode and
desktop checks. Keep stage diagnostics. No sleeps added for alignment,
guest introspection in acceptance, key replay or per-letter protocol.
Initial WIN, pre-input idle and File/Run launch are separate risks.
Neither host keyboard behavior nor an exhaustive guest fix was tested.

All driver alternatives cost zero XP points and +0/-0 lines. No
production candidate justified. Eight checks cover timing above,
unchanged tracked complexity, single test owner, no shipped probe code,
unchanged dependency direction, direct integration scope, reused cached
artifacts with isolated overlays and symmetric text/graphics assertions.
Media SHA-256 unchanged
2DE4B03A68B1E1AC23D482C3A3402726A853A8520B7ACC370DB694053DFFA3A4.

## S32 P5 driver repair

Baseline ce6cff9d. Reviewed input injection, command, mode, caption and
prompt consumers in tests and tools. The Win3.1 restart integration
driver alone sends consecutive commands through repeated PIF handoffs.
The package test checks VER output and its disappearance after CLS,
native monitor cursor, window state and command results. Input
continuation observes guest bytes and snapshot input observes a color
transition. Queue, decode and hotkey units own event contracts only.
No transfer of assertions or targets. This review concerns the PIF
handoff and repeated prompt problem, not every possible string match.

Applied the combined checks to both PIFs, including all six transitions
each. Use one tap path for WIN and PIF commands. Release Alt after
each accepted press even if the chord or handoff fails. Alt+F still
releases before R. Require the prompt and command in one fresh frame,
then a later cleared row after Enter. Keep the S31 first c check and
the original desktop, boot, generation and idle assertions.

Isolated driver rebuilt against cached production objects. Both
intentional fifth CLS omissions reached the marker and failed at stage 6
CLS echo (28.70 and 28.76 s). With 14 clients per three logical CPUs:

| Mask | Passed | Passing range (s) | Observed guest error dialogs |
| --- | --- | --- | --- |
| 0x1500 | 12/14 | 58.47-86.24 | stage 6 divide by zero or overflow, stage 8 WINOLDAP GPF USER.EXE 0001:0009 |
| 0x150000 | 10/14 | 91.98-100.48 | three stage 8 WINOLDAP application errors and second launch PROGMAN GPF USER.EXE 001C:1335 |

The three generic WINOLDAP frames matched (PPM SHA-256 prefix
FB0C646B45). All six failed runs remain failures. No missing echo or
clear was observed in intact runs reaching these checks. The earlier
instrumented 28/28 cannot establish stability. The first batch
overlapped negative probes. Root cause of guest exceptions is open.
No bypass, timeout increase, automatic retry or guest changes.

Eight checks: stress timing above, driver lexical CC 121 to 130
(function base plus decisions, short circuits and ternaries, peak 25
to 27), one existing test owner, 430 to 448 lines with 17 functions,
no new dependency, integration scope unchanged, cached production
reuse, common text and graphics echo criteria with image-specific
hashes local to the fixture. Production CC and XP delta both zero.

Qualification run-27759-8254 full from app-softpc, unchanged shared
providers reused. Builds 2.715 / 3.981 s, dual publish 1.331 s, both
INI hashes unchanged. SHA-256 of both EXEs
88374f3119659a26da2356df66aa0f7aa485f5d31ed48730fa3e83487a3f3db9.
114/114 passed first try (73 units, 21 integrations, 20 checks,
including 7 desktop and 3 native audio). Restart 31.13 s, CTest
32.51 s, technical wall 58.447 s. No product performance change.

## S32 P6 guest fault investigation

Baseline 6d7d5b98. P5 accepted. Three parallel reviews covered exception
entry, IRQ delivery and driver handoff. P5 retained dialog signatures,
not six CPU dumps. All register values below are NEW observations.
No production, test, image or release changes. Shared ten paths frozen.

### Method and exclusions

Rebuilt only probe objects in build/s32 against cached x86 Release
inputs. Per-process overlays, five boots, both PIFs, no retry or
relaxed P5 assertions. Each batch used 14 clients on three logical
processors (A 0x1500, B 0x150000). Some batches overlapped. Per-process
cutoff 144 s. These are stress exposures, not speed comparisons.
The initial exploratory ring wrapped on ordinary CLI/STI traps and is
excluded. Subsequent stage tags were atomic, with one CPU writer.
The controller did not read guest registers from the test thread.

Probe points in base/ccpu386/c_xcptn.c before dispatch used saved
instruction EIP, selector caches, general registers, CPL, VM, IF, CR3,
instruction and stack bytes by read-only RAM page walk. Count ordinary
V86 traps, privileged CLI/STI, flags and I/O traps separately. Keep
divide faults, unexpected protected GP and page fault context. Segment
not present and demand faults also occur on good runs. "First" below
means first retained abnormal GP or divide, not the first CPU trap.
Probe c_main.c after ica_intack and before do_intrupt for actual vector,
CS:EIP and SS:ESP. M includes physical store values in 9F800-9FFFF.
N and subsequent arms sample stack PTEs there instead. Count aligned
ESP stores separately from the rest. No reliance on PIC isr_depth.
No inference of IRET from EOI. A run of decreasing stack pointers
measures outstanding stack growth, not every intervening instruction.

### First abnormal sites

| Arm and client | Phase | CS:EIP | Linear | Observation |
| --- | --- | --- | --- | --- |
| J1, J6, M12, N2 | first EXIT or desktop | 14E7:674E | 9FD0E | WINOLDAP, P5 frame prefix FB0C646B45 |
| J12 | second PIF, stage 5 | 1517:26DC | 9FC7C | WINOLDAP |
| K8, Now2 | first PIF, stage 4 or 2 | 1517:2627 | 9FBC7 | WINOLDAP |
| K10, M3 | second launch | 176F:155A, 176F:1416 | 9FFDA, 9F1F6 | PROGMAN |
| Pre10 | first PIF, stage 2 | 1517:2627 | 9FBC7 | same instruction site with pre-D3 timer |
| Pre13 | first EXIT | first GP at linear 9FF71 | 9FF71 | later GP at 80008B61, text timeout |

M12 first GP selector error 0, xcode 1 (FAULT_LIMITCHK_SEG_LIMIT),
CPL 3, VM 0, IF 1, CR3 001DC000, CS base 995C0, SS:ESP 14C7:1C24,
DS=ES=14C7. Code 00800000EC0A0000681A3000760A3000. Stack prefix
A9561000361C2C08C7143C1C. N2 hit the same CS:EIP and SS:ESP with
different bytes 000027710080982A0280280078800232. Now2 first GP
1517:2627, SS:ESP 14C7:1A40, CR3 001DC000, xcode 1, bytes
80982A02802800788006320000906D00. Displayed USER.EXE addresses
are not reliable substitutes for first exception coordinates.

### Physical overlap and causal controls

1. The PIF VM and Windows desktop map different physical frames at
   linear 9F000. In M12, during the PIF, PTE 317067 selected 317000.
   The VMM used the adjacent lower stack page at linear 806A5000.
   N2 independently read the stack PTE 9F067 and low PTE 317007.
2. In M12, 72 successive vector 50h entries at 0028:80022A98
   stepped ESP down by 44h bytes per entry, 806A6E94 to 806A5BB8.
   All fell in one GetTickCount bucket, not proof of zero elapsed time.
   The ring-0 call at 0028:80006D8A pushed 80006D90 at 806A5D0C,
   physically 9FD0C. On desktop return the low PTE was 9F027.
   The GP instruction began at physical 9FD0E, bytes 00 80 matching
   the high half of that return address. This was not a missing key.
3. In Now2, 73 consecutive IRQ0 entries at that same return site
   descended from 806A6E28 to 806A5B08. The quick callback count rose
   520 to 591 while supplemental D3 deliveries remained at 14.
   PIC pending was only 2 at the first and 1 at the last acceptance.
   Pre10 had 80 IRQ0 accepts over a similar descent, callback count
   419 to 496 with no D3. A low pending count alone cannot demonstrate
   safe interrupt spacing. The pre-D3 object does not remove the defect.
4. The mechanism is rapid timer catch-up while the guest re-enables
   interrupts before unwinding. The stack can spill into a page later
   executed by Win16. Some successful runs also reached the page.
   A spill need not hit subsequently executed bytes. Which timing,
   stack and code location coincide determines the visible result.
   No evidence here requires changing normal TLB translation, keyboard
   delivery, opcode semantics, or the P5 command checks.

### Batch ledger

| Arm | Mask | Passed | Other observations |
| --- | --- | --- | --- |
| J | A | 10/14 | three GP, one visible prompt handoff timeout |
| K | B | 12/14 | two GP |
| M | B | 11/14 | two GP and one initial WIN timeout |
| N | A | 13/14 | one GP |
| Pre | B | 11/14 | 39befd87 timer only, two GP and one initial WIN timeout |
| Now | A | 11/14 | current timer, one GP and two initial WIN timeouts |
| Again | B | 13/14 | same Now EXE, one idle CPU rejection before Windows |
| Cap | B | 14/14 | one pending IRQ0, max same-site descent 52 accepts |
| Pace | A | 13/14 | existing XP spacing switch on, max descent 15, one handoff timeout |
| Last | A | 11/14 | same Now EXE, two GP and one stack fault |

Last4 PROGMAN GP 176F:1554 at 9FFD4. Last10 WINOLDAP GP 14E7:5686
at 9EC46 with minimum observed VMM IRQ0 ESP 806A4C94. Last9 PROGMAN
stack fault USER.EXE 0019:0961, first SS exception at 06CF:0961
(linear 9E001, SS:ESP 1767:1F22, xcode 1, bytes FF76109ACB021701).
These two adjacent-page sites were outside the physical write probe.
Do not infer a physical mapping from the linear address alone.

The original divide dialog did not recur. The exact P5 USER.EXE
0001:0009 and 001C:1335 dialogs were not established as matches.
Thus a shared failure mechanism for a reproduced subset is supported.
A single root for all six historical cases remains unproved. J/K and
M/N used different probe costs. No claim about incidence or speed.
An idle rejection in Again had no Windows trace. No retries counted
as passes. The P5 keyboard and readiness failures remain distinguishable
from a modal fault. The installed image hash still matches P4.

### Decision and projected XP cost

Selected XP SP1 a2f6d7c93 bodies, zero-context Git diff, probes removed.
P6 itself has zero mirror delta. Diagnostic candidates only:

| Choice | Per-file XP points and lines | Decision |
| --- | --- | --- |
| Revert D3 | timer.c 12 +235/-9 to 12 +231/-9 | Reproduced, loses idle service |
| Cap master IRQ0 pending at one | ica.c 9 +70/-8 to 10 +71/-9 | Suppresses bursts but merges ticks and couples PIC to a device |
| Enable existing hack_active | timer.c 12 +235/-9 to 13 +236/-10 | Suppresses deep descent but merges requests and adds a callback with lifecycle and archive obligations |

Prefer a separate isolated experiment on spacing at the existing
timer_multiple_ints producer. Preserve the PIT phase, pending count,
idle progress and guest-independent behavior. Measure effective CCPU
work between callbacks and do not keep generating a fresh burst on
every quick queue dispatch. Compare against a single paced producer
that also accounts for supplemental service. Do not use a PC address,
stack threshold, BIOS mode or Windows version in the product. Budget
one timer.c hunk, approximately 3-10 changed lines for a first
spacing-only probe. Exact XP delta needs a concrete implementation.
A new deferred state would require a separate snapshot and teardown
review. Do not promote either diagnostic switch as a patch.

Require simultaneous IRQ0 accept, EOI, matching IRET, callback spacing,
stack low-water and page write evidence, including the adjacent page,
and a first divide operand trace. Repeat both PIFs and the idle control,
SPC386/486 PIT contracts, Win95 boot and MIDI plus notification sound,
WinMe audio and time drift before any implementation decision. No
tracked code means no change in CC, interfaces, dependencies, test
ownership, layout, or production performance. Reused cached objects,
kept all diagnostics outside src/test and did not run publication.

## S32 P7 IRQ0 pacing

Research only on e7a11cb9. No checked-in product, mirror, fixture,
configuration or release changes. P7 labels below are local to this
experiment. All variants retain P3 D3 idle service and the existing
PIT reload, counter and snapshot code.

### Isolated alternatives

XP SP1 a2f6d7c93 timer.c, selectedBodies and Git zero-context diff
without probes. CC counts decisions including the expanded max ternary.
The same two functions remain in all builds.

| Probe | XP coordinate and change | XP points and lines | CC generate / multiple |
| --- | --- | --- | --- |
| Current | P3 plus P5 driver | 12 +235/-9 | 3 / 3 |
| C | 456 enable hack_active | 13 +236/-10 | 3 / 3 |
| D128 | 2232 bound repeat delay below by host_calc_q_ev_time_for_inst(128) | 12 +236/-9 | 3 / 4 |
| D512 | Same with 512 | 12 +236/-9 | 3 / 4 |
| D-half | 2232 max of stored delay and initialCount * 1000 / (2 * 1193) | 12 +235/-9 | 3 / 4 |

D-half uses TIMER_CLOCK_NUMER and TIMER_CLOCK_DENOM from the initial
queue calculation. The one-line probe replaces an already changed
statement retaining active_int_event. A multiline version needs its
own line count. No new state, callback, owner, lock or archive field.
Only the next timer_multiple_ints requeue changes. The first request,
first queue delay, sub-heartbeat supplement and already pending PIC
requests remain independent. Existing max_backlog still limits debt.

C gates timer_generate_int and consumes suppressed requests. Its
15000 goes through Quick Event calibration. It cannot be interpreted
as 15000 retired instructions. The new live callback
timer_no_longer_too_soon also lacks corresponding cancellation on
reload and archive registration. D128 and D512 use inverse calibrated
time, subject to rounding and recalibration. D-half scales with the
guest frequency but quantizes to microseconds. No hard lower bound
on CPU progress between PIC accepts follows from any of these.

### Win3.1 pressure

Cached GCC x86 release SPC486 objects, private relink, original P5
assertions including idle guard and both PIFs. 14 processes per
batch. A = affinity 0x1500, B = 0x150000. Independent batches overlapped
other diagnostics. No run discarded. Times in seconds for runs
reaching Windows, including subsequent failures. Peak is the longest
run of vector 50h at 0028:80022A98 descending by 68 bytes, after
initial WIN. Spill counts runs with traced stack stores in 806A4000
through 806A5FFF matching physical page 9E or 9F. The trace is
selective and cannot establish absence of all memory corruption.

| Variant / affinity | Pass / 14 | Idle failures | Peak | Spill | Min / median / max |
| --- | --- | --- | --- | --- | --- |
| Current A | 14 | 0 | 2 | 0 | 53.6 / 75.5 / 79.6 |
| Current B | 14 | 0 | 59 | 0 | 52.9 / 64.7 / 74.9 |
| C B | 14 | 0 | 17 | 0 | 59.4 / 72.7 / 79.3 |
| C A | 13 | 1 | 21 | 0 | 55.3 / 91.9 / 93.1 |
| D128 B | 13 | 0 | 83 | 4 | 48.2 / 67.7 / 78.4 |
| D128 A | 10 | 0 | 119 | 9 | 51.8 / 70.0 / 79.0 |
| D512 A | 12 | 2 | 27 | 0 | 57.0 / 66.8 / 69.0 |
| D512 B | 13 | 0 | 3 | 0 | 57.7 / 92.7 / 98.7 |
| D512 B with callback trace | 14 | 0 | 2 | 0 | 42.5 / 64.7 / 68.2 |
| D-half A with callback trace | 14 | 0 | 2 | 0 | 57.5 / 60.7 / 63.5 |
| Current A with callback trace | 14 | 0 | 6 | 0 | 65.7 / 69.1 / 71.5 |
| D-half B with callback trace | 14 | 0 | 7 | 0 | 36.2 / 70.0 / 74.4 |

Additional traces recorded timer_multiple_ints entry before generation.
For consecutive callbacks with previous argument above one, minimum /
median CCPU tick-site deltas were 915/17654 (7925 pairs current A),
512/512 (8357 D512 B), 1000/1000 (8890 D-half A), and 8/9368
(6466 D-half B). In B worker 1 phase 105, records 1861-63 had
arguments 2,2,1 and stored delay 10000, gaps 8 and 8. These are
tick sites including idle handling, not retired instructions or
a guarantee of equal service intervals. Independent runs were
not paired at identical calibration. The trace changes timing.

Current B worker 8 went 59 deep with 59 EOIs and no intervening
matching IRET, repeat count 820 to 877, supplement fixed at 12.
D128 A worker 1 went 119 deep from 806A6E94 to 806A4F3C over 19819
QUICK_EVENT_TICK sites, 367 to 484 callbacks and supplement fixed
at 24. Pending at the ends was 2 then 1. First matching IRET after
the descent restored 806A4F3C, then 806A4F80. Of traced low-stack
writes that run, 2122 went to page 9F and 156 to **9E** (PTE 9E067).
All five D128 failures had spills. Two GP and one SS were observed.
The other eight spill runs completed. Neither one-to-one causation
nor reproduction of every original fault follows.

D512 A worker 8 drained an existing PIC backlog of 27 down to 1,
27 EOIs with repeat count fixed at 1097, supplement fixed at 25.
Even a spaced producer does not pace interrupts already in the PIC.
D512 B worker 10 timed out on CLS echo with just "cl" visible.
No matching spill or guest exception there. Keep it separate.
Idle guard failures happened before either PIF, not guest crashes.

### Historical checks

Relinked the unchanged PIT and IRQ selectors for both SPC386 and
SPC486 against each private timer object. Current and all three D
candidates passed 4/4 each. C passed IRQ only on both, failing
pit_smoke.c line 107 on dispatch progress. Do not credit later
assertions to C. The remaining workloads used SPC486.

Mode 2 HLT floppy with guest vector 8 counter and EOI, two 1880 ms
resume requests per divisor. Win95 16 MiB cold overlay boot shows
ms at 5056/9000/14000 sectors. Win95 snapshot Up employed the P2
175/210 ms 22050 Hz reactivation delays. Cells show peak pending /
accepted since Up. Me used a 12 s snapshot resume, showing BDA
046C low-word delta / IRQ0 / MIDI messages.

| Variant | 65536 | 16384 | 1024 | Win95 boot | Up 175 | Up 210 | Me |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Current | 36/35 | 140/140 | 2245/2234 | 6069/8202/12387 | 2/3612 | 1/3626 | 221/12121/1033 |
| D128 | 34/36 | 140/140 | 2235/2244 | 5550/7839/12363 | 2/3601 | 2/3624 | 221/12122/1033 |
| D512 | 34/36 | 140/140 | 2229/2247 | 6215/8658/13671 | 2/3585 | 2/3596 | 221/12116/1033 |
| D-half | 35/35 | 144/140 | 2240/2237 | 5751/7870/12452 | 2/3619 | 2/3632 | 221/12127/1033 |
| C | 34/35 | 140/139 | 378/373 | 7179/9345/13625 | 0/0 | 0/0 | 0/0/34 |

All ten Up runs actually injected the delay and matched the historical
dialog RGB digest prefix 41d3204b2929 on rows 185-349. Each accepted
26144 PCM samples. Current and D sent 244 MIDI messages per run, C
only 36. C cold boot reached the milestones but both restored guests
had zero accepted IRQ0 during observation. Its executable returned
success on the weak frame/audio checks, so the counters are decisive.
The missing latch restore is a concrete lifecycle risk. No claim
that it alone accounts for each stall. The Me window had MIDI but
no accepted PCM in any variant. BDA is a proxy, not a clock drift
certification. No listening test. Cold boots are one sample per
build with varying contention, unsuitable for speed rankings.
Overlay media, write exclusion on historical hard disks, Win3.1
image digest unchanged from P1.

### Recommendation

Reject C and D128. Keep current production. Prefer D-half for a
controlled follow-up over a constant tied to this emulator's work
rate. First reproduce identical long executor stalls with the same
reload, clock phase and calibration and log active debt, suppressed
work at max_backlog, PIC backlog, EOI and return progress. Compare
D-half and D512 at the same loads, including the outstanding divide
and USER cases. Require stable catch-up and no starvation at high
rates. A unified dispatcher for supplemental and regular requests
would also need to preserve immediate idle service and count once
across cancellation and restore. No such rewrite was tested or costed
as a one-line change. No new pending flag, PIC clamp, guest special
case or relaxed driver timeout recommended.

Eight checks: pressure and historical results above, CC and scale in
the projection table, timer ownership preserved, no duplicate state,
dependencies unchanged, private probes reuse the P5 fixture and
existing PIT/IRQ tests, cached objects shared between isolated links,
same policy on both CPU builds. No permanent test, interface or
runtime changes. No full product delivery for this research packet.

## S32 P8 focused pacing verification

Decision: reject the P7 one-line D-half candidate. Keep production
unchanged and defer a larger redesign. The corruption risk from P6
remains open. Do not substitute a larger fixed delay or a PIC clamp.

### Guest replay

Private relinks on f16bc432 retained both PIFs and all P5 assertions.
Twelve SPC486 processes per build, affinity 0x150000 current and
0x1500 candidate. At the tenth qualifying vector 50h in a launch
phase, block the executor for 175, 350 or 550 ms by worker index
modulo three. Not all phases lasted to the trigger. Current received
8/8/8 injections, D-half 5/8/7. Twelve current and eight candidate
runs received both injections. All 24 runs passed, no target stack
spill. Times min/median/max were 39.97/55.66/59.93 and
45.47/69.82/74.03 seconds. Unequal trigger counts, host scheduling
and instrumentation preclude speed or reliability rankings. Media
digest matched P1. P7 historical controls still describe this candidate.

Current had 10852 master IRQ0 accepts and EOIs after initial launch,
D-half 15877 each. Maximum consecutive 68-byte descent at the P6
site was two and five. Candidate worker 7 drained five pending down
to one with supplemental count fixed at 42 and callback count at 896.
Producer spacing has no control over that debt. Neither run reproduced
the prior divide or exact USER fault. No new failure attributed to
those instructions.

### Eight tick sites

Minimum repeat gaps were 366 current and 1000 D-half over 1732 and
5183 eligible adjacent pairs by P7 criteria. No new eight-site pair
in the real guest. Separately used the existing Quick Event restore
interface with an empty queue, calibration_usec 10000, real 8, ideal
1000 and host jump restart 1000. The two integer conversions in
quick_ev.c yield 10000 * 1000 / 10000 * 8 / 1000 = 8. Mode 2 divisor
23860, two heartbeats, both CPU builds and both policies produced
four successive countdowns of eight before zero. This demonstrates
a sufficient mechanism, not the historical ratio, which P7 did not
record. A time floor cannot promise a minimum instruction count.

### Conservation counterexample

Extended only a disposable copy of pit_smoke. Reused its reset, clock
freeze and mode 2 setup plus real Quick Event countdown, PIT, PIC,
acknowledgement and EOI. Existing PIT assertions passed first.
The private getIdealTime clock supplied a controlled remainder.
For 1200 ideal heartbeats of 54925 us (65.91 s), group the first
4 or 10 of every 200 into a single stall. On each grouped tick supply
the number of remaining grouped ticks times 54925 us, then zero.
Skip countdown work until the last grouped tick. Outside the stalled
interval use 25, 50 or 100 percent of 5492 countdown units per tick
with the initial ten-us conversion. These percentages are synthetic
budgets, not measured host utilization. Use divisors 1024, 16384,
23860 and 65536. Repeat without supplemental service and with one
softpc_pit_service call per non-skipped iteration. No simulated
sub-tick wakes beyond that call, adaptive recalibration or guest ISR.

Mask the master, dispatch due events against each budget, then drain
remaining timer callbacks without further PIT time. Unmask IRQ0 and
acknowledge until empty. Every final PIC count matched the number of
accepts. Expected periods are floor(1200 * 54925 * 1193 / 1000 /
divisor). Both CPU builds gave byte-identical ledgers per variant.
Each of the two service schedules had 24 cases per build per policy.
Current preserved counts throughout. D-half missed six cases without
supplement and the following three with supplement, all at 25 percent.

| Divisor | Group | Expected | Current before drain / final | D-half before drain / final |
| --- | --- | --- | --- | --- |
| 1024 | 4 | 76787 | 74667 / 76787 | 39822 / 57268 |
| 1024 | 10 | 76787 | 72394 / 76787 | 38610 / 56056 |
| 16384 | 10 | 4799 | 4636 / 4799 | 3440 / 4531 |

A separate SPC486 replay counted discarded requests at both backlog
clamps in timer.c. The totals were 19519, 20731 and 268 respectively,
exactly the three deficits. All other cases with supplemental service
discarded zero. The losses occur before the PIC. At divisor 1024
the 15-second limit is 17478, with 17446 still due at final drain.
This is a controlled capacity
limit, not an observed Win3.1 loss rate. At 50 and 100 percent both
policies preserved counts after draining. In a control with separate
heartbeats and only countdown work withheld the ledgers agreed,
including some common low-budget losses. Representing elapsed time
in the first grouped tick matters.

### Scope and audit

No additional implementation recommended within this budget. Reopen
only with a reproducible user case or a design preserving both debt
and safe delivery. No change to tracked src/test, XP deltas, CC,
state or ownership, component dependencies, test scope or interface
symmetry. Reused cached inputs and existing checks, isolated all
fault injection, collected timing and counter evidence, no release.

## S32 closure

Owner accepted P1-P8 through a84f729a. P3 timer service and P5 test
handoff retained. P6-P8 were isolated probes. D-half rejected. Guest
stack corruption risk remains in the [ledger](../states/TODO.md).
No shared component changes. T107 remains open.

## Follow-up on initial WIN startup

After S33, an isolated probe at 1fb0be1c measured the first Program
Manager and Main caption match after WIN, before either PIF. It kept
the 15 s deadline and counted late matches as failures. The installed
image hash matched P1 before and after the runs.

| Instances | Logical CPUs | WIN start | Median s | Maximum s | Misses |
| ---: | --- | --- | ---: | ---: | ---: |
| 3 | unrestricted | staggered | 1.18 | 1.18 | 0 |
| 18 | unrestricted | synchronized | 1.52 | 1.66 | 0 |
| 18 | 3 | staggered | 7.86 | 10.43 | 0 |
| 18 | 3 | synchronized | 6.00 | 7.56 | 0 |
| 18 | 1 | synchronized | 16.44 | 18.65 | 11 |

At timeout the 11 late processes had received a median 719 ms of CPU
time, compared with 1141 ms to match in the three-instance control.
Nine last samples showed incomplete graphics and two had no graphics
frame. All 11 published further frames and matched by 18.65 s without
input, wake-up or retry. CPU contention explains the reproduced delays.
The six original q misses lack equivalent traces and remain unattributed.

The owner accepted this investigation and retired the startup item.
Production code, test deadlines and the separate IRQ0 item are unchanged.
