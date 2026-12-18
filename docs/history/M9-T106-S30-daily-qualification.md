# M9 T106 S30 Daily qualification

Accepted through d697b936. Commit, push and remote verification added 8.197 s. Release stages totaled 118.385 s excluding review and documentation.

Compare against cf93b6db. Inspect tool selection, compiler launch overhead,
verification processes, test scheduling and publication. For each, measure
an isolated improvement or explain why it would weaken a required contract.
Keep the registered 224 cases, both CPU profiles, negative controls and
freshness requirements. Distinguish toolchain transition, incremental
build, full qualification, commit and remote verification.

## P1 measurements

The configured 4.4.1 Kitware pair replaced WinLibs CMake 4.3.3 for daily
runs. Switching launch commands and tool installations cost 180.291 s
for 938 Ninja steps on this workstation. Do not count that transition as
a daily hit. A previous 286.135 s transition is not a matched control.

* With a space in the path and a competing environment cache, 28 objects
  had one digest and 27 direct hits. Median warm launch seconds were
  0.166 native, 0.256 Kitware wrapper and 0.522 WinLibs wrapper.
  The statistics query required the ccache directory option separately.
* With just the PE timestamp disabled in the probe, three simultaneous
  machine links produced identical binaries. Uncached wall times were
  7.687 and 7.367 s, cold incremental 7.693 s and warm 2.111 s.
  Changing a copied input gave the same new binary in 6.033 s incremental
  and 6.054 s uncached. Restoring it returned the original hash in 1.270 s.
  Initial missing directories required explicit configure-time creation.
  MinGW warns that cache locking is unavailable. Partition by version and
  target within each tree and never run competing builds of one tree.
* Test boundary checks took 10.350 and 9.588 s before, 8.869 and 8.705 s
  after. All 14 positives run with local function scope. All 41 expected
  failures retain subprocess exit and diagnostic checks. An early trial
  exposed an inherited source root. Supply it only to the owner cases.
* The two fixture verifiers alone took 36.053 s serial and 24.417 s
  concurrent. Using the same cost history for 216 background tests took
  104.75 s serializing those verifiers, 84.30 s reserving four slots
  each and 82.16 s reserving two each. Early scheduling with two slots
  took 72.69 and 83.07 s. No change to fixture locks or time limits.
* With separate native runs, two build through test rehearsals including
  simulated publication took 111.510 and 136.609 s. Types alone varied
  from 24.76 to 47.06 s. Use one CTest queue with an additional common
  resource lock for all eight interactive cases. Keep all eight slots
  for the restart test. Never run interactive cases against each other.
  The isolated full queues completed in 90.07 and 100.36 s. Each passed
  all 224. The unchanged native-only selection is still available.

## Review

* Performance and execution. Count configuration, both builds, two
  publications, timestamp checks and the entire inventory. Separate
  network delivery. Keep durable PE files, SHA checks and rollback on
  disk. Dropping the wrapper and avoiding 14 child processes attacked
  measured costs without requiring a RAM drive.
* Complexity. Count one per CMake script and function plus if, elseif,
  foreach and while. Root 32 to 38, cache policy 7 unchanged, boundary
  test 12 to 11 (peak 4 to 5, individual case helpers 4 to 1). Total
  51 to 56. Added decisions select supported toolchains, private link
  caches and the existing test labels across owners. No second inventory.
* Ownership and dependencies. Root assembly owns scheduling and link
  options. No component manifest, source, XP, runtime or shared package
  edits. No new tools. Standalone owners keep their own scheduling.
* Simplicity. Against 6e149d1c, git diff --numstat for CMakeLists.txt
  and tools/build_cache.cmake gives +34/-6. The one test script has
  +27/-22. No source paths added or removed. Keep isolated rejection
  processes for fatal exits and share the verifier invocation.
* Correspondence. Compare all names, commands, labels, working
  directories, existing locks, timeouts and skip policies against the
  Kitware inventory, allowing only the two verifier scheduling changes
  and the eight native lock and cost changes. Compare JUnit completed
  names with the full registration and reject skips.

## Qualification

With the unified queue and sequential publication to disposable copies,
the two rehearsals took 127.605 and 118.097 s through all tests. During
the first test phase the host was sampled at 100% CPU with at least six
other LTO workers active. Test times alone were 91.53 and 87.97 s.
Publication probes with independent destinations took 4.298 and 4.705 s
sequentially, 3.045 and 3.165 s concurrently in ABBA order. Both rejected
old PEs, verified fresh timestamps and matched every byte.

Final runs use parallel destination transactions. Durations in seconds
exclude human review, staging, evidence updates and Git transport.

| Run | Configure and build | Rebuild | Publish | Inventory | Tests | Total |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Rehearsal | 16.648 | 11.387 | 5.643 | 0.647 | 86.135 | 120.460 |
| Release | 14.514 | 5.999 | 4.568 | 0.369 | 84.738 | 110.188 |

Both passed 189 units, 16 integrations and 19 checks without skips or
retries. Five-second whole-host CPU samples had medians of 95.15% and
90.5% respectively. The release spent 39.28 s on Types and 44.67 s
on the exclusive guest. Two minutes is achievable but not a stable
upper bound, particularly with competing builds. Retain the full suite.

The timestamp object changed, both old releases failed the timestamp
check, both new releases passed it and both INI digests stayed unchanged.
Candidate and both published copies have SHA-256
`137d3e2a238ad68a6d76b3cbd671389dba3167338770f3a021aa45d7688e48ef`.
