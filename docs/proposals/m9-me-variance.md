# T106 S42 Windows Me timing variance

Revisit [S26](../etc/evidence/softpc/m9-t106-s26-me.md) with the
current SPC486 build. Reproduce the four stages under normal scheduling,
then compare controlled placement with and without a busy sibling.
Record wall, executor CPU and calibration work at the same boundaries.
Separate changes in guest work, CPU cost per unit and residual time.
Treat the earlier 43.213–61.982 s spread as observations without
thread traces. No retrospective causal attribution from elapsed time alone.

## Method

Base 2dca5bd8 still has the S38 production sources. Relink the x86
Release snapshot fixture with a temporary SPC486 runner, fixture audio,
48 MiB and a new overlay per process on a private copy of the 1 GiB
Me disk. Leave the host file cache enabled. No external window or native
audio. The disposable startup PE and observer follow the [S22 workload](../etc/evidence/softpc/m9-t106-s22-guest-profile.md).
Use host QPC on write-through disk markers. Measure from before machine
creation to Shell_TrayWnd, a 4 MiB copy with size and byte checks, a
visible Explorer list with exactly 128 entries and 12 synchronous
redraws with final visibility and count checks. Total includes the
2.5, 0.5 and 1 guest-second gaps. Record list dimensions and polls.
Taskbar availability precedes completion of background work.

The same executor records its CPU time with GetThreadTimes. Count
existing host_get_q_calib_val returns exactly once by wrapping the link.
This samples QUICK_EVENT_TICK units, not retired instructions. Boundaries
omit the unfinished calibration interval. Record hard-disk backend wall
time, calls to the external executor event wait and quick_tick_rebaseline.
These last two counters cover wrapped calls only. Backend time overlaps
CPU and wall time. Do not add it to either. A rebaseline count includes
initialization and does not measure time lost.

Four cold runs use ordinary scheduling. Then hold the primary two
processes on logical processors 10 and 22 and launch a third copy on
11, 23, 23 and 11 respectively. The OS core masks C00h and C00000h
confirm the two sibling pairs. Three separate overlays per wave.
Only these test children set affinity. Sample host idle counters every
500 ms. The sibling column is estimated non-idle percentage over the
trial. The side without a test sibling can still face other host work.
Use the overlapping boot stage to avoid a partner finishing early.
The comparison controls process count, not unrelated load or frequency.

## Ordinary scheduling

The range was 53.730–71.256 s. Run 0 took 51.281 executor CPU seconds,
run 3 took 68.484. Attribute the difference algebraically. At the faster
run's throughput the extra 230.35 million work units cost 11.653 s.
Another 5.550 s reflects the change in CPU cost per unit, including
instruction mix. The residual grew by 0.323 s. It includes creation,
blocking and time not scheduled. It is not a scheduler counter. The
split depends on the reference rate.

| Stage extremes (fast to slow run) | Wall gap s | Work at fast rate | CPU cost change | Residual |
| --- | ---: | ---: | ---: | ---: |
| Shell 2 to 3 | 17.770 | 13.555 | 3.726 | 0.489 |
| Copy 3 to 2 | 2.259 | 2.404 | -0.279 | 0.134 |
| Folder 0 to 1 | 4.844 | 1.722 | 2.840 | 0.282 |
| Redraw 1 to 3 | 2.812 | 3.322 | -0.572 | 0.062 |

Stage extremes are independent and cannot be summed. The fastest
redraw used a shorter list. Total CPU cost is not just foreground
Explorer code. For folder open, disk backend time fell from 250 to
44 ms while wall time rose 4.844 s. During the two extreme boots the
rebaseline counter was two at both shell markers. The two additional
calls in run 3 occurred after Shell during copy. In that run the
CopyFile return crossed a long calibration gap, so avoid interpreting
its API-only work count.

## Placement experiment

Hold the comparison to logical processors 10 and 22. The other instance
is the competing workload. Each row compares the side without a test
sibling to the side sharing its physical core. Rates are millions of
calibration units per executor CPU second up to Shell.

