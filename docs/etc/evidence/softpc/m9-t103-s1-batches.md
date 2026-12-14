# T103 S1 structure review

[File ledger](m9-t103-s1-files.tsv). Entry, review and current columns give function count / total CCN / peak CCN at admission, just before primary review and after all edits so far. Companion edits count toward their actual commit. CCN includes independent function entries.

## P1 files 1 to 10

Speaker worker starts after mutex and stream creation. Only worker reads, consumes and completes requests. Reset and tone writes can precede startup. A zero tone is handled by flush before synthesis. Accepted prefixes advance phase by accepted frames times frequency modulo 48000 (at most 512 times 20000 plus the starting phase). A short successful prefix and a full queue both need writable notification. The fake audio fixture exercises a 60-frame prefix, cancellation, flush and join failures.

Archive callers pass an embedded archive or an actual test object. Page count is positive for nonzero memory because NOWRAP_PROTECTION is 0x10020 and the size check precedes addition. Device capture itself handles allocation failure. The complete image alone marks a decoded archive valid. Cross-file changes to ccpu/lifecycle.h and machine/snapshot_image.c share the legal pairs (0,0), (1,0) and (1,1). A uint32_t image length cannot exceed UINT32_MAX. Checkpoint tests exercise invalid entries, reentry and round trips. No wire change.

Owner approved all driver media for distribution. Compared the FAT12 root and each file chain on all three 1440 KiB images with all 15 extracted files. All matched. Git blob bytes checked without filters, including INF and README line endings. No driver is a build input.

Batch including companion paths: total CCN 296 to 249. Source and test +42/-86. Cumulative CCN 5946 to 5899.
- `src/app-softpc/compat/audio.c` 19/83/19 to 19/67/16.
- `src/app-softpc/compat/ccpu/archive.c` 17/99/9 to 17/83/9.
- `src/app-softpc/compat/ccpu/archive.h` 0/0/0 to 0/0/0.
- `src/app-softpc/compat/ccpu/lifecycle.c` 10/23/8 to 11/21/4.
- `src/app-softpc/compat/ccpu/lifecycle.h` 0/0/0 to 0/0/0.
- `src/app-softpc/machine/snapshot_image.c` 7/88/34 to 7/75/31.

184 unit passed.
15 integration passed.
17 checks passed.
Full cached x86 build and repeat, stale timestamp rejected. Both publications match SHA-256 `b27d8e13c688eb3f5c2aef9f07eb364a4341518f3d288824aa788c0d450b206c`.

## P2 files 1 to 10

Owner-directed second review of files 1 through 10. This supersedes the P1 ownership description. Subsequent batches resume at file 11. The firmware overlay, ABI and callback contracts remain independent of Machine policy.

The speaker now has one resource lifetime. Startup failures and normal shutdown share cleanup. The worker alone submits PCM outside the mutex, then consumes the accepted prefix and observes request changes under the mutex. The one audible onset is a nonzero tone, so no second pending flag is needed. Reset before startup has no worker request to discard. Only the Windows x86 build exists. Removed unused non-Windows stubs. The audio failure fixture uses the event and task from startup through retry, including short writes, finite and continuous playback, gate changes, cancellation and join failure.

The Machine image now composes three independently owned sections. CPU capture and restore have no device dependency. The CPU memory size determines the page type length, checked on input before use. The three existing byte arrays occupy one size-checked allocation in the same order, without padding. One bounded reader accounts for each section. Any leftover bytes prevent advancing. Failure disposes incomplete state without publishing it. Restore still installs media before CPU and devices. The checkpoint test rejects a core-only image and a failed CPU decode, checks the three byte spans and exercises full restore. No wire or snapshot migration.

