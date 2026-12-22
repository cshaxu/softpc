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
