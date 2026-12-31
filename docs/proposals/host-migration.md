# Host migration

Owner delegated sequential S39 through S45 with coordinated rule changes. Keep the executable and module together for qualification. See [S38](../history/M9-T107-S38-host-probe.md).

| Step | Scope and acceptance |
| --- | --- |
| S38 | Build a disposable x86 pair from pinned local inputs. Check loader failures, actual imports, firmware bytes, POST and guest progress. |
| S39 | Rename the application package to dll-softpc with source, tests, symbols and gates together. Require identical XP and template trees. |
| S40 | Import the host sources, ABI, service binding and host tests. Prove independent local build without peer paths. |
| S41 | Consume the host request, common controls and softpc section. Preserve monitor, snapshot hardware and media behavior. |
| S42 | Bind shared A services through nxvm32.exe. Verify PE width, query export, maps, DLL firmware and negative loader cases. |
| S43 | Adapt test packaging and isolated environments for the host and module. Preserve L0 and all L1/L2 obligations. |
| S44 | Publish both files together with rollback and verification at both destinations. Agree on configuration migration before changing any user file. |
| S45 | Run full delivery and Windows 3.1, 95 and Me regression. Review eight areas and frozen hashes before owner acceptance. |

## Migration ledger

[S39 outcome](../history/M9-T107-S39-package-identity.md)

[S40 outcome](../history/M9-T107-S40-host-import.md)

[S41 outcome](../history/M9-T107-S41-backend-request.md)

[S42 outcome](../history/M9-T107-S42-service-binding.md)

[S43 outcome](../history/M9-T107-S43-host-tests.md)

[S44 outcome](../history/M9-T107-S44-pair-publication.md)

## S45 qualification

Run run-29703-12764 from Lib on the final candidate. All 261 passed. L0 143 in 8.53 s parallel with checks 22 in 15.23 s. L1 74 and L2 22 together in 34.18 s including Windows 3.1, desktop, native audio and the loader. Shared packages in isolation passed 146/146 including the three checks delegated in embedded mode. Earlier failures caught CRLF in a generated package fixture, a redundant CRT include and the loader workspace suffix. Fixed all three without changing imported tests.

Both release directories matched by SHA-256. Host 6ac09c05205c7cee60f6b23b5d34fc64c40cfbfadd0219b48dcee3aed8ae9714 and backend 9a5819468474acaad72dddef3ed0f9633ce221d41e06d562e9860411f4bb768c. Converted both INIs before qualification, retained separate overlay paths and 16/48 MiB settings, retired the identified old executable and INI after verification. Isolated copies of the final pair with the external INI loaded snapshot.95 and snapshot.me. Both resumed, showed changing 640x480 client pixels over 1.3 s (95 b97009d8 to 7652ae38, Me b324b158 to 2060308c), paused via monitor, stopped and exited with code zero. This checks guest progress, not every device or subjective audio quality.

### Eight checks

- Performance. Verified live guest progress. No throughput claim. No additional guest execution loop or polling.
- Complexity. Local product C/H 342 to 307 lines. C functions 17 to 15. Lexical CC estimate (one per function plus if, for, while, case, logical operators and ternary) 68 to 59, peak 18 to 15.
- Composition. Host owns common options and loading. Backend owns machine, ROM and product settings.
- Simplicity. Removed standalone parser and duplicate banner. No legacy entry or configuration fallback.
- Dependencies. Ten shared directory trees and imported host, tests, ABI headers and CMake binding match NXVM 48aafd0e55 by Git object. No external build inputs. XP tree unchanged at 7be1817ef2862ccaf43350bdc15193f419fb98df. Templates unchanged.
- Correspondence. Host config and loader fixtures follow host ownership. Backend tests retain machine, monitor and package coverage. Negative checks reject host access to machine internals and reverse imports.
- Efficiency. Cached passes 3.64 and 3.21 s, publication 2.03 s, tests 49.47 s, technical wall 67.16 s. Combined handoff for the coupled replacement.
- Consistency. Matching source and test roots, owner prefixes and release checks at both destinations. Only the host displays its build stamp.

## S45 P2 public unit I/O

Owner admitted a follow-up at 237fe0be. The existing four-slot run produced 986 file creations per warm pass twice. Of these 969 were verifier and consumer work, 14 were native tests and three were CTest bookkeeping. Zero net new paths does not mean zero writes.

Classify each operation by the contract under test. Supply non-filesystem unit data in memory. Keep actual path, locking, stream and import checks where necessary, eliminating duplicate setup. Owner withdrew the RAM disk requirement. Keep existing scratch locations. Keep production and guest media unchanged. Verify equivalent membership, failure cases and actual write locations, then review all eight quality areas before acceptance.

