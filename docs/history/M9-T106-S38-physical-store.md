# Physical WORD stores

Compare the unchanged S37 binary inputs (O) with A, a single RAM store
in the existing dispatch, and B, a same-page RAM bypass after the
existing extent check. Keep the existing ownership of A20, physical
range, mixed pages and device callbacks. Evaluate RAM access cost,
verified DOS work, application timings and both guest CPU profiles.
Require repeatable guest benefit and preserved correctness for adoption.
Prefer fewer XP changes and branches if results are comparable.

## Scope and controls

The only production candidate is phy_w16 in base/ccpu386/ccpusas4.c.
At b78cdb37 a search for phy_write_word, vir_write_word, phy_w16 and
c_sas_storew finds the production CCPU store (including P_Yw for MOVSW
and STOSW), supervisor access, BIOS stores and split DWORD fallback.
c_page.c owns translation and split linear stores. c_sas_storew issues
two byte writes for offset 4095. The direct physical entry uses the
masked start and readSelfMod checks both page types. A direct mixed
physical pair takes the existing special dispatch, so exercise the
RAM/ROM split through the linear entry. The supported host is x86
little endian, guest RAM is one contiguous area with one executor.
No second A20 mask, observer or device callback exists inside write_word.
Byte stores, the DWORD shortcut and the S37 read were checked and held
fixed. No peer dependency or shared owner edits.

Use the cached Release compiler command and replace one object in copies
of both machine archives in the same member order. O matches the original
object. O writes high then low with a RAM base reload. A at XP 860
replaces the RAM call with a two-byte memcpy (+1/-1), also affecting
ordinary cross-page RAM. B after XP 855 uses the existing masked address
and extent check, tests offset != 4095 and SAS_RAM, copies and returns
(+4/-0 plus diagnostic reset to 856). Both compile to one word store.
Only B bypasses the second page lookup and jump table. Each costs one
effective XP site. A adds no decisions. B adds two short-circuit decisions
and a return. Neither changes the ABI, storage owner or special mappings.

The extended CPU profile fixture passed both profiles on all three arms.
Check little-endian bytes and adjacent guards at offsets 4089 to 4096,
A20 alias and high backing, ROM and inaccessible suppression, mixed linear
split and existing partial DWORD tail and nonadjacent frame checks.
A combined mutant without masking or RAM selection failed the alias,
ROM and inaccessible checks on both profiles. The one-byte mutant exited
abnormally before the checks and supplies no assertion-specific evidence.

## Measurements

Each row gives six observations in matching round order. Medians are
independent. Wins count strict reductions in the same round. Paired
percentages use the median of individual (O - candidate) / O fractions.
Cycles refer to the executing host thread. Times in ms unless marked.
The host was shared. Compare within series, never across affinity masks.

- Micro uses fresh processes in all six permutations per CPU, 1M warmup
  then 8M writes per region, addresses 30000h and 120001h plus 4096
  offsets at stride four, verifying all final values. Mask 80h. An earlier
  QPC-only pilot on mask 40h was stopped after five rounds due to severe
  preemption. Exclude it from benefit estimates.
- DOS 1 runs OAB OBA AOB ABO BOA BAO on SPC486 and reverses each triple
  on SPC386. Mask 100h. DOS 2 reverses the round order on mask 80h,
  without Windows startup. Both boot disposable Win31 image copies on
  fresh overlays. Isolated OUT8 markers capture QPC and thread cycles.
  COPY duplicates SETUP.EXE. A DOS COM program reads that file in 16 KiB
  chunks, moves them with REP MOVSW, checks every word with REPE CMPSW
  and verifies the low 16 bits of length each pass, 60 passes. The fill
  control writes 8192 words 1300 times and checks both ends. No timer
  hook is in the shipped product.
- Scroll 1 uses the first DOS order and affinity. A DOS program reads
  41724 bytes of SETUP.TXT, renders the 1003 lines in an 80 by 25 text
  buffer six times, moves 24 rows up per line, clears the final row and
  appends up to 80 characters. Check attributes and the final character
  sum 51281 against independent image decoding each pass. Scroll 2 uses
  the second order and affinity with 15 passes and verifies all final
  cells after transfer to B800h. This is a purpose-built guest document
  workload. It does not measure the Windows UI. First series also measure
  WIN to Program Manager caption after DOS prompt.
- Windows 95 uses SPC486, fresh snapshot overlays, mask 400h, 650 ms
  settle. Sum three Ctrl+Esc and Esc pairs to matching published frame
  regions, excluding 145 ms gaps. Order OAB BAO ABO OBA AOB BOA and
  reverse for repeat. Me matched the initial region but only 0/6 O,
  0/6 A and 1/6 B completed the sequence within per-step timeouts.
  No usable Me comparison.

## Decision

Keep XP. Both candidates reduce physical store cycles in all 24 matching
micro comparisons each. Independent median time drops 4.7 to 9.8 percent
for A and 12.6 to 16.1 percent for B. The directed fill on SPC386 also
favours B, but this alone cannot qualify a new L5 site. A's SPC386 COPY
wins fall from six to three. B's document scroll on SPC486 falls from
five wins to three and its second SPC386 scroll uses fewer thread cycles
only twice. The Win95 result reverses with the second run. No general
speedup or reproducible regression can be inferred. Do not promote the
experiment-only fixture, production patch or additional branches.

