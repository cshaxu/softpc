# Layered build and test commands

Review the five ordered owners from Lib through App, each Windows entry,
all execution classes and staged continuation. Every case must be accounted
for as selected or deliberately excluded by owner or tier. Require no inner
compilation, fresh application timestamp and no silent widening.

## P1 qualification against 664ff3d1

The selected CTest plan from the current inventory includes all 20 gates.
Numbers below are selection counts, not five independent full runs.

| First owner | Unit | Integration |
| --- | ---: | ---: |
| lib | 189 | 16 |
| emulator | 113 | 12 |
| x86-debug | 90 | 12 |
| x86-ibmpc | 78 | 12 |
| app-softpc | 68 | 12 |

The Emulator small run passed 113 units and 20 checks with no Lib build.
Starting at App with pending Emulator edits failed before compilation.
A disposable Ninja graph requiring a missing Lib archive failed the same
preflight and produced no archive. The prior EXE failed the new stamp check.
Global delivery for changed build infrastructure passed 225/225 including
both CPUs, desktop and native audio. Both releases verified the same
0fa6d817e5c4eb91 digest prefix and retained their INIs.

## Seven review areas

- Performance. The two warm builds took 2.937 and 2.976 seconds. Both
  compiled only App main and linked the EXE. Neither relinked test programs.
  No guest execution path changed.
- Complexity. Lexical estimate over named functions in touched C and JS,
  counting one per function plus decisions, logical operators and ternaries.
  Production C total/peak 68/18 to 69/19 for the required timestamp field,
  test C 311/17 to 309/17 with an exact banner comparison. JS 59/10 to
  64/10 covers scope parsing, owner filtering and staged handoff. Batch
  and CMake control flow was inspected separately.
- Boundaries. One ordered owner list drives preflight and selection.
  Only App owns the uncached entry object. Emulator formats supplied data.
- Simplicity. Production C and headers +6/-1, test C +7/-5. Removed the
  shared stamp target and redundant link caches. No second test runner.
- Dependencies. App passes the timestamp through the PC entry to Emulator.
  No reverse include. Shared manifests and boundary checks passed.
- Correspondence. Entry and composition fixtures check propagation and output.
  Qualification tests enumerate every starting layer and reject unknown owners.
- Efficiency. Configure 1.906 s, publication 4.466 s, tests 81.466 s.
  Emulator small tests took 18.493 s with 76 inner units excluded.
  The first development run caught an untracked proposal link. Tracking
  the packet before qualification fixed the gate without relaxing it.

## Closure

The owner accepted T106 S33 P1 at 67295361. After push, the App-only
build and small test run reused all four inner layers. Only App main
recompiled. All 68 App units and 20 gates passed in 14.39 seconds of
test time. Both published copies retained the qualified digest. Remote
identity and build cleanup were verified. T106 remains open.
