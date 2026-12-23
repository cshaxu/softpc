# M9 T106 S63 Storage contracts

Accepted and closed through P9 (61ff3c96).

## M9 T106 S63 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S62 and admitted S63 for Storage. Only S63 is active. Owner authorized P2–P9, limited Lib unfreeze and affected consumers including contract changes. |
| Objective | Rebuild and verify file and medium contracts from actual consumers, including error ownership, matching tests and eight review dimensions. |
| Non-goals | No production or test changes in P1. No changes to peers, guest data, configuration or Linux support. |
| Reference Baseline | SoftPC ad4ff7f0, NXVM f0d01fdac and NTVDM64 286cff4621. Peer sources are read-only comparisons. |
| Candidate Proposal | Storage contracts and following order, retained below |
| Files And ABI Surface | Review src/lib/storage, test/lib/storage, Types, Base, manifests and external callers. P2–P9 include Storage implementation, paired providers and tests, registration, gates and required callers only. |
| Applicable Rules | Execution, documentation, architecture, coding and shared component ownership. |
| Verification | Recount tracked C/H, trace all public operations and private callers, check documentation, links and cleanup. Any implementation requires focused tests, independent shared package and full Lib-outward delivery. |
| Expected Markers | Three-repository consumer map, per-owner complexity, retained semantics, candidate costs and negative controls. |
| Asset Needs | Coordinator owns build/s63 and delivery run-* directories, 3 GiB, ten minutes per job, inspect after two minutes without progress. Disposable fixtures only. |
| Reporting Requirements | Report eight quality areas, limits, migration cost, deferred decisions and recommended implementation order. |
| Stop Conditions | No loss of sharing, failure, progress or lifetime contracts. No inferred release or undocumented ABI change. |
| Exit Criteria | Record review and owner decisions. Verify any adopted changes and hand off outstanding items before owner closure. |
| Original Owner Request | 没错，来，搞storage！准入新S63专门搞他，然后S64 解决kvm的所有问题，S65解决 emulator/ui，S66解决emulator/machine，S67解决emulator/session，S68解决 x86-ibmpc，S69解决 x86-debug，S70解决app-softpc。好，批准S63追加P2至P9，按照你的建议依次实施。采用多agent并行预研，从零设计Storage架构，允许调整接口契约及同步整改受影响的外层消费者。公共Lib仅限本次整改解冻，严格落实八项质量规范，特别注意架构和代码的统一对称性，清理防御性编程带来的冗余，性能优化先隔离实测，不降低有效测试覆盖。自行设定目标持续执行到全部完成，老规矩大五件套。 |
| Similar-Issue Sweep | Include both platform providers, file and medium lifetime, zero-length and short operations, test doubles and consumers outside Lib. |

## Storage contract review

## Owner sequence

After this Storage review the owner requested the following T106 order.
Numbers indicate planned order only. Each step needs its own admission.
Keep the separate Me boot candidate in the queue.

| Step | Scope |
| --- | --- |
| S64 | KVM Base, Console and Window together, including exchange, input, control, ACK, lifetime and presentation |
| S65 | Emulator UI, host selection and handover |
| S66 | Emulator Machine, guest contracts, executor and lifetime |
| S67 | Emulator Session, coordination of the two peers and product wiring at their boundary |
| S68 | x86-ibmpc |
| S69 | x86-debug |
| S70 | App SoftPC |

## P1 inventory

Working sources at SoftPC ad4ff7f0, NXVM f0d01fdac and NTVDM64 286cff4621.
Count C and H lines with splitlines, both providers included. As in S62,
count one per named definition plus if, for, while, case, logical AND/OR
and ternary after stripping comments and literals. Include conditional
source, exclude expansions. These are source counts, not branch coverage.

| Owner | Lines | Functions | CC | Peak |
| --- | ---: | ---: | ---: | ---: |
| file.c | 193 | 16 | 61 | 9 |
| medium.c | 318 | 18 | 103 | 12 |
| win32/file.c | 81 | 5 | 21 | 9 |
| linux/file.c | 44 | 4 | 13 | 6 |
| file.h, file_interface.h, medium_interface.h | 134 | 0 | 0 | 0 |
| Production | 770 | 43 | 198 | 12 |
| Tests including cleanup.h | 926 | 33 | 181 | 24 |

Count literal lib_storage_* calls outside the Storage tree and XP mirror
in production C/H. This is a source inventory, not a runtime frequency
or link claim. NTVDM64 has no corresponding calls. Reader and writer
triples below are open, transfer and close respectively.