The 43-line phy_w16 region matches XP lines including its existing call.
Audit-MirrorDiff against pinned a2f6d7c93 on 479 paths yields 657 selected
sites (+2562/-2498), 467 U3 blocks. With the existing six disconnected
deletions excluded, 651 effective sites (+2562/-1531, 4093 lines) remain
unchanged. No manifest edit. No new product defect established.

## Samples

| Profile and work | O | A | B | Medians O/A/B | Wins A/B | Paired % A/B |
|---|---|---|---|---|---|---|
| 386 low-ns | 7.099 7.039 7.491 6.935 6.787 6.913 | 10.53 6.479 5.38 6.273 6.339 6.206 | 5.787 6.047 6.16 5.688 5.624 5.939 | 6.987/6.306/5.863 | 5/6 | 8.8/17.5 |
| 386 low-cycles | 13.039 12.896 14.011 12.613 13.026 12.771 | 11.828 12.138 10.094 11.72 12.009 11.912 | 10.588 11.205 11.369 10.525 10.75 10.904 | 12.961/11.870/10.827 | 6/6 | 7.4/17.0 |
| 386 high-ns | 7.321 7.326 7.617 7.299 7.291 7.103 | 6.842 6.749 5.9 7.053 6.809 6.711 | 6.394 6.314 6.267 6.354 6.117 6.236 | 7.310/6.779/6.291 | 6/6 | 6.6/13.4 |
| 386 high-cycles | 13.415 13.337 14.197 13.135 13.299 13.137 | 12.623 12.589 11.055 12.255 12.666 12.513 | 11.711 11.832 11.623 11.533 11.661 11.602 | 13.318/12.551/11.642 | 6/6 | 5.8/12.3 |
| 486 low-ns | 6.955 6.801 7.008 6.784 7.303 7.151 | 6.363 6.339 6.299 6.583 6.367 6.402 | 5.644 5.966 5.741 6.944 7.137 6.102 | 6.982/6.365/6.034 | 6/5 | 9.3/13.5 |
| 486 low-cycles | 12.674 12.753 13.007 12.832 13.106 12.724 | 11.564 11.785 11.894 11.725 12.005 11.924 | 10.685 11.24 10.543 10.703 10.798 11.09 | 12.792/11.840/10.751 | 6/6 | 8.5/16.1 |
| 486 high-ns | 7.317 7.155 7.114 7.176 7.17 7.043 | 6.86 6.817 6.761 6.837 6.597 6.997 | 6.27 6.252 5.967 6.263 6.33 6.159 | 7.162/6.827/6.258 | 6/6 | 4.8/12.7 |
| 486 high-cycles | 13.142 13.034 13.394 13.258 13.33 13.101 | 12.813 12.627 12.54 12.565 12.652 12.586 | 11.626 11.622 11.064 11.526 11.607 11.317 | 13.200/12.607/11.567 | 6/6 | 4.5/13.0 |
| 386 COPY1 | 121.379 114.865 126.924 81.159 78.593 85.057 | 110.647 101.942 104.068 63.291 60.504 66.794 | 126.787 98.476 160.469 72.741 64.201 93.538 | 99.961/84.368/96.007 | 6/3 | 19.7/3.0 |
| 386 move1 | 1527.69 1509.204 1380.116 1280.094 922.955 964.031 | 1210.858 1262.007 1333.743 976.77 932.353 999.875 | 1461.863 1289.418 1844.45 1072.378 932.109 1022.086 | 1330.105/1105.367/1180.898 | 4/3 | 9.9/1.7 |
| 386 fill1 | 269.021 278.919 275.134 231.543 173.026 243.07 | 274.091 248.624 251.861 158.309 195.541 201.629 | 247.875 220.252 262.229 169.576 157.866 190.509 | 256.046/225.126/205.380 | 4/6 | 9.7/14.9 |
| 386 COPY1-Mcy | 215.711 195.668 190.302 160.059 149.32 153.742 | 176.678 184.865 185.63 118.546 117.054 123.036 | 201.928 182.856 206.235 137.782 111.99 151.204 | 175.180/149.857/167.030 | 6/5 | 19.0/6.5 |
| 386 move1-Mcy | 2361.984 2341.459 2259.9 2243.061 1720.288 1714.452 | 2086.867 2245.459 2338.678 1687.432 1708.391 1776.228 | 2330.355 2287.681 2377.144 1790.257 1647.37 1834.549 | 2251.481/1931.548/2061.115 | 4/4 | 2.4/1.8 |
| 386 fill1-Mcy | 457.152 449.574 459.216 431.604 328.305 355.84 | 439.365 430.907 442.199 295.458 360.486 332.864 | 439.812 405.795 442.981 307.959 289.926 331.601 | 440.589/395.697/368.698 | 5/6 | 4.0/8.3 |
| 386 WIN1 | 1562.0 1532.0 1469.0 1062.0 1172.0 1125.0 | 1453.0 1344.0 1453.0 1078.0 1000.0 1078.0 | 1406.0 1437.0 2391.0 1187.0 1093.0 1172.0 | 1320.500/1211.000/1296.500 | 5/3 | 5.6/1.0 |
| 486 COPY1 | 108.31 106.925 100.536 89.512 68.008 88.893 | 105.65 121.83 90.72 168.14 63.543 63.723 | 104.918 108.594 124.61 203.526 63.724 66.235 | 95.024/98.185/106.756 | 4/3 | 4.5/0.8 |
| 486 move1 | 1314.346 1459.27 1296.155 1275.26 917.722 1067.427 | 1280.102 1321.506 1308.09 1418.737 994.322 927.307 | 1255.309 1312.15 1320.595 1290.525 904.072 971.478 | 1285.707/1294.096/1272.917 | 3/4 | 0.8/3.0 |
| 486 fill1 | 269.597 251.118 391.249 178.633 199.287 172.701 | 256.195 290.446 206.364 262.228 170.924 172.7 | 255.564 253.625 303.682 258.5 213.001 191.983 | 225.202/231.279/254.594 | 4/2 | 2.5/-3.9 |
| 486 COPY1-Mcy | 193.582 190.547 174.552 166.576 126.911 137.281 | 190.616 212.524 146.139 196.358 121.342 124.291 | 188.36 192.901 196.747 199.917 122.42 128.58 | 170.564/168.377/190.631 | 4/3 | 3.0/0.7 |
| 486 move1-Mcy | 2299.339 2354.737 2192.121 2231.245 1699.043 1729.283 | 2244.68 2402.821 2184.61 2295.275 1830.971 1687.628 | 2180.198 2368.152 2215.778 2282.955 1700.129 1768.6 | 2211.683/2214.645/2197.988 | 3/1 | -0.8/-0.8 |
| 486 fill1-Mcy | 459.655 441.774 447.651 319.849 368.175 316.551 | 448.414 482.025 356.315 455.509 311.784 311.638 | 435.795 440.202 471.53 442.528 347.526 350.138 | 404.975/402.365/437.999 | 4/3 | 2.0/-2.5 |
| 486 WIN1 | 1359.0 1422.0 2031.0 1328.0 1093.0 1110.0 | 1328.0 1578.0 1438.0 1422.0 1125.0 1218.0 | 1437.0 1359.0 1593.0 1328.0 1078.0 1032.0 | 1343.500/1375.000/1343.500 | 2/4 | -5.0/2.9 |
| 386 COPY2 | 65.264 108.305 83.761 72.976 59.05 57.891 | 72.413 63.956 84.385 67.668 58.294 58.614 | 94.881 82.815 83.1 67.652 65.081 69.82 | 69.120/65.812/76.317 | 3/3 | 0.3/-4.7 |
| 386 move2 | 863.312 1253.427 969.273 873.457 973.227 927.531 | 884.639 1006.672 973.046 897.041 805.51 911.65 | 914.446 1148.75 941.477 840.128 888.619 888.594 | 948.402/904.346/901.533 | 3/5 | 0.7/4.0 |
| 386 fill2 | 169.038 217.884 189.024 159.84 197.494 203.822 | 172.214 146.855 176.169 215.339 140.655 166.933 | 165.802 229.202 163.031 160.869 139.853 158.233 | 193.259/169.573/161.950 | 4/4 | 12.4/7.8 |
| 386 COPY2-Mcy | 121.596 142.165 157.149 113.899 116.612 115.005 | 127.247 119.237 151.912 124.137 115.889 115.614 | 140.501 150.01 153.221 127.181 129.031 137.337 | 119.104/121.687/138.919 | 3/1 | 0.0/-11.2 |
| 386 move2-Mcy | 1626.834 2140.76 1790.888 1647.582 1807.338 1816.919 | 1652.553 1805.952 1786.219 1661.41 1569.675 1746.818 | 1680.071 2022.725 1746.083 1578.845 1751.143 1750.458 | 1799.113/1704.114/1748.271 | 4/5 | 2.1/3.4 |
| 386 fill2-Mcy | 316.311 390.073 345.618 302.895 381.701 356.765 | 306.547 278.132 331.277 392.257 278.841 315.709 | 297.435 402.032 287.824 301.106 277.91 314.47 | 351.192/311.128/299.270 | 5/5 | 7.8/8.9 |
| 486 COPY2 | 77.864 69.168 63.436 78.012 65.153 101.318 | 78.073 83.687 65.623 80.895 81.639 88.053 | 85.163 97.392 194.934 60.941 68.34 85.319 | 73.516/81.267/85.241 | 1/2 | -3.6/-7.1 |
| 486 move2 | 955.358 933.023 1120.225 910.651 1009.931 1015.13 | 1050.935 1037.088 853.677 929.823 885.453 978.377 | 1064.783 1028.647 1202.14 868.647 873.537 862.141 | 982.644/954.100/951.092 | 3/3 | 0.8/-1.3 |
| 486 fill2 | 185.332 191.752 197.939 146.187 150.959 186.601 | 168.605 179.02 158.109 178.72 197.515 190.467 | 209.958 184.697 174.215 174.611 147.61 140.786 | 185.966/178.870/174.413 | 3/4 | 2.3/2.9 |
| 486 COPY2-Mcy | 145.163 129.039 119.608 136.908 129.035 157.77 | 143.784 159.365 117.284 145.385 148.843 169.365 | 156.571 155.981 160.311 116.664 128.381 159.019 | 132.974/147.114/156.276 | 2/2 | -6.8/-4.3 |
| 486 move2-Mcy | 1757.772 1719.269 1894.787 1656.043 1949.189 1858.748 | 1825.972 1913.381 1596.072 1708.699 1739.554 1810.768 | 1904.911 1876.77 1963.897 1629.334 1707.127 1686.421 | 1808.260/1775.161/1791.948 | 3/3 | -0.3/-1.0 |
| 486 fill2-Mcy | 321.726 350.042 360.79 278.707 296.907 350.901 | 302.247 331.949 298.925 320.906 390.366 359.315 | 383.419 338.298 323.951 311.756 287.586 278.21 | 335.884/326.428/317.853 | 3/4 | 1.4/3.2 |
| 386 scroll1 | 468.804 495.805 412.356 465.24 389.774 429.541 | 458.106 392.958 420.526 398.287 402.158 446.83 | 375.986 365.852 384.72 465.622 430.557 370.67 | 447.390/411.342/380.353 | 3/4 | 0.2/10.2 |
| 386 scroll1-Mcy | 789.62 902.378 775.509 829.089 735.861 792.397 | 835.846 731.161 759.534 741.439 741.968 784.349 | 702.857 696.837 723.883 850.552 811.636 694.756 | 791.009/750.751/713.370 | 4/4 | 1.5/8.8 |
| 386 WIN3 | 1109.0 1109.0 1234.0 1125.0 1125.0 1079.0 | 1234.0 1016.0 1031.0 1094.0 1203.0 1125.0 | 1218.0 1078.0 1109.0 1000.0 1110.0 1094.0 | 1117.000/1109.500/1101.500 | 3/4 | -0.8/2.1 |
| 486 scroll1 | 534.918 459.168 443.856 441.643 401.379 384.124 | 511.019 476.172 417.714 361.586 447.972 400.982 | 524.313 437.159 389.189 407.972 405.982 375.133 | 442.750/432.843/406.977 | 3/5 | 0.4/3.6 |
| 486 scroll1-Mcy | 1017.179 791.652 812.852 824.048 757.418 732.985 | 936.029 847.257 768.187 689.93 780.17 745.019 | 994.161 778.615 733.67 713.655 760.27 695.457 | 802.252/774.178/746.970 | 3/5 | 1.9/3.7 |
| 486 WIN3 | 1234.0 1156.0 1000.0 1062.0 1250.0 1062.0 | 1234.0 1140.0 1218.0 1140.0 1062.0 1094.0 | 1344.0 1203.0 1219.0 968.0 1016.0 1063.0 | 1109.000/1140.000/1133.000 | 2/2 | -1.5/-2.1 |
| 386 scroll2 | 896.453 877.78 1049.566 1069.878 1011.242 1647.778 | 900.873 929.101 911.372 1007.446 998.429 1532.566 | 919.734 902.688 881.425 995.287 1008.866 1344.802 | 1030.404/963.765/957.511 | 4/4 | 3.6/3.6 |
| 386 scroll2-Mcy | 1758.681 1726.549 1996.796 2092.123 1900.754 1843.299 | 1755.386 1828.154 1774.808 1953.835 1934.968 2057.131 | 1775.708 1771.889 1733.6 1925.999 1913.73 2030.433 | 1872.026/1881.561/1844.719 | 3/2 | -0.8/-0.8 |
| 486 scroll2 | 960.174 953.666 913.86 919.333 955.496 1025.678 | 958.994 908.997 910.386 896.918 992.248 1110.845 | 956.883 887.371 911.452 1025.997 1012.685 1034.109 | 954.581/934.690/984.784 | 4/3 | 0.3/-0.3 |
| 486 scroll2-Mcy | 1873.56 1822.586 1802.792 1808.665 1824.205 1983.362 | 1883.716 1785.425 1802.941 1760.56 1904.829 1993.336 | 1827.451 1747.179 1796.04 1925.359 1973.448 1979.511 | 1823.396/1843.329/1876.405 | 2/4 | -0.3/0.3 |
| 486 Win95-times | 1072.275 1014.829 1079.534 1073.065 1214.622 1338.785 | 1090.155 1096.177 1188.729 1151.577 1447.54 1125.147 | 1072.907 1024.526 1105.277 1375.687 1211.552 1391.047 | 1076.300/1138.362/1158.414 | 1/1 | -7.7/-1.7 |
| 486 Win95-times2 | 1184.238 1608.41 1457.491 1624.518 1393.577 1536.175 | 1451.583 1179.674 1104.409 1366.232 1466.169 1163.802 | 1303.763 1416.933 1408.56 1165.366 1114.118 1377.485 | 1496.833/1272.953/1340.624 | 4/5 | 20.1/11.1 |

