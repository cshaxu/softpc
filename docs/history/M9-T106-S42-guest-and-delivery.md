# M9 T106 S42 guest timing, shared tests and delivery

## Closure

Owner accepted S42 and requested closure. T106 remains open.
P1 and P2 through d9a2ea5f and P3 at 00a79784 and 63d6fa4c are
research only. The queued VKD follow-up remains separate. No change
to guest timing or painting was admitted. P4 at c12b03a7 delivered
portable shared tests. P5 at 2df305c9 measured 100.91 s. P6 at ef4155be
delivered two-slot scheduling in 62.63 s. P7 at a848ef93 delivered
independent publication and reviewed Git handoff. Formal wall times
were 54.106 s technical and 12.410 s for staging, review, commit and
verified push, 66.516 s combined. The sub-minute goal remains unmet.
All figures exclude the documentation closure and disposable cleanup.
The measured isolated improvements justify retention without claiming
an end-to-end speedup over P6. No further optimization was requested.

Across 2dca5bd8 to a848ef93, source, tests, tools, root CMake and CI
account for 36 changed files, +235/-135 with renames detected.
Production source and XP mirror remain unchanged. The S42-only shared
test authorization ended after P4.

## Guest research

## P2 serial Windows 95 and Me repeat

The [VMM and VKD plateau](M9-T106-S80-me-vkd-plateau.md) was investigated in S80.
Use the same x86 SPC486 Release fixture, 48 MiB and a separate fresh
overlay per process. Recreate the S22 workload on private disk copies
with a common i386 guest program. Only timestamp disk markers, without
the P1 path probes. Alternate guests, starting with Windows 95.
Require at most 14% aggregate host busy time in the preceding five
seconds. During-run utilization includes the VM. Neither the brief
gate nor the aggregate measures sibling occupancy. Keep all ten
attempts. All completed through marker 99. Times in seconds, verify
includes copy, total includes guest sleeps. Last column gives polls,
width and height. No external KVM window or native audio.

| Guest and order | Before % | Shell | Copy API | Verify | Folder | Redraw ×12 | Total | During % | List |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| 95 0 | 13.28 | 14.093 | 0.804 | 2.434 | 0.998 | 0.158 | 21.688 | 17.196 | 6/468/207 |
| me 1 | 13.66 | 29.560 | 1.215 | 3.884 | 11.577 | 4.342 | 53.498 | 22.676 | 75/340/254 |
| 95 2 | 10.23 | 11.843 | 0.738 | 2.282 | 0.969 | 0.152 | 19.272 | 21.395 | 6/468/207 |
| me 3 | 4.86 | 25.657 | 1.293 | 4.225 | 11.236 | 5.198 | 50.458 | 11.940 | 67/340/254 |
| 95 4 | 5.81 | 10.094 | 0.629 | 1.824 | 0.823 | 0.101 | 16.867 | 8.648 | 5/468/207 |
| me 5 | 10.29 | 24.816 | 1.396 | 4.489 | 11.525 | 4.578 | 49.536 | 20.450 | 66/340/254 |
| 95 6 | 13.01 | 10.468 | 0.744 | 2.016 | 1.301 | 0.131 | 17.929 | 17.417 | 5/468/207 |
| me 7 | 11.38 | 26.916 | 1.214 | 4.201 | 11.767 | 5.200 | 52.271 | 15.476 | 59/340/254 |
| 95 8 | 13.75 | 10.857 | 0.591 | 1.822 | 1.291 | 0.122 | 18.152 | 16.985 | 6/468/207 |
| me 9 | 10.77 | 25.882 | 1.360 | 4.306 | 11.364 | 2.528 | 48.274 | 18.179 | 60/340/254 |

| Median | Shell | Verify | Folder | Redraw ×12 | Total |
| --- | ---: | ---: | ---: | ---: | ---: |
| 95 | 10.857 | 2.016 | 0.998 | 0.131 | 18.152 |
| Me | 25.882 | 4.225 | 11.525 | 4.578 | 50.458 |

