# M9 T107 S27 Test correspondence

Owner accepted P1 (4fe36087) and P2 (c00a30a7) and closed S27.
The coordinator checked the approved tree, matching main revision, test
inventory, cleanup and preserved source baseline. Against 2d158ab4,
git diff --shortstat shows zero source changes, test +1486/-1179 and
root CMake and tools +274/-54. The two follow-ups remain in the
[review ledger](../states/TODO.md). T107 stays open.

Original requests

> 我们最新的test的引用和测试内容范畴和src要严格对应。批准 请你执行。批准S27追加P提交，按照从内层到外层的顺序，把剩余五组测试归属问题全部治理干净。公共十组件仅限本次测试整改解冻，生产代码保持冻结。采用多agent并行执行，严格落实八项质量规范，补齐programmatic门禁，不降低有效测试覆盖，自行设定目标持续执行到全部完成，老规矩大五件套。

Baseline 2d158ab4 contains 269 tracked test files. Cover the whole test
tree by owner and role, including support, validators and build inputs.
For each group, inspect dependencies, what its assertions observe, its
source owner and its registration. Keep authorized units and assembly
cases, correct private VGA boundaries and detectable permission gaps,
record any wider or frozen migrations with their receiver and proof.
Review is complete only when every group has a disposition and the
applicable probes and full inventory pass. Production and shared trees
stay frozen.

## Review ledger

Count files by path at admission. The disposition applies to each member
in the group unless narrowed below. Keep the unlisted cases, supporting
scripts and registration with their existing owners. A group review
covers dependencies and representative assertion paths. It cannot certify
every assertion by examining its name.

| Test root | Files | Disposition and evidence |
| --- | ---: | --- |
| lib | 95 | 56 C files including 43 smoke drivers. Keep native behavior and host failure injection with the provider. Split common assertions and storage offsets as described below when unfrozen. |
| kvm | 43 | 29 smoke drivers. Frame ownership and native message counters need migration. Keep the input ledger, rendering and desktop integrations. |
| emulator | 26 | 19 smoke drivers. Keep presentation coordination and product assembly. Separate isolated KVM hotkey policy from the presentation harness. |
| x86-debug | 10 | Seven drivers. Assembler bounds, monitor and machine-adapter checks remain with their implementation owners. |
| ibmpc-product | 8 | Five drivers. Keep Command, Entry, Floppy, Hotkey and Debug result behavior with their consumers. A combination under Entry is an assembly check. |
| app-softpc | 69 | 57 C files at admission. Keep Product tests, native fault probes and CPU profiles. Correct fixture permissions and move native DIB expectations below. Record remaining device-level cases separately. |
| integration | 16 | 12 C files plus support. Keep joint process, package, native endpoint and runtime behavior. No new unit uses desktop or native audio. |
| top level | 2 | Keep the ownership index and suite template. Suite registration now records the case sources for the existing build check. |

The sweep used git ls-tree for membership, source and assertion searches
with rg, the real compile_commands.json, ninja -t deps, nm on the two
frame test objects, target source properties and the CTest inventory.
The source and negative probes use tools/checks/x86_boundary.mjs and
tools/checks/x86_boundary_negative.mjs. CMake runs build_ownership.cmake
against both the configured targets and diagnostic fixtures.

Two additions are the Compat test contract and its native implementation.
The resulting 271 files include 70 distinct App and integration C sources
compiled on Windows. All 204 compile records under test/ have corresponding
Ninja dependency records. The four non-Lib shared packages have 67 C/H
files and 60 smoke drivers. Their 61 compiled records have no Windows SDK
headers. The 24 implementation includes inspected there stay with the
source owner. The Lib build covers 53 distinct C sources. Linux-only
sources outside this profile were read, not built as a Linux product.

## Changes and proof