## Qualification and review

Use delivery full from app-softpc at b78cdb37. Reuse unchanged inner
providers and exclude their 125 tests. All 68 units, 12 integrations
(including desktop and native audio) and 20 global checks passed. CMake
4.4.1 configure, cached build, timestamp rebuild, double publication
and test durations in seconds were 3.093, 4.808, 3.692, 5.911, 43.19.
Both fresh EXEs have SHA-256 05ff1239090ed29f754d26ac7010dca96f8ec4e314013d0c39ad0cad09363369.
No experimental object or guest modification shipped.

The performance decision keeps the original branch count, ownership,
file layout, dependencies and test registration. Git numstat for src,
test and tools against b78cdb37 is empty (+0/-0). Only evidence, packet
and the rebuilt artifact are delivered. Reusing archives and parallel
isolation reduced preparation costs. Affinity did not remove host
variation. Repeat orders and thread-cycle measurements exposed unstable
wins. Prefer them from the first run. The Me menu region requires a
more reliable marker before using it for future timing decisions.

## P2 shared eligibility

Compare fc048d8a (O) with a single width-aware RAM predicate (C) across
all four physical operations. The owner authorized this architecture
change on verified store improvement, unchanged correctness and no
repeatable macro regression. Keep the existing XP fallback owners.