Batch including companion paths: total CCN 572 to 539. Source and test +228/-374. Cumulative CCN 5946 to 5866.
- `src/app-softpc/compat/audio.c` 19/67/16 to 11/54/15.
- `src/app-softpc/compat/ccpu/archive.c` 17/83/9 to 18/77/9.
- `src/app-softpc/compat/ccpu/archive.h` 0/0/0 to 0/0/0.
- `src/app-softpc/machine/snapshot.h` 0/0/0 to 0/0/0.
- `src/app-softpc/machine/snapshot_image.c` 7/75/31 to 9/62/20.
- `test/app-softpc/compat/audio_failure_smoke.c` 23/117/57 to 23/114/57.
- `test/app-softpc/machine/checkpoint_smoke.c` 28/206/33 to 28/208/33.

184 unit passed.
15 integration passed.
17 checks passed.
Full cached x86 build and repeat, stale timestamp rejected. Both publications match SHA-256 `6043212e20e9934c72a1eedace6928d32c539c487cb01615e47350feb5b10c3c`.

## P3 files 11 to 20

Removed the parallel field lists, width switches and per-operation map macros. On the supported little-endian x86 target, the named fixed-width integer fields and arrays already have their wire representation. Only those spans are transferred. Section strides keep per-port, per-drive and per-adapter order. Queue handles remain a separate explicit 32-bit encoding because the native handle is wider. Machine and the three test callers now ask capture to populate their slot. There is no externally allocated incomplete device archive or separate valid bit. The checkpoint fixture verifies an invalid second DMA controller leaves the first untouched.

P2 and P3 snapshot transaction binaries ran the cross-process fixture in both writer/reader directions, including empty media and mismatched startup media. The DIB has one process lifetime. Its packed staging buffer uses the maximum padded monochrome row, 160 bytes at 1280 pixels. Indexed painters share the output. Host commits expand before redrawing the V7 pointer. Standalone damage uses the same nesting as original host updates. The text console fixture covers 9-pixel monochrome, palette-only, nested and coalesced damage.

Batch including companion paths: total CCN 1116 to 1046. Source and test +517/-692. Cumulative CCN 5946 to 5796.
- `src/app-softpc/compat/devices/archive.c` 18/125/22 to 16/94/20.
- `src/app-softpc/compat/devices/archive.h` 0/0/0 to 0/0/0.
- `src/app-softpc/compat/dib_surface.c` 26/140/18 to 26/105/14.
- `src/app-softpc/machine/snapshot_image.c` 9/62/20 to 9/61/20.
- `test/app-softpc/machine/checkpoint_smoke.c` 28/208/33 to 28/207/33.
- `test/app-softpc/machine/device_contract_smoke.c` 59/569/47 to 59/567/47.
- `test/app-softpc/machine/mouse_smoke.c` 2/10/9 to 2/10/9.

184 unit passed.
15 integration passed.
17 checks passed.
Full cached x86 build and repeat, stale timestamp rejected. Both publications match SHA-256 `1b01902cbe7dc859da26a2371e093ecea3cff4846cab4c9a912b4df857d520c6`.

## P4 files 21 to 30

Normal mounts and snapshot replay validate a candidate before installing it. A failed retirement consumes the old lease and leaves the new attachment visible. The GFI fixture also rejects an unaligned candidate while preserving both the old path and caller ownership. The HDD fixture checks close failures, the last sector of 2 GiB and the first excessive request. A 2 GiB disk fits 4161 whole cylinders at the fixed translation. Physical capacity checks remain independent of that BIOS presentation.

The archive decoder now advances by the end of the previous aligned page. Each page must fill its block or the exact last fragment. Non-overlay views cannot produce pages and the reader rejects such input. The media fixture checks the fixed payload digest, all 17654 truncated lengths, overlay tails, allocation failures, all live/saved mode pairs and swapped paths. Console and EOI consumers still distinguish out-of-window cells and negative withdrawal notices.

The first compact console integration transcript showed zpause and Unknown command at stage 16. The fixture sends pause. The extra character's origin is unconfirmed. Repeated the full delivery without changing any code, assertions or timeouts.

