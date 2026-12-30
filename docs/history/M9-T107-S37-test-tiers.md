# Test publication and scheduling

P1 inventory at 9af34019 covers every registered CTest name. P2 separates
build entry points. P3 publishes test artifacts. P4 isolates work directories.
P5 identifies script verification. P6 selects levels. P7 measures scheduling
and P8 measures verifier cost before adopting optimizations. P9 checks the
entry points and P10 compares small, medium and full qualification.

The invariant is 213 registered units (140 shared, 73 application),
21 application integrations and 20 mandatory checks. L0 is opaque to the App runner.
Run it in the original tree without adapting commands or properties.
Keep original CTest identities and registration labels. Require JUnit
names and successful status for every selected case. Audit each direct
program and script program argument against the source inventory.

## P2 production publication

The product-only Ninja target delegates to Publish.cmake with a transaction
under the active run and no Node dependency. The src build refreshed the
stamp and verified assets/binary/softpc32.exe (c8deb1b1). The test build
used the same toolchain without installing the product. Package smoke tests
use their working directory so a fresh candidate and overlay INI can be
placed together. No production source changed.

## P3 test package

CTest supplies the only registration list. The superseded mixed trial of 254 cases
needs 153 distinct EXEs, including programs passed to script drivers.
A clean isolated publication wrote 153, repeat wrote zero, corruption
of one file led to one replacement. Missing names, wrong scope, input
change and a redirected directory failed validation. The package retains
source commands to compare with current CTest and derives published paths
from target paths, including shared device tests. No directory glob.

## P4 test workspace

Every App job has a new work directory under its run. Snapshot cross-process
save initially failed because its explicit work directory did not exist.
Creating it before dispatch fixed the issue. The L2 L1 trial passed
114/114 including both package variants using private candidate copies.

## P5 shared ownership

The owner superseded the mixed publication and dispatch prototype.
No shared executable belongs to assets/test. After verifying each path
and digest against the original inventory and Ninja tree, removed the
101 generated shared copies. Keep the original shared commands, labels,
working directories and three embedded positive check exclusions.
A single global check phase precedes scoped native CTest and App dispatch.

## P6 selection

L0 follows layers.txt. L1 and L2 select the complete application unit
and integration sets independently. Existing small and medium policies
remain. Reversed command-line order L2 L1 selected 73 + 21 + 20.

## P7 dispatch trial

CTest 4.4.1, 254 mirrored registrations with scaled sleep processes.
Single queue 6.365/6.325 s vs sequential stage barriers 7.874/7.872 s.
After splitting independent checks, letting verification fill idle slots
during long integrations gave 5.058/5.045 s vs verification first
6.406/6.575 s. Requiring all checks to finish first reduced the dispatch
advantage to 1.36 percent. Unordered historical scheduling was faster
(4.467/4.436 s) but started L2 first. Use ordered dispatch only for the App with eight slots,
fresh history and actual start verification. Preserve resource locks and
dual slots. Earlier functional tiers have no lock or multi-slot jobs.

## P8 verification trial

Registration driver ABBABAAB samples (s) 0.3279/0.2845/0.2870/0.2892
versus 0.1312/0.1295/0.1197/0.1312 with the same inventory. Both reject
a missing EXE. Also rejected missing gate, duplicate invocation and wrong
selector. Reuse the raw list within this run only. Keep all nine C-VID
build probes through CMake. Direct Ninja reduced median from 9.371 to
8.789 s but no longer tested the same driver.

## P9 permanent checks

The qualification fixture now covers explicit and reversed levels,
missing levels, unavailable slots, incomplete and reversed starts, shared
binary publication, no-op refresh, stale inputs, modified executables and
inventory drift. Existing release, layer and handoff negatives remain.
The actual L0 run from emulator selected 50 units plus 20 checks and the
L2 L1 run selected 73 units, 21 integrations and 20 checks.

## P10 final qualification

The release uses b87ddfa5 with only the generated product and final
documentation pending. Global checks run once. L0 uses the shared build
tree directly. The App queue admits all selected L1 before L2 without
waiting for completion. No extra standalone build runs in day-to-day L0.

Scope | Cases | Checks s | L0 s | App s | Test stage s | Wall s | Prior wall s
--- | ---: | ---: | ---: | ---: | ---: | ---: | ---:
L0 from emulator | 70 | 9.55 | 7.06 | - | 16.62 | 19.39 | -
L1 | 93 | 8.88 | - | 7.52 | 16.43 | 18.77 | -
L2 | 41 | 9.00 | - | 30.48 | 39.50 | 42.14 | -
Full from app-softpc | 114 | 9.26 | - | 33.02 | 42.31 | 54.23 | -
small | 233 | 10.98 | 10.81 | 9.28 | 31.09 | 41.80 | 28.20
medium | 236 | 10.38 | 9.93 | 7.84 | 28.19 | 40.80 | 28.99
full | 254 | 9.31 | 8.35 | 32.54 | 50.23 | 60.73 | 44.18

Wall includes technical work through candidate recheck. Commit and push
occur once for the final candidate. The prior warm test stages took
16.69, 18.43 and 31.42 s respectively. The earlier first small run took
24.67 s for tests and 39.77 s overall. Medium adds snapshot_cross_process,
command_provider_smoke and runtime_smoke. Full retains seven desktop and
three native audio cases. Standalone L1 and L2 numbers are separate
measurements, not additive attribution of overlapping tests.

### Eight checks

1. Performance. Same cached x86 toolchain, no guest code changes.
   Separate checks and native L0 lose overlap with App tests. Ordered
   admission also defers long integrations. The two App-only queues
   took 32.94 and 33.02 s versus 38.00 s for the two separate test spans
   excluding checks. Single tier samples are not a stability guarantee.
