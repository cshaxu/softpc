# Compat review

## Frozen scope

At 3d0dc4ef the review covers every tracked file in src/app-softpc/compat and test/app-softpc/compat (50 and 19), their actual callers, registrations and ownership checks. Group headers with their implementation owners. Each group receives a retain, correct or investigate decision, with evidence, owner and required verification. Complete P1 when all groups and eight areas are accounted for, including evidence limits. No implementation. [Remaining plan](../history/M9-T106-S71-xasm32-review.md#remaining-plan-after-this-review) resumes at S75.

## P1 findings and reproduction

The three independent reviews covered CPU and platform contracts, media and archives, and presentation and sound. The coordinator checked actual callers, registry, tests and current Release objects. Existing gcc-x86-release CTest passed 44/44 (36 unit, 3 integration, 5 checks, 8.61 s). Includes all Compat-labelled cases, Machine platform and text-console drivers, disk, FDC, IRQ, DMA, sound and snapshot paths, both BIOS access profiles and relevant architecture checks. This was a focused run, not a rebuild or global qualification.

### Correctness first

1. **DMA write length.** In gfi_image.c:128-147, count rounds up to sectors. The backend always writes 512 bytes even when at_dma.c:615-634 moves only the remaining bytes. The second sector inherits prior data. With test/app-softpc/machine/fdc_smoke.c, after check_non_dma verifies the two sides, program channel 2 at 0600h for length minus one, write C0 H0 R1 N2 EOT2, then read two full sectors. Observed ST0 zero for all writes and reads. A 512-byte control left R2 starting 01 02 03. At 513 bytes with first sector 51h and one A1h, R2 started A1 51 51 and ended 51. At 514 bytes with 52h and A2h, it started A2 A2 52 and ended 52. Only the prefix was supplied. No claim about observed user media damage. Establish proper short-transfer behavior before writing. Verify 511/512/513/514, masks, terminal count, read-only and overlay. Check format IDs for complete four-byte inputs. A false dma_request also represents normal terminal count. Do not treat it as unconditional failure.
2. **DMA sector selection.** Same fixture and real FDC ports. Seed H0/R2 starting 01h and H1/R1 with 9Bh by the original non-DMA sequence. Control reads verify both. Refill 1024 bytes with C7h and issue MT read starting H0. R1/EOT1 returned 00 00 00 01 00 01 02 with second half starting 01h instead of 9Bh. R18/EOT18 returned 40 04 00 00 00 12 02 with C7h untouched. sector + index stays on H0, while softpc_gfi_update_chrn uses MT/EOT only after copying. Make transfer addresses and reported CHRN agree with controller semantics. Verify both directions, head 1, ordinary EOT, capacity and early TC. Keep non-DMA progression in FLA. No mirror edit indicated.
3. **LPT recovery.** Observe host_lpt_status in parallel_failure_smoke.c after the injected short write, accepted retry and successful host_print_doc. BUSY values were 1, 1, 1. parallel.c:115-121 skips status initialization for active ports and :180-191 only sets BUSY on failure. Production printer.c:658-674 checks that bit before NOTBUSY/IRQ. Define recovery on successful acceptance or flush with pending-tail semantics. Verify short write, retries, no duplicated prefix, flush error and real ACK/IRQ. Host symptom proved. No stuck guest application reproduced.

The FDC observations used in-memory fixture extensions linked to unchanged Release machine objects with disposable media. The LPT probe used the existing sink substitute. No product, test, media asset or build-script edits. Probe evidence is specific to this build.

### Owner ledger

- CPU and platform. Keep ccpu/abi, host_callbacks, snapshot and archive contracts, cfpu_def, facade and lifecycle, bios/host_def, system/error, mirror_types, cmos/port, memory, device_bop, eoi and platform. XP name bindings, SAS/video routing, per-thread observer ownership and timer/IRQ scheduling are distinct constraints. Preserve ABI and device checks even where the outer machine validates user arguments. Verify with host_environment, observer_probe, mirror_types, platform_failure, quick_time, BIOS, queue and device contract cases. The BOP dispatch table is data. No new port implementation proposed.
- Keyboard and ports. machine/input.c:63-65 and machine.c:223 both reject a zero mapped key. Remove only a proved duplicate, keeping Compat rejection for the separate scan-code entry. serial.c:166-177 looks up the same adapter again in host_com_open. Verify the external symbol contract before localizing. Preserve byte visibility until measured. Parallel and its failure fixture need the recovery work above. Retain serial, platform and input integration contracts.
- Media and snapshot. Keep gfi_image, hdd_media and its private header, media_snapshot and its contract, snapshot_stream and devices/archive, snapshot and quick_snapshot declarations with their current owners. Correct the two DMA cases first. Machine snapshot_image.c:91 onward uses u32/u64 stream operations through three archive headers including private snapshot_stream.h. Publish the actual shared stream contract explicitly. Keep private operations local. Seven u32 array consumers in ccpu/archive.c:253-313 use fixed lengths. Consider sizeof with existing byte access only after byte-for-byte proof, including the TLB layout. Preserve archive field order, device event reconstruction, digest, overlay and Direct ownership. Compare read_slot size checks with HDD 2 GiB and floppy LONG_MAX installation limits before retirement. Oversize external input is a static concern, not a normal saved-image failure. Preserve media_fixture, GFI/HDD failures and media_snapshot tests, transaction and cross-process checks.
- Display. Keep video, dib_surface, console contract, graphics_console_compat, conapi, nt_graph and v7_pointer. Real text and graphics dimensions, generation and surface ownership matter. V7 x/y are unsigned words, making lower clipping redundant after the offscreen check. Confirm SHORT geometry before simplifying. graphics_console_compat.c:147-179 and dib_surface.c:377-395 repeat cell validation. Benchmark a bounded row fill and retained dirty semantics with 80/132 columns. Measure disabled SOFTPC_DIB_TRACE lookups before changing trace lifetime. Keep original painter bindings. Retain text_console_compat and VGA frame cases.
- Sound. Keep audio, sb_device, sb_resources, sb_midi, sb_pcm, speaker_port and their interfaces. Idle/retry, cancellation, volume restoration and short speaker pulses have distinct consumers. Review raw diagnostic output with DIB tracing. Retain audio_failure, first_delivery, first_tone, sb_pcm and sb_midi plus device/archive checks.
- Test support. The three probe headers belong with observer, platform and text Console checks. The latter two need actual Machine setup. Do not authorize reverse production dependencies for test convenience. Keep x86_boundary.mjs checks and the direct include rule. Add a focused contract check when addressing transitive declarations.

### Eight-area assessment

1. Performance. No optimization benchmark or guest speed claim. First measure repeated cell writes, tracing and serial redirection under matched workloads.
2. Complexity. Production 22 C and 28 headers, 6384 lines, estimated 312 functions and CC 1138. Tests 15 C and 4 headers, 2734 lines, 145 functions and CC 463. Counts use newline totals and lexical function bodies including K&R definitions. One per function plus if, for, while, case, ternary, logical AND and OR. Includes source alternatives and test assertions. Archive restore peak 20 includes ordered failure propagation, serial ioctl 17 largely dispatch. Avoid mechanical splitting.
3. Boundaries. Keep Compat as XP host adapter, Machine as orchestration owner and Lib as storage and audio provider. No general rewrite or mirror change.
4. Simplicity. Prioritize incorrect transfer assumptions over redundant checks. Do not collapse independent failure or resource boundaries.
5. Dependencies. No direct production reverse edge surfaced. Snapshot consumers need an explicit interface and direct coverage.
6. Test correspondence. Exercise the missing DMA cross-product in Machine FDC and the actual LPT state in Compat. Preserve the existing error controls and supported CPU checks.
7. Efficiency. Parallel review plus focused existing Release tests and disposable probes. No new permanent targets or publication in this audit.
8. Consistency. Prefer common transfer semantics, symmetrical snapshot field order and one source of geometry limits. Preserve original host ABI names and explicit provider boundaries.

### Proposed sequence for approval

P2 short DMA and format validation. P3 track/head and CHRN consistency. P4 LPT recovery. P5 snapshot interface, media geometry and fixed-array proof. P6 keyboard and serial duplicate checks, V7 bounds. P7 measured text and diagnostic candidates only. P8 cross-check, regression and delivery. No implementation admitted.

### Per-file measurements

| Tree | File | Lines | Functions | CC | Peak |
| --- | --- | ---: | ---: | ---: | ---: |
| src | audio.c | 221 | 11 | 56 | 15 |
| src | ccpu/archive.c | 416 | 18 | 78 | 9 |
| src | ccpu/facade.c | 35 | 3 | 3 | 1 |
| src | ccpu/lifecycle.c | 100 | 11 | 21 | 4 |
| src | device_bop.c | 97 | 2 | 2 | 1 |
| src | devices/archive.c | 768 | 17 | 88 | 20 |
| src | dib_surface.c | 424 | 26 | 105 | 14 |
| src | eoi.c | 85 | 6 | 26 | 10 |
| src | gfi_image.c | 394 | 20 | 102 | 16 |
| src | graphics_console_compat.c | 253 | 22 | 60 | 10 |
| src | hdd_media.c | 157 | 12 | 36 | 7 |
| src | keyboard.c | 65 | 6 | 8 | 3 |
| src | media_snapshot.c | 323 | 18 | 111 | 16 |
| src | memory.c | 71 | 8 | 17 | 3 |
| src | parallel.c | 236 | 19 | 62 | 13 |
| src | platform.c | 664 | 54 | 137 | 14 |
| src | sb_midi.c | 177 | 11 | 58 | 12 |
| src | sb_pcm.c | 109 | 10 | 35 | 10 |
| src | serial.c | 231 | 16 | 57 | 17 |
| src | snapshot_stream.c | 76 | 10 | 18 | 4 |
| src | v7_pointer.c | 119 | 2 | 17 | 13 |
| src | video.c | 185 | 10 | 41 | 9 |
| test | audio_failure_smoke.c | 448 | 31 | 127 | 21 |
| test | audio_first_delivery_smoke.c | 44 | 3 | 5 | 3 |
| test | audio_first_tone_smoke.c | 102 | 8 | 16 | 6 |
| test | ccpu/host_environment_smoke.c | 46 | 1 | 2 | 2 |
| test | ccpu/observer_probe.c | 60 | 3 | 8 | 4 |
| test | gfi_image_failure_smoke.c | 51 | 1 | 7 | 7 |
| test | hdd_media_failure_smoke.c | 123 | 6 | 17 | 6 |
| test | media_fixture.h | 40 | 3 | 7 | 4 |
| test | media_snapshot_smoke.c | 389 | 13 | 50 | 11 |
| test | mirror_types_smoke.c | 17 | 1 | 1 | 1 |
| test | parallel_failure_smoke.c | 109 | 4 | 14 | 7 |
| test | platform_failure_smoke.c | 582 | 31 | 87 | 10 |
| test | quick_time_smoke.c | 26 | 1 | 1 | 1 |
| test | sb_midi_smoke.c | 194 | 19 | 45 | 5 |
| test | sb_pcm_smoke.c | 236 | 13 | 49 | 13 |
| test | text_console_compat_smoke.c | 242 | 7 | 27 | 10 |

## P2-P8 verification

Owner approved in-place corrections after P1. The ledger above records the pre-change audit.

- P2/P3. DMA channel 2 floppy transfers now check controller enable, channel mask, direction and remaining byte count before transfer. DMA return alone cannot distinguish a successful terminal count from failure. Keep VERIFY reads, non-DMA FLA ownership and four bytes per format ID. At terminal count within a write field, pad the remaining bytes with zeros per the [NEC 765 data sheet, page 13](https://www.bitsavers.org/components/nec/_dataSheets/uPD765_Data_Sheet_Dec78.pdf#page=13). A single CHRN advance drives both subsequent offsets and result fields. No implicit seek across cylinders. The old port test candidate failed the tail check. Permanent FDC coverage includes 511 through 514 bytes, masked DMA, short format, EOT 1 and 18, head changes, media bytes and result registers.
- P4. After a failed LPT write the baseline still reported busy on the second status read following a successful byte. Clear busy on acceptance. Exercise failure injection, ACK, recovery, IRQ7 and output PABC without replay.
- P5. Share media length rules across open and restore. Preserve the archive envelope and short-read ordering through the public stream callbacks. A three-stub comparison matched all 43 envelope bytes. This is separate from real checkpoint regression. Replace constant array counts with actual extents (32/32/32/512 bytes) and retire the two unused stream helpers. Keep empty media view initialization for absent slots.
- P6. Use the existing key decoder rejection, open serial before indexing and retain the direct scan-code boundary. Unsigned V7 coordinates cannot be negative. Test out-of-range coordinates without changing the upper bound.
- P7. Isolated optimized x86 probes preceded integration. Twelve logical/painter geometries, seven lengths including zero and maximum, both lanes and missing storage checked against the old path. Read SOFTPC_DIB_TRACE at surface initialization. Runtime environment edits take effect at reinitialization. Palette tracing remains independent.

| Timed operation | Baseline ms | Candidate ms | Median ms |
| --- | --- | --- | --- |
| 12k paired fills 80x25 | 185.07 160.36 183.89 165.52 171.91 | 30.50 28.55 27.90 28.48 27.99 | 171.91 to 28.48 |
| 12k paired fills 132x25 | 297.60 296.83 300.34 276.73 289.85 | 50.97 47.64 53.74 49.74 56.65 | 296.83 to 50.97 |
| 250k damage calls with tracing off | 1427.12 1475.50 1445.35 1428.55 1505.09 | 2.00 2.12 1.98 2.10 2.33 | 1445.35 to 2.10 |
| 30k serial bytes | 367 363 372 | 2 2 3 | Rejected |

A concurrent reader saw the first serial byte before close on all baseline runs and EOF on all unflushed runs. Keep immediate flush. These are local operation timings only.

### P8 quality and delivery

1. Performance evidence and rejected alternative above. No guest throughput claim.
2. Same P1 lexical measure for Compat production 312 to 311 functions, CC 1138 to 1137, peak 20. Compat tests 145 to 146 functions, CC 463 to 471, peak 21. The transfer loop remains a hotspot.
3. Retain all file and component boundaries. The FDC owns sector sequencing and the printer owns its status.
4. Compat production 6384 to 6356 lines. Across 15 production files including Machine +144/-180. Seven test files +148/-17.
5. Machine no longer depends on private stream helpers. No shared component or XP mirror/template changes against 974ef943.
6. Extend existing Compat fixtures and Machine port, checkpoint and VGA tests. No new target or removed test.
7. First build exposed a fixture pointer qualifier mismatch with XP headers. Match the existing fixture type and rerun full from app-softpc. Run-15526-29766 configure/build/rebuild/publish/test seconds 1.748/8.902/2.373/1.915/24.592. All 20 checks, 72 units and 15 integrations passed. Unchanged inner layers excluded per policy.
8. One CHRN transition, symmetric snapshot widths and bounded character/attribute row operations. Both releases passed stale-product rejection and INI preservation. EXE SHA-256 7e83eee80423fcd0527a72771167f61a990b41a8886afaa60ebaecb2c7e88040.
