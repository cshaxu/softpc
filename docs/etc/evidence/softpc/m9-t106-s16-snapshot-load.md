# T106 S16 P1 snapshot load latency

Baseline 0ff23afa. Disposable x86 Release probe linked the snapshot
transaction fixture with the existing VM driver, original machine
objects and host audio substitutes. A fresh process opened each real
archive in O:/assets/softpc-win95 with the Product storage reader,
called emulator_machine_write_state, closed the reader and checked
PAUSED. A published frame was available after each successful load.
Timing uses QueryPerformanceCounter from reader open through close.
This excludes startup, monitor interaction, presentation and guest
resume. File cache was not flushed. No release binary was changed.

## Samples in milliseconds

| Input and variant | Load times | Median |
| --- | --- | ---: |
| ME unchanged objects, outer timer only | 17994.375, 17226.725, 18965.079 | 17994.375 |
| ME stage timers | 17777.814, 15858.631, 17107.955 | 17107.955 |
| 95 stage timers | 10115.794, 9082.061, 9789.119 | 9789.119 |
| ME Windows CNG SHA-256, two passes | 5232.604, 5091.230, 5055.547 | 5091.230 |
| ME CNG and contiguous base reads, two passes | 3854.964, 3820.931, 3842.951 | 3842.951 |
| 95 same two-pass control | 1854.497, 1886.212 | 1870.355 |
| ME CNG and overlay handoff, paged reads | 3853.687, 3121.408 | 3487.548 |
| ME CNG, contiguous reads and overlay handoff | 2292.482, 1954.425, 1858.006 | 1954.425 |
| 95 same one-pass control | 1028.194 | 1028.194 |

Loads were interleaved within each experiment. One follow-up invocation
looked for the stock executable in the wrong probe directory. Retried
with the original executable. No failed invocation was timed as a load.

## Attribution

The ME archive has 52,310,480 bytes, 48 MiB RAM and 73 overlay pages.
Its 1 GiB base is hashed twice, even when cached. The 95 archive has
18,977,907 bytes, 16 MiB RAM, 129 pages and a 504 MiB base. Both
were opened in overlay mode. The two scans took 95.29%, 99.63% and
99.66% of the ME stage runs. Independent ME medians were 28.63 ms
decode, 14938.87 ms SHA-256, 1997.88 ms storage reads, 16.83 ms
CPU and device apply, and 0.66 ms to copy the published frame after
load. The second scan is nested in reset. Do not add it twice.

Machine driver staging decodes the stream and calls media_prepare_slot.
Verification protects live attachments before reset. Preparation closes
its verifier. During reset mount_media calls softpc_media_archive_restore.
It detaches, reopens the saved path and verifies the replacement because
identity can change in the gap. Both use scan_base with 64 KiB blocks.
The first read takes 16384 base requests. The replacement overlay has
no dirty pages yet but lib_storage_medium_read_at splits each block into
16 separate 4 KiB seeks and reads, 262144 in all. Only then are the
saved pages applied. Capture shares the digest code and compares effective
pages separately. Capture was not benchmarked.

## Candidate boundaries

The lowest-risk experiment replaced only the private SHA-256 engine
with Windows CNG, preserving both checks and existing digests. It cut
the measured stage median by 70%. Consider this first. Consolidating
consecutive clean pages in Lib requires separate shared-component
authorization and mixed dirty-page regression tests.

The fastest probe retained the very same newly opened overlay through
verification and install. It removed the second scan without trusting
a path or timestamp. A disposable copy with one digest bit changed
was rejected before reset. A scratch Windows file opened with the
same read sharing denied write and delete opens until release.
The harness did not modify any user file. Its input inventory check
compared sizes and modification times, not full file hashes.

This last experiment only supports fresh overlays. Do not just drop
the second check. Review lease disposal, failed preparation, current
exclusive attachments, swapped direct disks and the existing replacement
disappearance test before adopting any handoff. Keep existing preflight
failure behavior, digest format and direct-mode semantics. No archive,
production, mirror or shared component edits or guest benchmark are
part of this investigation.

## P2 contiguous storage reads and API review

The owner approved contiguous reads and lease handoff after investigation.
Read-only NXVM audit at a54a874ee covered all eight app directories.
MyOB300 identifies a card buffer and MyRaidenII validates ROM buffers
with SHA-256. MyPC110 has a provenance comment, MyNES uses a distinct
64-bit identity and the other apps have no SHA-256 runtime consumer.
SoftPC needs incremental hashing during its existing scan. A file-only
API would not serve both. Prefer Base owning incremental bytes with
one digest size and one release path, no storage dependency, file method,
or extra one-shot convenience layer. NXVM remains unchanged.

Storage now extends the current clean run only while there are requested
bytes and no dirty page. Dirty pages, direct and read-only media keep
their old paths. No read-ahead, cache, new API or lifetime state.
The new owner test failed on the old count assertion. It now measures one
base read per 64 KiB instead of 16, and two for an unaligned range around
two adjacent dirty pages ending at a partial final page. Bytes and the
preceding sentinel matched. The range bounds the addition and next index.
Other storage writes still require per-page materialization.

Full cached build and 14 focused checks passed. Production +5 lines,
one loop, one short-circuit condition and one conditional expression
(+3 lexical decisions). Unit C +38 lines and one registration.
Single actual-object samples with both original SHA scans measured ME
18844.414 ms and 95 9310.041 ms to paused with a frame. The ME sample
overlapped build activity. No end-to-end speed claim for this layer alone.
The broader [audit](../../../proposals/m9-resource-reuse.md) is queued.

## P3 — digest ownership

Base exposes incremental SHA-256. Windows uses CNG with private bcrypt linkage, Linux uses the portable C transform moved out of Compat. Storage feeds one backing-file scan to Base and optionally visits changed pages, omitting allocated pages equal to the base. The archive still owns page serialization. Neither API references an application. Empty input, split abc, a million a bytes and cancellation passed on both implementations under host GCC. The portable leaf was tested separately on Windows, not on a Linux runtime. Eight targeted checks passed including the two-read 65543-byte backing file and existing archive digest and page comparisons. With two validation passes still present, real paused loads took 4.135713 and 4.192738 s for ME and 1.962871 s for 95.
