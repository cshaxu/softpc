# M9 T107 S28 Shared component quality review

Owner accepted P1 through P28 at d330d905. T107 remains open. The two
synchronization decisions continue under S29. Production stays frozen.

Original requests

> 这样吧，先收口S27，然后准入S28，要求是按照最新各项规范审查公共10组件的代码质量和规范性，包括生产代码。修复需要做多少代码改动。好 按照你的意见来修复。生产代码的改动要先申报改动规模，还要防止防御性编程。其他我没意见。好，批准S28追加P4至P15，按照你的建议依次实施。P6仅完善契约，P13完整统一命名。P7至P9及P14先隔离实测，涉及生产代码修改另行申报。公共组件仅限本次整改解冻，采用多agent并行执行，严格落实八项质量规范，避免防御性编程，不降低有效测试覆盖，自行设定目标持续执行到全部完成，老规矩大五件套。好，批准S28追加P16至P21，按照你的建议依次执行。P16、P17直接实施，P18先隔离验证再实施，P19、P20先给我方案和实测结果，暂不修改生产代码。采用多agent并行执行，相关公共组件仅限本次整改解冻，严格落实八项质量规范，避免过度防御，保持架构统一、代码极简，不降低有效测试覆盖，老规矩大五件套。好，批准S28追加P22至P27，按照你的建议依次执行。采用多agent并行独立复审，P23先隔离预研，P24隔离验证通过后实施，P25、P26先审计，涉及生产代码修改另行申报改动规模。严格落实八项质量规范，避免过度防御，保持架构统一、代码极简，不降低有效测试覆盖，老规矩大五件套。好，批准P24按照方案B正式实施，补齐永久回归测试，保持架构统一、代码极简，避免不直观的位运算技巧。继续执行P25至P27，涉及生产代码修改仍需先申报原因和规模，老规矩大五件套。所有你发现的问题，批准你直接修复能减少代码规模的修复方案。

## P28 Size-reducing repairs

Review the remaining P19/P23 borrowing, P20 synchronous diagnostic and
wake failures and Linux writer concern against 0e9f7a30. Accept only a
smaller production solution retaining valid behavior and coverage.
Count the full changed path, including callers. Keep Win3.1 timing as
an independent investigation without a confirmed production cause.

### P28 Results and eight checks

Compare 0e9f7a30 with the candidate. Search for queue_push, apply_action,
emit_component, emit_broker and queue_take in src and test. Only the
serialized drive applies an action. A failed action could return before
the next take and lose the terminal diagnostic. On that failure only,
read the highest priority pending kind under lock, release the lock,
then attempt the existing diagnostic once. Never consume another event.
A failed monitor still returns failure. The permanent test with a failed
Window completion and an earlier KVM fault failed before and passed after.
Isolated tests crossed component and Broker completion with control only,
KVM priority and an unwritable monitor. Both action failures without a
queue fault stayed silent. All eight checks passed.

1. Performance. No new synchronization on successful actions or per-frame
   reads. The failure-only snapshot adds one lock pair. No speed claim.
2. Complexity. P21 lexical measure on changed C files. Production 64 to
   60 functions, CC 336 to 331, peak 22. Tests 40 functions, CC 137 to
   139, peak 28. No new saved state.
3. Boundaries. Presentation emits successful actions once. Session maps
   notifications to queue records and owns messages. The private FIFO
   retains priority and never calls the monitor under its lock.
4. Size. Four production C/H paths +60/-85. Two tests +24/-7. Combined
   net -8 by git diff --numstat excluding hashes, documents and EXE.
5. Dependencies. No public API, ABI, platform, mirror or peer changes.
   Direct queue insertion stays in the Session owner.
6. Tests. Reconciler retains cutover, retirement and fault payload checks.
   Monitor exercises failure before the next take. A fresh ten-directory
   import configured and four Emulator corpus, boundary and manifest
   tests passed. The separate P27 desktop qualification is historical.
7. Efficiency. Reuse Lib and KVM. Full from Emulator 158/158 (123 unit,
   15 integration and 20 checks) in 49.03 s before Git,
   including both CPUs, two desktop and two native audio. Verified both
   releases Dec 26 2026 13:40:38, SHA-256 15e26433203d05c7e3cde036016f336a876fdd7b8bf67c750342b617fcc76851.
   INIs and guest image unchanged.
8. Consistency. Both synchronous paths have one status check and one
   completion sink. The same priority selection serves take and diagnosis.

Keep the other dispositions. P23 has no smaller safe returning solution.
P19 broad termination would exit even after a real join and requires
separate authorization. P9 double signal failure has no proven second
wake source. Win32 uses SetEvent on the owned handle. Removing the
existing second signal loses recovery after one failure. No polling or
third attempt. Keep Linux lease verification for native qualification.

## P22 through P27 review

### P22 Independent review

Compare c00a30a7 to 958e761a, including C/H changes, manifests, build
graphs and test ownership. Independent reviewers covered Emulator and
PC production, Lib/KVM and Compat, and the test and verification changes.
The coordinator inspected the actual queue, Machine and caller paths.

* P2–P6 retain one admission rule, one cooked cancellation decision,
  thaw-time decoder reset, fractional clock bounds and bounded registry
  construction. No new state checks needed on the event path.
* P7–P9 and P16–P21 leave borrowed lifetimes and fault delivery open.
  Recheck the command signal attribution in P23. Validate the queue
  fix privately before changing Session in P24. Revisit native code
  and permanent tests in P25 and P26.
* P10–P13 protect final production sources and the test graph at
  registration. A parent can still mutate test targets afterwards.
  CMake 4.4.1 and GCC x86 accepted a Storage body, lib-storage link
  and changed execution class added separately after test/lib returned.
  Ninja listed the foreign object and archive. The corresponding early
  mutations failed. Treat these as graph errors in P26.
* Retain the P14 decision. The large synthetic wins still have no
  identified SoftPC consumer. P15 and P21 establish earlier candidates
  only. Requalify the integrated result at P27.

### P23 Borrowed state without immediate exit

Use the P21 x86 compiler and real Machine, Storage, Snapshot, Entry,
Product, Presentation and Publisher, with the existing Product driver
fixture and substitutes for Broker and main loop. The first 54 cases
led to a controlled delayed-release experiment. Repeat 22 schedules
twice for each of three versions, 132 successful child assertions.
The final log SHA-256 starts 15b8ea89876f2391.

Cross save and load with success, failed wait and live worker, actual
join followed by a reported error, command admission signal failure
and failed wait with successful join. Cross graphics and text with
success, cancellation without join, a late join error and failed
cancellation. Repeat each workload with the worker held for 150 ms
after an unsuccessful join. Intercept expired accesses before use.

* Baseline per 44 cases: eight early closes between bytes and six
  intercepted graphics reads after return. Normal operations and actual
  joins were safe. A join error alone does not establish liveness.
* A, mutex over worker activity, +15 lines, CC +3. No late accesses,
  but all eight delayed cases required manual release. It puts driver
  execution under a lock and offers no bound if the driver stays blocked.
* B, revocable I/O and an owned graphics string, +34/-5, CC +9.
  The second byte was refused after revocation and the copy remained
  valid. No delayed return in the eight cases. An I/O already in progress
  still holds the lock. Both alternatives increase Machine from 25,488 to
  25,496 bytes and leave failed Product reclamation unresolved.

Keep production unchanged. To allow safe return after losing join proof,
the caller needs to retain the entire owner graph until a confirmed
release. A second wait on the same thread handle is not independent
proof. A non-returning failure at the narrow borrowing boundary remains
a separate owner decision. No forced exit was added.

### P24 Ordered delivery

Session reports the first failed delivery and terminates. Preserve both
first diagnostics for the queue contract. One terminal slot passed the
Session fixture but failed the second take in the original test. Compact
fields saved 2,072 bytes per x86 Session at the cost of reconstructing
both events. The 12 rotated 200k frame round trips took median 485.98 ms
before, 480.81 ms with the experimental mask and 480.28 ms compact.
Ranges overlapped. No guest performance claim.

Use B with the original pending flags and named slots. Capture the prefix
on the first fault under the admission lock. Drain that prefix, take KVM
before control, then deliver later arrivals. Repeated failures cannot
move the boundary. A later successful Runtime completion masked the fault
in the original Session fixture. The final version reported it on take
one. The original failed the new zero-prefix regression. The candidate
passed refill, 8,192 later frames with growth and the Monitor fixture.
Queue and Session remain 14,440 and 30,976 bytes. Event queue C/H
+45/-49, 22 functions, branch-count CC 100 to 104, peak 12 to 13.
The explicit flags cost four points versus the mask. No separate wake
repair or policy change for a second synchronous failure (P20).

