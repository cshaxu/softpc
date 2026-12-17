# Windows 1.01 startup diagnosis and repair

Archived at the original decision point. See the [T85 closure](M9-T85-completion-audit.md).

## S14 shared IBM PC Product adoption

The owner retains optional `serial_output=` and `printer_output=`. SoftPC App
parses its configuration once, then composes an opaque private machine lifetime
with a complete Common driver and separately composes the two UI choices
(`display`, `console_control`). Product receives neither a configuration path
nor a configuration/request structure: it only consumes those two already
composed values to create Common Machine, Session and UI. This is not a
SoftPC-global cache or a second parse.

Owner admits T85 S14 to freeze and exactly import the current read-only NXVM
eight-package corpus, then adopt its `ibmpc/product` layer for SoftPC. The
shared Product becomes the sole owner of common monitor lifecycle commands,
debug entry, keyboard hotkeys, Common Machine/Session/UI composition and
teardown. SoftPC retains only its `softpc.ini` loader and path policy, its VM
machine-composition adapter, PE resource, and an App extension for the approved
snapshot/floppy commands. The shared monitor prompt remains `> ` and its
approved generic help heading remains unchanged. Product owns the fixed
monitor preamble: App supplies only its identity line, then Product prints
`Built on <compile-date> <compile-time>` with a blank line before and after it
before opening the help menu. This is fixed presentation, not an App-provided
startup-text/configuration seam.

The import freezes a complete path/SHA-256 ledger from NXVM’s mutable but
read-only worktree before copy. Its eight source/test roots must match that
ledger exactly after import; no NXVM directory may become a build/runtime
dependency. SoftPC Product code is then reduced by removing its duplicate
command, keyboard and composition implementation rather than retaining a
compatibility forwarding path. The extension may parse only the commands that
the shared Product explicitly reports as unrecognized; it cannot override
lifecycle, debug, help or hotkeys.

The required evidence is exact corpus comparison; x64/x86 Release packages;
isolated eight-package suites; background full regression; focused Product
command, hotkey, snapshot and media tests; and source/DAG/documentation gates.
Both package EXEs are refreshed. User INI, guest media and snapshots remain
untouched. A complete P is pushed and awaits owner validation; this admission
does not close T85.

### S14 delivery record

SoftPC now enters the shared `ibmpc/product` through two App-composed values:
an opaque private machine lifetime with its complete Common driver, and the
two-value UI choice.  The former SoftPC-local command, keyboard and Common
composition implementation is deleted.  The shared Product owns the monitor,
Debug, hotkey policy and Common Machine/Session/UI lifetime; SoftPC retains
only private INI/path handling, private machine construction and the
snapshot/floppy extension.

The current NXVM comparison is exact for `src/{lib,common,x86}` and
`test/{lib,common,x86}`.  `ibmpc` differs only at the admitted Product/App
composition receivers and their manifests: SoftPC replaces NXVM's private
factory/request/INI seams with the composed-machine/UI handoff and retains the
SoftPC command grammar and extension.  No NXVM directory is a build or runtime
dependency.  A MinGW x86-only test declaration explicitly selects the Console
entry point for the imported `ibmpc.command` smoke; it has a C `main()` but
links native Window libraries.

Dual Release builds and background tests excluding the existing native desktop
label pass: x64 476/476 and x86 476/476.  Product command, composition,
entry, corpus and manifest tests pass on both widths; source/DAG/boundary and
documentation gates pass.  Package EXEs are refreshed.  This is the executor
delivery record; T85 remains open awaiting owner validation.

### S14 P2 startup-preamble correction

The initial S14 import accidentally reduced the historic monitor preamble to
the identity line. Restore the stable Product-owned sequence
`<identity>\n\nBuilt on <date> <time>\n\n<help>` directly in the shared entry
path. The definition ABI remains unchanged: App continues to supply only the
identity, composed machine and composed UI values. Rebuild both packages and
run the entry/Product smoke coverage before pushing the corrected P.

Delivered P2 changes one Product source path and its manifest record; no App,
Common, Lib, Core/Compat, configuration or public ABI path changes. The x64
and x86 Release package targets both rebuild successfully. On each width the
focused Product/boundary set passes 5/5 (`softpc-product-boundary-negative`,
`softpc-command-provider-smoke`, `ibmpc.command`, `ibmpc.entry`,
`ibmpc.manifest`), and `ibmpc-verify` passes its manifest and DAG checks.

### S14 P3 initial snapshot-load correction

The App-owned snapshot extension receives Common's original machine state,
whereas the retired SoftPC command adapter had already translated monitor
`INIT` into its command-level stopped condition.  Its first implementation
accepted only `STOPPED`, so a valid initial `load` was rejected and its fallback
wording incorrectly called INIT “paused”.  Restore the original command
contract locally: `load` accepts `INIT` and `STOPPED`, rejects `RUNNING` and
`PAUSED`, and relies on the existing Common Machine load completion to reach
`PAUSED`.  Add a provider smoke that sends `load` in INIT and proves it reaches
the state-reader path.  No Common, Lib, shared Product, Core/Compat, ABI or
configuration change is required.

Delivered P3 changes two App-owned C paths: the extension admits `INIT`, and
the existing real provider smoke proves that an INIT load of a missing file
reports the reader's `Cannot load machine state.` result rather than a paused
state rejection.  Both Release packages build; the focused Product/boundary
set passes 5/5 on x64 and x86, and documentation governance passes.

## S16 shared Product ownership and teardown coverage

S14 exposed two distinct ownership mistakes.  First, `src/ibmpc/nxvm/` and
the paired `test/ibmpc/product/{ini,composed_machine}_smoke.c` encode NXVM INI
and startup semantics, not IBM-PC Product semantics.  They are removed from
SoftPC's shared IBM PC roots, including their CMake target and manifest entries.
NXVM must later move the same code to its App-private layer and remove it from
its shared roots; until then this intentional removal is the sole recorded
SoftPC/NXVM IBM-PC corpus delta.  SoftPC neither builds nor runs the adapter.

Second, `vm_app_destroy()` still owns ordered shutdown and retry semantics, but
S14 removed their direct proofs.  Restore the focused shared composition cases
for machine shutdown failure, UI-destroy failure, machine-destroy failure, and
the two UI-binding cleanup paths.  Each must prove that a failed destroy
retains the live dependency graph and a subsequent retry completes exactly
once.  Restore the separately App-owned presentation shutdown integration smoke
under `test/app-softpc/integration`; it validates real Session/provider failure
handling and must not be misclassified as a shared Product unit test.

No production behavior or API changes are admitted.  The finite sweep is all
references to `nxvm_`, `vm_app_ini_`, `NXVM.ini`, `ibmpc-nxvm-adapter`, retained
fixture failure fields, and the former integration test target.  Qualification
is x64/x86 Release package builds, focused restored tests, the IBM-PC suite,
background product regressions, manifests/DAG/dependency gates and documentation
governance.  Package EXEs may refresh only after all required proof passes;
user-owned INI, media and snapshots remain untouched.

### S16 delivery

The ten NXVM-private production/test paths, their shared adapter target and
their manifest records are gone from SoftPC's IBM PC corpus.  The resulting
intentional NXVM delta is limited to those paths and must be eliminated upstream
by moving them into NXVM's App layer, not by restoring them here.  The shared
composition smoke again proves shutdown, machine cleanup, UI cleanup and
binding-cleanup failure retention followed by exactly-once retry.  The
App-owned presentation-shutdown smoke again drives the real Product entry,
Session and SoftPC composition with a fake UI for exit, Console failure, KVM
delivery failure and terminal UI teardown failure.

Both Release package EXEs built.  Focused restored proofs pass on x64 and x86;
the complete x64 IBM PC suite passes 174/174.  The owner redirected work before
the independently compiling x86 whole-suite/background phase completed, so S16
does not claim that unrun qualification.  Manifest and IBM PC dependency gates
pass on both widths.  This is an owner-directed S closure, not a claim that
the interrupted full test phase passed.

## S12 current NXVM corpus refresh and four-suite verification

Original owner request: 没关系，没关系，你可以准入一个新的 S 任务，把 NXVM 的所有有差异的部分导入进来，然后再跑这个测试，四个测试。
Baseline: SoftPC `4c36853c`; NXVM https://github.com/cshaxu/nxvm.git at clean
`a397b925c48b629908869d295dfd97316acb6b8f`. The owner supersedes the former
dirty capture with a complete byte-exact eight-package import from this clean
revision. Record an ordered path/SHA-256 fingerprint and eight manifest hashes
before and after copying. The upstream tree is a copy source only, never a
build/runtime dependency. Existing shared notices and source provenance are
preserved; no new guest assets or license terms enter scope. S11's completed
technical delivery is archived for this owner-directed continuation, without
claiming manual acceptance.

Pre-import scope is every path beneath src/{lib,common,x86,ibmpc} and
test/{lib,common,x86,ibmpc}, plus their shared test registration/boundary
scripts. The exact count is measured from the clean revision before delivery.
Reviewed x86 changes cover CPU reset-visible state, resident shutdown, NMI and
interrupt shadows, exception delivery, decode/address/stack/host-arithmetic
safety and source-backed timing. IBM PC distinguishes ending the host run from
injecting a guest stop and now proves media release on close failure. Test
fixtures and positive/negative gates accompany those contracts. They affect the
shared emulator only: SoftPC continues to link its original CPU/device
implementation, plus existing x86 debug/xasm32 tools. No shared Core/IBM PC
executor is linked into SoftPC's product.

Pre-change estimate, metadata excluded: production eleven units approximately
+1108/-958, net +150; tests/build approximately +6200/-1850, net +4350.
This is exact import, not a local simplification or second hardware owner.
Recalculate against the frozen bytes before final accounting; upstream work
can change until captured, so do not treat this estimate as a final result.

Finite ledger: every frozen path has one of unchanged-exact, import-exact,
new-upstream-path or upstream-deletion dispositions. Receiver is its package
manifest, inward dependency gate, strict dual build and full package test suite;
changed CPU classes additionally have decode/address/stack/arithmetic and
interrupt/shutdown tests. Completion requires path sets and raw byte hashes
for all eight packages, not only matching manifest declarations. No local shim,
variant, weakened assertion or second production path is authorized.

Verification uses existing dual Release trees after configuration fully ends.
Run four explicit suites per width, excluding desktop: Lib, Common, x86,
IBM PC. Then run the product background regressions without rerunning shared
cases unnecessarily. Record desktop exclusions, Windows fake-platform versus
real platform limits and any failure; do not disguise failed verification with
retries. Existing EXEs are rebuilt/up-to-date; snapshot, INI and guest media
remain untouched. Preserve preexisting worktree changes. The ignored frozen
corpus, generated decoder JSON and owned negative-gate scratch are bounded and
removed after recording final fingerprint and review. Delivery commits/pushes
implementation and actual-change review, then waits for owner validation.

### S12 qualified frozen payload and incomplete latest-source delivery

The initial stable capture contains 853 files, 8,366,652 bytes. Its SHA-256
fingerprint is 73E8664B28374C814796A979510A1F6BED0A3ED2440B9BEB1BB668D434FC7CE8
over sorted path, space, uppercase raw-file SHA-256 lines joined by LF with
one trailing LF. Before/after upstream and copied hashes match. Eight manifests
and source/test inward dependency gates pass. Four unchanged roots are Lib and
Common source/tests; 13 source/metadata and 156 test/build/metadata paths import
exactly. Ten new test/check paths are included, no path is deleted. Actual
code accounting: eleven production units +1108/-958, net +150; 154 test/build
units +6201/-1852, net +4349. Four changed manifests are excluded from code.
No App, original mirror, generic helper, user configuration or media changes.

Both full Release builds pass. The first x64 build cannot open several output
test EXEs. No active matching process or read-only attribute is observed; a
single-target serial relink succeeds, then the unchanged full build succeeds.
The transient file availability cause is not established. No source workaround
or weakened test is used. Shared suite results are individually reported:

| Suite | x64 | x86 |
| --- | --- | --- |
| Lib | 48/48 | 48/48 |
| Common | 20/20 | 20/20 |
| x86 | 182/182 | 182/182 |
| IBM PC | 181/181 | 181/181 |

These are 431 distinct background cases per width. Five native desktop cases
are excluded. Supplemental product regression passes 45/47 per width, not
47/47: command-provider hits its existing 45-second limit after load/resume/
stop activity, and presentation-shutdown hits its existing 10-second limit.
Isolated unsandboxed x86 diagnostics repeat both failures, so neither concurrent
load nor sandbox confinement is an established explanation. The four shared
suites, product source and final product EXEs are unaffected; the link inputs
contain no x86 Core/CPU or IBM PC archive. Existing teardown debt remains,
with command-provider added as an observation needing a separate investigation.
No overall product-regression pass or failure fix is claimed.

