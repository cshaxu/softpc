# Shared component contracts and redundant work

P1 records the audit baseline. The approved P2-P5 scope below supersedes its suggested sequence. Scope is src/test for Lib, KVM,
Emulator, x86-debug and ibmpc-product, their existing checks, manifests,
build visibility and necessary App consumers. NXVM and NTVDM64 are
read-only consumer evidence. No external build or test dependency.
Preserve Linux contracts without adding or building Linux implementations.

## Decision order

1. Establish a current baseline and map actual producers and independent
   consumers across all three repositories. Distinguish correctness,
   documented API behavior, structural redundancy and measured costs.
   Revisit the accepted-prefix evidence in the
   [test review](../history/M9-T106-S78-test-review.md) first.
2. Review Lib allocation, text validation, storage, INI, audio, window
   and console boundaries for the same demonstrated patterns. Keep
   public validation and platform separation. Avoid a generic container.
3. KVM publication and ownership. Map each proposed check removal to
   its producer invariant and lifetime. Protect absent first frame,
   independent callers, pinning, generation, reentry, resources and
   retry. Measure moving old cursor calculations after successful take,
   before replacing the frame. Include empty polls, unchanged text,
   fonts, cursor damage, graphics, resize, capture and full screen.
4. Machine input acceptance first, then IBMPC consumers. Compare current
   prefix acceptance, existing primitives and one general batch push
   sharing the single-input core. Separate atomic admission from guest
   execution. Check 0-6 free slots, wrap, shutdown, reset, pause, restart,
   generations, competing writers, invalid state, wake counts and guest
   chords. Preserve order and explicitly decide prefix semantics before
   changing consumers. No PC policy in Machine.
5. Machine and Session lifecycle. Map transitions, synchronization,
   retirement, debug leases and ownership before removing duplicated
   state. Keep checks across synchronization boundaries. Require
   concurrency and failure evidence.
6. Session queue. Measure real growth frequency before testing allocation
   without clearing and two-span copies. Preserve overflow checks, FIFO,
   fault prefix, first faults, waiting, allocator failure injection and
   teardown. Retain simpler code without net benefit.
7. Session, Monitor and product results. Trace standalone output owners
   and borrowed detail. Measure optimized writes and stack. Check stale
   text, prompt, flags and requests on success, rejection, extensions,
   runtime completion, exit and hotkeys. No initialization flags.
8. Complete outer adaptations, IBMPC chord and command behavior, debugger
   product boundary and independent Hotkey reuse. Respect historical
   x86-debug exemptions. Avoid new forwarding APIs or replicated types.
9. Map tests, fixtures, registration, includes, link closure, build gates
   and manifests to actual owners. Keep shared tests unit-only with no
   native desktop or audio. Retain real host integrations in the App.
