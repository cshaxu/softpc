# Lib architecture selftest cost

## S34 scope and convergence ledger

Freeze the ca831d44 Lib layout selftest and its production rule paths.
P1 measures the serial baseline. P2 bounds native fixture lifetime.
P3 retains the independent nine by nine include and link matrix. P4
matches each individual assertion to a production rule or end-to-end
fixture. P5 shares source collection per scan. P6 preserves platform
provider selection, missing-file, signature and forwarding probes.
P7 reviews structure and wiring. P8 qualifies the shared import and
full repository. Complete only after every original diagnostic, positive
case and independent process exit has a verified receiver, no scheduling
or runtime changes, and five serial hot samples. Compare with the 3 s
target and 2 s stretch. No downstream repository participates.

## Serial experiments

Windows x86 Release, Kitware 4.4.1. Each selftest sample starts a fresh
CMake process. Counts use separate JSON command traces without expansion
and exclude the child process. Rows count CMake invocations, not kernel
I/O. Lines cover the selftest and all src/lib top-level CMake scripts.

| Phase | Lines | Seconds | Layout helper | Recursive globs | Reads | Writes / removals | Copies | C token calls | Header graphs |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| P1 original | 1320 | 15.02, 13.68 | 337 | 675 | 2635 | 334 / 223 | 15 | 3104 | 329 |
| P2 fixture | 1321 | 6.64 | 337 | 675 | 1528 | 334 / 223 | 15 | 1552 | 329 |
| P3 matrix | 1323 | 7.28 | 175 | 513 | 1212 | 172 / 61 | 15 | 1552 | 175 |
| P4 source checks | 1309 | 1.96 | 81 | 235 | 452 | 81 / 37 | 16 | 587 | 82 |
| P5 collection | 1304 | 1.78 | 81 | 165 | 452 | 81 / 37 | 16 | 587 | 82 |
| P6 providers | 1308 | 1.58 | 81 | 165 | 287 | 81 / 37 | 16 | 422 | 82 |
| P7 review | 1308 | 1.64 | 81 | 165 | 287 | 81 / 37 | 16 | 422 | 82 |

P1 helper calls comprised 175 full layout and 162 component scans.
Writes include creation and overwrite. Removals exclude recursive cleanup
(1 to 3). Directory creation calls went from 18 to 2, renames from 4 to 0.
The independent process runs once throughout. Some probes exit early.
P7 reused P6 code, with timing markers on the isolated copy only.

Light group markers, seconds, original 12.50 s run. Minimal fixture 0.542,
standalone failure 0.074, matrix 1.412, paths and platform 0.807,
native Types 0.786, external vocabulary 2.977, order 0.907, native
policy 4.562 and Base 0.322. Final grouped run includes minimal 0.244
including child, matrix 0.052, boundaries 0.312, native and header
checks 0.372, external 0.040, order 0.035, Window 0.052, service
contracts 0.234, motion/audio 0.027 and Base 0.181. Group boundaries
follow the rearranged fixtures. Single phase timings vary with load.

## Coverage and design review

- P2 ended the full Types lifetime before parameter and platform probes.
  P4 further restricted it to native pairs and a clean layout pass.
  Duplicate macro and typedef cases use real sync and memory headers.
  An injected future alias is still found through the full scanner.
  Retired tokens run with minimal vocabulary before loading real aliases.
- P3 retained both production parsers. Per syntax the independent table
  tests nine self edges, fourteen permitted cross edges and 58 forbidden
  edges. Trace confirmed 81 source parses and 81 links with 116 rejects.
  Both intentionally permissive expectations failed. File cases retain
  authorized includes and links, forbidden edges, comments, continuation,
  casing, path and cycle diagnostics. P3's single whole-run sample rose,
  so we timed just the matrix with setup in three alternating pairs.
  Original 1.702/1.266/1.229 s, final 0.179/0.129/0.144 s.
- P4 runs production source and layout checks on local C text. Separate
  path and text arguments preserve semicolons. Rules needing multiple
  files retain real fixtures. Disconnecting source checks, order, external,
  platform or fixed scalar dispatch separately failed the selftest.
- P5 reuses relative source names, raw bodies, includes and one graph.
  Component parsing checks each edge before header access checks.
  Retain the Types all-file glob to detect forbidden extensions. Preserve
  distinct literal, spliced, raw and token forms. Three alternating
  real-tree layout pairs in seconds, 1.550/1.253/1.158 before versus
  1.388/1.217/1.242 after. No material real-tree speedup claimed.
- P6 checks both inventories before signatures and reuses file lists.
  All ten missing providers, signature mismatch and pure forwarder
  retained. Both exact selected lists include the correct SHA provider.
  Disabling each rejection or emptying selection failed independently.
  Six alternating Base samples in ms, 381.0/414.6/420.6/402.8/447.3/430.0
  versus 283.9/315.6/267.4/276.5/296.1/294.1. Median 417.6 to 289.0.
- P7 compared expected and first observed diagnostics as multisets with
  scratch roots normalized. All 437 original checks matched, including
  multiplicities. One extra clean pass. Retain one script, local fixture
  lock and independent child exit with raw size_t reason. No extra CTest
  targets, worker slots, timeouts, persistent validation results or tools.

## P8 qualification

