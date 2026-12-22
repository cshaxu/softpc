# Lib component inventory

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
