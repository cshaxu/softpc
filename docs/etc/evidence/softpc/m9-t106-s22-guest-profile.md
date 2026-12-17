# T106 S22 Windows 95 and Me workload investigation

SoftPC 9f4d22cd. Measurement only. No production, shared package, mirror,
template, test, build or release changes. Baseline x86 Release SPC486
objects and firmware, MinGW i686 GCC 16.1.0. Host NT 10.0.26300,
AMD family 26 model 36, 24 logical processors. Original images, snapshots, INI and executables were untouched.

## Boundaries and reproducibility

Three parallel investigators prepared the guest runner, cold
boot probes and the profiler. The coordinator supplied the Win32 guest
workload, extra attribution probes and reviewed the results. Repeat
the [S2 method](m9-t106-s2-windows-me.md) with the shipped
[S3 transfer implementation](m9-t106-s3-sas.md). The guest probe runs
only on private copies of the Win95 504 MiB and Me 1 GiB FAT16 disks.
Use a new process and fresh overlay for each cold boot, 48 MiB RAM,
fixture audio, heartbeat and no external KVM presentation. Host file
cache stays enabled. No host keyboard or desktop automation. Timing
is for the VM core, guest and virtual disk. It excludes window paint,
audio backend, foreground focus and user input latency. Three trials
show spread, not a confidence interval or a speedup.

On disposable images the guest startup directory contains a CRT-free i386 PE GUI application.
Record QPC timestamps when the disk backend receives each 512-byte
write-through marker. Instrument both host_fdisk_rd and host_fdisk_wt
around the actual I/O. This includes overlay handling and excludes
emulated controller instructions and guest filesystem work. Marker
and OS traffic are included. Besides the clocks and periodic status reads, keep sampling,
instruction counters and frame captures out of the timed runs.

1. Start the clock before creating the machine. The startup program
   waits for Shell_TrayWnd. This measures shell availability.
2. After 2.5 guest seconds, CopyFileA a new 4 MiB file on C. Time API
   return and then read back the destination. Verify exact size and
   every byte against (32 KiB block index + byte offset) modulo 256.
   Cached reads can succeed before all disk writes reach the backend.
3. After 500 guest ms, open a new folder through ShellExecuteA.
   Require no previously visible matching folder, then a visible
   CabinetWClass or ExploreWClass containing SysListView32 with exactly
   128 text files. Poll at 50 guest ms. This is list readiness.
4. After one guest second, invalidate, erase and update the list with
   children 12 times synchronously. Check visibility, client dimensions,
   API success and item count. Each guest used 640×480 at 8 bpp. List
   areas differed (468×207 and 340×254 respectively). This measures
   guest redraw requests including concurrent shell activity, not
   12 independently displayed frames.

## Snapshot restore and playback

Use each original overlay snapshot and matching base image under a
read-only lock in a fresh Emulator instance. Six alternating runs,
three per OS. Timings from before create to first copied published
frame in ms. The 48 MiB creation option yields to snapshot hardware.

| Guest | Restored RAM | First frame samples | Median |
| --- | ---: | --- | ---: |
| 95 | 16 MiB | 894.171, 910.366, 915.803 | 910.366 |
| Me | 48 MiB | 1751.511, 1848.255, 1796.204 | 1796.204 |

Both resumed and remained running at one second. A first published
frame is available before resume and does not prove responsiveness.
Two separate timed digest probes per guest around the existing 64 KiB
read and hash calls recorded the following ms. No verification was
skipped.

| Guest | Read base | SHA-256 update | Total through load |
| --- | --- | --- | --- |
| 95 | 134.635, 178.058 | 699.089, 701.527 | 863.194, 907.705 |
| Me | 276.845, 330.811 | 1427.250, 1417.823 | 1774.401, 1807.835 |

SHA updates alone consumed 77–81% of load in these diagnostics.
The [S16](m9-t106-s16-snapshot-load.md) handoff already avoids the
second pass. This cost occurs on load, not once per guest operation.


