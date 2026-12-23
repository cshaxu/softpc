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
