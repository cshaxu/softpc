# T106 S2 Windows Me SAS experiment

## Decision boundary

Owner requested a repeatable improvement in ordinary use before
admission. Review the Windows Me workload, file integrity, opposite
execution orders, variability and the actual fraction spent copying.
A faster primitive alone cannot establish a faster application.
No production changes. The [S1 investigation](m9-t106-s1-mirror.md)
identifies the XP loops and the different NT service.

## Method

SoftPC aa91c3f3, existing x86 SPC486 release compile commands and machine
archive, 48 MiB. A uses the current ccpusas4.c, whose two linear loops
match fixed XP. B uses a private build replacing just c_sas_loads and
c_sas_stores bodies with a common transfer. Split at 4096 bytes, check
paging with write, CPL and VM flags, apply the wrap mask, check physical
extent and RAM type and memcpy a span. Other accesses retain scalar
dispatch. No NT lease, scheduler or guest driver change. The exploratory
version can repeat a translation on fallback and does not qualify
overlapping buffers. No production suitability inferred.

Each invocation cold boots a new machine on a fresh overlay of the
same private 1 GiB FAT16 copy. No saved state. Host disk cache was
not flushed. The startup folder runs a 32-bit GUI subsystem test
application. A common observer timestamps write-through marker sectors
at host_fdisk_wt using the host performance counter. Run the actual CPU,
disk and OS shell with heartbeat and fixture audio, without the external
KVM frontend. Intervals include marker overhead. Startup begins before
machine creation and ends when the startup program finds Shell_TrayWnd.
This measures shell availability, not all background activity ending.

After 2.5 seconds request CopyFileA to a new file on C. Measure its
return separately from the subsequent complete readback. Check size
and every byte against (32 KiB block index + byte offset) modulo 256.
After 500 ms open a folder of 128 text files via ShellExecuteA. Require
no pre-existing folder window, then a visible CabinetWClass or
ExploreWClass with SysListView32 reporting 128 items. Poll every 50
guest ms. This does not measure the final host paint. No user input
or desktop automation was used.

## Timed trials

Seconds, no SAS counters. Each row reached the final marker. No pilot
or diagnostic run included. Copy plus check starts at the same marker
as CopyFile. Cached writes can continue after CopyFile returns.

| Order | Shell | 4 MiB copy | Copy plus check | Folder |
| --- | ---: | ---: | ---: | ---: |
| A1 | 33.1533 | 1.4452 | 6.8508 | 8.4861 |
| B1 | 36.0137 | 1.2459 | 5.7874 | 9.2218 |
| B2 | 34.4714 | 1.5943 | 6.7926 | 9.1143 |
| A2 | 35.2596 | 1.6322 | 6.8474 | 10.0032 |
| B3 | 35.6215 | 1.6235 | 6.5736 | 8.8118 |
| A3 | 34.7898 | 1.3294 | 6.2878 | 9.4312 |
| A4 | 35.5115 | 1.4194 | 6.1122 | 9.3928 |
| B4 | 32.3142 | 1.5495 | 6.2028 | 9.1556 |
| A median | 35.0247 | 1.4323 | 6.5676 | 9.4120 |
| B median | 35.0464 | 1.5719 | 6.3882 | 9.1349 |

B was faster in 2, 2, 2 and 3 pairs respectively. Median changes
were +0.06%, +9.75%, -2.73% and -2.94% in elapsed time. Overlapping
ranges and reversals do not establish a stable benefit or slowdown.

## Separate diagnostics

One instrumented pair timed the two SAS functions, including timer
overhead. The shell interval moved about 19.2 MB in either build.
The 4 MiB copy interval moved 4231680 and 4224512 bytes respectively.
Cumulative SAS time in milliseconds was 658.168 and 3.223 to shell,
158.600 and 0.649 during copy, 328.689 and 1.517 during copy plus check,
113.715 and 0.550 during folder open. Background activity varies.
The original copy cost alone was about 12% of that diagnostic copy,
versus roughly 2% of startup and 1% of folder open. These are single
observations, not the paired end-to-end results.

Both diagnostic builds counted zero executions of the two local
L21_1if_d and L21_69if_d jumps. Separate initial probes also counted
zero bytes through c_sas_PRS/PWS during this workload. Do not use
these workloads to justify changing CHAIN2, physical transfers or
IDE PIO. Other guests and graphics modes can exercise different paths.

## Isolated correctness checks

Both A and B on SPC386 and SPC486 passed a private bios_access_smoke
variant using bulk reads and writes with 120 permission cases per link,
the six original ROM fallback width cases, noncontiguous physical pages,
a ROM second page and A20 wrap. The first A20 test failed on A because
its own page tables above 1 MiB wrapped. Test A20 with paging off,
then restore paging before permission tests. The matrix checks access
and effects, allowing repeated translations. It does not certify the
full SAS contract or replace a release regression.

## Follow-up on larger copies

The observed 12% copy fraction motivated a separate 16 MiB test
after the initial matrix. Same machine and SAS objects, a separate
private image for the larger file and revised guest application.
G is A and H is B. Reopen the destination for writing immediately
after CopyFile, request FlushFileBuffers, close, then read the entire
file and check size and every 257th byte per 32 KiB block. Require successful copy, flush, size and read checks. Times below are seconds.
Copy, flush and check columns share the same start. CPU measures
host process kernel plus user time through the readback. The shell
column is an ancillary observation on this second image.

| Order | Shell | Copy | Through flush | Through check | CPU |
| --- | ---: | ---: | ---: | ---: | ---: |
| G1 | 34.134 | 7.9049 | 7.9285 | 11.9395 | 11.8125 |
| H1 | 29.898 | 5.3225 | 5.7475 | 8.9590 | 8.7656 |
| H2 | 30.652 | 6.0144 | 6.0309 | 10.3010 | 10.1094 |
| G2 | 41.051 | 6.8631 | 6.8880 | 10.5003 | 10.3438 |
| H3 | 33.558 | 6.5485 | 6.5600 | 9.8804 | 9.7500 |
| G3 | 34.208 | 8.3648 | 8.3777 | 12.6789 | 12.6094 |
| G4 | 36.122 | 8.2486 | 8.2781 | 12.7359 | 12.6250 |
| H4 | 35.478 | 6.6534 | 6.6667 | 9.7294 | 9.6094 |
| G median | 35.165 | 8.0768 | 8.1033 | 12.3092 | 12.2109 |
| H median | 32.105 | 6.2815 | 6.2955 | 9.8049 | 9.6797 |

Copy improved in four of four pairs, saving 0.849 to 2.583 seconds.
Median elapsed time fell 22.23% through copy, 22.31% through flush
and 20.34% through check. CPU through check fell 20.73%. The virtual
disk recorded 20803 to 26911 written sectors by flush return and
32792 to 32974 by final verification, including background activity.
A flush return alone cannot establish persistence. The second set
also booted faster but the primary startup comparison did not
reproduce this. Do not attribute the whole difference to SAS or
extrapolate to all disk modes, host display or general startup.

## Disposition

Recommend a narrowly scoped implementation review for large linear RAM
transfers only. The disposable B diff against A is three U0 (+20/-26)
in ccpusas4.c. Before any product change, minimize XP divergence,
preserve original fallback behavior and distinguish RAM aliases and
ROM/video, then repeat the workloads on the actual proposed release.
No admission on small copies, folder or startup evidence alone.
No new mirror differences, tests, binaries or guest assets shipped.
Candidate source SHA-256 0e73939d681b9bacd824cc095b889697e4a8fe642831f236b5c259e613b524e0.