| Operation | SoftPC | NXVM | Consumer evidence |
| --- | --- | --- | --- |
| read_owned | 1 | 10 | Configuration and resource loading |
| reader | 1/1/1 | 1/1/1 | SoftPC product/extensions.c snapshot stream and NXVM streaming |
| writer | 4/3/4 | 8/6/8 | Snapshots, debug output and device sinks |
| writer_write_some, writer_flush | 1/2 | 0/0 | Parallel keeps the unwritten suffix. Serial and parallel flush. |
| medium_open, destroy, byte_count | 5/9/5 | 8/18/6 | Machine, debug and removable or fixed media |
| create_overlay, create_zero_overlay, fill_at | 0/0/0 | 1/2/2 | x86-nxvm/machine/media/fdd.c and hdd.c |
| read_at, write_at, replace | 3/4/2 | 8/5/2 | SoftPC gfi_image.c and hdd_media.c exchange live leases |
| base_sha256 | 2 | 0 | media_snapshot.c verifies backing bytes and captures changed pages |

## Decisions and proposed work

1. Performance. Direct fill currently seeks per 512 bytes. For 1 MiB
   this is 2048 seeks. Try one seek followed by sequential writes and
   a single flush, including partial failure. Benchmark before adoption.
   Keep coalesced reads of absent overlay pages and the 64 KiB digest
   traversal with ordered changed-page visits. Do not assume a guest win.
2. Complexity. The only production caller of private file_byte_count is
   open_sized on a fresh binary stream. Seek end, tell, rewind to zero
   removes an initial tell. Only white-box tests impose arbitrary position
   restoration. Retain the >4 GiB double, failure at every remaining I/O,
   maximum size rejection, exactly one close, and first-error precedence.
3. Boundaries. Keep file and medium distinct. File owns streams and
   byte transfers. Medium owns bounds, locks via open mode, sparse pages
   and exchange. Base owns digest arithmetic and Types owns CRT names.
   Preserve typed readers and writers. A mode-tagged handle moves access
   errors to runtime. No evidence supports a shared virtual backend.
4. Simplicity. Both absolute seeks take validated unsigned medium offsets.
   Check representability on 64-bit hosts before narrowing the signed
   check. Keep overflow-safe subtraction, public invalid outputs, short
   write progress, lease alias rejection and active sharing constraints.
   Investigate clearing inaccessible tail bytes on partial last pages.
   Verify every reader and visitor clips before removing initialization.
5. Dependency direction. Keep media geometry, snapshot protocol, port
   buffering and policy with callers. No platform dependency from callers
   or references to peer trees in targets. No API removal based on one app.
6. Test ownership. The 489-line storage_file_writer_binary_smoke.c mixes
   stream modes, failure injection, locking, exchange, fill and sparse
   pages. Separate by file and medium with one fault-fixture owner.
   Keep storage_position, storage_read, storage_failure_output and
   storage_utf8 contracts, platform file tests and Linux lock controls.
   Check both standalone registration and outer tests. No duplicated mocks.
7. Execution. First qualify a narrow sizing change, then probe direct fill
   and sparse tails separately. Reuse existing fixtures and caches. Compare
   test assertions and failure paths before any test reorganization.
8. Regularity. Both providers implement open, writer_open, seek and tell.
   Windows needs UTF-16 conversion and handle ownership transfer. POSIX
   uses UTF-8 validation and advisory flock for medium opens. Keep explicit
   differences. Match role and naming, avoid extra adapters. No Linux build.

## Initial estimates superseded by the approved sequence

- P2 narrow the private sizing contract and repair position fixtures.
  Estimate 5–12 fewer production lines and 1–3 fewer CC.
- P3 isolate sequential direct fill and audit partial pages. Check
  nonzero offsets, empty and read-only requests, partial acceptance,
  seek and flush failures, changed-page byte counts, crossing boundaries
  and data preservation. Expect -5 to +5 lines and -2 to +2 CC.
- P4 separate file and medium tests, check paired providers, consumers,
  standalone package and full delivery. Expect flat production size.
  Measure test costs separately. Splitting a function can raise total CC.

These are design estimates. No timing experiment, code change or test
execution in P1. The proposed work does not substantiate a 50% reduction.

## P2 — Resource design at 50c38280

Owner approved P2 design, P3 public contracts, P4 file internals, P5 medium
semantics, P6 provider review, P7 measured fill candidate, P8 test ownership
and P9 independent qualification. Three parallel reviews cover file lifetime,
medium measurement and tests. Only SoftPC changes.

Keep the two opaque stream types. A tagged read/write object would trade
a compile-time error for a runtime branch. Reinterpreting a CRT stream as a
project object would hide ownership. Use the same owner-slot convention as
medium destruction. Closing consumes and clears even on error. A null slot
address remains an error. An empty slot has nothing to close. Keep partial
progress explicit for the parallel port. Keep lazy creation on first snapshot
output and preserve append-open followed by close for peer CMOS creation.

