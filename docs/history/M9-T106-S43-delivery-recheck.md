# M9 T106 S43 delivery comparison and display refresh

## Closure

Owner accepted P1 at 799d3a35 and closed S43. T106 remains open.
The full run took 83.647 s through technical verification plus 14.788 s
for staging, review, commit, push and remote verification. Both P7
optimizations remain in use. All 225 tests passed.

## Admitted packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner requested the four-way comparison and full delivery of the pending display change. |
| Objective | Separate publication and Git costs from build and test variation. Qualify one tick per stable display flush. |
| Non-goals | No PIT, heartbeat, guest, public package, input, or renderer changes. No change to verification scope. |
| Reference Baseline | ed6c36a5, P6 ef4155be and P7 a848ef93. Drag trial evidence 8fab3a14. |
| Candidate Proposal | [Delivery recheck and display timing](#comparison) |
| Files And ABI Surface | Isolated tooling trials. Existing nt_graph.c divisor, mirror manifest, VGA fixture, release and documentation. No ABI change. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [documentation](../rules/DOCUMENT.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md). |
| Verification | Crossed warm full runs with private publication and Git. Dual-profile VGA controls and full delivery on main. |
| Expected Markers | Matched inventory and input hashes, two destinations and remote agreement. First stable tick presents changes. |
| Asset Needs | build/p67, build/q, build/t106-s43 and owned delivery runs. 8 GiB, 45 minutes, review after three minutes idle. Keep user media and configuration. |
| Reporting Requirements | Report paired timing dispersion, test costs, control failures and actual delivery separately. |
| Stop Conditions | Reject input drift, missed cases, unsafe releases or unrelated edits. Discard incomplete measurement blocks. |
| Exit Criteria | Retain only supported changes. Verify test identities, published digests and remote HEAD. |
| Original Owner Request | 好 你来。这个修改要求你一起跑大五件套和提交。 |
| Similar-Issue Sweep | Check both flush consumers, mode delay, palette and cursor. Compare separate and combined Git operations and both transaction owners. |

## Comparison

The comparison holds the source revision, test inventory and validation
requirements fixed. Cross serial and parallel publication with split and
combined Git operations in balanced blocks, using private destinations and
a local bare remote. Measure the additional timestamp checks separately.
Use [S42](../history/M9-T106-S42-guest-and-delivery.md) for the original
workloads and historical baseline.

## One-tick display qualification

L5 at host/src/nt_graph.c, TICKS_PER_FLUSH. The existing host_timer_event
display callback reaches nt_graphics_tick. XP waits for two ticks even
when display mode is stable. The inherited divisor applies to both adapter
branches. Keep the mode delay, palette processing, cursor updates, display
guards and device clock unchanged. The following field data comes from
the parallel investigation at 8fab3a14.

### Disposable one-tick versus two-tick comparison

Build two instrumented x86 SPC486 Release products from the same
63d6fa4c source export. Compare the instrumented files before testing.
The only source difference between builds is TICKS_PER_FLUSH (2 or 1).
Leave the independent branch's tracked production tree and distributed
executables unchanged. Use the private desktop, copied snapshots,
overlay configuration, Run interaction, edge matching and timing
boundaries from the S42 drag trials. Restrict DIB observation after paint to row 302.
Allow normal scheduling. Each launch owns a new overlay. Run serially.
For 95 the build orders are 2-1, 1-2, 1-2, 2-1. For Me invert them.
Guest order is 95 first in pairs A and C, Me first in B and D.

Between the first and last VGA tick while the button is held, read
GetProcessTimes, QueryProcessCycleTime and the existing CCPU quick
event calibration count including its partial interval. Accumulate
counts at the existing reset site without adding per-instruction
operations. CPU is process CPU time as percent of one logical processor.
Work is million calibration units per wall second, not retired
instructions or completed application tasks. Process cycles per unit
also include host and rendering work. The timed calc_update region
excludes subsequent conversion and presentation. Results describe
these active desktops, not idle CPU or a full-screen video workload.

Pooled event medians / nearest-rank p90 in ms. Rows for CPU, work,
cycles and calc_update use medians of four trial rates, not pooled events.

| Measure | 95 two | 95 one | Me two | Me one |
| --- | ---: | ---: | ---: | ---: |
| Movement to latch | 0.38 / 0.72 | 0.40 / 0.83 | 0.42 / 0.79 | 0.46 / 0.99 |
| Isolated movement to paint | 75.74 / 118.75 | 35.06 / 53.47 | 48.08 / 102.79 | 36.09 / 53.46 |
| Actual input interval in runs | 38.00 / 48.49 | 36.52 / 48.24 | 35.22 / 48.53 | 36.22 / 48.68 |
| Successive outline paints | 113.70 / 118.80 | 52.13 / 65.86 | 113.57 / 117.82 | 51.87 / 66.60 |
| Reach or pass target | 67.33 / 104.35 | 35.43 / 54.49 | 67.90 / 104.95 | 36.54 / 54.96 |
| Update intervals while held | 113.41 / 117.97 | 51.64 / 66.19 | 113.99 / 117.66 | 51.43 / 66.29 |
| Distinct positions out of 144 | 58 | 109 | 57 | 106 |
| Process CPU % | 98.61 | 98.28 | 97.36 | 97.72 |
| Work per second (millions) | 22.17 | 22.48 | 20.77 | 20.79 |
| Process cycles per unit | 89.12 | 88.19 | 94.01 | 93.90 |
| calc_update wall ms per second | 0.26 | 0.40 | 0.31 | 0.43 |

Pairs A through D. Each cell gives two ticks / one tick.

| Guest | Continuous median ms | Distinct positions | Release ms | Work per second (millions) |
| --- | ---: | ---: | ---: | ---: |
| 95 A | 61.66/35.59 | 14/27 | 150/151 | 22.06/22.46 |
| 95 B | 67.07/35.22 | 15/27 | 316/136 | 20.99/22.50 |
| 95 C | 69.51/36.92 | 14/28 | 336/289 | 22.27/21.22 |
| 95 D | 54.94/34.00 | 15/27 | 149/119 | 22.33/22.99 |
| me A | 68.25/35.79 | 14/26 | 203/135 | 20.59/20.86 |
| me B | 66.95/37.39 | 15/27 | 219/170 | 20.95/21.03 |
| me C | 69.43/47.26 | 14/26 | 202/136 | 20.95/20.44 |
| me D | 60.65/35.35 | 14/27 | 167/155 | 20.39/20.71 |

All 16 processes completed with the same desktop and Run region
hashes as S42 P3. All 704 moving inputs matched at Window reception,
normalization, Machine enqueue, mouse_send and the InPort latch, in
order before the next send. The filled dialog reached the expected
position in every trial. Per-run mean intervals between update calls
while held were 109.69–111.17 ms with two ticks and 54.88–55.62 ms
with one. Heartbeat delivery jitter makes these means different from
the pooled interval medians.

Continuous reach latency improved in every pair. The paired work
rates did fall in both C pairs, by about 4.7% on 95 and 2.4% on Me.
Neither loss repeated across orders. Process CPU was close to one
logical processor throughout. The small cost increase inside
calc_update does not quantify all presentation work.

Release remains distinct. In 95 C with one tick, the first update
started 0.41 ms after release, before the latch at 0.94 ms. The
next VGA tick arrived at 285.62 ms and EndPaint for the final
position returned at 289.25 ms. Changing the divisor cannot service
a heartbeat that has not run. The reason for that gap is unresolved.

Recommend a one-line one-tick candidate for separate qualification.
The constant also controls the other adapter branch and gates palette
and cursor work. This comparison did not exercise mode switches,
non-VGA adapters, snapshot saves, physical input or DWM presentation.
No change to the PIT, calibration or input queue was tested.

### S43 decision

Adopt one tick on main. With the unchanged two-tick production objects,
both SPC386 and SPC486 failed the tightened existing palette check at
vga_frame_smoke.c line 2775 (red must be 4 after one event). Only the
second timer call before this assertion was removed. The XP source
constant at line 615 (selected line 390) is the only changed mirror
site. nt_graph.c goes from 8 to 9 U0 sites and +16/-20 to +17/-21.
The 479-path audit moves from 658 to 659 U0, 468 to 469 U3 and
+2565/-2498 to +2566/-2499. Keeping the six disconnected deletions
(967 lines) excluded gives 653 effective sites and 4098 lines.

## S42 delivery replay

Cross P6 and P7 publication and Git entry points on a warmed isolated
ed6c36a5 tree with the same P7 tests throughout. A uses both former
paths, B only parallel publication, C only combined Git and D both
changes. Publish to private directories. Stage only the resulting EXE
in a local fixture, review, commit, push and verify a local bare remote.
No network latency or actual project index cost is modeled. Wall times
include tool startup. The harness checks equality outside timed stages.
Every retained run had the same input digest and inventory, a fresh
candidate, two matching releases, unchanged INIs, 189 unit, 16 integration
and 20 checks run without skips. Discarded an earlier main-tree attempt
on input drift and an incomplete CDB block after extra question marks
preceded pause in compact_console. Repeated the entire block unchanged.

| Order | Publish s | Tests s | Git s | Total s |
| --- | ---: | ---: | ---: | ---: |
| 1 A | 12.906 | 56.923 | 12.281 | 107.486 |
| 2 B | 3.889 | 40.817 | 11.638 | 79.901 |
| 3 D | 3.828 | 35.007 | 7.687 | 69.252 |
| 4 C | 6.383 | 32.358 | 7.719 | 63.790 |
| 5 B | 3.721 | 31.974 | 9.247 | 63.575 |
| 6 C | 6.400 | 30.833 | 7.792 | 64.006 |
| 7 A | 11.724 | 33.562 | 8.299 | 78.476 |
| 8 D | 3.006 | 31.539 | 7.181 | 58.361 |
| 9 C | 5.743 | 33.364 | 7.169 | 64.813 |
| 10 D | 3.063 | 31.293 | 7.816 | 59.626 |
| 11 B | 2.768 | 31.754 | 8.070 | 57.425 |
| 12 A | 5.540 | 30.034 | 9.086 | 61.127 |
| 13 D | 3.099 | 31.685 | 8.440 | 59.958 |
| 14 A | 6.489 | 33.895 | 9.230 | 70.736 |
| 15 C | 5.826 | 31.353 | 7.376 | 61.652 |
| 16 B | 3.067 | 30.921 | 8.940 | 60.294 |

Each variant occupies each position once. Within blocks, A minus B
and C minus D saved a median 3.083 s in publication (8/8 positive).
A minus C and B minus D saved 1.886 s in Git (8/8 positive). Keep both.
D beat A in all four blocks, by 1.501 to 38.234 s. Builds and tests
also varied, so the total gap cannot be attributed to P7. D reached
60 s in three of four trials. The earlier P6 and P7 deliveries used
different verification workloads and single samples.

The standalone qualification gate replayed in ABBABAAB order, with
A stopping before the new timestamp proof checks. A took 2.585, 2.544,
2.602 and 2.639 s, B 3.938, 4.040, 4.000 and 4.350 s. The median
increase of 1.43 s includes checking the altered terminator. Keep the
check. Its cost overlaps other CTest work and is not an additive
wall-clock penalty.

## P1 full qualification and review

Main run-3882-28542 completed in 83.647 s before Git, including
3.657 configure, 30.830 build with production changes, 4.577 rebuild,
3.165 dual publication and 33.557 tests. All 189 unit, 16 integration
and 20 checks passed including both VGA profiles, desktop and native
audio. Both destinations kept their INI and matched SHA-256
f0af764670ec817beb3f1b886f85246f52245f263b38fa75a9957d967d3bf23c.

- Performance improved for continuous drag. A delayed heartbeat can
  still delay the final frame. The qualification run includes relinks.
- Cyclomatic complexity is unchanged. No new decision or state.
- Display timing remains owned by the existing graphics adapter.
- One constant changed and one redundant fixture tick was removed.
- No new dependency or change to frozen public packages.
- The existing Machine fixture exercises the real timer and palette
  path on both CPUs. Both pre-change controls failed as intended.
- Balanced replay separates entry costs from host variation. Isolate
  inputs before starting future trials to avoid discarding work.