Final upstream comparison discovers two later changes outside the initial
frozen ledger: test/lib/console_broker_display_smoke.c and its manifest. The
new native Console test is compiled on both widths, but remains desktop-owned.
Its source SHA-256 is 06FFDD7CA51F58D92DB7B1F9B1538F140CE558D70F4C0C17D90761C8E50B9AB1;
upstream's manifest does not match it. Three subsequent validations confirm
the mismatch. A temporary exact copy is withdrawn from the worktree/frozen
payload to avoid retaining an invalid corpus; no local manifest fork is made.
Initial Lib bytes and the eight valid manifests are restored. The latest
mutable NXVM corpus therefore cannot yet be reported fully synchronized.
S12 stops before committing/pushing a complete P and awaits upstream manifest
repair or an explicit owner choice of delivery boundary. All tested initial
payload changes remain staged, owner snapshot remains untouched, and T85 stays
open. The bounded frozen source is retained for continuation, not a build input.

### S12 clean-corpus delivery

The owner subsequently replaced the mutable capture with clean NXVM commit
`a397b925c48b629908869d295dfd97316acb6b8f`. Every path below the eight
declared source/test roots, plus `test/register.cmake`,
`test/verify_test_boundaries.cmake` and `test/verify_types_boundary.cmake`,
was copied from that immutable commit. A recursive path-and-SHA-256 comparison
was zero-difference immediately after the copy and again after qualification.
The two files which later differ from NXVM's *working tree* are uncommitted
upstream edits made after this capture; they are not part of the frozen commit
or this delivery.

Actual import accounting against SoftPC `4c36853c`, excluding package EXEs and
task records, is production +1512/-1252 (net +260) across 41 files and tests
+6699/-2307 (net +4392) across 174 files: +8211/-3559, net +4652, across 215
shared paths. This is a corpus replacement, not a SoftPC-local implementation
branch. User configuration, guest media and the preexisting snapshot edit are
preserved outside the commit.

Both package builds complete: `package-x64` and `package-x86`. Full background
CTest passes on both widths, 479/479 each, including Lib 33, Common 14, x86
176 and IBM PC 176 labelled cases. Native desktop tests remain excluded by the
presets. The package preset deliberately builds the deliverable only; the test
presets build every registered test executable before CTest, so no registered
case is skipped for a missing binary. The refreshed `softpc64.exe` and
`softpc32.exe` are delivery artifacts. S12 remains open pending owner manual
validation; this record does not close S12 or T85.

P1 `1f7383f4` contains the complete corpus import, qualification records and
refreshed dual package executables.

## S12 P4 parallel shared-test isolation

Admission follows full parallel (`-j8`) qualification: the shared registration
helper gives many independently launched tests the same working directory, so
fixed relative media fixtures can collide or contend for a file lease. Also,
the native Console display smoke correctly creates its own Console, but still
assumes that every host can expose a 120×30 viewport; a host whose maximum
visible height is 29 fails an environment assertion instead of testing restore
semantics.

The repair is deliberately test-only. `shared_register_test()` will configure
one unique existing working directory per target. This removes the shared
filesystem namespace while preserving all executable and test ownership. The
three tests that create/operate a real native Console or Window will use the
same CTest resource lock; no unrelated test will become serial. The Console
smoke will determine a legal viewport from the created Console's capabilities,
then compare restoration of that legal state rather than require a particular
host font/display geometry. The existing live-guest restart proof will reserve
the full requested CTest capacity, so its bounded Windows UI waits are not
made nondeterministic by unrelated CPU-heavy probes. It must retain the
existing failure-injection and history assertions.

Expected change is roughly 20–35 net test/CMake lines in
`CMakeLists.txt`, `test/register.cmake`, `test/lib/CMakeLists.txt` and
`test/lib/console_broker_display_smoke.c`, plus the Lib test manifest. No
`src/` path, public interface, product package or guest asset is authorized to
change. Qualification is fresh dual-width configuration, focused Console
display execution, and full x64/x86 `ctest -j8`; a passing serial run alone is
insufficient.

## S12 P5 latest eight-package import and full qualification

Owner admission: “可以，准入S任务完成本次导入和全repo测试验收（包括新发布2个exe)”。 Freeze the read-only NXVM source at
`8d7022ea85a3c656713f588db4ba1d9b2498a873`; its two modified MyNES package
EXEs are explicitly outside the payload. Copy every path in
`src/{lib,common,x86,ibmpc}` and `test/{lib,common,x86,ibmpc}` as the shared
corpus. The latest source changes X86 CPU/FPU WAIT/NPX and timing behavior;
the matching IBM PC board is byte-identical and leaves the newly optional board
callbacks unset, so Core's declared FPU fallback preserves the existing board
contract. No SoftPC App, machine, Compat, or recovered-mirror change is
authorized.

NXVM S3 also renames shared X86/IBM PC test identities from historical task
labels to behavior labels. That test-only move includes registrations,
fixture-private names, result markers, manifests and test paths; it introduces
no positive App/NXVM product dependency. Import it whole rather than retaining
a parallel SoftPC test naming dialect.

`test/register.cmake` is part of the shared test corpus and is copied exactly.
SoftPC's `.gitattributes` receives only `test/register.cmake text eol=lf`:
NXVM's broad attribute file contains its own private App exceptions and cannot
be copied wholesale. Existing SoftPC component-LF rules and preserved OpenNT
CRLF exceptions remain authoritative.

The finite ledger is every path under the eight roots plus the registration
helper. Each receives exactly one disposition: already-exact, copied-exact,
upstream-added, or upstream-deleted. Verify the final raw SHA-256/path sets,
component manifests, corpus/DAG/boundary gates, clean x64/x86 package builds,
and all background repository tests. Native desktop tests are a separate
serial result and run only when a desktop interval is reserved; they are never
silently counted as background coverage. Refresh only the two permitted
package EXEs; preserve user INI, guest media and snapshots.

Execution record: the frozen raw ledger is exact after import: `src/lib` 109,
`src/emulator` 23, `src/x86` 95, `src/ibmpc` 125, `test/lib` 49,
`test/emulator` 20, `test/x86` 196, and `test/ibmpc` 235 paths; the shared
registration helper is also byte-identical. No desktop interval was reserved,
so desktop tests remain excluded as specified. Both Release package builds
completed, and the full background repository suite passes 479/479 on x64
(74.29 seconds) and 479/479 on x86 (224.21 seconds). The first concurrent
x64 run exposed a root-level fixed-fixture collision in
`softpc-command-provider-smoke`; the test already uses the build tree as its
working directory, so its CTest declaration now marks that one resource owner
`RUN_SERIAL`. A rerun passes without weakening production or shared-component
tests. This is a root test-scheduling correction, not an eight-component
corpus fork. The package targets were rebuilt on both widths, but the imported
CPU/FPU/Core targets are not in SoftPC's product link closure (`softpcvm`
links `x86-debug`, not `x86-core`); the two generated EXEs were therefore
restored unchanged rather than committed as timestamp-only churn.

P6 closure: the owner later explicitly requested a clean-first rebuild and
publication of both package executables, and explicitly included the
owner-edited `assets/binary/softpc.ini`. The two package builds completed and
relinked `softpc32.exe` and `softpc64.exe`; this owner-authorized artifact
delivery is recorded in the S12 closure evidence. The final current-NXVM
comparison against `9ab7ed6b9a067ded717d7f75c138ac5be896ad18` remains exact
for all eight roots and `test/register.cmake`.

## S13 command-provider and presentation-shutdown investigation

Owner admits a bounded reproduction-and-repair task for the prior deferred
product shutdown observations. The two records become one investigation because
the command-provider test ends through the same machine/UI teardown route as
the presentation-shutdown test; they remain independently reported so one
passing route cannot hide the other.

Before any production edit, run each test repeatedly in isolation and in the
background suite on both widths, with bounded stage/owner observation. The
question is whether the delay belongs to the fixture, the executor stop/join,
UI/broker shutdown, or native Audio setup/teardown. The existing cancellation,
stop and join owner is the only permitted repair location. Do not add polling,
increase a timeout, insert a sleep, or make a second shutdown path.

If neither record reproduces under the bounded matrix and source review finds
no pending wait lacking an existing completion/cancellation owner, retire the
records as requested. If it reproduces, retain a minimal traced regression,
repair the identified owner, run dual-width focused and full background tests,
and account for every matching shutdown wait in a similar-issue sweep. Native
desktop tests remain out of scope.

### S13 disposition

No fault reproduced. Each smoke ran ten isolated repetitions and then fifty
additional isolated repetitions on each width: 60 command-provider and 60
presentation-shutdown executions on x64, and the same 120 executions on x86.
All 240 executions passed under their unchanged 45-second and 10-second limits.
The longest observed x64 pass was about 1.6 seconds for command-provider and
1.4 seconds for presentation shutdown; the x86 long run finished its final
presentation shutdown in 0.65 seconds.

Source review found no second shutdown owner or uncompleted wait in scope.
`emulator_machine_shutdown()` signals both command and resume before joining the
executor; the product Audio owner cancels its native writable wait before its
own join; and presentation-shutdown's fake UI fixture starts no native
presentation worker. No timeout was relaxed and no retry, polling, delay, ABI,
production source, package or shared-corpus change was made. The two original
TODO records are therefore retired under the owner's stated condition. The
complete evidence and similar-wait sweep are retained in
[S13 closure](../history/M9-T85-S13-shutdown-stall-investigation.md).

## S11 eight-package test corpus synchronization

Original owner request: 准入一个s来导入.
Owner admits T85 S11 after the read-only import audit; T85 remains open.
Baseline is SoftPC 8124e551 and NXVM 43e9700e6cde167cd228faec3f2ae87ca496e151
from https://github.com/cshaxu/nxvm.git. The eight upstream packages are clean
at admission. Existing repository-maintained shared code and notices are
preserved; this imports no new third-party firmware, media or license terms.
NXVM remains read-only reference, never a build/runtime dependency.

The frozen ledger covers all paths in src/{lib,common,x86,ibmpc} and
test/{lib,common,x86,ibmpc}. Each path must either remain byte-identical,
be copied exactly from that immutable revision, relocate to its upstream
owner with git mv, or be removed because the upstream inventory removes it.
Completion requires exact path sets and byte hashes in all eight roots,
not just matching manifests or tracked modification names.

Pre-change audit: all four production roots are already exact, +0/-0.
Tests have 34 changed existing paths, six added paths and five removed paths;
five additions/removals are relocations, not discarded coverage. Decoder
inventories move from IBM PC to x86 unchanged; entry-plan and FPU tests also
move inward and use x86-owned fixtures. One timeline test separates neutral
scheduling proof from retained PC composition proof. Other test changes add
resource-failure, copied-value, boundary and lifecycle coverage to existing
tests, with C11 and strict warning settings unchanged. Direct directory diff
estimate, including documents/manifests and counting cross-root moves twice:
+2493/-1174, net +1319. Final accounting separates code from metadata and
recognizes relocations. No product semantic change is intended or authorized.

Verification: exact eight-root identity; eight manifests and dependency gates;
test Types and inward ownership; dual full Release builds, focused changed
test executables and serial background suites. Five desktop tests remain
excluded. No Linux runtime or imported IBM PC guest-runtime claim is made.
Shared test tools directly in test/ are unchanged semantically; their CRLF/LF
checkout difference is not a new helper design or dependency.

Preserve owner INI bytes and ship its existing edit per current Execution
Rules. The preexisting owner snapshot remains untouched and excluded;
builds may refresh only existing dual EXEs. Final delivery records actual
changes, failures/reruns and bounded generated-file cleanup, commits/pushes
one complete P, then reviews the actual diff and waits for owner acceptance.

### S11 implementation and similar-issue review

All eight roots match the pinned upstream blobs, 843/843, including their
complete path inventories: source Lib 109, Common 23, x86 95, IBM PC 125;
tests Lib 49, Common 20, x86 186, IBM PC 236. No source path changed.
Five test relocations use git mv; three decoder inventories are R100,
entry-plan R096 and FPU R097. The new standalone timeline test retains the
previous scheduling assertions while PC timeline composition remains in its
original package. No test fixture crosses sibling test-package boundaries.
Eight manifests, four test ownership gates, test Types, Lib direct-edge map
and Common/x86/IBM PC source corpus gates pass.

Actual git diff --cached --numstat with rename detection counts 32 code/build
units, +1430/-122, net +1308; eight additional README/manifest units are
metadata. Forty rename-aware units correspond to 45 old/new paths. The
pre-change +2493/-1174 estimate counted cross-root moves twice and included
metadata; it is not a measure of runtime complexity or footprint. Runtime
source/API, the original mirror and product code remain +0/-0.

The first build attempts began before CMake generation completed and used
stale Makefiles referring to relocated IBM PC decoder files. They failed on
missing source paths, not on imported C semantics. Both configure processes
then completed successfully (generation 198.5/194.0 seconds); only subsequent
builds count as qualification. No source workaround, restored duplicate,
test-limit change or weakened assertion is made. Early test enumeration during
generation is not acceptance evidence. The already built changed Lib cases
pass 5/5 on each width; remaining full-build/regression evidence follows.

### S11 verified delivery

Both regenerated full Release builds pass. Focused selection passes 28/28
per width (Lib five, Common four, x86 sixteen, IBM PC three); the retained
PC timeline composition test also passes separately 1/1 per width, making
29 distinct changed-case proofs. Serial background test-x64 passes 469/469
in 460.53 seconds and test-x86 469/469 in 327.16 seconds; the architectures
run concurrently in separate build trees. No runtime test fails or retries,
no timeout/assertion is weakened, and five desktop cases remain excluded.
The first stale-Makefile build failures above remain disclosed. No Linux,
RDP or imported IBM PC guest-runtime qualification is inferred.