Against [S25 P2](../etc/evidence/softpc/m9-t106-s25-pit.md), 95 took
3.6% less total time but 25.2% longer through verification. Me took
12.1% less total time but 29.9% longer to redraw. Against S22, Me
shell time was within 0.004 s and redraw took 89.6% longer. Relative
to P1 ordinary scheduling, Me total median fell from 56.629 to 50.458 s
and range narrowed from 17.526 to 5.224 s. These are descriptive
comparisons across runs. Recreated guest code, host load, probe
overhead and concurrent guest activity preclude a version attribution.

Exclude preliminary series. The first pilot called a check function
per successful byte. It completed 95 and was stopped during Me.
Keep the byte comparison inline. In the next pilot one Me trial
reported marker 105 when the list had 128 items but zero dimensions.
Two 95 and one Me completed, with host utilization reaching 61.8%
during Me. Stop that pilot during the next 95. Require nonzero
dimensions during readiness polling for both systems in the final
series. No installed guest binaries, product or configuration changed.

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

## P1 follow-up on guest execution

Use the same Release fixture with a fresh overlay per boot on a private
copy of the original disk, without injecting the startup workload. Stop
on a calibration sample at 36,000 sectors read, 900 M units or 90 s.
These are observations of the boot path, not desktop timings. Bound
the comparison by the first samples reaching 30,000 and 32,000 sectors.
An equal sector count does not imply the exact same file or guest PC.

On the executor, walk the guest page tables using CR3. Read the VMM
device descriptor at C0004F58, name at +0C and service table pointer
at +30 (hex). Table C0004858, slots 148 and 14A, points to C027F79C
and C027F7B1. They call C028339B and C0283387 respectively, passing
zero or one to C0283318. The shared routine calls C0282CF3 at C0283374.
Another caller at C0283FBF passes zero. Guest frame returns C0283379,
C02833AE and C0283FC4 plus readable subkey arguments identify the
registry lookup path independently of symbol names.

The loop at C0282E03 gets a candidate through C0281B3D and C02819B1.
At C0282E1E it loads a 16-bit field at offset 0E and compares it
with the result of C0282937. On mismatch it takes the low 24 bits
of the link, releases the current record via C0281B72, then branches
at C0282EC3 to the next candidate below FFFFFF. This is traversal of
in-memory records. The loop exit depends on guest data. Neither a
timer read nor a device-ready bit is the loop predicate.

Four stack-sampling boots all reached 36,000 sectors. In the 30k–32k
interval there were 31, 28, 26 and 37 C028 samples. Of 112 decoded
key paths, 97 contained CLSID. Other phases also showed file classes
and protocol subkeys. Interrupt acknowledgements of vector 50h advanced
by 780, 881, 920 and 922 over 3.906, 4.406, 4.594 and 4.610 s.
This only establishes continued delivery in these runs.

The first two mapping probes had different outcomes. One reached
36,011 sectors at 511.7 M. The other hit the diagnostic work cap
at 31,825 reads and 496 writes. Of 404 consecutive samples with
those counters, 301 fell in C000Bxxx, 14 in C0097E57–C0097E83
and none in C028xxxx. The VKD descriptor at C00978F8 points to
C0097894, slot 0C at C0097E57. It checks a keyboard queue and
returns zero on the empty or nonmatching path. This sample cannot
establish why that path ran, a lost IRQ, or a successful boot.
Do not pool it with the successful timings or infer the same cause
for the earlier 755.8 M run. No frame was captured at the cap.

### Direct path counts

In a disposable build copy only, count EIP at the CCPU instruction
start following QUICK_EVENT_TICK. Five independent boots crossed the
36k mark. Within the 30k–32k interval, record calibration work, starts
in the entire C028 range, entries to C0282CF3, candidates at C0282E03,
field matches reaching C0282E27 and calls through VMM service 148h.
This is a diagnostic build. Compare counts within it, not speed against
the Release build. Starts do not include extra REP ticks.