Order Storage reads as receiver, offset if any, byte count, destination.
The Lib vocabulary checker currently permits a trailing extent, so existing
buffer pairs were accepted by that gate. Prefer the stricter source rule in
this owner. Do not change external callback ABI. Peer import requires a
coordinated caller update. Work against actual owner paths, without a legacy
entry point. File owns seek and transfer. Medium owns base versus sparse
selection, lease transfer and write policy. Retain separate semantic tasks
without moving costs to Base. No runtime change in P2.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 193, integration: 19 } passed. Stage seconds {'configure': 1.591, 'build': 1.963, 'rebuild': 1.846, 'publish': 1.193, 'tests': 27.67}. SHA-256 269093560cfa36d3c1c10fa1a771dcfdad1257543792aa99ad5f2697e9571717.

## P3 — Order Storage read outputs and consume stream owner slots

Reader, writer and medium release through owner slots. Retain the null address error, accept empty owners and clear on failed close. Remove four outward guards and two manual clears. Read outputs follow extents. External callback ABI unchanged. Update x86-debug, SoftPC callers, injected signatures, tests and manifests. Production net -1 line, two new empty-slot branches replace four consumer conditions. Tests net +2, including failure followed by empty close and checking no duplicate release. No throughput claim. NXVM import must pass owner addresses to both closes and swap the last two read arguments in production and tests.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 193, integration: 19 } passed. Stage seconds {'configure': 2.328, 'build': 46.82, 'rebuild': 2.52, 'publish': 1.502, 'tests': 33.017}. SHA-256 08f7c2fe239c0f229cb30aa4782cb4b5c439af64398ba62b96c004608a230678.

## P4 — Size a freshly opened file without saving its initial position

Inline the only private sizing operation into open_sized. Remove one tell, one private function and its declaration. File production -11 lines. Three seek/tell failure positions retain output sentinel checks. A 4 GiB + 7 size must exceed 23 before narrowing. Both platform tests verify absolute offset and end directly. Caller retains closing duty even on a failed limit. The two typed shells each release their own allocation, sharing CRT close. Avoid a generic allocator callback, casting owner slots or assuming an embedded file owns heap storage. No guest speed claim.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 193, integration: 19 } passed. Stage seconds {'configure': 1.557, 'build': 6.682, 'rebuild': 1.93, 'publish': 1.273, 'tests': 28.788}. SHA-256 3b501caa6f9e96cfa7486bef4c796164dad31678661176a7589732a489904fda.

## P5 — Share medium write dispatch and define empty I/O semantics

In-range empty writes now match empty fills in all modes, including read-only and Direct, with zero writes and zero flushes. Out-of-range and null nonempty writes still fail. One dispatcher checks range, mode and overlay selection. Keep the historical flush distinction for a single transfer versus partially completed batches. Remove clearing of unreachable tail padding. Reads are range checked, the base digest clips a final partial page, and no caller can access a raw page outside the private owner. Retain seven-byte visitor, last-byte, short-write, readonly and interrupted allocation controls. Align private medium names, use count before destination. Production +5 net lines, medium decisions -2, CC unchanged at 103 including the two newly separated responsibilities.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 193, integration: 19 } passed. Stage seconds {'configure': 2.031, 'build': 35.672, 'rebuild': 2.279, 'publish': 1.474, 'tests': 28.451}. SHA-256 ffb1dac91e5ef810d22c5cdcaf6c8366dfab06290c028060fa77b336804e39d8.

## P6 — Align Storage platform contracts and simplify path conversion

Name both open destinations out_file in the shared private contract and both providers. Open modes retain Win32 share flags and Linux per-description advisory locks. UTF-8 conversion returns a positive signed 32-bit WCHAR count including NUL or zero on failure. Even INT32_MAX times two fits 32-bit size_t. Drop the unreachable overflow check and a private output store never observed on failure. Both callers return before reading wide on error. Keep conversion, allocation, descriptor and stream failure controls. Seven production lines and one decision removed. Linux source review and existing simulated checks only, no new Linux implementation or native build.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 193, integration: 19 } passed. Stage seconds {'configure': 2.197, 'build': 6.973, 'rebuild': 2.06, 'publish': 1.302, 'tests': 29.129}. SHA-256 e4ff84caab0c2f449b22fccf0d9c5c468bc4eea86aec8bdf817439a91acda0cf.

## P7 — Seek once per direct fill and guard transfer counts

Isolated i686 Release real Win32 files, warmup, QPC, four AB/BA pairs per size. Offset 3, reopen, verify size, contents and untouched three and four byte sentinels. First study against 50c38280 showed 43.252 to 7.116 ms for 500 fills of 9216 bytes. Repeated on P6 with the exact adopted medium.c. Median [range] milliseconds by bytes and repetitions.

