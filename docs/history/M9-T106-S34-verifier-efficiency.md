# Verifier efficiency

Baseline 48618762. Freeze the registered CTest inventory, all of its
validator entry points, their positive and negative cases and the script
launch sites under src, test and tools. Group by owning suite and launcher.
For each family record measured change or reason for retention. Retain
production diagnostics, actual rejection on invalid input, working directory
isolation, suite ownership, both CPUs and all native cases. Complete when
each family has a disposition, fixture expectations are accounted for and
the same full inventory passes after publication. No external dependencies.

## P1 audit and verification

Search over tracked CMake and Node files under src, test and tools for
execute_process, execFileSync, spawnSync and spawn found the following
families. Inspection also covered included rules and CTest ownership.

- Lib layout. All 327 cases still parse files, including the 200 ordered
  include/link checks. A standalone rejection and in-process checks replace
  245 rejecting processes. The test matrix stays independent of the
  production dependency table.
- Test boundaries. Both suites retain all positive and negative source,
  build and owner probes and one real failure exit each. The four test
  packages import only their source owner's dependency declarations and
  edge functions. Dedicated production corpus checks remain registered.
- Emulator and both x86 suites. Six process controls retain actual failures,
  successful validation and manifest behavior. The remaining 142 checks
  share the diagnostics. Nested linkage fixtures use real build statements
  without copying an entire corpus per case.
- Registration uses six independent CTest directories and two configurations,
  including a real failure after indirect link expansion. Build ownership
  calls the original function directly. A separate CLI probe confirmed
  rejection of a machine source compiled as softpcvm.
- Documentation, XP, inward and Types/Base fixtures use the same first
  diagnostic assertion. A missing policy requires a real immediate exit
  before any subsequent file read. This was caught during development.
  The App KVM check previously spawned three scans of absent directories.
  It now checks test/app-softpc in process. An isolated ui_probe declaration
  failed. App integration includes a legitimate Emulator UI header which
  the Lib-only naming scan would falsely flag, so that scope was not added.
- Other launches remain where the process is the subject or isolation is
  required. These include C-VID builds with changed inputs and pinned
  renderer, supervisor and package runs, snapshot and audio process tests,
  lifetime faults, standalone DAG and naming failures, repository inventory,
  native tools, publication and Git handoff. The template test still
  exercises empty, incremental, deleted, changed and invalid inputs.
  KVM retirement ran 24 window scenarios and the delayed destroy check.
  Its deliberate 5.1 s wait proves survival beyond the former deadline.

## Measurements

Kitware 4.4.1, x86 release, same host. Full eight-slot CTest durations in
seconds. Parallel rows overlap. The baseline timed out in Emulator, so this
is not a comparison of two passing runs. Host load varies.

| Case | 48618762 | P1 |
| --- | ---: | ---: |
| Lib layout | 132.26 | 13.54 |
| Test boundaries | 37.24 | 2.87 |
| Test Types | 34.50 | 2.75 |
| Emulator | timeout 59.83 | 4.23 |
| x86-debug | 21.49 | 4.09 |
| x86-ibmpc | 17.85 | 1.48 |
| Registration | 9.24 | 2.49 |
| Build ownership | 10.74 | 0.64 |
| Documentation self-test | 20.30 | 5.80 |
| XP mirror self-test | 8.53 | 1.00 |
| Standalone boundary | 17.31 | 4.75 |
| KVM retirement | 5.63 | 5.68 |
| C-VID templates | 40.33 | 36.69 |

An independent three-worker comparison ran the six original scripts from
48618762 against the new verifiers, redirecting only fixture/validator paths,
then ran the new scripts. In the first six rows' order, old drivers passed
in 107.247, 24.239, 27.836, 45.615, 16.483 and 9.723 s. New drivers passed
in 11.476, 2.365, 1.884, 3.384, 3.007 and 1.004 s. The layout worker also
measured 12.368 to 14.097 s over four traced runs.

## Delivery review

- Performance. CTest elapsed 176.63 s (224 passed and one timeout) to
  81.38 s (225 passed). The unchanged exclusive restart took 44.29 and
  44.42 s. No application speed claim.
- Complexity. Estimate each changed CMake file body and named function
  or macro as one plus if, elseif, foreach and while commands anchored
  at line start. Total/peak by tree: src 178/50 to 185/50, test 152/30
  to 138/28, tools 234/93 to 231/91. Overall 564 to 554. New source
  bodies separate four dependency maps and one rejection primitive.
- Boundaries. Each component owns its edge map. Shared test code owns
  capture and assertion. Product code and mirror files were untouched.
- Simplicity. Changed CMake lines by tree: src 714 to 736, test 975 to
  964, tools 1350 to 1344. Net five lines for reusable verification.
  No second implementation of any acceptance rule.
- Dependencies. Consumers use inward includes. A normal invocation
  terminates on rejection. Only scoped probes collect the first error.
  CLI rejection remains independently checked. Updated eight manifests.
- Correspondence. The inventory, plan and selected names were byte-identical.
  All 33 focused checks passed. An initial sandbox denial of symlink
  creation in cleanup was rerun with that capability. No skip or timeout
  extension. Global delivery passed 189 units, 16 integrations and 20 checks
  including both guest CPU profiles, native audio and desktop.
- Execution efficiency. Six high-volume suites reduced child CMake launches
  from 488 to nine. Kept eight slots and resource ownership. Configure
  4.936 s, builds 6.161 and 5.909 s, publish 9.821 s and test stage 81.579 s.
  Both releases matched SHA-256
  0250d2f7ebf116d8bdf093e2d5f3830cd9b8b8432e9e2d36c053267bacb9c362
  with unchanged INIs. The remaining long C-VID and restart cases test real
  rebuild or restart behavior. No timing thresholds were weakened.

## Closure

Owner accepted S34 P1 at ac7526e3. Remote identity and cleanup verified.
The limited shared component authorization ended. T106 remains open.
