# M9 T106 S70 Emulator architecture review

Owner accepted and closed S70 P1-P22 at 61d562fa. T106 remains open.
The shared packages are frozen. Final independent export passed 138/138
and full run-22888-31100 passed 245/245.

## Owner-approved sequence

S71 through S79 describe planned scopes, pending separate
admission. Carry the remaining sequence into each successor brief. Preserve
the independent Windows Me investigation in Queue and the frozen XP baseline.

| Step | Boundary | Decision and completion evidence |
| --- | --- | --- |
| S70 | Emulator as a whole | Compare ownership, composition and actual consumers. Deliver a read-only redesign review before implementation. |
| S71 | x86-debug/xasm32 | Separate opcode data cost from control flow. Compare assembler/disassembler coverage, boundary and encoding oracles before simplification. |
| S72 | x86-debug/product | Trace registers, memory, paused access and command ownership. Check actual Machine handlers and failed operations. |
| S73 | x86-ibmpc/product | Verify PC mapping, input and monitor policy above Emulator and x86-debug. Check all PC callers and distinct non-PC policies. |
| S74 | App SoftPC Compat | Audit host adaptations by producer and consumer. Remove redundant conversion and validation only with ABI evidence. |
| S75 | App SoftPC Machine | Review executor, device composition, input, debugger and snapshot lifecycle. Include the restart CLS trace from TODO and preserve its prompt oracle. |
| S76 | App SoftPC Product | Verify INI ownership, assembly, startup, failure teardown and shared policy reuse. |
| S77 | Repository tests | Map behavior to owning tests, fixtures, isolation, coverage density and link scope. Require equivalent positive and negative coverage. |
| S78 | Build and governance | Audit invalidation, cache, link fanout, executable gates and delivery cost using matched workloads. Rule edits require separate Td authority. |
| S79 | T106 acceptance | Map cumulative diff and all admitted steps to original requests, regress real guests, review eight areas, complete global full delivery and seek owner closure. |

For each admitted change review corresponding source, tests, build and
manifests. Follow layered qualification and preserve product behavior.
No new mirror sweep, Linux implementation, x64 or WHP work in this plan.

## S70 P1 research boundaries

Baseline 347f13be. Freeze the inventory at git ls-files src/emulator
test/emulator (30 production and 24 test paths). Classify each owner and
support group as retain, propose change or require further evidence.
Cross-check production use independently of test fixtures. Completion
requires dispositions for all four owners, package support, all three
repositories and the eight quality areas. The coordinator owns the graph,
Session loop, measurements, alternatives and final review. Parallel readers
cover Machine, Control with Presentation, and Product with Monitor.

Review order within this study: consumers, Machine, Control, Presentation,
Session, Product, comparative design, validation plan. No experimental
candidate, build, publication or implementation is authorized here.

## S70 audit evidence and design recommendation

### Scope and reproducibility

Inspect the checked out source at SoftPC 347f13be, NXVM 0370cf564f and
NTVDM64 bf291f3bda. No peer build or dependency. Use git ls-files for the
inventory, rg on emulator_product_run, emulator_machine_create, map_state,
emulator_control_, emulator_presentation_, run_generation and exit_requested,
and compare Emulator against 6035d409. S68 covered the same owner groups.
S69 changed only the Console focus provider call sites and matching fixture
in Emulator C/H, alongside checks and hashes. Reuse that history as context,
not as proof of present correctness.

| Group | Tracked src/test | C/H lines src/test | Named functions src/test | CC sums src/test | Peaks src/test | Disposition |
| --- | ---: | ---: | ---: | ---: | ---: | --- |
| Machine | 5/4 | 1106/820 | 48/40 | 244/210 | 29/31 | Keep executor. Probe synchronous completion and read phases. |
| Control | 3/1 | 50/74 | 5/8 | 6/21 | 2/8 | Privatize cooked operations if migration succeeds. |
| Session | 10/10 | 1683/2462 | 79/132 | 419/478 | 25/41 | Keep FIFO and display coordinator. Verify stale host facts first. |
| Product | 6/5 | 766/1535 | 29/81 | 189/353 | 21/33 | Keep assembly, Monitor policy, terminal cleanup. |
| Support | 6/4 | 0/0 | 0/0 | 0/0 | n/a | Retain build, graph, guides, manifests and negative gates. Retarget grants together. |
| Total | 30/24 | 3605/4891 | 161/261 | 858/1062 | 29/41 | No source or test delta. |