### P25 Native retirement and cancellation

Keep the current Window retirement and delayed PCM acknowledgement
controls. The MIDI transport test cancelled before waiting. Exercise
a second cancellation from a real joined thread inside the WinMM
wait substitute, with the one-byte EOX pending. Retain the owner,
then exercise the existing reset error and retry assertions.

A mutant ignoring cancellation while EOX was queued passed the old
test and failed the new invalid-state assertion. The first local
positive build selected the mutant through the quoted include search.
Separate driver directories and verify compiler dependency files for
all three builds. The real implementation passed 12/12. Only the
Win32 owner test changed (+21 lines), no native production changes.

### P26 Final test graph

Retain the actual helper closure from registration. At the deferred
parent check, compare the source and interface source lists, direct
and exported libraries and link options, and execution class against
the checked values. Reject unregistered helpers. Compare CTest driver
and labels from the parent on CMake 3.28 and newer, where cross-directory
test properties are supported. Normal registration remains mandatory.

Before correction a parent could add a Storage source or link to Types,
change the driver class or rewrite CTest labels. After correction each
isolated late mutation failed at its corresponding check on 4.4.1.
Permanent probes cover every tracked property on a helper, the driver
and labels, an unregistered target and an unchanged graph. The existing
five-package configuration still succeeds. No new test binary or pass
over the source filesystem.

### P27 Qualification and eight checks

Compare 958e761a to a3833a00. Count tracked paths by git diff --numstat
excluding documents, package and hashes. The only source changes are
the private Session queue and its header. No new production authority.

1. Performance. Six alternating x86 pairs using the final flag version.
   Median ms (range) for 200k frame round trips was 480.74 (466.14–494.56)
   before and 478.17 (468.84–485.66) after. For 50k double-fault rounds,
   201.47 (193.24–207.91) and 200.30 (194.71–212.68). No speed claim.
2. Complexity. P21 counting method on changed C files. Queue 100 to 104,
   peak 12 to 13. Two drivers 31 to 32 functions, CC 140 to 152, peak
   unchanged at 27. New branches cover timing, retained metadata and
   FIFO boundaries. No runtime checks for test-only cases.
3. Boundaries. No files moved or split. One existing queue lock orders
   admissions. Product destruction and native implementations unchanged.
4. Simplicity. Two C/H paths +45/-49. Two C tests +34. Five test scripts
   +74/-1. Three manifests updated. No new worker, heap or event type.
5. Dependencies. Session remains the sole queue consumer. Existing helper
   traversal feeds final graph checks. No peer dependency or XP change.
6. Correspondence. Retain all tests. Fresh import of ten directories
   configured in 11.87 s and built in 78.40 s. Sandbox run 147/148,
   standalone KVM frontend reported an unexpected failure. Same build
   on the interactive desktop passed 148/148 in 33.67 s including five
   desktop and one native audio. The first failure's cause is unproven.
7. Efficiency. Use the interactive desktop for desktop qualification and
   separate mutant include roots from test drivers. Full from Lib passed
   253/253 (212 unit, 21 integration, 20 checks) in 70.26 s before Git handoff.
   Stage seconds follow in execution order. preflight 1.32, inputs 1.86, supervisor 0.20, configure 3.46, build 4.28, rebuild 1.96, inventory 8.31, publish 1.45, tests 45.97, recheck 0.31.
8. Consistency. Named KVM and control slots retain the same first-error
   rule. Tests stay with Session and Lib MIDI Win32. Only Session owns
   priority. P23 research and P20 synchronous failure policy remain
   outside this production change.

Both releases verified timestamp Dec 26 2026 13:21:10,
SHA-256 0f22795b8feea951faa49831a8f2ad495372dab813f75c2fd7a38ea88870fd23. Both INIs and the tested guest image were preserved.

## P16 through P21 scope

Use f2042c61 as the comparison tree. This extension covers the following
six rows. A repair requires a failing control, a passing owner test and
final qualification. Research rows require isolated comparisons and an
explicit decision, with no Emulator changes.

| Work | Authorized owner and evidence |
| --- | --- |
| P16 | Window notification lifetime, startup output, live and retired controls. |
| P17 | PCM control completion failure and stream reuse. |
| P18 | MIDI cancellation under terminal cleanup. Prove the candidate in isolation before integration. |
| P19 | Compare borrowed Machine and Product lifetimes on single and combined failures. |
| P20 | Compare Session failure ordering under continued arrivals. Keep wake failure separate. |
| P21 | Reconcile the five results, tests, manifests, eight quality checks and full handoff. |

### P16 Window retirement

The mailbox can close after accepting a frame. Its earlier wake may
retire the worker before the closing sender reaches SendNotifyMessageW.
Keep coalescing. Serialize remote sends with detaching the HWND and
release the lock before DestroyWindow. The owner can synchronously
reenter the callback, so it sends directly. A detached target before join
needs no wake. Failure on a live target still reports an I/O error.

On f2042c61 the prefilled startup slot survived early failures in the
Win32 fixture and unsupported Linux stub. Both now clear it. Each driver
passed 12 times on Windows x86 with the existing platform doubles. No
Linux port was built. The real hidden retirement driver failed its new
late-wake assertion on the baseline and passed all 24 schedules after
the fix, including live failures, plus delayed destruction and raster.
In a separate replay, publish a real text frame, hold the worker, then
release and join its native wait inside the final stop notification
before forwarding that notification. With the original native fixture,
the old KVM failure count was wrong. All 12 candidate runs reported one
retirement, zero failures and successful destruction.

### P17 Unconfirmed PCM control

The issuing thread can lose its wait while the worker is still clearing
the platform. Returning a transient error lets a later request consume
the first acknowledgement. Latch the existing first error under the
stream lock when the wait does not confirm completion. This excludes
further submissions without adding an epoch, event or retry. It leaves
the existing destroy and worker cleanup paths available.

The PCM smoke driver holds the actual worker inside the platform clear
double, fails only the caller's wait during pause, checks progress before
releasing the worker and observes the late completion. On f2042c61 the
progress assertion failed. In 12 fixed runs progress and subsequent
clear and enqueue returned IO_ERROR, accepted frames stayed at zero
and destruction succeeded. The original signal and worker failure
assertions still run.

### P18 MIDI cancellation during disposal

Run the real x86 Compat, Lib output and Win32 transport with the WinMM
double holding a SysEx header. On the terminating EOX wait, start a
second thread to call Compat cancellation. Record mutex ownership. If
blocked, supply native completion to release the baseline. For each
retained owner retry cleanup and check the original error, prepare and
unprepare counts, both events and the device handle.

Before integration the following schedules ran in separate processes.
The five fault cases were F8 failure during SysEx, earlier write wait,
reset or EOX wait errors, and failure of reset during close.

| Version | Cases x repetitions | Cancellation reached fault wait | Healthy native resets per close |
| --- | ---: | ---: | ---: |
| f2042c61 | 12 x 12 | 0/60 | 2 |
| A, prepare then full destroy | 12 x 12 | 60/60 | 2 |
| B, prepare then close | 13 x 12 | 60/60 | 1 |

B also ran the normal-success case. Controls included drained errors,
prior and stale cancellation, persistent failure and natural completion.
Reset still reports the original terminal failure. Only disposal may
retry the native reset on a terminal output. Compat keeps that waiting
phase outside the cancellation mutex, reuses its stale cancellation
loop and locks only to close the prepared owner. No new flag or worker.
Volume restoration stays on the previous healthy path. Full Lib destroy
still performs both phases. Its prepared variant requires a successful
reset or prepare and no later messages. Failure retains the owner.

The common, Win32 and Compat drivers passed 12 runs each, including
the fault after a pending SysEx, reset failure, cancellation, retry and
exact close counts. The old Compat with the original destroy double
name failed the new INVALID_STATE assertion. Both App substitutes and
their binding inventory match the split operations.

Six rotating samples of 150,000 open, SysEx, F8 and close cycles per
case with real synchronization and a simulated device, in milliseconds.

| Version | Healthy median (range) | Terminal median (range) |
| --- | --- | --- |
| Baseline | 114.802 (107.647–118.590) | 107.866 (104.684–113.625) |
| A | 115.415 (108.686–117.063) | 111.431 (109.446–115.490) |
| B | 114.156 (107.273–118.214) | 110.473 (108.766–112.007) |

The ranges overlap. Cancellation reaches the explicit wait. This does
not establish hardware latency or interrupt a blocked synchronous driver.

### P19 Lifetime policy comparison, isolated only

