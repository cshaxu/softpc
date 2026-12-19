# Physical WORD reads

At 6a9486b4 compare the same-page RAM word candidate with NTVDM64
44677244ecc0ea5ed29728eb79205565d3771f44 and fixed XP. Limit the
production change to that exact block. Preserve the fallback, A20,
page/type and physical extent contracts. Cover all 19 peer checks on
the contiguous SoftPC mapping, retain both guest CPUs and measure both
the local operation and real guest work before deciding under L5.
No external repository is a product or acceptance dependency.

## Contract and fixture

XP blob 57aa76d5ef8fcdecee960896caac3cea4420c9c2 line 615.
Both CPU profiles use c_mem.h phy_read_word from supervisor and virtual
reads in c_page.c and vector fetches in c_intr.c. BIOS word access uses
the same function with either a translated or an unpaged address.
READ_SELF_MOD covers 4 KiB. SoftPC's c_GetPhyAdd adds an offset to one
contiguous region. The target is little-endian x86. The masked page
offset test rejects 4095 (including UINT32_MAX) before phys + 1, then
the exclusive extent check rejects a partial last word. A single
two-byte memcpy is valid for same-page SAS_RAM, including odd offsets.
Any miss passes the original unmasked address and original word callback
to phyR, which owns wrapping, mixed types, device dispatch and sentinels.

Extend the existing CPU-profile physical test beside its 16 MiB + 113
byte tail. One A20 alias, RAM/ROM seam, odd ROM read and eight offsets
4089 through 4096 read before and after a high-byte change give the 19
peer cases. External reversed physical backing has no SoftPC equivalent.
Keep the existing nonadjacent linear-page CPU test. Add two inaccessible
page controls and the final incomplete word and maximum address. No
production test hooks. Both profiles use the same fixture.

## Measurement method

Use the existing GCC Release commands, order-preserving archive member
replacement, same firmware and test audio sinks. A is 6a9486b4. B changes
only phy_r16. Alternate AB and BA per profile with opposite initial order.
Use fresh processes and machine overlays. Keep timings separate from
instrumented correctness probes. Isolated inputs and copies live below
build only. No guest desktop input or external media changes.

Two fresh runs per arm and profile for the physical microbenchmark.
Read 4096 positions spaced four bytes apart starting at 30000h or
120001h, 30 million reads per interval. Discard one warm-up interval per
address and run, then record four. Every sum was 2362554624 modulo 2^32.
Low/high medians in ns per read: SPC486 3.867/3.983 to 3.117/3.017,
SPC386 3.567/3.783 to 2.617/3.067. Local GCC already inlined the original
address arithmetic. The new hot path replaces two byte loads and assembly
with one zero-extending word load. Do not transfer the peer's percentages.

The runtime restart fixture on a 16 MiB machine reached the actual DOS
prompt and Windows 3.1 Program Manager caption, using the Win31 installed
image and a fresh overlay per process. Exclude a warm-up pair and the
300 ms pause before typing WIN. Eight pairs per CPU with affinity mask
0xf00. No repeatable startup improvement.

DOS work used private image copies with disposable AUTOEXEC commands and
one logical processor (mask 0x100). Initial screen markers covered 18
recursive Windows directory listings, 14 case-insensitive searches for
Windows in SETUP.TXT and 12 read-only CHKDSK invocations per sample.
An additional screen-based copy/checksum/sort experiment sometimes saw
two markers in one published frame. Discard that series, including the
near-zero copy intervals. Repeat using an isolated guest marker at port
E9h observed by the link-time OUT8 wrapper. This captures QPC and
executor thread cycles at each stage without sampling the host desktop.
The direct series includes DOS marker command overhead in both arms.

In a separate eight-pair run DOS COPY duplicates SETUP.EXE. A guest COM
program opens both files and verifies all 422080 bytes using 16 KiB
buffers and REPE CMPSW, checking lengths and equality on each of 40
passes. Any error prevents the next marker. CMPSW reaches both F_Xw
and F_Yw, vir_read_word and phy_read_word. QBASIC then Shell-sorts
2048 integer keys (13*i modulo 2048) and checks each sorted value.
Only successful ordered markers count. No timing code ships.

## Decision and negative controls

File comparison improved on 7/8 SPC486 pairs (466.45 to 447.01 ms,
4.2%) and 6/8 SPC386 pairs (478.13 to 436.96 ms, 8.6%). Executor cycles
fell in 7/8 pairs on each profile. This qualifies the read-heavy DOS
case under L5. It does not establish faster general Windows use, COPY
or sorting. The SPC486 COPY median increased by 2.86 ms while the SPC386
median decreased by 8.05 ms. Report these mixed outcomes separately.