| Boot | Work M | C028 starts M | Entries | Candidates | Matches | Service 148h |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 0 | 73.8 | 28.566 | 1643 | 197626 | 3669 | 1598 |
| 1 | 79.6 | 33.755 | 1732 | 240088 | 3961 | 1690 |
| 2 | 76.2 | 30.663 | 1697 | 214560 | 3801 | 1651 |
| 3 | 80.8 | 34.642 | 1799 | 246858 | 4038 | 1755 |
| 4 | 81.1 | 34.894 | 1813 | 248412 | 4097 | 1766 |

Boot 4 versus 0 had 170 more lookups and 50,786 more candidate
visits. The C028 range accounted for 6.33 M more instruction starts
against about 7.3 M additional calibration units. The 30k and 32k
sampling boundaries can also cut across different lookup sequences.

### Query sequences

Three further boots logged the subkey at each C0282CF3 entry. All
crossed 36k. The guest queried CLSID keys then Implemented Categories
with GUID 00021493-0000-0000-C000-000000000046, CATID_InfoBand in
the installed MinGW shlguid.h. Count adjacent CLSID and category
queries over the whole capture, comparing paths case-insensitively.
For the 30k–32k slice separately, group candidate visits between
successive entries by the preceding lookup path and sector count.
These groups are estimates because of possible intervening work.

| Boot | Adjacent pairs | Distinct CLSID paths | Slice CLSID visits / all visits | VKD slot 0C entries |
| --- | ---: | ---: | ---: | ---: |
| A | 823 | 822 | 238804 / 254958 | 0 |
| B | 901 | 901 | 194776 / 208792 | 0 |
| C | 987 | 986 | 226574 / 242664 | 0 |

The first two captures shared the first 102 consecutive pairs.
An individual CLSID path spanned a median 331, 295 and 321 record
visits respectively in the slice. The evidence supports normal guest
component enumeration as a substantial variable cost. It does not
identify a specific initiating executable. The sequence can still
be in progress at the cutoff. Do not infer that Me ultimately scans
different totals or that all slow boots have the same cause.

The initial diagnostic compilation failed on unsigned versus unsigned
long getter declarations. Correcting the temporary declarations to
match the ABI allowed the probes to run. No production edits.

## Decision and next measurements

S26 CB12–13 saw 7.522 s of CPU cost change and 1.931 s of extra
work in a 9.975 s spread. Both mechanisms recur. Their relative
importance varies. Avoid attributing an elapsed outlier to a patch.

1. For comparisons use alternating builds on separate physical cores
   with quiet siblings, record work and CPU cost at each marker and
   retain a normal scheduling series. Match list height for redraws.
   Leave product affinity to Windows.
2. Keep the guest registry implementation intact. For an extreme
   outlier capture the published frame and VKD caller at the first
   sustained C000B plateau and check for an input prompt. Require
   a reproduction in a successful high-work boot before linking it
   to timing variation. Do not generate input to bypass a wait.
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

## P3 historical interaction comparison

Use 9f4d22cd (S22 baseline) and 227cf232 (identical src tree through
2df305c9). Build each archived revision with its own x86 Release
SPC486 snapshot transaction target. Relink the identical disposable
probe with fixture audio. Load the same snapshot.95 and snapshot.me files under
read-only base image locks and private overlays, in fresh processes.
Do not time loading. Place each test process on logical processor 10
for the first half and 22 for the second. Within each guest alternate
old-first and current-first. The OS can schedule other work on either
the selected processor or its sibling.

Inject ordinary key events into the Machine FIFO. Sample the published
640 by 480 graphics frame on sequence changes at nominal 4 ms polling.
Hash pixels x 4–143 and y 355–444 using unsigned 32-bit FNV-style
XOR and multiply per pixel. Measure QPC from trigger key down to the
first changed region and the first observed target hash. A match is
local to this region. Intermediate frames may be skipped. No claims
about input before Machine, KVM window presentation, physical display,
audio latency, cursor movement or a full desktop being ready.