### Design and proof

S38 P1's conclusion still applies to a standalone WORD patch. P2 instead
tests a common rule for the four live CCPU operations. Compare builds by
the same Release object replacement method. The baseline object matches
the cached one byte for byte. No changes to paging, byte operations,
devices, ABI, template generation or other repositories.

- C1 checks addr <= length - size first. It speeds up w16, but r32
  medians rose 8.9 to 17.2 percent across 18 pairs per configuration.
  The r32 instruction sequence was unchanged apart from call displacements.
  The function moved by 32 bytes. Do not infer exact causality or force
  a particular code alignment.
- C2 first checks that the page offset is at most 4096 minus the width.
  Then addr + (size - 1) cannot wrap even on the last physical page.
  Compare that last byte against the exclusive length before querying
  the type. This works even with length zero. Startup and image parsing
  require at least 1 MiB and SAS sets its length before ROM setup. C3
  (page first, then length subtraction) compiled to the same r32 layout
  as C1 and retained the minimum-length assumption. No C3 performance
  claim.
- Callers keep their masks and original fallback addresses. A single
  page type applies to all bytes. The existing trace and checkAccess
  stay at their XP sites. The only possible sizes are 2 and 4. GCC folds
  both constants, inlines eligibility and emits a single word or dword
  memory operation on the ordinary path. The original fallback still
  owns cross-page, ROM, video, inaccessible and partial words. No attempt
  to redefine direct out-of-contract physical writes at UINT32_MAX.
