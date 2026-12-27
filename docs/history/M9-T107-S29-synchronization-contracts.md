# M9 T107 S29 Synchronization contracts

Accepted and closed by the owner at 6fdc0fdd. T107 remains open.

S29 P1, d330d905, Windows x86. Three parallel investigations and a
coordinator cross-check used bounded console processes in disposable
build directories. GCC compiled local variants with the cached release
headers and libraries. All exceptional OS results were injected. No
natural double failure, guest corruption or product hang was observed.
No product, permanent test, ABI or executable changed.

## Borrow lifetime

Machine publishes each request under request_lock. A failed command
signal withdraws it under that lock. Once claimed, a copied reader or
writer still points into caller resources. Snapshot save lends a stack
output and path, load lends an open reader. Both close immediately on
return. A failed completion wait initiates cancellation and join. Either
successful completion or confirmed quiescence ends that borrow safely.
An unsuccessful join alone proves neither continued use nor release.

Product destroys Machine before disposing dependent objects. Its first
shutdown error retains the heap graph, yet returning from Entry can
invalidate graphics_status still read by a publisher callback. Keep
unconfigure before shutdown. Retaining Machine alone or copying a single
string cannot establish lifetime for all callback contexts. Media and
debug requests share the wait but do not establish the same stream
borrow. Check payloads individually before widening a failure policy.

Cross load, immediate save and deferred save after pause with five
schedules. Start the existing Product fixture, actual Machine worker
and KVM publisher. Intercept the completion wait only after entering
the I/O callback. Observe activity without touching expired storage.
Hold for 60 ms after release or require a return to release the gate.
Use a 1.1 s watchdog for blocked cases. A pilot missing the pause was
discarded and the entire deferred column rerun with the required pause.

| Schedule, three operations each | Original | Pending flags | Retirement probe |
| --- | --- | --- | --- |
| Normal | safe | safe | no warning |
| Wait fault, real join | safe | safe | no warning |
| Same join then report failure | safe | safe | no warning |
| Failed join, delayed release | 3 early | safe | 3 uncertain |
| Failed join, caller must release | 3 early | 3 timeouts | 3 uncertain |

The retirement probe records uncertainty and continues solely for
measurement. Six early returns remain. A release store after the final
worker notification and an acquire load after join failure distinguished
all 15 schedules. A false flag may also mean retirement is imminent.
This fact does not release a thread handle or cover other workers.

Independent Base task probe with real threads and a one-second gate,
using linker wrappers around cancellation, platform join and destroy:
normal returned OK after last access. Cancel failure and pre-join error
returned IO_ERROR before it. A real join followed by reported failure
returned IO_ERROR after it. A reported close error after real reclamation
returned OK. Retained tasks were subsequently reclaimed.

| Machine option | Source +/- | Functions, CC, peak | State and decision |
| --- | --- | --- | --- |
| Current | 0/0 | 42, 234, 29 | 25,488 bytes, conditional lifetime gap |
| Delay clearing load flag, poll both flags every ms | 16/8 | 43, 237, 29 | Same bytes, new flag meanings and unbounded wait. Reject |
| Final worker marker and diagnostic only | 7/1 | 42, 235, 29 | One atomic fits padding on x86. Evidence only |