Same lexical estimate as S69. Count physical C/H lines after trimming the
terminal whitespace. Strip comments and literals, then count one per named
function plus if, for, while, case, ternary and short-circuit operators.
This is a structural comparison, not branch coverage or measured speed.
Each group includes its own CMake files where present. The ten support files
comprise root CMake, README, manifest on each side, production edge rules,
corpus and manifest verifiers and the test negative verifier.

### Three consumer families

- SoftPC app-softpc/product/main.c through x86-ibmpc/product/entry.c:76-86
  to emulator/product/composition.c:111-140. PC registers state mapping.
  Full media, state and debug driver in app-softpc/machine/driver.c.
  A stopped PC returns to Monitor. No general guest shutdown exit policy.
- NXVM PC clients My5160, My5170, MyOB300, MyPC110 and NXVM enter via
  x86-nxvm/product/startup.c and x86-ibmpc. Their lifecycle driver uses
  media and debug without state streaming. MyNES supplies state streaming,
  debug, media and a state mapper with input reset. MyRaidenII and RunOS
  use basic drivers. Interactive RunOS uses Product and decides power/exit
  in app-runos/product/controls.c. Its machine/session.c:243-257 also
  constructs a Machine directly and observes state and publication. Keep
  independent construction and complete frame callbacks. Applications
  composing directly include MyNES and MyRaidenII product/composition.c.
  NXVM retains older optional mapping and Console binding contracts. Import
  requires explicit mapper registration for consumers relying on defaults,
  coordinated shared packages and a rebuild. No automatic peer replacement.
- NTVDM64 has no identified production Emulator entry in the checked source.
  ntcon-exe/frontend_session.c uses KVM and RAW controls with its own ACK
  handling. This establishes a KVM consumer, not a reason to put Monitor
  policy into KVM or to require Emulator for NTVDM64.

### Target design and alternatives

Keep Product above Session and Machine. Session coordinates Machine and
KVM Session, never the platform providers. Machine can stand alone and
continues to use only KVM Types within KVM. Keep one Machine executor,
one Session event consumer, the existing Broker reader and KVM workers.
The proposed three public owners are Machine, Session and Product.

| Choice | Benefit | Cost and decision |
| --- | --- | --- |
| A. Retain four targets | Lowest migration risk. Can correct event lifetimes independently. | Five cooked operations remain separately exported for one production consumer. Fallback if independent Control clients appear. |
| B. Fold Control into Session, retain Presentation privately for orchestration | One fewer target and five fewer public functions. Same event and ownership boundaries. | Preferred. Synchronize tests and consumers. Keep externally consumed presentation types visible. |
| C. Collapse Machine or move presentation into KVM | Fewer apparent APIs | Reject. Breaks direct RunOS use or pushes guest and Monitor state down into reusable KVM. A single event queue would also conflate device safe points and UI scheduling. |

Product keeps publisher lifetime, command policy, binding, the required
state mapper, and shutdown order. Construction remains nested through
Session options, presentation options and KVM Session options. Keep mutable
selection, fullscreen preference and native source identity with KVM.
Session retains the borrowed selection and reconciles run state, availability
and actual view state. Lib operates consoles, windows and reader transfer.
Keep Monitor command parsing in Product. Session's cooked line read and
cancellation are transport operations, distinct from that parsing.

### Findings and proof obligations

