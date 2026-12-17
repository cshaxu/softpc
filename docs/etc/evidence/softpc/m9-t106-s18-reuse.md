# M9 T106 S18 P1 — repeated work

Baseline a0f21724. Follow the [S17 inventory](m9-t106-s17-reuse.md)
in A1–A4 order. Windows x86 Release, GCC, QPC wall time. Disposable
comparators used the configured test compile and link commands.
Times describe the indicated stage only. No whole-VM speedup inferred.

## Measurements and controls

### A1 — visible RGB validation

The window publication path still checks geometry, capacity and every
visible pixel. OR all visible values before checking the unused byte.
No change to text or padding. A malformed early pixel now costs a
full scan. Compare the baseline and new inline validators on identical
frames with three padding pixels per row. Reject corruption at start,
middle and end, accept nonzero padding. Six alternating blocks of 400
validations, microseconds per frame.

| Frame | Before | After | Medians |
| --- | --- | --- | --- |
| 640×480 | 332.60,342.12,367.03,361.00,356.18,364.23 | 167.16,167.05,167.50,169.54,169.33,164.93 | 358.59 → 167.33 |
| 1024×768 | 914.21,845.52,763.96,936.46,682.75,806.66 | 422.80,422.64,433.44,439.13,443.78,455.21 | 826.09 → 436.285 |

Restore each real snapshot in a separate overlay fixture. Run for five
seconds, stop and destroy. The probe replayed both validators 16 times
per produced frame in alternating order while background tests ran.
Both accepted every 640×480 frame. ME (17 frames) averaged 265.697 →
160.707 µs, 95 (12 frames) 296.664 → 160.733 µs. Source directory file
names, sizes and modification times remained unchanged. These short
instrumented runs do not measure frame rate.

### A2 — overlay page installation

Compare the S17 archive replay with the same load into fresh overlays.
Base SHA-256 verification still precedes page application. Check all
restored page contents. Page installation only, milliseconds.

| Archive | Backing reads / bytes before → after | Before | After | Medians |
| --- | --- | --- | --- | --- |
| snapshot.me | 73 / 299008 → 0 / 0 | 0.884,0.452,0.481 | 0.3393,0.1080,0.1513 | 0.481 → 0.1513 |
| snapshot.95 | 129 / 528384 → 0 / 0 | 1.366,0.811,0.866 | 0.3324,0.1369,0.1423 | 0.866 → 0.1423 |

A new page needs the base only for a partial overwrite. Use the actual
logical length at EOF. Both fill and write share this rule. The mixed
extent regression expecting two edge reads failed on the old path.
Also reject backing reads in a full overwrite control. Preserve neighbor
data and direct write vs fill flush behavior. No digest reuse across loads.

### A3 — PCM FIFO

Use the same copy operation in both directions. One contiguous transfer
or two at wrap. Keep lock, accepted count, epoch and worker ownership.
Compare ordered samples and guards at all 4096 head positions for mono
and stereo, 14 lengths from 0 through 1024, 114688 combinations with
both copy directions. Four alternating blocks of 8000 copy round trips
of 511 frames at offsets 100 and 3900. Microseconds per pair exclude
synchronization and device playback.

| Channels / wrap | Before | After | Medians |
| --- | --- | --- | --- |
| 1 / no | 6.7602,7.0323,4.6138,5.1652 | 0.0780,0.0745,0.0753,0.0730 | 5.9627 → 0.0749 |
| 1 / yes | 6.8014,4.8004,5.1232,5.6555 | 0.1467,0.1454,0.1292,0.1329 | 5.3894 → 0.1392 |
| 2 / no | 5.5763,4.7141,4.9489,5.7276 | 0.0959,0.0951,0.1287,0.1275 | 5.2626 → 0.1117 |
| 2 / yes | 5.9559,4.9326,4.0905,5.5240 | 0.2140,0.1570,0.1500,0.1504 | 5.2283 → 0.1537 |

### A4 — fixed graphics notice

Product registers the static UI notice with the new fourth argument
of `emulator_machine_set_console_status_source`. Downstream callers must
choose fixed or dynamic at registration before starting the executor.
Machine retains the published Console slot for consecutive graphics.
Text and run changes use existing publication invalidation. Each window
frame is still validated and published. Exercise detach, reattach, cold
restart, text transitions, absent frames and dynamic callbacks.

Four alternating runs of 5000 successful 4×4 graphics publications
with the 80×25 UI notice. Dynamic control calls the producer 5000
times, fixed calls once. Microseconds per publication were
5.302,6.308,5.969,5.620 vs 0.170,0.165,0.178,0.176.
Median 5.7945 → 0.173. This isolates notice cost on tiny frames.

## Seven-area review

- Performance measured above. Sweep included window and Console producers,
  both storage operations, both FIFO directions and registration sites.
  [Seven open groups](m9-t106-s17-reuse.md) remain for the next review.
- Approximate cyclomatic sum across touched C and header files, counting
  function entry, if, case, loops, ternary and short-circuit operators
  outside comments and strings. Production 660 → 665, maximum 39 unchanged.
  Window unchanged, Storage +3 for direct and overlay handling, PCM +1 for
  bounded spans, Machine +1 for source policy. Tests 628 → 637, peak 47.
- No source file splits or merges. Page initialization stays in Storage,
  sample order in Audio, validation in KVM Window, reuse in Machine.
- Six production C/header files +76/-63, six tests +70/-4. One more
  private function overall. No new frame store or secondary audio path.
- One registration option across Product and Machine. No reverse
  dependency or new Lib API. No XP, template, format or guest changes.
- Owner regressions in kvm_frame_copy, storage_read,
  storage_file_writer_binary, pcm/stream, machine_wait and
  product/composition. Additional UI composition and media snapshot checks.
- One release qualification shared by all four changes. Reuse cached
  objects and registered fixtures. Keep probes outside the product and
  remove them after recording results. Native Linux untested.

## Qualification

Two cached x86 Release builds refreshed the product object. Stale
publication rejected as expected. Eight focused passes. First background
run passed 214/215 in 336 s. The link check uses the Git inventory and
missed three new documents before staging. Stage new links and targets
before qualification next time. Reran that check successfully after
staging without changing any build input. Eight serial desktop and
audio cases passed. The union of passing names matched the complete
223-case inventory (188 unit, 19 checks, 16 integration) including
SPC386 and SPC486. Both assets/binary and O:/assets/softpc-win95 passed
timestamp and candidate SHA-256 verification for softpc32.exe.

`37cb0c08ce8305800fbd0f8f885f4cebb6104e0d7cd3f7df3e09f254045fcf70`
