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
test of firmware completion alone. See the [driver](../../test/integration/app-softpc/runtime_restart_boot_smoke.c#L158).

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

The chain is [PIT wraps](../../src/app-softpc/softpc.new/base/system/timer.c#L1784),
[issueIREQ0](../../src/app-softpc/softpc.new/base/system/timer.c#L1929),
[timer_multiple_ints](../../src/app-softpc/softpc.new/base/system/timer.c#L1892),
[quick queue](../../src/app-softpc/softpc.new/base/system/quick_ev.c#L550)
and [CCPU countdown](../../src/app-softpc/softpc.new/base/ccpu386/c_main.c#L476).
Once active, the pending callback collects later wraps instead of
issuing another immediate IRQ0. Its nominal time is converted to CPU
progress. Repeated samples at F000:E83F are the INT 16h keyboard poll
stub (bios4.rom offset 082E onward), consistent with
[empty keyboard polling](../../src/app-softpc/softpc.new/base/keymouse/keybd_io.c#L1440)
and [idle yielding](../../src/app-softpc/softpc.new/base/system/idetect.c#L250).
Time-based interrupt delivery can therefore starve while the CPU makes
little progress. This explains the long gaps without requiring stale
generation, a stopped machine or a missing host clock. No internal
trace is available for the historical S31 t3 or unmodified a8.

## Mode and desktop

[Roundtrip](../../test/integration/app-softpc/runtime_restart_boot_smoke.c#L290)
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