Baseline and candidate passed the expanded fixture on both profiles.
Four independent negative builds removed one condition each. Removing
the A20 mask broke the alias, checking only the starting byte broke
the partial tail, dropping type selection broke the inaccessible read,
and omitting the page guard broke the RAM/inaccessible seam. All eight
negative runs failed as expected. The last mutant also read the maximum
address incorrectly on SPC486 and terminated abnormally on SPC386 after
the seam failure. Only the unmodified candidate proceeds to delivery.

The SPC486 FIND direction reversed between screen and direct markers.
Do not infer a general search improvement or regression.

## XP ledger

Audit-MirrorDiff on the pinned XP selection before and after changes
only ccpusas4.c among 479 paths. XP 615 (selected 554, local 587) adds
one U0 site. The file moves from 18 to 19 sites, +79/-35 to +85/-36,
with 17 U3 blocks throughout. Git +7/-1 includes the diagnostic reset
to XP 616. Selected totals move from 656 (+2556/-2497) to 657
(+2562/-2498), both 467 U3 blocks. Excluding the unchanged six
disconnected deletions (967 lines) gives 650 (+2556/-1530, 4086)
to 651 (+2562/-1531, 4093). No further DWORD or write changes.

## Samples

Times in ms except where labeled Mcycles. Each row lists A then B in matching pair order. The faster count is strict B wins.

| Profile and work | A | B | Medians A/B | Faster |
| --- | --- | --- | --- | ---: |
| 486 low | 116, 117, 116, 120, 110, 125, 105, 108 | 82, 99, 91, 142, 79, 98, 96, 84 | 116.00/93.50 | 7/8 |
| 486 high | 120, 119, 133, 126, 124, 118, 110, 111 | 87, 81, 96, 82, 103, 91, 90, 102 | 119.50/90.50 | 8/8 |
| 486 DOS | 2218.0, 2250.0, 2219.0, 2235.0, 2234.0, 2235.0, 2234.0, 2218.0 | 2219.0, 2235.0, 2219.0, 2234.0, 2234.0, 2235.0, 2234.0, 2234.0 | 2234.00/2234.00 | 2/8 |
| 486 Windows | 1234.0, 1234.0, 1343.0, 1344.0, 1250.0, 1140.0, 1234.0, 1016.0 | 1250.0, 1219.0, 1453.0, 1250.0, 1344.0, 1235.0, 1015.0, 891.0 | 1234.00/1242.50 | 4/8 |
| 486 DIR | 1336.498, 1398.061, 1307.568, 1324.43, 1397.938, 1307.382 | 1422.446, 1457.714, 1298.106, 1211.085, 1304.705, 1210.689 | 1330.46/1301.41 | 4/6 |
| 486 FIND | 993.964, 1240.584, 1126.18, 1111.103, 1242.201, 1201.746 | 1209.452, 1317.79, 1211.962, 1208.649, 1338.572, 1195.387 | 1163.96/1210.71 | 1/6 |
| 486 CHKDSK | 1877.595, 1942.815, 1997.93, 1959.949, 2076.152, 1892.859 | 1854.797, 1734.567, 2024.547, 1804.521, 1753.15, 1877.718 | 1951.38/1829.66 | 5/6 |
| 486 DIR port | 1462.753, 1287.638, 1688.476, 1769.293 | 1406.894, 1301.381, 1807.444, 1748.396 | 1575.61/1577.64 | 2/4 |
| 486 FIND port | 1188.074, 1279.955, 1762.209, 1587.665 | 1131.439, 1103.017, 1723.117, 1436.009 | 1433.81/1283.72 | 4/4 |
| 486 CHKDSK port | 2047.72, 1833.059, 2228.042, 2755.477 | 2018.817, 1838.736, 2558.027, 2567.015 | 2137.88/2288.42 | 2/4 |
| 486 COPY | 66.204, 61.9, 58.263, 63.969, 57.788, 59.816, 59.031, 71.321 | 64.303, 65.596, 63.14, 55.078, 66.437, 61.995, 60.753, 76.637 | 60.86/63.72 | 2/8 |
| 486 compare | 463.183, 453.755, 479.321, 467.646, 490.066, 465.254, 455.686, 479.386 | 442.658, 458.714, 459.364, 438.788, 466.752, 435.712, 451.354, 428.397 | 466.45/447.01 | 7/8 |
| 486 QBASIC | 614.619, 598.71, 614.281, 625.784, 654.345, 610.794, 586.778, 588.69 | 636.175, 605.634, 650.949, 542.791, 568.892, 587.501, 573.713, 595.162 | 612.54/591.33 | 4/8 |
| 486 compare Mcycles | 872.64, 870.77, 895.59, 883.11, 922.6, 892.32, 877.75, 906.06 | 840.19, 870.97, 861.27, 844.02, 862.84, 835.06, 860.48, 815.06 | 887.72/852.25 | 7/8 |
| 386 low | 137, 122, 126, 103, 96, 98, 99, 111 | 88, 78, 77, 86, 72, 77, 80, 79 | 107.00/78.50 | 8/8 |
| 386 high | 99, 118, 104, 96, 116, 111, 122, 144 | 95, 92, 109, 90, 89, 92, 106, 80 | 113.50/92.00 | 7/8 |
| 386 DOS | 2250.0, 2234.0, 2250.0, 2234.0, 2250.0, 2234.0, 2219.0, 2234.0 | 2250.0, 2234.0, 2250.0, 2235.0, 2234.0, 2235.0, 2235.0, 2219.0 | 2234.00/2235.00 | 2/8 |
| 386 Windows | 1344.0, 1250.0, 1328.0, 1219.0, 1203.0, 1234.0, 1015.0, 907.0 | 1343.0, 1234.0, 1344.0, 1360.0, 1234.0, 1235.0, 1016.0, 1032.0 | 1226.50/1234.50 | 2/8 |
| 386 DIR | 1295.893, 1440.62, 1197.879, 1309.903, 1312.714, 1224.284 | 1428.913, 1351.426, 1304.567, 1336.239, 1210.38, 1307.003 | 1302.90/1321.62 | 2/6 |
| 386 FIND | 1246.075, 1111.491, 1108.335, 1201.442, 1210.396, 1101.241 | 1197.537, 1217.545, 1182.706, 1221.412, 1206.043, 1435.533 | 1156.47/1211.79 | 2/6 |
| 386 CHKDSK | 1841.497, 1975.646, 1871.127, 1898.356, 1859.454, 1764.93 | 2127.785, 1976.416, 1802.624, 1733.271, 1754.271, 1853.785 | 1865.29/1828.20 | 3/6 |
| 386 DIR port | 1427.038, 1328.956, 1668.491, 1586.489 | 1468.881, 1747.837, 1614.006, 1647.638 | 1506.76/1630.82 | 1/4 |
| 386 FIND port | 1248.476, 1144.254, 1657.429, 1512.737 | 1122.733, 1591.886, 1378.096, 1657.789 | 1380.61/1484.99 | 2/4 |
| 386 CHKDSK port | 1906.129, 2332.435, 2340.156, 2592.753 | 1928.489, 2496.992, 2400.144, 2432.101 | 2336.30/2416.12 | 1/4 |
| 386 COPY | 67.567, 57.648, 58.22, 73.072, 64.607, 69.282, 79.432, 74.933 | 59.902, 56.86, 65.199, 71.65, 65.63, 58.62, 60.837, 58.087 | 68.42/60.37 | 6/8 |
| 386 compare | 484.916, 466.413, 461.869, 471.354, 462.946, 516.534, 494.075, 489.146 | 440.572, 520.077, 465.266, 424.8, 432.877, 460.483, 430.43, 433.339 | 478.13/436.96 | 6/8 |
| 386 QBASIC | 638.524, 648.167, 591.33, 581.955, 589.574, 604.258, 618.094, 610.075 | 601.018, 620.683, 597.64, 597.816, 597.643, 555.785, 580.576, 574.775 | 607.17/597.64 | 5/8 |
| 386 compare Mcycles | 920.0, 887.56, 888.51, 895.57, 899.35, 937.22, 946.57, 935.07 | 846.81, 955.67, 879.6, 812.6, 828.01, 867.21, 829.42, 827.37 | 909.67/838.12 | 7/8 |