1. **Host completions crossing a reset.** Static risk, no runtime reproduction.
   session/control_state.c:85-90 sets in_flight before action dispatch.
   presentation.c:78-98,183-221 performs synchronous leaf changes or Broker
   replacement and queues success with the observed Machine generation.
   control.c:64-70 already changes window_live at successful enqueue.
   machine.c:407-418,525-528 can advance the run. session.c:270-289
   discards stale completion before the state reducer clears in_flight.
   A queued generation-7 success read after generation 8 can leave two
   owners disagreeing and suppress the next action. Prove reachability with
   a reset queued ahead of the completion and an actual worker barrier.
   Test all four leaf transitions and both bindings with old and new runs.
   If confirmed, keep FIFO order and commit matching host facts by Session
   lifetime. Recompute the next action from current facts. Isolate guest
   effects such as mouse release and prompt changes from stale runs.
   Do not remove all generation checks, fabricate success or clear all
   pending actions. Retain source retirement and key reset exceptions,
   FIFO failure latches and rejection of stale runtime, input and frames.
   Extend session_frame_smoke, control_reconciler, presentation and queue
   failure fixtures before considering production changes.
2. **Control ownership.** Only Presentation uses the five operations in
   SoftPC and NXVM. It constructs and destroys the Broker and directly
   accesses both handles for replacement (presentation.c:148-171,202-207).
   Keep these handles together. Fold cooked operations into Presentation
   or a private monitor_io.c if needed for cohesion. Rename session/control
   to event_queue and control_state to presentation_state in a coordinated
   migration only. Retain control_smoke cases under the new owner. Update
   the CMake target, component_dependencies, negative grants, manifests,
   guides, standalone_source_boundary.cmake:335 and integration doubles.
   Preserve presentation_interface.h users including the shutdown fixture
   and NXVM config headers until migrated. UI.md currently attributes
   focus to Broker. Actual S69 calls are to Lib Console on interactive
   takeover or first exclusive text. Correct the design reference with
   the approved change. Preserve status-page suppression and window retirement.
3. **Derived fields.** presentation_plan.c always forms monitor availability
   as the inverse of VM Console. Derive that inverse on use. session.c:185-188
   supplies console_status_surface as vm_console_current AND graphics.
   Derive it in presentation.c instead of accepting an impossible third
   combination from the sole production caller. Replace the obsolete
   unsupported combination only with tests of real combinations and the
   new structural contract. Retain console_surface for first-focus history,
   window_suppressed for close/paused load, separate desired and actual
   views, and monitor INIT versus runtime STOPPED. Do not merge these
   differently timed facts.
4. **Machine rendezvous.** machine_interface.h:25-30 requires serialization
   by the sole controller. Test sharing one resettable completion event for
   media, debug and state requests instead of three. Command and resume
   stay separate. Block adoption on any delayed completion, reentrant
   admission, cancellation or borrowed stream lifetime discrepancy.
   Compare alternating request classes, fail signal/reset/wait/join and
   teardown while outstanding in machine_wait_smoke. Do not remove the
   admission lock. Replace executor-local armed/ready flags with an
   idle/armed/ready phase only after verifying all access sites including
   nested callbacks. Retain the cross-thread request and continuation.
5. **Session result contract.** session.c:394-396,219-222 and 440 handle
   open, hotkeys and line/runtime differently. Only the latter pair honors
   exit_requested. No current producer found requesting exit via open or
   hotkey. Define allowed sources before broadening semantics. Prefer a
   common result consumer and one caller-owned scratch object, with explicit
   exit precedence for approved sources, no duplicate STOP and no change
   to X, reset, pause, initial STOPPED or RunOS-only policy. Check no-op
   callbacks, stale exits and detail borrow before the next provider call.
   A help request can clear a result with 16384 bytes of text in Session,
   Monitor submit and Monitor open. Keep standalone output initialization.
   Measure emitted stores and stack before changing anything. Avoid a new
   persistent buffer. Default prompt fallback is selected twice, but a
   Broker return can arm a prompt without a provider call. Resolve it once
   at emission only after checking retained custom prompts.