The four independent consumer checks now configure minimal targets against the
repository sources in place. Only their drivers, generated build descriptions
and outputs live under the test build tree. Ninja records identify actual project
dependencies, with separate checks for the assembler and Linear. Hotkey header
probes and link maps remain independent. This checks real compiler and linker
inputs, not whether a physically incomplete checkout configures. Missing input
authorization and an explicitly forbidden Linear header both failed as expected.

S45 P2 verification on Windows with four public slots

- Full test run passed 217 units, 22 integration cases and 22 global checks in
  65.46 s including preparation. After tightening the two debug leaf checks,
  all 143 public cases passed again, including after removing the old copies.
- ReadDirectoryChangesW creation events in two clean warm observations dropped
  from 986 to 374 per run, directories from 148 to 62. Both runs removed 374
  files, with no net paths added. Times were 10.67 and 9.68 s against 10.62 and
  9.82 s previously. This measures directory events, not physical disk traffic.
- The 97 native cases created 11 files excluding CTest, down from 14. Storage
  read batching uses memory and failed lock probes no longer open real streams.
  Real stream, path, snapshot, layout mutation and configure tests retain disk
  access. In-memory ownership cases call the same rules as the file scanner.
- No product or ABI changes. Shared test support owns dependency inspection,
  each consumer declares its own providers. Test-only complexity increases
  for dependency inspection and bounded memory reads. Existing suite membership,
  owner boundaries and four-slot scheduling remain intact.

## S45 P3 public test filesystem review

Compare the same 143 public tests against P2 with four slots. Cover Types
layout, registration, KVM and Emulator scanners, both product consumers and
Storage. Pass only with the original cases and diagnostics, actual build
and file contracts, no production edits and complete repository delivery.
Track file creation separately from process-tree I/O and wall time.

### P3 delivery evidence

Baseline f0b3ee94, Windows x86 cached tree, four CTest slots. All four
measured runs passed the same 143 registered names. Windows directory
notifications count creation events, including files removed during the run.
Job object counters cover CTest and its children, including pipes and
cached access. They do not measure physical disk transfers.

| Per run | Before 1 | Before 2 | Final 1 | Final 2 |
| --- | ---: | ---: | ---: | ---: |
| File creations | 374 | 374 | 157 | 157 |
| Directory creations | 62 | 62 | 46 | 46 |
| Read operations | 44475 | 44758 | 36218 | 36426 |
| Write operations | 6129 | 6129 | 5377 | 5377 |
| Bytes read | 98017615 | 98031538 | 91619241 | 91623395 |
| Bytes written | 4231518 | 4231515 | 3301259 | 3301260 |
| Seconds | 11.60 | 11.20 | 9.48 | 9.12 |

- Performance and execution efficiency. Mean 11.40 to 9.30 seconds. First
  final run retired six obsolete KVM placeholders. The next created and
  deleted 157 files with zero net paths. No RAM disk or test result cache.
- Complexity and simplicity. Across the two changed C drivers, 11 functions,
  total 97 and peak 18 in medium fill unchanged, counting one per function
  plus branches, loops, cases, ternaries and short-circuit operators. The
  changed CMake scripts have 145 to 151 conditional and loop statements,
  including embedded scripts. Types peaks at 43 versus 38 for the file,
  including explicit missing-provider setup. This is a script count, not
  per-function CC. Git test delta across 19 files is +268/-327, production zero.
- Ownership and dependencies. Types checks use the production parsers, real
  signatures and empty filenames for missing-pair tests. Registration applies
  each label set to a real child and tests parent mutations. Both product
  consumers require the final illegal edge to fail configuration at the
  expected diagnostic. Real links still build. KVM and Emulator use the same
  in-memory ownership rules, retaining real cycle, directory, manifest and
  multi-file probes. No production or peer input changed.
- Correspondence and symmetry. Twelve scripts passed with fresh work roots.
  Registration and both product configurations also generated successfully
  with their last forbidden link replaced by a legal link in isolated checks.
  A prior forbidden-edge test failed when its injection was neutralized.
  The Storage boundary rejected a platform call in the first candidate.
  Reused the ordinary binary path instead. Five stale bytes test truncation
  by a four-byte write and EOF. The medium test reads larger blocks while
  still checking every byte and all write, flush and failure counts.