Six owned decoder JSON outputs are removed after tests; existing ignored
build caches are retained. Production remains unchanged and the dual package
EXEs retain the S10 hashes. Owner INI bytes are unchanged and its existing
one-line display edit ships per Execution Rules; the original snapshot is
unchanged and excluded. Eight-package identity is checked against immutable
upstream Git blobs, not only its mutable checkout. All 843 paths and all
eight manifests match. No shared source, App, mirror, generic test helper or
product test is altered. The delivery ledger below records all forty
rename-aware test/metadata units and their receivers.
Delivery awaits owner testing; S11 and T85 are not closed.
The first final documentation check rejected an S11 history file because
history identifiers denote closed subtasks. Its unclosed delivery ledger is
kept here instead, the premature history file is removed, and the unchanged
governance gate passes. This correction does not alter tested code or EXEs.

### S11 changed-unit ledger and ownership

Thirty-four existing files change, five files relocate inward with git mv,
and one timeline test is added: forty rename-aware units, forty-five old/new
paths. Eight README/manifest units are metadata. Thirty-two code/build units
are +1430/-122, net +1308 (git diff --cached --numstat, rename detection).
The raw pre-change per-directory estimate +2493/-1174, net +1319, counted
moves twice and included metadata. It does not describe runtime footprint.

Lib six code units, +198/-3, net +195:

- kvm_component_contract_smoke.c: copied publication/source and rejected admission.
- kvm_mailbox_selection_smoke.c: terminal admission retains accepted FIFO/frame state.
- linux_wait_contract_smoke.c and linux_wait_fakes.h: existing Base sleep/yield entry.
- storage_file_writer_binary_smoke.c: stream modes, locks and resource replacement.
- types_contract_smoke.c: overlap, bounded comparison and text utility contracts.
- MANIFEST.sha256 and README.md: exact upstream metadata, separately counted.

Common four code units, +313/-12, net +301:

- emulator_machine_smoke.c: published-frame run-generation queries.
- composition_smoke.c: create failure cleanup and copied monitor/control events.
- session_frame_smoke.c: complete publication copy and invalid-frame rejection.
- session_monitor_smoke.c: lifecycle dispatch, invalid inputs and creation cleanup.
- MANIFEST.sha256 and README.md: exact upstream metadata, separately counted.

x86 seventeen code/build units, +710/-11, net +699:

- CMakeLists.txt: register relocated cases and the neutral timeline test.
- chips/cpu/core_machine_80186_decoder_inventory_runner.c: R100 from IBM PC.
- chips/cpu/core_machine_80286_decoder_inventory_runner.c: R100 from IBM PC.
- chips/cpu/core_machine_80386_decoder_inventory_runner.c: R100 from IBM PC.
- chips/cpu/cpu_contract_smoke.c: profile/timing bounds and shutdown consumption.
- chips/hdc/hdc_contract_smoke.c: DMA completion/abort boundaries.
- chips/kbc8042/controller_contract_smoke.c: configuration and serial delivery.
- chips/pic8259/pic_contract_smoke.c: copied register capture.
- chips/video/compaq_cecg_s9_smoke.c: invalid configuration retains chip state.
- core/machine_attachment_phases_smoke.c: deadline and bounded progress admission.
- core/machine_debug_smoke.c: code/memory/watch observation contracts.
- core/machine_entry_plan_smoke.c: R096; replaces outward fixture with Core calls.
- core/machine_fpu_interface_s65_smoke.c: R097; x86-owned fixture and profile queries.
- core/machine_memory_device_registration_s16_smoke.c: DMA failure release and A20.
- core/machine_rational_clock_smoke.c: source deadline conversion and overflow.
- core/neutral_link.c: time, route ownership/rollback and firmware boundary proofs.
- core/timeline_smoke.c: neutral scheduling order/capacity/cancellation owner.
- MANIFEST.sha256 and README.md: exact upstream metadata, separately counted.

IBM PC five code/build units, +209/-96, net +113:

- CMakeLists.txt: remove registrations moved to x86, not their coverage.
- board-at/assembly_smoke.c: copied descriptor/profile configuration.
- core/machine_timeline_s2_smoke.c: retains PC timeline composition proof;
  neutral assertions move into x86/core/timeline_smoke.c.
- machine/construction_smoke.c: identity-preserving memory and media lifecycle.
- machine/preparation_smoke.c: preparation failure and owned single/split ROM bytes.
- MANIFEST.sha256 and README.md: exact upstream metadata, separately counted.

All five old IBM PC locations are absent, their x86 receivers are registered,
and no duplicate implementation is retained. The four test ownership gates
and Types boundary pass; Lib dependency and Common/x86/IBM PC source gates pass.
There is no test-to-sibling-test or inward-to-outer dependency.

### S11 actual-change review

Executor P1 b45b218019061c1956ce0f60a1435cc285d0e377 is pushed to origin/main.
The coordinator re-reads its actual Git diff and the original admitted request:
all 43 rename-aware delivery units are accounted for (forty shared test/metadata
units, two task documents, one existing owner INI edit). Committed Git trees
are exact across all 843 shared paths, including deletions; no source/API,
package EXE, product test, mirror or snapshot diff enters this P. The INI edit
is only the owner's preexisting display setting; its bytes are unchanged.
The code ledger is independently recalculated from 8124e551 to P1 and remains
+1430/-122, net +1308, in thirty-two test/build units. Eight manifests/DAG,
focused 28/28 plus PC timeline 1/1 and background 469/469 per width supply the
recorded receivers. Generic helper and build warning contracts are unchanged.
Original owner snapshot remains uncommitted and untouched; no task-owned
scratch or unstaged payload remains. This P2 changes only these task records,
not the tested source, tests or binaries. Documentation and diff gates pass;
S11 awaits owner validation and T85 remains open. No acceptance is fabricated.

## S8--S10: shared-package simplification

Continuation instruction on 2026-10-05: 请你继续执行，完成S8以后继续走S9。每一个S呢你都要编译测试提交推送，不需要等我验收，我只在S9完成后来验收。
This replaces the intermediate manual-test gate: S8 delivery permits S9;
The owner subsequently updates: S9完成以后不要停下来了，你把S10完成以后再等我。
Proceed from S9 to S10 after independent delivery/review; wait only after S10.
T85 remains open.

Original owner request: 批准新的s任务进行以上各项优化，一个解决common，一个解决x86，一个处理ibmpc！

Baseline: pushed 2a5747a2. Three serial owner-admitted steps follow the
read-only eight-package audit; S8/S9 are delivered and S10 is owner-accepted
and closed. T85 remains open without an active S. Each step delivers dual
Release builds, focused proof, serial background regression, manifests/DAG,
actual-change review and a pushed P. Manual-test timing follows the current
continuation instruction above; earlier delivery facts remain historical.
Earlier S5/S6/S7 manual acceptance is not inferred. NXVM, Lib, SoftPC mirror,
guest media and existing status-classification policy remain unchanged.
Owner INI/snapshot remain untouched and excluded under the prior asset decision.

Finite ledger and ownership:

1. S8/Common: invalidate frame slots by existing valid markers/generation,
   not whole-buffer zeroing. Keep initial zero allocation, driver complete-frame
   contract, frame lock, no-frame readiness and text comparison. Estimate
   production +2/-2; existing tests +20--40/-0.
2. S9/x86: remove private validation-only bus initialize and empty finalize,
   declarations and constructor/destructor calls. Real port ownership remains.
   Estimate production net -20--25; no public ABI change.
3. S10/IBM PC: honor UI destruction failure before releasing callback targets;
   test ordering and retained ownership with the existing composition fixture.
4. S10/IBM PC: embed two executor-state atomics in existing private control;
   preserve ordering/run/reset semantics, remove allocation and public test-only
   lifecycle rather than inventing a shared object.
5. S10/IBM PC: remove private slot-0 disk union aliases and use arrays; keep
   floppy and fixed-disk protocol differences.
6. S10/IBM PC: disposition all 54 C/H paths outside registered test closure,
   registering distinct viable coverage or deleting proven unused/repeated
   helpers. No blanket removal or passing-test claim for unexecuted material.

S10 production estimate: 8--15 paths, +30--70/-80--140 lines, subject to its
pre-activation audit. Estimate dormant-test dispositions separately then.
Do not delete lib_status classification as if it were behavior-neutral.
Count production and test/build additions/removals/net separately, excluding
documents/manifests/artifacts. Reuse existing ignored build caches; no trace
or guest media required. Desktop tests excluded; no Linux/RDP qualification.
Completion requires a proof/receiver for every ledger member, no new framework,
object or worker, and owner acceptance before S closure; T stays open.

### S8 brief

Publication reads require generation and window.valid. Text comparison rejects
an invalid previous frame; staging is marked invalid before the complete-frame
driver call. Replace only the two whole-buffer invalidation writes. Extend
the existing Machine smoke for identical first text after reset and a reset
without a ready frame, preserving the destination on rejected copy. Stop if
any consumer reads invalid storage or a valid driver output is incomplete.
Sweep all Common frame readers/writers and product/shared copy_frame drivers.

### S9 brief and pre-change audit

Full-build correction: deleting the no-op exposed two IBM PC tests that linked
the Core static archive before its board consumers. Both widths failed with
unresolved port-route symbols. Reverse those two existing link lists, +2/-2,
and refresh the test manifest. Do not restore dummy lifecycle calls or change
production library dependencies to mask this test composition error.

Baseline 3537e87a. Remove only the private bus initialize/finalize functions
in port_interface.c, two declarations in machine.h, the constructor check
and destructor call in machine.c. Estimate three production paths, +0/-20--25;
Initially no test/build logic change was expected; the full-build correction
above adds two link-order substitutions. Source/test manifests and task
documents are updated.
The constructor already owns a nonnull zero-allocated machine with inactive
firmware operation, so the validation cannot fail; finalize has no side effects.
Retain core_machine_port_initialize, allocation injection, registration rollback
and core_machine_port_finalize. Do not replace deleted calls with new helpers.

Finite universe: both definitions, both private declarations and the sole
constructor/destructor calls; rg bus_initialize/bus_finalize across src/test
must find no remaining hits after deletion. Review constructor initialization
and resource-owning failure exits, bus routing and port registry consumers.
Existing neutral-link, configuration, attachment-phases, RAM-port-context,
memory-device-registration and stopped-lifecycle cases provide focused proof;
full background regression also covers IBM PC callers. No new test framework
or static policy is needed to prove absent symbols.

The empty-function sweep also finds operandless disassembly handlers: these
participate in dispatch and are not resource lifecycle wrappers. KBC repeat
discards a queue result but performs work. CPU execution finalize is an existing
chip execution interface used by independent CPU tests, outside this private
Core bus deletion; no chip interface is changed. This is a bounded S9 cleanup,
not a claim that every no-op across x86 can be deleted.

### S9 verified delivery

Actual production: machine.c +0/-5, machine.h +0/-2, port_interface.c +0/-16;
three code paths +0/-23, net -23. Test build: one path +2/-2, net zero.
No replacement state, allocation or lifecycle entry is introduced. All removed
symbol references are absent; actual port registration, cleanup and allocation
failure behavior remain. Dual full Release builds pass after the documented
initial link failures. Focused eight cases pass per width; serial background
x64 443/443 in 501.37s and x86 443/443 in 302.89s, desktop excluded.
Source/test manifests, x86 dependency gate, documentation gate and diff check
pass. SoftPC EXEs are verified rebuilt/up-to-date with unchanged hashes:
x86 9B32C0C5D8F0AEAD062B326E930D0BD9A658E0C7CCFE5C521990AFADF163C98B;
x64 516F8545678A2EED03F711E0B41F5D8D9D1CC644AAD2FDCDCA74C946B3984E20.
The shared x86 Core is not a SoftPC runtime input. Owner INI/snapshot hashes
remain unchanged; these preexisting excluded edits are not part of delivery.
No Linux, RDP or desktop qualification is inferred. Proceed to S10 only after
the complete executor P is pushed and its actual changes reviewed.

### S10 brief and pre-change audit

The owner authorizes direct continuation after S9 delivery; no code is changed
before activating its packet. Preserve Lib/Common, SoftPC and the shared CPU.

Production: keep the existing status classification. Check UI destruction
before releasing Session/Machine, retain the existing ui pointer on failed
binding cleanup, and clear successfully released pointers before later teardown
can fail. The same owner-local sweep found machine-binding rollback ignoring
Common Machine destruction failure and then releasing its driver. Apply the
same rule there: retain the two existing owning pointers only when destruction
fails, prove it with the existing failure fixture, and release after a successful
shutdown. This adds roughly six production lines and 25 test lines, not a new
state or recovery loop. No retry object or alternate lifetime is introduced. Embed the two
executor atomics in private control, retaining the existing atomic operations
and memory order; delete only allocating lifecycle and its public test-only
header. Remove slot-zero disk union aliases; use the existing arrays everywhere.
Estimate 10 production paths, +30--55/-70--100 (net -20--70); test/build
changes +75--120/-7,520--7,560, principally removal of dormant material.

