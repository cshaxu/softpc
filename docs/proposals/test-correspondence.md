# Test correspondence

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

These are follow-up ownership decisions in the [review ledger](../states/TODO.md).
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
