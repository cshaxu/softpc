# T106 S23 P1 physical DWORD study

Baseline 7eed3f51, Release x86. Use the [S22 milestones](m9-t106-s22-guest-profile.md)
on disposable overlays, 48 MiB, same guest startup program, 4 MiB copy
and full readback, visible 128-item folder, 12 synchronous redraws at
640×480×8. The measured sum is shell readiness plus copy through verification,
folder readiness and redraw. Exclude deliberate waits. No profiler,
host GUI or audio rendering in these measurements. Times are wall seconds.

P1–P3 screens independently replace one translation unit at a time.
Recompile ccpusas4, c_addr and c_main in every arm with the appropriate
release compile commands and identical object order. Link the real
machine archive, marker intercept and fixture audio. Each screen starts
a baseline and candidate concurrently then reverses launch order. Parallel
experiments share a host. Use within-pair comparisons only, and reject
small inconsistent effects. Each accepted sample requires process exit
zero and ordered markers 1 through 9 and 99. The last two columns are
the sum across the four timed phases and the subtotal excluding startup.
Each cell lists baseline / candidate. These are probes, not release times.

Win95 runs on SPC486 and the SPC386 test archive. The Me installation
cycled at startup on the SPC386 baseline, reading another 5433 sectors
per cycle without reaching Shell by 150 s. Exclude this combination.
The CPU-specific instruction symbols were present in the SPC486 link
and absent in SPC386. Only SPC486 is a production target. Do not count
a restored SPC486 system as native SPC386 coverage.

## Design and negative control

In ccpusas4.c, phy_r32 reads two words through phyR and phy_w32
issues two ordered phy_w16 calls. READ_SELF_MOD indexes a 4 KiB
type map. SAS initialization sets the actual byte extent, and wrapping
uses either 20 or 32 address bits. A DWORD entirely within one RAM page
and inside the extent can therefore be copied via memcpy at the masked
address on this little-endian target. The original fallback still owns
cross-page, mixed-type, wrap-edge, ROM and device accesses.

Testing only the start address was wrong. Machine accepts 16 MiB + 113
bytes. That first candidate produced nine errors per CPU at the last
one to three bytes, including changed sentinels. Its guest times are
invalid. One unrelated 95 boot during that screen also stopped before
the first marker at the same 5056-sector plateau seen in S22.

The corrected comparison requires masked address at most length minus
four, page offset at most 4092 and RAM type. Machine guarantees more
than four bytes. V tests the predicate at each call site, W shares a
RAM pointer helper, Z shares a Boolean predicate. All are private
experiments. The expanded CPU fixture compares 4100 starts spanning a
page, byte order, sentinels, RAM/ROM and RAM/video reads, ordered writes
across a word boundary, A20 alias and wrap, and the odd-sized RAM tail.
Mixed types within a single written word remain on the original path
and were not given new semantics.

### V separate guards

| Guest / CPU / pair | Shell | Copy + check | Folder | Redraw | Sum | After shell |
| --- | --- | --- | --- | --- | --- | --- |
| 95 / 486 / 1 | 12.748 / 12.159 | 2.352 / 2.286 | 1.020 / 0.872 | 0.147 / 0.120 | 16.267 / 15.437 | 3.519 / 3.278 |
| 95 / 486 / 2 | 13.253 / 12.844 | 2.227 / 2.187 | 1.018 / 0.923 | 0.130 / 0.132 | 16.628 / 16.087 | 3.375 / 3.242 |
| 95 / 386 / 1 | 12.753 / 12.155 | 2.348 / 2.349 | 0.973 / 0.931 | 0.147 / 0.141 | 16.220 / 15.576 | 3.468 / 3.421 |
| 95 / 386 / 2 | 12.810 / 12.504 | 2.411 / 2.354 | 0.904 / 1.102 | 0.125 / 0.109 | 16.250 / 16.070 | 3.440 / 3.565 |
| me / 486 / 1 | 29.608 / 28.352 | 5.081 / 5.828 | 13.338 / 12.380 | 2.860 / 3.623 | 50.887 / 50.183 | 21.279 / 21.831 |
| me / 486 / 2 | 32.097 / 31.718 | 4.965 / 4.614 | 14.612 / 12.878 | 4.141 / 2.100 | 55.816 / 51.310 | 23.719 / 19.592 |