Batch including companion paths: total CCN 506 to 447. Source and test +273/-341. Cumulative CCN 5946 to 5737.
- `src/app-softpc/compat/dib_surface.h` 0/0/0 to 0/0/0.
- `src/app-softpc/compat/eoi.c` 6/30/11 to 6/26/10.
- `src/app-softpc/compat/gfi_image.c` 19/126/20 to 20/102/16.
- `src/app-softpc/compat/graphics_console_compat.c` 22/67/16 to 22/60/10.
- `src/app-softpc/compat/hdd_media.c` 12/53/14 to 12/36/7.
- `src/app-softpc/compat/media_snapshot.c` 18/153/41 to 22/145/16.
- `src/app-softpc/compat/media_snapshot.h` 0/0/0 to 0/0/0.
- `test/app-softpc/compat/gfi_image_failure_smoke.c` 1/6/6 to 1/7/7.
- `test/app-softpc/compat/hdd_media_failure_smoke.c` 5/15/6 to 5/15/6.
- `test/app-softpc/compat/media_snapshot_smoke.c` 12/48/16 to 12/48/16.

184 unit passed.
15 integration passed.
17 checks passed.
Full cached x86 build and repeat, stale timestamp rejected. Both publications match SHA-256 `e30387b71ae667d4f26b69e2e56e51448acf0a60b03c60946163f7ce9fe8f643`.

## P5 files 31 to 40

The virtual parallel endpoint owns one fixed buffer per port instead of allocating temporary and active buffers and copying every scalar field twice. File writers stay in separate sinks. Capture zeroes unused bytes. Restore validates every port before replacement. The failure fixture checks partial writes, accepted data after flush failure, tail normalization and invalid subsequent-port rollback. The pre-write threshold retry and post-write threshold flush have different obligations.

The executor rebase API replaces a boolean whose true branch did nothing. Reset and driver callers and the platform fixture use the single rebase. Keep separate producer wake and timer mailboxes. Original ccpusas4.c assigns the host allocation directly to Start_of_M_area, publishes Length_of_M_area and clears the pointer on release. Only the two Machine accessors call the physical bridges and check reset, buffer and length. Original gfx_updt and ega_vide still use the memory fills. The MIDI test covers external volume changes, reset, unavailable volume and teardown retry.

Batch including companion paths: total CCN 732 to 679. Source and test +169/-328. Cumulative CCN 5946 to 5684.
- `src/app-softpc/compat/memory.c` 4/11/4 to 8/17/3.
- `src/app-softpc/compat/parallel.c` 18/90/23 to 18/62/12.
- `src/app-softpc/compat/platform.c` 54/150/15 to 50/120/14.
- `src/app-softpc/compat/platform.h` 0/0/0 to 0/0/0.
- `src/app-softpc/compat/sb_midi.c` 10/59/12 to 11/58/12.
- `src/app-softpc/machine/driver.c` 24/138/26 to 24/138/26.
- `src/app-softpc/machine/machine.c` 27/177/24 to 27/177/24.
- `test/app-softpc/compat/parallel_failure_smoke.c` 3/13/7 to 3/13/7.
- `test/app-softpc/compat/platform_failure_smoke.c` 20/68/16 to 20/68/16.

184 unit passed.
15 integration passed.
17 checks passed.
Full cached x86 build and repeat, stale timestamp rejected. Both publications match SHA-256 `7f571fc0f1a9d2189d8a48e6d2ef3a2548f2593c63aa76e8eda74fc30790e6f7`.

## P6 files 41 to 50

The UART replay buffer has no enqueue path. Restored input drains before file input. File handles, paths and offsets stay outside the serialized value. The register archive and device archive share the same little-endian stream contract. Cross-process saves and loads exercise both directions against P5.

V7 clipping retains the source mask origin while storing only the visible background. DIB replacement invalidates the saved generation. Both font banks share row selection. The driver checks machine availability before debug dispatch. Execution fixtures and the machine tests pass the embedded state and result directly.

