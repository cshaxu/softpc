# Shared library quality

SoftPC and NXVM are peers. Compare the exact eight src/test trees for
lib, emulator, x86-debug and x86-ibmpc, then adopt the more complete
verified contract in either direction. No change to either main checkout.

## Scope and completion ledger

Start at SoftPC 312e4595 plus the viewport candidate exported as NXVM
0aee6a4f5. Verify the entire snapshot before taking NXVM 6af0d47b4.
The first branch packet number was provisional. S46 belongs to the
native host investigation on main. The viewport work is delivered here.

- S47 owns the peer import, Window FIFO, settled viewport, UI/Session
  handoff and construction checks. Preserve the frame ABI and input FIFO.
- S48 owns Window message and display cost. Isolate the Win32 policy
  and presentation logic, preserve full RGB validation before publication,
  and skip equal pixel runs without trusting a dropped predecessor.
- S49 owns console text mapping, broker display and PCM worker decisions.
  Preserve independent public validation, host ordering and partial writes.
- S50 owns white-box fixture cost, repeated test setup and final review.
  Keep distinct fault seams and every existing registered identity.

Inventory at admission covers 113 production and 78 test C/header files.
Review units are the ten owners in src/lib/component_dependencies.cmake,
including both audio leaves separately. Types retains host definitions.
Base retains the OS adapters, storage retains its overlay and direct
contracts and MIDI retains message-specific parsing. No new abstractions
for those four absent a concrete finding. KVM base, Window, Console,
logical console, broker and PCM are covered by the steps above. Shared
fixtures belong to their actual test consumers. Recount after structural
moves. Keep a disposition for all 27 functions above 15 estimated paths
(one plus branches, cases, ternaries and short circuits), not a hard cap.
For each step check the actual diff, manifests, dependency graph, registered
tests, package freshness and disposable outputs. Record test timing
separately from measured workload costs. No product speed claim from
test time. Keep T106 open for the owner.

## Window viewport policy

The App selects adaptive sizing only when its content owner can process
requests. An App command result sets `set_content_policy` and names
`content_policy`. Zero-initialized results preserve the current choice.
The optional `note_viewport` provider receives a borrowed snapshot on the
Session thread. Copy any needed values before returning. The product owns
rounding, guest negotiation, executor handoff and stale completion checks.
Guest readiness detection and drivers are outside this branch.

Session forwards the policy to UI. UI remembers it across Window recreation
and posts a FIFO command to a live Window. Stop, reset and error withdraw
the choice. Pause freezes the Window and resume requests fresh bounds.
Window close keeps its existing lifecycle action. No input event enters a
guest queue on behalf of a resize.

The Window thread alone owns native geometry. It writes one latest snapshot
and marks it pending under a private lock. Only the transition to pending
emits a change hint, after releasing the lock. The Session thread passes
the hint's source identity through UI. Reading a matching pending snapshot
clears pending under the same lock. Old source identities cannot consume
a replacement Window's snapshot. Duplicate wakeups have no effect. The
revision is local to the Window lifetime. Neither the frame exchange nor
the size of the input event carries viewport state.

