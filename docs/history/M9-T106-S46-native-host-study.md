# Native host study

The [archived packet](M9-T106-S46-research-handoff.md) records scope. The coordinator owns
isolated compilation, link, guest execution and the final recommendation.
Independent readers cover literal GDP sites, indirect pointer carriers and
historical non-video adaptations. Inventory all 16 literal offsets and group
indirect references by storage owner across the 34 rule units. Classify each
as scalar, pointer, inactive or unresolved. Compare historical storage,
native layout, fixed-width separation and constrained allocation. Record
observed failures separately from untested risks before proposing adoption.

## P1 results

The release stays x86. The independent readers traced storage, carriers
and historical changes at 312e4595. The coordinator verified the counts,
created disposable copies and ran the experiments below. No NXVM, WHP,
NTVDM64 or modified firmware input was used.

### Storage inventory

Scan all 34 new rule inputs, including spacing variations. Count references,
not execution frequency. The compact spelling accounts for 16,910 accesses.

| XP byte offsets | References | Owner and disposition |
| --- | ---: | --- |
| 0 | 8554 | Hook number writes. No production reader found. Never let a wide write overlap another live slot. |
| 8, 12, 16 | 4910, 982, 982 | Current, low and high trace pointers. Each entry advances four bytes, writes one rule ID and wraps over 25 entries. |
| 164, 168, 172, 176 | 164 each | EAX through EDX save and restore in the generated register convention. |
| 416, 420, 524, 552 | 164 each | F1, F2, PARAM1, DATA1, also saved and restored. |
| 3064 | 164 | HSP saved and restored. Preserve pointer width. |
| 980 | 2 | InsideTheCpu byte flag. |
| 2928, 2960 | 2 each | Port table and wrapper pointers. No live external dispatch established for the two legacy output rules. |

Six more direct operands have spaces around the plus sign. They dispatch
marking through 1356 (five) and 1360 (one) in sevid016 through sevid019.
There are 18 direct offsets when counting both spellings.

For each of 5,843 register-indexed references, follow the last assignment
of the index register in its rule. There are 62 base offsets, including
1356 and 1360. Four operands select a lane dynamically from 1376 or 1380.
Of the 62, thirty carry native addresses in 2,123 operands. These comprise
13 video fields (1284, 1288, 1292, 1328, 1332, 1336, 1352, 1356, 1360,
1364, 1400, 1416, 1424) and 17 dispatch slots (1472–1516 and 1536–1552
at stride four). The other 3,720 operands are scalar or subfield accesses.
The union is 78 offsets and 22,759 references. This does not establish
runtime use of all fields, particularly the old dispatch table accessors.

Follow the carrier through ev_glue, j_c_lang, the generated frames and
sinit accessors. The glue contains 19 GDP, six source and two destination
casts to IUH. There are 4,508 IHPE function address initializers.
The pointer value must survive the whole chain, including saved locals.
Serial control also passes three writable addresses through Windows long.
The probes use intptr_t there. Remaining legacy video and MIDI diagnostics
need reachability and ABI review before production adoption.

### Controlled experiments

Use a private source copy, GCC 16.1 x86_64 MinGW, CMake 4.4.1 Release,
Ninja, x64 windres, the normal template renderer, embedded ROM gate and
an overlay on a disposable copy of the installed Windows 3.1 fixture.
Remove the architecture rejection only in the copy. Keep the package target
name and verify the actual PE architecture with objdump. No publication.

1. C0 widened IHPE to UINT_PTR only. It linked a PE32+ product. Both
   bios_access_smoke and runtime_restart_boot_smoke faulted. The original
   x86-only VGA and chain fixtures also rejected narrow address casts at
   compile time. Missing executables never counted as executed tests.
2. C1 widened IUH only for the generated rules, ev_glue, j_c_lang, vglfunc
   and corresponding white-box probes. Put pointer fields at 8192 plus
   twice the XP offset in the existing 64 KiB GDP. Preserve scalar offsets.
   Use 32-bit offsets for the ring at 4096 and store 32-bit IDs. The first
   attempt missed the six direct marking operands. GDB showed a null call
   from crules through c_sas_fillsw during ega_set_mode at reset. Correcting
   those operands passed both BIOS cases but still failed graphics and
   Windows. The failing effective indices included 0x1b00000400 instead of
   0x400 and 0x7ff700000000 instead of zero.
