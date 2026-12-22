# M9 T106 S57 Lib Types

Accepted and closed through bb993c0f. Shared components frozen.

## M9 T106 S57 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner extended the S57 inventory to P2–P8 for Types and approved P9–P13 with affected consumers and P14–P16 for deterministic Types governance. |
| Objective | Review actual shared consumers, remove redundant declarations and align native header ownership. |
| Non-goals | No Linux target, new Linux implementation, external repository edits or unrelated consumer changes. |
| Reference Baseline | eb26c0f3, P9 from 982e1684, P10 from 6ebc9d8f. S46 research remains pending. |
| Candidate Proposal | Lib inventory below |
| Files And ABI Surface | Lib and affected outer consumers, tests, manifests and gates. Replace aggregate Types includes without forwarding. |
| Applicable Rules | Execution and documentation rules, current source layout. |
| Verification | Read three working trees, isolate performance trials and run Windows Lib checks then full delivery from Lib. |
| Expected Markers | Preserve coverage, compare platform ownership, verify timestamp, releases, inventory and remote. |
| Asset Needs | Coordinator owns build/s57g and generated delivery runs. Two hours, six GiB, five minutes without progress. No guest changes. |
| Reporting Requirements | Record P2–P16 evidence, seven quality dimensions, performance limits and verification. |
| Stop Conditions | Reject changes requiring other frozen components, unverified gains or weaker validation. |
| Exit Criteria | Complete the Types checks and platform Memory audit and full delivery. Await owner acceptance with T106 open. |
| Original Owner Request | 好，验收通过，收口S56，保持T106开放。接下来，准入S57.你先把lib里的二级组件列一下给我看看。 好，批准S57追加P2至P8，按照你的建议依次实施。公共Lib仅限本次整改解冻，采用多agent并行执行，先核实NXVM和NTVDM64的实际消费者，性能优化先隔离实测。保持架构统一、代码极简、圈复杂度最低，Linux和Win32保持结构和职责对称，Linux暂不新增实现或编译。老规矩大五件套。 好，批准S57追加P9，解除Types对Atomic的隐式依赖，同步整改所有受影响的外层消费者，增加永久门禁，实测增量构建失效范围和耗时变化，保持架构统一、代码极简，老规矩大五件套。 好，批准S57追加P10至P13，按照你的建议依次实施这四组整改。采用多agent并行预研，先核实三仓实际消费者和编译器支持，性能优化先隔离实测，允许同步整改受影响的外层消费者。保持架构统一、代码极简、圈复杂度最低，不降低任何有效测试覆盖，老规矩大五件套。 按照你的规划P14-P16来做。 |
| Similar-Issue Sweep | Check aliases, platform groups, implicit imports, test-only surfaces, compiler parity and layout rules. |

## Lib component inventory

At a493281b compare each direct directory of [Lib](../../src/lib/) with
[its targets](../../src/lib/CMakeLists.txt) and [tests](../../test/lib/).
Report each owner once with its direct project links. Exclude system
libraries, test infrastructure and the build-only lib-neutral-corpus.

| Directory | Responsibility | Direct Lib links |
| --- | --- | --- |
| types | Scalars and platform declarations | None |
| base | Synchronization, clocks, process, input, text and SHA-256 | types |
| console | Logical console and I/O contracts | types, base |
| console-broker | Native console binding | types, base, console |
| storage | Files and media | types, base |
| audio | PCM streams and MIDI output | PCM uses types and base. MIDI uses types. |
| kvm-base | Events, input, frames, mailboxes and lifecycle | types, base |
| kvm-console | Console endpoint | types, base, console, kvm-base |
| kvm-window | Window endpoint | types, base, kvm-base |

All nine have matching test directories. Audio contributes audio-pcm
and audio-midi, yielding ten targets. The extra fixtures, integration
and support directories belong to tests. No implementation changes.

## P2 Native aliases

Scope after P1 covers 23 Types headers and their consumers. Review native aliases, paired scalars, atomic fan-out, CRT/math, test ownership, compiler contracts and layout enforcement in order. Resolve each with a tested edit or record why it stays.

