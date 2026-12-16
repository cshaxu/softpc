# T106 S5 CHAIN2 byte exits

Owner approved direct XP restoration after the historical review and
waived the four-way performance study. The [T105 scalar trials](m9-t105-scalar.md)
measured local call costs. The [S2 Windows Me probes](m9-t106-s2-windows-me.md)
saw neither exit. These results do not establish that the exits can
never run. No new guest performance claim is made.

Against f35860f8, replace each terminal goto with the two original
lines from the corresponding local XP template, including trailing tabs.
The restored calls account for all four Git whitespace diagnostics.
No changes to storage bindings, CopyLocalIUH, odd tails, other jumps,
marker dispatch or the renderer. Retire the check requiring these two
gotos. Keep the six scalar marker check and the bulk dispatch guard.
The [historical S_2629 parent-frame failure](m9-t102-s4-rounds.md)
requires fresh validation before connecting that bulk route.

| Template | Exit | XP generated lines | Prior U0 and lines | Current U0 and lines |
| --- | --- | --- | --- | --- |
| sevid017.c.in | L21_69if_d | 3319–3320 | 11 / 70 | 10 / 67 |
| sevid016.c.in | L21_1if_d | 4070–4071 | 4 / 33 | 3 / 30 |

Original rendering matched all 34 pinned XP blobs. Compared with the
34 previous output digests, 32 generated units stayed byte-identical
and each changed unit matched the exact XP call substitution. Update
only their current SHA-256 values. Physical Git edits are +4/-2 in
two templates and -17 in one check. No runtime or ABI additions.

Audit-MirrorDiff selected XP report over 479 paths gives 634 U0
(+2479/-2478), 448 U3. The [same six exclusions](m9-t105-final.md)
remove 967 lines, leaving 628 U0 (+2479/-1511). Original and new
trees each match NTVDM64 56c9e1b16 byte for byte across 37 files.
The renderer matches too. Peer comparison is read-only and optional.

Both CPU archives passed the existing CHAIN2 rule fixture including
plane, compound store and damage checks. The SPC386 run linked the
same fixture against the SPC386 machine archive. Both cached x86
builds passed and the stale executable was rejected. The full runner
was stopped before integration when the owner selected small delivery.
All unit and check groups were restarted for an independent count.
All 185 unit and 17 check names matched the inventory and passed.
No integration tests ran. Both softpc32.exe publications matched the
fresh stamp and SHA-256
99611adc2af24b539c2ed250ef21f9c8a54ad659b3510208ad100380021cb7a1.