- Reuse the existing profile fixture. Exercise masks, untouched high
  memory, offsets 4089 through 4096 with adjacent canaries, byte order,
  RAM/ROM and inaccessible seams, split linear and physical operations,
  partial final page and existing nonadjacent linear frames. O, C1 and
  C2 pass both CPUs. A combined C1 isolated mutant omitting A20 in w16 and
  bypassing type and page selection failed seven assertions per CPU.
  Do not attribute each failure to an individual missing condition.

### Isolated operation timing

Two series of 12 alternating O/C2 pairs per CPU in reverse starting
orders on mask 80h. Warm up 524288 iterations, time 6291456 per operation
and region. Write and read 4096 positions spaced eight bytes apart from
30000h and 120001h. Check final values byte by byte and independent
read sums. Cycles via QueryThreadCycleTime, time via QPC. Positive
savings use independent medians, win counts are out of 24.

| CPU and case | O ns | C2 ns | % saved | O cycles | C2 cycles | % saved | faster time / cycles |
|---|---:|---:|---:|---:|---:|---:|---:|
| 386 low w16 | 5.642 | 4.069 | 27.9 | 10.829 | 7.569 | 30.1 | 21 / 23 |
| 386 low r16 | 4.166 | 3.873 | 7.0 | 7.581 | 7.458 | 1.6 | 18 / 14 |
| 386 low w32 | 5.058 | 4.603 | 9.0 | 9.565 | 8.994 | 6.0 | 19 / 18 |
| 386 low r32 | 3.904 | 3.746 | 4.0 | 7.468 | 7.379 | 1.2 | 17 / 16 |
| 386 high w16 | 6.031 | 4.360 | 27.7 | 11.496 | 8.125 | 29.3 | 21 / 22 |
| 386 high r16 | 4.004 | 4.222 | -5.4 | 7.594 | 7.766 | -2.3 | 7 / 9 |
| 386 high w32 | 4.907 | 4.899 | 0.2 | 9.475 | 9.045 | 4.5 | 12 / 15 |
| 386 high r32 | 3.983 | 3.866 | 2.9 | 7.722 | 7.382 | 4.4 | 15 / 18 |
| 486 low w16 | 5.844 | 4.242 | 27.4 | 10.988 | 7.856 | 28.5 | 22 / 24 |
| 486 low r16 | 4.019 | 4.175 | -3.9 | 7.659 | 7.610 | 0.6 | 11 / 13 |
| 486 low w32 | 4.962 | 4.475 | 9.8 | 9.052 | 8.572 | 5.3 | 17 / 17 |
| 486 low r32 | 4.097 | 3.770 | 8.0 | 7.614 | 7.162 | 5.9 | 16 / 16 |
| 486 high w16 | 6.109 | 4.407 | 27.9 | 11.185 | 7.702 | 31.1 | 22 / 23 |
| 486 high r16 | 4.034 | 3.930 | 2.6 | 7.449 | 6.970 | 6.4 | 13 / 14 |
| 486 high w32 | 4.905 | 4.337 | 11.6 | 9.281 | 8.343 | 10.1 | 20 / 19 |
| 486 high r32 | 4.026 | 3.793 | 5.8 | 7.842 | 7.206 | 8.1 | 15 / 15 |

Additional diagnostics on mask 1000h. Compare a separate WORD read
loop (16,777,216 reads after initializing 4096 locations independently,
two opposite orders of 12 pairs) with a repeat of the four-operation
sequence (12 pairs). A positive percentage below means longer duration,
using median paired changes. These results are layout and workload
sensitive. In particular the r16 fast instructions in O and C2 match
except for the displacement to the type miss. Movement of the code
alone is not proof of a cause.

