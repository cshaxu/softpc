# M9 T106 S19 P1 — remaining repeated work

At 4e817219, review [U1 through U7](../../../history/M9-T106-S19-reuse-proposal.md)
under one [packet](../../../states/CURRENT.md). Parallel reviews covered
U1–2, U3–4, U5–6 and U7. The coordinator cross-checked source, tests,
archive structure and cost. Earlier evidence is identified as
[S17](m9-t106-s17-reuse.md) or [S18](m9-t106-s18-reuse.md).
All new timings are Windows x86 Release QPC observations using disposable
instrumented copies of registered fixtures linked to unchanged product
objects. Background tests ran concurrently. Medians describe current
work and experimental controls, never a candidate speedup.

## U1 — narrow text preflight, retain complete graphics

Machine driver.c:334–382 prepares two independent buffers. The attribute
table constrains color and bank, and Compat video.c supplies a boolean
underline and host or disabled cursor. The Window validator at :372
walks cells before copying to Console. Emulator machine.c:100–110 checks
the Window and Console publications again. The two final checks own
distinct outputs. The earlier Window walk is the candidate.

In vga_frame_smoke, instrument verify_font_updates after sequencer
selection and frame copy. Eight batches of 5000 current validator calls
on 80×25 produced 3.336, 3.200, 3.547, 3.473, 3.590, 3.674, 3.458,
3.030 µs per call, median 3.465. One avoidable pass is 2000 cell visits.
First test a direct font height limit after font acquisition, keeping
height 33 unsupported and produced false. Test all 256 attributes,
zero/default, 17, 24, 32 and 33 heights, dimensions, error ordering,
independent storage and both CPU profiles. No need to change Lib.

Graphics driver.c:294–311 publishes complete RGB. S17 counted 52/93
partial rectangles and 0/87 unchanged adjacent pairs. In kvm-base
frame_exchange.c:66–82 the next writer need not be the previous image.
If B updates the left after A and recycled A updates only the right,
the left regresses. Copying a full prior 640×480 RGB frame would add
1228800 bytes of payload per frame. Keep complete conversion. A future
experiment needs pixel equality under held readers, drops, palette-only
changes and resize in vga_frame_smoke and kvm_frame_damage_mouse_smoke.

## U2 — measure equal banks, retain invalidation

Compat video.c:82–114 gathers two glyph banks using stride four and
clears padding for both. In verify_loaded_fonts the actual indices were
0 and 0, height 16. Outputs compared equal across all 8192 bytes. Four
5000-call batches cost 6.077, 6.942, 6.799, 6.118 µs per pair, median
6.459. This includes both banks. Test copying the first completed bank
only for equal indices in this frame. Exchange 4096 scattered reads and
a clear for one 8192-byte copy. Keep independent outputs, default height
and unsupported metadata. Require a measured win with different-bank
control, all 8×8 selectors, padding and same-selector glyph updates.
No persistent cache or interface change.

dib_surface.c:292–313 and :397–425 track more than pixel values.
Rebinding, cursor, pointer, character style and palette can revalidate
a surface even when cell bytes match. Preserve full damage and readiness.
Exercise repeated palette, underline-only and rebind in vga_frame_smoke.

## U3 — count real pressure before changing synthesis

nt_sound.c:134–180 requests continuous sound or a short click.
Compat audio.c:83–148 synthesizes up to 512 samples before enqueue.
PCM stream.c:262–303 accepts available room, and :337–351 may wake for
one free frame. audio_failure_smoke.c:144–150 accepts 60/512 then
injects failure. This discards 452 computed samples. Only unchanged
continuation can duplicate them. It is not a live occurrence rate.

Count requested, synthesized, accepted and waited frames on real sustained
tones first. If material, compare limiting production by the existing
writable query against the extra lock. Preserve the original request
for wait decisions, advance phase only by accepted samples, recheck
generation after waiting. No cached tail across changes. Cover zero space,
short onset, frequency change, stop during wait and flush with the audio
failure fixture and PCM stream tests. No measured native savings yet.

## U4 — defer same-slot remapping

kvm-console/worker.c:28–31 requests redraw on broker activation.
frame_exchange.c:85–130 can return the displayed immutable slot if no
newer input is pending. Only then could a previous successful mapping
avoid 2000 current lookups, up to 2000 old comparisons and 10000 bytes
of mapped output writes at 80×25. Ordinary new frames have no such
identity guarantee. S18 already avoids consecutive fixed notice production.
No evidence of frequent activation. Keep the common path, native submit,
palette and cursor handling. Require activation counts, failed presentation,
missed frames, detach, alternate maps, underline and resize tests in
kvm_console_retirement_barrier_smoke and console_broker_display_smoke
before adding any reuse.

