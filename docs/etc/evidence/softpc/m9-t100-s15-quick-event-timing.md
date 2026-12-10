# T100 S15: quick-event timing

CURRENT owns admission and status. Baseline: `d31357ae`.

## Owner disposition

Owner declines implementation: "那就是没有必要修复". The single-ratio design
below is a withdrawn research proposal, not an approved implementation or a
pending request to change snapshots. Production, EXEs and assets remain
unchanged by the timing investigation. The subsequently approved CALL-gate
repair belongs to [separate evidence](m9-t100-s15-call-gate.md) within S15.
The controlled calibration failures do not establish a visible
SoftPC product failure. NTVDM64's P8 supplied a missing counter to its existing
qevnt.c algorithm; that is not equivalent to enabling/reworking quick_ev.c.

## Bounded ledger

| Boundary | Question | Status |
| --- | --- | --- |
| CCPU tick / host counter | Does calibration measure real execution? | Current host getter returns one; CCPU has no progress accumulator. |
| Conversion and original calibration | Can the existing implementation safely consume real counts? | No: original-body x86/x64 probes reproduce a zero divisor and multiplication overflow when calibration is enabled. |
| Existing queue / in-flight head | Does a rate change preserve the pending event's remaining duration? | Source: recalibration updates the conversion but never rebases the outstanding CPU countdown. Repair required before enabling. |
| Init and pause/resume | Are sample time and count reset together, excluding paused time? | No: original-body probes reproduce retained baseline scale after init and accumulated progress after a discarded long interval. |
| Archive | Does capture/restore preserve duration across calibration rates? | No once enabled: actual capture saves raw counts without their scale; controlled rate comparison proves the mismatch. |
| SPC386 / SPC486, x86 / x64 | Are units and arithmetic consistent? | Qualification pending. |
| Full product regression | Does the repair preserve supported guest/device behavior? | Not run; no production candidate yet. |

Completion requires a disposition and appropriate proof for each row, followed
by the packet's production delivery checks. A test of a hypothetical enabled
calibrator is not evidence of a crash in the currently disabled production path.

## Prior read-only measurement

The current CCPU path disables calibration and maps a 10,000-us request to
1,000 quick-event ticks. A temporary probe ran the real machine/CPU and queue
with the periodic heartbeat disabled, then stopped through the normal machine
request when the callback fired. The fast workload was a JMP loop; the slow
workload repeatedly filled 16,384 bytes with REP STOSB.

| Build | JMP elapsed us, three runs | REP STOSB elapsed us, three runs |
| --- | --- | --- |
| x64 | 139, 142, 93 | 171206, 181087, 180644 |
| x86 | 94, 91, 93 | 187027, 193419, 185291 |

This proves instruction-load dependence, not the cause of a particular audio
or Win95 symptom. Existing quick-time/checkpoint tests passed 4/4 across the
two widths; they do not test this contract. The temporary probe was removed.

No NTVDM64 code is imported. Its qevnt.c scheduler differs from this project's
quick_ev.c; its tick-accounting change is research evidence, not an equivalent
drop-in implementation here.

## Original-body probes, 2026-12-10

Compiled the unchanged quick_ev.c by inclusion, using the existing
queue-archive-smoke compile configuration on each width. Only clock, progress
getter and CPU-count providers were controlled test doubles. This tests the
real conversion, initialization, recalibration and archive-capture bodies,
not a replacement implementation. Mirror headers retain their existing
compiler diagnostics. Both probe builds and executions exited zero.

| Input and actual code | x86 and x64 observation |
| --- | --- |
| init_q_ratio; explicitly enable calibration in the probe; 33 calls, each advancing 50,000 us and 1,000,000 CPU ticks; host jump restart remains the current value one | usecPerIJC becomes zero. The subsequent division by it was deliberately not executed. This is not a reproduced current-product crash. |
| Set jumpRestart=1000, usecPerIJC=100, both fine ratios=1; convert 10,000,000 us | 14,100,654 ticks, versus mathematical 100,000,000; multiplication overflow. |
| Call init_q_ratio after the preceding scale | jumpRestart remains 1000 and usecPerIJC remains 100; init does not reset that state. Function-local warm-up/periodic state is also not reset by it. |
| After warm-up, advance timestamp by 1,000,000 us with 5,000 accumulated ticks, recalibrate, then advance 50,000 us with another 5,000 ticks | The long interval is discarded only for time. Next real_q_rate is 10,000, although the latest 50-ms interval contains 5,000 ticks. |
| Actual archive capture with a queued callback and countdown 10,000 at 10 ticks/us; compare saved count under the initial fallback conversion | Before capture: 1,000 us; stored count: 10,000; fallback interpretation: 100,000 us. Restore's source sets this raw count directly. Restore itself was not executed by this probe. |

The high-rate and archive stimuli are controlled hypotheses for an enabled
calibrator. Production currently disables that calibrator and therefore does
not exercise these newly exposed failures. They prohibit a safe tiny
enable-and-connect patch; they do not prove an existing guest crash.

## Recommended coherent design, pending boundary decision

Retain the original queue, event handles, device callbacks, CPU dispatch and
executor thread. Retain the existing heartbeat as the calibration trigger.
Do not copy qevnt.c or introduce a second deadline scheduler.

1. Count actual QUICK_EVENT_TICK progress even when no event is pending; consume
   it on the executor through one read-and-clear getter. Both CPU selections
   use the same implementation. This is progress, not a guest-cycle counter.
2. Replace the redundant two-stage conversion (baseline plus fine ratio) with
   the single measured ticks/elapsed-us ratio in the existing conversion
   owner. Use wide intermediate multiplication and bounded conversion. The
   initial estimate remains explicit. This removes the warm-up/periodic scale
   state rather than adding reset handling for each part of it.
3. Before replacing a rate, convert the outstanding head count with the old
   rate; after replacement convert that same duration back with the new rate.
   Queue ordering and ownership stay unchanged. Never invoke callbacks merely
   because calibration or snapshot capture runs.
4. At reset and the existing executor-owned pause/resume boundary, discard
   elapsed-time and progress samples together. Resume preserves pending
   durations and does not count host pause time as execution.
5. Prefer serializing the head's remaining microseconds, not CPU ticks or host
   calibration history. This changes the archive field's meaning and requires
   a versioned-format decision; no implicit old-format interpretation or
   automatic mutation of user snapshots is authorized by this packet.

An alternative can keep the old field's effective 10-us granularity and
normalize into that unit. It avoids a format change but rounds a calibrated
remaining duration. It must not be sold as exact preservation. Persisting
both calibration stages would preserve unnecessary host-performance state.

The recommended algorithm remains a measured-rate estimate. Arbitrary long
guest instructions or sudden workload changes can delay a callback until a
CPU safe point. This work does not promise hard real-time deadlines or prove
all audio timing defects fixed.

## Historical investigation verification boundary

Production, tests, EXEs, INI and snapshots are unchanged. No production build,
publication or full test campaign is warranted for this investigation-only
checkpoint. No implementation P is claimed or committed. Before coding the
recommendation, the snapshot-unit boundary would require explicit resolution.
The owner subsequently declined this implementation; it is not pending work.