Use the x86 Machine wait driver flags, production Machine, Snapshot,
Product and Entry, Base Win32 synchronization and the Product driver
fixture. Substitute Broker and session loop. Hold the first byte callback
or the first graphics publication. Record file close and Entry return.
Intercept the second byte or graphics status read before any access to
expired storage. Inject failure on the request wait, command signal,
cancellation or join. A late-failure control returns a failed join result
after an actual join.

Three versions each ran 30 cases once (22.217 s including build), then
twice in a fresh qualification (25.778 s). All 270 child exit codes and
markers matched. The rerun CSV digest starts with 91a3c5c29fe97b09.
Counts below are per 30 cases, with the same results each repetition.

| Version | Early closes | Late graphics reads intercepted | Immediate exits (code 6) | Exits despite real join | C lines +/- | CC |
| --- | ---: | ---: | ---: | ---: | --- | ---: |
| Baseline | 4 | 2 | 0 | 0 | 0/0 | 267 |
| Narrow | 0 | 0 | 10 | 3 | +13/-12 | 269 |
| Broad | 0 | 0 | 12 | 3 | +6/-7 | 267 |

The original probe labeled two schedules as command signal plus join
failure. P23 disproved that attribution for the submission signal.
Machine withdraws the request under its lock. All such controls had
zero I/O and zero joins. The older injection site is unconfirmed.
Wait plus failed join after admission reproduced the early close.
Graphics outlived Entry on failed
cancellation or failed join. A text control did not read the graphics
status. Ordinary file errors, wait failures followed by real join,
post-join handle close and unbinding failures allow normal return.

The narrow candidate stops on unconfirmed completion of a borrowed
Machine request or failed Machine shutdown with a bound Product session.
The broad candidate also stops on copied media and unbound startup.
Machine and Product peaks stay 29 and 16. Neither policy can distinguish
a false join failure from a live worker by status alone. Prefer the narrow
scope if non-returning errors are approved. Otherwise a returning design
must retain the stream and every borrowed callback context until a proven
join, including caller data currently on the stack. Keeping only Product
alive cannot do this. No change to return or exit semantics here. These
are injected schedules, with no native double failure observed.

### P20 Session fault delivery, isolated only

Compile x86 overlays using the Session queue failure target. Run the old
Queue and Monitor assertions on every version. Warm up with 17 records,
then fill 64, fail growth and latch KVM and control failures in both
orders. Preserve the first identity, generation and status of each class,
with KVM priority. Refill after every normal take for 8,192 takes, or
append 97 after the fault. Insert one additional event immediately after
the first unlock to expose the gap between admission and failure capture.

| Version | Continuous KVM/control take | Burst take | First after unlock | Lines +/- | Queue CC/peak |
| --- | --- | --- | --- | --- | --- |
| Baseline | 8257/8258 | 162/163 | frame | 0/0 | 100/12 |
| Refuse new input | 65/66 | 65/66 | frame | +6/0 | 104/14 |
| Prefix only | 65/66 | 65/66 | frame | +13/13 | 102/12 |
| Latch under queue lock | 65/66 | 65/66 | KVM | +37/51 | 101/13 |
| Compact latched faults | 65/66 | 65/66 | KVM | +44/55 | 102/13 |

All delivered at 65/66 without refill. Refusal lost later admissions,
including synchronous surface completions. The three prefix designs
preserved 8,256 frames in order. Only the last two closed the unlock gap.
Prefer recording the number already queued at the first failure inside
the existing admission lock. Decrement that count on normal takes, deliver
the original faults, then continue with later arrivals. This removes a
wrapper, retains complete records and fits x86 padding at 14,440 bytes
per queue and 30,976 per session. Compact saves 2,064 more bytes but
requires event reconstruction.

The second experiment used only allocation failure, with working wakes
and the real component and Broker completion emitters in the Session
fixture. Without refill the original fault moved from take 66 or 67 to
65. With refill a second failed growth during synchronous completion
exited the loop after one take without reporting the original fault.
An optional diagnostic read the first fault class under lock and used
the existing message after unlocking. It worked for all four combinations
with a writable monitor. Including it costs +63/-59 overall in three
files, CC 253 to 257, peak 22. Keep that policy separate from FIFO order.
Neither proposal repairs a broken wake primitive.

Eight isolated builds ran each schedule three times with matching results.
The first refusal probe left an unused signal injection armed. Reset it
between cases before measuring. The two runs took 24.455 and 12.186 s
(log hashes start 710d1061797727c4 and a72ef89fbdd2f46d). No production
or permanent test changes in P19 or P20.

### P21 Qualification and eight checks

Technical candidate 6fe59464 includes Window f674fcfc, PCM d48ab8de,
MIDI b6ab0d01 and isolated studies 6afaec4a and 6fe59464. Remote main
matched the five-commit batch before the final package handoff.
The decisions below supersede the P15 dispositions for P7 to P9.

1. Performance. Alternate baseline and candidate for six pairs of
   6,000 operations each. Use a hidden native Window with the retirement
   driver's two events in auto-reset mode, a text frame and alternating
   titles with a mailbox round trip each. Use the PCM worker and platform
   double at 48 kHz stereo for successful clears. Elapsed milliseconds
   are in the table. Ranges overlap here and in P18. No guest speedup
   or latency guarantee is inferred.
2. Complexity. Recount changed C/H files on both trees using one per
   function plus if, for, while, case, ternary, logical AND and OR,
   excluding comments, literals and directives. Production 74 to 77
   functions, CC 427 to 434, peak 27 in the Window procedure. Window
   +3 separates synchronous reentry from remote send and retired handles.
   PCM -1 reuses the failure path. MIDI +5 separates interruptible work
   from release. Tests 107 to 112 functions, CC 332 to 348, peak 27.
3. Boundaries. No files added, moved or split. Window owns native handle
   lifetime. PCM owns its terminal state. Lib MIDI owns native disposal.
   Compat owns the cancellation mutex, exit policy and volume restoration.
4. Simplicity. Git numstat f2042c61 to candidate counts nine production
   C/H paths +56/-22 and eight tests +95/-5. Two binding rows and 14
   manifest hashes changed separately. No new playback queue, persisted
   lifecycle flag or polling. Across S28 from c00a30a7, 46 production
   C/H paths +329/-284, 62 test paths +1119/-838. Excluding manifests
   and documentation, five src scripts +25/-8, 18 test scripts +205/-25.
5. Dependencies. Compat uses two additional Lib MIDI operations through
   its public interface. Independent owners can still call full destroy.
   No new link edge or peer dependency. No KVM, Emulator, XP or generated
   template changes in this extension.
6. Correspondence. The startup slot, late wake, PCM failure and MIDI
   ownership assertions belong to the existing platform, common and
   Compat fixtures. In a separate in-flight replay, pause the first
   frame wake after clearing pending. Hold the final sender inside the
   lock until the owner attempts detachment. Try-acquire failed on the
   owner while the HWND stayed valid, then both finished in 12/12 runs.
   Initially the probe also intercepted the startup wake before its
   barriers existed. Armed only after startup. No product change.
7. Execution. Parallel experiments used private copies. Standalone import
   of the ten directories configured in 7.49 s, built in 38.09 s and
   passed 148/148 in 36.71 s, including five desktop and one native audio.
   The first timing harness missed two test headers. Fixed in scratch
   before measuring. One combined full delivery from Lib using CMake
   and CTest 4.4.1 took 83.49 s before Git. Cached builds 23.00 and
   2.09 s, publication 1.45 s, test stage 47.43 s. All 212 units, 21
   integrations and 20 checks passed, including seven desktop and three
   native audio labels, both CPUs and the Win3.1 restart. No skipped
   cases. Both destinations rejected stale publication, refreshed the
   entry timestamp and retained their own INIs. Release SHA-256
   1c7675377e1cedc34b5f48d8190f73fe017cfc6aba7857757cc552ab865c997f.
8. Symmetry. Both Window start paths clear the caller slot on failure.
   Linux is still an unsupported stub exercised on Windows. No native
   Linux qualification. The MIDI doubles mirror the split operations.
   All registrations and checks remain active. Shared packages refrozen.

| Control | Baseline samples, ms | Candidate samples, ms | Median before / after |
| --- | --- | --- | --- |
| Window | 2216.259, 2192.424, 2346.693, 2249.510, 2153.815, 2090.356 | 2281.176, 2040.928, 2130.039, 2112.509, 2100.285, 2073.130 | 2204.342 / 2106.397 |
| PCM | 119.430, 134.168, 129.183, 137.614, 185.691, 129.658 | 115.250, 141.267, 132.040, 127.269, 128.238, 124.445 | 131.913 / 127.754 |

## Continuation scope