Independent consumer with only the ten shared directories and CMake
driver, 304 build actions, 143/143 unfiltered in 26.57 s including 58 Lib
and 35 KVM. Selftest 2.76 s in that suite. Five consecutive serial CTest
pairs on that import, in seconds, unchanged cost 30, processors 2 and
timeout 180 for the selftest.

| Test | 1 | 2 | 3 | 4 | 5 | Median | Max |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| lib.types-layout | 1.28 | 1.26 | 1.26 | 1.28 | 1.27 | 1.27 | 1.28 |
| lib.types-layout-selftest | 2.33 | 1.99 | 1.95 | 1.95 | 2.03 | 1.99 | 2.33 |

All five meet 3 s, three meet 2 s. Retain cross-file and provider
evidence rather than weakening checks for the stretch target.

Full from Lib, Windows x86 SPC386 and SPC486, 254/254 matching the
selected inventory (213 units, 21 integrations, 20 gates). Test stage
38.63 s including the selftest at 2.244 s. Total before Git 48.63 s.
Two cached builds, both releases verified, INIs preserved. SHA-256
4b9c40afac5a18d672e1080b5b22b4738926e5bda8b5b4534d12d80dfea299e1.

Eight-area review. Performance above. No runtime cyclomatic change.
The CMake source scan and per-file checks now have separate functions.
No new modules. Verifier scripts +44/-39, selftest +69/-86, net -12.
Only existing downward dependencies. Test owners and diagnostic mapping
unchanged. First publication blocked on a locked backup, recovered after
owner approval. The next run passed 253/254 because this new brief was
not staged for the link check. Staged it, checked both documentation
gates and repeated the full delivery. Symmetric platform coverage and
both dependency syntaxes retained. Shared packages frozen for review.

## P9 shared acceptance

Baseline b32db7db. Compare the same isolated ten-directory import,
four slots, on Windows with hot x86 artifacts. Inventory every CTest
name, trace the expensive architecture probes to actual checks, and
retain independent configuration, ABI, linking and runtime contracts.
Remove redundant scanner work only where positive and negative controls
still run through the production path. Preserve timeouts and locks.
The downstream dual-width product orchestrator is outside this work.

The isolated consumer enables testing and adds the five test roots in
dependency order. Ninja Release with i686-w64-mingw32-gcc and ccache,
static executable links, build and CTest both limited to four slots.
Each hot sample includes configure, no-op build and all unit checks.
The first build in a fresh import can reuse the persistent compiler cache.

Coverage and ownership

- KVM and Emulator run single-file mutations through the same production
  parsers used for tree traversal. File-backed layout, graph, CLI exit
  and multi-file tests remain. Instrumented scratch copies matched 259
  KVM and 177 Emulator diagnostic observations including positive cases
  after normalizing probe paths. The Emulator comparison ends before
  target registration. Backslashes in manual probe paths are normalized.
- The four x86-debug and ten PC forbidden link inputs match the old
  expanded matrix exactly. Only the real CMake list is needed for these
  cases. One independent failure exit per package and in-process checks
  for the rest replace fourteen full package copies and twelve extra
  child processes. Positive corpus validation still scans real sources.
- Nested consumers inherit the configured compiler launcher. Separate
  source imports, configure, build, link maps, executable tests and
  registration checks remain. Retain the standalone Lib DAG entry used
  by downstream scheduling. The host already embeds that positive scan.
  No change to test timeouts, locks, desktop or audio coverage.

Eight-area review

- Performance and execution efficiency use the samples below. Front-loading
  both B checks increased contention. A one-slot PC build timed out at
  30 s during final generation under full load after both executables
  passed. Restored two workers and charged two CTest slots. The corrected
  full run took 9.14 s for that test. Debug uses one worker for one slot.
- Runtime complexity and product behavior unchanged. The two scanners
  separate traversal from checks without copying policy. No new files
  in the ten roots. Scripts and manifests +169/-137. No new runtime
  state or dependencies. Test owners match source owners. Both B suites
  share one diagnostic helper and the same compiler binding.
- Full from Lib, SPC386 and SPC486, 254/254 names matched the inventory
  (213 unit, 21 integration, 20 checks). Tests 40.83 s, technical total
  52.31 s. Consecutive builds and both releases verified with INIs intact.
  SHA-256 701147055d8c61a5201957929a755a884928d992f3269c9fb996ac16c8c13559.

Windows x86 shared acceptance, seconds measured outside each process

| Build | Configure | Incremental | Tests | Total |
| --- | ---: | ---: | ---: | ---: |
| Baseline 1 | 1.399 | 0.176 | 20.114 | 21.689 |
| Baseline 2 | 1.156 | 0.158 | 19.466 | 20.780 |
| Final 1 | 1.136 | 0.166 | 16.294 | 17.596 |
| Final 2 | 1.195 | 0.147 | 17.156 | 18.498 |
| Final 3 | 1.338 | 0.151 | 17.748 | 19.237 |

All 143 names executed each time. The two-slot Monitor probe trial
took 21.304, 21.220 and 20.255 s total. Serialize its small nested
build and charge one slot, letting Debug overlap it. Keep two slots
each for frontend linking and PC. Final median 18.498 s vs 21.235 s
including setup. Test-only medians 17.156 vs 19.790 s. Individual
median seconds for PC 13.013 to 7.524, Debug 10.122 to 5.167,
KVM corpus selftest 3.222 to 1.443 and Emulator 6.368 to 5.385.
Samples are short, with normal contention. No dual-width or downstream
speedup inferred. Public packages frozen pending owner review.
