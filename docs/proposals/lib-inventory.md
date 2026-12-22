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