10. Apply the [eight quality criteria](../rules/EXECUTION.md#numeric-task-closure)
    with comparable workload samples, dispersion, CC totals and peaks,
    file, interface and line deltas by owner, state fields, synchronization
    edges, failure states, justified differences and execution costs.
    Run focused controls before one final complete technical delivery,
    independent shared import and remote verification under current rules.

Merge or cancel unproductive steps. Implement inside out. Admit a change
for demonstrated correctness, contract, ownership, simplicity or measured
performance benefit. Record retain/reject/defer decisions, failure evidence
and downstream migration steps. No deletion quotas or weaker coverage.

## P1 convergence ledger

Frozen scope is a84f729a, five packages times src and test. Unit of
inventory is a package directory with its manifest, source, checks,
build definitions and owning tests. Unit of decision is a contract
family in steps 1-10 above. Decisions are keep, narrow cleanup,
contract decision or measure first. Close the review when every
directory has an inventory and every step has a receiver and evidence
or explicit measurement limit. No authorization to change code.
This is a source and consumer review. It does not certify dynamic
performance, native timing or every error path.

### Inventory and method

Each cell lists manifest entries excluding the manifest, C/H files,
physical C/H lines including comments and blanks, estimated CC sum /
peak, then the cached package unit count for the pair of directories.

| Package | Production | Test | Units |
| --- | --- | --- | --- |
| Lib | 119, 98, 7922, 1627 / 27 | 95, 75, 8264, 1686 / 27 | 55 |
| KVM | 54, 44, 3874, 970 / 21 | 39, 30, 6152, 1218 / 35 | 34 |
| Emulator | 32, 22, 3579, 841 / 29 | 26, 21, 5205, 1084 / 30 | 24 |
| x86-debug | 17, 12, 16774, 3725 / 263 | 9, 7, 1359, 376 / 71 | 13 |
| ibmpc-product | 18, 13, 664, 95 / 11 | 9, 7, 698, 246 / 24 | 12 |

All 418 SHA-256 entries matched raw files, no extra files besides
the manifests. Counted 189 production C/H files (32813 lines) and
140 test C/H files (21678 lines). Lexical CC 7258 and 4610. Scan
C/H after masking comments, strings, character literals and directives.
Use top-level typed function definitions, one plus if, case, for,
while, conditional operator and logical AND/OR occurrences per body.
Includes alternative branches in source and misses macro expansion.
Use the same method for later deltas, not as a compiler CFG result.

The cached Release CTest registration tree contains 138 unit-labelled
package-prefixed entries including checks. Follow registered subdirs
only. Counting all CTest files recursively also finds isolated negative
fixtures and duplicates. No shared native device test proposed. This
is inventory, not a test run. Preserve App integration tests.

### Step 1 and 9 consumer and boundary checks

Observed worktrees at SoftPC a84f729a, NXVM 02aa35d7c9 and NTVDM64
30a2351d7e. Both neighbors had local edits. Evidence concerns their
observed files, not a claim about clean commits. Direct qualified
include counts below are distinct outer src files per provider,
excluding the five packages, in .c/.h/.inc/.cpp. A file can use
multiple providers. Absence is scoped to this scan.

| Provider | SoftPC | NXVM | NTVDM64 |
| --- | ---: | ---: | ---: |
| Lib | 38 | 290 | 8 |
| KVM | 3 | 11 | 3 |
| Emulator | 4 | 16 | 0 |
| x86-debug | 3 | 4 | 0 |
| ibmpc-product | 4 | 6 | 0 |

SoftPC app-softpc/product/main.c:48 and NXVM nxvm-product/composition/
startup.c:120 use the full Entry. RunOS product/controls.c:50,82 and
its CMakeLists.txt:67 consume Hotkey separately. MyNES, MyRaidenII and
RunOS directly use Emulator. NTVDM64 ntcon-exe/frontend_session.c
creates RAW Broker and publishes through KVM. No requirement for an
Emulator monitor there. SoftPC session/presentation.c:111 uses COOKED
at creation. Do not assume a common Console startup policy.

Qualified cross-package C/H includes in SoftPC point inward. Lib
none, KVM to Lib 31, Emulator to Lib/KVM 32/10, x86-debug to
Lib/Emulator 20/1, IBMPC to Lib/Emulator/x86-debug/KVM 6/11/1/2.
Test equivalents none, 56, 55/8, 23/1 and 8/2/0/1. All these
references use _interface.h. Literal Windows, WinUser, unistd and
pthread headers absent outside Lib in this scan. Existing resolved
include, platform and link checks remain authoritative for aliases,
relative paths and transitive use. No second parser or new pattern
ban justified. Recheck negative fixtures on a code candidate.

Do not import either neighbor wholesale. Relative to local production
C/H, raw matches in NXVM by table order were 80/98, 28/44, 13/22,
12/12 and 6/13. NTVDM64 matched 85/98 and 44/44 for Lib and KVM.
Keep local condition variables and MIDI teardown, used by Emulator
event_queue.c:86-108 and app-softpc/compat/sb_midi.c:157. Coordinate
frame exchange argument order and decoder behavior before KVM sync.

### Step 2 Lib

- Narrow cleanup candidate. storage/file.c:18-37 accepts a null
  buffer for zero bytes then forwards it to CRT. Avoid depending on
  a particular library for this case by treating zero as zero
  transferred without calling fread/fwrite. Still inspect the stream
  error and set out_written. This is a portability concern, no observed
  product failure. Extend storage_file_smoke.c:15,21 and fault hooks
  with existing error and zero transfer. Preserve successful partial
  writes for parallel.c:96. Emulator snapshot.c:19,25 uses streams.
  NTVDM64 compat/runtime/storage_interface.h uses whole-file access.
- Keep allocation size protection in win32 mouse device enumeration,
  platform conversions after portable validation, and checks across
  locks. NUL checks for file content and UTF-8 checks at RunOS
  config.c:155 are separate. ini/ini.c:9-44 repeats length scans while
  trimming and processing quotes. Short startup data, no demonstrated
  benefit to a second parser or cached ends. SoftPC product/config.c
  and RunOS product/config.c are real users.
- Preserve PCM accepted-prefix accounting after wake failure
  (stream.c:295-340), used by sb_pcm.c:82, MyNES driver.c:115,
  MyRaidenII machine/audio.c:18 and MyPC110 pc110_audio.c:124.
  Do not extend keyboard atomicity to stream progress. Keep Broker
  binding isolation. Lib peak win32/component.c:262 is a message
  dispatcher with 15 cases, followed by mouse_move at 23. Keep the
  PCM and MIDI failure tests even though both peak at 27.

### Step 3 KVM

- Measure first. window/worker.c:322-337 computes old cursor geometry
  before checking running and taking a frame. Move old mode, visibility
  and previous-frame reads after successful take but before replacing
  context->frame in an isolated comparison. Metrics are copied fields,
  not an expensive OS call. Measure empty/unchanged polls, ACK, cursor
  damage, font change, resize/reentry, graphics and full screen. No new
  cached state. frame_exchange.c:158-184 pins the prior frame through
  finish. The displayed token can be absent on stale content and cannot
  replace previous. Do not conflate pinned ownership and dirty history.
- Keep publisher validation and missing-first-frame handling. SoftPC
  driver.c:252,285, NXVM RunOS scanout, MyNES and MyRaidenII, and
  NTVDM64 grid.inc:228,236 are separate producers. Only simplify
  redundant graphics-vs-text checks after proving the invariant for
  rollback and white-box callers too. Keep capture, publisher, exchange
  and damage assertions. The window peak of 21 covers resize and frame
  consumption. Review session_smoke main (35) by transition, not size.
- Retain decoder clear on thaw at worker.c:124. WM_CHAR can leave a
  high surrogate during freeze before key admission. The low half must
  not complete it after thaw. Repeated thaw must preserve active input.
  See kvm_input_admission_smoke.c:155-165. NXVM lacks the same reset
  in its current worker, a synchronization risk, not a reproduced
  failure in that product.

### Steps 4 and 8 Machine input and product semantics

Highest priority contract decision. Machine input_queue.h:7 and
input_queue.c:22-39 use a ring of 256 with 255 usable slots. Each
push tests admission and capacity under its own lock. machine.c:744-752
requests one wake after each success. ibmpc-product/hotkey.c:10-43
makes six separate submissions per chord. With two free slots and no
intervening drain, Ctrl and Alt downs are accepted and Delete fails.
No releases are enqueued by that call. Session session.c:202-203,408
propagates failure to product/composition.c:142-151 and teardown.
This is a source-level counterexample to whole-chord admission, not
a demonstrated stuck key. INVALID_STATE is tolerated and attempts
continue. The [S78 record](../history/M9-T106-S78-test-review.md)
and hotkey_smoke.c:8-73 intentionally test prefixes, both error paths
and event order. This is a behavior decision, not a safe deletion.

- Keep single pushes if partial admission remains the intended API.
  Prechecking free slots outside the lock cannot reserve them.
- Prefer one bounded contiguous logical push under the existing
  Machine lock for inherently indivisible synthetic chords if approved.
  Single-event and batch paths share capacity and admission checks.
  Copy in order across ring wrap, advance head once, wake once on
  success. No reservation flag, retry, second queue or PC policy.
  Separate deciding whether a refusal should end the Session. Preserve
  error propagation unless expressly changed. Queue admission alone
  cannot guarantee guest execution across stop or reset.
- Audit event_queue.c:271-346 scalar synthesis (up to eight events)
  separately, including held physical keys, origin, modifiers, repeats
  and partial release. RunOS machine/session.c:100-135 produces taps,
  Shift chords and mouse events. Do not batch unrelated streams or
  treat NTVDM64 direct KVM use as a Machine consumer.
- Extend Machine ownership/FIFO tests at 0-6 free slots, exact full,
  wrap, competing producers, non-acceptance, pause, stop, reset,
  generation changes and wake counts. Keep single-input prefix tests.
  If the contract changes, replace only conflicting chord expectations
  with all-or-none proofs and preserve every refusal position, order,
  synthetic identity, modifier release and failure exit. No retry of
  accepted input. Test standalone Hotkey without Debugger.

Keep Entry assembly separate. CMakeLists.txt:18-44 builds Hotkey with
Machine, Monitor, KVM Base and Types. Command owns Debugger. Floppy
is optional. test/ibmpc-product/verify_negative.cmake:20-26,151-158
protects this division. Registry key collisions and product identifier
collisions protect different dispatch keys. Keep help-only entries.
Floppy peak 11 has distinct media and state errors.

Preserve x86-debug linear.c:22 onward overlap direction and successful
bus prefix on failure. access_smoke uses linear alone, linear_smoke
also drives debugger commands. Keep test cases even though the latter
main peaks at 71. Historical assembler gettoken (263) includes 254
case labels. parsearg_mem (227) has 51 cases, 84 ifs and 90 logical
operators. Separate parser maintenance from this contract work. No
table rewrite, renaming or inferred coverage deficit from line ratios.

### Steps 5-7 Emulator

- Keep Machine worker and executor checks (CC 29/25). machine.c:
  135-153,246-281,352-422,511-545,762-823 cover ownership across
  unlock, retirement, debug leases and distinct lifecycle transitions.
  monitor_actual and runtime_actual start differently and handle reset
  and first prompts separately. Preserve failure retirement. A missing
  callback is not permission to invent product policy.
- Narrow cleanup. session.c:298 allocates zeroed Session, event_queue.h:66
  requires zeroed or disposed storage and dispose resets it. Remove
  the repeated struct zero at event_queue.c:94 only after confirming
  all direct fixture initializations and failure retries. Preserve
  dispose clearing. Do not mechanically apply to Machine input_queue.c
  whose dispose only clears the lock and whose initialization contract
  does not require already-zero storage.
- Test gap first. sync_smoke.c:39 fills before draining. Add deterministic
  nonzero-head wrap then growth, push failure and recovery. Verify
  fault_prefix ordering, separate first faults and FIFO. event_queue.c:
  64-80 allocates zeroed storage and copies with per-element modulo
  under lock. Measure actual growth count, lock duration and event
  size before testing two-span copy and non-cleared storage. Preserve
  size overflow checks, allocator injection and teardown. No general
  container or concurrent resize protocol justified.
- result_interface.h has 16384 bytes of text plus prompt, requests,
  exit flags and borrowed detail. session.c:23-25,189-203,379-420,
  product/monitor.c:48,146,225-250,307 and IBMPC command.c:112,
  hotkey.c:51 show overlapping initialization. Monitor has independent
  callers. Floppy and RunOS handlers can write only selected fields.
  x86-debug/product/command.c:160-189,2511-2514,2570-2572 initializes
  after validation and lends text from the debugger. Preserve its
  lifetime and invalid-context path. Count optimized stores and stack
  before changing ownership. Retest poisoned results, prompt, detail,
  runtime completion, extension rejection and exit. Do not introduce
  initialized flags or a second result type.

### Step 10 disposition and proposed sequence

Static review complete for these families. Three parallel reviews
plus coordinator consumer and manifest checks. Reused existing build
metadata, excluded duplicate fixture registrations, did not execute
guests, performance probes or test binaries. No production/test deltas,
new dependencies, state or CC changes. No speedup claim.

1. Lib zero-length contract and focused tests. Keep other Lib choices.
2. KVM old-cursor isolated measurements and thaw synchronization note.
3. Machine admission decision and independent FIFO/wake controls.
4. Session lifecycle cleanup and wrapped growth coverage, then measure
   growth and result initialization before deciding on further changes.
5. Outer chord migration only under an approved contract, preserve
   debugger ownership, optional Floppy and independent RunOS Hotkey.
6. Recheck manifests, import, resolved ownership and negative controls.
   Finish with matching workload samples, eight-area delta review and
   technical delivery only after implementation admission.

## P2-P5 approved scope

P2 Storage zero-byte stream contract, P3 Session queue initialization,
P4 successful wrapped growth with outstanding faults, P5 eight-area
review and full qualification from Lib. Freeze all other paths. Retain
input prefix semantics, existing cursor order, result initialization
and growth implementation. No measured requirement for broader changes.

### P5 qualification and eight-area review

Baseline e27a9f3e. Only P2-P4 changes plus evidence, manifests and
the published binary. Full from Lib reaches every owner, no exclusions.
The two release files matched SHA-256
63b318d77fc3856e5f52410ec26138965a710f3a04a37b560e49153697e3f86b
and embedded Dec 26 2026 19:20:20. Both INIs preserved. Timestamp
rebuild and stale rejection passed. First attempt 254/254, 213 units,
21 integrations, 20 gates. Configured and completed names matched.
Includes both CPU profiles, seven desktop and three native audio cases.

1. Performance. No zero-byte fread or fwrite invocation. Non-empty
   reads and writes retain their single transfer. Session initialization
   omits one struct assignment, no steady-state queue changes. No
   measured application speedup claimed. Full tests took 43.90 s.
2. Complexity. P1 lexical method, production CC 7258 to 7260 with
   unchanged peak 263. file.c 75 to 77, peak 13 unchanged. The two
   symmetric choices keep stream error handling common. event_queue.c
   102 unchanged, peak 12. Test CC 4610 to 4614, peak 71 unchanged.
   Failure smoke main 22 to 24 covers the wrapped second round.
3. Ownership. Storage owns empty transfers and stream state. Session
   owns zeroed allocation, event_queue.h requires zeroed or disposed
   storage. Checked direct test callers, failed constructor retries and
   disposal. Retain dispose clearing and Machine's independent initializer.
4. Simplicity. Git numstat excluding manifests, production two paths
   +2/-3 and tests three paths +25/-2. Four manifests updated. No
   persistent product fields, allocation paths, callbacks or new targets.
5. Dependencies. No public contract or include changes. Existing test
   doubles stay in their owner. No new platform or external dependency.
6. Correspondence. In a clean consumer containing just the ten copied
   directories and a CMake driver, all 143 units passed unfiltered
   (Lib 58, KVM 35, Emulator 25, x86-debug 13, IBMPC 12) in 24.90 s.
   Isolated negative controls restoring each old transfer independently
   failed count assertions. Returning success early failed the simulated
   error check. Copying from physical index zero failed FIFO order.
   The existing queue fixture retries growth with both faults pending,
   checks fault order and drains generations 65 through 129. No native
   host coverage moved to shared units.
7. Execution. One cached full qualification run, 63.69 s before Git.
   Configure 2.45 s, two builds 7.60 and 1.59 s, publication 1.18 s,
   tests stage 43.97 s. Reused the existing failure round instead of
   creating another fixture. The first documentation edit hit a host
   encoding mismatch before writing. Explicit UTF-8 resolved it.
8. Symmetry. Both directions skip only the empty transfer, still report
   stream errors and retain write counts. Existing nonzero null-buffer
   rejection, short write, cleanup and recovery coverage retained.
   No change to input admission, frame handling or result ownership.
   Shared ownership freeze restored pending S33 acceptance.

## S33 closure

Owner accepted P1-P5 through 60497a38. Shared packages remain frozen.
T107 remains open.