| CPU and probe | O ns | C2 ns | Paired time % | Paired cycles % | Faster / pairs |
|---|---:|---:|---:|---:|---:|
| 386 solo low r16 | 3.1 | 3.567 | 11.3 | 12.72 | 5/24 |
| 386 solo high r16 | 3.058 | 3.603 | 15.2 | 14.47 | 5/24 |
| 486 solo low r16 | 2.882 | 3.299 | 10.78 | 10.3 | 8/24 |
| 486 solo high r16 | 3.039 | 3.111 | 7.82 | 7.94 | 10/24 |
| 386 mix low w16 | 5.356 | 3.636 | -43.44 | -30.51 | 9/12 |
| 386 mix low r16 | 3.972 | 3.409 | -19.97 | -15.4 | 9/12 |
| 386 mix low w32 | 4.955 | 3.418 | -26.7 | -27.46 | 9/12 |
| 386 mix low r32 | 3.255 | 3.066 | -4.44 | 0.38 | 7/12 |
| 386 mix high w16 | 4.566 | 3.62 | -28.36 | -27.85 | 11/12 |
| 386 mix high r16 | 3.499 | 3.402 | 0.28 | -0.94 | 6/12 |
| 386 mix high w32 | 4.374 | 3.991 | -9.36 | -8.29 | 9/12 |
| 386 mix high r32 | 3.267 | 3.475 | 16.06 | 10.27 | 5/12 |
| 486 mix low w16 | 4.975 | 4.032 | -23.6 | -21.61 | 9/12 |
| 486 mix low r16 | 3.416 | 3.337 | 7.61 | 10.84 | 5/12 |
| 486 mix low w32 | 4.395 | 3.342 | -16.07 | -8.45 | 10/12 |
| 486 mix low r32 | 3.398 | 3.208 | -10.32 | -4.78 | 8/12 |
| 486 mix high w16 | 5.452 | 3.894 | -27.39 | -26.48 | 10/12 |
| 486 mix high r16 | 3.887 | 3.519 | -5.49 | -5.66 | 8/12 |
| 486 mix high w32 | 4.555 | 4.49 | -1.06 | 4.14 | 7/12 |
| 486 mix high r32 | 3.318 | 3.767 | 10.49 | 8.62 | 4/12 |

### Guest comparisons for C2

Times below in ms, except Mcy rows in millions of executor cycles.
Medians of each arm are shown separately. Paired change is the median
of 100 times (C2 / O - 1). Positive means slower. Faster counts include
strict improvements only. O and C2 use the same firmware, new processes
and fresh overlays. Data are paired by round. These samples test for
repeatable regressions and do not establish statistical equivalence.

- Work runs the DOS copy, transfer with verification, fill and SETUP.TXT
  scroll described above in sequence, then WIN. Two rounds of six pairs
  with reversed starting order (mask 100h). Stage checks use E9h in an
  isolated harness. Windows startup uses GetTickCount64 to Program Manager.
- Cold starts use the unmodified installed image without the E9h hook,
  mask 80h, eight alternating pairs, 300 ms prompt settling time excluded.
- Copy10 amplifies the short COPY interval with ten distinct destinations
  and verifies the final copy with a single transfer pass. Six pairs and
  a separate eight-pair run without other experiment jobs, mask 1000h.
- Win95 and Me on SPC486 use six alternating pairs each on mask 400h.
  Restore covers loading snapshot state before resume. Win95 menu is
  the sum of three Ctrl+Esc and Esc pairs to matching region hashes,
  4 ms polls, excluding a 650 ms warm-up and 135 ms gaps. Me compares
  only the initial desktop region, potentially already available.
  No Me menu or broader desktop responsiveness claim.

| CPU or guest | Work | O | C2 | Paired % | Faster / pairs |
|---|---|---:|---:|---:|---:|
| 486 | Work COPY | 86.268 | 87.916 | 4.64 | 5/12 |
| 486 | Work transfer | 1084.708 | 1077.633 | 0.5 | 5/12 |
| 486 | Work fill | 206.873 | 197.73 | -0.34 | 7/12 |
| 486 | Work scroll | 484.236 | 470.823 | 0.14 | 6/12 |
| 486 | Work COPY-cyc | 166.95 | 167.154 | 2.63 | 5/12 |
| 486 | Work transfer-cyc | 2050.182 | 2037.932 | -0.45 | 6/12 |
| 486 | Work fill-cyc | 397.663 | 371.995 | -1.78 | 7/12 |
| 486 | Work scroll-cyc | 909.1 | 872.284 | 1.56 | 5/12 |
| 486 | Work WIN | 1133.0 | 1211.0 | 1.99 | 4/12 |
| 386 | Work COPY | 78.059 | 86.369 | 8.21 | 4/12 |
| 386 | Work transfer | 1104.786 | 1072.233 | -3.73 | 7/12 |
| 386 | Work fill | 202.399 | 195.268 | -1.71 | 6/12 |
| 386 | Work scroll | 482.005 | 459.571 | -6.87 | 8/12 |
| 386 | Work COPY-cyc | 151.925 | 166.38 | 7.45 | 3/12 |
| 386 | Work transfer-cyc | 2055.09 | 2010.137 | -2.02 | 8/12 |
| 386 | Work fill-cyc | 389.354 | 381.448 | -3.89 | 7/12 |
| 386 | Work scroll-cyc | 909.245 | 868.097 | -6.28 | 8/12 |
| 386 | Work WIN | 1171.5 | 1218.5 | 4.16 | 4/12 |
| 386 | Cold DOS | 2250.0 | 2235.0 | -0.02 | 4/8 |
| 386 | Cold WIN | 1296.5 | 1250.0 | -1.28 | 5/8 |
| 486 | Cold DOS | 2242.5 | 2258.0 | 0.36 | 3/8 |
| 486 | Cold WIN | 1297.0 | 1234.5 | 0.6 | 3/8 |
| 386 | Copy10 1 ms | 176.639 | 182.522 | 0.8 | 3/6 |
| 386 | Copy10 1 Mcy | 329.384 | 334.409 | 2.28 | 3/6 |
| 486 | Copy10 1 ms | 172.229 | 176.133 | 5.25 | 2/6 |
| 486 | Copy10 1 Mcy | 320.698 | 327.019 | 0.55 | 3/6 |
| 386 | Copy10 2 ms | 182.05 | 175.007 | -1.27 | 5/8 |
| 386 | Copy10 2 Mcy | 348.811 | 334.972 | -0.99 | 6/8 |
| 486 | Copy10 2 ms | 192.587 | 185.719 | -9.71 | 6/8 |
| 486 | Copy10 2 Mcy | 364.065 | 351.767 | -3.38 | 6/8 |
| 95 | Win restore | 934.771 | 938.888 | 0.65 | 2/6 |
| 95 | Win menu (95) or frame (Me) | 1073.307 | 1110.757 | -0.22 | 3/6 |
| me | Win restore | 1907.504 | 1938.863 | 1.53 | 2/6 |
| me | Win menu (95) or frame (Me) | 1.862 | 0.643 | -51.14 | 5/6 |

