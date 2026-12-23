# T106 shared quality sequence

## Scope and order

The owner inserted three passes before the former post-split reviews.
Only S66 is admitted. S67 and S68 require separate admission. Retain the
independent Me investigation in Queue. No NT console viewport policy.

| Part | S66 Lib | S67 KVM | S68 Emulator |
| --- | --- | --- | --- |
| P1 Platform ownership | Types vocabulary, Base operations, device and Broker policy | Window motion ownership, capture and Console worker | Audit OS operations hidden behind platform aliases |
| P2 Contract ownership | Remove outer policy from data and descriptions | Stable Window inputs, session preferences, publisher and frame state | Embed inner options, inspect control, guest and presentation state |
| P3 Regularity | Public and provider naming, lifecycle and output roles | Console alias, output names and paired leaf APIs | Control vs session/control, presentation planning, options and callbacks |
| P4 Defenses | Validate once at true boundaries | Frozen prefix repeats, mailbox outputs, ACK and teardown | Queue generation, stop, exit and cleanup |
| P5 Test ownership | Match owners, fixtures, checks and standalone prerequisites | Retirement, capture, damage and publication test responsibilities | Machine and Control isolation, Presentation grants and assembly tests |
| P6 Complexity and scale | Simplify measured hotspots and qualify shared closure | Window dispatch, sizing and consumption | Event loop, guest thread and composition |

Original S66 through S71 shift by three: S69 post-split presentation,
S70 Machine, S71 Session, S72 x86-ibmpc, S73 x86-debug, S74 App SoftPC.
Reassess overlap after S68 before admission. The first three scheduled
reviews concern behavior and design beyond the horizontal audits.

## S66 extension at 335fd83b

P7 reviews every owned constructor and release contract. P8 checks every
platform fixture against the public tests and preserves native assertions.
P9 checks direct header ownership and use of service interfaces from both
platforms. Repeat the original inventory, plus any new test fixtures.
Peers d7a6b5d747 and d062a80445 remain read-only. Use full delivery for
each pass and repeat the independent export after P9.

## S66 coverage ledger

At b1e72c7b enumerate git ls-files src/lib test/lib (100 + 66 paths,
including manifests). Unit of coverage is each tracked file per relevant
pass. Types, Base, Storage, PCM, MIDI, Console and Broker own their
implementations and matching tests. Root scripts, fixtures, checks and
guides are shared infrastructure. Review every provider pair, every
interface declaration, all call sites of changes, and consumers in
SoftPC, NXVM 1114b48f67 and NTVDM64 0d7b5ccd0b working trees.
Classify as changed with regression proof, retained with reason, or
transferred to the next owner. Repeat inventory and boundary checks on
the final tree. Require no unresolved in-scope path, both CPU profiles,
full unit and integration coverage, independent ten-directory build,
two verified publications, reviewed commits and remote confirmation.
Use eight quality dimensions for each delivery. Baseline C/H production
80 files, 6284 lines, lexical CC 1156 peak 20. Tests 48 files,
6227 lines, CC 1154 peak 31. Count each function plus decisions,
case labels, logical operators and ternaries after stripping comments
and strings. Treat these as comparative measures only.

## P1 Platform ownership

Only the Console producer writes the Lib frame. Across the three trees,
kvm_text_cursor_shape already rejects negative or out-of-frame coordinates,
disabled cursors and invalid spans. Its output dimensions match the frame.
Remove the duplicate Win32 coordinate checks and constant Lib cursor_phase.
Keep the source phase for Window, host blink and percentage conversion for
Console. Existing mode by phase matrix now checks the effective visibility
and span, plus four outside edges. Provider gate covers both OS trees.
No viewport behavior changed. Reviewed Types wrappers, Base native queries,
Storage file IO, PCM endpoint conversion and MIDI queue operations. Their
OS constraints remain local. Production C/H -4 lines, CC -5 (cursor 15 to
10). Tests +5 lines, CC +1. No extra path, thread or allocation. The first
run missed the new proposal in the Git index (242/243). Stage new paths
before qualification. Rebuild affected peers together.

Full run-21414-2441, 20 checks + 203 unit + 20 integration, 243/243.
configure 2.031 s, build 2.5 s, rebuild 2.245 s, publish 1.623 s, tests 36.294 s.

## P2 Data ownership

The stream alone owns PCM worker, queue and control state. Neither platform
consumes these fields. The private platform contract now sees an incomplete
type. The layout gate rejects a leaked definition. White-box tests explicitly
own their synchronization includes and define task setup after the actual
stream definition. Lib documentation and comments describe local concepts.
Production C/H -2 lines, tests +5, CC unchanged. No runtime change.