6. **Product and lifetime.** Preserve shutdown before destruction of
   Session, unbind, Machine destruction, driver release and publisher
   disposal (composition.c:50-72). Private cleanup retry tests do not
   establish public run recovery. Add public-run failure observations for
   blocked join and failed unbind. Never free live borrowers or blindly
   retry. Preserve the required mapper and binding even when one PC binding
   is empty. Group configure before context on the next coordinated ABI
   change only. Current named initializers permit source migration but
   binary layout changes. Keep product hotkey preflight, including distinct
   invalid-state responses. Review pause-toggle request to Monitor command
   to request conversion with PC consumers in S73.
7. **Measure first.** input_queue pop and pending use successive locks.
   Test returning remaining work with the pop under the same lock, including
   push during delivery, pause backlog and safe-point fairness. Preserve
   one item per safe point. Check idle pause latency before adding a wake.
   A control event union includes a 1024-byte line and starts with 64 slots.
   Measure copy volume, peak depth and allocator pressure before considering
   a split. Keep one ordered queue and fault storage absent evidence.

### Original proposed follow-through within S70

| Part | First proof and stop criterion |
| --- | --- |
| P2 | Reproduce cross-run host completion with deterministic barriers. Retain current code if unreachable and record the ordering proof. |
| P3 | Isolate Machine event consolidation and read phase separately. Reject any ownership or failure regression. |
| P4 | Compare private cooked I/O against four targets. Preserve independent tests and the actual outer include graph. |
| P5 | Simplify derived presentation data and test the full route matrix, focus, pause, CAI and CAF. |
| P6 | Verify Session result and prompt flow, stack, UTF-8 boundaries, queue faults and current exit policy. |
| P7 | Validate Product construction and teardown at the public entry, plus measured input and idle-wake experiments. |
| P8 | Review actual changes, matched performance, eight areas, owner tests, import and layered full qualification. No unapproved implementation. |

### Eight-area review and limits

- Performance. No candidate was run. Compare interleaved baseline and candidate
  on identical desktop, CPU and guest media. Record samples, medians and
  spread for reset with pending transitions, Monitor help, idle pause, input
  bursts and text/graphics handoff. Separate guest latency from build time.
- Complexity. Peak worker 29, executor event 25, Session run 25 and Monitor
  lifecycle 21. Test peak 41 in public_session_contract. Split by invariant,
  never just to move decisions. Sharing completion could remove two create
  decisions. A phase enum has no guaranteed CC gain.
- Components and files. B keeps three public targets with private queue,
  reducer and presentation effects. No new common types or scheduler.
- Simplicity. Static estimates for independent edits: cooked I/O -20 to -40
  production lines and roughly -3 to -7 CC, shared completion -7 to -12
  lines and -2 CC, read phase -12 to -20 lines and near-neutral CC. These
  are hypotheses excluding tests, build and guard changes. No halving claim.
- Dependencies. Keep Machine independent of Control and Session. Product
  and Session may both depend on Machine. Retest legal interface imports
  and reject outward edges, private includes and direct platform bindings.
- Test correspondence. Retain the control driver, three input queue tests,
  Machine wait, ten Session paths including plans, physical identity, sync,
  failure and frame handling, and five Product paths including fixture pair.
  Exercise assembly, prompt, stale and cleanup failures at their real owners.
- Execution efficiency. Parallel read-only owner reviews plus a single
  coordinator inventory. No redundant builds, changes to caches or peer
  qualification. Reuse current fixtures before adding processes.
- Consistency. Use one vocabulary per owner, preserve nested options,
  required registrations and optional notification no-ops. Keep documented
  close suppression and independently decided RunOS exit. Proposed component
  changes need equivalent source, test, guide and gate changes together.

This review authorizes no code change. Static concerns remain hypotheses
until tested. No current functional failure or measured speedup is claimed.

## Approved implementation amendment

Supersedes the research-only constraints and three-owner suggestion above.
Retain independent Control. P2 one KVM sink pair with source metadata.
P3 KVM presentation choice and device lifecycle. P4 Control owns cooked
I/O, Session owns Broker binding. P5 Session coordinates host, guest and
user. P6 prove host completion across generations. Require the combined
candidate in build/s70 to pass an independent shared export and relevant
outer consumer checks before adopting it. P7 Machine synchronization.
P8 Product and Session result and teardown. P9 gates, manifests, eight
quality areas and global full delivery. No external repository dependencies.