- Remaining cost. The 97 native cases create ten stream/path files plus
  three CTest files. The other 144 creations are verifier and tool fixtures,
  including real negative source trees for frozen scanners without an
  in-memory entry, layout failures and compiler/configure artifacts. The
  earlier estimate of fewer than 100 was not attained. No assertion was
  removed to reach a file count.
- Full delivery run 9403-24644. Cached builds 3.063 and 2.827 s, dual release
  2.098 s, public 10.169 s concurrent with global checks 12.631 s, App
  32.768 s. Technical wall time 59.888 s. Passed 217 units, 22 integrations
  including seven desktop and three native audio, and 22 checks. Both INIs
  unchanged. EXE SHA-256 62CCE57802523667E16A2CF6E1881B046226FCB4FACE103B942375E0267B931A
  and DLL SHA-256 9213A9525693EAA686B6B2E843B4889D5401B12774B3C4FABFC1A144337294FF
  matched both destinations.

## S45 P4 verifier review

Freeze the ee99e7a2 inventory. Measure manifest input, independent consumer
fingerprints, shared scanners, global checks, C-VID probes and delivery
hashes, then check the final candidate. Keep independent processes and
time-separated rechecks. Require equivalent valid and invalid cases, raw
template identity and a full repository delivery. Retain the original where
a candidate offers no net benefit. No product changes or persistent cache.

### P4 delivery evidence

1. The ten manifests cover 240 production-tree and 182 test-tree entries.
   Content reads fell from 844 to 422. Check byte length against file size
   and reject CR before hashing the string. The old checker accepted CRLF
   with an updated file hash. The permanent negative case rejects it.
   Isolated checks included LF, empty, semicolon, CR, NUL and changed bytes.
2. Four consumer probes had 471 input paths, 256 distinct across processes.
   Deduplication within each probe saves two Hotkey reads (2,102 bytes).
   Retain independent tool and source checks. Restoring timestamps after
   changing provider or tool bytes still invalidated the isolated probe.
3. Emulator, IBMPC Product and x86-debug reuse complete recursive listings.
   KVM's narrower list cannot substitute for portable tree discovery.
   Ten manifests plus three scanners interleaved on identical inputs took
   1.835/1.610/1.963 s before and 1.592/1.565/1.529 s after.
4. Retain the standalone boundary scan. Combining reads and enumeration
   took 2.678–3.002 s vs 2.584–2.615 s. Reusing include text also failed
   to improve consistently. Inactive source coverage, compiler resolution
   and document/configuration checks differ in scope.
5. Link 34 read-only C-VID templates in the fixture. Copy all three
   modified inputs, renderer and rule. Template copy bytes fell from
   6,123,713 to 355,911. Isolated seconds were 8.443/8.990/9.168 before
   and 7.744/8.305/8.876 after. Normal and forced EXDEV paths passed.
   All 74 source hashes, mtimes and link counts matched after cleanup.
   Output digests, no-op timestamps, regeneration, mutation, restoration,
   renderer failures, unresolved macros and local storage checks remain.
6. Delivery had 1,193 unique inputs in 1,193 paths. Removing existence
   probes took 192 vs 182 ms median over five runs. Retain current checks
   including rollback and drift detection across review, commit and push.
7. Same 143 L0 tests at four slots, ee99e7a2 vs candidate. Warm seconds
   8.46/7.93 vs 10.21/8.70/8.91 (first invalidation run 20.10 excluded).
   Mean job reads 36,224 to 34,858 and 91.63 to 88.80 MB. Writes 5,377
   to 5,381 and 3,301,260 to about 3,301,514 bytes. Job counters include
   pipes and cached I/O. Directory observation counted 157 creates and
   157 deletes on both sides. No physical disk or overall speedup claim.

Full run-13067-25732 took 61.26 s before Git. Cached builds 3.360/3.245 s,
dual publish 2.027 s with INIs unchanged. Tests 45.651 s including concurrent
L0 143 in 11.072 s and gates 22 in 13.136 s, then App 96 in 32.455 s.
All 217 unit, 22 integration and 22 gates passed including desktop 7 and
native audio 3. Both locations matched nxvm32.exe
F29DD9CF607A42A492530E339F7AC7D6AB1102D99A825EC78E6669D9123D5F9D
and softpc32.dll
A05D2012A41B7ED3250CD7646A5A72A90856CEB793E398D2A74797B4ABD116AC.

Quality review covers the timings above, unchanged product CC, checker
branch proxy 221 to 226 (file peak 33), unchanged component boundaries,
18 script/manifest files +81/-37, no new dependency or persistent cache,
matching source/test checks, isolated rejection of slower candidates and
consistent manifest rules. No product C/H, ABI or XP template change.