| Paired timings | O | C2 |
|---|---|---|
| 486 Work COPY | 92.88 73.11 86.26 70.36 69.08 58.81 100.92 92.36 86.27 76.83 95.52 91.0 | 84.21 63.48 91.11 79.4 90.55 56.87 104.61 61.42 93.9 107.16 85.28 106.34 |
| 486 Work transfer | 967.26 908.89 1206.66 1035.73 969.47 1091.28 1118.02 1070.05 1078.13 1139.57 1127.05 1237.86 | 900.33 963.92 1237.12 1056.41 1176.98 1099.14 1144.96 814.15 979.38 1098.85 1052.02 1241.21 |
| 486 Work fill | 192.73 155.24 226.02 217.65 198.92 202.54 238.48 208.59 154.37 244.91 229.86 205.15 | 170.18 187.33 244.18 186.53 212.76 202.33 221.27 162.12 162.13 193.13 228.52 221.79 |
| 486 Work scroll | 355.53 399.32 503.03 519.41 485.68 508.72 528.07 404.55 424.64 418.76 489.35 482.79 | 422.28 400.84 502.52 419.19 519.84 473.58 471.58 362.43 478.41 470.06 467.62 589.66 |
| 486 Work WIN | 985.0 1219.0 1360.0 1094.0 1125.0 1078.0 1219.0 984.0 1141.0 1235.0 1125.0 1203.0 | 1109.0 1203.0 1219.0 1125.0 1219.0 1110.0 1235.0 985.0 1125.0 1234.0 1219.0 1235.0 |
| 386 Work COPY | 59.04 87.75 76.05 65.76 77.23 86.64 86.02 63.48 78.89 60.35 104.88 91.95 | 66.42 109.77 77.08 78.58 81.12 78.4 95.81 59.04 105.03 93.95 94.04 91.62 |
| 386 Work transfer | 929.87 1141.22 1164.59 1047.98 1095.46 1177.3 1038.83 890.65 1058.01 1114.11 1249.79 1159.48 | 860.52 1054.5 1024.42 1067.9 1118.08 1129.04 1156.24 1043.25 1167.05 1076.56 1189.12 992.86 |
| 386 Work fill | 170.73 191.36 201.66 143.46 213.77 220.37 203.14 156.38 201.5 204.91 243.83 232.62 | 139.1 218.26 188.09 195.66 219.45 194.87 152.3 169.32 226.61 192.47 278.16 203.04 |
| 386 Work scroll | 418.61 419.63 472.98 538.97 433.95 515.24 491.03 369.8 442.7 502.59 564.44 527.89 | 369.63 365.93 454.32 473.26 512.2 464.82 473.54 403.4 515.53 428.16 573.4 434.12 |
| 386 Work WIN | 1015.0 1109.0 1000.0 984.0 1125.0 1218.0 1234.0 969.0 1234.0 1250.0 1328.0 1235.0 | 1234.0 1188.0 1094.0 1235.0 1235.0 1218.0 1219.0 1109.0 1110.0 1235.0 1344.0 1110.0 |
| 386 Cold DOS | 2281.0 2250.0 2235.0 2266.0 2250.0 2235.0 2219.0 2250.0 | 2234.0 2235.0 2234.0 2281.0 2234.0 2297.0 2235.0 2250.0 |
| 386 Cold WIN | 1219.0 1312.0 1438.0 1281.0 1234.0 1203.0 1469.0 1313.0 | 1203.0 1250.0 1328.0 1312.0 1250.0 1188.0 1016.0 1657.0 |
| 486 Cold DOS | 2250.0 2250.0 2234.0 2235.0 2234.0 2235.0 2266.0 2297.0 | 2297.0 2250.0 2266.0 2281.0 2250.0 2219.0 2235.0 2281.0 |
| 486 Cold WIN | 1328.0 1344.0 1344.0 1203.0 1093.0 1141.0 1453.0 1266.0 | 1390.0 1360.0 1125.0 1297.0 1110.0 1141.0 1219.0 1250.0 |
| 386 Copy10 1 ms | 169.74 194.91 183.54 167.92 206.26 155.69 | 189.75 178.46 176.51 177.03 186.59 188.86 |
| 386 Copy10 1 Mcy | 335.16 376.02 344.2 323.61 309.64 305.79 | 333.14 335.53 333.29 341.95 325.64 369.11 |
| 486 Copy10 1 ms | 174.75 136.01 212.85 169.71 142.7 182.79 | 183.51 190.35 168.75 147.76 158.01 192.81 |
| 486 Copy10 1 Mcy | 336.57 267.66 385.86 304.83 271.49 355.15 | 362.33 351.33 328.19 284.82 312.35 325.84 |
| 386 Copy10 2 ms | 176.59 189.91 193.33 179.74 166.62 184.36 178.47 210.97 | 185.24 167.69 198.45 187.32 165.36 181.06 165.87 168.95 |
| 386 Copy10 2 Mcy | 342.01 358.87 360.8 351.7 329.34 343.31 345.92 371.86 | 345.05 329.28 356.46 361.32 327.09 340.67 328.52 327.11 |
| 486 Copy10 2 ms | 194.24 224.74 187.67 210.31 186.26 168.62 198.63 190.93 | 183.67 189.25 163.85 196.16 145.88 187.77 172.09 199.43 |
| 486 Copy10 2 Mcy | 365.4 367.98 366.99 362.73 358.83 327.77 380.59 354.7 | 354.02 360.74 323.19 349.51 289.62 371.11 335.43 356.68 |
| 95 Win restore | 987.03 971.22 919.21 929.89 917.49 939.65 | 939.25 975.71 907.72 937.61 938.53 974.55 |
| 95 Win menu (95) or frame (Me) | 1060.07 1076.0 1056.32 1168.15 1070.62 1266.82 | 1086.3 1130.01 1025.57 1091.5 1186.76 1147.59 |
| me Win restore | 1955.77 1893.98 1850.02 1921.03 1892.12 1961.39 | 1955.68 1906.05 1939.87 1896.25 1937.85 2043.32 |
| me Win menu (95) or frame (Me) | 0.79 2.9 9.21 7.25 0.83 0.69 | 1.35 0.59 0.66 0.65 0.64 0.62 |