At eb26c0f3, NXVM 5a415e0f1 and NTVDM64 41e7463cf2, working-tree searches found only declarations for 22 Win32 names. Removed 8 audio, 4 console, 1 file, 3 scalar and 6 window aliases. Keep WAIT_FAILED once in Sync. Extend native vocabulary rejection and negative cases independently of alias extraction.

## P3 Native scalar ownership

Move existing POSIX time, offset and size aliases into linux/scalar_interface.h, imported by their original headers. Windows thread callback, system record and timer callback belong to Sync, Memory and Window respectively. Three-tree consumers include the destination groups. All twelve Windows headers compile alone with x86 GCC. Linux declarations reviewed only. No new OS implementation.

## P4 Atomic dependency experiment

Windows x86 GCC Release, uncached sequential compilations of the same 21 platform-neutral Lib translation units that passed both versions. Three interleaved pairs AB BA AB gave 7.485/7.487/7.291 s with and 6.906/7.233/7.019 s without implicit atomics. Excluded PCM, the 22nd unit, which failed until stream.h included Atomic. The isolated standalone Windows Lib builds detached with explicit declarations at PCM, Window context and the Types contract.

With the configured x86 command lines, removing the transitive include broke emulator/ui/ui.c and emulator/machine/machine.c and the machine wait test. The App platform failure fixture still compiled. NXVM also uses the transitive surface. Retain the umbrella until consumers migrate, without changing frozen layers. No shipped timing gain claimed.

## P5 C runtime ownership

Keep stream and text operations with real consumers and retain all four optional math checks. Only Types contracts reference the project math header across the three trees. Use the interface suffix for the documented optional surface without adding a transitive include or math library. Downstream imports must synchronize source and test manifests, including the NTVDM64 import inventory.

## P6 Test vocabulary ownership

Keep assert and atexit at the C declaration boundary. Their shared test consumers include frozen layers. Mirror the product prohibition in the standalone Lib layout verifier with direct and case-variant negative cases and a public-header control. No production reference found.

## P7 Atomic compiler contracts

Keep native MSVC intrinsics and C atomic bindings. The i32 compare/exchange operation is used by KVM and Machine. Exercise mismatched expected value, write-back and retry, then check fetch, exchange and load on the same state. Use the existing CHECK path. Retain pointer-width coverage for NXVM. Windows GCC x86 and x64 verified. MSVC reviewed statically only.

## P8 Native layout gates and qualification

Compared with eb26c0f3. The layout self-test rejects native headers without the interface suffix on either platform, repeated macro and typedef owners, raw SDK bypasses and test imports. Keep the existing positive cases and the original cycle, platform and scalar diagnostics.

1. Performance. P4 measured a subset only. No product speedup or change to global Atomic fan-out claimed.
2. Complexity. Same lexical estimate on C and headers excluding comments, literals and preprocessing directives. One per matched function plus decisions, logical short circuits and ternaries. Types remains 40 across 37 functions with peak 2. Lib production remains 2548 and tests 2395. CMake branches outside this metric.
3. Files. Native groups now share scalar, clock, file, memory, process and sync ownership. Six Windows-only domains have no matching Linux SDK consumer. No empty headers. No Linux target built.
4. Size. Types 1137 to 1121 lines, 23 to 24 headers. Lib C and headers 10684 to 10670. Tests 11630 to 11635. Native aliases have a single definition each, 491 Win32 and 52 Linux.
5. Dependencies. No new component edge. Existing platform consumers retain the scalar names. No external repository in build or acceptance.
6. Tests. Keep the Types contract paired with its source and extend i32 coverage. Check standalone layout and failure cases plus full Windows inventory including desktop and native audio.
7. Execution. Parallel read-only consumer audits, isolated GCC probes, ordered integration and one final cached delivery. No repeated product builds beyond the two required for freshness.