The baseline is 2cc3518b. The universe is the findings under Observed
contract failures 3 and 4, the seven fault contracts below, all verifier
controls and preventive checks, the seven correspondence rows and the
listed parameter families. Retain existing ownership where verified.
For each row record a tested change, a measured finding awaiting separate
approval, or the reason to retain the contract. No asynchronous production
fix, Linux port or frame optimization is included in this authorization.

| Work | Owner and proof |
| --- | --- |
| P4, P5 | Window decoder and Base clock. Extend owner tests and verify prior failures. |
| P6 | KVM registry contract only. Permit valid static initialization. |
| P7, P8, P9 | Separate Machine, audio and frontend schedules. Report failures and limitations independently. |
| P10, P11 | Final source membership and test permissions. Exercise valid and invalid graphs and assertion forms. |
| P12 | Move assertions to the seven receiving owners below with registrations and independent error paths. |
| P13 | Match output roles across declarations, definitions and tests. Preserve public order, ABI and in/out buffers. |
| P14 | Measure complete, padded and unchanged text workloads outside production. |
| P15 | Reconcile coverage, independent import, eight checks, full delivery and handoff. |

The coordinator owns the shared tree and final delivery. Isolated work
uses disjoint scratch roots. Binding risks are cancellation, partial input,
test loss under reassignment and misleading performance attribution.
The prior qualification and review follow.

### P4 Window input

Inject D83D and DE00 twice through the existing keyboard fixture at repeat
count two. A complete frozen character and a partial one completed after
thaw must not advance the event count. The old worker failed that assertion.
The new one passed, including a redundant thaw between two live units.
The existing matcher, reset, frozen-prefix replay and hotkey checks passed.
A search for keyboard_normalizer and keyboard_decoder found the Console
reset already clears the typed decoder. Window now uses that assignment at
input reset and actual thaw. It preserves held keys and sends no extra reset.

### P5 Base clock

The Base smoke keeps its native monotonic samples and adds a controlled
counter for status, truncation, both multiplication limits and the last
fractional carry. Before the fix the first invalid carry returned success
(test line 41). All three drivers then passed. The Linux driver uses its
existing substitute on Windows. Native suites still cover failed queries,
invalid values, output preservation, call counts and valid conversion to
units. Base alone asserts conversion to milliseconds. Searching both
counter providers confirmed positive frequency on success. The seconds
bound now subtracts the fraction before division. The former logical OR
became a second if, with no extra decision.

### P6 Registry contract

The public registry accepts static and incremental construction. SoftPC
and NXVM PC policy bound extension counts before registration. NTVDM64
uses one and three statically initialized bindings. The existing register
operation checks conflicts before capacity. The no-handler Emulator path
still bounds its own lookup. Only the header comment and digest changed.
No additional per-event, leaf or session checks were added.

### P7 Borrowed lifetimes under failed synchronization

Windows x86 probes on 2cc3518b repeated twelve schedules in five processes.
The first launcher exited without evidence. The supervised rerun returned
zero. Hold the real Machine task within the first successful Storage byte
callback and inject the control caller's wait and join results. Both save
and load closed the borrowed stream and returned IO_ERROR before the
callback left only when wait and join both failed while still active.
Normal, wait failure with real join, and a reported failure after actual
join each permitted the second I/O and closed once after the callback.
No expired stream was accessed.

A second barrier held the first graphics frame during failed Product
shutdown. Entry returned before the real Publisher called the graphics
status provider with a borrowed Entry string. The probe stopped before
reading expired storage. A text frame made no such call. Both joined
controls finished before return. Broker and the main loop were substitutes.
Searches across state reads/writes, shutdown, destroy and graphics_status
traced the owners to Machine, Snapshot, Product composition and Entry.
Copied media and debug requests do not borrow this stream.

No native double fault or user crash was observed. A separate decision is
needed on non-returning failure versus durable ownership. A fail-stop
design limited to unconfirmed quiescence at the two borrowing boundaries
would touch machine.c and composition.c (roughly +14/-9, CC +3). An I/O
error alone cannot prove worker liveness. Do not change normal teardown
or retry semantics on this evidence.

### P8 PCM and MIDI control faults

Eight schedules per subsystem ran in twelve processes each on 2cc3518b.
Use real Base Win32 synchronization, Lib and Compat with the existing PCM
and WinMM substitutes. Hold platform clear inside clear or pause. Fail just
the issuing thread's wait, start a second clear, then release the first.
The second caller returned OK at one completion and epoch one. A newly
accepted frame disappeared at epoch two. Controls returned at two and
delivered one frame. Compat close likewise returned OK at one completion
and the same-rate reopen reused the stream. Gain completes under the lock.
A candidate at the control wait in stream.c would latch the existing
failure instead of allowing another command (about +2/-2, CC -1).

For MIDI hold SysEx and fail the realtime F8 send. The final native reset
in guarded destroy awaited EOX, while the real cancellation thread could
not acquire the same guard to signal. Supplying native completion released
the wait. Earlier wait, reset and EOX failures had the same ordering.
Healthy close allowed cancellation outside the guard. Prior cancellation
retained the output. A drained ordinary send failure and a realtime fault
after completion needed no EOX. Traced reset/destroy and SB close/cancel
through Lib and Compat. A separate design could drain even a terminal
output before guarded disposal (output.c, output_interface.h and sb_midi.c,
about +12 to +22 and -2, CC +3 to +5). This would change a public contract.
Neither experiment establishes a hardware hang or audible regression.
No production change was made.

### P9 Window retirement and Session fault delivery

A hidden Win32 retirement fixture on 2cc3518b sent a real title wake.
After closing the mailbox but before the last notification, let the
previous wake retire the worker and destroy the HWND. Three runs had
one successful retirement followed by one spurious failure and OK destroy.
Plain and coalesced closes stayed clean. A live notification fault still
reported once. The capture fixture found a prefilled output unchanged
on allocation, ready and stop event failures, cleared on task failure.
KVM supplies an empty slot. The Linux stub was read only.

With the existing Session fixture, fill 64 records, fail growth and latch
both faults. Without arrivals the first fault came at take 65. With one
replacement per take for 8,192 iterations it came at 8,257. Both retained
the first identities and KVM priority. A waiter woke after zero or one
signal failure. With two failures it was still parked after 150 ms and
needed a manual signal. Additional failure and retirement callbacks could
supply further wakes. This bounded test does not prove an indefinite hang.

Search covered wake dispatch, native retirement, pending flags, queue
growth, take and signal. Pending proposals include serializing native
notification with handle retirement (15–25 added lines, CC +2 to +4),
clearing the start output (one line), and preserving the pre-fault FIFO
prefix separately from later arrivals (10–18 lines touched, CC +3 to +6).
A failed wake with no usable signal needs a separate failure contract.
No new state, retries or exceptional termination were implemented.

### P10 Final production graph

Extended the existing deferred shared target walk. The repository and
ten-directory import check normalized target sources after parent composition,
including later target_sources calls, exports and object injections.
This gate runs with shared verification enabled. It does not impose
SoftPC checks on arbitrary source-only downstream projects.
The original P1 late additions of Storage to INI and Window motion to Base
both failed configuration with Foreign production source. Clean import
passed, as did the registration, test boundary and KVM corpus selftests.
The timer scanner now uses all Window C bodies. A duplicate in layout
fails and a longer identifier passes. Removed the retired keyboard fixture
exception, with explicit rejection and authorized Base header controls.

### P11 Test link and assertion checks

Reused the existing source and dependency traversal. Multiple direct unit
owners, a Storage alias in TARGET_FILE options, direct archive paths and
wrong SHARED_TEST_KIND are now rejected. Same-owner bodies, script-only
tests, integration compositions and mapping options remain valid.
The Session assertion check tracks nested calls in tokenized assertions.
Direct, reversed and grouped comparisons fail. Setup calls and longer
identifiers pass. The negative suite creates and removes only its random
child. The registration and Emulator negative suites passed, a sentinel
in the caller directory survived, and the standalone graph configured.
No application link, label or production behavior changed.

### P12 Assertion ownership

P5 returned milliseconds to Base. The Broker and native Window suites now
run their own failure paths, rollback and resource counts. Each shared
fixture compiles once. Only the two registered consumers per fixture can
use it. KVM retains visible binding, native input transfer, capture policy
and the 250 ms blink period. Console now tests actual publish rejection.
Base owns invalid text cells, maps, capacity and pitch. The Window probe
distinguishes producer copy failures from rendering, keeps the unchanged
image and no-wake assertions and finishes the acquired RGB frame.

The Console terminal cases hold the worker at its wait or retirement,
while a joined worker remains an independent nonfatal control. Twenty
successive lifetime runs passed. Machine owns the 255 usable FIFO slots,
256 wakes and ordered delivery. KVM owns matcher and publisher checks.
Command links only its provider and Entry exercises assembly via a
shared private fixture. All 14 affected drivers plus both boundary
self-tests passed in a ten-directory import (2.78 s CTest). No product
code changed.