Frozen dormant universe: 262 tracked IBM PC C/H paths, 208 in actual GCC
object dependency closure, 54 outside. Quoted-include consumers and CMake
registrations were searched repository-wide before disposition. Of those 54,
retain 25 executable tests and their protected bootstrap header: board-level
fault delivery, privilege and paging tests differ from inward CPU-unit tests;
three bounded decoder inventories retain their counts and write only into the
width build directory. Delete 25 helpers with no retained consumer (1,027
lines), two unregistered historical timing generators (6,435 lines), and the
41-line obsolete debugger test. Both generators require absent
cpu_timing_manifest_metadata_catalog.inc; recreating that historical catalog
is not a simplification. The debugger test calls removed set_trace/clear_trace
and reads the removed data.flagTrace representation. Current registered
machine/debug_budget_smoke.c tests trace counts, plan cancellation and completion
using the current API; do not revive obsolete machine construction or APIs.

Every frozen member follows. Completion requires compiling/executing all newly
registered cases in both widths, proving no retained include names a removed
helper, and recomputing C/H dependency closure. A failed new test is not silently
deleted or weakened. Full background regression and manifests/DAG/docs gate
must pass. No desktop or Linux acceptance is claimed.

- Keep/register: `board-emulator/composition/core_machine_80186_decoder_inventory_runner.c`.
- Keep/register: `board-emulator/composition/core_machine_80286_decoder_inventory_runner.c`.
- Keep/register: `board-emulator/composition/core_machine_80286_protected_mode_smoke.c`.
- Keep/register: `board-emulator/composition/core_machine_80386_decoder_inventory_runner.c`.
- Keep/register: `board-emulator/composition/core_machine_call_gate_privilege_entry_board_smoke.c`.
- Keep/register: `board-emulator/composition/core_machine_fs_gs_stack_smoke.c`.
- Keep/register: `board-emulator/composition/core_machine_legacy_alu_s2_smoke.c`.
- Keep/register: `board-emulator/composition/core_machine_legacy_lock_s1_smoke.c`.
- Keep/register: `board-emulator/composition/core_machine_movx_smoke.c`.
- Keep/register: `board-emulator/composition/core_machine_operand_address_smoke.c`.
- Keep/register: `board-emulator/composition/core_machine_protected_16_call_gate_board_smoke.c`.
- Keep/register: `board-emulator/composition/core_machine_protected_16_external_board_smoke.c`.
- Keep/register: `board-emulator/composition/core_machine_protected_16_gate_board_smoke.c`.
- Keep/register: `board-emulator/composition/core_machine_protected_16_outer_board_smoke.c`.
- Keep/register: `board-emulator/composition/core_machine_protected_16_outer_iret_board_smoke.c`.
- Keep/register: `board-emulator/composition/core_machine_protected_ud_delivery_s1_smoke.c`.
- Keep/register: `board-emulator/composition/core_machine_real_exception_final_s1_smoke.c`.
- Keep/register: `board-emulator/composition/core_machine_real_ud_delivery_s1_smoke.c`.
- Keep/register: `board-emulator/composition/core_machine_segment_selector_smoke.c`.
- Keep/register: `board-emulator/composition/cpu_fault_diagnostic_smoke.c`.
- Keep/register: `board-emulator/composition/cpu_fpu_profile_closure_smoke.c`.
- Keep/register: `board-emulator/composition/cpu_fpu_profile_smoke.c`.
- Keep/register: `board-emulator/composition/machine_fpu_escape_smoke.c`.
- Keep/register: `board-emulator/composition/machine_protected_privilege_board_smoke.c`.
- Keep/register: `board-emulator/composition/machine_task_switch32_paging_smoke.c`.
- Keep/register: `board-emulator/composition/support/protected_16_bootstrap_fixture.h`.
- Remove: `board-at/boot_fixture.c` (12 lines).
- Remove: `board-at/boot_fixture.h` (7 lines).
- Remove: `board-at/command_fixture.h` (34 lines).
- Remove: `board-at/state_fixture.c` (38 lines).
- Remove: `board-at/state_fixture.h` (9 lines).
- Remove: `board-emulator/boot_fixture.c` (86 lines).
- Remove: `board-emulator/boot_fixture.h` (33 lines).
- Remove: `board-emulator/cmos_fixture.c` (39 lines).
- Remove: `board-emulator/cmos_fixture.h` (11 lines).
- Remove: `board-emulator/composition/machine_80186_timing_manifest_runner.c` (1943 lines).
- Remove: `board-emulator/composition/machine_8086_timing_manifest_runner.c` (4492 lines).
- Remove: `board-emulator/composition_fixture.c` (168 lines).
- Remove: `board-emulator/composition_fixture.h` (77 lines).
- Remove: `board-emulator/controller_fixture.c` (113 lines).
- Remove: `board-emulator/controller_fixture.h` (33 lines).
- Remove: `board-emulator/kbc_state_fixture.c` (19 lines).
- Remove: `board-emulator/kbc_state_fixture.h` (9 lines).
- Remove: `board-emulator/video_topology_fixture.c` (10 lines).
- Remove: `board-emulator/video_topology_fixture.h` (7 lines).
- Remove: `board-xt/boot_fixture.c` (13 lines).
- Remove: `board-xt/boot_fixture.h` (9 lines).
- Remove: `machine/composition/vm_debug_authority_smoke.c` (41 lines).
- Remove: `machine/support/emulator_machine_fixture.h` (98 lines).
- Remove: `machine/support/guest_display.h` (53 lines).
- Remove: `machine/support/guest_input.h` (57 lines).
- Remove: `machine/support/media.h` (26 lines).
- Remove: `machine/support/selection.h` (10 lines).
- Remove: `machine/support/vm_presentation_capture.h` (56 lines).

### S10 implementation and finite sweep

Production is eleven C/H paths, +71/-91, net -20: composition.c +21/-5;
control.c +9/-11; control.h +12/-3; executor_state.c +1/-25;
executor_state_interface.h +0/-16; lifecycle.h +0/-1; machine.c +8/-8;
machine_devices.c +6/-6; machine_info.c +6/-6; machine_private.h +4/-6;
runner.c +4/-4. No Lib/Common/x86/App/mirror production change is present.
The two atomics retain their acquire/release/acq-rel operations. Disk changes
only replace the slot-zero aliases with their existing array entries.
Product clears owning pointers after successful destruction; UI failure keeps
Session/Machine/driver alive, and failed machine-binding cleanup keeps the
Common Machine and its driver. No new state object or automatic retry exists.
Common Session destroy currently has no failure path; no speculative model is
added for it. Existing status classification remains unchanged.

Test/build is 31 paths, +106/-7511, net -7405: CMakeLists.txt +33/-0;
executor_state_smoke.c +12/-7; composition_smoke.c +61/-1; the 28 frozen
dead paths +0/-7503. Documents/manifests/artifacts are excluded. The existing
composition fixture proves UI destroy failure, failed UI binding plus cleanup
failure, and failed Machine binding plus cleanup failure retain dependencies
and release them once on a later successful destroy. The executor test keeps
the old assertions and adds repeated start/reset/stop coverage.

The frozen 54-path ledger is fulfilled: 26 retained paths are compiled and
the 25 executable cases pass on both widths without source/assertion changes;
28 proven dormant paths are removed. Actual GCC object dependency files show
234/234 retained C/H paths in each width's test/ibmpc closure, zero outside.
Repository searches find no removed private executor allocation/header, disk
alias or deleted helper-path reference in retained source/build files. Existing
trace-plan and instruction-timing suites remain registered. Decoder inventory
outputs are bounded build-local JSON, not runtime or semantic/timing proof.
Focused background tests pass x64 27/27 in 21.46s and x86 27/27 in 4.24s.
Both full Release builds pass. Serial background regression passes x64
468/468 in 275.11s and x86 468/468 in 254.56s; no S10 attempt failed.
Five desktop cases per width are excluded. Source/test manifests, corpus/DAG,
test ownership/Types gates, documentation gate and diff check pass. No desktop,
Linux or RDP claim is inferred. Earlier S8 intermittent native shutdown timing
remains in TODO; this pass does not prove that debt repaired.

S10 retained delivery comprises 48 tracked paths: 42 code/build paths and six
README/manifest/task-document paths. Combined code +177/-7602, net -7425;
most reduction is dormant test material, not SoftPC runtime footprint. Both
standard EXEs are built/up-to-date and byte-identical to S9: x86 3505512 bytes,
SHA-256 9B32C0C5D8F0AEAD062B326E930D0BD9A658E0C7CCFE5C521990AFADF163C98B;
x64 3098361 bytes, SHA-256
516F8545678A2EED03F711E0B41F5D8D9D1CC644AAD2FDCDCA74C946B3984E20.
IBM PC Machine/Product is not linked into SoftPC. Original owner INI/snapshot
are unchanged and excluded. Generated decoder JSON is removed after testing;
existing ignored build caches and build/output remain. Complete executor P
must be pushed and actual Git changes independently reviewed before handoff.
S10 awaits owner testing; T85 remains open and no later S is admitted.

### S10 coordinator actual-change review

Executor P1 f97ecbea is pushed. The coordinator re-read the original owner
request, current packet and shared governance rules, then reviewed actual
git show/diff output rather than accepting the executor summary. All 48 paths
match the recorded scope; there are zero outside-packet paths. The eleven
production diffs preserve atomic memory orders and disk slot ownership, remove
only the independent executor allocation, and retain callback/driver dependencies
until successful destruction. Existing status classification and opaque product
ABI remain. The 28 test deletions match the finite dormant ledger; 25 retained
executables keep their original assertions, and retained test/header closure
is complete. Existing composition/executor assertions remain with new failure
proof. No timeout or assertion is weakened, and no inward package gains an
outer dependency. Source/test manifests and corpus verification pass again
against the pushed revision; actual code counts match the ledger.

The dual Release/focused/background evidence covers the admitted change,
not desktop/RDP or a guest running on the imported IBM PC executor. SoftPC
runtime linkage and both EXE hashes are unchanged. Six bounded JSON outputs
are removed. Git status contains only original owner INI/snapshot edits,
excluded under the recorded asset decision. Delivery is ready for owner testing;
neither S10 nor T85 is closed and no next S is admitted.

### S10 owner acceptance

Owner states: 验收通过 收口s10 保持t开放。
S10 closes after the pushed implementation f97ecbea, actual-change review
a51bf19b, dual-width evidence and complete frozen ledger are checked against
the admitted request. The [closure record](../history/M9-T85-S10-ibmpc-simplification-closure.md)
retains the results and limits. This closure changes documents only; production,
tests, EXEs, configuration and media remain unchanged. T85 stays open without
an active S; earlier steps acquire no unreported acceptance, and no next S is
admitted. Queue and TODO are unchanged.

### S8 implementation and finite sweep

Runtime change: machine.c +2/-2, net zero. Existing tests: Machine native
smoke +8/-0 and scripted Machine wait/publication smoke +19/-0, net +27.
No fixture, API, state, synchronization primitive or allocation is added.
The script proves both slots retain inactive payload while becoming invalid,
generation-zero and current-run copy rejection preserve the captured result,
no-ready output does not publish, and identical complete text after restart
publishes with sequence wrap still skipping zero. Native reset separately
confirms identical text is published for the new generation.

Sweep commands: rg frame_buffers/invalidate_published_frame in src/emulator;
rg copy_frame assignments in src and test. The sole invalidation helper serves
cold/reset entry and successful state restoration. Initial zero allocation and
final release retain their distinct resource responsibilities. Publish clears
staging validity; previous text comparison rejects invalid state before reading
metadata; public copy requires generation and valid before copying payload.
All production readers are therefore gated; no ungated frame-buffer path found.
SoftPC driver initializes complete active text/graphics extents and maps before
successful publication; IBM PC driver copies a complete existing publication
or leaves staging invalid. Neither production driver depends on cleared inactive
pixels. Common scripted/native, x86 debug and product command-provider fixtures
either return complete frames, leave invalid, or delegate to that same driver.
They are test owners, not additional production frame authorities.

The first admission gate rejected missing S7 history for identifier progression;
the S7 delivery handoff records its existing pushed evidence without fabricating
acceptance. The corrected documentation gate and both Common manifests pass.
Both Release builds pass with strict shared C11 flags. Focused Common Machine
tests pass 2/2 per width. x64 serial background regression passes 443/443 in
339.83 seconds. The first x86 run passes 442/443 in 332.00 seconds: the native
presentation-shutdown smoke exceeds its unchanged 10-second limit; an isolated
retry also times out, followed by three passing retries (0.22/0.17/0.16 seconds).
Do not erase those attempts or report the first full run as passing.
The fixture never starts/restores the guest; GDB confirms its cold-run
breakpoint is not reached and the fixture completes normally under debugging.
A separate shutdown checkpoint observes the Audio worker in native COM setup;
this is diagnostic context, not proof that COM caused either timeout.
No timeout/test behavior or Lib code is changed. The second serial x86 full
run passes 443/443 in 330.08 seconds, including shutdown in 0.08 seconds.
The intermittent native integration timing is retained in TODO, not claimed
repaired by S8. Five desktop cases per width are excluded; no Linux claim.
Common manifests/corpus and documentation governance pass. S8 is verified
for delivery and awaits owner testing; S9/S10 remain inactive and T85 open.