Prior [P23](../history/M9-T107-S28-shared-quality-review.md#p23-borrowed-state-without-immediate-exit)
measured a driver lock (+15 lines, CC +3) and revocable I/O with owned
graphics (+34/-5, CC +9). Both still have a blocking boundary. Earlier
[P19](../history/M9-T107-S28-shared-quality-review.md#p19-lifetime-policy-comparison-isolated-only)
termination variants exited even after a successful join reported as
failure. Its CC covers a larger scope. Do not infer a real crash rate.

Recommendation: keep synchronous semantics. Do not ship the marker
alone. If safe return is mandatory even on native failure, own any
outstanding I/O and callback graph until confirmed retirement, including
the outer Entry lifetime. That would change borrowing and destruction
contracts and has no measured complete patch. A narrower terminal
policy must be explicitly approved and confined to unconfirmed access.
No bounded returning algorithm can both release caller memory immediately
and allow a live worker to keep accessing it.

## Queue delivery

Product frame and runtime callbacks discard the enqueue result. Session
waits indefinitely on one manual event. The queue lock protects FIFO,
fault prefix and two fault slots. A failure is remembered, but the
second signal uses the same handle. S28 synchronous diagnosis cannot
wake a sleeping consumer. No independent guaranteed wake was found.

Wrap just the queue event signal. Enter the real wait, allow 20 ms,
then inject zero, one or two failures. Three rounds per version. With
zero or one failure both versions delivered the event or fault. With
two failures:

| Version | Preposted take(0) | Already waiting by 150 ms | Backlog of 64 | Queue C +/- and CC |
| --- | --- | --- | --- | --- |
| Original | 0/3 | 0/3 | fault at 65 | 0/0, 103 peak 13 |
| Test predicate before waiting | 3/3 | 0/3 | fault at 65 | 6/2, 105 peak 13 |

A later successful frame 99 released both waiters, with the original
KVM fault (identity 42, generation 7) first. A third signal or polling
cannot provide the required contract without new assumptions.

Alternative: publish under the queue lock, wait atomically on that
lock while count and both fault slots are empty. Wake one waiter on
publication. Use the existing single consumer. Empty wakes retest the
predicate. Failure to wait returns false. Only try and infinite wait
are used by production and focused tests. No shared timeout policy change.
The Windows overlay used SleepConditionVariableCS and WakeConditionVariable
in Base, removing the queue's event create, set and reset path. Wake
has no error result. This assumes a live lock, correct lifetime and OS
progress. It cannot repair arbitrary OS corruption.

32 synchronized empty notifications each led to another wait before
delivery. A forced wait error returned false. Forced growth failure at
64 records preserved the 64, KVM fault, control fault and later frame
in order. Sync and control reconciler probes passed, adapting the sync
test's infinite sentinel to true. The event-specific failure test still
needs equivalent mechanism-specific coverage before adoption.

| Isolated scope | Lines +/- | CC before and after |
| --- | --- | --- |
| Queue C and private header | 20/26 | 103 to 101, peak 13 to 12 |
| Base Win32 sync C and public declarations | 9/1 | 31 to 33, peak 4 |
| Total | 29/27 | 134 to 134 |

Queue sizeof stayed 14,440 bytes due to alignment. One allocated event
and kernel handle disappear. The prototype adds a four-byte native
condition to every x86 mutex. Prefer evaluating a queue-owned condition
to avoid that unrelated cost. Counts exclude product caller adaptation,
Types platform names, manifests, Linux contract and test migration.
Do not expose Win32 types in Session or replace multi-object Machine
waits with this single-predicate mechanism.

## Measurements and eight checks

1. Performance, elapsed ms by counter, six alternating pairs, same host.
   Single thread 200,000 frame enqueue and immediate takes: original
   488.084, 523.619, 484.944, 492.877, 497.601, 482.604 (median 490.481).
   Condition 39.162, 34.391, 35.277, 39.966, 37.689, 43.827 (38.426).
   Two real threads, two queues, 500 warmup then 10,000 round trips:
   original 268.472, 250.589, 231.856, 245.000, 240.291, 304.534
   (247.795). Condition 25.569, 26.046, 20.819, 21.767, 16.541,
   22.702 (22.235). Every sequence checked. Only runs with independently
   resolved headers retained. These are queue costs, not guest speedups.
2. Complexity counts one per C function plus if, for, while, case,
   logical AND and OR and ternary after removing comments and directives.
   Counts above exclude probe bodies. No peak increase recommended.
3. Boundaries: Base owns native synchronization, Session owns FIFO
   semantics, Machine ends driver use, outer owners release resources.
4. Size: measured overlay deltas above. Tracked production and test
   deltas zero. No added retry loop recommended.
5. Dependencies: existing inward direction only. No peer dependencies.
6. Test ownership: retain Machine fixture schedules, Base close versus
   join controls and Session ordering checks in their respective layers
   if approved. No desktop, native Linux or guest qualification here.
7. Efficiency: reuse cached libraries, parallel probes, no publication
   or full delivery for documentation-only research.
8. Symmetry: keep save and load under one lifetime rule. Keep both
   failure classes under the same queue predicate. A production change
   needs platform naming and equivalent wait semantics before adoption.

## Approved extension

P2 compares the owned condition against the original and P1 overlay.
P3 migrates only the single-consumer Session queue after qualification.
P4 covers the Base wait contract and Session failure schedules in existing
targets. P5 verifies Machine exclusion and the independent shared import.
P6 qualifies the combined candidate, reviews eight areas and hands off.
The bounded inventory is all queue_take callers, availability operations,
both Base providers and corresponding tests. Each must be migrated with
positive and failure evidence or demonstrated unchanged before release.

### P2 isolated comparison

Use a separate opaque condition for the queue. This replaces the former
heap event wrapper one for one on Windows x86 and releases the need for
a kernel event. No mutex grows. P1 embedded the condition in every
mutex, including unrelated locks. Both approaches remove persistent
notification state. Prefer the local cost even though it requires
explicit creation and destruction. The following measurements compare
with the original, not directly with the separate P1 timing run.

GCC 16.1 x86 Release, header resolution checked with -H. Alternate
original and candidate in six pairs. Measure 200,000 pushes and immediate
takes on one thread and 10,000 two-thread request/response round trips
after 500 warmups. Check sequence and kind on each receive. Mixed traffic
also checks Window identity, CAI identifier and pause state. These are
real queue operations, not guest timing. Mixed samples overlapped other
work. Retain all samples including the slow first baseline.

| Workload | Original ms | Owned condition ms | Median ms |
| --- | --- | --- | --- |
| Frame, single | 495.75 480.87 481.71 468.35 480.46 477.77 | 38.03 37.21 32.01 35.11 36.28 36.45 | 480.66 to 36.37 |
| Frame, round trip | 431.07 260.58 258.70 240.30 215.23 249.23 | 23.13 23.82 22.72 15.52 15.63 18.04 | 253.96 to 20.38 |
| Mixed, single | 476.30 467.33 469.17 464.71 457.85 448.73 | 40.22 35.03 34.69 36.97 39.48 31.20 | 466.02 to 36.00 |
| Mixed, round trip | 284.27 289.05 279.84 277.18 252.25 265.11 | 22.37 21.89 22.83 19.84 19.32 23.74 | 278.51 to 22.13 |

Both sets used queue C digest prefix d4e03d76ba3773df. The frame
version used Win32 sync 022cc5ae901334cd. Mixed used final
f2520b6b87346343 after explicit NULL and native boolean comparisons.
Both queue objects remained 14,440 bytes. No timeout or ordering errors.

### P3 through P6 qualification and eight checks

Deliver the provider, Session caller, regression migration and release
together. The new private wait parameter has two modes: block
or try. No caller passed a finite nonzero timeout. Production blocks.
The predicate is records or pending faults. A rejected stale mouse
source changes neither and sends no notification. Admission and failure
capture preserve one lock and one notification site.

1. Performance. P2 measurements qualified the isolated candidate before
   adoption. Median mixed queue round trip cost fell 92.1 percent.
   There is no measured guest or end-to-end application speedup claim.
2. Complexity. Apply the P1 count to all changed C/H files. Production
   75 to 83 functions, CC 343 to 354, peak 22 unchanged. Queue 103 to
   102, push 13 to 12. Win32 sync 31 to 36 and pthread 55 to 62 reflect
   four operations per provider and genuine allocation and native
   initialization errors. Tests 92 to 97 functions, CC 331 to 341,
   peak 28 unchanged.
3. Files. Existing Base sync sources own opaque native conditions.
   Session owns the predicate. No added files, targets, thread, timer,
   failure slot, wake flag or second queue.
4. Size. Against 445ff07f, Git C/H totals exclude documents, manifests
   and package. Production eight paths +103/-35, comprising +70 in Lib
   and +33/-35 in Emulator. Tests seven paths +171/-54. Explicit failure
   and thread controls account for the test growth. Remove queue event
   signal retry, manual reset and the now impossible admission I/O error.
5. Dependencies. Types names native APIs. Base provides create, destroy,
   wait and notify. No native include in Session. Search queue_take and
   available across src and test. Only Session and its four tests need
   migration. Machine multi-wait and all other Event clients unchanged.
6. Correspondence. Base Win32 sync covers allocation failure, native
   wait failure and a real handoff. Linux sync uses the existing host
   substitute to check init rollback, default attributes, wait, wake
   and destruction. No native Linux build. Session failure covers partial
   construction, unsuccessful wait followed by acquisition from another
   thread, 32 empty notifications each for data and forced growth failure,
   64-record prefix, both fault slots and continuous arrivals. Sync,
   Monitor and Reconciler retain blocking, try, shutdown, cutover and
   failure handling. The retired signal path no longer exists. Other
   Event tests still exercise native signal failures.
7. Efficiency. Independent Release project with just the ten imported
   directories and a CMake parent compiled 319 steps. Sandbox 147/148
   in 38.88 s (unexpected KVM frontend failure). Interactive 146/148
   in 52.84 s (Console Broker replacement assertion and IBMPC negative
   corpus timeout). Same isolated build at four slots passed 148/148
   in 54.38 s, including five desktop and one native audio. The three
   intermittent results are not attributed to a specific cause. Retain
   assertions and deadlines. Formal qualification keeps eight slots.
8. Symmetry. Matching Base signatures, separate native spellings and
   matching platform tests. Windows has no fallible native condition
   initialization or destroy operation. POSIX requires both. No changed
   signature gate, target, platform exemption or private dependency.

Full from Lib, run-22055-29599, passed 253/253 on the first formal
run (212 units, 21 integrations, 20 checks, both CPU profiles, desktop
and native audio). 109.21 s before Git. Cached build 49.18 s, timestamp
rebuild 2.18 s, publication 1.67 s, tests 45.50 s. Both package and
Win95 received Dec 26 2026 14:39:57, SHA-256
6a3434696b2417cabf3aa80de92ea7f98274e759a6fcb5fbd30b49a19a81c31f.
Both stale checks passed and INIs and guest media remained unchanged.
Machine borrowing remains a separate owner decision.

## P7 mutex ownership comparison

Inventory all production Base mutex construction and condition consumers in the three working trees. Distinguish call sites from instances. Compare the P6 API and per-mutex embedding in isolation. No implementation delivery.

### Consumer census and ownership

Count production calls to lib_base_sync_mutex_create excluding provider
definitions. Count constructed owners separately, including shared exchange
locks only once. C and W denote live KVM Console and Window leaves.

| Working tree | Calls by Lib/KVM/Emulator/App | Live Base objects |
| --- | --- | --- |
| SoftPC 8f4a6e6c | 5/4/3/2 | 12 + 4C + 2W + one if SB PCM retained |
| NXVM 461a73f169 and side tree 7f5136f6e0 | 5/4/3/0 | Desktop 9 + 4C + 2W + PCM stream count |
| NTVDM64 fe9c5acb | 5/4/0/0 | ntcon 2 + 6C + 2W |

SoftPC x86 cached product relinked with GNU wrap counters on create and
destroy. Intercept Session run before guest execution. Publisher and
exchange, Machine request and input, Session queue, monitor and Broker
account for nine. MIDI, speaker and speaker PCM add three. Observed 12
at entry, 16 after creating Console, 18 with a second real mailbox pair
standing in for Window, 19 after SB PCM open at 22050 Hz, still 19 after
idle close, zero after disposal. Both runs exited cleanly. No live desktop
or guest claim. The two leaves can coexist with console_control disabled.

Peer figures are static projections from local working trees including
uncommitted changes. NXVM desktop monitor only 9, text 13, Window 11,
both 15 before audio. RunOS without presentation has four for publisher
and Machine. Trace emulator/product/composition.c and app-runos/machine/session.c.
ntcon-exe/frontend_session.c and grid.inc give 2 before leaves, 8 text,
4 Window and 10 both. Exclude native locks including the service's own
frontend_changed. Neither peer currently uses the P6 Base condition.

Only SoftPC Session waits on a Base condition. One consumer retests
records or pending KVM or Control failure under one lock. No current
Base mutex needs two condition sets. PCM wake, space and control_done
target different consumers and retain signals. Machine also waits for
alternatives including cancellation. A single notify could wake the
wrong consumer there. Keep these events. Linux wait-any's global native
condition is separate.

### Isolated candidate and eight checks

1. Performance. GCC x86 -O3 -DNDEBUG, QPC, one warm-up pair then 24
   alternating AB/BA pairs. A is P6. B embeds one native condition per
   mutex. Same real queue and provider. Mix CAI, paused fact and frame
   1/1/2. Check kind, generation and payload, both queues drained.
   Discard 500 initial round trips. Times in ms, median [min, max].

| Work | A | B | B faster |
| --- | --- | --- | --- |
| 50k mutex lifetimes | 4.761 [3.842, 6.353] | 4.447 [3.923, 6.611] | 15/24 |
| 1M lock/unlock | 36.488 [35.762, 39.982] | 36.310 [35.716, 39.302] | 15/24 |
| 5k queue lifetimes | 7.557 [6.408, 10.183] | 6.924 [6.058, 9.966] | 16/24 |
| 200k local records | 32.087 [29.829, 37.276] | 31.660 [29.433, 41.669] | 14/24 |
| 100k two-thread round trips | 235.076 [189.280, 271.722] | 222.540 [173.240, 259.783] | 15/24 |

   Earlier 12 pairs at 10k trips gave 23.365 vs 27.666 ms, B faster
   4/12. Longer paired percentage changes have median -3.58%, seventh
   through eighteenth order statistics -8.46% to +8.53%. No reproducible
   throughput advantage or regression. No guest or native Linux timing.
2. Complexity. In affected C files count one per function plus if, for,
   while, case, logical AND/OR and ternary after removing directives,
   literals and comments. Production functions/CC/peak 60/200/17 to
   56/192/17. Tests 35/153/25 to 33/146/25. Linux test peak 22 to 25.
3. Ownership. B removes the queue's separate condition allocation,
   partial construction stage and release. Same predicate, notifications
   and failure classes at runtime. Every ordinary POSIX mutex now needs
   condition initialization, rollback and destruction. Win32 inline
   initialization cannot fail and requires no extra kernel handle.
4. Size. Five production C/H files +24/-64, Lib -37 and Session -3.
   Three tests +30/-54. Lib growth relative to P1 falls from 70 to 33.
   Win32 sizeof probes in bytes, x86 mutex 24 to 28, queue unchanged
   at 14440 due to padding. x64 mutex 40 to 48, queue 14480 to 14472.
   Subtract one separate condition per P6 queue. SoftPC x86 net +44,
   +60 or +72 at 12, 16 or 19 locks. Base alone adds 4/8 per peer
   lock on x86/x64, up to 80 for ten ntcon locks. Excludes allocator
   rounding and metadata. POSIX cost depends on pthread ABI.
5. Dependencies. Same provider boundary. Four independent condition
   operations become wait and notify on mutex. This binds each lock
   to one wait set even where no condition is used.
6. Tests. Three runs per variant of Win32 sync, Linux pthread substitute,
   queue failure, Session sync and control reconciler passed 30/30.
   Include empty wakes, ordering, fault injection and POSIX rollback.
7. Efficiency. Disposable overlays and cached objects only. No peer
   build, release, formal regression or repeat of P6 delivery.
8. Symmetry. B has identical caller contracts on both platforms but
   expands ordinary lock failure paths only on POSIX. Keep A for now.
   The source reduction is real. It does not justify changing all lock
   lifetimes to simplify a single waiting queue.

## P8 through P16 review ledger

Report per-P production estimates before edits. Resolve each row by a
verified correction or documented existing coverage. Stop for a policy
decision where the caller cannot safely return. Do not close S29 on
unresolved scope. Keep the P6 condition design.

| Part | Owner and proof |
| --- | --- |
| P8 | Lib Window initial geometry. Compare callback, native caller and KVM provider. Verify unchanged tokens and manifest. |
| P9 | Machine completion and retirement. Isolate real join, false error and live worker schedules before selecting a policy. |
| P10 | Snapshot save and load. Verify no caller resource is released while in use. |
| P11 | Product shutdown. Verify failed cleanup retains every live callback target. |
| P12 | IBMPC Entry. Check graphics status through return. Prefer no outer changes when P9 suffices. |
| P13 | Lib Base pthread substitute. Assert unsuccessful condition wait and lock reacquisition together. |
| P14 | Machine, Snapshot, Product and Entry regressions at the respective owners and assembly boundary. |
| P15 | Compare compile inputs for file_probe, PCM probe and Window keyboard. Recheck KVM frontend, Broker replacement and IBMPC negative cases without weakening coverage. |
| P16 | Review permanent checks and proof for every row, standalone import, eight areas, full delivery and remote verification. |

P8 estimate for window_interface.h +2/-1 and manifest +1/-1.
Search initial_bounds across src and test. The native caller supplies
the monitor work area and consumes the extent even on default placement.
The KVM callback fits fixed defaults without accessing a Window instance.
The context omission is deliberate. No change to execution, ownership,
dependencies, tests, function count or complexity.

P8 actual matched both estimates. Removing block comments yielded
byte-identical headers. Small from Lib run-30324-14356 passed 212 units
and 20 checks on the first run in 48.64 s before Git. No integration
selected. Both published files matched SHA-256
cf39f7b7b067bddea0336765d6bd26786923296c9f6adec7b347b42c6fc4ef81.
No workload comparison for a comment. P9 subsequently approved below.

## P9 through P16 retirement and final review

The owner authorized immediate exit only if retirement cannot be
confirmed. This supersedes the P1 recommendation to wait for a decision.
The signed-off estimate for P9 logic was +12–20/-4–8 and CC +2–4.
The isolated implementation came to +15/-3, with contract comments
+5/-6 reported separately before integration. P10 through P16 estimated
and actual production C/H changes were zero. Deliver the coupled change,
its caller proofs and permanent controls as one reviewed candidate.

### Lifetime experiment

Use x86 GCC Release with the existing Product fake driver, real Machine
worker, publisher, Snapshot and Storage in child processes. Redirect
completion wait and task results only for the selected schedule. Gate
real reads and writes before accessing storage. A blocked worker cannot
complete until released. For shutdown, hold the running callback. For a
late state notification, fault the wait after completion and hold the
final error callback. Bound child execution to eight seconds. No guest
media or user process participates.

| Eight repeats per schedule per version | P8 | P9 |
| --- | --- | --- |
| Ordinary load, save, deferred save after pause and shutdown | 32 safe | 32 safe |
| Error path with a real successful join | 32 safe | 32 safe |
| Actual join then report error | 32 errors returned | 32 errors returned |
| Failed reclamation while blocked in I/O or running callback | 32 early returns | 32 immediate exits |
| Failed join during final notification for three I/O operations | 24 early returns | 24 immediate exits |

The harness intercepted unsafe returns with code 88 before releasing
the gate. Only P9 unconfirmed cases ended with process status 6.
These 304 controlled observations do not estimate natural failure rates.
The marker confirms last access, not handle reclamation. If an error
precedes publication even by a short interval the owner cannot assume
retirement. Cancellation or a hung system wait with no return remains
outside this bounded decision. No timeout or retry was added.

### Eight checks

1. Performance. Alternate eight pairs after warmup, 400 one-byte saves
   per process with real worker and file I/O, ms including launch.
   P8 185.43 202.34 213.62 193.20 180.63 183.87 192.96 222.06.
   P9 173.14 173.68 181.11 229.64 236.00 187.33 193.48 252.28.
   Medians 193.08 and 190.41 overlap in range. No speed claim. Discard
   an invalid repeated-load trial because the first restore leaves the
   machine paused. Each correctness load uses a fresh stopped machine.
2. Complexity. Same lexical count as P7. Machine 42 to 43 functions,
   CC 234 to 237, peak 29. One shared failure decision adds three.
   Machine test CC 200 to 205, peak 31 to 29. Linux test CC 30 unchanged.
3. Ownership. P9 publishes retirement once after the final callback.
   Both join and destroy use the same failure policy. P10 Snapshot
   closes streams after return. P11 composition keeps failed task
   ownership and reports failure. P12 Entry may release its graphics
   text because the executor cannot reach it after shutdown returns.
4. Simplicity. Git C/H against 24ea722f, production +20/-9, tests
   +54/-12. One private atomic in existing padding, x86 Machine still
   25488 bytes. No new API, poll, timer, callback or duplicate state in
   callers. Requesting termination and completing callbacks are distinct.
5. Dependencies. Existing Types process binding only. Search src for
   emulator_machine_read_state, write_state, shutdown, task_join,
   task_destroy and graphics_console_status_text. Snapshot is the sole
   state adapter. Product shutdown and Machine destroy share the guard.
   Media and debug share the wait, with copied payloads. Failed submission
   withdraws under the claim lock. No dependency on peer repositories.
6. Correspondence. P13 Linux sync substitutes a failing pthread wait and
   checks the lock. P14 scripted Machine checks wait, shutdown, destroy,
   retained resources, retry and final callback order. Two control
   executables passed. Five isolated mutants failed at the expected
   assertions for omitted join check, omitted destroy check, missing
   marker, early publication and accepting pthread error. These executable
   checks enforce the policy without a token-pattern rule. Retain Snapshot
   close precedence, Product cleanup and Entry composition controls.
7. Efficiency. P15 compile_commands shows different C standards, defines
   or include roots for file_probe and PCM probe. Two keyboard objects
   have identical flags and SHA-256. Alternate eight cached Ninja pairs
   after warmup in the disposable import, rebuilding both consumers
   with two objects vs one reused object. Median 666.6 vs 624.7 ms,
   ranges 617.5–904.7 vs 592.9–744.7. Both consumers passed. Insufficient
   consistent savings to add a new target and authorization rules.
8. Symmetry. Same return policy for load/save and teardown. No native
   code in Machine. Win32 and substitute Linux now cover the same
   failure contract. Native Linux was not built. All 423 manifest
   entries in ten directories matched.

P16 independent ten-directory Release import, GCC 16.1 x86 and Ninja.
Initial configure/build/test 8.13/41.55/36.55 seconds, 319 steps and
148/148 passes. Reimport after the callback assertion and restore the
original link graph. Final configure/build/test 3.13/3.16/21.48 seconds,
148/148 including 142 units and six integrations. Both runs used eight
slots. KVM frontend, Broker display and IBMPC negative passed both times.
Previous intermittent failures did not reproduce. Cause remains unknown.

Same-class sweep outside Machine. PCM construction exits on lost task
ownership. PCM destroy and the speaker retain their owned worker state
on failure. Base join and destroy remain generic status providers.
No borrowed Snapshot or Entry context is released by those paths.

Global full run-28-24435 passed 253/253 on the first attempt, 212 units,
21 integrations and 20 checks including both CPU profiles, desktop and
native audio. 77.44 s before Git, build 21.447, timestamp rebuild 2.008,
publication 1.292, tests 45.742 seconds. Both destinations match the
Dec 26 2026 15:34:15 package, INIs unchanged, SHA-256
4501938bb18ac4d62487578ffa23349d5a6ced8f4e93056fde5a944852b4217a.

## Owner request and scope


| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner appended P8–P16 after P7. Report each production diff estimate before edits. P8 covers the Window comment and digest. Owner approved P9 through P12 after isolation, immediate process exit only when executor retirement cannot be confirmed. Continue P13 through P16. |
| Objective | Clarify initial geometry, resolve borrow lifetime from Machine outward, then review regression coverage, build efficiency and final gates. |
| Non-goals | Never terminate on a confirmed retirement. No peer, XP, guest or user configuration changes. Keep the standalone condition. |
| Reference Baseline | 24ea722f on main. |
| Candidate Proposal | Archived above. |
| Files And ABI Surface | Lib Window contract, Machine, Snapshot, Product and IBMPC Entry under review, then corresponding tests and checks. No P8 ABI change. |
| Applicable Rules | Task reading set, component and platform ownership, coding, documentation and eight quality checks. |
| Verification | P8 comment equivalence, manifest and small from Lib. Isolate failure schedules before lifecycle edits. Final full qualification and standalone import. |
| Expected Markers | Preserve normal behavior and independent failures. No release before confirmed end of use. No weakened assertions or timeouts. |
| Asset Needs | Coordinator owns build/s29-root and delivery runs. 6 GiB, 20 minutes per job, 5 minutes idle. Preserve media, INIs and caches. |
| Reporting Requirements | Alternatives, source and complexity deltas, failure evidence, eight checks and limitations. |
| Stop Conditions | Stop on failed isolated evidence, mixed ownership, data risk or unbounded waits. |
| Exit Criteria | Verify corrections and final import, review eight areas and full delivery, refreeze for owner acceptance. |
| Original Owner Request | 好，验收通过，收口S28，准入T107 S29，采用多agent并行联合预研这两个生产问题，从第一性原理重新审视同步调用、资源所有权和故障传播契约。严格落实八项质量规范，避免过度防御，先隔离实测，给我完整的方案对比、代码规模及圈复杂度变化，暂不实施。好，批准S29追加P2至P6，只处理Session条件变量这一项，Machine保持现状。采用多agent并行预研，先隔离实测，确认有收益且不影响正确性后再实施。相关公共组件仅限本次整改解冻，严格落实八项质量规范，保持架构统一、代码极简，避免过度防御，不降低有效测试覆盖，老规矩大五件套。好，S29追加P7，采用多agent并行预研，核实三仓实际Mutex数量、内存成本及多条件需求，先隔离实测内嵌方案，对比代码规模、圈复杂度、状态复杂度及性能，给我整改建议，暂不实施。好 按照这个规划来治理 每个p任务修改生产代码之前给我diff估计 好，批准P9至P12按照这个方案实施，仅在无法确认执行器退役时允许立即终止进程。先隔离实测，确保不会误终止，确认正确性后再合入。继续执行P13至P16，严格落实八项质量规范，每个P修改生产代码前先给我diff估计，老规矩大五件套。 |
| Similar-Issue Sweep | Follow initial geometry, request and shutdown borrowers, platform wait errors, shared probes and isolated failures. |