3. Clearing all scratch registers on entry passed the original six checks
   but erased an already assigned step of four. Reject that candidate.
   The measured variants initialize local storage and keep the low words
   of r20 through r23 on entry. This is experimental. Establish liveness
   at continuations and narrow the conversions before adoption. The first
   extra ring assertion used a sinit getter which does not advance the
   ring. Replace the stimulus with 51 calls to S_2087, checking each ID
   and cursor across two wraps, restoring the latch. C1 passed all six.
4. C2 kept native trace pointers at 8 and 16, moved the lower bound to
   4096 and retained four-byte IDs. Six original cases passed. Treat the
   overlap of a widened hook store with the old adjacent slot and the
   mixed pointer types as unresolved. C2 lacked the added ring check.
5. B/C used a 16-bit element pointer for the direct GDP base on x64,
   doubling direct offsets. Register-indexed pointer slots use twice
   the original byte offset, while indirect scalar offsets remain fixed.
   Trace pointers use the scaled layout with four-byte IDs. The same
   51-call test passed. This prototype mixes element and byte addressing
   and still aliases the base through integer lvalues. It does not prove
   safety of other compiler settings, dormant fields or raw structure views.

The focused six comprise BIOS and VGA on SPC386 and SPC486, CHAIN2 and
the default SPC486 runtime restart integration. The latter reaches the
DOS prompt, checks idle, restarts, enters Program Manager and exercises
full-screen and windowed DOS prompts. The measured runtime case took
24.72 s for C1, 25.31 s for C2 and 24.86 s for B/C. These are single
confirmation runs, not performance comparisons. The C1 product SHA-256
was 012f6516eb0b85559c5d78aa78ae021668af1ee8304267e867b20224eebdccfc.
An attempted direct launch with redirected pipes and no console exited 1.
Using the normal package fixture, timestamp relink and pinned supervisor,
B/C passed both package monitor restart cases (3.51 s and 2.86 s).
The tested package SHA-256 was
d62c6fef0c000223b4c9d34a2aa295c57f45318a76c14ebb9f680094ad3431b3.

### XP accounting and decision

Audit-MirrorDiff selected 479 paths at pinned XP a2f6d7c93, 660 U0,
+2572/-2498. Exclude the same [six disconnected deletions](../history/M9-T106-S37-physical-word.md)
of 967 lines. Recompute affected bodies with mirror-projection and Git
zero-context diffs against fixed blobs and original vs new templates,
without counting generated C. The added width selector has two guard
records separate from selected body totals. These are experimental
projections against the current inventory, not a new supported target.

| Variant | Template U0 | Selected effective U0 | Added | Deleted | Total | Delta sites / lines |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Current | 70 | 654 | 2572 | 1531 | 4103 | 0 / 0 |
| C1 | 11685 | 12276 | 19483 | 18440 | 37923 | 11622 / 33820 |
| C2 | 4474 | 5065 | 7982 | 6939 | 14921 | 4411 / 10818 |
| B/C | 3164 | 3777 | 5712 | 4667 | 10379 | 3123 / 6276 |

The hybrid changes six mirror files (+37/-31) and 36 adaptation templates
(+3107/-3106) against SoftPC. Of the changed rule lines, 2,123 relocate
pointer operands and 982 keep trace IDs at four bytes. Both common
templates also change. No generator or original template changed.

Historical A used slot lookup and a separate GDP owner. The
[old generated-source comparison](../history/M9-T101-x86-xp-reduction-proposal.md)
removed 13,169 sites and 37,169 lines. It predates template accounting.
No current A estimate follows from that number. Pure B would require
reconciling native structures and lane offsets. D constrains allocation
but leaves code, stack and static addresses without a width guarantee.
Neither pure B nor D was run. The current x86-only GDP layout selftest,
cross-host snapshots, full suite, Win9x and performance remain unqualified.

Keep C1 as the fixed-layout comparison and B/C as a cost reference.
Before any port, prove alias-safe storage, the exact width of each
computed index, callback prototypes and structured GDP consumers. Recheck
the original 32-bit contract and measure both hosts without changing
the renderer. WHP does not remove these device requirements.