Batch including companion paths: total CCN 867 to 809. Source and test +222/-396. Cumulative CCN 5946 to 5626.
- `src/app-softpc/compat/devices/archive.c` 16/94/20 to 16/94/20.
- `src/app-softpc/compat/platform.h` 0/0/0 to 0/0/0.
- `src/app-softpc/compat/serial.c` 16/74/17 to 16/62/17.
- `src/app-softpc/compat/snapshot_stream.c` 10/32/5 to 10/18/4.
- `src/app-softpc/compat/snapshot_stream.h` 0/0/0 to 0/0/0.
- `src/app-softpc/compat/v7_pointer.c` 2/30/23 to 2/17/13.
- `src/app-softpc/compat/video.c` 11/54/11 to 11/41/8.
- `src/app-softpc/machine/debug.c` 8/92/42 to 10/86/30.
- `src/app-softpc/machine/debug.h` 0/0/0 to 0/0/0.
- `src/app-softpc/machine/driver.c` 24/138/26 to 24/139/26.
- `src/app-softpc/machine/machine.c` 27/177/24 to 27/176/24.
- `test/app-softpc/fixture_execution.h` 2/5/3 to 2/5/3.
- `test/app-softpc/machine/machine_smoke.c` 63/100/10 to 63/100/10.
- `test/app-softpc/softpc.new/base/ccpu386/tss_debug_smoke.c` 10/71/19 to 10/71/19.

184 unit passed.
15 integration passed.
17 checks passed.
Full cached x86 build and repeat, stale timestamp rejected. Both publications match SHA-256 `b9b51d163265323c5af556f6f39dc03e05fe088fb570a1b1ec8284338f0ee264`.

## P7 files 51 to 60

COM and LPT both already copy paths into bounded 1024-byte endpoints. Machine no longer holds copies or self-referential option pointers. A staged floppy and a checked hard disk assignment preserve the prior pair if either archive entry fails. The driver keeps two buffers with identical logical text geometry. It prepares both before filling, preserves the console allocation and capacity and never shares cell ownership.

The lifecycle observer retains entry validation and image capture. Both checkpoint fixtures now pass only nesting depth to deadline selection and continue to assert nested return, timer and failure behavior. The terminal phase selection adds one measured decision in exchange for a single completion path.

Batch including companion paths: total CCN 690 to 632. Source and test +144/-200. Cumulative CCN 5946 to 5568.
- `src/app-softpc/machine/debug_memory.c` 1/17/17 to 1/15/15.
- `src/app-softpc/machine/driver.c` 24/139/26 to 25/135/21.
- `src/app-softpc/machine/input.c` 2/61/54 to 2/20/13.
- `src/app-softpc/machine/machine.c` 27/176/24 to 30/164/18.
- `src/app-softpc/machine/machine.h` 0/0/0 to 0/0/0.
- `src/app-softpc/machine/snapshot.c` 3/14/7 to 3/15/8.
- `src/app-softpc/machine/snapshot.h` 0/0/0 to 0/0/0.
- `src/app-softpc/machine/snapshot_image.c` 9/61/20 to 9/61/20.
- `test/app-softpc/machine/checkpoint_smoke.c` 28/207/33 to 28/207/33.
- `test/app-softpc/machine/snapshot_boundary_smoke.c` 3/15/12 to 3/15/12.

184 unit passed.
15 integration passed.
17 checks passed.
Full cached x86 build and repeat, stale timestamp rejected. Both publications match SHA-256 `883b8859b0174b1a164d5f37f22eb815c86fbf6734c3135966de8a814d642238`.

## P8 files 61 to 70

The config input is allocated by Storage and grown through the same allocator. Quoted delimiters, unknown-key rejection, final unterminated lines and mixed path separators remain distinct parser obligations. The monitor accepts case-insensitive media keywords while the INI grammar is exact. Save and load keep separate legal states, I/O ownership and error messages. The audio exercise keeps scenario order and cumulative report assertions. Extra named test functions raise its total by five while reducing its maximum from 57 to 24.

