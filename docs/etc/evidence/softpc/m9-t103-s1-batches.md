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