| Guest | Desktop | Start | Up | Run |
| --- | --- | --- | --- | --- |
| 95 | 52b421a1 | 8a6b9f49 | b6c3f9d | 8b077209 |
| Me | a92dbcfd | 8171f3ad | 7609d0f9 | 2e8ca825 |

Exclude exploratory trials with overlapping builds or incomplete key
encoding. Use extended arrows. Win+R did not yield a reliable marker.
Use R from the open Start menu. Repeat (Ctrl+Esc, Esc) twice,
then Ctrl+Esc, Up, Down, Esc, then two Ctrl+Esc, R, Esc sequences.

### Immediate press and release

After five seconds, submit all key edges together per action, spaced
1150 ms between actions. Six pairs per guest. Require both preceding
and target states. All 168 Windows 95 transitions matched. Me had
sparse matches and subsequent inputs could target the wrong surface.
With 18 s settling and a three-second deadline per step, stopping
at the first missing state, all twelve Me trials stopped early.
Four old trials and no current trial reached the first menu. The old
trials stopped at action numbers 2, 0, 0, 2, 2 and 4 (zero-based).
Sibling busy estimates were 23–89%. Treat this asymmetric result as
a reason for a crossover check. It cannot by itself establish a
revision-specific failure or missing guest keyboard interrupts.

### Paced input

Wait 2.2 s on 95 and 9 s on Me after resume. Lead Esc with Ctrl by
135 ms, release the trigger after 72 ms and Ctrl after 180 ms from
Esc down. Keep sampling during the hold. Allow 3 s per transition
and 320 ms between completed steps. Four pairs per OS. All 224
actions matched. Below are pooled median milliseconds, old/current,
with maximum observed endpoint latency. Subsequent opens include
all four post-first menu triggers per trial.

| OS | Action | n per build | First change | Target region | Max target |
| --- | --- | ---: | ---: | ---: | ---: |
| 95 | First Start | 4 | 220/174 | 220/174 | 251/208 |
| 95 | Further Start | 16 | 206/205 | 206/205 | 258/276 |
| 95 | Close Start | 12 | 219/206 | 219/206 | 306/292 |
| 95 | Up or Down | 8 | 109/107 | 109/107 | 148/170 |
| 95 | Open Run | 8 | 299/293 | 299/293 | 353/333 |
| 95 | Close Run | 8 | 206/216 | 206/216 | 299/334 |
| Me | First Start | 4 | 596/534 | 722/656 | 782/754 |
| Me | Further Start | 16 | 284/288 | 405/383 | 631/537 |
| Me | Close Start | 12 | 203/212 | 203/212 | 239/246 |
| Me | Up or Down | 8 | 114/116 | 114/116 | 203/204 |
| Me | Open Run | 8 | 341/215 | 428/437 | 667/531 |
| Me | Close Run | 8 | 115/206 | 124/206 | 210/244 |

Me close-Run trial medians were 101/170, 121/145, 157/174 and
162/221 ms. Sibling utilization was 28/26, 19/24, 29/72 and
72/70 percent respectively. Repeat in reverse version and processor
order before drawing a conclusion.

### Windows Me repeat and controls

Reversing both run order and processor order gave another 112/112
matches. Close-Run medians for the four pairs were 191/204, 75/123,
115/213 and 206/170 ms. Sibling busy percentages were 24/29, 29/32,
41/24 and 34/47. Across both batches the current build was slower
in seven of eight pairs, with pooled medians of 134/203 ms for 16
closes per build. Each trial had only two closes, so repeat with
more closes per process and controlled delays.