Batch including companion paths: total CCN 269 to 266. Source and test +158/-202. Cumulative CCN 5946 to 5565.
- `src/app-softpc/product/composed_machine.c` 3/10/8 to 4/8/4.
- `src/app-softpc/product/config.c` 9/77/33 to 11/74/21.
- `src/app-softpc/product/config.h` 0/0/0 to 0/0/0.
- `src/app-softpc/product/extensions.c` 10/58/12 to 10/58/12.
- `src/app-softpc/product/main.c` 1/10/10 to 1/7/7.
- `test/app-softpc/compat/audio_failure_smoke.c` 23/114/57 to 28/119/24.

184 unit passed.
15 integration passed.
17 checks passed.
Full cached x86 build and repeat, stale timestamp rejected. Both publications match SHA-256 `81ec328d8e3d12511f84f789a86b06f9fbe25ec6cd612823a57f92c49e524561`.

## P9 files 71 to 80

The platform exercise still uses one real machine until the HLT failure retires the host binding. Fresh machines probe failed sound initialization and teardown separately. The clock test isolates its retained event and pending count from idle and reset checks. The media matrix still checks both drive types for all nine mode pairs. The fixture retains actual Storage leases and never allocates a multi-gigabyte image. Named scenario functions increase total complexity by one across this group while reducing the platform peak from 16 to 7 and the media peak from 16 to 12.

Batch including companion paths: total CCN 206 to 207. Source and test +152/-130. Cumulative CCN 5946 to 5566.
- `test/app-softpc/compat/audio_first_delivery_smoke.c` 13/26/10 to 13/24/8.
- `test/app-softpc/compat/audio_first_tone_smoke.c` 9/19/8 to 9/17/6.
- `test/app-softpc/compat/media_fixture.h` 3/8/5 to 3/7/4.
- `test/app-softpc/compat/media_snapshot_smoke.c` 12/48/16 to 13/50/12.
- `test/app-softpc/compat/platform_failure_smoke.c` 20/68/16 to 24/72/7.

184 unit passed.
15 integration passed.
17 checks passed.
Full cached x86 build and repeat, stale timestamp rejected. Both publications match SHA-256 `c811c3381bf8b4265bd1a85baa7f48e49171009b887954042dcfca737848aa0d`.

## P10 files 81 to 90

The independent DIB oracle checks all four coordinates after consuming exactly one notification. Its callers include monochrome, full-frame palette, clipped and accumulated damage. Playback checks retain prior ordering across failed startup and repeated close. Deadline users include the native package and snapshot tests. The clock call remains outside the assertion. The speaker, MIDI and regular PCM sinks intentionally expose different device contracts.

Batch including companion paths: total CCN 223 to 204. Source and test +82/-81. Cumulative CCN 5946 to 5547.
- `test/app-softpc/compat/sb_midi_smoke.c` 15/54/20 to 16/54/20.
- `test/app-softpc/compat/sb_pcm_smoke.c` 10/59/37 to 12/61/18.
- `test/app-softpc/compat/text_console_compat_smoke.c` 5/51/22 to 6/31/18.
- `test/app-softpc/fixture_pcm.c` 12/23/6 to 13/23/5.
- `test/app-softpc/fixture_time.h` 2/3/2 to 2/2/1.
- `test/app-softpc/machine/bop_smoke.c` 2/6/5 to 2/6/5.

184 unit passed.
15 integration passed.
17 checks passed.
Full cached x86 build and repeat, stale timestamp rejected. Both publications match SHA-256 `0432a2844a53bf975f87cf19ecf8ddcf4cd80ede7a9dd1c3e96afe980b8af2a3`.

## Structure and coupling through P10

Each batch counts its primary and companion paths once. Peaks include unchanged files in scope. No implementation or test files split, merged or moved. The last column names the dependency changed. File-level measurements and residual obligations are recorded above and in the ledger.