### W shared pointer

| Guest / CPU / pair | Shell | Copy + check | Folder | Redraw | Sum | After shell |
| --- | --- | --- | --- | --- | --- | --- |
| me / 486 / 1 | 32.385 / 32.189 | 5.550 / 5.559 | 14.427 / 13.713 | 2.104 / 3.706 | 54.466 / 55.167 | 22.081 / 22.979 |
| me / 486 / 2 | 29.854 / 29.483 | 5.343 / 5.910 | 12.266 / 12.975 | 3.672 / 2.889 | 51.135 / 51.257 | 21.280 / 21.774 |
| 95 / 486 / 1 | 12.521 / 12.733 | 2.294 / 2.331 | 0.952 / 0.869 | 0.156 / 0.135 | 15.924 / 16.068 | 3.402 / 3.335 |
| 95 / 486 / 2 | 12.671 / 13.074 | 2.341 / 2.286 | 0.613 / 0.797 | 0.123 / 0.157 | 15.749 / 16.314 | 3.078 / 3.239 |
| 95 / 386 / 1 | 12.649 / 12.595 | 2.418 / 2.359 | 1.016 / 0.955 | 0.151 / 0.153 | 16.235 / 16.062 | 3.586 / 3.467 |
| 95 / 386 / 2 | 12.763 / 12.311 | 2.421 / 2.249 | 0.942 / 0.981 | 0.146 / 0.140 | 16.271 / 15.680 | 3.509 / 3.369 |

### Z shared predicate

| Guest / CPU / pair | Shell | Copy + check | Folder | Redraw | Sum | After shell |
| --- | --- | --- | --- | --- | --- | --- |
| 95 / 486 / 1 | 12.956 / 13.049 | 2.185 / 2.130 | 0.937 / 0.924 | 0.134 / 0.144 | 16.213 / 16.247 | 3.257 / 3.198 |
| 95 / 486 / 2 | 12.885 / 12.163 | 2.302 / 2.229 | 0.952 / 0.958 | 0.133 / 0.111 | 16.273 / 15.461 | 3.388 / 3.297 |
| me / 486 / 1 | 28.477 / 27.229 | 4.765 / 5.016 | 12.653 / 12.209 | 1.847 / 3.071 | 47.742 / 47.525 | 19.265 / 20.295 |
| me / 486 / 2 | 27.778 / 27.000 | 4.563 / 5.251 | 13.295 / 10.866 | 2.785 / 3.368 | 48.420 / 46.485 | 20.642 / 19.485 |
| 95 / 386 / 1 | 12.192 / 11.765 | 2.310 / 2.171 | 0.891 / 0.991 | 0.145 / 0.149 | 15.539 / 15.077 | 3.347 / 3.311 |
| 95 / 386 / 2 | 12.724 / 12.170 | 2.334 / 2.238 | 0.869 / 0.821 | 0.139 / 0.140 | 16.066 / 15.369 | 3.342 / 3.199 |

### Serial control

Pin to logical processor 6. Repeat Win95 SPC486 in A V Z Z V A
order with the same archive overrides. Other investigations could
still run on the host. Sums in seconds, excluding the deliberate waits.

17.358602, 17.589887, 16.400774, 16.376233, 17.433787, 17.906247.

## Archive confirmation

V duplicates one three-part test. W was slower in both Me sums and
both production Win95 sums. Z avoids the duplicated predicate. It
won five of six initial sums but lost both Me copy and verification
comparisons. Confirm Z by replacing just ccpusas4.c.obj at its
original position in a private machine archive and checking member
order. The first ordinary ar invocation lacked the LTO plugin and
failed to link. Rebuilt with gcc-ar. Every comparison below used the
latter. Swap logical processors 6 and 10 between arms after each pair.