## Cold boot trials

Order 95a, Mea, Meb, 95b, 95c, Mec. All six reached the terminal
marker. Raw seconds by OS in run order. Backend time is a separate
median in milliseconds. Copy through verification includes API return.

| Guest and phase | a | b | c | Median | Backend ms |
| --- | ---: | ---: | ---: | ---: | ---: |
| 95 shell | 11.819 | 11.764 | 11.651 | 11.764 | 40.06 |
| 95 copy | 0.728 | 0.695 | 0.668 | 0.695 | 14.07 |
| 95 through verification | 2.039 | 2.032 | 1.983 | 2.032 | 16.98 |
| 95 folder | 0.924 | 0.818 | 0.833 | 0.833 | 1.30 |
| 95 redraw ×12 | 0.128 | 0.126 | 0.113 | 0.126 | 0.002 |
| Me shell | 25.395 | 25.878 | 36.018 | 25.878 | 107.30 |
| Me copy | 1.465 | 0.928 | 0.900 | 0.928 | 15.28 |
| Me through verification | 5.196 | 4.758 | 3.264 | 4.758 | 24.05 |
| Me folder | 10.829 | 11.282 | 11.628 | 11.282 | 24.39 |
| Me redraw ×12 | 2.635 | 1.038 | 2.415 | 2.415 | 1.20 |

First-trial shell backend times reached 247.77 ms on 95 and 505.36 ms
on Me. Even those represented about 2% of the respective trial.
Across all six first opens the backend took 0.75–28.14 ms.
The file contains 8192 sectors. Median writes including marker traffic
were 3 and 4 sectors through CopyFileA, then 8203 and 8208 more during
verification. Cold folder median reads were 224 versus 5992 sectors.
The third Me boot stalled in terms of disk progress at 24458 sectors
read and 480 written from second 15 to 20. Keep the outlier. The exact
wait and background work distribution are unresolved. The checks
include actual guest processing and scheduling and do not isolate
Explorer, GDI or any single foreground task.

## Independent execution counts

One additional boot per guest with counters in private copies of
c_main.c, c_tlb.c and ccpusas4.c. Millions of main QUICK_EVENT_TICK
visits (work proxy, not retired instructions), optimized lin2phy
lookups, fast hit and page walk fractions of those lookups, millions
of phy_r32 and phy_w32 calls, share meeting the RAM screen below,
and D8–DF primary opcode counts. Verification here excludes copy.
Never use these instrumented runs as timings.

| Phase | Tick M | Lookup M | Fast | Walk | R32 M | W32 M | RAM | x87 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 95 shell | 213.33 | 203.19 | 89.43% | 1.08% | 54.68 | 30.76 | 99.858% | 15 |
| 95 copy | 7.66 | 14.35 | 86.88% | 2.82% | 5.75 | 3.94 | 100.000% | 0 |
| 95 verify | 35.10 | 26.83 | 90.54% | 1.52% | 6.07 | 2.73 | 100.000% | 0 |
| 95 open | 15.32 | 17.45 | 86.28% | 2.24% | 5.19 | 2.72 | 99.917% | 0 |
| 95 paint | 1.94 | 2.15 | 90.89% | 2.42% | 0.53 | 0.29 | 98.833% | 0 |
| me shell | 497.08 | 559.49 | 87.88% | 1.34% | 159.72 | 103.99 | 99.948% | 189 |
| me copy | 17.12 | 23.46 | 89.56% | 2.12% | 9.72 | 6.13 | 100.000% | 0 |
| me verify | 96.62 | 84.65 | 89.93% | 0.98% | 25.30 | 15.85 | 100.000% | 0 |
| me open | 211.25 | 245.22 | 88.88% | 1.25% | 74.13 | 52.47 | 99.904% | 1372 |
| me paint | 44.38 | 48.05 | 88.63% | 1.40% | 15.10 | 9.00 | 98.993% | 500 |