| P | Total CCN | Peak CCN | Code lines | Companion files | Responsibility |
| --- | --- | --- | --- | --- | --- |
| 1 | 296 to 249 | 34 to 31 | -44 | 2 | One CPU entry predicate |
| 2 | 572 to 539 | 57 to 57 | -146 | 4 | Speaker request and worker ownership |
| 3 | 1116 to 1046 | 47 to 47 | -175 | 4 | Single traversal of device fields |
| 4 | 506 to 447 | 41 to 16 | -68 | 3 | Media installation and retirement |
| 5 | 732 to 679 | 26 to 26 | -159 | 4 | Printer state and native sinks |
| 6 | 867 to 809 | 42 to 30 | -174 | 7 | Serial state and native endpoints |
| 7 | 690 to 632 | 54 to 33 | -56 | 2 | Machine media and common text decode |
| 8 | 269 to 266 | 57 to 24 | -44 | 0 | Startup parser and monitor messages |
| 9 | 206 to 207 | 16 to 12 | +22 | 0 | Per-resource platform failure scenarios |
| 10 | 223 to 204 | 37 to 20 | +1 | 0 | Damage and progress oracles |

## P11 files 91 to 100

Single-drive boot tests use the same setup with an explicit floppy selection. Tests retain their own input, execution boundaries and expected markers. Dual media boot has a distinct setup. Sound command parsing and DMA edge expectations run in their original order. The invalid delayed IRQ exercise restores the edited bytes before subsequent cross-process use. The FDC result reader handles status polling while non-DMA data reads check an exact phase and timing.

Batch including companion paths: total CCN 1039 to 1026, peak 47 to 40. 5 paths edited, 0 companions. No source or test file splits, merges or moves. Source and test +179/-258. Cumulative CCN 5946 to 5534.
- `test/app-softpc/machine/checkpoint_smoke.c` 28/207/33 to 28/201/29.
- `test/app-softpc/machine/device_contract_smoke.c` 59/567/47 to 61/569/40.
- `test/app-softpc/machine/fdc_smoke.c` 16/63/16 to 18/58/16.
- `test/app-softpc/machine/machine_smoke.c` 63/100/10 to 64/97/10.
- `test/app-softpc/machine/pit_smoke.c` 4/25/12 to 4/24/11.

184 unit passed.
15 integration passed.
17 checks passed.
Full cached x86 build and repeat, stale timestamp rejected. Both publications match SHA-256 `a2b411dc247fde3a171da083f8bac18d791a4fde6924fc9ee4af232850e7fc9e`.

## P12 files 101 to 110

Seven independent image writers had the same 512-byte sector, signature and exact 1.44 MB file length. The new test-only fixture handles that one format. BOP, FDC and mouse are companion edits. The latter two still supply their original marker or IRQ program, as does the primary sound fixture. The other four callers supply a zero sector. The new header is counted from zero and recorded separately from the 134 admission paths. No production dependency changed.

The VGA driver test passes borrowed frame storage and the same console allocation into each scenario. The padded DIB test still rejects all six malformed headers before consuming damage. Configuration now receives exactly the bytes reported by the test file reader.

Batch including companion paths: total CCN 1078 to 1070, peak 87 to 53. 11 paths edited, 4 companions. One new shared test header consolidates seven writers. No files renamed or removed. Source and test +315/-334. Cumulative CCN 5946 to 5526.
- `test/app-softpc/fixture_floppy.h` 0/0/0 to 1/1/1.
- `test/app-softpc/machine/bop_smoke.c` 2/6/5 to 1/5/5.
- `test/app-softpc/machine/fdc_smoke.c` 18/58/16 to 18/58/16.
- `test/app-softpc/machine/mouse_smoke.c` 2/10/9 to 2/10/9.
- `test/app-softpc/machine/printer_smoke.c` 3/5/3 to 2/4/3.
- `test/app-softpc/machine/serial_smoke.c` 2/6/5 to 1/5/5.
- `test/app-softpc/machine/sound_smoke.c` 18/73/28 to 18/68/23.
- `test/app-softpc/machine/vga_frame_smoke.c` 51/680/87 to 54/683/53.
- `test/app-softpc/product/config_smoke.c` 3/4/2 to 3/5/2.
- `test/app-softpc/softpc.new/base/ccpu386/bios_access_smoke.c` 4/49/30 to 5/48/28.
- `test/app-softpc/softpc.new/base/ccpu386/bit_index_smoke.c` 2/32/26 to 2/28/22.