## S70 implementation and verification

The approved amendment supersedes the P1 alternatives. No shared component
outside KVM and Emulator changed. Import both source and test pairs together
and rebuild. Direct leaf creators pass the delivery separately. KVM Session
callers supply one delivery and keep per-leaf hotkey registries. Emulator
binds that delivery itself. Publishers pass frame kind and Console grant,
not a Window selection. No peer is a build or acceptance input.

- P2. KVM Base stamps the leaf kind and source identity before matching,
  including replay, reset, ACK and retirement. Session supplies the sinks.
  The locked queue checks the attributed mouse source at Window cutover.
- P3. KVM Session owns preference, text/graphics routing, transition order,
  fixed-status deduplication and leaf lifetime. Emulator grants the raw
  Console subject to cooked demand. It keeps completion facts until FIFO
  consumption. A frozen Window can be retained but never created by pause.
- P4-P5. Control owns the cooked object, line operations, UTF-8 boundaries
  and newline expansion. Presentation owns the shared Broker, joins old
  readers before disposal and requests focus via Lib Console. Event queue
  and presentation state replace ambiguous Session control filenames.
- P6. Searched generation checks and queue producers in both Session
  packages. Frame, runtime and ordinary input remain run-specific. Host
  component and binding acknowledgments release pending work across runs.
  Restoring the old filter in isolation failed session_frame at sequence 3
  after a run-6 creation completed during run 7. The corrected suite also
  rejects stale frames. The original queue test expected a run on host
  acknowledgments. It now checks zero for both leaf kinds and the Broker.
  The combined candidate passed 138/138 and the outer shutdown fixture
  compiled syntax-only before adoption. Full qualification runs that fixture.
- P7. Machine's sole synchronous caller resets one completion event for
  media, debug and state. Command and resume keep their own events.
  The executor alone advances read phase. Cross-thread request flags and
  failure cancellation remain. The wait tests exercise alternating classes,
  signal failures and continuation.
- P8. Open, product hotkey, runtime and command results can request exit.
  No implicit stop or product shutdown policy was added. One loop-owned
  result replaces an additional hotkey stack object. Prompt fallback is
  chosen at emission. Immediate and deferred output use the same ordering.
  Public teardown failures retain borrowed objects when join or unbind
  fails. Private test cleanup does not establish public retry support.
- P9. The existing source check now verifies ownership, delivery and
  attribution with eight negative probes. A ten-directory export with
  only a minimal CMake driver passed 138/138 including desktop and native
  audio in 20.60 s and again in 21.10 s after final simplification.

### Eight-area review

1. Performance. Local i686 GCC Release QPC samples below are interleaved
   old/new against 347f13be. No guest throughput or desktop latency claim.
   Help with no extension, 50k calls per sample, ns per call, old
   602.3/615.1/619.0/755.7/606.5/791.3/612.7 and new
   495.5/483.1/475.7/619.8/461.0/500.7/475.8. Median 615.1 to 483.1.
   Standalone provider entry still clears its output. Nested help no
   longer clears the same 16460 bytes twice. A non-inline route cost
   80.4 to 87.8 ns median across the full reducer sequence. Inlining
   the pure KVM decision gave old 77.5/83.7/75.8/82.7/84.7/69.3/78.0,
   new 64.9/71.5/80.0/64.4/75.8/81.0/78.3 ns per sequence, 400k per
   sample, including text, graphics, reset during creation and pause.
   Machine FIFO bursts of 255 keys including rejection, drain and reopen,
   3000 per sample, old 22.950/22.450/23.167/22.836/23.652/23.024/23.482,
   new 22.473/22.706/23.402/23.378/24.393/23.553/23.411 microseconds.
   Ranges overlap. Input queue code unchanged.