| Bytes x repetitions | Before | After |
| --- | --- | --- |
| 512 x 4000 | 26.734 [25.270,28.437] | 26.602 [24.319,29.407] |
| 9216 x 500 | 60.820 [54.582,64.197] | 9.880 [9.307,12.028] |
| 1048576 x 10 | 134.597 [122.777,160.103] | 16.880 [15.148,17.631] |
| 1048577 x 10 | 125.386 [109.695,135.947] | 16.645 [14.971,18.461] |

One seek followed by sequential writes, flush once including seek failure. Preserve the first error. New counted tests cover a 2049-chunk fill and failed seek with no write. Net -4 production lines, +16 test lines. No single-sector benefit established. Only NXVM format consumers were found, so no SoftPC guest improvement inferred.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 193, integration: 19 } passed. Stage seconds {'configure': 1.718, 'build': 6.939, 'rebuild': 2.258, 'publish': 1.498, 'tests': 30.262}. SHA-256 42ed604763300231522bbb802014f59c49565d4804a7026a0a72795ab5182116.

## P8 — Separate file and medium cases with private Storage fault injection

Two separately registered executables own stream and medium cases. One local fault header, distinct temporary media, no outward fixture access. The boundary selftest admits both sibling cases and rejects an include from Base. Against P7 the isolated split retained 236 assertions including an equivalent four-byte sizeof expression and added four fixture checks. Both standalone executables passed before registration. Largest test function now 18 decisions including the function base versus P1 peak 24. Each process initializes its own data. No production changes or timing claim.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 194, integration: 19 } passed. Stage seconds {'configure': 2.135, 'build': 4.348, 'rebuild': 2.381, 'publish': 1.571, 'tests': 28.04}. SHA-256 0d8f683d6e6064dbd0b1fa2908ae76479d331ce2ea53c2c0ae6fbc7d06e66bd7.

## P9 — Remove redundant absolute seek validation and qualify shared Storage

Final sweep removed the private signed absolute-seek wrapper. All three production calls are inside Medium and use a bounded nonnegative offset. File-backed lengths originate in a nonnegative signed 64-bit tell before the size limit. Memory-only overlays never seek. Keep the actual platform error and injected seek failure. No peer, mirror, template, guest, snapshot format or INI changes.

Eight-area review against 50c38280, C/H via git diff --numstat --no-renames with separate src and test roots.

1. Performance. P7 has two real-file studies and the final permanent call-count oracle. No single-sector or guest speed claim. Removing an unreachable check does not change the number of I/O operations.
2. Complexity. Storage 43 functions and 198 CC to 43 and 194, maximum 12 unchanged. Tests 33 and 181 to 38 and 187, peak 24 to 18. Added five functions and one net decision in tests. Counts include platform sources and exclude expansions.
3. Boundaries. Seven production files retained. Storage tests 9 to 11, split file and medium with one private fault fixture. Separate read coalescing, size, UTF-8, invalid output and platform checks stay with their owners.
4. Simplicity. Storage 770 to 747 lines (+125/-148). Across 13 changed production paths +136/-166. Storage tests 926 to 998 lines. Across 13 changed test paths including both rename endpoints +596/-524. No claim of halving. Retain two typed stream shells to avoid void pointer aliasing and adding mode tags or a generic open callback.
5. Dependencies. Only Types and Base below Storage. No new public operations. Rebuild affected consumers together. NTVDM64 has no direct production calls. NXVM must update MyNES reads and close sites, PC110, OB300, RunOS VHD, firmware, HDD/FDD, debug and test consumers on import. No external runtime dependency.
6. Coverage. Copied only the eight shared directories to an empty tree. Fresh Release Ninja build and 126/126 passed. After final seek cleanup, synchronized inputs, compared files byte-for-byte and passed 122 unit and 4 integration again in 9.78 s. No native Linux qualification.
7. Efficiency. Stable cached trees, eight-slot testing, isolated peer reviews. P3 and P5 touched public headers and cost 46.82 and 35.672 seconds in first builds. Keep full validation, group related contract changes together on future reviews.
8. Symmetry. Paired open outputs, owner slots, read order and private fixture controls. Compiler probe with warnings as errors accepted current signatures and rejected each of four old call shapes individually. Preserve only platform-specific locking, encoding and resource conversion at native boundaries. P1 estimates were superseded by the expanded scope.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 194, integration: 19 } passed. Stage seconds {'configure': 1.603, 'build': 7.357, 'rebuild': 2.189, 'publish': 1.361, 'tests': 29.268}. SHA-256 2939438a7a6bd4c4f872e3eb81d768954942b2cd6c559caa3890aa053b024933.