184 unit passed.
15 integration passed.
17 checks passed.
Full cached x86 build and repeat, stale timestamp rejected. Both publications match SHA-256 `9538e48d328fa62219135c228383e664ea8a98eedf63ca3cc91b79d58f43f2e6`.

## P13 files 111 to 120

The six CPU tests all require a 512-byte self-loop image. They share the sector writer with full floppies while retaining their exact size. P12 BIOS access, bit index and CPU profile tests plus the common header are companions. Page mappings list concrete entries and both expected permissions separately. The six x87 formats explicitly identify the opcodes and follow-up capture instructions.

CHAIN2 probes keep the original order within one initialized controller and restore its prior write table once. The independent RAM input is initialized by the suite. One seed function serves read and write reentry. The expected plane array remains one static allocation with an explicit extent. Distinct compound entry signatures remain direct calls. MIDI retains the same ordered parser transitions. The extra declarations and case tables increase fixture lines but reduce the maximum from 122 to 41.

Batch including companion paths: total CCN 696 to 687, peak 122 to 41. 9 paths edited, 4 companions. No source or test file splits, merges or moves. Source and test +163/-85. Cumulative CCN 5946 to 5517.
- `test/app-softpc/fixture_floppy.h` 1/1/1 to 3/4/2.
- `test/app-softpc/softpc.new/base/ccpu386/bios_access_smoke.c` 5/48/28 to 5/48/28.
- `test/app-softpc/softpc.new/base/ccpu386/bit_index_smoke.c` 2/28/22 to 2/28/22.
- `test/app-softpc/softpc.new/base/ccpu386/cpu_profile_smoke.c` 19/116/24 to 19/116/24.
- `test/app-softpc/softpc.new/base/ccpu386/tss_debug_smoke.c` 10/71/19 to 10/71/19.
- `test/app-softpc/softpc.new/base/ccpu386/x87_page_smoke.c` 2/64/60 to 2/45/41.
- `test/app-softpc/softpc.new/base/ccpu386/x87_span_smoke.c` 2/24/22 to 2/24/22.
- `test/app-softpc/softpc.new/base/cvidc/chain2_rule_smoke.c` 3/163/122 to 10/167/40.
- `test/app-softpc/softpc.new/host/src/sb_midi_smoke.c` 7/73/61 to 10/76/25.

184 unit passed.
15 integration passed.
17 checks passed.
Full cached x86 build and repeat, stale timestamp rejected. Both publications match SHA-256 `89947b210039e11e93e0479490df6e40dc5680e0087428230ab41b9b43c70187`.

## P14 files 121 to 130

The four state polls had identical comparisons and termination checks. Runtime smoke and snapshot transaction are companion consumers. The fixture keeps the 5 or 10 second budgets and 1 or 10 millisecond intervals used by each test. Snapshot transaction can use the header-only wait without owning real-time semantics.

The sole package caller supplies process, stage and error storage. Zero means success. Each failure still reports its original stage before common cleanup. Normal, compact and window presentation keep their separate expectations. The provider exercises the failed state through the same bound context, and restores real media after eject.

