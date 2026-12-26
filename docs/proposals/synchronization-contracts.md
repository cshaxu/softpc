# Synchronization contracts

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