2. Complexity. Same lexical C/H method as P1. Emulator 858 to 829,
   KVM 945 to 968. Peak remains 29 in Machine worker. Session run 25
   to 22 and apply_result 16 to 13. Hotkey handling gained one decision
   for exit. KVM publish 10 to 13 now handles fixed status while
   Emulator publish falls from 16 to 8.
3. Boundaries. Emulator 20 to 19 production C/H files, KVM 43 to 44.
   Removed the Emulator display plan and placed surface order in KVM.
4. Simplicity. Production C/H 3605 to 3509 and 3772 to 3851 respectively.
   Shared test C/H 4891 to 4982 and 6271 to 6363. Test CC 1062 to 1085
   and 1253 to 1264 with peaks unchanged at 41 and 32.
5. Dependencies. Machine still uses KVM Types only. Neither leaf imports
   Emulator. Broker never dispatches product policy.
6. Coverage. Retained all 13 policy cases. Moved chunking checks to
   Control. Exercised real retry after rejected Window publication and
   checked that a retiring Window does not receive Console text.
7. Execution. Parallel owner work used isolated candidates. After the first
   global pass, merged duplicate output paths, mapped delivery errors once
   and reran independent and global validation. See CURRENT for final timings.
8. Symmetry. Both leaves use one delivery definition and separate immutable
   registry inputs. Production, test manifests and source ownership agree.
   No platform or XP changes. NXVM and NTVDM64 were read-only.

## S70 P10-P13 input and publication follow-up

P10 measure and group the origin. P11 preserve it across Session delivery.
P12 require explicit frame publication arguments. P13 verify exports, full
delivery and eight quality areas. No peer edits or external dependencies.

### Consumer review and evidence against 02dbe874

Keep both attributes. SoftPC event_queue.c selects the current mouse source.
NXVM Session uses from_console while MyNES driver.c and MyOB300 ob300_board.c
track instances. NTVDM64 frontend_session.c uses leaf kind for layout and
control state and a separate identity to reject stale instances. The SoftPC
guest adapter reads the payload. No visible guest malfunction was established.

- P10. Real leaves stamp a nonzero monotonically allocated identity and
  their kind as one origin before matching. ACK, reset and retirement also
  copy it. Identity-only failure and viewport APIs stay narrow. Direct
  product injection such as Ctrl+Alt+Delete stays synthetic via zero init.
- P11. Searched source_identity, KVM_EVENT and kvm_input_event producers,
  dispatch, queue and ledger consumers across shared and product trees.
  An isolated Window 42 probe through the old Session reported Console
  for four makes, reset release and mouse release (6/8 wrong). Ordinary
  break and mouse drag retained the source. All eight now report Window
  42. Permanent/regression checks cover physical identity, two devices,
  repeats, layout synthesis, reset, retirement, drag handoff and stale input.
- P12. A four-argument publication call compiled before and failed after
  with GCC C11. Use kvm_frame_publication with designated sequence,
  graphics and console_current. The last field is actual raw binding.
  Tests exercise grant changes at the same sequence, CAI, fixed/dynamic
  pages, presentation failure, retry and retirement. No adapter path.
  NXVM should import Session with KVM, retire from_console and use event
  origin in device consumers. NTVDM64 should read the same origin instead
  of separate leaf contexts and publish actual graphics kind independently
  of its raw grant. Neither peer was changed or tested as a dependency.

### P13 quality review

1. Performance and layout. i686 GCC C11 -O3, natural alignment 8, origin
   size 16. Event size/stride 80 to 88, payload offset 16 to 20. Reversing
   the fields did not shrink it. Machine FIFO 20504 to 22552 bytes. The
   initial full-event ledger grew to 22528 bytes. Storing just origin and
   key reduced each old 80-byte entry to 48, 20480 to 12288 total.
   Session queue 22624 to 14440 including the full drag origin. Both
   fixed objects together 43128 to 36992. Session FIFO element stays
   1048, hotkey held entry 96 to 104, matcher 1172 unchanged. These are
   structure sizes, not total process memory.
   QPC 255-key FIFO burst, 100 warmups and nine alternating trials of
   4000 bursts. Resident FIFO ns old 23654/23916/24923/24854/24462/30428/
   24842/26117/25154, new 24420/24559/24758/24542/25079/25208/24421/
   23574/23459. Including creation, close, reopen and disposal old
   26915/25628/26542/26267/25547/26375/25672/26251/25919, new
   27364/28336/26577/26999/25872/28195/26824/26633/26509.
   Medians changed -1.26% and +2.18% respectively with overlapping
   ranges. No claim of end-to-end improvement.