Independently vary key spacing within the same Me process. After
9 s, alternate immediate and paced Ctrl+Esc in ABBA order twice,
inverting on alternate pairs. Check the desktop before each
attempt, allow 2 s for the menu and close a visible menu with a
paced Esc. Exclude one entire pair from seven because the old trial
lacked a valid initial frame. Across the six complete pairs, each
with four attempts of each kind per build, the immediate menu hits
were 2/2, 4/0, 2/2, 1/1, 2/4 and 1/2. This gives 12/24 and 11/24,
with medians of 349/326 ms for successful attempts only. All misses
had no observed region change. The paced sequence gave 24/24 on
both builds, with medians of 368/393 ms. This isolates a sensitivity
to synthetic input spacing on both revisions. It does not identify
where a key edge was consumed. For automation, separate key edges
and verify the actual target before proceeding. Keep this in the
fixture, without guest-specific delays or retries in the product.

The final Me check repeated the original sequence plus eight more
Start, R, Esc cycles per process. Vary only the pause after the
Run marker before Esc. The ten delays in milliseconds were 320,
320, 220, 320, 420, 320, 320, 420, 320 and 220. Pair processes as
above. Treat repeated observations within a process as correlated.

All 304 transitions matched. Sibling busy percentages were 25/15,
19/16, 15/15 and 45/31. Pooled and paired trial medians in ms follow.

| Run close subset | n per build | Pooled | Pair 1 | Pair 2 | Pair 3 | Pair 4 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| First two at 320 | 8 | 210/201 | 155/206 | 163/83 | 243/202 | 228/163 |
| Later at 320 | 16 | 189/196 | 162/234 | 220/189 | 164/167 | 153/127 |
| All at 320 | 24 | 204/199 | 162/221 | 215/141 | 227/199 | 153/131 |
| At 220 | 8 | 220/206 | 242/218 | 226/252 | 218/201 | 286/219 |
| At 420 | 8 | 164/103 | 134/102 | 150/135 | 197/111 | 98/164 |
| All ten | 40 | 201/199 | 178/208 | 205/172 | 213/197 | 168/169 |

Across all twelve paced Me pairs the first two closes still favor
the old revision at 137/203 ms pooled, but the independent repeat
reversed the direction in three of four pairs for those same steps.
Pooling all 56 closes per build gives 180/201 ms with nearest-rank
p90 of 249/233. Opening Run gave 376/407 ms and p90 of 515/531,
with the current build slower in seven of twelve trial medians.
Repeated menu opens gave 395/379 ms and p90 of 517/509 (80 per
build). These summaries weight longer trials more heavily.

There is no reproducible good/bad classification for bisection.
The measured Me delays can be substantial on both builds, including
multiple visible intermediate states while opening Start. Neither
a specific commit nor a timer or device fault follows from these
measurements. Preserve the mixed results. A next diagnostic for
reported desktop stutter would timestamp real input receipt, Machine
delivery, frame publication and native presentation for the same
interaction, including dragging, before choosing a production fix.

### Native window drag follow-up

Use the same P3 guest pairs with the current x86 Release product and
a disposable instrumented source export, no change to tracked code.
Launch on a private Win32 desktop with a new console, 48 MiB, window
display, console control and overlay disks. Load copies of snapshot.95
and snapshot.me and resume. Both restores have active media players
with different content. After the first 640 by 480 surface allow 4 s
for 95 or 10.3 s for Me. Open Run through Ctrl+Esc and R. Home the
pointer with seven relative (-120,-120) inputs and move by (70,100)
then (0,56) for 95 or (0,53) for Me. Confirm the Run title and the
outline geometry. Both guests draw dotted outlines during a drag,
then move the filled dialog on release.

