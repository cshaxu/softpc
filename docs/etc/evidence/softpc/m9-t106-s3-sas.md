# T106 S3 P1 linear SAS transfers

## Production boundary

The [S1 caller audit](m9-t106-s1-mirror.md) identified the INT 13h diskbios
scratch buffer. The [S2 experiment](m9-t106-s2-windows-me.md) measured
the linear loops in Windows Me. Both no-check aliases already delegate
to the same public functions. The physical PRS/PWS, IDE controller,
CPU instructions and NTVDM64 service remain independent.

Both directions use one loop. Request the same read/write, CPL and
VM flags as the XP BIOS byte functions. A failed translation consumes
one byte through the shared original fault body. Retrying the scalar
entry there would translate twice. After A20 masking, batch only RAM
within the physical extent and the current 4 KiB page. The type map
is indexed by address shifted right 12. Each new page needs its own
translation even for consecutive linear addresses. Use the existing
physical byte operations for other types and out-of-range addresses.
A buffer within the machine allocation also takes the byte route so
forward overlap can propagate writes. No extra buffer or public ABI.

## Measurement

Repeated the S2 protocols with the same observer, 48 MiB SPC486,
private Windows Me boot media, fresh overlays, fixture audio and no
frontend. Each trial starts a new process. The host disk cache remains
enabled. G and A use d8aff7da ccpusas4.c (Git blob 51127ca35dedb805dfde163ab8dbccbe2e2ab4ca).
H and B link the release object in the same position with the same
machine archive. Its SHA-256 before timing and after cached rebuild was
d4585ad15993c776b8f659a09c1fa2efbf15974d6f709ac7d57920e3ae512a7a.
These timings exercise the machine in a measuring harness. They
exclude frontend presentation and do not time the shipping EXE.

Seconds from the start of a 16 MiB copy through each marker. Check
reads the entire destination, verifies length and samples every 257
bytes in each 32 KiB block. CPU is host process time through check.

| Order | Copy | Flush | Check | CPU |
| --- | ---: | ---: | ---: | ---: |
| G1 | 8.0810 | 8.1253 | 11.8513 | 11.6562 |
| H1 | 5.4536 | 5.8240 | 8.2976 | 8.0469 |
| H2 | 7.1583 | 7.1707 | 11.0722 | 10.8281 |
| G2 | 6.3183 | 6.3314 | 10.5221 | 10.3438 |
| H3 | 6.1605 | 6.1740 | 9.8551 | 9.7344 |
| G3 | 7.1744 | 7.1892 | 10.9845 | 10.8125 |
| G4 | 7.8428 | 7.9207 | 11.4481 | 11.2812 |
| H4 | 5.9229 | 5.9371 | 9.0493 | 8.9219 |
| G median | 7.5086 | 7.5550 | 11.2163 | 11.0469 |
| H median | 6.0417 | 6.0556 | 9.4522 | 9.3281 |

Elapsed medians fell 19.54%, 19.85% and 15.73%. Process CPU through
check fell 15.56%. Three pairs improved, including both orderings.
H2 took 0.8400 s longer to copy than G2. The magnitude varies, but
the median gain reproduces S2 with the production implementation.
The observer counted 21789–26647 sectors written through flush and
32797–33024 through check, including background activity. Flush
return is insufficient evidence of persistence.

The second workload measures shell availability from machine start,
4 MiB copy, copy through full byte comparison, then opening a folder
until Explorer shows 128 items. Times in seconds.

| Order | Shell | Copy | Check | Folder |
| --- | ---: | ---: | ---: | ---: |
| A1 | 32.9071 | 1.2818 | 6.2366 | 8.3033 |
| B1 | 32.0438 | 1.2506 | 5.4505 | 9.6578 |
| B2 | 33.0686 | 1.1769 | 5.7999 | 8.6975 |
| A2 | 31.4593 | 1.4042 | 5.7276 | 7.9484 |
| B3 | 30.7130 | 1.0247 | 4.9302 | 7.4377 |
| A3 | 33.4755 | 1.3595 | 5.4620 | 8.0770 |
| A4 | 34.2729 | 1.2474 | 5.6056 | 8.9279 |
| B4 | 34.3705 | 1.2701 | 5.6884 | 7.9864 |
| A median | 33.1913 | 1.3207 | 5.6666 | 8.1902 |
| B median | 32.5562 | 1.2138 | 5.5695 | 8.3420 |

All sixteen runs reached the final marker. The small copy saved
0.107 s at the median but only 0.097 s through check and the copy
direction differs from S2. Shell, check and folder each split two
pairs each way. No general startup, small-copy or folder gain claimed.

## Correctness and cost

SPC386 and SPC486 each passed 160 BIOS access cases plus six original
ROM fallback cases. A three-byte request distinguishes one successful
page translation from one translation per denied byte. Re-linking the
SPC486 test with the baseline failed exactly 30 successful mapping
counts as expected. A disposable retry via the scalar API failed
exactly ten denied cases with six translations instead of three.
The harness also verifies 4098 bytes across three pages with a remapped
middle page, ROM write suppression and reads, and both directions of
forward overlap via A20 wrap. Partition, VGA frame and CHAIN2 tests
passed. The frame suite reads video through the linear API.

The fixed XP selected audit over 479 paths changed from 628 U0
(+2416/-2452) to 633 (+2466/-2478). The unchanged six exclusions
account for 967 lines. Effective totals moved from 622/3901 to
627/3977. Only base/ccpu386/ccpusas4.c changed, from 10 U0 (+12/-9)
to 15 (+62/-35). The five sites cover a shared loop, two call sites
and the two shared fault bodies. Both preprocessors retain XP lines
940, 957, 984, 1599 and 1792. The physical Git change is +55/-26
including those directives, plus +55/-8 in one test. With comments
and strings stripped, lexical decision tokens (if, for, while, case,
catch, ternary and logical operators) rose from 106 to 117 in the
production file and 43 to 55 in the test. No new module or dependency.

## Delivery

Two full ninja-ccache-tests-x86 builds refreshed the product stamp.
The stale EXE failed the second stamp check as required. After the
first three unit tests, a temporary PowerShell argument binding error
stopped the launcher before the next group. Resumed with the same
build. All 185 unit, 17 check and 15 integration tests passed.
Both assets/binary and O:/assets/softpc-win95 received softpc32.exe
with verified build stamp and SHA-256
7035b2057e19037c716d51ef78fc21f171dd0202bb9b3d21f6611173663901fb.