RAM screen counts four bytes within memory and wrap bounds, page
offset at most 4092 and readSelfMod(addr,4) reporting SAS_RAM. This
checks endpoint types. It does not prove all intervening bytes or
all side effects can be handled by a single access. Percentages are
rounded. The current phy_r32 reads two words via phyR and phy_w32
writes two ordered words via phy_w16. The Me first folder took
roughly 14 times as many tick visits as 95, close to the observed
time ratio. The guest workloads differ materially even with the same
file count. No inference of a 14× emulator slowdown per instruction.

## Execution sample distribution

Two separate diagnostic processes per OS, same cold workload. Pool
samples within each phase. Sample the VM executor's instruction
pointer at randomized 1.2–4.477 ms delays plus scheduling overhead,
normalize by image base and map to disassembled symbols. These are
wall-position shares including host waits. Inlined work is attributed
to the containing symbol. Address includes d_mem and limit_check,
translation is lin2phy and xtrn2phy, bus is phy_, c_sas_ and sas_
prefixes. Other categories omitted. One 95 boot partially overlapped
a separate counter run. One Me list measured 340×236 in diagnostics.
Small redraw samples for 95 support no fine ranking.

| Guest and stage | n | ccpu | Address | Translation | Bus | Outside mapped code |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 95 copy | 403 | 35.5% | 13.4% | 12.9% | 12.4% | 3.0% |
| 95 folder | 538 | 48.7% | 13.8% | 9.5% | 8.7% | 0.6% |
| 95 paint | 81 | 54.3% | 8.6% | 13.6% | 3.7% | 0.0% |
| 95 shell | 7337 | 38.3% | 11.3% | 8.5% | 8.4% | 11.5% |
| 95 verify | 858 | 46.0% | 17.4% | 9.6% | 8.2% | 0.2% |
| me copy | 784 | 38.6% | 16.7% | 9.9% | 12.8% | 2.2% |
| me folder | 7367 | 40.6% | 16.0% | 11.4% | 10.6% | 1.2% |
| me paint | 1191 | 42.1% | 15.1% | 9.6% | 8.9% | 1.2% |
| me shell | 16219 | 41.0% | 15.3% | 10.6% | 9.7% | 1.6% |
| me verify | 1995 | 43.9% | 18.2% | 8.9% | 8.4% | 0.6% |

The fetch and dispatch region and EIP update together account for
1603/16219 Me shell and 672/7367 Me directory samples within these
totals. See c_main.c near 779 and 4156 and c_mem.h. This does not
price individual assembly instructions. Named video leaf functions
accounted for 2/7367 Me directory and 1/1191 Me redraw samples.
Emulated graphics code still runs in ccpu. The physical window was
not measured.

## Restored playback is a different workload

Separate five-second diagnostic runs of the original snapshots showed
active media players, not idle desktops. The executor accumulated
about 4.69 user and 0.09 kernel seconds each. That is close to one
logical processor. Windows 95 MIDI playback yielded 1517 samples,
40.8% ccpu, 11.9% d_mem, 11.3% lin2phy and 9.4% phy_r32 plus phy_w32.
Me Windows Media Player TOWN yielded 1527 samples, 42.8% ccpu,
5.4% d_mem and 5.2% lin2phy. Floating-point environment functions
accounted for 190/1527 (12.4%) in Me playback versus just 1/7367
in its first folder.

A separate 5.001 s Me playback count observed 197933 fesetround
calls (197923 FLDCW), 1202064 feclearexcept and 3310338 fetestexcept.
PostCheckOUP contributed 988996 triples and CheckOUPForIntel 114450
triples. Follow cfpu_def.h to the MinGW runtime. Overflow and
underflow handling can change the subsequent precision flag.
A single early combined read is not yet demonstrated equivalent.

## Within-session repeats

