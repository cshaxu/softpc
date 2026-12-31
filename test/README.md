# Test ownership

| Directory | Owner and purpose |
| --- | --- |
| [lib](lib/README.md) | Independently reusable Lib tests and fixtures. |
| [kvm](kvm/README.md) | Display, input, worker and frontend tests. |
| [emulator](emulator/README.md) | Independently reusable neutral Emulator tests and fake machine. |
| [x86-debug](x86-debug/) | Independent debugger and assembler tests. |
| [ibmpc-product](ibmpc-product/) | Independent PC entry, command and keyboard tests. |
| [exe-nxvm](exe-nxvm/) | L0-0 host units, manifests and service exports. |
| [integration/exe-nxvm](integration/exe-nxvm/) | L1 backend loader scenarios. |
| [dll-softpc](dll-softpc/) | SoftPC configuration and owner-local `machine`, `compat`, and preserved `softpc.new` unit tests. |
| [integration/dll-softpc](integration/dll-softpc/) | Native MIDI, Console, Window and frontend checks plus SoftPC command, worker, frame, snapshot, shutdown and package flows. |
| [../tools/checks](../tools/checks/) | Repository source, build, package and documentation boundary checks. |

Root CMake registers every suite. Public CTest names begin with their actual
owner path (`lib`, `kvm`, `emulator`, `exe-nxvm`, `x86-debug`, `ibmpc-product`,
`dll-softpc`, `integration`, or `checks`) and retain
any nested test directory. The six shared test packages contain only
units and non-interactive checks.
For App tests `dll-softpc/` denotes unit ownership and `integration/dll-softpc/` denotes
the integration execution class. Labels identify
the test owner and execution class. Unit tests must not acquire host audio
devices or depend on an interactive desktop/session. Real-host checks belong
to integration and carry `native_audio` or `desktop`. App non-audio tests use
App-owned PCM/MIDI memory sinks at existing Lib APIs; audio contract tests
retain their own scripted sinks and failure injection.
Self-contained tests create disposable media in their build working directory.
The restart boot test and both package smoke cases use the installed
Win3.1 image. The package tests run the build-tree host with its SoftPC module with a
generated overlay INI. They do not exercise the owner's package INI.
Keep supplied media and configuration unchanged.

The root build runs the CPU-profile, BIOS-access and machine units against
both SPC486 and SPC386 on x86. The 386 test archive uses
the same source lists without the SPC486 extension. Product and integration
targets always use SPC486; shared component suites need no CPU variants.
Machine sets up the CPU and runs guest code. The quick event, 8042,
x87 and bit-index cases register under their original owners in
`softpc.new/base` on both profiles. The IRQ case observes CPU delivery
through Machine and delegates PIC and keyboard stimuli to the device fixtures.
The profile fixture executes actual instruction dispatch, checks CR0.WP/TLB
transitions and observes accepted/rejected NPX interrupt acknowledgements.

`integration/dll-softpc/machine_fixture.c/h` assembles one SoftPC driver and Emulator machine
for four worker, boot and snapshot tests. It owns only these two test objects; callers own
the original machine. Tests call Emulator directly after assembly. It is not the
neutral fake machine from test/emulator and is not part of any reusable corpus.
`integration/dll-softpc/snapshot_cross_process.cmake` orchestrates disposable save/load
processes using the existing snapshot transaction test.

Use the [qualification recipe](../docs/design/CODING.md#qualification)
for the cached build, background suite and serial desktop and audio tests.

The old unregistered direct-slice and Setup diagnostics are retired, not
supported runners. Their source and historical evidence remain in Git; no
registered test was removed. Full ownership and build policy belongs to
[Source Layout](../docs/design/CODING.md).