Time with QueryPerformanceCounter from a test sender immediately
before a private message to the KVM window. Queue motion through
win32_window_queue_mouse. Set the left button on the window thread,
flush pending motion and emit normal button events without taking
the user's mouse. Follow the UI and Session route to Machine FIFO
admission, mouse_send and the InPort hold transition latching the
deltas. The latch is earlier than the data port read. Record each
VGA tick and calc_update boundary, Machine publication, Window take
and EndPaint return. Match sequence numbers and scan the actual DIB
after paint at y=302. Track the right dotted edge from x=351 by
16-pixel steps, including the original background on return. Check
the released title at its new location separately. Changes elsewhere
such as media player animation do not qualify. This excludes physical
input, raw acquisition, capture, DPI conversion, DWM composition,
monitor scanout and remote desktop transport. EndPaint is a submission
boundary, not a hardware presentation timestamp.

After pilots on processor 10, use normal scheduling for four pairs,
95 first in pairs 1 and 3. Keep each process separate. Hold left,
alternate +16 and -16 eight times with nominal 550 ms spacing.
Then send three runs of twelve deltas of +8, -8 and +8 respectively
at nominal 33 ms spacing with 720 ms between runs. Use actual dispatch
times. Release after 800 ms. Compare isolated moves with the exact
expected position. In each continuous run count distinct positions,
and for each input measure time to first reach or pass its position
in that direction. Counting only exact matches would favor recent
inputs that happened to arrive just before a refresh. One paint can
satisfy multiple inputs. Observations within one process are correlated.

All times in milliseconds. Nearest-rank p50 / p90 / maximum.

| Measure | Windows 95 | Windows Me |
| --- | ---: | ---: |
| Sender to Window procedure | 0.18 / 0.55 / 2.29 | 0.17 / 0.44 / 2.35 |
| Sender to normalized event | 0.30 / 0.70 / 4.39 | 0.26 / 0.57 / 3.16 |
| Sender to Machine queue entry | 0.33 / 0.73 / 4.42 | 0.31 / 0.61 / 3.20 |
| Sender to mouse_send | 0.35 / 0.89 / 4.42 | 0.33 / 0.67 / 3.21 |
| Sender to InPort latch | 0.38 / 0.90 / 4.44 | 0.36 / 0.78 / 3.23 |
| Latch to matching update, isolated | 48.29 / 100.41 / 115.59 | 50.27 / 103.34 / 116.48 |
| Update start to publish, isolated | 0.51 / 0.61 / 0.67 | 0.51 / 0.60 / 0.87 |
| Publish to EndPaint, isolated | 1.19 / 1.79 / 4.33 | 1.30 / 1.60 / 2.35 |
| Sender to EndPaint, isolated | 50.28 / 101.97 / 117.44 | 53.92 / 106.20 / 118.62 |
| Within-run send interval | 42.13 / 48.30 / 52.06 | 43.53 / 48.26 / 49.34 |
| Continuous reach or pass | 67.62 / 112.38 / 124.81 | 64.43 / 110.52 / 120.15 |
| Continuous outline paint interval | 110.34 / 118.61 / 121.69 | 110.12 / 118.22 / 121.89 |
| Update interval while held | 109.88 / 117.94 / 125.98 | 109.89 / 117.08 / 124.39 |

All eight product runs completed. Per OS, all 176 movement deltas
matched in order at every input marker, each before the next send.
All 32 isolated movements reached the expected edge at the first
calc_update after the latch. This interval includes guest processing
and waiting for the refresh. No direct timestamp of the last guest
VRAM write was recorded. All twelve continuous runs per OS reached
the endpoint. Out of 144 deltas each, the observed position counts
were 5/5/6, 5/5/5, 5/5/5, 5/4/5 for 95 and 6/5/6, 5/5/4, 5/5/5,
5/5/5 for Me. From each first send through the endpoint paint,
95 had 64 update calls and 60 publications, takes and paints. Me
had 62 calls and 61 publications, takes and paints. No evidence of
a mailbox bottleneck in these windows.

The separate button-up to filled-dialog measurements were
268/176/137/150 ms on 95 and 158/201/217/184 on Me. All latches
took under 0.5 ms. Seven final positions appeared on the first update
after release, one on the second. In the slowest 95 case the first
update began 265 ms after release. Do not attribute this longer gap
to the nominal cadence alone. Investigate guest repaint and executor
heartbeat service across the release before proposing a fix for it.