### P13 Output roles and contract symmetry

Compared with 5d33cd86, 33 production C/H files changed +235/-233,
including two lines on partial hotkey registration. Forty test C/H
files changed +339/-339. The 73 files retained the same ordered C
literals, branch and transfer keywords, logical operators and lexical
complexity (production 1,192, tests 2,283). No public argument moved.
Private helpers now put output slots after inputs, including paired
exchanges, native viewport fitting, rendering, messages and Session queue
take. Keep in-place buffers and validity flags distinct from pure outputs.
The private render call ends in valid, window, out_changed. An external
importer with direct white-box render calls must adjust them, including
the ten NTVDM64 test sites in frontend_window_library_test.c,
native_vt_fidelity_test.c and measure-window-render.c. No peer files changed.

The shared token check rejects bare output parameters in ordinary,
callback, pointer and array declarations. It exempts stream destinations,
not pointers to streams, and preserves the two historical production
exceptions. On the P12 tree it rejected eight production and twenty test
files. All 334 shared C/H files now pass. This is a spelling check, not
an inference of ownership through arbitrary C declarators. Reviewed
the matched signatures, adapters, tests and call sites separately.
Updated the directory, UTF-16, key record, display, resume and Hotkey
contracts. The standalone ten-directory Release import passed 148/148
(142 unit, six integration) in 27.96 s after final naming changes.

### P14 Text reuse decision

Kept current code. Against 2cc3518b the isolated candidate compares
visible cells for mixed or padded strides and omits Console character
maps from Window bitmap comparison. Both builds used the real renderer
and geometry with 80 by 25 cells. Checked packed and padded inputs,
a small stride-four control, pixels, damage and cursor geometry. Ran
14 workloads with 10 alternating pairs at each of two flag sets on
i686 GCC 16.1.0 (560 batch samples, 21.983 and 20.977 s). Production
flags gave these medians in microseconds, with ranges.

| workload | reps | 2cc3518b us/frame (min..max) | candidate us/frame (min..max) | median change |
|---|---:|---:|---:|---:|
| invalid_surface | 64 | 479.3391 (426.6594..539.5297) | 472.2922 (373.4547..572.7469) | -1.47% |
| padded_full | 64 | 488.7609 (397.2750..546.0375) | 507.1586 (450.3313..522.6328) | 3.76% |
| packed_full | 64 | 488.7344 (442.8875..520.5609) | 497.9836 (446.0813..805.8625) | 1.89% |
| packed_bitmap | 64 | 418.8984 (381.0281..437.3094) | 415.4945 (339.2344..442.6906) | -0.81% |
| padded_cell | 64 | 422.6203 (385.5203..433.9000) | 424.3820 (413.6141..435.6578) | 0.42% |
| packed_cell | 64 | 431.4414 (356.3313..445.2859) | 426.2672 (343.2625..446.8047) | -1.20% |
| mixed_stride | 128 | 402.0246 (390.0898..435.2734) | 10.8141 (9.8352..12.3961) | -97.31% |
| padded_padding | 128 | 414.1340 (381.7680..437.9266) | 10.0832 (8.6492..11.4828) | -97.57% |
| padded_map | 128 | 418.1633 (397.1305..457.5313) | 9.9113 (8.5836..13.9664) | -97.63% |
| packed_map | 128 | 422.3145 (401.2977..451.0102) | 10.0676 (9.5914..16.3227) | -97.62% |
| padded_cursor | 18000 | 10.6574 (8.8412..11.0048) | 10.3803 (8.8672..11.0317) | -2.60% |
| packed_cursor | 18000 | 9.6450 (8.9202..10.2392) | 8.7279 (8.0515..10.2361) | -9.51% |
| padded_same | 18000 | 9.8346 (8.8863..10.7604) | 9.5188 (8.0688..12.0402) | -3.21% |
| packed_same | 18000 | 10.8745 (9.7084..11.3951) | 10.2568 (9.5511..11.5308) | -5.68% |

The test-flag control gave 10.67 to 10.54 for packed reuse, 414.74
to 404.63 for one changed cell and 533.50 to 525.07 for full repaint.
The full repaint direction changed between builds. SoftPC publishes
compact rows with the same static character maps. No production path
was found for the four large synthetic improvements. Ordinary reuse saved
less than a microsecond with overlapping ranges. The candidate adds
14 lines, deletes four and takes render.c from CC 80 to 84. No native
raster fallback, whole desktop performance or end-to-end speedup is
inferred from this bitmap experiment.

### P15 Final review and qualification

1. Performance. P14 measured bitmap workloads and retained current code.
   The decoder change runs only on actual reset and thaw. Clock retains
   two frequency divisions and two bounds decisions, with the fractional
   remainder included in the final limit. No new guest CPU loop, polling,
   lock, allocation, timer or device state. No end-user speedup claimed.
2. Complexity. Recounted C/H from 2cc3518b on both sides with the same
   lexical method described below, including headers and platform
   alternatives. In the public ten directories production stayed at
   1,596 functions and CC 7,240, peak 263 in gettoken. Tests went
   from 1,099 to 1,107 functions and 4,629 to 4,657, peak 71 in the
   linear driver. The Machine queue test rose 4 to 29, the Product
   machine test fell 70 to 44. Command 99 became 24 plus 59 in Entry
   and 16 in their fixture. The remainder covers owner-specific probes,
   the conversion limits, input regressions and deterministic barriers.
3. File boundaries. The same 189 shared production files remain. Shared
   tests grew from 141 to 145 C/H files. The additions are two Lib
   drivers, an Entry driver and the private Command fixture. No new
   product layer or duplicated native implementation.
4. Simplicity. Git numstat against 2cc3518b for src and test, excluding
   documents, manifests and artifacts, counts 36 production C/H paths
   +246/-239 and 56 test C/H paths +975/-832. Seven net production
   lines comprise five contract lines and two clock lines. Five src
   build checks +25/-8 and 18 test scripts +205/-25 are separate.
   No registry check, compatibility alias or speculative recovery path.
5. Dependencies. Full and isolated compile databases have 575 and 188
   commands. Each builds the same 69 distinct shared production C files
   once and each display/capture fixture source once. No dependency on
   peer repositories. No XP source or template changes.
6. Correspondence. All seven P12 rows have a receiving owner and retain
   their fault controls. The original suite of 250 gained two units and
   one integration. Both processor profiles, native audio, desktop and
   the real Win3.1 restart remain in scope. Linux storage writer locking
   is unqualified. No native Linux build or change.
7. Execution. Investigators used separate scratch areas and returned
   evidence or reviewed copies. An early isolated configuration rejected
   unregistered platform fixture objects. Registered each fixture and
   exact consumers. The first full run took 97.12 s and passed 252/253.
   Its inward check caught a KVM graph sample in the Lib test. Moved
   the KVM case and authorization to KVM. The shared provider rule
   compares package and local ownership separately. Retested the
   unchanged inward gate. The final standalone import passed 148/148
   in 28.49 s, including five desktop and one native audio label.
8. Consistency. P13 synchronized public roles, private call order and
   test substitutes. Historical naming is limited to production Types
   and x86-debug. No change to public parameter order or ABI. Keep
   caller-owned surfaces, partial command results and validity flags
   distinct from pure output parameters.

P7 to P9 remain investigations pending owner decisions. See the
[review ledger](../states/TODO.md). The original P1 recommendations
below are historical and the P4–P15 dispositions supersede them.

Final full from Lib on Windows x86 took 52.27 s before Git. The initial
run had already compiled the larger source changes. The retry is a warm
build, not a cold-build comparison. Configure 1.99 s, successive cached
builds 1.919 and 1.877 s, publication 1.245 s, tests 41.874 s. All
253 passed (212 unit, 21 integration, 20 checks) including SPC386 and
SPC486, seven desktop and three native audio labels. Win3.1 restart
passed in 24.36 s. This run alone does not resolve the S27 echo issue.
Both destinations rejected stale publication and preserved their INIs.
Fresh EXE timestamp Dec 26 2026 11:28:32, SHA-256
7295cc509e445232611e8500b2357a1d57ba4556637d7b5c36c18abde101dc01.

## Approved follow-up

After the read-only review the owner approved two repairs in sequence.
P2 owns Machine pause departure and P3 owns Win32 cooked completion.
Use existing owner tests and one combined large qualification after both.
Other review observations remain proposals. The audit below records the
original baseline, including its failing controls.

### Machine admission