2. Complexity. Acorn AST over the union of changed JS files, one per
   module and function including arrows plus branches, loops, catches,
   logical expressions and non-default cases. Total 174 to 304, peak
   13 to 14 at registration input selection. Qualification main 10 to
   13. New package and dispatch modules total 31 and 28 with peaks 6
   and 12. No product control flow changed.
3. Ownership. Build publishes, coverage selects, package verifies and
   relocates only App executables. CTest owns concurrency and locks.
4. Simplicity. Zero src and test lines changed. Root CMake and tools
   +343/-31 including 59 permanent self-test lines. No second test
   registry or worker pool. Shared command adaptation removed.
5. Dependencies. No shared or mirror edits, no new libraries. The
   product-only path still needs no Node. Tests use local tooling,
   checkout, generated programs and the matching Ninja graph.
6. Correspondence. Compared the 254 names and labels to P1 and matched
   each phase to its actual JUnit successes. Verified 52 distinct App
   binaries against their hashes. Negative controls in P9.
7. Execution. Reused inventory and both caches. Zero test binary copies
   on final deliveries. The scoped guard blocked uncommitted global
   tooling changes as intended. Retested after committing the runner.
8. Consistency. Same selectors, registration and result checks across
   entry points. App-only scope omits all shared units. The three
   embedded positive exclusions still use their original global owners.

Both published EXEs matched SHA-256 42493434dbb8ad9beb311cec062ba554f4d2f990611d84748f1d01f87a9cf3d3. Both INIs remained unchanged.

## P11 parallel qualification

The owner replaced the P10 global barrier. Finish the selected cached
build and any required releases first. Start native L0 alongside the
App foundation. Checks must succeed before App dispatch. Both branches
settle before acceptance, even on failure. Each uses its own eight-slot
CTest budget, so the combined peak may exceed eight processes. No shared
test is republished or rescheduled in the App tree.

Scope | Passed | L0 s | Checks s | App s | Overlapped tests s | P10 wall s | P11 wall s
--- | ---: | ---: | ---: | ---: | ---: | ---: | ---:
small | 233 | 10.49 | 11.40 | 9.17 | 20.61 | 41.80 | 32.04
medium | 236 | 10.95 | 12.18 | 9.18 | 21.39 | 40.80 | 33.92
full | 254 | 10.30 | 11.43 | 33.09 | 44.57 | 60.73 | 56.85

One warm run per tier on each revision. Wall excludes Git. Concurrent
durations overlap and host load varies. Verified exact JUnit lists,
the independent 140 shared cases, 20 global checks, the 52-file App
package and both product hashes and INIs. The unchanged medium sample
adds the three P10 integrations.

Same AST method on the three touched modules, total 194 to 213 with
peak 13 unchanged. The new join function scores 3. Runner +26/-8 and
qualification self-test +20/-1. No production, shared, mirror or test
source change. The existing queue owns joining. The qualifier retains
the two CTest trees and per-suite logs. No extra worker, polling or
copied execution path. Permanent checks cover overlap, delayed join,
foundation rejection, independent failures and combined rejection.
All scopes reuse the same order, cache and resource contracts.

## P12 two suites and early L0 trial

The owner approved updating the execution and coding rules within S37.
Only small and full remain. Historical medium results above describe the
earlier implementation. The command, phased command and plan reject that
retired selection. Test-only level selection remains independent.

### Isolated timing

At bbf7da26, ran ABBA then BAAB on the same warm x86 Ninja and ccache
tree. A used P11. B built the five registered test target groups first,
then ran original L0 concurrently with the remaining cached builds,
publication and App foundation. No concurrent Ninja writers. Redirected
both releases and the App test package under build. Timed Node entry to
recheck without the batch launcher and Git handoff. Identical selection
files and passing JUnit results in each trial, 140 + 20 + 73.

Seconds | A | B
--- | --- | ---
Wall samples | 30.316, 28.785, 26.178, 26.494 | 29.880, 28.286, 28.485, 29.236
Median | 27.639 | 28.861
Median excluding App test duration | 18.951 | 20.893
Two cached build calls, median | 3.534 | 4.204
Publication, median | 1.172 | 1.409
L0, median | 9.519 | 9.589
Checks, median | 10.253 | 10.342

P11 finished L0 within the checks interval in every trial. Earlier
execution exposed extra provider build and inventory work. Build and
publish also took longer in this sample. No demonstrated net benefit.
Retain P11, including failure joining.
The experiment covers warm small delivery only.

### Final evidence and eight criteria

Suite | Passed | L0 s | Checks s | App s | Tests s | Technical wall s
--- | ---: | ---: | ---: | ---: | ---: | ---:
small | 233/233 | 11.26 | 11.91 | 8.10 | 20.04 | 30.50
full | 254/254 | 9.50 | 10.72 | 33.03 | 43.81 | 54.23

Both releases matched 05848399561dad1c03bf716dd2974743ff786af29a9f721917870629966e798d. Both INIs were preserved. Git handoff is separate.

Same AST measure on coverage and its qualification fixture. The planner
drops from 12 to 9, runner module total 61 to 58, fixture 70 to 74,
combined peak stays 12. Selector +8/-9 and permanent checks +8/-4.
No changes under src or test. Scope ownership stays with coverage,
which shares the two suite names. No new target, dependency, alias,
worker or product branch. Selection, split phases, missing arguments,
invalid tiers and both valid plans are tested. Both suites keep the
same package, release, check and handoff rules. Inventory and time
comparisons above explain the execution choice. No additional runtime
performance claim.

## P13 closure

The owner accepted P1 through P12 at e74ecf42 and closed S37. T107 remains open.