- A Compat test could include the root execution fixture and reach Machine.
  Product could import the platform probe via a relative path. The old
  four-character path removal also misclassified test/ paths. Resolve
  both roots, match private fixture directories and allow only named users
  of shared contracts. The negative suite adds 19 rejection scenarios,
  including a test header masquerading as a production interface, raw
  display types and direct native imports. Positive paths include the
  provider, Machine VGA test and integration partition test.
- Six of seven foreign-source trials passed the old check. A Config target
  could also compile the Machine VGA driver. Check direct and propagated
  sources, exact grants for shared helpers and native fixtures, registered
  suite inputs, owner-qualified case names and ordinary driver targets.
  Negative probes distinguish a missing source owner, a same-name case
  registered at another layer and an unauthorized consumer. Preserve the
  four existing App uses of Lib File and PCM fixtures.
- Machine previously knew the layout of a bitmap header, palette, native
  handles and console cells. Compat now owns native stimuli, damage and
  generation, pointer overlay, text clear, cursor metadata and raw RGB
  observations. Its seven invalid header cases assert status and no pixels.
  The observer independently checks the real Machine copy result, no frame
  on failure, preserved pending damage, two padded rows, all six RGB values
  and 256 palette selections. The XP test declaration header checks the
  painter ABI against the real host header in the provider. Machine no
  longer includes the DIB, native console or original nt_graph header.
  The same two executables still run the tests. No new production entry
  point, test binary or lower-to-upper include was added.

## Findings outside the private VGA repair

P1 recorded the following ownership decisions. P2 resolves them below.
No shared source, test, manifest or production mirror was edited.

- The two Lib Base keyboard drivers run common surrogate and repeat checks.
  Both sync drivers exercise common null and argument rules too. Test
  these once at the Base root and keep native conversion and primitive
  failures in each leaf. Storage's root test directly checks platform
  seek and tell at offsets 7 and 4097. Move those checks with their
  providers and retain the public exact-write assertion.
- The Console text contract and Window frame-copy tests resolve seven
  and six external KVM Base symbols respectively. Their independent
  layout, validation and copy contracts belong in Base. Native message
  translation counts in Window should move to Lib Window. Retain observable
  KEY sequences and reset behavior in KVM.
- Emulator presentation directly asserts KVM fullscreen and mouse-release
  hotkeys. Keep assertions about coordinated presentation in Emulator and
  transfer isolated action outcomes to KVM Session. Product's Machine test
  assembles a real publisher with Machine. This does not grant Machine
  permission to depend on that publisher.
- The recovered XP ABI still brings windows.h into 19 of 26 Machine test
  sources and nine non-Win32-path Compat sources. The VGA test still
  exercises original guest display code. It is not a portable-only unit.
  Split original timer queue and 8042 checks from Machine orchestration
  with dedicated XP probes in a further owner-reviewed migration. Keep
  the existing XP painter binding in its test owner. A direct include
  gate cannot settle the ownership of a behavioral assertion.

## Eight-area review

Production and XP content are unchanged. There is no new guest workload
or runtime performance claim. Against d81eafbc the four affected test C/H
paths change by +614/-528. A lexical count excluding comments and literals
adds one per function and per branch, loop, case, ternary and short circuit.
Functions move from 50 to 62, total CC from 479 to 481 and peak stays 38
in the existing EGA dirty-alignment matrix. The extra surface is a test
contract separating host mutation from frame observation. Shared fixture
access is directional. The two CPU profiles use the same test source.
CMake and four check files change by +172/-29. Registration, dependency
and assertion reviews cover distinct failure modes. Three parallel reviews
shared the existing build and negative suites.

The first full pass took 73.93 s and passed 247/247. During self-review,
three absent-owner probes could be rejected first by the new consumer
rule. Require the original reason and add a same-name wrong-layer probe.
Repeat full qualification on this corrected candidate.

