# M9 T107 S25 Test driver costs

Owner accepted and closed S25 at c7660ab1 after qualification of 32aa237c.
T107 remains open. Production code remained frozen.

Research at b911ccec. Classify configured x86 compilation commands by source
owner, embedded implementation and active options. Record retain, candidate
or excluded with reasons for every group. Count all configured tests and
check both mirror directories. Finish with evidence and limits for each row.

| Work | Receiver and proof |
| --- | --- |
| P1 | Event investigator compares direct native events with Lib Base. |
| P2 | Entry investigator traces UI dependencies and consumer scope. |
| P3 | Coordinator measures driver-only options and verifies exclusions. |
| P4 | SDK investigator inventories native consumers and header costs. |
| P5 | Entry investigator and coordinator review test size and coverage. |
## P1 and P3 results

Use Lib Base auto-reset events in the integration driver and test source-local
-O1 on the two proven drivers first. Keep production and embedded implementations
at the shipped optimization level. Do not infer eligibility from a test target
or directory alone. No build rule or test change is approved by this audit.

Interleaved x86 Release GCC object seconds without ccache. Each variant linked
against the same production inputs and ran the real command provider. First
round overlapped other probes. Second round had no competing research jobs.

| Driver | First round | Second round | Second median |
| --- | --- | --- | --- |
| Win32 O3 | 3.369, 4.709, 4.609 | 3.224, 3.532, 3.544 | 3.532 |
| Base O3 | 3.193, 3.641, 3.210 | 2.863, 2.832, 2.797 | 2.832 |
| Win32 O1 | 1.801, 1.932, 1.992 | 1.860, 1.790, 1.761 | 1.790 |
| Base O1 | 1.092, 1.180, 1.249 | 1.067, 0.913, 1.133 | 1.067 |

The two costs are separable. Removing windows.h reduces preprocessing from
60,844 to 8,723 lines (0.943 to 0.225 s on repeat). O1 independently reduces
optimizer work. Combined object savings were 69.8% on repeat. This does not
attribute all historical wall time to GCC. Link cache temperature and concurrent
load matter. A first cold LTO link took 5.884 s. Repeat median link time was
0.679 vs 0.621 s, execution 0.918 vs 0.883 s. No link or runtime claim.
All 24 runs passed with matching stdout digest prefix d745f78acffe.
The four final outputs shared SHA-256
d745f78acffef10b54c345602029e544b943a6331fa2d5c8a409f7bd745c43c1.
Four initially clear auto-reset events retain single waits, 10 s timeout,
executor synchronization and destruction order. Base was already linked.
203 assertions unchanged, three replaced by nine event checks. No OS fault
injection. Candidate driver +21/-18, investigator CC delta -2.

The configured graph has 324 src, 198 test (181 paths), 37 generated commands.
Ninja dependencies exclude 69 test compilations embedding production C.
Exclude two more special flag cases, then 79 other units. For reproducibility
the trial selected remaining *_smoke.c files excluding paths matching
`softpc.new|benchmark|time|clock|_boot|sync|audio|native|retire|blocking|win32|_failure|thread|/machine/`.
This is a sampling rule only. Require explicit source eligibility and fail
on newly embedded implementation dependencies before broad adoption.
The 48 include nine top-level, nine Lib, fifteen KVM, seven Emulator, four
debug and four PC product commands. The disposable CMake probe appended
-O1 per source in its declaring directory. All 48 retained -UNDEBUG. The
other 511 commands matched exactly. Of 361 non-test-tree objects, 360 hashes
matched, with only the timestamped product main rebuilt differently.

Both batches use the same two SDK removals. Alternate Ninja O1 then O3
three times, eight slots, ccache disabled, exactly 48 objects each time.
O1 took 3.809, 3.611, 3.708 s against 4.539, 4.873, 4.781 s for O3.
Median saving 1.073 s (22.4%). Neither a cache-hit estimate nor release time.
Do not add this to the single-driver saving.

## P2, P4 and P5 decisions

- Defer the provider header. Moving context and initialize/dispose declarations
  separates two of seven UI consumers but retains Session, KVM and SDK headers.
  One compile was 3.388 vs 3.477 s with identical object. One more header and
  eight net lines, unchanged CC. No cold-build case for changing the API.
- Remove the unused snapshot_transaction_smoke.c windows.h. Two original
  seconds 1.590, 1.657 vs 0.799, 0.918 without SDK, identical object.
  Of 95 test commands with windows.h, 15 direct and 80 indirect, 33 embed
  production. App accounts for 61, Lib 26 and integration eight.
  runtime_input_continuation still depends on fixture cleanup and quick_time
  on insignia.h. Inspect shared cleanup timing separately, preserving retry
  behavior. No XP header change. Do not assume 37 fixture users all benefit.
- WIN32_LEAN_AND_MEAN produced identical objects for 13 other direct source
  paths sampled once per file configuration, not both CPUs for platform_failure.
  Nine measured compiles across continuation, snapshot, quick_time, package,
  runtime and restart totaled 13.256 vs 8.642 s. No global define. Keep
  genuine platform tests and white boxes unchanged until separately verified.
- Keep one command test. Splitting the matrix and main across two units gave
  1.685 + 1.885 vs 3.388 s serial and would expose 16 static helpers across
  units. No link or execution proof for the split. Preserve shared Machine,
  lease, completion events and all command assertions.

## Validation and quality