See [Window behavior](../design/UI.md#adaptive-content) for the visible
contract. Rebuild Session providers and consumers together after the command
result and provider additions. No change to the frame layout is required.


## S47 local verification

All 328 files matched 0aee6a4f5 before and 6af0d47b4 after import. Sinks are checked before allocation in both public constructors. Only those two production paths call the internal initializer. Preserve native callback cancellation checks. First cold link failed after 152.132 s because the presentation shutdown fixture lacked both UI operations. Updated the only App UI double and resumed with 96 build steps. Fixed and adaptive modal, reset, stale source, capture, retirement and shutdown tests passed. Frame layout and keyboard dispatch stay unchanged.

Windows test.cmd full from lib through App at 312e4595 plus this change. {"checks":20,"unit":193,"integration":19}. Seconds {"configure":1.972,"build":4.852,"tests":26.699}. Built executable SHA-256 54305a1a5defee58996dc2cea2765f19f11c3e588bff35a8edac94385b9de281. Tracked source and test additions/deletions including manifests {"src":[296,74],"test":[184,7]}. Local only per owner. No release or push.


## S48 local verification

First build exposed an implicit keyboard type dependency. Added the direct header. Whole-row precomparison passed 232 but cost 3.854 ms/static frame. Removed the redundant scan. QPC, x86 release render object, 96 frames per case at 1920x1080, final pixels checked. Static / one changed pixel / full rewrite including generation, ms per frame: S47 3.220 / 3.045 / 6.819, final 1.887 / 1.335 / 1.208. Host load uncontrolled. No whole-product inference. Preserve invalid baseline redraw, palette resolution, padding and Fixed sizing.

Windows test.cmd full from lib through App at c3edcab6 plus this change. {"checks":20,"unit":193,"integration":19}. Seconds {"configure":1.442,"build":5.548,"tests":24.767}. Built executable SHA-256 1e9fa44e75a8b9e17f65307bab96da24ba6cd25b4bd0292f6a14705a0c6528ac. Tracked source and test additions/deletions including manifests {"src":[392,328],"test":[4,2]}. Local only per owner. No release or push.


## S49 local verification

Keep control selection and FIFO copy under the lock, native calls outside, partial acceptance and epoch gating under lock. Cancellation returns to worker exit. Separate palette and geometry, cells, cursor and successful cache commit under the existing broker lock. Resolve each font underline bound once per frame and share glyph mapping. No new mutable cache, public contract or timing change. Registered failure, cancellation, palette, clipped write and cursor paths retained. Timings below are qualification costs only.

Windows test.cmd full from lib through App at 49b749e8 plus this change. {"checks":20,"unit":193,"integration":19}. Seconds {"configure":1.51,"build":7.811,"tests":24.734}. Built executable SHA-256 6ba6f90d41f6b67f60a9d84d6893aabf3052f9c0b367d5efa1762904e378d60c. Tracked source and test additions/deletions including manifests {"src":[193,147]}. Local only per owner. No release or push.


## S50 local verification

Initial fixture builds caught mailbox pointer arguments and the final cooked read crossing the line buffer lifetime. Fixed both before testing. The early Fixed title double-click keeps the pre-frame dimensions via the existing zero-size check in resize_client. The three MIDI cases use the private declaration and library. No product changes in this step.

Windows test.cmd full from lib through App at 14eb38db plus this change. {"checks":20,"unit":193,"integration":19}. Seconds {"configure":1.413,"build":3.567,"tests":24.896}. Built executable SHA-256 4326ac1bb70ac8d930d86d8b73be9ab945dea143f7400553b7bafcaf031d195a. Tracked source and test additions/deletions including manifests {"test":[229,195]}. Local only per owner. No release or push.

## Seven-point review

Count C and header lines in Lib only. Complexity is a review heuristic,
one per function plus control branches, cases, ternaries and short circuits.
The initial sample includes the viewport candidate. This is not compiler CFG data.

| Owner | Initial peak | Final peak | Disposition of initial functions over 15 |
| --- | ---: | ---: | --- |
| types | 3 | 3 | No outlier. Keep the OS definitions here. |
| base | 23 | 23 | Keep directory traversal, keyboard decode, UTF-8 validation and native plus portable wait contracts distinct. |
| storage | 12 | 12 | No outlier. Direct and overlay semantics stay separate. |
| kvm-base | 27 | 27 | Keep matcher transitions, character submission and cursor wrap semantics. Constructor checks stay at both public leaves. |
| kvm-window | 72 | 66 | Split rendering and Fixed zoom. Retain single native message dispatch, frame and mailbox ordering, raw mouse deltas, worker cleanup, surface ownership, client sizing and both aspect constraints. |
| kvm-console | 20 | 17 | Hoist underline bounds and share glyph resolution. No cache past failed output. |
| console | 20 | 20 | Validate untrusted frames at the logical API. |
| console-broker | 36 | 28 | Separate surface, cells and cursor. Keep the read loop and display restore ordering. |
| audio-midi | 20 | 20 | Short-message length checks depend on status. Link shared packet interpretation. |
| audio-pcm | 40 | 19 | Separate control, wait and submit. Keep native attach and public construction failure unwinds. |

1. Removed repeated required-sink checks. Keep callback lifetime checks and public frame validation.
2. Private presentation code stays in Window. No App dependency in Lib or Emulator.
3. MIDI tests link the common implementation. The two platform seams still
   exercise their own backend code. Keep private identity exhaustion and
   native failure injection local. Direct C inclusions in test/lib changed
   from 60 to 59 including two new presentation seams.
4. Production estimate 2577 to 2591, peak 72 to 66, functions above 15
   from 27 to 25. Extra helper entry points count too. Remaining message
   cases share the same default handling. No second dispatch table.
5. Production 113 to 115 files, 10536 to 10644 lines. Preserve single
   owners for host calls, FIFO, display baseline and completed console cells.
6. See S48 for pixel costs. Qualification seconds are host observations,
   not evidence of PCM or console speedup.
7. Test files remain 78. Split capture, timer/control, resize, motion,
   registration and cooked input in place. Test peak 113 to 62.
   No new test process, duplicate scenario or changed registered identity.
   Windows only. Peer import and Linux qualification remain outside this review.

S50 local code review at 5ef7dd5f. All four branch steps are local only. No push, external delivery or T closure. Main owns the independent research.
