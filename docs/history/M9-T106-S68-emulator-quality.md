# T106 shared quality sequence

## Scope and order

The owner inserted three passes before the former post-split reviews.
S66 and S67 are closed. The owner accepted and closed S68 at 6035d409. Retain the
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

## S68 coverage ledger

At f24801f8 enumerate git ls-files src/emulator test/emulator. Inspect
all 30 source and 24 test paths by owner (Machine, Control, Session,
Product and package support) against P1 through P6. Record changes or
retention reasons, callers and checks. No changes to other packages.
Finish with exact manifests, standalone validation, full delivery from
Emulator, eight-area review and remote verification.

## S68 P1-P6 review

Coverage by source/test paths: Machine 5/4, Control 3/1, Session 10/10,
Product 6/5 and package support 6/4. Use git ls-files and git diff
--numstat against f24801f8. Searched native aliases, include edges,
state transitions, callback registrations, generation reads, line and
frame buffers, error returns and all immediate callers. Compared the PC
entry and command provider, NXVM RunOS, MyNES and MyRaidenII, and
searched NTVDM64 for Product entry use. No peer builds or edits.

- P1. No provider belongs in Emulator. Old scanner accepted Types OS
  and test headers, Win32 and Linux aliases in production, plus OS and
  both leaf frame headers in Monitor tests. Seven isolated probes went
  from acceptance to rejection. Normalize relative roots. Check real
  provider names after line splicing and literal/comment removal.
- P2. Keep nested owner options and lifetime order. Machine handles
  execution, KVM handles selection, Control owns cooked I/O and Session
  coordinates them. Use Presentation's component type in the queue.
  Drop duplicate mapping. One generation read binds input stamping and
  frame observation. Switching from run 7 to 8 between them reproduced
  premature sequence 4 with the former second read (probe 77). New
  behavior holds 3, ignores stale notification and delivers 4 on run 8
  (probe 0). This is a controlled interleaving, not a field incident.
- P3. Retain Control's five monitor operations and Session's private
  control queue. They have different owners and consumers. Product
  command and hotkey transitions share preflight, including App rejection.
  Format a help row from the actual key width already written. One
  description and line ending path covers short, wrapped and empty cases.
  Default selection and test prerequisite guides checked and corrected.
- P4. One begin_run for start, reset and restored state. Only restore
  sets the reader handshake. Close admission and drop old input under
  one lock. Common pause release and stop request preserve debug
  invalidation and worker cancellation. Event ownership precedes worker
  creation. Retain failed join ownership and explicit stop. Check public
  results before dispatch. Registered Presentation sinks receive actual
  events. Retain queue failure, stale input and delivery checks.
- P5. Exact test grants for Window storage in the two Product Machine
  drivers and leaf contracts in Presentation. Drop unused Console frame
  dependency. No new target, public ABI or reverse edge. Existing tests
  cover restore signal failure, pause and queued line cancellation, frame
  generation, prompt, formatting and teardown. Group monitor and input
  handoff checks in the existing Presentation process.
- P6. One paused command loop and one output cancellation protocol.
  Keep worker scheduling, the event loop and ordered Product teardown
  intact where splitting would obscure lifetimes. Session terminates
  the owned line in place. Test trailing data and reject invalid lengths
  against the actual 1024-byte source. Isolated i686 GCC -O3 -fstack-usage
  reports 50420 to 34036 bytes for emulator_session_run. One less input
  lock per cold run and one less generation read per drive. No guest
  throughput claim.

Production C/H 8 changed +173/-250, 3684 to 3607 lines. Tests 8 changed
+172/-100, 4745 to 4817. Lexical C/H scan on both trees: named line-start
function definitions plus if/for/while/case, logical operators and ternaries
after comments and literals. Production CC 880 to 856 (Machine 253 to 244,
Control 6 unchanged, Session 423 to 412, Product 198 to 194). Executor
event 33 to 25, worker 30 to 29, peak 33 to 29. Tests 1026 to 1044 with
additional assertions, peak 46 to 44. No extra persistent state.

Parallel component reviews, isolated Machine and Session probes and one
combined delivery. Independent five-directory Emulator export, Windows
GCC x64 Release, no App, passed all 24 including negative gates. Ran
again after the stack change, 24/24 in 6.18 s.

Formal full --from emulator reused the unchanged Lib and KVM products
from f24801f8. The standalone build verifies the import separately.
Emulator, x86-debug, x86-ibmpc and App plus repository checks selected.
First run-10594-21809 passed 152/153. The documentation scanner uses the
Git inventory and the new S67 archive was untracked. Stage new link
targets before qualification. After staging it, complete run-10882-17396
passed all 20 checks, 118 unit and 15 integration including both CPU
profiles, desktop and native audio. No test edits or exclusions on retry.
Configure 1.894 s, cached build 2.977 s, rebuild 2.623 s,
dual publication 1.774 s, tests 24.958 s. Both published files match
008f55476d7cfff39fa869cffcd3f742a0c21cb6ecd98d4bd34c6587f9406444. INIs preserved.

## S68 P7-P11 callback contracts

Baseline 334b990d. Review the driver, command provider and composition
callbacks in src/emulator and their registrations in SoftPC and the two
read-only peers. Search begin_state_read, take_state_read_result, write_state,
reject_line, handle_hotkey, handle_window_close and map_state. Require a
positive and negative owner test for each tightened contract.

