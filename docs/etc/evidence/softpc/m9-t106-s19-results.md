# M9 T106 S19 follow-up

Follow the [P1 findings](m9-t106-s19-audit.md) at 3208764a.
Disposable probes use the cached x86 Release compiler and linked objects.
Times are QPC stage measurements. Each production adoption follows a
successful isolated comparison. The final release covers all four decisions.

## P2 — Window text preflight

In the VGA fixture alternate the old and new Machine driver on identical
80×25 frames with height 16. Six blocks of 3000 complete text copies each.
Compare both cell buffers and check both frame contracts. Microseconds
per call, in run order within each variant.

- Old 19.6898,17.8048,19.3446,20.5203,16.1038,18.5612. Median 18.9529.
- New 14.7862,13.8644,16.3373,16.4978,12.2225,11.4683. Median 14.3253.

Driver rejects unsupported heights before decoding cells. Emulator retains
both complete checks. VGA passed with 256 attributes, height 0/17/24/32,
rejection at 33 without production, variable rows and independent outputs.
An initial disposable test used an untagged union pointer as a frame kind.
Use the public frame discriminator. Compile driver and fixture separately
to avoid XP macro substitutions. No changes to graphics or invalidation.

## P3 — identical VGA font banks

Gather a bank once per frame for equal selectors and copy the padded
output. Both buffers remain independently owned. No reuse across frames.
Reset-machine comparisons against the linked original and independent
expected bytes covered 8×8 selectors and heights 0–33 (2176 cases per
CPU), guard bytes, metadata and changed glyphs. The permanent test
poisons the secondary bank before collecting equal selectors.

Height 16, one warmup then eight alternating 5000-call batches. Median
µs per pair for identical selectors fell from 6.3909 to 3.4832 on SPC486
and 6.1469 to 3.4103 on SPC386. Different selectors were 6.3615 to
6.2925 and 6.3064 to 6.1306 respectively. Treat the latter as noise.

## P4 — bounded tone synthesis

Use PCM query before generation, then the actual accepted prefix for
phase and original request for waiting. Position-based phase has no
loop-carried dependency. Maximum numerator 47999 + 511 × 20000 fits
the existing unsigned width. No pending sample buffer or new Lib API.
Check frequencies 10–20000 Hz with room cycling 0–512, samples and phase.
Cover query failure, less accepted than advertised, zero room, stop
during wait, finite onset and reset. Audio failure, first tone and first
delivery passed. Both VGA profiles passed after P2 and P3.

Nine rotated 12000-call batches on a controlled FIFO. Median µs per
submission for original, independent phase alone and final including
query were 0.991/0.878/0.900 for 48 frames, 3.545/2.029/2.084 for
512 and 3.582/1.977/0.925 with 60 free. The query has a small cost
without pressure. The existing worker with a silent rate-limited sink
draining at most 48, 480 or 1024 samples produced identical 48000-sample
440 Hz output. Median synthesized counts fell from 467888, 51424 and
70016 to 48000 each. Median producer cycles fell from 17.47/1.76/1.30
million to 14.12/1.24/0.78 million respectively. This controls pressure
and does not estimate its frequency on a physical audio device.

## P5 — ordered XS batches

Search across 4096 bytes of ordinary guest RAM on the paused executor
through command_provider_smoke. Use non-matching 1, 8 and 32 byte patterns.
Two processes per version in candidate, baseline, baseline, candidate
order, four scans per pattern per process with alternating pattern order.
The temporary executables used separate translation units and the actual
protocol, command parser, machine and memory reader. Elapsed ms below.

| Pattern | Before | After | Medians | Requests |
| --- | --- | --- | --- | --- |
| 1 | 146.95,148.07,163.53,164.29,163.94,146.63,168.84,137.50 | 3.92,3.91,4.96,3.91,5.82,5.56,4.55,5.34 | 155.80 → 4.75 | 4096 → 128 |
| 8 | 145.17,152.66,167.84,147.96,155.24,138.22,183.27,157.90 | 5.44,4.38,5.82,6.06,5.27,5.58,5.08,5.75 | 153.95 → 5.51 | 4089 → 128 |
| 32 | 150.71,162.59,155.50,128.17,167.85,157.41,166.24,166.32 | 6.65,6.01,6.94,7.03,7.25,7.59,7.81,8.07 | 160.00 → 7.14 | 4065 → 128 |

XS formats matches. The x86 adapter compares up to 32 consecutive
windows and returns a bit mask through the existing copied response.
Each window goes through softpc_machine_debug_memory with the original
size and order. No speculative extra reads or device cache. The lease
is checked once per batch, so the unit of cancellation grows from one
to at most 32 windows. The control thread serializes paused commands.
Downstream x86 adapters importing this update need SEARCH_LINEAR and
the windows field. No change to the opaque Emulator transport.

The old command_report_access resets output on access failure, even
after a match. Keep the same error and first failed window. Isolated
linear and real command fixtures covered overlapping matches, bit 31
and next batch, final linear address, invalid widths of the batch,
noncontiguous page mappings, a failed second window after a match,
zero response size and untouched caller output. The video comparison
at B8000h checked all pattern lengths 1–32 against 32 ordered individual
reads each. It proves equal masks for that fixture, not every VGA mode.
XM, instruction decoding, physical dispatch and snapshot format stay
unchanged.

## Combined review

- Performance numbers are stage timings for the stated workloads.
  No claim about normal guest frame rate or disk throughput.
- Lexical estimate across changed C and header files against 3208764a,
  counting function entry, if, case, loops, ternary and short-circuit
  operators outside comments and strings. Production 1072 → 1087,
  peak 30 → 31 in the debug switch. By P, changes are 0, +1, +2 and
  +12. Tests 939 → 956, peak 43 → 44. The bounded request needs range
  checks, iteration and match decoding. No alternate scalar XS path.
- No source file splits or merges. One new private function owns the
  batch. Driver and Compat own their local reductions.
- Git numstat for six production C/header paths +62/-44, five test
  paths +75/-4. No new allocation, persistent cache or snapshot state.
- Only x86-debug and its tests changed among shared packages. Manifest
  hashes refreshed. No reverse dependency, XP or template delta.
- Driver and font regressions belong to vga_frame_smoke, speaker cases
  to audio_failure and audio_first_tone, protocol coverage to
  linear_smoke and command_provider_smoke. Reviewed adjacent consumers
  of frame validation, font extraction, speaker enqueue and linear reads.
- Parallel investigation and sequential integration reused cached objects,
  with one final package qualification. Disposable probes and media stay
  separate from the deliverable. No native Linux qualification.

## Delivery

P2 084c9a8c, P3 2e43c586 and P4 48315386 preceded this final P5.
Two cached x86 Release builds refreshed the timestamp and rejected a
stale publication. 215 background cases in 447.20 s and eight serial
desktop/audio cases in 17.97 s all passed on the first qualification
run. Passing names matched all 188 unit, 19 checks and 16 integration
cases. The Types layout selftest used 171.57 of 180 seconds. Both
published copies matched the candidate dated Dec 17 2026 09:41:18.

SHA-256 `285479b0fd741819f776b79202f95012a690daec7314d9e7d71e1a06e76fd5c3`