Full run-21914-8547, 20 checks + 203 unit + 20 integration, 243/243.
configure 1.983 s, build 13.164 s, rebuild 2.714 s, publish 1.806 s, tests 68.415 s.

## P3 Regularity

Matched C declarations, definitions and test doubles by symbol and parameter
position. Cleared 13 initial mismatches, including the Broker doubles.
Aligned platform output names on both platforms and applied the existing
order check to both audio provider contracts. PCM pause takes an in/out
frame limit. MIDI destroy retains the empty-slot contract and only clears
after successful close. Documented unbound text versus frame writes.
No ABI change, production C/H -1, tests unchanged in size, CC unchanged.

Full run-22632-13901, 20 checks + 203 unit + 20 integration, 243/243.
configure 1.774 s, build 23.752 s, rebuild 2.352 s, publish 1.624 s, tests 50.771 s.

## P4 Defenses

The sole MIDI short-message sender supplies local packed storage in all three
trees. Keep data, length and public boundary validation. PCM creation
allocates zeroed state and the worker publishes attach status before use.
Base task destroy accepts null and both PCM providers consume empty slots.
Existing create, attach, fatal join and retry tests cover these paths.
Keep normal teardown guards where work precedes destruction. Preserve
Storage lease conflicts, external length checks, atomic lifetime, Broker
generation checks and Console detach barriers. Production C/H -3 lines,
CC -3 (pack 20 to 19, create 16 to 14). No changed test expectations.

Full run-23073-23144, 20 checks + 203 unit + 20 integration, 243/243.
configure 2.857 s, build 7.361 s, rebuild 2.454 s, publish 1.813 s, tests 40.905 s.

## P5 Test ownership

Retain Linux unsupported creation with sentinel clearing. Exercise all ten
public empty-output checks in the shared MIDI suite. RAW reader receives
focus gain then loss after keys and redraws. Require exactly one reset on
loss, keeping stale-generation and IO failure assertions. Removed the reset
forwarder. Split RAW and mouse assertions within the same executable.
Production C/H -5 lines, CC -1. Tests +23, CC +4, reader main 31 to 4,
suite peak 31 to 27. Support owns test composition only. Independent export
uses test/lib/support. The KVM guide covers FIFO ACK. Carry the outdated
Windows-only fixture wording to S68, since the fixture now uses Base and
C11 thread-local identity. Keep the documentation reminder open until then.

Full run-23396-5892, 20 checks + 203 unit + 20 integration, 243/243.
configure 1.831 s, build 5.694 s, rebuild 2.295 s, publish 1.532 s, tests 42.75 s.

## P6 Complexity and final review

Use one 16-byte status-length table for system short messages. Zero
denotes unsupported status because count zero is rejected first.
The channel rule, byte validation, packing and platform wait are unchanged.
An isolated i686 GCC -O2 comparison with P5 covered 256 statuses times
256 values of each data byte times counts 0 through 4. All 83,886,080
status and output pairs matched, including untouched output on failures.
Permanent tests check every system length and both bytes of song position.

### Eight quality areas

- Performance. Mixed channel and system messages in alternating ABBA order,
  six samples per version. At 8M calls, wall ms before 48.61/38.92/57.17/
  44.77/43.18/38.26 and after 37.98/43.82/59.86/56.70/59.52/37.24.
  Rechecked 40M with thread cycles per call before 9.75/12.04/11.04/
  13.63/11.89/11.64 and after 10.50/10.47/14.95/15.98/11.31/11.35.
  Medians 11.765 and 11.33, identical checksums. High variability.
  Native audio and desktop regressions passed. No guest speedup claim.
- Complexity. Lib production CC 1156 to 1137, peak 20 to 17. Pack 20 to 9
  across P4 and P6. Wait-many and audio attach retain OS failure handling.
  Lib tests 1154 to 1160, peak 31 to 27.
- Boundaries. Recounted the same 100 source and 66 test package paths.
  Changed members map to P1–P6 above. Retain unchanged contracts, OS
  providers and verification files under their existing owners. No new
  component, function shim, guest or XP change.
- Scale. Lib production 6284 to 6267 lines, tests 6227 to 6261.
  Including the one KVM consumer and its test, production C/H +74/-92,
  tests +157/-117. The extra tests are focused on boundary behavior.
- Direction. Private worker state stays local. Consumer rebuild required
  for the changed Lib frame. KVM CC unchanged in production, +1 in tests.
  Component DAG and negative checks passed.
- Test ownership. Exported just ten directories into a fresh root and
  configured test/lib/support. CTest 136/136 in 21.66 s, 131 unit and
  five integration including desktop and native audio. Linux support
  remains contract-only. No exclusions from full x86 qualification.