## Qualification and self-review

First pass passed 189 units and 16 integrations. Registering this proposal
in Git and refreshing the reviewed local digest resolved both gate failures.
The full rerun passed all 225 (including 20 checks, desktop and native audio).
CMake 4.4.1 configure, cached build, rebuild, publish and test seconds
were 3.152, 5.357, 5.08, 6.851, 49.959. Both published executables match
579028acfe1765564b7892ba22e3c4ddb64a7c2bea3c9c10011bd896e1b84e1c.

- Performance is workload-specific as measured above.
- phy_r16 complexity rises from 1 to 4 counting short-circuit terms.
  Each guard has an independent failing control. One return remains.
- Existing SAS owns the load. No new component, state or public surface.
- Source +7/-1, test +34/-1. Git function bytes match the peer.
- Dependency direction stays unchanged. Both profiles use the same object.
- The existing CPU-profile fixture owns all 23 added checks.
- Archive reuse isolated the sole changed object. It matched the formal
  object byte for byte. Use direct markers for short workloads, and verify
  tracked links and local hashes before launching future full runs.

## Closure

Closed as requested after verification of 6ef59f75 on origin/main.
Review against 6a9486b4 confirms only phy_r16 changed in production.
The committed tree matches the reviewed tree. Temporary work was
removed and the build residue check passed. T106 remains open.