| Wave | Separate / shared | Shell work M | Shell rate | Shell gap s | Total gap s |
| --- | --- | --- | --- | ---: | ---: |
| 0 | 22 / 10 | 485.86 / 517.92 | 21.64 / 15.23 | 11.445 | 20.331 |
| 1 | 10 / 22 | 510.98 / 511.53 | 21.42 / 15.19 | 9.909 | 14.953 |
| 2 | 10 / 22 | 509.01 / 498.25 | 21.63 / 15.21 | 8.496 | 18.292 |
| 3 | 22 / 10 | 480.14 / 507.87 | 22.33 / 15.09 | 13.244 | 21.489 |

The slower side followed contention in both directions. In wave 1
work differs by 0.11%. At the faster rate this explains 0.026 s of
the 9.909 s gap. The rate difference accounts for 9.802 s and the
residual for 0.081 s. This reproduces the S26 effect without a version
change. It measures the cost of competing for the same physical core
on this host. It cannot distinguish cache, front-end or other shared
resource contributions. Nor can it establish the CPU placement of
the earlier five uninstrumented runs.

## Locating variable boot work

Five more serial boots stopped at the taskbar by design. All five
completed. At each calibration read, sample cumulative work, disk
sector counters and guest CS base plus EIP. Compare first samples
reaching each cumulative read threshold. Flat intervals have unchanged
read and write counts across consecutive samples. Count guest CS 0028
linear C0280000–C028FFFF endpoints only within those intervals.

| Boot | Shell s | Work M at 26k / 30k / 32k sectors / Shell | 30k to 32k work M | Flat work M | C028 endpoints / flat intervals |
| --- | ---: | --- | ---: | ---: | ---: |
| 0 | 35.906 | 262.3 / 327.5 / 396.5 / 498.4 | 69.0 | 39.3 | 21 / 53 |
| 1 | 39.650 | 262.0 / 325.8 / 437.0 / 561.0 | 111.2 | 77.1 | 53 / 88 |
| 2 | 35.066 | 261.3 / 324.3 / 398.6 / 501.0 | 74.3 | 46.6 | 25 / 57 |
| 3 | 36.030 | 264.4 / 329.5 / 408.5 / 522.4 | 79.0 | 46.9 | 20 / 55 |
| 4 | 34.374 | 261.6 / 324.0 / 398.3 / 508.2 | 74.3 | 42.3 | 22 / 50 |

Between 30k and 32k, 37.8 of the extra 42.1 million units in boot 1
versus boot 0 fell in flat intervals. At 31,603 reads and 491 writes
the same counters persisted for 2.58 s while work advanced about 41 M.
Guest execution continued. Sector totals only approximate the same
boot phase. Samples can alias periodic activity and do not identify
a particular driver or prove a spin loop. None of these five reached
the ordinary run 3 peak of 755.8 M at Shell. Its precise guest path
remains unresolved.

## Decision and next measurements

S26 CB12–13 saw 7.522 s of CPU cost change and 1.931 s of extra
work in a 9.975 s spread. Both mechanisms recur. Their relative
importance varies. Avoid attributing an elapsed outlier to a patch.

1. For comparisons use alternating builds on separate physical cores
   with quiet siblings, record work and CPU cost at each marker and
   retain a normal scheduling series. Match list height for redraws.
   Leave product affinity to Windows.
2. For the high-work tail, trigger a short diagnostic trace on excess
   work before Shell. Correlate the C028 samples with guest module
   ranges, timer and interrupt delivery and I/O progress. Require a
   repeat of the high-work case before proposing a timing change.
3. For throughput, reprofile the executor under matched work. Start
   with CCPU dispatch, address calculation and translation from S22.
   Test any reduction in repeated checks against equal work per stage,
   CPU time per unit and ordinary end-to-end times. The observations
   do not justify changing calibration, caching disk reads or adding
   a Me-specific path.