Artifacts: assets/binary/softpc32.exe is PE 14C, 3,505,512 bytes, SHA256
9B32C0C5D8F0AEAD062B326E930D0BD9A658E0C7CCFE5C521990AFADF163C98B;
softpc64.exe is PE 8664, 3,098,361 bytes, SHA256
516F8545678A2EED03F711E0B41F5D8D9D1CC644AAD2FDCDCA74C946B3984E20.
Owner INI/snapshot hashes remain respectively
403B1E1B8B728FB83F2BBF18FF08CBF5696F20A87F580D75CAAD482905FFD8AA and
E332309C19B5CD9337AB9121638B4314E2F70A80684F4DDE2F34504FCD5C3383.
Existing ignored build caches are reused; no new diagnostic source, trace,
guest image or desktop process is retained. Debugger/test processes exit.
Count method: git diff --numstat on the three admitted C paths, excluding
manifests/documents/artifacts: production +2/-2, net zero; tests +27/-0;
combined +29/-2, net +27. The existing valid/generation contract is the sole
authority; no second cache, frame path or worker is introduced.

### S8 delivery actual-change review

Executor P1 9fed40d1 is pushed to origin/main. Switching to coordinator review,
git show --stat/numstat and the actual three C-path diffs confirm all eleven
delivered paths match S8: one runtime helper, two existing tests, two manifests,
task/admission and diagnostic records, and dual EXEs. No Lib/x86/IBM PC/App
implementation or ABI changes are included. The preserved original request
maps to S8 complete delivery and inactive admitted S9/S10, not three completed
steps. Tests, sweep, excluded desktop/Linux qualifications and failed attempts
are explicitly recorded. EXE and owner asset hashes remain unchanged after
testing; no owned test/debugger process or new scratch remains. Git has only
the original excluded owner INI/snapshot edits. Coordinator review accepts
the bounded delivery for owner testing, not S8/S7/T85 closure or S9 activation.

## S7: IBM PC corpus and PC-test ownership

Owner admits on 2026-10-05: 很好。准入一个Ｓ，把ibmpc的2个src和test组件也导入了吧，然后正确实现边界；原来在core的被删除的测试，是不是该挪进ibmpc的test，如果没有重复的话？

Freeze read-only NXVM ebdb40098dfaa7b2bcc0f294d52e3f19dafd6629 and SoftPC
45a461a2. Import src/ibmpc to the same local path, preserving retained Neko
copyright notices (2012-2014/2012-2026), with no new licensing claim. The source
contains C/H and build/documentation only; synthetic test ROMs are generated
from test-owned bytes, not imported third-party firmware. No external checkout
is a build/runtime dependency and NXVM is never modified.

Estimate: src/ibmpc 126 files, 117 C/H and 13,396 C/H lines; test/ibmpc
255 files, 248 C/H and 52,824 C/H lines, plus at most 9,026 lines from the
51 prior PC exclusions. Local edits are ownership/registration, Types vocabulary
and duplicate-test removal, not product behavior. The imported PC implementation
remains unconnected to SoftPC's original executor. Lib/Common/x86 remain usable
with IBM PC absent. Test packages consume inward production interfaces only;
none borrows another suite's C/H. Shared generic checking remains directly in test/.

Finite convergence universe: every upstream IBM PC source/test path and each
S6 excluded path. Dispositions are unchanged production import, retained local
test/packaging adaptation, PC-owned test/fixture relocation, exact duplicated
scenario eliminated with named coverage owner, or unused helper omitted after
recursive registered-source closure. Record source/destination and proof for
each member in the final manifests and explicit exception ledger. Completion
requires no undispositioned member, inward source/test gates, independent IBM
PC build/test without other test suites, and dual product regression.

Pre-import audit confirms borrowed x86 Core fixture sources and quoted includes
in upstream test/ibmpc, and a repeated protected-IRET scenario include. Retain
board/PIC assertions; the independent x86 protected-IRET test owns duplicate
CPU-only scenarios. Former excluded files have no byte-identical namesake in
upstream test/ibmpc; same-named boot/composition/video helpers are not assumed
equivalent. Registered source/include closure and scenario review determine
which helpers and cases return, not blanket restoration or filename matching.

S7 boundary refinement: upstream test/ibmpc also carries 38 unregistered
App-profile integrations/support paths and timing qualification runners.
They cannot enter a reusable inner package. Their upstream owner is retained,
not replaced with fake product behavior or silently counted as passing tests.
The finite per-path dispositions, including all 51 S6 exclusions, are in the
[S7 import ledger](../etc/evidence/m9-t85-s7-ibmpc-import-ledger.md).
All 126 production paths remain byte-identical to the frozen reference.

### S7 verified delivery

Actual source import: 126 files, 117 C/H, +13,396/-0 lines. Final IBM PC test
corpus: 269 files, 262 C/H and 50,069 C/H lines. Forty-five formerly excluded
paths are reachable and restored, six unused helpers omitted; 38 unique PC
cases are registered. Seven local support headers replace foreign-suite
borrowing, not CPU executors or complete CPU test programs. Protected IRET
duplicate invocation is removed while distinct real-mode/PIC coverage stays.
The expanded Types gate also corrects four raw exit calls in three x86 test
files (+5/-4) using the existing assertion, without a new Lib API.

Tracked source/test/build against 45a461a2: production +13,396/-0; tests
+50,074/-4; build/check/attributes +1,113/-6. Combined +64,583/-10,
net +64,573. Documents, manifests and EXEs are excluded from these code counts.
Retained upstream IBM PC test C/H adaptation is +812/-874, net -62;
imports/returning paths are distinguished in the ledger, not mislabeled as
new product implementation. Existing six-component production and SoftPC
machine/Compat/mirror are unchanged. Both EXE link inputs exclude IBM PC
Product and shared x86 Core; SoftPC retains its original executor.

Independent IBM PC x64 Release 161/161 (115.07s), final background x64 443/443
(161.57s), x86 443/443 (237.47s) pass. Eight manifests, source/build DAG and
test Types/ownership probes pass. Five desktop cases per width are excluded;
there is no Linux execution, IBM PC product boot or user manual acceptance
claim. Final PE architecture is 0x14c/0x8664. EXE SHA-256:
x86 68C7318C0A43682AB44E745721ACBEB4C55C72B4E27C48F4C9265B21B03A960D;
x64 599651F6E95F9A8F05131FCE5E552DCD2FBCC9EC24DF3D3E9D75EA5F35DF3E71.
Owner INI/snapshot edits are preserved and excluded. S7 awaits owner testing;
T85 remains open.

Executor P1 8a967acf is pushed. Coordinator review of the actual 413 changed
paths confirms the exact source import, owned test dependencies, finite prior-
exclusion dispositions, original SoftPC executor and unchanged existing public
ABIs. It also checks the recorded failure/rerun qualification rather than
treating interrupted attempts as passes. The scratch directory is removed;
only preexisting owner INI/snapshot changes remain. S7 is delivered, not closed.

## S6: six-component dependency cleanup and full x86 import

Owner admits S6 on 2026-10-05 and explicitly excludes changes to NXVM and
IBM PC. Freeze NXVM 946f7a737205b0952e6a6c9081138f0b12761bc7 (shared roots
clean) against SoftPC 2dc7e79e. Import src/x86's complete Core/chip/tool corpus,
not a new SoftPC executor. Preserve existing notices, including Neko's retained
CPU copyright; this shared-owner import makes no new licensing claim. No third-
party binary, firmware or guest medium enters the task.

Finite ledger: every upstream src/x86 path is imported unchanged except owned
documentation/manifest packaging; every upstream test/x86 path is either an
independent imported test/helper, retained packaging adjusted here, or an
explicit IBM-PC-owned exclusion. Recursive include closure identifies 40 C/H
paths requiring PC fixtures. They are not replaced by copies of PC behavior.
The final exclusion list and registered independent cases are recorded before
delivery. Lib/Common runtime implementations retain S5 code; Lib Types adds
four file vocabulary aliases for owner-local tests, and test packaging becomes local.

Lib/Common/x86 tests depend on their own fixtures and permitted inward production
APIs only. Generic checking and registration are sibling test utilities, not
borrowing another component's suite. x86 Debug retains a real Common executor
integration check using its own minimal injected driver, not another executor.
Static negative probes and standalone builds with other test suites absent
prove the boundary. Existing Common unit mocks already isolate their owners and
are retained; real lower production primitives are not duplicated into mocks.

Estimate: 81 new production paths / 43,497 lines; upstream's 221 new test paths
/ 52,930 lines are an upper bound before PC-owned exclusions. Local fixture,
build/check and contract cleanup is expected to be hundreds, not thousands,
of rewritten lines. Product wiring and existing public contracts do not change.
Both Release packages and background tests are mandatory. No simultaneous
NXVM delivery or six-root byte equality is claimed: NXVM must adopt these test
boundaries and the retained S5 Audio fix separately. S5 acceptance remains open.

### S6 implementation and accounting

The 95-path source package retains upstream bytes except README/manifest.
The test package retains 180 of 231 upstream paths; the 51-path receiver list
below includes all excluded PC consumers and now-unused helpers. No IBM PC
implementation, board fake, alternate SoftPC executor or product hookup is
introduced. Generic utilities are test/register.cmake, verify_types_boundary,
types_boundary_selftest, verify_test_boundaries and test_boundaries_selftest
(all CMake files directly in test/). Each suite scans only its own directory.

Git staged numstat against 2dc7e79e: production C/H +43,501/-0 across 82 paths;
test C/H +44,006/-9 across 173 paths; build/check +539/-13 across ten paths.
Total source/test/build +88,046/-22, net +88,024. README/manifest accounting is
separate (+329/-57 across nine paths at implementation checkpoint). Against
the filtered upstream tests, local C/H adaptation is +648/-553, net +95 across
105 paths: Types aliases, unused limits include removal and the minimal Debug
driver. Imported functionality is therefore distinguished from local rewriting.

The two generic Types checker files move out of test/lib; their final sweep
also rejects direct puts/fputs/temporary-stream calls missed by the old gate. Existing
Common fixtures remain Common-owned; x86's minimal native fixture only supplies
the real Common executor with callbacks/events needed by the Debug integration.
Manual upstream test targets now also retain assertions in Release. No test
assertion, expected result or timeout is weakened to pass the import.

The first x86 cache regeneration selected the host-width compiler; the audit
rejected that configuration, and an explicit architecture setting rejected the
cached width mismatch. The corrected cold 32-bit build then failed because the
resource compiler filename was not present. Selecting the installed windres.exe
fixes local configuration; neither failure is a product-code defect. Only final
successful builds/tests count toward delivery. No source preset workaround is
introduced. Full-suite and isolated evidence is recorded after completion.

### S6 upstream PC-owned exclusions

The following 40 upstream C/H paths are not imported. Direct IBM PC consumers
and their transitive fixture users belong to NXVM's separate test/ibmpc cleanup;
the owner directs that receiver to handle them independently. This is explicit
coverage exclusion, not a claim that those PC scenarios were retested here.

- `test/x86/chips/cpu/machine_idt_privilege_pic_board_smoke.c`
- `test/x86/chips/cpu/machine_outer_iret_pic_board_smoke.c`
- `test/x86/chips/cpu/machine_protected_data_pic_board_smoke.c`
- `test/x86/chips/cpu/machine_protected_far_pic_board_smoke.c`
- `test/x86/chips/cpu/machine_task_switch16_pic_board_smoke.c`
- `test/x86/chips/cpu/support/protected_pic_board_fixture.h`
- `test/x86/core/construction_fixture.h`
- `test/x86/core/core_machine_ega_registration_transaction_smoke.c`
- `test/x86/core/core_machine_fpu_8087_smoke.c`
- `test/x86/core/core_machine_pic_phase_s2_smoke.c`
- `test/x86/core/core_machine_ram_create_smoke.c`
- `test/x86/core/core_machine_rom_route_transaction_smoke.c`
- `test/x86/core/dma_route_rollback_smoke.c`
- `test/x86/core/kbc_controller_fixture.c`
- `test/x86/core/machine_board_binding_identity_smoke.c`
- `test/x86/core/machine_checked_memory_smoke.c`
- `test/x86/core/machine_competition_80386_s1_smoke.c`
- `test/x86/core/machine_cpu_reset_identity_smoke.c`
- `test/x86/core/machine_explicit_time_s4_smoke.c`
- `test/x86/core/machine_firmware_capability_smoke.c`
- `test/x86/core/machine_fpu_interface_s65_smoke.c`
- `test/x86/core/machine_instance_smoke.c`
- `test/x86/core/machine_instruction_timing_ledger_smoke.c`
- `test/x86/core/machine_legacy_timing_normalization_s2_smoke.c`
- `test/x86/core/machine_reset_rom_alias_smoke.c`
- `test/x86/core/machine_retirement_observation_s3_smoke.c`
- `test/x86/core/machine_scheduler_smoke.c`
- `test/x86/core/machine_t359_s2_timing_smoke.c`
- `test/x86/core/machine_t359_s3_timing_smoke.c`
- `test/x86/core/machine_timeline_s2_smoke.c`
- `test/x86/core/machine_transaction_lifecycle_s4_smoke.c`
- `test/x86/core/machine_transaction_s2_smoke.c`
- `test/x86/core/plan_core_fixture.c`
- `test/x86/core/plan_core_fixture.h`
- `test/x86/core/planar_parity_fixture.c`
- `test/x86/core/planar_parity_fixture.h`
- `test/x86/core/port_assembly_core_smoke.c`
- `test/x86/core/port_assembly_fixture.c`
- `test/x86/core/port_assembly_fixture.h`
- `test/x86/core/xt_ppi_controller_fixture.c`