## U5 — retain physical device dispatch

A search for dma_request, sas_PRS and sas_PWS traced floppy data and
format requests in gfi_image.c:139,146,186 through at_dma.c:878,896 to
ccpusas4.c:630,688 for forward transfers. Compat memory.c also exposes
physical calls. No evidence of a general hard disk or CPU bottleneck.
S17 measured 0.640/0.702 µs for a 512-byte write/read. Multiplying by
2880 sectors gives 1.84/2.02 ms for the dispatch path at that rate,
not measured disk time. Require SPC386/486 guest profiles before any
XP change. Physical addresses cannot be translated as linear. Any
future shared post-translation RAM span must respect A20, page and
memory ends, aliases, ROM, video latches, dirty tracking and reverse
transfers. Use device_contract_smoke and VGA coverage.

## U6 — retain the exact TLB index

c_tlb.c:133–149 copies the 1 MiB lookup index each way. archive.c:28–51
and :355–364 already serialize it contiguously with RAM and page types.
The sizing pass counts the span. Instrument checkpoint_smoke following
capture, 200 hot calls per direction per batch and compare index bytes.
Capture 40.560, 41.499, 40.790, 42.333 µs, restore 40.311, 47.172,
41.572, 45.527 µs. Medians 41.145 and 43.549 exclude file I/O.

Read the two real archives without writes using their SAS lengths and
the 32 five-word TLB entries. Both have 32 valid entries. ME has 31
distinct linear pages and 29 nonzero indexes, 95 has 30 and 27.
Two and three valid slots respectively point at pages with no index.
Test-register handling at c_tlb.c:655–675 can clear an old index without
creating a new one. Rebuilding from valid bits or flushing would lose
state. Keep the format. Any later compact encoding must prove exact
mapping under duplicate pages, stale entries and test-register writes,
then round-trip checkpoint_smoke and cpu_profile_smoke including rollback.

## U7 — prioritize executor round trips for investigation

x86-debug/product/command.c:2160 scans each candidate via :298 and
:217. Emulator machine.c:940 acquires a synchronous executor response
for each request. Machine debug.c:251 and debug_memory.c:13 preflight
the whole request before physical reads. That preserves translation
failures and device behavior.

Instrument command_provider_smoke at command_matrix on the paused real
machine. Search the same 4096 bytes of ordinary RAM for absent one-
and eight-byte patterns, alternating order. No reported matches or
access errors. The one-byte search sends 4096 requests, eight bytes
4089 requests for 32712 bytes. Separate control uses the existing
lease and READ_LINEAR interface to read the same 4096 bytes without
overlap, verifying identical contents after each pass.

| Operation | Requests | Four samples in ms | Median ms |
| --- | ---: | --- | ---: |
| XS 1 | 4096 | 147.773,150.248,141.821,177.534 | 149.011 |
| XS 8 | 4089 | 138.238,123.723,149.229,154.915 | 143.733 |
| Read 1 | 4096 | 164.234,164.816,169.208,173.005 | 167.012 |
| Read 8 | 512 | 25.016,22.635,19.250,19.999 | 21.317 |
| Read 32 | 128 | 7.090,5.254,5.598,4.686 | 5.426 |

The control excludes pattern matching. Reducing overlap alone leaves
the dominant request count. First compare bounded grouping of existing
ordered reads inside the executor, preserving the same bus order and
first failed candidate. Do not issue speculative reads into video,
cache translated data in the frontend or introduce a second search
implementation. Require overlapping hits, page-end failure after prior
hits, wrap, MMIO, pause cancellation and output parity in linear_smoke
and command_provider_smoke. Keep XM direction and instruction fetch
boundaries independent. Benefit applies to debug interaction.

## Disposition and qualification

All seven review units have owners, proof limits and test receivers.
Try U1 text and U2 font locally first. U7 has the largest measured
interactive cost but needs a cross-owner contract review. U3 needs
pressure telemetry. Retain U4–U6 and the graphics/invalidation paths.
No implementation, tests, component dependencies, interfaces, production
lines, branch counts or XP sites changed. Shared permission remained
unused. Single baseline qualification shared by all reviews.

Two cached x86 builds refreshed the timestamp. The previous binary
failed the stale timestamp control as required. All 215 background
cases (389.64 s) and eight serial desktop/native audio cases (16.73 s)
passed without retry. Passing names matched all 188 unit tests, 19
checks and 16 integrations including both guest CPU configurations.
No native Linux qualification. Both x86 publications matched the
candidate dated Dec 17 2026 09:16:12.

SHA-256 `8a62cc00e630b9880c6d0b250756abc0eb92e2281fb0309e74ca1a6d4d0829b7`