The active path through compat/platform.c host_timer_event reaches
nt_graphics_tick in softpc.new/host/src/nt_graph.c. SYSTEM_TICK_INTV
is 54925 microseconds. With stable VGA mode, TICKS_PER_FLUSH is two.
Per-run mean update intervals of 109.72–109.93 ms agree with 109.85
ms nominal, about 9.1 opportunities per second. This mechanism
predates the historical comparison. It accounts for coarse outline
motion on both guests without establishing a recent regression.

For a separately approved experiment compare one tick per flush
against two in the existing path. Keep device timing unchanged.
Check CPU cost, guest progress, mode switching, palette and cursor
effects, release latency and other adapters sharing the constant.
Do not infer a measured gain or a safe default from this observation.

## Shared testing and delivery evidence

### S42 P4 shared test portability

The four CMake and manifest files from NXVM 8413f554 in test/lib and
test/x86-ibmpc brought all 319 files into byte agreement before relocation.
Only shared test infrastructure changed after that import. The [standalone
entry](../../test/lib/README.md) needs just the four src/test pairs.
The Windows workflow exports exactly those paths and builds and tests them.

- Performance and reuse. The configured compile database shrank from 526 to
  523 entries. Base input, KVM console and IBM PC entry reuse their owning
  archives. No runtime or product source change. Isolated suite wall times
  were 22.84 and 23.78 seconds. The second build had no work.
- Complexity. Count one per changed CMake file plus if, elseif, while and
  foreach commands. Total 321 to 326, peak 71 unchanged. Root 44 to 42,
  standalone composition adds 3, shared registration adds 1 and boundary
  checks with negative fixtures add 3. Production complexity unchanged.
- Ownership. Eight scripts moved under test/lib/support. One project entry
  assembles four suites. Fixtures and registration stay with each owner.
- Simplicity. No duplicate compiler inputs, helper copies or product stubs.
  Registration owns interactive scheduling instead of a second tree walk.
- Dependency direction. Initial full run passed 224/225. The inward scanner
  mistook forbidden target examples for real links. Limit filtering to
  policy strings and probe inputs. Both scripts reject real outward links.
- Coverage. Isolated GCC x86 Release and embedded CTest names, labels and
  locks agree for Lib 80, Emulator 23, x86-debug 12 and x86-ibmpc 10.
  Both isolated runs passed 121 units plus three desktop and one native
  audio integration. Added legal registration and illegal fixture path probes.
- Execution. Parallel review separated migration, gate design and consumers.
  Targeted inward checks passed 2/2 before repeating full delivery.
  CMake and CTest 4.4.1, configure 4.190 s, builds 6.426 and 6.460 s,
  dual publication 7.665 s, tests 56.895 s. All 189 units, 16 integrations
  and 20 checks passed without skips. Both binaries match SHA-256
  95fbdf2b22bd505deec39a30b394400753ec09421b2df6a258a2511ae15299bb.
  Hosted Windows CI was not run locally.

### S42 P6 live restart scheduling

On the P5 build, a private CTest tree changed only restart PROCESSORS
from 8 to 2 and COST to 100. The four consecutive eight-slot runs passed
225/225 each without retries or skips. Times in seconds, CPU in ms.

| Run | Suite | Restart | DOS idle CPU over 2 s |
| --- | ---: | ---: | ---: |
| 1 | 33.35 | 25.29 | 0 |
| 2 | 29.37 | 25.47 | 0 |
| 3 | 30.07 | 25.25 | 15.62 |
| 4 | 29.65 | 25.31 | 0 |

Median suite time was 29.86 s versus P5's 57.04 s. All four console
broker display runs passed. An isolated copy of the platform object
polled the executor event without blocking. Under concurrent Types,
Emulator, C-VID and VGA load, both runs failed only the unchanged
500 ms idle bound at 2000.00 and 1968.75 ms. Each companion passed.
The four runs establish local repeatability, not immunity to overload.