First Windows full run 6158-27862 passed all 232, including the layout self-test in 13.56 s under load. Isolated ABBA trials on Windows reduced the standalone layout self-test from 9.310/8.072 s to 5.680/5.494 s. Check retired raw tokens before importing real headers and compare the unique alias count once. Repeat full delivery on the final revision.

Windows full from Lib run 6671-11426 passed {'checks': 20, 'unit': 193, 'integration': 19}. Stage seconds {'configure': 2.043, 'build': 2.489, 'rebuild': 2.32, 'publish': 1.577, 'tests': 24.464}. Both release digests match 4faa86b1b01e5ed30db3a82bee516a9941bece7f06f68965483fb8cb665dd4af. INIs verified unchanged.

## P9 Explicit Atomic dependencies

The owner authorized migration of affected consumers at 982e1684. This supersedes the P4 retention. No outside tree is a build dependency. Importers should add the direct include at consumers before updating the umbrella.

### Rebuild experiment

Used one isolated Windows source tree and the x86 Release Ninja/ccache test preset with eight jobs. Warm each revision, touch only atomic_interface.h without changing bytes, then time two complete incremental builds. Map Ninja object outputs to compile_commands.json. Counts cover scheduled jobs including cache hits. Both trials had the same target sets for each revision. Every post-change output was in the original set.

| Revision | Seconds | Object jobs | Distinct C files | Archives | EXE links |
| --- | --- | ---: | ---: | ---: | ---: |
| P8 | 22.660 / 24.838 | 283 | 254 | 20 | 135 |
| P9 | 10.748 / 9.693 | 45 | 43 | 10 | 89 |

A no-touch control took 2.599 s for the timestamp object and product link. Excluding those always-run targets leaves 282 to 44 object jobs and 134 to 88 EXE links. Excluded warm-ups took 166.987 s for initial setup and 104.377 s for the one-time migration. Two warm samples describe this machine only. No cold-cache or guest speed claim.

### Seven-area review

1. Mean elapsed time fell from 23.749 to 10.221 s. Real Atomic dependencies still propagate to both machine archives.
2. Runtime decisions, functions and state unchanged. One shared dependency check serves Lib, other shared consumers, tests and App.
3. Keep both headers independent above scalar.h. No new files, forwarding or configuration variants.
4. Six production consumers and three tests now explicitly name the header. Production C and header lines net +4 including deletion of the implicit include and separator.
5. Reviewed direct Atomic symbols across src and test. No reverse dependency, XP edit or new platform binding.
6. Contract probe rejected P8 and passed P9. Permanent checks cover missing imports, commented imports, memory orders, explicit imports and ignored literals. Retain existing functional coverage.
7. Reused one isolated build tree. Full delivery from Lib verified both timestamp builds, both publications and unchanged INIs. Run 8986-29870 passed {'checks': 20, 'unit': 193, 'integration': 19}. Seconds {'configure': 2.212, 'build': 79.603, 'rebuild': 2.811, 'publish': 1.573, 'tests': 31.524}. Package SHA-256 aa998c096a75af70426906bd02bc9b9fb7576c847b9c69647827d6280560b13f.

## Extension after P9

Review every direct umbrella import and CRT operation in the source and test trees.
P10 separates scalar, memory, text and termination contracts. Compare Windows
incremental builds in isolation. P11 reviews each CRT wrapper for signature,
semantic and test-substitution constraints. P12 compares the actual compiler
bindings and integer edges. P13 reviews the owners of all native groups.
Keep distinct bindings when required by a supported compiler or consumer.
Resolve each group by verified change or recorded retention. Full Windows
delivery follows the cumulative candidate. No Linux target or external edits.

## P10 Independent common contracts

Direct umbrella/private scalar includes occurred in 116 SoftPC C/header files at 6ebc9d8f. Read-only comparison found 542 in NXVM d9591f2dc including local work and 23 in NTVDM64 0ec2649f61. Importers must update includes together with Lib. No forwarding header. Keep Atomic independent. Process owns immediate exit so scalar users avoid stdlib. Include direct byte and text dependencies even in monitor.c, where isolated compilation exposed a transitive dependency. Retire both old names in the layout gate and exercise private imports with a real Storage header.

