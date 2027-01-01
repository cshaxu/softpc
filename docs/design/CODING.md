# Source Layout

See [Coding Rules](../rules/CODING.md) for source change requirements.
The current source tree follows the [include ownership map](ARCHITECTURE.md#include-ownership).

```text
src/
  app-softpc/
    sb_config_interface.h                        Sound Blaster resource values only
    product/
      main.c, config.c, composed_machine.c, extensions.c, firmware.rc
    softpc.new/
    compat/
      original host callback C/H files and port ABI support
      {bios,ccpu,cmos,devices,system}/
    machine/
      machine backend, driver, input, debug, snapshots and vm_interface.h
    cvidc/
      old/           XP reconstruction witness
      new/           build inputs for both guest CPU profiles
  emulator/
    product/     neutral monitor, composition and session lifetime
    control/     cooked logical Console, line requests and output
    session/     neutral control FIFO, reduction and presentation policy
    snapshot/    optional Machine stream adapter for Storage files
    machine/     generic executor, lifecycle/input queues and capture requests
  x86-debug/{xasm32,product}/
    shared x86 assembly and debugger
  ibmpc-product/
    shared PC command/hotkey policy and session composition
  kvm/{types,base,console,window,session}/
    frontend values, shared mechanics, two leaves and presentation lifetime
  lib/{types,base,ini,console,console-broker,window,storage,audio}/
    canonical shared platform implementation, delivered for exact NXVM adoption
    audio/pcm/  copied PCM stream and selected native backend
    audio/midi/ complete MIDI messages and selected native output
```

Directories appear only in their admitted migration task.
Emulator never contains win32/linux directories or platform-selected source.
Its independent source verification lives with the Emulator corpus; unit tests
live in test/emulator, never src/emulator/test. Lib tests and their fixtures live
in test/lib. KVM, x86-debug and ibmpc-product have matching src/test
directories, an independent CMake entry, boundary checks and manifest.
The ten portable source/test directories outside the Windows host pair use C11 with extensions disabled in
both standalone and embedded builds. GNU/Clang shared builds use
-Wall -Wextra -Wpedantic -Werror. This owner-approved shared-corpus baseline
supersedes the general standalone C17 rule only for these ten directories.
App/Core retain their existing language settings. Package-local build settings
do not propagate warning policy or a new language requirement into the x86.
Only Lib provides the underlying platform implementation.
Shared `lib/types` is header-only. Its top level contains emulator C/compiler
vocabulary; explicit `win32/` and `linux/` headers group external platform
declarations by purpose. Emulator types headers never select an OS. Only the
owning component's corresponding platform implementation imports these
platform headers. Compiler selection for atomic primitives remains permitted.
Other components' `win32/` and `linux/` directories are implementation-only.
Cross-component declarations belong in root `*_interface.h` files, never in
platform directories or root headers forwarding to platform implementation.
`app-softpc/softpc.new` contains the selected repository-owned recovered-source
subset moved from the former baseline tree. T92's fixed XP SP1 necessary subset
is the routine comparison reference; the original OpenNT ledger remains
historical lineage. The physical mirror keeps original names. C-VID rule units use the
[template layout](../../tools/mvdm-templates/README.md). The root
`checks/xp_mirror` test verifies all current bodies against the reviewed
manifest without reading an external repository. Source-selection ranges and
local repairs remain separately recorded. The template round-trip gate owns
the 34 expanded identities. The remaining 442 bodies stay in the mirror. Wholly host-specific endpoints may be intentionally absent. Retained files are
C/H/ASM, required modern build configuration, and selected BIOS/VGA/CMOS
firmware only. Historical object,
library, and other compiler intermediate files are forbidden. Narrow,
mechanical compiler, declaration, calling-ABI, and pointer-representation
corrections live as reviewable source diffs at their affected points. No build-time patching of C/H files is permitted.
The C-VID target expands explicit templates into the configuration's
generated/cvidc directory before both CPU targets. The original tree is
only a witness. Count every path in the original/new union exactly once
under the [template comparison rules](../../tools/mvdm-templates/README.md#comparison).
Do not also count expanded files. `app-softpc/compat` owns original host
callbacks and larger functional adaptations. `app-softpc/machine` owns the injected SoftPC
driver, guest-input/frame conversion, debug adaptation and diagnostic trace.
`app-softpc/product` owns SoftPC configuration, private machine composition,
resources and snapshot policy. `lib/ini` parses records and `emulator/snapshot`
adapts optional file streams. Shared `ibmpc-product` offers optional floppy commands and owns the
X86 CLI/hotkey policy and delegates composition to `emulator/product`; it receives an already
composed machine/driver lifetime and two UI choices, never a SoftPC config.
Emulator Product owns entity assembly, event wiring, the blocking session run
and teardown; it does not interpret machine configuration. Main loads config.
Only app-softpc/product/composed_machine.c may include machine/vm_interface.h; no shared X86 file may include Compat
or MVDM, and no other X86 file may include VM. VM's public header exposes only
copied options, opaque identity and existing Emulator/Lib contracts. Compat
does not depend on app, VM or Emulator. Historical same-name replacement headers
remain isolated; no generic compat wrapper layer is retained. `emulator/machine` owns the one generic
executor, lifecycle/input queues, run generation and capture requests. Within KVM it depends only on `kvm/types`.
Product composes the KVM Base publisher and binds its readers to KVM.
`emulator/session` owns the control FIFO,
completed-fact reduction, prompt scheduling and Broker handoff and dispatch to Machine, Control and KVM.
`lib` owns platform mechanics, copied controls/input and bounded frame exchanges:
mailbox, host input normalization, action registration, console/window loops,
routing, geometry, capture, clock, synchronization, and storage. It never
owns a project runtime, machine, renderer, product input queue, guest-input
mapping, lifecycle, or hotkey meaning.

## Test Ownership

X86 tests are classified by ownership: test/app-softpc/product covers configuration
and App-specific extensions; test/ibmpc-product covers shared commands, keys and
composition; test/app-softpc/{machine,compat,softpc.new} covers concrete
machine, compatibility host and recovered-mirror units; test/integration/app-softpc covers composed worker, command, snapshot,
frame and package flows. CTest names retain their owner path; labels identify
the owner and execution class, not a claim that every test labelled unit is
isolated. X86 fixtures and
checks live beside their owner: test/integration/app-softpc/machine_fixture.c/h is the
single product driver/Emulator assembly fixture, snapshot orchestration is in
test/integration/app-softpc, and x86 static gates are in tools/checks. Test execution is summarized in test/README.md.
The reusable test/lib, test/kvm, test/emulator, test/x86-debug
and test/ibmpc-product packages exclude App-owned fixtures.

All unit directories mirror their source subcomponent owners; App has no extra
unit/ layer. Mirror tests retain their base/ and host/ owner paths. App-wide
fixtures remain at test/app-softpc scope. The six shared suites register units only.
`test/integration/app-softpc/` owns both the native desktop and audio
drivers and the composed application workflows.
Apply [unit test correspondence](../rules/CODING.md#unit-test-correspondence)
to every case. Integration directories cover joint workflows and cases
requiring real host devices, desktop interaction or real external media.
Disposable files and controlled
threads are legitimate unit-test resources. Package-wide CMake, manifests,
verifier scripts and negative fixtures remain at package scope.

Root CMake assigns all `src/app-softpc/machine/*.c` to `app-softpc-machine`; other targets link it
instead of copying its implementation list. The original machine OBJECT
groups remain intact. The build-ownership gate checks actual target source
membership and VM completeness at configure time; its negative tests reject
duplicate/foreign source ownership. x86 include gates check reverse
dependencies across the seven owners (including the three Core children),
including relative paths. Only same-owner white-box probes can use private
implementation contracts. Production consumers use the VM public boundary.

## Build Output Layout

The complete `build/` tree is ignored. Only `build/.ccache/` and
`build/.ninja/` persist across completed work. Shipped Ninja presets use
`.ninja/gcc-x86-release/`, including OBJ/archive,
CMake metadata and Ninja dependency/log state. Optional ccache uses the same
build tree. Native ccache arguments pin its data and temporary directories
beneath `.ccache/`, bounded to 5 GB, without starting CMake per object.
With Ninja and GCC 16 or newer, ordinary machine tests use one SPC386
and three SPC486 incremental LTO caches per compiler version. Each cache
has a single-writer Ninja link pool. The two wrapped CPU profiles and the
product DLL retain private caches. MinGW lacks cache locking. Run one
build at a time per tree.
Configure requires Ninja trees below `.ninja/` but does not prescribe
custom compiler/configuration names.
No user-wide cache is a build
dependency. Makefiles builds and all other children are task-owned disposable
work, not alternative retained caches. No M/T/S/P trees or raw evidence may be
hidden under the two reusable roots. Cleanup and closure checks follow
[Execution Rules](../rules/EXECUTION.md#changed-path-accounting-and-build-hygiene).
The only user-facing package is
`assets/binary/`: `nxvm32.exe` with softpc32.dll and its adjacent fixed
`nxvm.ini`. That INI may use absolute paths or paths relative to
`assets/binary/`; the supplied default uses `../media/`. Reusable guest media
belongs in `assets/media/`. The fixed original ROM set remains embedded from
its source-mirror location `src/app-softpc/softpc.new/roms/`; no external-ROM asset
contract exists.
Repository-root executables and sibling `build-*` directories are forbidden.

The GNU package presets explicitly select Release with `-O3 -DNDEBUG`,
including when reusing an existing build cache. Tests separately undefine
NDEBUG so their operations and assertions remain live in optimized builds.

## Qualification

Run from a Git checkout with the [package tools](../../README.md#build)
and Node.js. Stage newly added documentation by exact path for link checks.
The Windows entries select the CMake and CTest 4.4.1 pair before configuration.
Use a single writer for the shared Ninja tree. Read the printed run directory
for tool versions, build logs, exit status and applicable test plans and results.

| Command in tools | Result |
| --- | --- |
| `build.cmd --no-pause` | Publish the product to assets/binary only. |
| `build.cmd test --no-pause` | Build the candidate and publish local test executables to assets/test. |
| `build.cmd all --no-pause` | Both local packages, no test execution. |
| `test.cmd L0` | Independent shared units and their gates, without local fixtures. |
| `test.cmd L1` | Nonshared units and repository checks. |
| `test.cmd L2` | Product integrations. Combine distinct levels, e.g. `L1 L2`. |
| `test.cmd small` or `test.cmd unit` | Reuse or refresh tests and candidate, run unit and checks. |
| `test.cmd integration` | Same selection as L2. |
| `test.cmd` or `test.cmd full` | Same build, entire inventory without product installation. |
| `delivery.cmd small` | 小全套 · One cached build, two releases, unit and checks. |
| `delivery.cmd` or `delivery.cmd full` | 大全套 · One cached build, two releases and entire inventory. |

Test project contracts only. Do not create test cases for Git, CMake,
Ninja, Node, command shells, OS components or other third-party tools.
Use those tools to build, run and observe the actual project. Keep external
tool selection and real release, source and artifact checks in place.

L1 retains repository gates. Check documentation links and governance only
when Markdown changes in the working tree or index, including new files.
For a committed documentation review run both scripts directly. Use the
build's generated C-VID units for digest, storage and marker checks. Replay
the historical templates only for changes to their inputs, renderer, ledger
or checks, or for a full tool audit. Never repeat a completed build check
in the test stage of the same run.

Tool regression probes follow staged, unstaged
and untracked changes to their owners. Changes to the shared selector or
root build definitions enable all probes. For an already committed change,
set `SOFTPC_ALL_SELFTESTS=1` before qualification to include every project
probe. CI includes them automatically. The run report lists omissions
separately. Never count an unselected probe as a pass.

Delivery reuses the Ninja graph only when its cache and graph predate the
last test package and the current input digest and Node binding match.
Otherwise run the preset configure step. Ninja still checks dependencies
and refreshes both timestamp objects. Without configure, the source gate
checks Base signatures. No standalone package or extra result cache is needed.

The generated assets/test package is local to the checkout and Ninja tree.
It is excluded from Git. Publish one copy per target, including helpers,
then replace the manifest. Validate inputs, coverage, commands and executable
digests on reuse. A partial refresh cannot claim a larger scope.
Only application programs are published. After the build and any required publication,
prepare only the selected local fixtures. Check prerequisites once when needed.
After setup, one four-slot CTest invocation schedules all selected work.
Before queuing, match the generated executable list against the same
in-memory CTest inventory used for selection. For a standalone audit run
`node tools/checks/test_registration.mjs ctest BUILD_TREE`. Charge inventory,
selection, media precheck and local preparation to setup. Report L1 units
and repository checks separately and together using their combined time span.
Repository gates and independent L0 tests can fill available slots while
local tests run. Enter the original CTest package directories in place.
Keep original work directories, properties and commands. An L0-only
invocation remains independent. Any failed case blocks qualification.
The [host launcher](../../tools/test-launcher/README.md) runs CTest on a private desktop.
A separate launcher isolates each desktop case. The two Broker geometry
drivers need hidden native console windows. Other GUI drivers use windowless
consoles so their first window can show normally. The loader and cross-process
scripts pass the same launcher to each native invocation. The host bootstrap
selects its own compiler and never ships in either product directory.
Local cases have private run directories. CTest admits L1 application units before L2 without a
completion barrier. Each test uses one slot. Preserve resource locks and
timeouts. Verify application starts and exact JUnit membership per phase.

For bounded changes Codex passes `--from OWNER` with the innermost
changed owner in [build order](../../tools/layers.txt). Use, for example,
`Build.cmd --from app-softpc --no-pause`, `test.cmd small --from emulator`
or `delivery.cmd full --from ibmpc-product`. This selects the changed owner
and its consumers within the requested tier. Use `--from lib` for INI
and `--from emulator` for Snapshot. Select `--from exe-nxvm` for host
changes. Class B changes skip the host suite. Repository checks accompany L1 and are counted separately. Excluded
tests do not count as passes. A changed inner tree or pending provider
build stops the command. Prepare missing providers explicitly before retry.
Global qualification still applies to changes to the qualification system
itself and to final T closure. Each product entry supplies its own compiler timestamp.
Delivery builds both images and the selected tests in a single cached pass.
Each marker must belong to that pass and precede or match its object.
Check the compiler literal within that interval at whole-second precision.
Qualification checks timestamps using the same object and image bytes as
the digests. Product-only builds check both images in one CMake invocation. Read
test inventory after the last build so CTest can resolve new executables.

For separate phases call `delivery.cmd build`, then
`delivery.cmd publish run-N-N` with the build run name, then
`delivery.cmd test run-N-N [small or full]` with the **publish** run name.
Set `--from` at build time. Later phases inherit that scope.
Omitted scope means full.
Reusing a phase requires the same Git base, inputs and compiled product.
Close both installed executables before publication. A failure in either
independent transaction stops qualification. Preserve interrupted journals.
With the corresponding destination and transaction directories as absolute
paths, run `cmake -DDEST=... -DWORK=... -DRECOVER=ON -P tools/Publish.cmake`.

### Git handoff

A successful delivery leaves a pending file list and test report. It never
stages, commits or pushes implicitly. Review the full diff and untracked
content. Require an authorized explicit task path list (both sides of any
rename) and a task message. Stop on unrelated staged changes or mixed
ownership in any selected file. Complete the evidence and stage only those
paths with `git add -- PATH ...`. Use the technical delivery run name for
review, the reviewed Git tree ID for commit and the resulting full commit
ID for push. Inspect every hunk before authorizing that tree.

```bat
tools\delivery.cmd review run-N-N PATH ...
tools\delivery.cmd commit run-N-N TREE "MESSAGE"
tools\delivery.cmd push run-N-N COMMIT
```

When both actions have explicit approval, use
`tools\delivery.cmd commit-push run-N-N TREE "MESSAGE"` after review.
It reads the new commit ID, rechecks inputs, the built product and both
published files after commit, then runs the same push checks. If push
fails, inspect the local commit before using the separate push command.

Use the same technical run name throughout. Push checks the remote branch
before and after updating it. Local verification alone does not complete delivery. After recording the evidence use the
[cleanup procedure](../rules/EXECUTION.md#changed-path-accounting-and-build-hygiene).

### Native prerequisites and manual diagnostics

The background preset `ctest --preset ninja-ccache-test-x86` includes unit tests, repository gates and background
integration tests. The live restart test starts at high priority (COST 100). Keep the guest deadlines and process CPU
idle bound unchanged under parallel load. The preset
excludes native desktop and audio tests. To include the latter, keep an interactive
Windows desktop or RDP session connected with the required audio/MIDI devices
available. The native package test runs two successive children with overlay media.
The hidden geometry child covers compact takeover and normal restart in the
same process. The windowless console child checks the first visible KVM window
and the GUI lifecycle. Both run under the pinned headless-run v2.0.0 x64 supervisor:

```bat
cmake -P tools/Headless-Run.cmake
```

For offline use, pass `-DOFFLINE=absolute/path/to/headless-run.exe` before `-P`,
or set `SOFTPC_HEADLESS_RUN` to a local copy. Both paths verify the same digest.
Before full qualification publish the same fresh candidate to both
destinations. Distinct targets with independent transaction directories
run in parallel under separate destination and transaction locks. Join both
before testing. Check each hash, INI and NUL-terminated timestamp against
the fresh object proof before and after tests. A prior image can share the
same second. Only the verified candidate determines the installed contents.
Standalone publication consumes the build proof. The test phase owns the
test package and inventory check. The package smoke test verifies its
supervisor at use. Review and commit compare binary qualification digests
and Git blob IDs from one read per file in each phase.
Run the entire inventory once with Kitware 4.4.1.
CTest serializes native suites with one shared lock while independent
background cases run. Keep the four-slot limit.

```bat
ctest --test-dir build/.ninja/gcc-x86-release -j 4 --output-on-failure
```

For a native-only rerun select `-L "desktop|native_audio" -j 1`.
Compare the completed test names with the inventory from
`ctest --preset ninja-ccache-test-x86 -N` for the background set and
`ctest --test-dir build/.ninja/gcc-x86-release -N` for all cases.
Report unit, integration and checks separately, including retries.
Keep native tests on a reserved desktop with working audio. Run the
standalone shared suites unfiltered. Capture command output
and use hidden Start-Process helpers without hiding the renderer under test.

The preserved SoftPC baseline contains source, headers, scripts, and runtime
resources only. Checked-in or newly generated object files, libraries, and
other compiler outputs do not belong beneath `src/`; rebuild them in `build/`.