- Execution. Parallel research, serial reviewed candidates, cached builds,
  timestamp rechecks and two digest-verified publications per pass. P2
  exposed an incomplete type in the white-box factory. Define its body
  after the implementation and requalify. For isolated GCC arguments
  quote the dotted Ninja include path in PowerShell.
- Symmetry. Final declaration/definition comparison found no remaining
  named parameter mismatches in Lib C implementations or doubles matched
  to Lib headers. Platform vocabulary and provider checks passed.
  No outstanding Lib path. KVM and Emulator audits require admission.

Full run-23968-19087, 20 checks + 203 unit + 20 integration, 243/243.
configure 1.999 s, build 6.259 s, rebuild 2.572 s, publish 1.744 s, tests 38.541 s.

## P7 Owner slots

All five double-pointer close/destroy calls reject a missing slot and
succeed for an empty one. Only MIDI changed its result. SoftPC sb_midi.c
passes a real slot, neither peer had an external production MIDI destroy
call. Storage consumes on IO failure, while live audio handles require
retry. Single-pointer release stays null-safe. Both Base hash providers
now clear a writable slot on failure as Base sync does. All three Storage
callers pass a valid address and check status before use. No wrapper.
The MIDI null regression failed before and passed after. Injected allocation
failure into the portable and Windows hash providers in isolation. Both
left the sentinel before and cleared it after. Production C/H +6 including
contract comments, tests +1, unchanged CC. No changes to playback, hashing
work or synchronization. Public header changes required outward rebuilds.

Full run-25885-4178, 20 checks + 203 unit + 20 integration, 243/243.
configure 1.889 s, build 49.202 s, rebuild 1.865 s, publish 1.891 s, tests 40.542 s.

## P8 Test ownership follow-up

Rechecked native and common Lib drivers. Moved PCM create, gain and destroy
null-argument checks to check_delivery, added empty-slot success. Kept
unsupported platform creation and sentinel clearing. Both sync providers
now execute common cancellation, invalid mode and wait checks from one
owner fixture. Windows retains 64 actual handles and thread fault counters.
WinMM invalid messages assert zero real submissions, a platform check.
Root path comparisons still exercise both OS fakes. Existing boundary
checker rejects opposite providers, unauthorized fixture users and direct
null argument cases with positive and negative controls. No new binaries.
Production unchanged. Test C/H +18 lines, +1 CC including the shared
function, Win32 main 23 to 21. Kept both existing host drivers. No Linux
runtime was added. The new header is the only added inventory member.

Full run-26499-26030, 20 checks + 203 unit + 20 integration, 243/243.
configure 2.368 s, build 4.007 s, rebuild 2.445 s, publish 1.785 s, tests 41.202 s.

## P9 Platform contracts and final recheck

Three repositories had the same direct project header sets in 21 native
non-Types C/H files each. For each owner, constrain neutral headers to
its provider contract and required lower services. Retain Types and
same-platform private access under the existing component rules.
Use the cached headers to derive service names for Audio, Console, Broker
and Storage. Native focus is implemented directly. Preserve Base primitives
and the existing private callback and field rules. No second source scanner.

Before the change the new foreign contract probe was accepted. Both
platforms now reject unrelated private headers, upward public dependencies,
service calls, addresses and aliases. Legitimate native includes, comments
and strings pass. Corrected an early matching rule that mistook callback
return types for service names and grouped alternatives to fit CMake.
The checks cover structural access and recognizable policy expressions.
They cannot prove semantic equivalence of arbitrary rewritten algorithms.

### Extension qualification

- Performance. No changes to steady-state sample, device or digest loops.
  Two slot initializations affect construction only. Native audio passed.
  No guest performance claim.
- Complexity. Lib production CC 1137 peak 17 unchanged, tests 1160 to 1161
  peak 27. One shared test function feeds both host fixtures.
- Ownership. Recounted 100 production package and 67 test package paths.
  Only the shared Base fixture was added. No new production dependency.
- Size. From 335fd83b production C/H +15/-9, tests +33/-14, verification
  CMake +81/-2. No extra runtime state or forwarding implementation.
- Direction. Existing edges precede provider narrowing. Opposite-platform
  test references and unauthorized fixture consumers fail. No outer edit.
- Coverage. Ten exported roots only, 136/136 in 19.36 s including desktop
  and native audio. No Linux product build. Existing failure tests retained.
- Execution. Three parallel read-only reviews and one serial writer.
  Cached rebuilds, two verified publications per pass, no new test EXE.
  Corrected path quoting and a generated whitespace error before delivery.