Warm Windows x86 Release test preset, eight jobs, same isolated checkout and cache. Touch one header without changing bytes, time two incremental builds. Counts include cache hits, product timestamp and link. Both repeats scheduled the same counts.

| Header | Seconds | C jobs | Archives | EXE links |
| --- | --- | ---: | ---: | ---: |
| P9 types | 27.287 / 29.587 | 282 | 20 | 135 |
| P10 memory | 20.481 / 21.100 | 198 | 20 | 126 |
| P10 text | 14.863 / 16.027 | 73 | 11 | 116 |

Means fell 26.9% and 45.7% respectively. Shared archives still propagate relinks. No speed claim for scalar edits, guest execution or cold builds. No runtime control flow changed.

## P11 Exact CRT mappings

Use direct CRT names for set, copy, move, length, token and string copy. Preserve inline allocation and release functions. Fault tests in SoftPC, NXVM and NTVDM64 replace and undefine allocation names. Keep sign normalization, const handling and pointer conversions. Windows GCC x86/x64 signature probes and the existing contract test cover the mappings. Check destination results for set and copy. Six single-path functions removed, no runtime speed claim.

## P12 Compiler and atomic contract

Retain C11 atomics and MSVC intrinsics. NTVDM64 uses MSVC without experimental atomics. VS 14.43 x86/x64 rejected forced stdatomic.h with C1189 unless experimental mode was enabled. Avoid signed negation of LONG_MIN by subtracting in unsigned arithmetic before passing the delta to InterlockedExchangeAdd. GCC Windows overflow diagnostics distinguish the two constant expressions. The old MSVC binary already returned the expected bits and the production decrement uses one. No observed guest failure or performance claim. Test both the prior value and the high bit result on Windows GCC and MSVC, x86 and x64.

## P13 Win32 native ownership and cumulative review

Keep the six common native groups on both platforms. Place WINAPI, BOOL constants and handle close beside the Win32 handle and scalar names. Sync imports those declarations. Storage no longer needs Sync. Geometry and the keyboard fixture drop redundant direct imports. Window context still needs synchronization. Keep Windows-specific groups with concrete SDK consumers. No new Linux implementation or Linux build.

### Seven-area review relative to 6ebc9d8f

1. P10 records isolated incremental results. P11–P13 simplify declarations and arithmetic without assuming faster guest execution.
2. Lexical CC counts one per function plus if, case, while, for, ternary and logical operators outside directives, comments and literals. Production Types went from 37 functions / 40 CC to 31 / 34, peak 2. Lib production total 2548 to 2542. The Types test went from 3 to 4 due to a two-byte check.
3. Four focused common headers replace two. Preserve the independent Atomic contract and native declaration groups. No extra product targets.
4. Types C/header lines 1119 to 1117. Across src, 115 C/header paths +205/-157 including explicit imports. Across test, 105 paths +145/-46. No new runtime branch or fallback.
5. No new outward component dependencies, mirror or template edits. Removed four direct Sync includes. Kept inline allocation substitution and both compiler paths for real consumers.
6. Existing Types test now also verifies copy destinations and high-bit subtraction. GCC x86/x64 syntax checks for all four native consumer files, GCC and MSVC x86/x64 Types contract executions on Windows. Production delivery remains x86.
7. One isolated rebuild comparison. Initial qualification 13532-16676 took 90.824 s for the first build and failed two corpus negatives. Storage had triggered the forbidden-edge diagnostic before the private-header check. Keep the original diagnostic assertions using a synthetic private Types header for x86-debug and x86-ibmpc. All three focused validators then passed. Repeated full Windows qualification from Lib for P10–P13. Run 14035-762 verified timestamps, both publications and unchanged INIs. Passed {'checks': 20, 'unit': 193, 'integration': 19}. Seconds {'configure': 2.292, 'build': 2.712, 'rebuild': 2.61, 'publish': 1.88, 'tests': 27.359}. SHA-256 89bc478ccbc0c6bd6e35e62ffd6e043ac6bf9d8d95a19ed748a0895afa0a4dce.