The formal inventory matched the isolated one in all commands, working
directories and properties. The restart launched first and ran for
25.59 s with 0 ms idle CPU. All 189 units, 16 integrations and 20 gates
passed without skips. Configuration, cached build, rebuild, publication
and tests took 3.077, 4.050, 3.574, 5.588 and 28.241 seconds. Technical
wall time was 50.574 s including entry overhead, before Git. Both releases
match 6dcaab57cc5d20efa0cb14238ea1aa3fabd11b21a86c913d63b823f125dc4b18.

The review found no change in production performance, dependency direction,
source/test ownership, public interfaces or test assertions. One existing
registration now owns labels and scheduling together. Root CMake removed
three net lines and changed no decisions (42 before and after using the
P4 method). No new fixtures, timeouts, retries or locks. The eight-slot
budget is unchanged. Overlap reduced test time by 28.952 s against P5.
Other stage timing differences are not attributed to the scheduling change.

### S42 P7 delivery measurements

Compare ef4155be with two independent publication transactions and explicit
review followed by commit-push. Keep all 225 configured identities. Require
exact JUnit reconciliation, two fresh builds, stale rejection and identical
release digests with both INIs intact. Bound the local experiments to private
destinations and bare remotes.

- Performance. Matched ABBAAB publication including final verification took
  8.157, 8.154, 8.396 s serial and 4.077, 4.061, 4.069 s concurrent.
  Separate review, commit and push to a local bare remote took 11.787,
  12.064, 11.500 s vs 9.587, 10.068, 10.038 s with review and commit-push.
  A final local rehearsal took 10.537 s.
- Complexity. File baseline one plus lexical decisions and short circuits.
  qualify.mjs 24 to 27, handoff 5 unchanged. CMake decisions include
  loops. Publisher 42 to 43 for transaction lock redirection, timestamp
  4 to 5 for proof emission. No product or guest code changes.
- Ownership and simplicity. The existing CMake publisher retains staging,
  backup, recovery and PE checks. Locks serialize a common work directory
  or destination. Both workers finish before validation. No log parsing.
  Compare terminated literals and SHA-256 on the same bytes. No second
  publisher, independent review remains mandatory.
- Dependencies. Only delivery coordinates the two releases and explicit Git
  steps. Re-read build inputs, product and both releases after commit.
  Verify actual commit, parent and tree together and verify remote twice.
- Tests. Invalid PE, missing NUL, stale conflict, one-sided failure, journal
  recovery, conflicting locks and altered INIs or digests are checked by
  fixtures or delivery. Same-target and shared-work contention serialized.
  The host did not provide a distinct DOS short alias for that path.
  Wrong tree, extra staged path, changed index, changed second binary,
  post-commit source change and moved remote blocked the local Git trials.
  Phased build, publish and test passed 225/225.
- Efficiency. Twenty consecutive warm global technical runs on the same
  inputs used isolated destinations, without Git pushes. All 4500 cases
  passed and every build digest differed. Wall seconds in order:
  53.005, 52.092, 50.061, 52.745, 53.290, 55.790, 54.505, 56.202,
  58.359, 50.990, 46.835, 53.564, 57.507, 54.101, 56.506, 51.112,
  48.300, 46.474, 51.589, 53.150. Median 53.078, nearest-rank p95
  57.507, maximum 58.359. Adding the simulated Git median would put
  only 3/20 below 60 s. Stable end-to-end 60 s was not achieved.
  Owner accepted the measured gains and ended further optimization.

Formal full technical wall 54.106 s. Configure 3.185, build 5.404,
rebuild 4.425, publish 3.221, tests 31.783. Passed 189 units, 16
integrations and 20 gates. Published SHA-256 at both destinations
977466432594461565d951721cb237c7753073b401fb25f540dcef833def4ab3.