- Symmetry. Rechecked declarations against definitions and doubles.
  Identical empty slot semantics, documented ownership on close failure,
  shared sync negative cases and two-provider architecture probes.
  Remaining KVM and Emulator review scope stays with S67 and S68.

Full run-27322-14884, 20 checks + 203 unit + 20 integration, 243/243.
configure 1.954 s, build 2.402 s, rebuild 2.372 s, publish 1.727 s, tests 36.104 s.

## S66 P10 Window close policy investigation

P1–P9 accepted. S67–S74 unchanged. SoftPC ff11cf8b translates WM_CLOSE
to WINDOW_CLOSE after releasing capture. Session filters stale nonzero
run generations and previously selected pause itself. NXVM d7a6b5d747
offers an optional boolean consumer with the same default. Its uncommitted
RunOS callback posts a power button to the executor and coalesces repeats.

Use a Product callback returning emulator_session_request. Invoke only
while running with no pending operation. The shared IBM PC provider
chooses PAUSE. RunOS chooses NONE for accepted or outstanding power events,
PAUSE if unavailable. NONE leaves the window live. An absent callback does nothing, even when paused. Keep suppression, lifecycle delivery and
resume in Session. No Lib, KVM, Machine or guest changes. Coordinate the
signature before peer adoption. Host exit remains a separate policy.

Check callback counts, suppression, stale, paused, stopped, pending and
repeated close events, resume, the PC provider and a real window close.
RunOS power acknowledgement needs independent peer testing. Rebuild all consumers of the extended provider.

### P10 delivery and quality review

- Performance. One synchronous callback only on eligible close events.
  No extra worker, polling, guest work or frame-path change.
- Complexity. Session input dispatch 12 to 15, PC callback 1. Production
  lexical CC +4, test CC +16 including the package round trip.
- Ownership. PC explicitly selects PAUSE. Session applies the result.
  A registered handler leaves existing paused or in-flight presentation
  behavior intact without dispatching another request. No handler means
  no Session change. Native capture release remains a Window operation.
- Size. Three production C/H +21/-6, four tests +49/-0. No new state.
- Direction. The provider embeds an optional function pointer returning
  the existing request enum. Recompile consumers. No reverse dependencies.
- Tests. The old implementation suppressed a window without a handler.
  The same isolated Session test now passes. Checked absence, NONE, PAUSE,
  duplicate close, paused, resume, stale and stopped event admission.
  Package test sends WM_CLOSE to its own visible running child, waits for
  absence and confirms a new Running window after Monitor resume.
- Efficiency. First layered run 29901-19213 passed 153/153. Requalified
  after extending package coverage. Reused unchanged Lib and KVM.
  Both CPU profiles, desktop and native audio included in the selected set.
- Symmetry. Compared NXVM d7a6b5d747. Synchronize the four affected
  shared roots together. Its boolean RunOS callback needs explicit
  accepted-to-NONE conversion. No peer files modified or RunOS tested.

Full run-30153-27641, from Emulator, 20 checks + 118 unit + 15 integration, 153/153.
configure 1.71 s, build 5.53 s, rebuild 2.368 s, publish 1.721 s, tests 24.854 s.

## S66 P11 Console output contract

Owner approved the pending Lib changes and both fixture corrections against
9981938a. Shared roots affected are src/lib, test/lib and test/emulator.

- Performance. Identical valid write path, conversions, locks and native
  calls. Only two status constants changed. No throughput claim or benchmark.
- Complexity. Lexical per-function base plus if, for, while, case, ternary
  and logical operators in touched C files. Production 193 unchanged
  (peak 16), tests 440 to 434 (peak 47 to 46, Presentation main).
- Ownership. Console handles absent sinks. Broker validates generations
  under its output lock. No new file, adapter or fallback.
- Size. Git numstat against P10, production C +2/-2, header comments
  +4/-3, test C +31/-27. Removed a test forwarding function.
- Direction. Control forwards the status. Session buffers pending output
  until Monitor is current. No new includes or ABI change.
- Coverage. Empty and invalid input, detach, frame-only, blocking replacement,
  stale writes with preserved extent, actual host failure simulation and
  inactive Monitor rejection. Presentation checks content outside its double.
- Efficiency. Single full cached run-32295-707. Configure 2.638 s, build
  24.705 s, rebuild 2.754 s, publish 1.932 s, tests 60.140 s.
  20 checks, 203 unit and 20 integration passed including both CPUs,
  desktop and native audio. No retries.
- Symmetry. Stream and frame report unavailable bindings consistently.
  Both Broker doubles use the shared binding predicate. Empty streams
  need no sink. NXVM read only, no peer execution or Linux build.