The first corrected full run took 53.10 s with 246/247. In the Win3.1
restart test, stage 2 reached the windowed prompt but the first injected
C did not produce the expected echo within the caption check. The
diagnostic printed the expected hash a6394005 and a 640x480 frame at
sequence 54. This run rebuilt only the stamped product entry and its
executable. The runtime test was unchanged. Two isolated repetitions of
the same test passed in 24.46 s and 24.33 s. Keep the original 15 s
caption wait, guest input sequence, parallel schedule and assertions.
No cause has been established.

Final full qualification passed 247/247 including the SPC386 and SPC486 VGA
profiles, 207 units, 20 integrations and 20 checks. Desktop and native audio
were included. Wall time before Git was 52.54 s with build 1.899 s,
timestamp rebuild 1.752 s, publication 1.268 s and tests 41.986 s.
Both releases matched SHA-256 1c732b8adfa82939511d2e84f772eefaf6b1e094ab6e939ee65cf2f363b14b76.
INI and media checks passed.

## P2 admission

Owner approval expands the test scope at 4fe36087. The P1 review above
describes the original freeze. P2 only unfreezes affected tests. No
production source changes or changes to the XP projection are permitted.

| Order | Owner | Required handoff and proof |
| --- | --- | --- |
| 1 | Lib Base | Character decoding and common synchronization arguments go to the root. Keep native failure and conversion behavior. |
| 2 | Lib Storage | Exercise platform offsets in native units and keep the caller's exact transfer checks. |
| 3 | Lib Window and KVM | Native translation belongs to Lib. Frame contracts belong to Base. Check observable KVM sequences, profile links and positive and negative gates. |
| 4 | Emulator | Transfer isolated KVM decisions to Session in KVM. Retain Emulator coordination and assembly coverage. |
| 5 | App | Separate guest queue and controller assertions from Machine setup. Trace recovered ABI and portable dependencies on both CPU profiles. |

The three test workstreams own disjoint paths. The coordinator integrates
in the order above and checks case registration, dependency closure and
negative diagnostics before one full repository delivery. Compare changed
assertions and the full case inventory with P1. Stop for lost coverage,
a frozen edit, or a failed gate.

## P2 disposition

P2 addresses the five groups above at 4fe36087. P1 findings and
measurements refer to the earlier revision. Production, including the
mirrored tree and generated templates, stayed frozen.

| Receiver and executable | Transferred checks | Retained consumer checks |
| --- | --- | --- |
| Lib Base, lib.base/keyboard_decode and lib.base/sync | UTF-16 halves and repeat counts, rejected sequences, argument errors, 63/64 wait boundary, cancellation priority and the signal left for the next wait | Both platform suites exercise physical identity, primitive calls and failures. Win32 checks its native 64-handle wait. |
| Lib Storage, both platform file cases | Write one byte at offset 4096, inspect the position at 7 and the end at 4097 | Storage keeps exact writes, byte counts, close and failed operations. |
| Lib Window and KVM Base | Lib Window counts native translations for physical keys and packets. kvm.base/kvm_frame_copy and kvm.base/text_frame_contract cover frame data, including rejected RGB tails. | KVM checks emitted characters across freeze and reset, frame preservation, damage and notifications. Both frame-only targets link KVM Base and Lib Base, with no leaf library. |
| KVM Session | Test unhandled and stale events, absent and recreated windows, CAI, CAF under both text preferences, failed CAF and CAM, retries and viewport identity and revision | Emulator Presentation still drives the display switch and verifies frame replay, failed publication, recovery and assembly. |
| App machine suites, SPC386 and SPC486 | Original system tests own quick events, archive and PIC stimuli. Keymouse owns 8042 ports, translations, scan sets, delayed refill, EOI and restore. CCPU owns the x87 page and span probes and all 288 bit-index combinations. | Machine owns boot, breakpoints, accepted and refused scancodes, IF and IRQ delivery, rejection with unchanged stack, and reset. Device fixtures cannot include Machine. Each case runs in its own process. |

