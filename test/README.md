# Test ownership

| Directory | Owner and purpose |
| --- | --- |
| [lib](lib/README.md) | Independently reusable Lib tests and fixtures. |
| [emulator](emulator/README.md) | Independently reusable neutral Emulator tests and fake machine. |
| [x86-debug](x86-debug/) | Independent debugger and assembler tests. |
| [x86-ibmpc](x86-ibmpc/) | Independent PC entry, command and keyboard tests. |
| [app-softpc](app-softpc/) | SoftPC configuration and owner-local `machine`, `compat`, and preserved `softpc.new` unit tests. |
| [lib/integration](lib/integration/) | Native Console, Window and MIDI checks owned by the standalone Lib suite. |
| [integration/app-softpc](integration/app-softpc/) | SoftPC composed command, worker, frame, snapshot, shutdown and package flows. |
| [../tools/checks](../tools/checks/) | Repository source, build, package and documentation boundary checks. |

Root CMake registers every suite. Public CTest names begin with their actual
owner path (`lib`, `emulator`, `x86-debug`, `x86-ibmpc`,
`app-softpc`, `integration`, or `checks`) and retain
any nested test directory. Native Lib cases live in `lib/integration`.
For App tests `app-softpc/` denotes unit ownership and `integration/app-softpc/` denotes
the integration execution class. Labels identify
the test owner and execution class. Unit tests must not acquire host audio
devices or depend on an interactive desktop/session. Real-host checks belong
to integration and carry `native_audio` or `desktop`. App non-audio tests use
App-owned PCM/MIDI memory sinks at existing Lib APIs; audio contract tests
retain their own scripted sinks and failure injection.
Self-contained tests create disposable media in their build working directory.
Only `runtime_restart_boot_smoke` reads the fixed installed image;
`package_smoke` exercises the matching packaged EXE and owner configuration.
They use non-mutating media modes; tests must not overwrite supplied media/INI.

The root build runs the CPU-profile, BIOS-access and machine units against
both SPC486 and SPC386 on x86. The 386 test archive uses
the same source lists without the SPC486 extension. Product and integration
targets always use SPC486; shared component suites need no CPU variants.
The profile fixture executes actual instruction dispatch, checks CR0.WP/TLB
transitions and observes accepted/rejected NPX interrupt acknowledgements.

`integration/app-softpc/machine_fixture.c/h` assembles one SoftPC driver and Emulator machine
for four worker, boot and snapshot tests. It owns only these two test objects; callers own
the original machine. Tests call Emulator directly after assembly. It is not the
neutral fake machine from test/emulator and is not part of any reusable corpus.
`integration/app-softpc/snapshot_cross_process.cmake` orchestrates disposable save/load
processes using the existing snapshot transaction test.

Configure with `cmake --preset mingw-gcc-x86-release`, then build with
`cmake --build --preset tests-x86`. `ctest --preset test-x86`
excludes `desktop|native_audio` and is safe for background work.
Run native audio integrations explicitly with `ctest --test-dir <build> -L
native_audio --output-on-failure`; missing capability is not playback proof.
`test-desktop-x86` requires reserved desktop access;
never use an unfiltered invocation while the owner is using the desktop.
List exact cases with `ctest --preset test-x86 -N` or the desktop preset.

The old unregistered direct-slice and Setup diagnostics are retired, not
supported runners. Their source and historical evidence remain in Git; no
registered test was removed. Full ownership and build policy belongs to
[Source Layout](../docs/design/CODING.md).