## Complete workload observations

All 16 reached marker 99 and stopped normally. Run IDs end in the
logical processor, with -1 denoting normal scheduling. Stage and CPU
times in seconds. Work in millions, rate per executor CPU second.
Disk in ms covers reads and writes together. Wait and reset count
the wrapped event waits and recalibration baseline resets respectively.
List width was 340. Polls count guest list queries.

| Run | Sibling % | Shell | Copy | Folder | Redraw | Total | CPU | Work | Rate | Disk | Wait | Reset | Height | Polls |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| pair0_10 | 98.672 | 35.599 | 5.791 | 15.866 | 5.453 | 66.989 | 64.188 | 1017.159 | 15.847 | 109.558 | 0 | 4 | 254 | 62 |
| pair0_11 | 99.953 | 35.082 | 5.436 | 17.943 | 3.016 | 65.598 | 62.984 | 979.33 | 15.549 | 96.041 | 0 | 5 | 236 | 76 |
| pair0_22 | 21.638 | 24.154 | 4.393 | 11.173 | 2.856 | 46.658 | 43.594 | 1032.39 | 23.682 | 912.645 | 0 | 4 | 236 | 64 |
| pair1_10 | 33.63 | 26.187 | 4.273 | 11.873 | 4.758 | 51.225 | 46.563 | 1023.467 | 21.981 | 698.988 | 0 | 10 | 254 | 61 |
| pair1_22 | 99.577 | 36.096 | 5.271 | 15.735 | 4.684 | 66.178 | 62.516 | 969.875 | 15.514 | 107.988 | 0 | 6 | 254 | 76 |
| pair1_23 | 99.882 | 34.869 | 5.717 | 18.237 | 2.958 | 65.901 | 63.188 | 978.414 | 15.484 | 152.276 | 0 | 5 | 236 | 74 |
| pair2_10 | 32.542 | 25.449 | 4.461 | 10.555 | 2.293 | 46.809 | 43.938 | 997.738 | 22.708 | 547.236 | 0 | 3 | 254 | 63 |
| pair2_22 | 99.975 | 33.945 | 5.567 | 18.62 | 2.897 | 65.101 | 62.469 | 974.619 | 15.602 | 109.679 | 0 | 4 | 236 | 75 |
| pair2_23 | 97.505 | 36.147 | 5.115 | 15.916 | 6.215 | 67.498 | 65.047 | 1038.292 | 15.962 | 103.179 | 0 | 5 | 254 | 69 |
| pair3_10 | 99.888 | 36.179 | 5.607 | 20.127 | 3.518 | 69.475 | 63.625 | 981.479 | 15.426 | 126.919 | 0 | 6 | 236 | 86 |
| pair3_11 | 100 | 36.809 | 5.497 | 18.16 | 3.758 | 68.306 | 63.578 | 983.413 | 15.468 | 127.519 | 0 | 9 | 236 | 70 |
| pair3_22 | 31.83 | 22.935 | 4.678 | 12.582 | 3.709 | 47.986 | 44.859 | 1013.941 | 22.603 | 136.367 | 0 | 3 | 254 | 63 |
| run0_-1 | - | 28.942 | 4.275 | 11.807 | 4.513 | 53.73 | 51.281 | 1013.712 | 19.768 | 1166.301 | 0 | 2 | 254 | 69 |
| run1_-1 | - | 26.702 | 5.365 | 16.651 | 2.531 | 55.451 | 53.875 | 985.27 | 18.288 | 168.821 | 0 | 2 | 236 | 75 |
| run2_-1 | - | 25.801 | 6.464 | 16.532 | 4.967 | 57.806 | 55.172 | 993.697 | 18.011 | 581.933 | 0 | 2 | 254 | 80 |
| run3_-1 | - | 43.572 | 4.205 | 13.987 | 5.343 | 71.256 | 68.484 | 1244.063 | 18.166 | 1020.356 | 0 | 4 | 254 | 75 |