## P14 Verifier input reuse

P14 measures isolated scanning and contract checks. P15 derives alias checks from Types. P16 checks the native pairs and reviews Memory consumers across the three repositories. Preserve production names and existing test cases. Qualify the cumulative result from Lib.

Use one body per library file from the dependency scan. Gather aliases in the header pass. Reuse cleaned tokens for fixed scalars and vocabulary, keeping the exact Atomic include for its separate direct-dependency check. Test include checks use the loaded source. Preserve the mutex diagnostic ahead of the Atomic diagnostic.

Isolated Kitware 4.4.1 scripts in order layout, test vocabulary, layout negatives and test negatives. Two pairs in BA AB order, seconds including process startup. Old 1.659/0.874/9.704/0.944 and 1.781/0.827/9.372/0.816. New 1.629/0.839/9.612/0.942 and 1.281/0.704/8.231/0.754. Totals averaged 12.989 to 11.996. Small sample, no delivery time guarantee.

## P15 Derive external vocabulary from declarations

Share the alias collector and exact identifier check between Lib layout and shared product/test consumers. Read the real public declarations once per verifier process. Layout fixtures derive names from their own in-memory inputs so fixture mutations stay observable. Retain independent family and call checks for operations with no alias, direct Atomic ownership, and the assembler MEM_ distinction. App mirror policies remain separate. No generated allowlist or checked-in copy of the API.

Exercise an invented future SDK alias, readlink, QueryPerformanceFrequency and LARGE_INTEGER, plus comments, literals and a legitimate prefixed reference. The full-string alias search took 1.744 s on the isolated test corpus. Filtering distinct identifier words took 1.002 and 1.084 s. All four isolated scripts with expanded coverage passed in 12.733 s. This adds checks and does not establish a net speedup over P14.

## P16 Paired platform contracts

Read-only consumers reviewed at SoftPC 6d2a072a, NXVM c1d9eaf3e and NTVDM64 0ec2649f61. SoftPC and NXVM xasm32 bounds tests consume protected pages through both native mappings. The NXVM WHP executor fixture includes the Windows memory header without direct virtual-memory aliases. NTVDM64 has an older Types layout including native test aggregates. Keep the OS vocabulary in Types, not a test-only or application header.

Configuration requires matching scalar, clock, file, memory, process and sync header names on both hosts. The fixture removes and restores each Memory counterpart independently. No new Linux implementation, Linux build, foreign repository input or production change. Four isolated checks passed in 12.854 s.

### Seven-area review from 6d2a072a

1. P14 measured fewer repeated scans. P15 and P16 extend coverage. No runtime or overall delivery speed claim.
2. Production C complexity unchanged. Changed CMake files contain 145 decision/loop statements versus 141 before (if, elseif, foreach, while). Functions/macros 9 to 13. This is a script count, not a C complexity score.
3. One new pair verifier shared by configuration and negative fixtures. No new target or SDK binding.
4. Changed CMake files including test probes went from 921 to 989 lines. No extra C source, duplicate interface or stored symbol list.
5. Lib owns the checks. No reverse edge, external dependency, mirror change or runtime edit.
6. Existing failure classes retained. Initial run 16977-18517 caught an invalid verifier filename and an alias diagnostic for the header assert.h. Corrected both, preserving the original include diagnostic. All four targeted checks passed before repeating full qualification.
7. Reused existing targets and fixtures. Windows full from Lib run 17170-30081, passed {'checks': 20, 'unit': 193, 'integration': 19}. Seconds {'configure': 1.978, 'build': 2.778, 'rebuild': 2.395, 'publish': 1.612, 'tests': 25.385}. Two timestamp builds and releases, INIs unchanged. SHA-256 03f63bb07c373487b2e2c2f5b8f037dd86e758d4b76ee35f01036643b5855210. The identifier rules cover direct alias and typedef forms plus reserved families, not arbitrary preprocessor expansion.
