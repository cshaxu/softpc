# T106 S23 P2 addressing

Reject. In d_mem the candidate used GET_GR(r_m) plus displacement
instead of enumerating ordinary 32-bit base cases. It kept SIB,
special POP adjustment, no-base displacement and 16-bit cases.
This could remove 30 lines, but changes an XP switch without
repeatable release gains. [Paired screen method](m9-t106-s23-dword.md).

| Guest / CPU / pair | Shell | Copy + check | Folder | Redraw | Sum | After shell |
| --- | --- | --- | --- | --- | --- | --- |
| 95 / 386 / 1 | 12.994 / 12.119 | 2.360 / 2.330 | 0.953 / 0.893 | 0.125 / 0.119 | 16.432 / 15.462 | 3.438 / 3.343 |
| 95 / 386 / 2 | 12.645 / 12.269 | 2.195 / 2.269 | 0.933 / 0.863 | 0.144 / 0.142 | 15.916 / 15.544 | 3.271 / 3.274 |
| 95 / 486 / 1 | 12.428 / 12.577 | 2.308 / 2.379 | 0.934 / 0.934 | 0.137 / 0.137 | 15.806 / 16.027 | 3.378 / 3.450 |
| 95 / 486 / 2 | 12.372 / 12.311 | 2.448 / 2.286 | 0.966 / 0.935 | 0.126 / 0.136 | 15.912 / 15.668 | 3.540 / 3.357 |
| me / 486 / 1 | 30.112 / 29.452 | 4.994 / 4.967 | 14.251 / 13.097 | 2.502 / 3.006 | 51.858 / 50.522 | 21.747 / 21.070 |
| me / 486 / 2 | 29.522 / 30.786 | 5.326 / 4.719 | 12.440 / 13.288 | 3.473 / 4.043 | 50.761 / 52.836 | 21.239 / 22.050 |

Both Win95 and Me SPC486 changed direction on the second pair.
The two SPC386 startup wins do not establish a gain on the shipping
profile. No additional cache, modified page checks or TLB algorithm.
S22 found only about 1–3% page walks. Prior search rearrangements
already showed mixed effects in [T103](m9-t103-s4-throughput.md).

Independent differential comparison compiled the two actual d_mem
bodies with distinct registers on both CPUs. Compare resulting
instruction pointer, segment and offset over 192 memory ModR/M bytes,
256 following bytes, both address sizes, seven segment selections
and POP adjustments 0/2/4. Suffix 80 FF 81 DE 4D. All 2064384 cases
matched per CPU. P2 and P3 together also passed cpu-profile and IRQ
fixtures on both CPUs. No product, test, dependency or XP delta.
