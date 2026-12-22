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