Eleven additional upstream helpers have no remaining independent test consumer
after the PC-owned cases are excluded. They are also excluded rather than
retained as dead test code:

- `test/x86/core/boot_fixture.c`
- `test/x86/core/boot_fixture.h`
- `test/x86/core/bus_fixture.h`
- `test/x86/core/composition_fixture.c`
- `test/x86/core/composition_fixture.h`
- `test/x86/core/memory_registration_fixture.c`
- `test/x86/core/memory_registration_fixture.h`
- `test/x86/core/time_fixture.c`
- `test/x86/core/time_fixture.h`
- `test/x86/core/video_topology_fixture.c`
- `test/x86/core/video_topology_fixture.h`

Thus the excluded set is 51 paths; the imported test manifest names all retained
members. The closure check uses generated CMake target source lists plus
recursive quoted includes, not only a grep for IBM PC in the top-level tests.

104 independent imported test files used direct stdio. Those declarations and
calls are mechanically replaced by Types/file aliases, preserving
stdout/stderr, formats and assertions. An unused limits.h include is removed.
The wider checker found two existing Lib test files using tmpfile/rewind and
test-only fseek/ftell shims. Four Types macros now name those standard functions;
there is no added runtime implementation, platform wrapper, state or ABI.
No test warning gate is weakened. The upstream legacy CPU-source and Debug
formatting warning exceptions are retained and explicitly documented.

### S6 final verification and delivery

Final Release builds use the installed GNU MinGW x64 MSVCRT and x86 UCRT
toolchains, not the discarded host-width x86 configuration. PE machine values
are 0x8664 and 0x14C respectively. Background CTest passes 282/282 on x64
(318.34 seconds) and x86 (254.29 seconds), including product lifecycle, real
DOS/Win3.1 restart, snapshot and existing Audio contract coverage. Five native
desktop cases per width are deliberately excluded; no desktop/RDP or Linux
runtime qualification is claimed. Tests run in the background without GUI use.

Independent staged builds contain only each suite, required inward production
roots and the five shared CMake utilities. No test/ibmpc, product source or
foreign test package exists in them. Final x64 suites pass Lib 48/48 (314.99
seconds), Common 20/20 (73.99 seconds) and x86 167/167 (41.24 seconds).
The full product builds additionally verify these shared cases on x86.
All six manifests, source DAGs, test ownership/Types gates and their negative
probes pass. Documentation governance and whitespace checks pass.

The earlier full x64 checkpoint overlapped the final Types cleanup and therefore
failed three Types/manifest checks on a changing tree; it is invalidated, not
counted as final proof. Both final suites above use the completed tree. No
assertion, timeout or expected value was weakened. Source x86 byte comparison
against the frozen read-only upstream has zero differing imported files except
README/manifest. Product link command inspection confirms neither EXE links
the newly imported Core/chip archives: SoftPC still has its original executor.

Final package SHA-256:

- x86: FBEE52ECBFC1EC859F9B077B6EE0C9647A76F41EA6BB5A2287D1EA56C3194D76
- x64: 599651F6E95F9A8F05131FCE5E552DCD2FBCC9EC24DF3D3E9D75EA5F35DF3E71

Owned scratch logs/copies are removed after this summary; reusable root build
caches remain. No NXVM file, IBM PC component, user INI/snapshot or guest medium
is modified or delivered. S5 Audio behavior is retained. Complete six-root byte
equality with NXVM is not claimed: its owner must separately adopt local test
ownership/Types cleanup and S5. S6 is ready for owner testing, not closed; T85
remains open.

Executor P1 `376f9278` is pushed to origin/main. Coordinator review checks its
actual 281 paths against the admitted scope, original request, finite ledger,
test evidence and boundaries. Existing runtime changes are limited to the four
Types vocabulary macros; Common/App/Core and original mirror are unchanged.
No IBM PC or NXVM file is delivered. The package hashes still match final proof.
Only the owner's pre-existing INI and snapshot changes remain in the worktree.
This review accepts delivery for testing, not owner acceptance or S/T closure.

## S5: minimal Audio repair extension

Owner request: 我们的原则永远是减少复杂度而不是增加复杂度。第三项否决。
修复一二的逻辑和四五的契约说明。可以，那就按这个方案走。你现在开始执行。

The frozen four-item ledger is: idle wait failure uses existing failure and
detach; failed native cancellation returns before join and retains ownership;
Console mouse documents fixed 8x16 logical scaling; graphical status text
documents printable ASCII and fixed 80x25 output. The first two require fault
injection in the existing Audio smoke; the last two are documentation-only.
Session notification redesign is rejected and is not an implementation item.
No new API, state, object, thread or recovery loop is allowed. Production net
estimate is 10-20 lines in stream.c; tests and documentation are counted separately.
Both Release packages and background suites are required before delivery;
owner acceptance, not executor verification, closes S5.

### S5 implementation evidence

One production owner remains: audio/stream.c. The existing first-failure helper
now signals existing producer/control waiters, replacing duplicated attach-failure
signals. Idle waits continue only on SIGNALED, exit normally on CANCELLED and
latch IO_ERROR then detach on other results. Destroy checks native cancellation
before joining; failure retains the whole stream. A retry after worker disposal
does not cancel an already detached worker again. There is no added state/API,
allocation, task, retry policy or platform implementation.

The existing Audio test injects idle wait failure, checks a flush returns
IO_ERROR, joins the worker and confirms a single idle wait and no PCM submission.
Native cancellation failure leaves the blocked worker/platform owned; a later
successful cancellation completes destroy without delivering the cancelled batch.
Existing PCM accepted-prefix, flush, clear and native-wait tests still pass.
Focused Audio smoke passes 20 consecutive runs per width. Both Release builds
pass. Background CTest: x64 121/121 in 253.74 s; x86 121/121 in 153.84 s.
Five desktop tests per width are excluded; no listening or new RDP proof claimed.
An initial test build used incorrect wait-enum names; those were corrected to
the existing FAULT/TIMED_OUT vocabulary before all final builds/tests.

The finite sweep covers Audio idle/native/producer/control waits and teardown:
native LIMIT_EXCEEDED retains its existing interruption meaning; producer and
clear/flush waits already inspect results; clear already checks native cancel;
destroy now does too. Ordinary event wake failures are not expanded into a new
recovery model. Session notification redesign remains expressly rejected.
README text agrees with actual Console cell-difference scaling and status-frame
construction; neither behavior changes. All four admitted items are covered.

Reproducible accounting: git diff --numstat 8361c1bf -- src test.
Production +19/-10 (net +9), tests +42/-1 (net +41); code total +61/-11
(net +50). Component READMEs add 10 lines; three manifests change four entries.
The other retained paths are the two task documents and dual package EXEs.
x86 SHA-256: 7446EFFD24961DE265E8C56FE0A6806A1B2BCB076CF7FDAA35F2A55C5F3FCDC4.
x64 SHA-256: 3251B1DBC8FE2C4B4979C17D84EAC18D91CCFB5973FC1F76D11E247AFDA6488E.
Owner INI/snapshot changes remain untouched and excluded. S5 awaits owner
acceptance; T85 stays open. Task-owned logs are summarized here before cleanup.

Coordinator review after pushed P1 23990ab2 compares its actual eleven paths
with the original owner request and packet. The only production change is the
existing Audio owner; Common Session, App/Core and x86 are byte-unchanged.
The two approved documentation items and both fault cases are covered. Package
hashes still match the final verified artifacts. No public contract expansion,
extra state, workaround or second recovery path is retained. Owner INI and
snapshot remain the only unrelated dirty paths. S5 is ready for owner acceptance,
not closed; T85 stays open.

## S3: owner-admitted NXVM subset synchronization

Owner request (2026-10-04): append an S to the open T and import the useful
NXVM six-component subset, excluding new x86 chips/Core/Product capabilities;
the selected shared subset must remain byte-identical.

Pinned source: NXVM 9240a3041f8298bc8b166848e3aed6db2ea542ac. Its six roots
are clean. Existing shared provenance/notices are preserved; this imports only
two test scheduling lines and their manifest hash, no new external code or
license claim. NXVM stays read-only and is never a build/runtime dependency.

Finite ledger: SoftPC's 227 existing six-root paths are the frozen universe.
The 219 exact-shared paths comprise all src/lib (109), src/emulator (23),
test/lib (51), test/emulator (20), plus ten src/x86 and six test/x86 files.
The shared test/register.cmake helper is also exact. Before import only
test/lib/CMakeLists.txt and its manifest differ within that subset.

Eight explicit local packaging exceptions remain: src/x86/{CMakeLists.txt,
README.md,verify_corpus.cmake,MANIFEST.sha256} and test/x86/{CMakeLists.txt,
README.md,verify_negative.cmake,MANIFEST.sha256}. They describe/build/check
the existing debug/xasm32-only package, not NXVM's expanded package. Their
manifests must remain valid for local contents, not claim missing chip files.
NXVM-only 120 source-package and 375 test-package files are excluded. All
existing C/H tool and test contents are exact; no parallel implementation.

Implementation: import RUN_SERIAL for library.kvm_window_modal verbatim and
its manifest. Estimate: test/build +2/-0, production +0/-0. Verify selected
byte equality, existing manifests/DAG, generated serialization property,
dual Release packages and serial background tests. Desktop interaction and
RDP mouse investigation are not acceptance claims. Await owner after delivery.

### S3 delivery evidence

Actual test/build +2/-0 (net +2), manifest +1/-1, production +0/-0,
using git diff --numstat a8e91e44 -- src test. Both Release trees successfully
configure/build softpcvm and tests. Generated CTest files on both widths and
the x64 CTest JSON listing confirm RUN_SERIAL TRUE and the retained desktop
label. Exact SHA-256 checks pass for all 219 selected paths and the helper.
All 495 NXVM-only files stay excluded; existing tool/test C/H files are exact.
No new state, interface or implementation path is added.

Serial x86 background regression passes 121/121 (144.52 seconds). x64 passes
120/121 (205.19 seconds); its only failure was a document-record ordering error: prematurely
creating an S3 history filename made the active-packet gate expect S4.
The uncommitted premature record was removed and its evidence retained here;
no governance rule or checker was weakened. The failed x64 check reruns 1/1
successfully (0.22 seconds), and x86 governance recheck also passes 1/1.
Thus every background case has a passing result; this is not a claim that
the first x64 full invocation passed. All six manifests and DAG/corpus gates
pass in both suites. Whitespace and final documentation gates pass.
Five native desktop tests per width remain excluded; no RDP/Linux runtime
qualification is claimed. No new trace/media/scratch tree was created.

The owner's pre-existing INI edit (display=window) and modified snapshot stay
unmodified and unstaged. Safety review rejected including the INI based on an
earlier owner exclusion; this delivery does not override that restriction. The earlier
owner-requested RDP escape report is now in TODO with suspected Lib ownership,
unconfirmed cause and diagnostic admission conditions, not a repair claim.

Package hashes remain unchanged after successful incremental builds:
x86 B13CD6242C69B479609F61EA1E4DCCDAD6A956BD65812DF511E72E6093956DDF;
x64 A3D6DAD0702FFDF9E11D71ADEC7D149BA70865D18B775D107B455636476D123F.

Coordinator actual-change review after pushed P1 cec8a3dc confirms five paths:
three governance records and two test-package files. The production tree and
EXEs are unchanged; the imported scheduling lines/hash match upstream exactly.
Review of the original request against the finite ledger confirms no omitted
selected-file difference, and no excluded chip/Core/board implementation was
imported. All eight package exceptions have their subset-only responsibility
above. NXVM's pinned revision and clean shared roots were rechecked. Final
documentation governance passes; only the owner's existing INI and snapshot
remain dirty. Owner accepts and closes S3 on 2026-10-04; T85 stays open.
[S3 closure](../history/M9-T85-S3-nxvm-shared-subset-sync.md) records acceptance.

## Product observation

With `O:\assets\softpc-win95\softpc.ini` and its selected `hdd.img`, a
fresh SoftPC start reaches DOS, but entering `win` does not show the Windows
1.01 startup screen or reach an interactive desktop.

## Objective

Find the first observable machine/host contract violation on this reproducible
Windows 1.01 route, repair it at its actual owner, and prove that `win` reaches
an interactive Windows 1.01 session without regressing existing background
tests or the supplied Windows 95 configuration.

## First implementation-step boundary

S1 first establishes a non-mutating reproduction and a finite execution/video
trace around `win`.  It then admits only the smallest causal repair supported
by that evidence.  If the failure needs a broader machine/device semantic
change, S1 records the evidence and stops for an owner-approved follow-on S
rather than guessing at a guest-version workaround.