Two additional completed sessions per OS in 95, Me, Me, 95 order with the same
cold sequence extended after the initial redraw. Wait seven guest
seconds and redraw again. Close that folder, wait one second after
window destruction and reopen the same directory through ShellExecuteA.
Require a 128-item visible list again. After five guest seconds repeat
the 12 redraws. Seconds below include background work. Use these as
within-session comparisons only. Timing varied across sessions. The
initial probe preparation stopped on source decoding before execution.
Both repeats used the same UTF-8 setup and stripped guest executable.

| Trial | First open | Draw | Later draw | Reopen | Reopen draw | Sectors read first / reopen | Reopen list |
| --- | ---: | ---: | ---: | ---: | ---: | --- | --- |
| 95 | 1.085 | 0.162 | 0.162 | 0.908 | 0.158 | 224 / 0 | 468×207 |
| me | 14.391 | 4.483 | 2.235 | 8.551 | 0.666 | 8272 / 232 | 340×236 |
| meb | 16.194 | 5.226 | 2.198 | 6.950 | 0.682 | 8232 / 280 | 340×236 |
| 95c | 1.138 | 0.155 | 0.152 | 0.916 | 0.160 | 224 / 0 | 468×207 |

In both Me sessions reopening reduced disk traffic substantially.
List readiness still took several seconds. Backend time during the
two reopens was 9.32 and 1.31 ms respectively. Redraw dropped again
after reopening, with different client height and background activity.
No causal split between caching, shell startup, content and layout
is established. Keep these results separate from the formal set.

One extra 95 boot (95b) before the successful 95c retry remained
at 640×400 with 5056 sectors read and six written from second 10
until the 170 s cutoff. Exclude that run as inconclusive. Retry 95c
used the same disposable image with a fresh overlay while 95b was
still running. The stall preceded the startup marker. Investigate
it independently with boot progress and device event tracing before
attributing it to any subsystem.

## Recommendations for a separately admitted experiment

1. Start with memory operands. Separate d_mem addressing modes and
   segment checks from the common successful lin2phy probes. Measure
   repeated work per operand before considering any changes. In
   parallel, test whether phy_r32 then phy_w32 can process ordinary
   RAM once instead of twice inside the existing physical owner.
   First prove the whole four-byte span is homogeneous, preserve
   ordered fallback for page edges, A20 wrap, video, ROM, mapped
   devices and side effects, and verify unaligned little-endian
   semantics. Do not add another cache. S3 already covers bulk SAS.
   The low page walk fractions do not support starting with a larger
   TLB. [T103 P6](m9-t103-s4-throughput.md) found mixed effects
   from generic LTO and search rearrangement.
2. Profile frequent fetch and EIP transitions separately from the
   whole ccpu switch. Test only changes preserving instruction
   boundaries, prefixes, page faults, 16-bit wrapping, interrupts
   and debugger observations. Avoid treating the whole ccpu share
   as removable overhead.
3. Split off the playback case. Establish when host rounding state
   is actually unchanged and when exception queries can safely share
   results. Compare flags, rounding, exceptional inputs, sound output
   and snapshot resume. Do not change global floating-point policy.
4. For restore latency alone, benchmark SHA-256 throughput with
   identical digest semantics, CPU support and configuration. Keep
   full medium verification and one-pass ownership. No persistent
   trusted digest from file size or timestamp.
5. Do not start with a new disk cache or painter rewrite. Separate
   the Me startup wait from CPU work with guest timer, wakeup and
   device event counts. Measure visible presentation and input
   independently before making host UI claims.

For each future isolated candidate alternate baseline and candidate
on both SPC386 and SPC486, using fresh overlays, matched geometry,
matching CPU and configuration, unchanged completion and byte checks,
warm and cold phases and independent diagnostics. Require consistent
end-to-end improvements exceeding variability without regressions
in the other OS or workloads. No speedup has been measured here.