| Guest / CPU / pair | Shell | Copy + check | Folder | Redraw | Sum | After shell |
| --- | --- | --- | --- | --- | --- | --- |
| 95 / 486 / 1 | 14.099 / 11.721 | 2.484 / 2.101 | 0.992 / 0.901 | 0.145 / 0.114 | 17.721 / 14.836 | 3.621 / 3.115 |
| 95 / 486 / 2 | 12.207 / 14.144 | 2.176 / 2.312 | 0.869 / 1.037 | 0.136 / 0.163 | 15.387 / 17.656 | 3.180 / 3.512 |
| me / 486 / 1 | 31.964 / 25.937 | 5.896 / 4.866 | 15.024 / 11.185 | 4.509 / 3.570 | 57.394 / 45.558 | 25.430 / 19.621 |
| me / 486 / 2 | 26.767 / 29.087 | 5.244 / 5.637 | 10.007 / 14.198 | 2.599 / 2.381 | 44.617 / 51.304 | 17.850 / 22.217 |
| 95 / 386 / 1 | 12.257 / 11.267 | 2.329 / 2.058 | 0.977 / 0.883 | 0.119 / 0.121 | 15.682 / 14.329 | 3.425 / 3.062 |
| 95 / 386 / 2 | 11.670 / 12.367 | 2.088 / 2.253 | 0.930 / 0.965 | 0.126 / 0.137 | 14.813 / 15.722 | 3.143 / 3.354 |

The run on processor 10 won every comparison irrespective of program.
No causal claim from a single pair. The final serial run on logical
processor 10 has the original archive order in both arms. ABBA for
each production guest. Seconds, excluding deliberate sleeps.

### 95 final ABBA

| Arm | Shell | Copy + check | Folder | Redraw | Sum | After shell |
| --- | --- | --- | --- | --- | --- | --- |
| A | 11.365075 | 2.008254 | 0.835409 | 0.121198 | 14.329936 | 2.964861 |
| B | 11.17706 | 1.896031 | 1.26992 | 0.104849 | 14.44786 | 3.2708 |
| B | 11.149567 | 1.885705 | 0.826719 | 0.115609 | 13.9776 | 2.828033 |
| A | 11.137481 | 1.958196 | 1.266538 | 0.113117 | 14.475332 | 3.337851 |

### me final ABBA

| Arm | Shell | Copy + check | Folder | Redraw | Sum | After shell |
| --- | --- | --- | --- | --- | --- | --- |
| A | 24.924225 | 5.240955 | 10.653644 | 4.638858 | 45.457682 | 20.533457 |
| B | 23.555316 | 4.504272 | 9.493051 | 2.920199 | 40.472838 | 16.917522 |
| B | 23.988955 | 4.956443 | 8.93574 | 1.964741 | 39.845879 | 15.856924 |
| A | 25.016542 | 5.300904 | 10.386135 | 2.462337 | 43.165918 | 18.149376 |

Accept Z. Win95 mean sum 14.403 to 14.213 s (1.32% lower). One
baseline start timed out before Shell with the S22 5056-sector
pattern. Exclude it and use the successful fresh-overlay retry.
Win95 sum overlaps and gives weak evidence alone. Both verification
intervals improved, mean 1.983 to 1.891. Me sums 44.312 to 40.159
(9.37% lower) with both B results below both A results. Even omitting
variable redraw, Me shell, copy plus verification and folder means
fell 4.80%, 10.26% and 12.41%. No claim for other host CPUs.

The corrected V, W and Z fixtures passed on both guest CPU profiles.
Retain one local predicate and the existing two fallback word accesses.
Permanent CPU test uses odd RAM length and checks both words and
the last byte across partial tail writes. Inline checks in V cost six
branch terms instead of four with Z, counting if, &&, || and ternary.
W tests a pointer on return and showed no consistent shipping gain.
No new external contract, component or state. Keep 621, 630 and 898
diagnostic coordinates for the following original statements.

## Review

ccpusas4.c +20 including three diagnostic resets. XP effective +3
sites, +17/-0 lines. Across the two accessors plus predicate, McCabe
base one per function plus conditional terms increases from 2 to 7,
peak 1 to 3. The predicate is the only eligibility owner. The two
accessors each gain a single branch. CPU fixture +6. The initial
negative control caught the missing extent check. Both CPU profile tests and the XP gate passed. The full regression
and publication are recorded with the final S23 candidate.