The CPU split follows the same finding as the keyboard and queue.
Machine executes the prepared program. The expected registers, memory and
faults belong to the instruction tests. The three tests share one fixture
for reset and execution. The IRQ test retains the real host reset and
interrupt callbacks as stimuli. Their declarations remain in the binding
inventory.

### Evidence and eight-area review

- Scope and runtime cost. No production files changed. Test-only work
  carries no guest performance claim. Production calls, threads
  and executables are unchanged apart from the release timestamp. The two new Base units have separate test
  processes. The new SPC386 queue case reuses the existing suite.
- Complexity. The P1 lexical convention over the union of changed test
  C/H paths gives 161 to 175 functions, CC 941 to 956 and peak 37 in the
  x87 page matrix. Fourteen points are new function bases. The measured
  decision count rises by one. The KVM test peak reaches 35 including
  short-circuit assertions. The Emulator test peak falls from 35 to 30.
- Boundaries. Test sources and build registrations move together. The
  shared verifier invokes owner checks implemented within the consuming
  KVM and Emulator packages. No new dependency from Lib to either.
- Size. Git counts 38 test C/H changes (+742/-602), 4966 to 5106 lines.
  Total test changes are +872/-651 including build files and manifests.
  Root build and four check files are +105/-28. New driver interfaces
  separate the SDK-bound device probes from their callers.
- Dependencies. GCC include traces, compile_commands.json, Ninja deps and
  link records cover 215 test compilations of 190 sources. All eight
  Machine records for IRQ and the queue, keyboard and instruction drivers
  lack XP include roots, XP source headers and windows.h. Thirteen other
  Machine cases and nine Compat cases outside native directories still
  use the original XP ABI through insignia.h, including device and CPU
  configuration, archive, painter and host fault checks. The checker scopes that access
  to the reviewed names. No portable test gets direct native operations.
  All App test builds reject forced includes and macro files.
- Correspondence. Of 247 prior names, 236 remain and eleven moved,
  two frame and nine App registrations. Add the two root Base cases and
  the SPC386 quick event case. Positive and negative fixtures check the
  old case owner, driver grants, reverse includes, similarly named
  neighbors, indirect SDK access, foreign helpers, platform arguments,
  frame-only tests and direct hotkey assertions. These checks cover
  detectable forms. Review also traced the individual moved assertions.
- Efficiency. Parallel focused checks used separate build directories.
  Independent Lib checks passed 12/12. A copy of the ten shared directories
  passed both KVM and Emulator boundary, negative and manifest suites
  (6/6) after moving the owner checks. Full qualification used eight slots.
- Symmetry. Both CPU profiles share the same test driver files and
  distinct case registrations. Common decoding and wait behavior are
  checked once. Windows exercised the available Linux test doubles. Native Linux
  execution remains unverified. The frozen source-side checker retains one unused historical
  fixture spelling. The test verifier rejects its cross-layer use.

### Qualification

The first full candidate passed 248/250 in 99.22 s. The inward dependency
check caught a KVM path in the shared Lib test scanner. The fix moved the assertions
to the owner scripts and retained the original inward rule. Win3.1 restart
again timed out on the first C of CLS after Alt+Enter (stage 2, 640x480,
sequence 56, expected a6394005). Two isolated repetitions of the unchanged
test passed in 24.15 and 24.36 s. The original timeout, guest input and
parallel schedule remain in force. The cause of the intermittent miss
has not been established.

The final full qualification passed 250/250, including the unchanged
restart test in 25.92 s, both CPUs, desktop and native audio. Prior cases
retain their labels, timeout, processor count, skip code and locks.
Of the 250 cases, 210 are units, 20 integrations and 20 repository gates.
The cached build took 3.172 s, timestamp rebuild 2.405 s, publication
1.647 s and tests 58.006 s. Total wall time before Git was 73.38 s.
Both destinations rejected stale timestamps and matched SHA-256
6fdd11773fece594a058550e56816ab586e3f13e32d18d704e69479bca419347.
Both INIs and installed guest media were preserved.