## Ownership constraints

- Preserve the recovered `src/app-softpc/softpc.new` source baseline.  A direct
  mirror edit is permitted only for a narrow, source-visible mechanical/ABI
  correction under the coding rule; functional host behavior belongs in
  `app-softpc/compat` or `app-softpc/machine`.
- Do not add a Windows-1.01-specific product branch.  The repaired contract
  must be generally valid for the original controller/renderer path.
- Lib/Common/x86 remain unchanged unless evidence shows their public contract
  itself is the failed boundary; such expansion stops S1 for approval.
- The supplied `O:\assets\softpc-win95\softpc.ini`, `hdd.img`, snapshot and
  other media are read-only test inputs.  Disposable copies/overlays belong
  under the task build tree.

## Delivery convention

Every repaired build refreshes `assets/binary/softpc32.exe` and
`assets/binary/softpc64.exe`, and copies the latter to
`O:\assets\softpc-win95\softpc64.exe`.  The extra copy is a test deliverable,
not a tracked repository asset; no supplied INI or media is rewritten.

## Verification

- Reproduce from a byte-for-byte disposable copy of the supplied INI/HDD.
- Capture enough bounded evidence to identify the failing owner before editing.
- Add focused regression proof at the owning product boundary when a causal
  repair is made.
- Build Release x64/x86; run relevant focused tests and both standard serial
  background CTest presets.  Report desktop/manual verification separately.
- Verify `git diff --check`, documentation governance, and every applicable
  component/mirror gate.

## S1 diagnosis and owner-local repair

The bounded Windows 1.01 run identified the first failed contract at the
Compat DIB handoff.  The original mono painter creates a `640x400x1` DIB;
the detached Compat buffer accepted only 8-bit painters and therefore left
the KVM Window with its initial blank surface.  This is a general source
pixel-format mismatch, not a Windows-version policy.

S1 retains the original painter header and gives it source-format staging
storage.  Compat publishes its existing 8-bit indexed surface after
translating the completed dirty rectangle from the original 1-bit packed
pixels.  The original Core remains unmodified, and the established 8-bit
painters retain their direct byte-copy path.  The focused proof includes a
9-pixel mono row, verifying the first bit of a second source byte as well as
the published dirty rectangle.

The disposable normal-process probe starts the supplied configuration, sends
`start` and `win` through the real Console, and captures the KVM Window.
It reached the displayed MS-DOS Executive at a 640x400 client size. Mouse
interaction was not verified by that capture. The
probe, trace, copied media and capture remain only under `build/` and are not
repository inputs.

## Owner-approved InPort completion

The owner requests correct InPort hardware semantics, minimum complexity and
maximum reuse of the original SoftPC implementation, together with locating
an appropriate Windows 1.01 mouse driver. This extends S1 beyond its delivered
graphics repair; it does not claim that the original interaction criterion
was already met.

The existing guest driver uses the earlier 8255 Bus Mouse interface, not
InPort. Microsoft KB Q28502 documents a replacement MOUSE.DRV for Windows
1.01 distributed on Microsoft Mouse setup media. A later setup-disk driver
is a research candidate until its binary protocol and guest use are verified.
No downloaded driver is a repository fixture or redistributable package asset;
the original user disk remains unchanged and testing uses a disposable copy.

The admitted device boundary is the existing mouse.c owner, its original
quick-event scheduler, the existing snapshot callback/field mapping and
product-owned tests. Functional mirror changes for these InPort semantics
are explicitly within the owner's requested hardware repair. No Bus Mouse
emulation, guest-version detection, alternate input route or Lib/Common/x86
change is admitted. Keep original formatting and register dispatch, removing
the invented bus-probe handshake rather than expanding it.

Finite verification ledger: (1) identity/index and unsupported bus probe;
(2) signed movement, buttons and HOLD; (3) data/timer interrupt gating and
30/50/100/200 Hz scheduling; (4) reset and snapshot timer ownership;
(5) updated-driver Windows 1.01 movement/click; (6) existing product regression
and dual builds. Each member needs evidence before interaction is claimed.
Initial estimate is 5--8 production/test paths, approximately +150--250 and
-100--180 C/H lines; this is an estimate, not a target or permission to rewrite.
Disposable traces are bounded to one five-minute run and 16 MiB per trace,
owned by this task under build/t85-inport; stop owned probe processes after
each run and remove obsolete scratch after recording results.

### InPort implementation verification

The implementation replaces the finite Windows-specific IRQ burst counter with one
existing quick event at 30/50/100/200 Hz. It preserves the original indexed
registers, signed deltas, button/HOLD latching and IRQ9 route, gates data IRQs
by their enable bit, and removes the invented 8255 Bus Mouse probe echo.
No additional thread, device model or shared-component change is introduced.
The private archive registers the timer callback and stores its queue handle.
The owner explicitly approves changing the snapshot format without old-format
compatibility. The device wire layout removes the obsolete probe/burst fields
and records the timer handle; new snapshots remain identical across x86/x64.
Existing old-format snapshots must be recreated. No version discriminator or
compatibility fallback is added.

