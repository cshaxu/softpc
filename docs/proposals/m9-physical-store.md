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
