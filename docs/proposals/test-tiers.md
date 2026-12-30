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