The sole control caller serializes lifecycle and synchronous requests.
Request registration under the existing lock now uses running permissions
as soon as a pause is withdrawn, while published state still follows the
worker. No state field or lock was added. The same private query guards
debug lease acquisition, execution and service.

The extended machine_wait_smoke failed on the old fresh-lease assertion.
Running the media assertion independently also failed. Both pass with
the repair, including invalidation of the old lease, acceptance of state
reads and a fresh lease on the next pause. A separate build of the real
worker used the P1 barrier with an explicit release after rejection.
In the four media and debug schedules the paused controls each made one
driver call and completed. Both calls after resume were refused immediately.
All four had zero pending requests after 1,024 running callbacks.

The sweep used rg for pause_requested, submit_request, debug_acquire and
debug_execute_with_lease in Emulator Machine and its tests. All four
registrations remain under one lock. Media retains STOPPED, state writes
remain STOPPED-only and state reads accept both running and paused.
Resume, stop and reset use the same pause withdrawal. A continuing
snapshot temporarily releases the executor while the sole caller waits.
Terminal cleanup still drains registered work. A scheduled behavior test
checks the timing property directly.

### Cooked reader completion

The Win32 reader now checks cancellation once after reading the entire
line or encountering a read error. It clears pending before notifying
the sink so that rearming sees the returning reader. Once that decision
is made, a failed read or delivery is latched for the joining caller.
RAW still filters cancellation at the end of its own loop.

The extended console_reader_failure_smoke sets the real stop event
immediately after observing it clear. Three independent controls against
the original source failed the reader status assertion. They exercise
a failed read, a zero-length read and an otherwise complete line with
no receiving sink. All three now pass. The first two emit a fault each.
The last preserves the fault for join even without a sink.

A second probe used the original P1 cancellation fixture and the public
backend cancellation path. It still reported an I/O error and one fault
for an uncancelled failed read. A prior stop still succeeded with no
completed line and no fault. Stop between the former checks changed
from success with completed true and no event to I/O error and one
fault. Completion output is meaningful only on success.

The sweep used rg for cooked_line_pending, stop_event, reader_status and
cancel_cooked_line in Lib Console, Broker, Emulator Control and Session.
Reader start failure clears its pending slot. Rearm and retirement check
the joined status. Deactivation samples pending only after join. Broker
serializes rebinding and the Session consumes completion only on success.
The Linux stub has no native reader. Neither Session nor Broker needs a
second cancellation decision. Existing console_cancel_smoke covers actual
reader retirement, a delivered line winning cancellation and rearming.

### Combined quality checks

* Performance and efficiency. The changes affect synchronous requests and
  native line completion. No new guest per-instruction operation, worker,
  polling, timer, allocation or lock. Scheduling tests decide correctness.
  The delivery timings below measure the build and tests only.
* Complexity. By the P1 lexical measure Machine went from 232 to 234,
  peak 29. One shared query replaced the split debug check. Reader stayed
  at 60, peak 14. The two test files went from 199 to 200 and 44 to 51
  respectively. Their peaks stayed at 31 and 18.
* Files and simplicity. Against ec092e6e, git diff --numstat on the four
  C files gives production +27/-23 and tests +51/-3. Four manifests each
  replace one digest. No new source, test driver or duplicated error state.
* Ownership and dependencies. Machine owns request permissions, Lib owns
  the native line. No public header, dependency, app policy or XP change.
* Test correspondence. Existing owner suites cover the two state boundaries.
  The new scenarios require an actual scheduling order. A text rule could
  not verify the behavior. No changes to registration, labels or timeouts.
* Consistency. Caller and executor use the same Machine permission query.
  Cooked completion and RAW shutdown observe their respective native stop
  boundaries once. Both share failure reporting. No new persistent flags.

### Combined qualification

The full delivery from Lib included all six owners, with no exclusions.
The 250 JUnit results matched the 250 configured test names individually,
including 210 units, 20 integrations and 20 checks. No skips or retries.
Both CPU profiles, six desktop cases and three native audio cases ran.
The restart test passed in 26.17 s and the cross-process snapshot test in
1.85 s. Neither was used as proof of the targeted races. The separate
ten-directory import built the three affected drivers and passed nine
focused tests and gates in 16.95 s including configuration and build.

Technical delivery took 68.37 s before Git. Configuration took 4.53 s,
cached build 6.22 s, timestamp rebuild 2.39 s, publication 1.48 s and
the tests 47.83 s. Both destinations rejected stale publication and
matched the fresh candidate with embedded timestamp Dec 26 2026 10:39:37
and SHA-256 4d0d989eab0ae0e8af0bbe100ede52e435151f93e1ceadf638c586edf588eefb.
Both INIs and the installed guest image were preserved. P2 is 32060d62.
The Console commit carries the combined release and final evidence.

## Original review decision

Keep the five package boundaries. Do not certify the shared sources and
tests as fully conforming. The most consequential finding is a synchronous
Machine call that can remain pending while the executor continues running.
The next two concern lost Console progress and input carried across thaw.
They survived the original passing test suite. The read-only review used
the S27 production baseline and left both installed products unchanged.

## Coverage ledger