Batch including companion paths: total CCN 668 to 657, peak 53 to 32. 7 paths edited, 2 companions. No source or test file splits, merges or moves. Source and test +160/-198. Cumulative CCN 5946 to 5506.
- `test/integration/app-softpc/command_provider_smoke.c` 21/119/36 to 22/119/32.
- `test/integration/app-softpc/machine_fixture.h` 0/0/0 to 1/3/3.
- `test/integration/app-softpc/package_smoke.c` 29/228/53 to 32/227/22.
- `test/integration/app-softpc/runtime_input_continuation_smoke.c` 5/11/5 to 4/8/5.
- `test/integration/app-softpc/runtime_restart_boot_smoke.c` 18/114/25 to 18/110/21.
- `test/integration/app-softpc/runtime_smoke.c` 5/22/14 to 4/19/14.
- `test/integration/app-softpc/snapshot_transaction_smoke.c` 17/99/21 to 16/96/21.

184 unit passed.
15 integration passed.
17 checks passed.
Full cached x86 build and repeat, stale timestamp rejected. Both publications match SHA-256 `46093bdc525b02f8db2043086942dbdb9708d28d2e6dc09bd324cf864aaf6e81`.

## P15 files 131 to 134

The snapshot transaction executable now includes the existing machine_fixture.c in its test target (one additional CMake source line). Its driver and Emulator wrapper own one lifecycle. The borrowed SoftPC machine stays under test control. A mismatched memory load must fail while stopped, a successful load must pause and then repaint. Both use one read and cleanup. A full pixel check subsumes the second process's redundant frame-presence copy. The transaction's independent frame check releases its allocation.

Memory streams keep null writer context injection, arithmetic overflow and truncation checks. All reader contexts and files come from initialized fixtures. Overlay phases have names instead of paired flags. Both restored sectors are compared in full against independent expected bytes. The disk archive format did not change.

Batch including companion paths: total CCN 121 to 91, peak 21 to 14. 2 paths edited, 0 companions. No source or test file splits, merges or moves. Source and test +73/-109. Cumulative CCN 5946 to 5476.
- `test/integration/app-softpc/runtime_smoke.c` 4/19/14 to 4/17/14.
- `test/integration/app-softpc/snapshot_transaction_smoke.c` 16/96/21 to 16/68/9.

184 unit passed.
15 integration passed.
17 checks passed.
Full cached x86 build and repeat, stale timestamp rejected. Both publications match SHA-256 `e4203da170be067b8414cea3981e33f5bee0cb6ee11317e5feba665f3bcfa905`.

## Final reconciliation against 6bee2520

Replayed P1 through P14 and the P15 candidate in order. Every review value agrees with the pre-batch source and the current values agree with the final source. P2 repeats the initial ten. The 134 admitted files are all present. One successor test header is tracked from a zero baseline. No other source or test path changed. Each batch includes its companion files. The totals below count each file once.

| Scope | Paths | Functions | Total CCN | Peak CCN | Lines added / removed | Net |
| --- | --- | --- | --- | --- | --- | --- |
| Production | 69 | 406 to 415 | 2180 to 1797 | 54 to 30 | 1556 / 2420 | -864 |
| Tests | 65 to 66 | 635 to 671 | 3766 to 3679 | 122 to 53 | 1279 / 1352 | -73 |
| All | 134 to 135 | 1041 to 1086 | 5946 to 5476 | 122 to 53 | 2835 / 3772 | -937 |

Forty production files and 43 existing test files changed. Seven test writers were consolidated into one new header, later reused by six CPU fixtures and two integration tests. No existing files were removed or relocated. The root build manifest adds one test source line outside these counts. The firmware resource script and cross-process CMake runner were reviewed manually.

The remaining production maximum is the CPU debug operation dispatcher. Different register, memory and execution operations still require distinct dispatch contracts. The remaining test maximum is shared by the EGA dirty alignment matrix and VGA test entry point. The matrix independently exercises bank, scale, pitch, split and tail combinations. The entry point checks ordered mode transitions on the same live machine. These counts include compound assertions. The metrics do not establish performance changes or quantify coupling. Ownership and dependencies are described per batch. No XP mirror, C-VID template, shared runtime or shared test edits.