Verified research driver: Microsoft Mouse 6.24 setup disk `MOUSE.DRV`, 3358
bytes, SHA-256
`8573C81A7ED76C043C722DB5DDC445B5B836D12096303FCA7F8E1EF6DFA05B32`.
Its MREADME.DOC explicitly instructs Windows 1.01 users to replace the Setup
disk's driver and reinstall. [Microsoft KB Q28502](https://msarchive.pcjs.org/kb/Q28502/)
independently documents the original driver's missing InPort support.
The [PCjs Microsoft Mouse archive](https://www.pcjs.org/software/pcx86/dev/mouse/microsoft/6.xx/)
contains the setup disk; this is provenance, not a redistribution-license claim.
Local research binaries remain outside Git in the OS temporary directory.

The supplied HDD combines installation sources and installed outputs:
its root MSDOS.EXE is the one-byte installed placeholder, not the 41904-byte
Build-disk source. Reusing it as installation input caused Setup's generic
space error. The disposable installation used the original Build-disk source
from the [PCjs Win1.01 archive](https://www.pcjs.org/software/pcx86/sys/windows/1.01/ega/),
without changing the supplied HDD. This is not diagnosed as corrupt installed
Windows, and no guest-file-specific emulator workaround was added.

Verification ledger:

- Identity and unsupported bus probe, signed input/buttons/HOLD, reset and
  data IRQ delivery: extended `softpc-mouse-smoke` on both widths.
- Timer rates/recurrence and HOLD suppression: inspect the actual quick-event
  queue and dispatch its callbacks; no sleeps or startup burst assumption.
- Timer ownership: capture/restore the device archive while HOLD is active;
  checkpoint testing also serializes/deserializes an active timer, restores
  its handle/mode, and proves that its next callback generates IRQ9. Both
  widths pass. New-format cross-process x64→x86 and x86→x64 snapshot
  tests pass; these are not evidence of old-format compatibility.
- Real Windows 1.01 x64: install updated driver using real DOS/Setup in a
  disposable HDD, then inject input through Common Machine. Cursor moves;
  clicking A: changes directory; clicking File opens its menu. Captures are
  task-local `before.bmp` and `menu-click.bmp`.
- Real Windows 1.01 x86: same installed copy boots; movement/click reaches A:
  and the guest displays its expected no-floppy error (that run has no floppy).
  This is a click result, not a successful floppy access or menu-open claim.
- Real Windows 3.1 x64: disposable installed-media copy boots; mouse click
  opens Program Manager's Options menu. No guest driver replacement there.
- Release packages build on both widths. Final hidden-background CTest passes
  121/121 on x64 (124.02s) and x86 (122.86s). The five desktop tests per width
  are excluded; no Linux or physical mouse automation is claimed.

Final C/H scope is five files: mouse.c +70/-80, snapshot.h +5/-3,
archive.c +9/-6, mouse_smoke.c +92/-16, checkpoint_smoke.c +22/-8.
Production +84/-89 (net -5); tests +114/-24 (net +90); combined net +85.
All probe processes have exited; original media and user configuration remain
unchanged. Standard dual EXEs are rebuilt; the external
`O:\assets\softpc-win95\softpc64.exe` matches the x64 package byte-for-byte.
SHA-256 x86: `1C1D2CA700AE823FC0FDC0DD60A4B364E0E4C16CA24600312D77FBA3A23955C8`;
x64/external: `9A01E522D40E9FF199133C62990248E516D8133D812F4E6577BA09BCF865130C`.
P2 `ee62ad01` is committed and pushed. Coordinator actual-change review confirms
the ten-path delivery matches the admitted scope: five product/test C/H files,
three governance/evidence documents and two EXEs. Shared corpora and user media,
INI and snapshots are unchanged at that delivery checkpoint.

Similar-issue sweep: all `mouse_init` calls remain in the original BIOS reset
sequence after queue reset; mode writes, input injection, HOLD, device reset
and timer callback are the only controller IRQ/scheduling sites. The old
`loadsainterrupts` and invented test-state/data have no remaining production
references. DOS INT33 is a separate driver, not a second InPort implementation.
The archive callback registry is updated with one semantic ID, never a host
function address. Win3.1's real driver includes its own InPort ID path, confirmed
by read-only driver inspection and actual menu response; the removed 8255 echo
is not required to preserve that path. No guest-version predicate was added.

## Completion condition

The original repro reaches an observable interactive Windows 1.01 state using
the supplied configuration, the repair has one owner and no guest-version
special case, package/copy deliverables are refreshed, and all admitted
verification evidence is recorded for owner acceptance.

## S1 owner acceptance

After delivery the owner explicitly requested replacing the external test HDD
and EXE. The original HDD was backed up before copying the tested updated-driver
installation; both destination hashes matched their sources. INI and snapshots
were not modified. This later authorization supersedes the original read-only
media restriction only for that external test delivery, not repository media
or third-party redistribution. The updated installation is under C:\WINDOWS.

The owner reports successful testing and approves S1 closure on 2026-09-28.
[S1 closure](../history/M9-T85-S1-windows-101-startup-repair.md) records the
whole-S accounting and accepted evidence. T85 remains open without an active S;
this proposal is retained until separate task-level closure.

## S2: indexed DIB pointer regression

Owner reports the repository Win3.1 image has no visible mouse pointer. A
headless reproduction confirms consumed InPort movement but no cursor pixels.
S1 P1 split painter and published buffers for every format; the V7 compositor
still writes the published indexed buffer, which end_update then overwrites.
S1's click-response proof did not verify pointer visibility and missed this.

Keep the original single indexed surface for 8-bit painters and V7 composition.
Only packed 1-bit input needs a distinct conversion buffer. Select storage by
the existing pixel format at bind, not OS identity; skip conversion when source
is already indexed. No extra cursor cache, redraw loop, API or device change.
Expected production scope: dib_surface.c and its private header comment,
roughly +15--30/-15--30; product test additions roughly 80--130 lines.

Finite ledger: indexed writer aliasing; pointer paint/move/clear at actual
update completion; palette-only preservation; mono translation and mono/indexed
rebind; headless Win3.1 visible movement; Win1.01 retained mono; dual builds and
background regression. Each must have recorded proof before delivery. Scan
DIBData, lpBitMap and published-surface users for the same ownership defect.
No change to the InPort repair, shared corpus, original mirror or snapshot ABI.
S2 remains open until owner acceptance after complete pushed delivery.

### S2 implementation and proof

The regression is introduced by S1 P1 `fc74d65e`, not the subsequent InPort
repair. A red test invoking the actual V7 paint callback inside the real
host_start_update/host_end_update pair fails after completion: its white
pointer pixel is overwritten. The same test passes with indexed storage
restored to a single surface. No pointer redraw/cache or callback change is
needed. Conversion remains only for the packed mono format.

Counted C/H changes against `aa719ce5`: dib_surface.c +11/-11;
dib_surface.h +2/-1; vga_frame_smoke.c +71/-0;
text_console_compat_smoke.c +4/-0. Production +13/-12 (net +1), tests
+75/-0 (net +75), combined +88/-12 (net +76). The allocation count, device
state, snapshot layout and public APIs are unchanged.

Focused proof covers pointer appearance after completed update, move/old-area
restoration, hide, bottom/right clipping, palette-only update, generation
invalidation on rebind, and indexed/mono/indexed format switches. Both widths
pass the four focused DIB/VGA/mouse/checkpoint tests. Actual headless Win3.1
frames on x64 and x86 visibly contain the moved arrow; InPort mode 09h and
latched movement confirm the original guest-input path. Win1.01 x64 retains
its 640x400 mono desktop and visible arrow. These are copied-frame observations,
not a claim of new native capture/RDP testing.

Similar-issue sweep command:
`rg -l 'softpc_standalone_dib_surface|DIBData|ConsoleBufInfo.lpBitMap' src/app-softpc --glob '*.c'`.
All eight production files are accounted for: dib_surface.c selects/owns
storage; graphics_console_compat.c hands out that selected pointer; original
nt_graph.c/nt_cga.c/nt_ega.c/nt_vga.c draw through the bound native bitmap;
v7_pointer.c composites the indexed surface; machine.c only reads it for
publication. Indexed painters and compositor now target the same pixels.
Mono retains the original packed writer plus one conversion at update end.
No owner bypass or guest-version condition is introduced. Regression tests
permanently exercise the shared-writer invariant and completion, rather than
only inspecting memory before the point where the defect occurred.

Built delivery candidates: x86 SHA-256
`B13CD6242C69B479609F61EA1E4DCCDAD6A956BD65812DF511E72E6093956DDF`;
x64 SHA-256
`A3D6DAD0702FFDF9E11D71ADEC7D149BA70865D18B775D107B455636476D123F`.
Owner acceptance is pending; this is not S2 or T85 closure.

Final serial background regression passes x64 121/121 (163.92s) and x86
121/121 (135.71s), including snapshot tests and shared manifests/ownership
gates. Five native desktop cases per width remain excluded. Both Release
EXEs are rebuilt; the external x64 copy is hash-identical. Whitespace and
documentation governance pass. Four disposable S2/recheck media copies are
removed after probe exit; bounded logs/captures remain for pending acceptance.
User INI, repository media and the accepted external guest installation are
unchanged. An initial x64 link was blocked by the running test EXE; only that
identified process was stopped under standing owner authorization and the
complete build then passed. Scratch x86 probe linking used the actual generated
x86 toolchain after correcting an initial PATH/compiler-selection mismatch;
no product build configuration was changed.

P1 `8c15e893` is pushed. Coordinator review of the actual committed eight-path
diff confirms the four C/H changes and counts above, two evidence/status
documents and two EXEs. Format selection occurs once at the existing binding;
the V7 writer stays unchanged and mono conversion remains covered. The shared
six roots, original mirror, repository media and INI compare unchanged against
`aa719ce5`. This was the delivery checkpoint before owner testing.

Owner accepts and closes S2 on 2026-09-28; see the
[S2 closure](../history/M9-T85-S2-indexed-pointer-repair.md). T85 remains open.

## S4: DOS idle CPU observation and root-cause research

Original owner request: 准入一个S任务，对cpu占用的现象进行观测、记录，然后对根因进行调研。

Diagnostic extension admitted on 2026-10-04; its executable contract is the
S4 packet in CURRENT. No optimization is admitted. Expected retained changes
are documents only, with production +0/-0 and unchanged accepted packages.

Finite coverage ledger: (1) provenance and confirmed DOS prompt; (2) settled
x64/x86 process and thread CPU; (3) original idle enable and keyboard call
sites; (4) pacing; (5) HLT, pending quick events and event wake ownership;
(6) publication/presentation contribution; (7) bounded follow-up design and
measurement limits. Each entry must receive evidence or an explicit unresolved
disposition. Headless Core/Common evidence cannot stand in for a native Window
measurement. The supplied approximate 96-percent observation is owner evidence,
not an independently reproduced result.

Initial source evidence: standalone compilation does not define NTVDM;
idetect.c initializes ienabled to zero and all detection calls return while
disabled; no production idle_ctl/IDLE_ctl caller was found. The original host
contract describes blocking until interesting activity, whereas Compat only
yields. Separately, pacing spins through yield for sub-millisecond remainder.
These are candidates, not a measured division of CPU cost. No root cause is
declared experimentally confirmed yet.

### S4 observation checkpoint

The existing accepted-S2 headless probes exercise the actual VM driver,
Common executor and original DOS machine, without creating a native presenter.
S3 changed no production code. Probe SHA-256: x64
`A9507A5B82E66B600D770D87AE24BB3F098CBC955679F70637065EFE34D0C6AD`;
x86 `22CE5CDAB1C2456A0DDDE99BC0BA51E7132ECC01B8A8D0BC24215BA41E9227FF`.
The probes were built on 2026-09-28; they are not the package EXEs, and no
fresh build or native Window benchmark is claimed. Source medium SHA-256 is
`2DE4B03A68B1E1AC23D482C3A3402726A853A8520B7ACC370DB694053DFFA3A4`.
Each run used its own disposable media copy; originals were never passed to
the probe's direct writer. Both runs printed RUNNING state and C:\\> before
sampling, settled ten seconds, then sampled three two-second intervals.

| Headless machine | Interval CPU, one logical core = 100 percent | Mean | Private memory |
| --- | --- | --- | --- |
| x64 | 95.53, 100.10, 96.19 | 97.27 | 24.23 MiB |
| x86 | 93.37, 100.09, 96.87 | 96.78 | 24.47 MiB |

The slightly over-100 samples reflect OS CPU accounting and wall-clock
measurement granularity, not more than one executor. x64's hottest thread
contributes 94.75/99.32/96.19 percent; x86's contributes
93.37/98.53/96.09 percent. Other threads are approximately zero, with isolated
0.78-percent increments. Both processes exit normally (code zero); their
disposable images are removed. This reproduces high idle CPU without native
Window or Console painting; presenters are not a necessary cause. It does not
measure their additional cost in a complete product.

A separate x64 run, after the measurement runs, was attached read-only by GDB
for two stack checkpoints. One executor stack is ccpu.constprop ->
c_cpu_simulate -> softpc_machine_run -> vm_driver_run -> emulator_machine_worker
-> base_sync_platform_main. Another has d_mem above that same chain. Main is
sleeping in the probe and native pool workers are waiting. Runtime reads show
ienabled = 0, pacing_enabled = 1 and pacing_instructions = 24032271. No variable
was changed and no guest function was invoked. Debugger pauses are excluded
from the CPU sample intervals. An earlier x86 attach lacked useful unwind
frames and is not used as function-level attribution.

### S4 cause ledger and follow-up boundary

1. Provenance/prompt: measured using the hashes and real text frames above.
2. Process/thread CPU: measured on both widths; reproduced at approximately
   one core even without a presenter. Native package measurement remains
   separate owner evidence, not an independently replicated benchmark.
3. Idle: runtime-disabled detection is confirmed, not only inferred. Search
   `rg -n 'IDLE_ctl|idle_ctl' src test` finds definitions/declarations only.
   Original keyboard wait/status loops call IDLE_poll/IDLE_waitio and timer.c
   calls IDLE_tick, but idetect returns while disabled. Enabling alone still
   leaves Compat host_release_timeslice as yield rather than original blocking
   semantics. This is an incomplete host idle integration, not a Lib defect.
4. Pacing: runtime enabled; platform.c checks every 1024 instructions against
   a one-million-instruction-per-second target. Its sub-millisecond remainder
   repeatedly yields and queries the clock. This is a separate CPU candidate;
   the two stack checkpoints do not quantify its time share. No percentage
   attribution or causal A/B optimization result is claimed.
5. HLT/events: c_main.c drains pending clock/input work and quick events before
   waiting; it waits only with zero interrupt map and zero quick-event count.
   Compat has one auto-reset event, 50-ms host-clock signaling and VM stop/input
   signaling. BIOS input may use nested host_simulate, so idle waiting must
   preserve original continuation and dispatch wake work rather than treating
   it as a snapshot-safe boundary. Full lock/quick-event timing qualification
   belongs to a separately admitted repair, not this observation result.
6. Frames: Common compares copied text before publication and calls the sink
   after releasing frame_lock. No presenter exists in this measured fixture;
   no evidence supports changing rendering cadence to solve the reproduced
   executor consumption.
7. Follow-up: minimally enable/reset original idle detection in the product
   initialization owner and implement its existing host callback's wait using
   existing wake resources in Compat. Do not add a second executor/clock,
   change Lib/Common, or sleep every guest instruction. Qualify keyboard,
   mouse, pause/stop/reset, quick events, timer/audio/serial and snapshots;
   measure latency and idle CPU before claiming 1--2 percent. Address pacing
   separately only if a function-level profile shows remaining significance.

All ledger entries have measured/source evidence or explicit qualification
limits. No repair is implemented, no media/INI/package changes are made, and
tracked production/test code is +0/-0, net zero. The observation report is
ready for owner review; S4/T85 are not declared closed.

### S4 repair admission and implementation

Owner adds: 请你在当前S内修复，然后自行测试看看是否解决。
This explicitly supersedes the diagnostic-only restriction on 2026-10-04;
the active packet records the repair boundary. The source change stays in
Compat platform.c: the existing continuous-run heartbeat enables/initializes
original idle detection and disables it on run exit. Finite-budget CPU calls
remain nonblocking. Original idle classification, guest interrupts, host-clock
period, frame publication, original mirror and shared six corpora are unchanged.

host_release_timeslice checks pending input/control/clock work and otherwise
waits on the existing auto-reset executor event through the HLT wait/failure
owner. A signal between checking and blocking is retained. Actual idle wait
duration is excluded from the existing governor's wall-clock origin so idle
cannot accumulate catch-up execution credit; its rate/check interval/algorithm
are unchanged. No new thread, event, idle heuristic or recovery state exists.

Permanent tests extend platform_failure_smoke for pending input/clock bypass,
finite-budget bypass, native idle wait, the check-to-wait signal race and pacing
origin adjustment. HLT continues to cover the same native wait-failure unwind.
The real DOS restart/Win3.1 roundtrip test also bounds prompt CPU to less than
25 percent of one core over two seconds after heuristic settling; this generous
regression ceiling is not the measured product performance target.

The first scratch relink omitted the embedded firmware resource and did not
remain at a valid RUNNING DOS prompt. Its samples and shutdown timeout are
discarded, not attributed to the repair. After linking the exact existing VM
objects and firmware resource, both probes confirm RUNNING DOS and sample
0.00/0.00/0.00 percent per width (OS accounting resolution), versus prior means
97.27/96.78 percent. This means below sampling resolution, not literally zero
work or a native Window benchmark. x64 stack reads now show ienabled=1,
i_counter=12 and keyboard_io -> idetect -> host_release_timeslice -> native
WaitForSingleObject. Original 50-ms host events continue to wake that path.
Further final-build evidence is recorded before complete delivery.

### S4 final delivery evidence and actual-change review

Final probes use the final production code, the exact existing seven VM
objects and embedded firmware. x64 SHA-256 is
0EE4B624C8B1F030D34EBCE64BF359D86720F4F08DC222DD90AABFE34DCAA068;
x86 is A7208CC153E452FFD9CC2B4F137E79BB012251733607EF02BFAAE31E3D1DE49C.
After verified RUNNING DOS prompt and ten seconds settling, three two-second
samples are x64 0.00/0.78/0.00 percent (mean 0.26), x86 0.00/0.00/0.00
(below accounting resolution). Private memory is 24.22/24.39 MiB respectively.
Both probes exit zero; disposable media and owned processes are cleaned up.
These are headless product-core measurements, not a full native Window CPU
benchmark or a new desktop/RDP input-latency qualification.

Both final Release builds pass. Final x64 background CTest passes 121/121
in 105.22 seconds; final serial x86 passes 121/121 in 145.74 seconds.
An earlier final-code parallel x86 run failed the existing Win3.1 windowed
DOS-prompt roundtrip (120/121); independent focused repeats then pass three
times, followed by the full serial pass. No timeout or assertion was weakened.
The intermittent failure's cause is unproven; it is retained rather than
declared fixed by repetition. Earlier direct-Sleep test code failed the Types
boundary gate and was corrected to the existing Base test sleep before final
verification. Five native desktop tests per width remain excluded.

The finite similar-issue sweep confirms that original idle counters and call
sites remain unchanged; run entry/exit controls their existing enable switch;
finite-budget calls cannot block; pending input/control/clock work bypasses
waiting; the existing auto-reset event retains check-to-wait signals; native
wait failure retains the existing executor termination owner. HLT, quick-event
dispatch, timer cadence, frame publication and pacing rate/check interval are
unchanged. Only actual idle duration shifts the pacing origin. Existing
background input, lifecycle and snapshot regressions pass; no claim is made
that every device workload or native desktop interleaving was tested.

Actual source/test diff: platform.c +20/-7 (net +13); platform failure tests
+34/-0; runtime restart tests +22/-0. Total code +76/-7 (net +69). There is no
new API, state object, thread, event, mirror diff or shared-corpus change.
Two package EXEs and the two task documents are the other retained paths.
Final EXE SHA-256: x86
CDAD3C003A9136962FFB60127BD94BAD7F213E99EAA91844AA0C676CDB76CF6F;
x64 2586446090C690A956FD701AE13F02988C50E75B3CF75ED08C82ECFB0D0AF02F.
Original owner request, admitted scope and actual diff were reviewed together:
the high idle CPU is reproduced and substantially reduced without fixed-loop
sleep, Lib/Common changes or an original-mirror behavior branch. Owner-owned
INI and snapshot modifications are preserved but excluded from this delivery.
Implementation is ready for owner testing; neither S4 nor T85 is closed.

### S4 owner acceptance

Owner states: 非常好，收口S4，验收通过，保持T开放。然后队列任务列一下。
S4 closes on 2026-10-04 after review of pushed observation P1 1bc02185 and
repair P2 a841b5d3 against the admitted request and evidence. The
[closure record](../history/M9-T85-S4-dos-idle-cpu-repair.md) preserves
verification limits and changed-path accounting. T85 remains open without an
active S. Queue order and deferred TODO items are unchanged; no new task is
admitted by listing them. Closure changes documents only, not the tested EXEs.
