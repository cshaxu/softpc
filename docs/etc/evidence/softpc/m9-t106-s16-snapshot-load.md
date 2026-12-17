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
The broader [audit](../../../history/M9-T106-S17-reuse-proposal.md) is queued.

## P3 — digest ownership

Base exposes incremental SHA-256. Windows uses CNG with private bcrypt linkage, Linux uses the portable C transform moved out of Compat. Storage feeds one backing-file scan to Base and optionally visits changed pages, omitting allocated pages equal to the base. The archive still owns page serialization. Neither API references an application. Empty input, split abc, a million a bytes and cancellation passed on both implementations under host GCC. The portable leaf was tested separately on Windows, not on a Linux runtime. Eight targeted checks passed including the two-read 65543-byte backing file and existing archive digest and page comparisons. With two validation passes still present, real paused loads took 4.135713 and 4.192738 s for ME and 1.962871 s for 95.

## P4 — verified attachment transfer

Before this change the new digest-count assertion failed against P3.
Afterwards each of the nine saved/live combinations passes for A and C.
Two drives require two digests across prepare and restore for shareable
pairs, four for same-path pairs with an exclusive side. An unoccupied
direct target can be retained too. A live overlay contributes only its
backing data to preflight. Restore opens and verifies again only after a
conflicting live attachment has been retired. The test for disappearance
now removes the deferred path after releasing the exclusive handle.
A second-slot mismatch releases the first verified replacement.
The suite also covers repeated preparation, refusal to restore twice,
swapped direct paths and replacement of later overlay writes.

### Candidate review against P1

- Components and dependencies. Storage already links Base. Only Base's
  Windows leaf uses Types' CNG vocabulary and private bcrypt link.
  Compat owns archive pages, no platform hashing or app dependency in
  shared code. No mirror, template, wire or user configuration changes.
- Simplicity. Changed production C and headers +294/-184 (Compat
  +71/-184, shared +223 including both platforms). Test C +129/-31.
  The archive keeps its one transaction guard for empty archives. Each
  non-null replacement pointer owns its handle until install consumes it.
  Disposal and failure use the same cleanup. No identity cache.
- Complexity estimate counts one per function plus if, for, while,
  case, logical AND/OR and ternary in changed C files, ignoring comments
  and strings. Compat 138 to 114, peak 16 in archive serialization.
  Storage 85 to 106, peak 11 to 12 for streaming, page visitation and
  failure handling. Windows Base adds 11, Linux adds 17, peak 4 each.
  Windows production total 223 to 231, both leaves counted 248, peak
  unchanged. Tests 49 to 62, peak 11. The new decisions support
  independent consumers and ownership, without a second install path.
- Tests. Base vectors and Storage read counts also passed in an isolated
  Windows x64 test/lib CMake build with no product targets. The x86
  Compat fixture verifies the actual digest call count and archive
  handoff. The first production compile caught C99 loop declarations
  accepted by the fixture. Moved both declarations outside the loops
  and rebuilt the production target. Use both targets for future checks.

- Performance. Same P1 outer timer and fixture, fresh processes,
  alternating ME and 95 three times, OS cache left in place. ME
  1743.274, 1825.787, 1802.006 ms (median 1802.006, range 82.513).
  95 864.516, 880.070, 912.298 ms (median 880.070, range 47.782).
  Relative to the P1 ME outer median and 95 instrumented median,
  about 90% and 91% lower load latency respectively. The 95 baseline
  includes stage timing overhead. All six reached paused with a frame,
  48 and 16 MiB respectively. Archive, disk and INI sizes and mtimes
  remained unchanged. No claims about guest execution or save speed.
- Execution. Reused the cached x86 object graph, linking the disposable
  outer timer to actual objects. Separated the read-count test and the
  duplicate-scan control from elapsed measurement. Ran the standalone
  package check during linking and kept it out of the timed samples.
  Two cached builds refreshed the timestamp and the previous release
  failed the stale timestamp control as required.


### Qualification inventory

Freeze at the candidate's 223 registered x86 CTest names. Each must
appear passed by name in the union of the 215 background cases and
eight serial desktop/native audio cases. Each failure requires correction
and recheck. Compare the resulting set with CTest JSON inventory.
Separate controls are the two standalone shared cases, real archive
loads, two build timestamps, stale executable rejection and two matching
publication hashes.


All 223 names passed with none missing. Background 215 in 317.07 s,
serial 8 in 18.48 s. Labels comprise 188 unit, 16 integration and
19 checks. Both assets/binary and O:/assets/softpc-win95 received
softpc32.exe with compiler timestamp Dec 17 2026 08:07:29 and SHA-256
3b8bb8967217c00f0bf34557738ac307c36303262f7f234a28fac7a466409005.
