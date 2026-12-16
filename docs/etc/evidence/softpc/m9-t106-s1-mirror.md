# T106 S1 peer mirror investigation

The owner asked the SoftPC investigator to check XP restoration,
performance and functional imports. [Current](../../../states/CURRENT.md)
holds the request. This review changes no executable input.

## Coverage

Compare SoftPC 540adadc with NTVDM64 4ea64aacf including working files.
Start with the [T105 recount](m9-t105-final.md)
and [path map](m9-t103-s3-files.tsv). Enumerate
tracked and nonignored untracked paths by relative name. The 442 physical
paths match 430 host and four guest paths, with the same eight absent.
Two host files and all four guest files match byte for byte. The other
428 host pairs include differences in excluded arms, line mapping and
ownership. That count measures files only. Use the existing common-arm
review for unchanged sources, including comments. No new path pair.

All 37 original template hashes and the renderer match. Of 37 new
templates 35 match. Only 016 and 017 differ. Since the T105 inputs
SoftPC src, tools and test have no delta. Comparing the peer trees
against ef9a9bef65, including the guest, host, templates and renderer,
gives one path in aff24b38a, ccpusas4.c +27/-6. The peer working
review plan for T499 S6 through S8 contains no new measured results.
No fresh peer build or complete re-projection of compiled arms here.
SoftPC retains its 622 effective sites and 3901 lines.

## Restoration

The two XP CHAIN2 calls in the peer are functional alternatives.
The [local controls](m9-t105-scalar.md)
found increased cost on SPC486 for both restored exits. L21_69
changed direction on SPC386. Restoring both would remove two U0
and six XP lines, but no new guest timing supersedes those results.
Keep for now. Distinguish the exits from the two invocation-local
bindings required by nested calls.

The peer at_dma.c still carries the word stride and generalized
count port. Its T495 S17 P148 synthetic tests demonstrate the
word error, without proving a local caller. Keep the [S5 byte
contract](m9-t105-physical.md). A peer
plan to reduce its own eleven points cannot retire the SoftPC
adaptor used by compat/devices/archive.c and nt_sbdsp.c.

## Performance

Peer T499 S4 X01101 retains a full range check and copies RAM up
to each page boundary. The callers at ccpusas4.c 2011, 2027 and
2037 service lease acquisition, release and direct copies. The
peer's matched diagnostic for 4096 reads of 4096 bytes reports
DEM medians of 418.966 and 31.445 ms. The guest loop medians of
440 and 110 ms have coarse resolution and another release input
changed. Neither measures standalone boot or IDE throughput.

Extract c_sas_loads, c_sas_stores, c_sas_PRS and c_sas_PWS from
XP a2f6d7c93, SoftPC and the peer from the function name through
its closing brace. Each agrees after CRLF normalization. No lease
entry exists here. Both cached diskbios objects reference loads
and stores (nm -u). INT 13h in diskbios.c 611–674 and 1158–1228
uses the scratch buffer and sas4gen.h 388/396 aliases. The linear
loops at ccpusas4.c 913–954 call BIOS byte accessors. In contrast
fdisk.c 1387–1431 uses its controller sector buffer for PIO.

The one benchmark candidate is to measure this linear copy cost
on real BIOS requests, separately from IDE reads. First compare
time in copies to end-to-end DOS transfers and Windows workloads.
Only if material, test page-bounded RAM copying against identical
inputs with guest A20 wrap, noncontiguous pages, permissions,
V86 fallback, partial reads, ROM and video dispatch. Never replace
BIOS mapping failure behavior with a failed NT lease. No local
speedup claimed and no performance patch proposed for adoption yet.

## Functionality

T499 S5 verifies peer DOS and Windows file consumers, including
short reads and extended names. Those services depend on the NT
provider. Their acceptance does not add an emulated PC device.
Rechecked other [peer differences](m9-t103-s3-batches.md).
The protected-selector setter appears in the SAS table but has no
standalone caller. The only registered AutoInitEoiHook ignores
negative counts, so the peer's PIC reset notification adds no
observable behavior here. Keep separate MIDI ownership and local
snapshot state. Edge repaint and Mode 13h pitch already agree.
No new functional import or directly justified restoration found.