2. Same lexical C/H complexity across Emulator and KVM stays 1797, peak
   29. Their tests plus x86-ibmpc tests move 2527 to 2540, peak 45.
3. KVM Types owns origin. Session owns publication. Emulator keeps its
   compact release ledger private. No new files or runtime owner.
4. Production C/H 7360 to 7374. Test C/H 11923 to 11950 including PC
   tests. No extra production function, packing or duplicate source flag.
5. No new dependency edge. The event ABI requires coordinated rebuild.
6. Matched leaf, Machine FIFO, Session, frontend and PC injection tests.
   The source gate rejects flat or incomplete origin contracts.
7. Layout, delivery and publication probes ran in parallel. Ten-directory
   standalone CTest passed 138/138 in 28.43 s. Full timings in CURRENT.
8. Both leaf types share one origin, including synthesized releases.
   Synthetic is reserved for direct product events without a device.

## S70 P14 exact identifiers

Audit required declarations, forbidden identifiers and intentional namespaces across repository gates. Reproduce the old decisions in isolation and exercise the corrected scanners with both legal and illegal samples. No production changes.

The 8009d3c7 scanner accepted six invalid isolated declarations with
otherwise valid fields. These were identity_extra, source2, mylib_u64,
origin_more, source_identity after a union and mykvm_component_delivery.
It rejected legal source_identity_count. P14 reversed all seven decisions
and kept the exact origin control green. Permanent probes also distinguish
a nested member from a direct field, comments, arrays and line breaks.

Sweep of 111 tracked CMake, command, PowerShell and Node files covered
required and forbidden C names, CMake commands and approval numbers.
CMake uses explicit identifier boundaries. Intentional KVM action and
provider namespaces, path patterns, platform tokens and diagnostic stems
retain their own semantics. Execution terminology applies to identifiers
and documentation code spans. XP conditionals remain in the mirror,
with build activation checked separately. Product ownership recognizes
machine, product and extension families and the snapshot output type.
These lexical checks do not expand C macros or prove runtime behavior.

Eight-area review

1. No production change or runtime speed claim. Timings in CURRENT.
2. Production CC and peak unchanged. One depth counter in the gate
   separates direct declarations from forbidden nested names.
3. Existing owners keep their scanners and test targets.
4. Seventeen scripts and self-tests +230/-134 excluding manifests.
   Shared token stripping and diagnostic capture reused.
5. No component or peer dependency added.
6. Positive and negative fixtures exercise Lib, KVM, Emulator, C-VID,
   governance and the real frontend checks. No removed test target.
7. Ten-directory export 138/138 in 19.38 s, then full repository run.
8. Equivalent command and identifier boundaries across components.
   All eight affected manifests regenerated. No C/H or ABI change.

## S70 P15-P22 joint review

Baseline e9bc2b04. Scope is the 15 findings of the joint review across the six shared Lib, KVM and Emulator roots and their checks. P15 fixed status delivery (1), P16 graph and lexical checks (2-4), P17 Emulator registration and link checks (5,13), P18 naming and contracts (6-8), P19 failure reporting (11-12), P20 repeated validation and RAW preparation (9-10), P21 test structure, standalone scheduling and mouse guide (14-15), P22 integrated review. Each finding needs a verified correction or an evidenced retention. Measure timing and performance candidates in isolation before adoption. Require all six manifests, ten-directory standalone tests and full repository delivery. Peer repositories stay read-only.

### Results and eight-area review