### Decision and change accounting

Adopt C2 under the P2 criteria. The 24-pair sequence reduced w16 time
by 27.4 to 27.9 percent. Each combination also improves on the second
affinity in mixed tests. No uniform improvement for other widths.
Specifically, solo r16 was slower on mask 1000h. Repeating it on 80h
for 12 pairs gave changes in independent medians ranging from 2.9
percent faster to 2.4 percent slower. Keep the adverse samples visible.
No instruction padding, alternate implementation or forced inline.

Single COPY was slower by paired medians of 8.21 and 4.64 percent
(386 and 486). Amplifying the work to ten copies yielded 8/14 faster
pairs on each profile with paired changes of -1.27 and -6.08 percent.
The first six SPC386 WIN starts following DOS work were slower in
all six pairs. Reversal gave four faster starts in six. Fresh cold
starts without timing hooks were 1.28 percent faster on SPC386 and
0.60 percent slower on SPC486 by paired median. Win95 menu split 3/6,
paired change -0.22 percent. No repeatable macro regression was
confirmed. This is not a guarantee of equal performance for all guests.

XP a2f6d7c93, blob 57aa76d5ef8fcdecee960896caac3cea4420c9c2.
Move the existing six-line predicate from before XP 621 to before
610. Replace the two-line inline condition at XP 615 with one call,
update both DWORD calls, insert four effective WORD store lines
before 855. Check diagnostic resets to 610, 616, 630, 855 and 898.
Audit-MirrorDiff shows only ccpusas4.c changed in 479 selected paths.
File U0 19 to 20, U3 17 to 18, +85/-36 to +88/-36. Selected totals
657 to 658 U0, 467 to 468 U3, +2562/-2498 to +2565/-2498.
Excluding the same six disconnected deletions (967 lines) gives
651 to 652 effective sites, +2562/-1531 to +2565/-1531, 4093 to
4096 lines. Relative to the S37 peer comparison the WORD read now
uses the shared predicate rather than the prior literal test.

Git numstat against fc048d8a counts ccpusas4.c +15/-11 and
cpu_profile_smoke.c +31/-4. One local helper remains. Counting
short-circuit conditions, the predicate stays at 4, r16 drops from
4 to 2 and w16 gains 1. Both DWORD functions stay unchanged in
complexity. Total production complexity falls by 1. No test branches,
new targets or dependencies added. The CPU profile fixture reuses
the existing offset loop. Retain XP dispatch for every miss. All
eligibility decisions have one source.

### P2 qualification

On fc048d8a use delivery full from app-softpc. Unchanged inner owners
and 125 tests are excluded. All 68 units, 12 integrations (including
desktop and native audio) and 20 global checks passed. CMake 4.4.1
configure, cached build, timestamp rebuild, dual publication and test
seconds were 4.064, 44.87, 4.37, 7.298, 46.607. GCC reported the LTRANS cache locking
warning during linking. Completed binaries and tests verified. The
formal SAS object matches isolated C2 byte for byte. Both releases
have SHA-256 01301c263ae39bcb30799739c336ccaff0a1c30baf987078ceffbe3b95391c49.

Reusing the two CPU archives kept most experiments local. Parallel
workers split boundary, guest and micro checks. Opposite orders, a
hook-free cold start and a separate copy-only timing run were necessary
to check apparent regressions on a shared host. Keep paired timing
and thread cycles together in future work.

## Closure

Owner accepted S38 after P1 fc048d8a and P2 227cf232. Review against
b78cdb37 confirmed the sole production change in ccpusas4.c, the
expanded CPU profile fixture, reviewed local digest, release and task
records. P2 supersedes the P1 decision for the unified predicate.
Verified origin/main at 227cf232 and clean build residue. T106 stays open.