- P7. Reject either half of the read protocol at creation. Reads and writes
  independently return UNSUPPORTED before stream borrow or executor wake
  when absent. Keep debug cancellation and publication as optional notices.
  SoftPC and MyNES register both read hooks. A scripted pending read on
  the old worker set pause_requested even with UNSUPPORTED. The incomplete
  pair could leave completion pending by inspection. No live hang claimed.
- P8. Require open, reject_line, submit_line and note_runtime on creation.
  When handle_hotkey is absent, check both registries once against the
  three public KVM control IDs. No product binding is allowed then.
  KVM retains dispatch. Unbound events and optional viewport notifications
  have no product action. Keep Monitor command diagnostics and optional
  preflight in Monitor. No new policy in Control, KVM or Lib.
- P9. Retain the documented close exception. With a registered handler,
  non-running or pending close suppresses the window without product work.
  Check paused, pending, absent, NONE and PAUSE.
- P10. Require map_state before ownership transfer. Test context and a
  distinct mapped completion, and all six SoftPC mappings in the real
  shutdown integration fixture. STARTING maps to INIT, currently unpublished.
  The callback precedes state_context. Recompile importers and use named
  fields. MyNES supplies its mapper. NXVM PC products need a shared product
  mapper, RunOS and MyRaidenII need explicit registrations. No NTVDM64
  Product entry found. No peer changes or cross-repository dependencies.
- P11. Three isolated baseline negatives failed as intended (pause flag,
  missing reject_line and missing mapper). Existing test targets enforce
  the new contracts. Independent five-directory Release export passed
  24/24 in 5.19 s and again in 3.01 s after strengthening the mapper
  assertion and separating construction checks. No new test process.

Changed C/H against 334b990d, git diff --numstat. Seven production paths
+52/-35 and four test paths +104/-18. Same lexical decision metric on
changed files, production 439 to 444, peak 29 unchanged, tests 464 to
481, peak 44 to 41. The extra decisions check callback registration
at construction. No extra execution loop, persistent field or dependency.
The registry scan is skipped by SoftPC with its registered handler.
No guest speed claim. Parallel ownership review with two combined
qualifications. Both passed 20 gates, 118 unit and 15 integration tests
including desktop, native audio and both CPU profiles. Reused unchanged
Lib and KVM. Run-13745-6565 tested in 24.719 s. Final run-14052-1107
configured in 1.638 s, built in 2.326 s and 2.123 s, verified both
publications in 1.856 s and preserved both INIs. Tests took 24.401 s.

## S68 P12-P13 PC mapping and action ownership

At d5893a19 search map_state, emulator_product_run, x86_ibmpc_product_run,
KVM_TOGGLE_*, KVM_RELEASE_MOUSE and kvm_session_handle_hotkey. Check
each registration, classification, dispatch and construction consumer.
The following supersedes the P10 PC import instructions.

- P12. x86-ibmpc Product always sets its mapping and clears state_context
  on the local machine copy used for both configuration and composition.
  SoftPC no longer provides either. The entry test supplies a foreign
  mapping and context, verifies replacement and all six states. The
  shutdown integration test checks the App leaves the fields empty and
  exercises the actual PC entry. NXVM 08679a4673 x86-nxvm startup already
  calls this entry. Direct clients RunOS, MyNES and MyRaidenII own their
  own registration. MyNES already supplies one. Neither peer was edited.
- P13. The product still registers key combinations. KVM Session classifies
  registered identifiers once per dispatch. Emulator only checks whether
  either registry needs a product handler when none is supplied. A separate
  classification object allows the three fixture executables replacing
  Session window operations to link the real classifier. No duplicate
  registry, wrapper, new state or dependency edge. NTVDM64 6817bdeb63 can
  keep calling the same dispatcher when importing the updated KVM target.
- Existing corpus checks derive action macros and strings from the KVM
  event header. Negative controls reject a macro, split literal and
  specific enum in Emulator production. Accept UNHANDLED and inert text.
  Registration tests retain both leaves and unbound-event behavior.
  Gate checks literal C forms, without claiming semantic alias analysis.
- git diff --numstat against d5893a19, changed production C/H seven paths
  +52/-31, tests three paths +35/-13. Same lexical method as P7-P11.
  Production CC 235 to 238, peak 25 unchanged. Tests 113 to 122, peak
  18 to 19. One classifier and explicit action switch replace two
  identifier lists. Same string comparisons at dispatch and no new
  per-frame operation. No guest speed claim. No added executable.
- Parallel PC, KVM and verifier work. A manual gate invocation with a
  backslash probe path failed diagnostic parsing. Normalized CMake paths
  passed. Ten directories exported without the App. Standalone Windows
  Release passed 85/85 from KVM in 31.44 s, then 4/4 verifier and manifest
  checks after tightening the enum rule. Lib tests excluded as unchanged.
- Formal full --from kvm run-16985-19384 reused Lib, passed all 20 gates,
  153 unit and 19 integration tests including desktop and native audio.
  Configure 1.627 s, build 8.942 s, rebuild 2.147 s, dual publication
  1.585 s, tests 38.593 s. Both INIs preserved.