Isolated clone, separate caches, CMake and CTest 4.4.1. Initial build 184.079 s,
candidate 100-step refresh 9.059 s, incomparable workloads. Full run initially
245/246 because Git did not recreate empty docs/proposals. Restored the
directory without changing the gate. Full repeat 246/246 in 36.60 s with zero
disabled or skipped, 206 unit, 20 integration including six desktop and three
native audio, 20 checks. Same inventory and properties, equivalent commands
after root and Ninja path separator normalization. This validates the two
SDK removals plus 48 O1 drivers together on the x86 preset, not every
optimization-sensitive path. No claim of equivalent machine code for O1.
No change to either CPU or mirror flags. Git delta zero hunks +0/-0 across
442 mirror and 74 template files. Seven source checkout differences were
line endings only. No publication.

Performance and complexity above favor narrow changes. Keep file boundaries,
existing Base dependency direction, test ownership and symmetric CPU coverage.
Avoid new wrappers, global compiler policy, split fixtures and work on cache
hits. Parallel exploratory timing was rechecked separately. Shared code stays
frozen pending a decision.

## Implementation ledger

Owner subsequently admitted P6–P11 from 32aa237c. Audit each test source,
header and configured translation in the five shared pairs, App and integration.
Classify as portable, platform-specific provider, or frozen production ABI.
Verify each with resolved imports, owner checks, manifests and full regression.
Complete when every group has a disposition and production stays unchanged.

| Work | Owner and proof |
| --- | --- |
| P6 | Coordinator reviews actual imports, object selection and providers. |
| P7 | App and integration remove direct OS dependencies from portable tests. |
| P8 | Shared and host tests isolate platform probes and preserve faults. |
| P9 | Coordinator and shared tests reject invalid edges with negative cases. |
| P10 | Coordinator checks source-local options and embedded implementations. |
| P11 | Coordinator qualifies, compares inventory and verifies both releases. |

## P6–P11 disposition and final review

One coordinated candidate across the source, registration and build gates.
Production and templates remained frozen. From 32aa237c the Git delta under
src is empty, including both XP roots, zero additional hunks and +0/-0.

- P6. Scanned direct includes, fixture consumers, actual compiler paths,
  CMake source and link properties and Ninja dependencies. Of 559 configured
  commands, 202 compile test sources. 80 include windows.h vs 95 previously.
  Of those, 24 compile Lib Win32 providers, five App Win32 probes and three
  integration Win32 providers. The other 48 compile App tests with the
  recovered insignia.h ABI. Retain XP types and Compat calls, including VGA
  console and DIB assertions. No portable test directly includes windows.h
  or a Types native binding. This does not make the XP build portable.
- P7. Use Base events, tasks and clocks, Types atomics and independent Storage
  UTF-8 file probes. Preserve manual/auto reset, sequence ordering, timeouts,
  native filenames, EOF, append, cleanup retries and failure injection.
- P8. Move six native cases to Win32 ownership. Keep CPU sampling behind a
  fixture interface with the same 100 ns units and idle threshold. Keep the
  two legacy white boxes for platform.c and nt_sound.c scoped to their actual
  providers. Remove five cross-level C includes and three private header
  edges in Lib. Assert public close exactly once at Storage and lock failure
  cleanup at Linux. KVM injects unsupported start at its own event boundary.
  Lib tests the actual Linux unavailable implementation, one added case.
- P9. Verify exact private owner, host vocabulary, resolved platform includes,
  configured source ownership, direct library and link option visibility,
  typed fixture consumers and exported helper sources. Reject misplaced
  platform drivers, unrelated parents, siblings, native operations, private
  imports, injected implementations and incorrect release flags. The first
  passing run still showed four Linux doubles selecting Win32 SDK headers
  in Ninja dependencies. Supply the Linux declarations before host include
  paths on those test targets. All nine Linux test commands now have zero
  Win32 header dependencies. Negative checks exercise swapped search order.
  Token checks cover known host names, not arbitrary external API semantics.
- P10. Only command_provider and snapshot_transaction drivers use final
  -O1 with assertions on. Neither embeds a C file. All other Release C
  commands retain -O3, including both CPUs and generated sources. No global
  Lean macro. The paired P1 evidence above applies to command_provider,
  not total delivery. No production performance change was attempted.
- P11. Initial restricted run failed symlink creation and two desktop
  cases. All three passed unchanged on the regular host. Cause of the
  desktop failures was not independently isolated. Full host run 247/247
  in 55.34 s, followed by the Linux header correction and final rerun.
  Final delivery 55.20 s before Git, builds 2.408 and 2.229 s on warm caches,
  publish 1.459 s, CTest 42.51 s. All 207 unit, 20 integration and 20 checks
  passed, including six desktop and three native audio. No skipped cases.
  A native Linux host and its file lock case were not exercised.

Eight review dimensions cover the performance samples, complexity, file
boundaries, simplicity, direction, coverage, execution cost and symmetry.
Changed test C/H totals 30 to 33 paths, 6096 to 6044 lines. Lexical CC
estimate for recognized function bodies (one plus if, loop, case, ternary
and short-circuit tokens) 1092 to 1087, peak 27 unchanged. Direct assert
and lib_test_assert calls 1118 to 1134. Build and check scripts +214/-64.
No new production API, library, OS strategy or runtime state. Keep shared
and App checks in their existing owners. Parallel work covered separate
providers. Use the regular Windows host for qualification and check actual
binding order in addition to source paths. Final approval remains with the owner.
