# T106 S23 guest throughput review

Baseline 7eed3f51. The final package combines P1 and P4. P5 records
the digest experiment and ships the same tested binary. No changes
to the user's configuration, snapshots or disks.

## Seven review areas

1. Performance. [DWORD](m9-t106-s23-dword.md) reduced the sum of
   timed Me intervals by 9.37% on the shipping CPU profile. The 95
   difference was weak. [Addressing](m9-t106-s23-address.md) gave
   mixed results and [EIP](m9-t106-s23-eip.md) lost all six pairs.
   Reject both. [x87](m9-t106-s23-x87.md) after P1 cut the Me work
   interval by 10.56% in the combined series. The isolated gain
   varied with affinity. No audio throughput inference. These figures
   measure different intervals and cannot be added. Defer larger
   [digest batches](m9-t106-s23-digest.md).
2. Complexity. Count one per function plus decisions and logical
   terms. DWORD 2 to 7 across the two accessors and one local predicate.
   Overflow checks remain 7 and 9. Total 18 to 23, maximum 9.
   Keep one eligibility predicate to prevent divergent write checks.
3. File boundaries. Three existing production files and two owner
   fixtures. No new module. RAM eligibility stays in SAS and exception
   reads use the existing Compat binding.
4. Size. Git production +35/-12, tests +11/-0. No extra persistent
   state, translation cache or fallback implementation. Retain the
   original word paths for device, extent and page boundaries.
5. Dependencies. Existing CCPU to host binding only. No public API,
   external project or shared component change.
6. Coverage. CPU profile covers the partial last page. Host environment
   covers mixed flags and unchanged rounding. Private comparisons
   checked both processor models. Timings from mismatched snapshots
   were excluded. One baseline 95 Shell timeout required a new overlay.
7. Execution. Parallel preparation allowed independent controls but
   competing loads and link order affected timings. Match archive
   order, fix affinity and reserve serial runs for close decisions.
   Schedule long gate self-tests separately under contention.

## Fixed XP audit

Audit-MirrorDiff against a2f6d7c93aa4f11efc51147566d5961c59a8ef89
selected 479 paths, 82 different. Raw U0 636 to 646, U3 450 to 459,
+2480/-2481 to +2505/-2487. The same six disconnected deletions
account for 967 excluded lines. Effective 630 to 640 sites,
+2480/-1514 to +2505/-1520, 3994 to 4025 lines. Only ccpusas4.c
(15 to 18, +62/-35 to +79/-35) and fpu.c (1 to 8, +2/-1 to +10/-7)
changed. The mirror manifest and diagnostic mapping checks passed.

## Release

Two full cached GCC x86 Release builds. Timestamp negative control
and seven targeted tests passed. Background 212/215 in 271.83 s.
lib.test-boundaries-selftest, lib.test-types-boundary-selftest and
x86-debug.corpus-negative timed out under parallel load. Serial
rerun passed in 20.92, 16.59 and 11.92 s under unchanged limits.
Desktop and native audio passed 8/8 in 17.29 s. Reconciled all 223
names once each across passing results, 188 unit, 19 checks and 16
integration. Published softpc32.exe to assets/binary and the Win95
installation. Both match the [P4 digest](m9-t106-s23-x87.md#delivery)
and Dec 17 2026 11:41:54 stamp. Both INI hashes are unchanged.