1. Performance and timing. Isolated release i686, 1x1 frames, real Publisher
   and paired exchanges, leaf notification counters. Under G1 then T2 consumed
   by the outstanding wake then G3, the old test failed the eighth notification.
   Testing pending alone also woke a second time on continuous graphics.
   P15 records Console content under the publication lock and acknowledges
   only successful notifications. Six observations per variant in ABBA order
   (milliseconds). These measure publication cost, not desktop or guest FPS.

   | Work | e9bc2b04 | P15 | Median change |
   | --- | --- | --- | --- |
   | 1M repeated graphics | 198 209 187 173 196 187 | 187 233 218 214 224 199 | 191.5 to 216 |
   | 200k text/graphics pairs | 191 239 207 189 184 187 | 226 205 203 219 218 195 | 190 to 211.5 |
   | 200k unobserved text transitions | 173 138 170 152 138 162 | 159 143 141 165 169 170 | 157 to 162 |

   Accept the short synchronized read for correctness. The last row restored
   200k missing Console notifications. Repeated graphics still generated zero
   extra Console wakes at a median cost of 24.5 ns/frame. P20 retained RAW
   activation preparation. Hidden Console ABBAABBA, 100 warmups then 3 groups
   of 100 cooked/RAW round trips per launch. Twelve samples per variant,
   medians 5261.816 vs 5174.043 us, ranges 4910.162–5506.129 and
   4542.787–5450.167. Removing reapplication lost output capability restoration
   after injected mode loss during rollback (4/4 restored vs 0/4).
2. Complexity. Same C/H lexical count on six roots (function + if, for,
   while, case, conditional and short-circuit operators), including fixtures.
   Production 3339 to 3338, peak 29 in Machine worker. Tests 3971 to 3955,
   peak 41 to 36 in Presentation main. P21 consolidated monitor callbacks,
   event checks, modifier sequences and mouse assertions. Three targeted
   tests 344 to 311, preserving separate failure and cleanup paths.
3. Components. Publisher owns content freshness, KVM Session owns delivery,
   Emulator delegates binding validation to KVM. P17 replaces manual Product
   test registration and adds a single Emulator link policy file using shared
   traversal. P21 keeps slot policy with the test. No new production files.
4. Simplicity. Production C/H +72/-63 and test C/H +266/-172 including
   required callers. One Console sequence replaces the delivered-status
   flag and public accessor uses the existing lock. Repeated preparation and
   boundary flushes retain their independent failure and isolation roles.
5. Dependencies. P16 uses shared include tokens for graph and permissions.
   Five pre-change misclassifications covered comments, splices, command
   spacing, near-match source names and blink comments. P17 old Machine unit
   could link Product or a helper exposing Window. Two legal and four illegal
   configurations exercise actual registration, aliases and propagated
   sources. No new component edge or peer dependency.
6. Coverage. P15 real capture fixtures cover text supersession, authorization,
   retries and retirement. P19 propagates task errors and distinguishes host
   event/thread creation from allocation. Failure injection checks cleanup,
   frame copy failure without publication, and retry. Retained all targets.
   P21 corrected the drag ledger guide, held input counts and mouse fields.
7. Efficiency. Isolated 15-test verifier group, eight slots, ABBAAB.
   Serial 13.29/13.46/12.84 s, two slots 9.77/9.76/10.17 s, medians
   13.29 to 9.77 s. Root previously supplied two slots already. Final
   independent ten-directory export passed 138/138 in 16.29 s including
   desktop and native audio. Full run recorded in CURRENT.
8. Symmetry. P18 aligned borrowed outputs, Window declarations, fixture
   ownership and callback group context order. Checks include fixture
   guard prefixes, callback order and trailing borrowed view names with
   positive and negative controls. Rebuild together after import. Four
   Emulator records, KVM frame output and x86-ibmpc command extensions
   changed member order. Publisher layout changed. Named initializers cover
   the product adapters inspected in SoftPC and NXVM. Use designated capture,
   invalidate and context in positional frame output callers. No peer edits.