The universe is the tracked trees at c00a30a7 under the current
[architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md)
and [quality](../rules/EXECUTION.md#numeric-task-closure) rules.
Each file belongs to its package, source or test tree and role. This
includes implementation, interfaces, platforms, fixtures, build files,
documentation, manifests and validators. Application and repository tools
are outside the totals. Their bindings inform the analysis.

| Owner | Source files | Test files | Responsibility traced |
| --- | ---: | ---: | --- |
| Lib | 120 | 95 | Types, Base, INI, Storage, Audio, Console and Broker, Window and platform bindings |
| KVM | 55 | 44 | Types, Base, both leaves, Session and native observation fixtures |
| Emulator | 33 | 27 | Machine, Control, Session, Product and Snapshot |
| x86-debug | 18 | 10 | Assembler, debugger, adapters and instruction data |
| IBMPC Product | 19 | 8 | Command, Hotkey, Entry and optional Floppy |

Three independent reviews covered the Class A pairs. The coordinator
reviewed Class B, checked findings against consumers and ran the isolated
tests. All 429 paths matched the isolated copy byte for byte. The ten
manifests covered exactly the other 419 files and every SHA-256 matched.
All ten rows in the size table below were reconciled with the build and
test inventory. The findings identify exceptions and receiving owners.
Keep the remaining groups within the observed coverage. Static checks
and a passing build do not prove every branch or schedule correct.

## Reproduction and scope

A disposable project in build/s28-review contained only the ten directories
and a CMake driver enabling tests and adding the five source directories
in table order, then the five test directories. Windows x86 Release,
CMake and CTest 4.4.1, MinGW GCC 16.1.0, Ninja and ccache.
Configuration took 7.96 s. The 313-step build finished at 55.60 s from
start, about 47.64 s after configuration. Unit selection at eight slots
took 33.71 s. The remaining native selection ran serially in 41.73 s.

| Owner | Unit including checks | Desktop | Native audio |
| --- | ---: | ---: | ---: |
| Lib | 57 | 0 | 1 |
| KVM | 34 | 4 | 0 |
| Emulator | 25 | 0 | 0 |
| x86-debug | 13 | 0 | 0 |
| IBMPC Product | 11 | 0 | 0 |

The two JUnit files matched all 145 unique CTest names exactly once,
zero failures, skips or disabled cases. The native cases were MIDI output,
Window retirement, modal handling, Broker display and standalone frontend.
The last took 33.52 s and includes its own consumer build. These are
standalone package results. No full SoftPC qualification, guest benchmark,
native Linux run, publication or other repository was required or used.
Separate probes below used copies of test drivers or generated consumers
with the same source revision. They are outside the 145.

## Observed contract failures

### 1. Machine accepts work after leaving pause

In [machine.c](../../src/emulator/machine/machine.c) lines 615–626,
resume clears pause_requested before the worker publishes RUNNING.
Registration at 222–239 still sees PAUSED. Media at 663–683 and a
fresh debug lease and execution at 740–782 can therefore pass. The
paused loop at 279–302 then skips both requests. The running callbacks
at 315–382 do not consume these requests. The caller waits without a
deadline at 133–145.

The probe used a real worker, event objects and one control caller with
a synthetic driver under the machine_wait_smoke build settings. A barrier
in the PAUSED notification held the worker until the command was
registered. No sleep or artificial state write was needed. For each
request the control issued it before resume in the positive case and
immediately after successful resume in the other. The latter acquired a
fresh lease for debug. The worker continued through 1,024 further
executor callbacks before the driver deliberately unwound.

| Request | Before resume, driver calls / pending / completion | After resume, same counts |
| --- | --- | --- |
| Removable media | 1 / 0 / 1 | 0 / 1 / 0 |
| Debug | 1 / 0 / 1 | 0 / 1 / 0 |

Only terminal cleanup released the latter waits, both with failure.
This proves a public Machine scheduling defect. It does not establish
that an interactive user has already hung a guest. Floppy consults the
supplied state before calling Machine. Session suppresses a new prompt
during a transition, but checking a returned lifecycle request cannot
undo a synchronous call already made by a provider.

Make the end of paused admission and registration agree under the
existing control contract. Reject paused-only work once departure starts.
Guard new debug leases and recheck at submission. Preserve STOPPED media,
legal live snapshots, lease invalidation and terminal cleanup. Extend
machine_wait_smoke with both orderings, pause again, stop and reset.
Avoid a timeout, new worker or product-specific workaround.

### 2. Cooked cancellation can report an undelivered line

In [reader.c](../../src/lib/console/win32/reader.c) lines 80–85,
a failed read checks stop_event and can clear cooked_line_pending.
The second check at 42–49 can suppress failure delivery. Cancellation
at 196–211 interprets a cleared pending bit as completion. Session
[lines 80–84 and 103–109](../../src/emulator/session/session.c)
can consequently keep pending_line and skip a fresh request.

A copy of console_reader_failure_smoke forced the failed read. The wait
substitute set the real event just after the first observation. A signalled
handle stood in for the finished reader and the host flush was stubbed.
No interactive read failure was induced.

| Stop observation | Cancellation result | Completed | Failure notifications |
| --- | --- | --- | ---: |
| Absent | I/O error | false in probe | 1 |
| Already set | OK | false | 0 |
| Between checks | OK | true | 0 |

No line was submitted in any case. Make one cancellation versus failure
decision. Only a committed line may count as delivered. Preserve the
already-delivered race and input isolation. Add these schedules at the
Win32 reader and verify rearming separately through Session.

### 3. Window decoder crosses the thaw boundary

[Window worker](../../src/kvm/window/worker.c) lines 9–34 and 117–129
filter ordinary deliveries while frozen. The normalizer still sees raw
records. [Base input](../../src/lib/base/input.c) retains a high surrogate
until the low unit arrives. Freeze clears prior input, thaw preserves
a partial character received while frozen.

An isolated extension of kvm_input_admission_smoke supplied D83D and
DE00 through the existing native keyboard fixture, repeat count two.
It changed freeze using the existing Window controls.

| Sequence | Events at the input sink |
| --- | --- |
| Both live | One KEY, U+1F600, repeat 2 |
| Both frozen | None |
| Live high, freeze and thaw, live low | None |
| Frozen high, thaw, live low | One KEY, U+1F600, repeat 2 |

Clear incomplete text decoding on the actual thaw edge. Retain hotkeys
while frozen and check held modifiers and replay independently. This
observes the shared sink, without assuming a PC guest accepts that scalar.

### 4. Other bounded observations

* **Lib Base.** The final addition in [clock.c](../../src/lib/base/clock.c)
  lines 11–15 can wrap after the whole seconds product passed its guard.
  A copy of the Win32 clock fixture used frequency 3 and counter values
  55340232221128653 through 55340232221128655.
  Results were OK with 18446744073709551000, 18446744073709551333 and 50.
  The last mathematical value is 18446744073709551666. This is a synthetic
  arithmetic limit, with no realistic host uptime observed. Cover the
  carry in Base, leaving native query faults in each platform.
* **KVM Window.** In kvm_frame_damage_mouse_smoke a 3 by 2 text frame
  had stride 4. With only cursor changes, same_text_image returned true.
  Flipping padding cell 3 alone or the Console character map entry
  primary[0] alone returned false. Restoring them returned true.
  [render.c](../../src/kvm/window/render.c) lines 54–62 compares full
  strides and the entire font. This loses a reuse opportunity. It did
  not prove bad pixels or a measurable slowdown. Compare actual producers
  and both packed and padded frame costs before changing the fast path.

## Fault contracts requiring targeted proof

The following are source-level findings. The normal path passed.
They must not be counted as reproduced hangs or product regressions.

| Owner and source | Why it matters | Required decision or experiment |
| --- | --- | --- |
| Emulator Machine and Snapshot | machine_interface.h 117–124 requires retaining stream contexts until completion or shutdown. machine.c 133–145 may return if both wait and join fail. snapshot.c 28–45 immediately closes the reader or writer and ends the stack output lifetime. | Inject both failures, including a driver still borrowing the stream. Establish quiescence before release, including Product cleanup failure in composition.c 64–66 and 144–151 and borrowed Entry presentation data. Do not infer a live worker from every I/O error. |
| Lib PCM | stream.c 117–129, 205–215 and 465–487 releases the lock around platform clear or pause. Failed waiting after issue may leave an old completion for the next clear. DSP clear failure at nt_sbdsp.c 429–431 can reach close and a second clear through sb_pcm.c 27–42. | Hold the first platform clear, fault the caller wait and issue the second. Verify the stream cannot return to idle on the old acknowledgement. Gain alone completes under the lock. |
| Lib MIDI | midi/output.c 83–105 and 126–132 can latch a short-message error with SysEx in flight. Win32 reset during destroy may wait for end-of-exclusive. Compat sb_midi.c 85–96 and 150–164 serializes cancellation and disposal. | Hold completion, fail the realtime send and verify cancellation remains reachable. Keep device recovery in Lib and transfer ownership in Compat. |
| KVM Base and Lib Window | base/component.c 151–165 closes before waking. lib/window/win32/component.c 117–128, 145 and 449–450 permits a previous notification to process close before the last native wake. Joining protects memory but may be too late to protect the window handle. | Put a barrier between close and notify, distinguish a retired window from a real lost wake. Keep fault propagation for a live worker. Check early creation failure with a nonempty output slot before promising normalized failure output. |
| KVM registry | base/hotkey.c 9–21 and 162–179 assumes a valid count. Emulator Session 264–269 and 283–286 checks capacity only in its no-handler path. IBMPC Product builds a bounded registry. | Clarify the invariant at the KVM construction boundary. Test maximum, excessive count and duplicate precedence with both callback configurations. Avoid per-event checks. No malformed SoftPC producer was identified. |
| Emulator Session | event_queue.c 12–21, 37–77 and 176–201 reports latched faults after draining an otherwise open FIFO. | Prove progress under continuous arrivals and repeated wake failure before changing ordering. Preserve the priority of existing faults and events preceding them. |
| Lib Storage | linux/file.c 15–33 locks readers and media, but writers open in append or truncate mode without obtaining the corresponding lease. | Validate interactions with direct and overlay leases on Linux before changing its implementation. In particular, an exclusive writer check after truncation would be too late. |

## Verification boundaries

### Actual graph and isolated controls

The existing main x86 Release database (572 commands) and the isolated
one (185) each compile 69 distinct shared production C files exactly once.
The configured targets agree with their package and provider directories.
Types are header-only where intended. There is no current duplicate
production compilation in either graph. These counts exclude test
translation units including their own white-box implementations.

| Separate probe | Observed | Owner action |
| --- | --- | --- |
| Add storage/mode.c to lib-ini and window/motion.c to kvm-base from a parent project. Keep both original targets. | The actual four archives built. Both lib-verify and kvm-verify passed. Each file appeared in two targets in the probe database. | Compare resolved production sources to their target owner after configuration. Include later target_sources additions and object inputs. Keep the existing header and link checks. |
| Configure a Types test against lib-types. Add lib-storage directly, a Storage test body directly, or the Storage archive via a target-file link option in separate runs. | The baseline passed. lib_test_check_unit_links rejected the direct target edge. Adding storage/nested.c as another root source and using the archive option both configured successfully. This checks the named validator, without claiming every outer gate accepts them. | test/lib/support/verify_links.cmake 76–128 treats direct bodies as co-owners. Compare each body against the declared owner, distinguish authorized fixtures and inspect resolved project link inputs including options. |
| Call the real Emulator test verifier with an otherwise identical Session assertion of the KVM hotkey result. | A direct call on the left of equality was rejected with the intended diagnostic. Swapping operands or parenthesizing the call passed. A similar name with a suffix also passed, as desired. | In test/emulator/verify_test_boundaries.cmake, check the exact callee inside balanced assertion tokens. Permit real setup and unrelated names. Add all four controls. |

These are focused tests of rule coverage. The production probes kept
the ten packages intact and used external CMake composition. The shared
configuration cannot police every downstream parent. The owning repository
can check its final graph. Compare the actual source list as well as
target_link_libraries in src/lib/verify_graph.cmake. Check the whole KVM
Window provider for duplicate timer dispatch, including layout files.
Also cross-check SHARED_TEST_KIND against actual CTest labels when a
target backs the case. Keep script-only tests legal. Limit the negative
probe cleanup in test/emulator/verify_negative.cmake to its own created
child rather than resetting an arbitrary supplied root. The last three
are preventive checks, without an observed wrong registration or deletion.
The obsolete Lib keyboard fixture permission is already in the review ledger.

### Test responsibilities

The receiving suites below should absorb assertions, fixtures and
registrations together. Preserve existing independent failures. Reusing a
fixture does not transfer ownership of the expected result.

| Current location | Keep there | Move or strengthen |
| --- | --- | --- |
| test/lib/base and its two platform clock suites | Native query status and platform conversion | Test common milliseconds rounding and bounds at Base. |
| test/lib/console-broker/display.c 93–207, called from test/kvm/integration/console_broker_display_smoke.c 30 | Cross-owner visible display, input and restoration in KVM integration | Register the independent Broker fault, rollback and six extent checks with Lib. Today the KVM setup runs them and Lib selection alone cannot. |
| test/lib/window/win32/capture.c 141, 498–521, 545–551 and test/kvm/window/kvm_window_capture_contract_smoke.c 1012–1033 | Native timer observations, title conversion, DC and handle cleanup with Lib. KVM observes capture policy and visible outcomes. | Move the exact 250 ms blink expectation to KVM and the native resource counts and standalone Win32 cases to Lib-owned execution. |
| test/kvm/console/kvm_console_retirement_barrier_smoke.c 287–320 and kvm_shutdown_failure_smoke.c 23–70 | Console retirement and abnormal shutdown | Return pure Base assertions to Base. Control whether the worker is alive or already retired before injecting cancellation failure. Existing wake can change the schedule. |
| test/kvm/window/kvm_frame_damage_mouse_smoke.c 32–57 and 122–135 | Motion, rendering, damage and cursor reuse | Distinguish fixture rejection from a Window rejection and pair frame takes with finishes. Test invalid frame contracts at the rejecting provider. |
| test/emulator/product/machine_smoke.c 71–128 and 237 | Product wiring, frame publication and actual lifecycle integration | Return the raw 256-entry Machine FIFO, wake counts and independent KVM argument checks to the respective provider suites. |
| test/ibmpc-product/command_smoke.c 28–69 and 117 onward | Entry composition, extended registrations and routing | The driver includes Entry and exercises both providers. Identify the assembly cases as Entry. Keep Command-only assertions with the Command consumer and matcher mechanics with KVM. The extra links reflect today's combined test duties. |

### Package contracts and symmetry

* **Lib.** Keep Types as the scalar and platform vocabulary provider.
  INI has no product policy. No demonstrated need for a new layer in
  either. Keep Base task destruction and reap results distinct where
  ownership differs. Align src/lib/README.md 112 and 172 with
  base/process_interface.h 10 (use directory output only on success)
  and console/console_interface.h (same-row surrogate pairs).
* **KVM.** Classes, instance identities, independent display preference
  and initial fullscreen layout remain owned by the existing layers.
  Align worker_interface.h 46 with mailbox_interface.h for out_control.
  In base/frame_exchange.h 9–11 group both outputs last and identify
  them as outputs. Review render dimensions and motion deltas for the
  same convention. The Base README still attributes native decoding to
  KVM. The Window README 114–118 omits automatic capture on fullscreen
  thaw. Native input belongs to Lib Window.
* **Emulator.** Keep Control for cooked interaction, Machine for the
  executor, Session for coordination and Product for composition.
  [UI design](../design/UI.md) lines 323–324 prescribe restoring display
  before resume. Session dispatches first and reconciles on the running
  observation. Verify the intended ordering before any behavior change.
  Lines 438–442 exclude native key metadata even though
  lib/types/input_interface.h 121–136 preserves it. Document the actual
  record contract and keep normalized consumption separate.
* **x86-debug.** Retain xasm32, linear access and the Product interpreter.
  Assembly validation handles record length, encoding output capacity and
  embedded NUL. Linear execution relies on the documented cleared response,
  preserves bus order and stops at a fault. Keep the dispatcher's single
  initialization. No second clearing pass is justified. The seven C test
  drivers and six other unit checks passed. No new behavior defect was
  demonstrated in this pair.
* **IBMPC Product.** The Ninja links of Hotkey and Floppy include neither
  Command nor debugger. Debug Result consumes Command and Debug. Entry
  composes Command and Hotkey. Keep these boundaries. On failed hotkey
  configuration the context can contain a prefix of registrations. Entry
  checks status before use. Document consumption only on success and avoid
  a duplicate registry for rollback. command_extensions_interface.h 15, 22
  and hotkey_policy_interface.h 16, 37 use bare out where hotkey_interface.h
  uses out_result. Synchronize definitions, fixtures and consumers.
* **Naming.** Keep historical production naming exceptions limited to
  src/lib/types and src/x86-debug. No general test or target exception
  follows. Existing checkers cover owner prefixes more effectively than
  roles. src/lib/verify_vocabulary.cmake 105–140 mainly recognizes already
  named outputs. Use positive and negative examples for unambiguous roles
  and keep in/out buffers and external callbacks distinct.

## Eight quality checks and disposition

| Tree | C/H files | Physical lines | Functions | CC | Peak | Case labels |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| src/lib | 98 | 7,825 | 376 | 1,610 | 27 | 42 |
| src/kvm | 44 | 3,871 | 217 | 970 | 21 | 19 |
| src/emulator | 22 | 3,589 | 165 | 838 | 29 | 26 |
| src/x86-debug | 12 | 16,774 | 811 | 3,725 | 263 | 1,096 |
| src/ibmpc-product | 13 | 662 | 26 | 95 | 11 | 0 |
| test/lib | 74 | 7,997 | 503 | 1,645 | 27 | 6 |
| test/kvm | 34 | 6,540 | 245 | 1,288 | 35 | 0 |
| test/emulator | 21 | 5,073 | 273 | 1,066 | 33 | 16 |
| test/x86-debug | 7 | 1,359 | 44 | 376 | 71 | 7 |
| test/ibmpc-product | 5 | 705 | 33 | 246 | 24 | 0 |

The source-text estimate counts conventional function bodies across
tracked C and headers, including platform alternatives. Skip comments,
literals and directives. Count one per function plus if, for, while, case,
conditional operator, logical AND and logical OR. This lexical measure
can miss macro-generated definitions. It is independent of compiled paths.

1. **Performance.** The text reuse probe above shows redundant invalidation.
   No user-speed claim or performance change. No workload A/B is warranted
   on identical production code.
2. **Complexity.** Production totals 7,238 across 1,595 recognized
   functions. Tests total 4,621 across 1,098. In aasm32.c gettoken has
   254 case labels out of 263. Prioritize actual branching in parsearg_mem
   (227 including 51 cases) over rewriting instruction tables. The other
   production peaks include Machine worker 29 and the native Window
   procedure 27 with 15 cases. The largest test body is linear_smoke
   at 71. Keep independent bus error expectations.
3. **Components and files.** Retain all five pairs. Repair behavior at the
   owning boundary. No new public package, adapter or runtime state proposed.
4. **Simplicity.** 32,721 production and 21,674 test C/H lines. Zero delta.
   Prefer one decision for cancellation and one admission predicate for
   paused work. No blanket removal of error or ownership checks.
5. **Dependencies.** Current shared production compilation is unique.
   Strengthen final graph checks and the three isolated verifier controls.
6. **Source and test correspondence.** Keep the existing standalone coverage,
   reassign the specific assertions above and add the missing boundary cases.
7. **Efficiency.** Independent reviews ran in parallel. One isolated build fed
   the disjoint unit and native sets. The separate owner probe compiled only
   the relevant providers. No application rebuild or release was needed.
8. **Consistency.** Align public parameter roles, platform observations and
   stale design text. Do not impose identical execution on different hosts.

## Suggested sequence for a separately approved change

1. Fix Machine admission with deterministic controls. Prove borrowed lifetimes
   under failed synchronization before deciding the shutdown contract.
2. Correct Console completion and Window thaw with the reported controls.
   Check other sources of incomplete input and preserve hotkey delivery.
3. Reproduce remaining native retirement, audio and queue schedules before
   changing them. Handle the bounded clock issue and registry contract at
   their providers. Keep unsupported Linux verification explicitly separate.
4. Reconcile test ownership, actual source membership, links and assertion
   gates with negative controls. Update role naming and documentation.
   Measure the Window reuse tradeoff before considering an optimization.

This completes the original review ledger for the ten directories. See
the approved follow-up above for disposition. The separate S27 guest echo
investigation remains in the [review ledger](../states/TODO.md).
