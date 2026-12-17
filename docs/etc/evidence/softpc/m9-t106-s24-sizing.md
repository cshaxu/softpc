# T106 S24 P3 PIT0 candidate comparison

Baseline 0e29dd33. Follow-up to the [cold-start reproduction](m9-t106-s24-win95.md)
and [PIT controls](m9-t106-s24-pit.md). All variants were disposable
x86 Release links under build. No product, tracked test or media changes.

## Decision

Prefer F for further qualification. Use the existing platform running
clock, including the unconsumed fraction of the 54925 us heartbeat.
Keep the timer callback as a wake source. Only the executor advances
PIT0. On service or a read, convert cumulative active microseconds
at the existing 1193/1000 ratio with a 64-bit intermediate. Take the
unsigned difference from lastTicks, retain phase in Count and account
for each elapsed period once. A latched pair stays stable. Suppress
repeat mode 0 terminal events. Leave the other channels on their own
existing paths. Reload starts a new phase and cancels both the PIC
request and the outstanding quick event before further delivery.

Retain callback ID 2 for spreading overdue requests. Use its returned
handle in place of the live flag, update it on reschedule and bound
additional backlog at the existing limit. Save the boolean as before.
Derive the live handle from the archived queue in the existing event
scan. All three P2 images contain pending work. Preserving the layout
avoids removing it. Resume semantics for old phase estimates still
need testing on copies.

## Size of private candidates

Run tools/Audit-MirrorDiff.mjs against fixed XP a2f6d7c93 on a private
index. The full baseline has 479 paths, 82 changed, 646 U0 +2505/-2487.
Keep the existing six disconnected deletions of 967 lines excluded.
Recheck the sole affected file on a focused index and apply its delta
to the effective inventory. Baseline timer.c matched the full scan.

| Variant | timer.c U0 / U3 | XP added / deleted | Effective project sites / lines |
| --- | ---: | ---: | ---: |
| Current | 6 / 6 | +189/-1 | 640 / 4025 |
| C, old queue without cancellation | 11 / 11 | +225/-4 | 645 / 4064 |
| D, direct PIC batch | 23 / 15 | +212/-164 | 657 / 4211 |
| F, cancel by handle | 14 / 13 | +235/-9 | 648 / 4079 |

F adds eight U0 points and 54 lines of XP difference. New XP anchors
are 350, 829, 1497, 1537, 1645, 1672, 1733 and 1922. The former 1686
insertion becomes a replacement at 1687. The projected total is
+2551/-1528. Physical candidate changes relative to SoftPC follow.
Final diagnostic line compensation and additional tests are outside
these measurements.

| Path relative to src/app-softpc unless indicated | Git + / - | Responsibility |
| --- | ---: | --- |
| softpc.new/base/system/timer.c | 47 / 9 | Phase, service deadline, reload and pending ownership |
| compat/platform.c | 11 / 0 | Active time remainder and executor wake scheduling |
| compat/platform_interface.h | 2 / 0 | Remainder and service declarations |
| compat/devices/archive.c | 8 / 4 | Recover timer handle during queue scan |
| test/app-softpc/machine/pit_smoke.c (repository root) | 97 / 40 | Private comparison fixture |

Production prototype totals +68/-13. No edits required in PIC, CPU,
quick event implementation, machine image format, shared libraries or ROM.

## Controls and results

- Initial variants retaining the queue (A, four runs) and bypassing it
  (B, twelve runs) reset before calibration. The trace showed a count of
  19865 against a new divisor of 16384 with a delta of 843. Unsigned
  phase subtraction underflowed and IRQ0 repeated. Restarting the timing
  origin and removing PIT0 wrap adjustment gave C and D four successful
  crossings each. C still leaves the P2 stale callback path intact.
- On both CPU profiles, direct delivery in B with IRQ0 masked and
  divisor 1 changed the PIC count from 2147468030 to -2147433740
  at heartbeat 32774. D retains that delivery policy. A structural
  format experiment round-tripped three private copies 40 bytes smaller
  each but removed pending work. Reject this route.
- E used the stored handle directly. The current build failed six
  distinct assertions on each profile in the E comparison, covering
  frozen reads, immediate and queued counts, repeated phase, latched
  restoration and post-reload acknowledgement. E passed both profiles.
  F kept the wire flag boolean and added full device archive capture
  and restore with pending requests. Both SPC386 and SPC486 passed.
  Modes 0/2/3, divisors 1/16384/65536, 37 ms yielding 5011 twice,
  paired latch reads, three vector 8 acknowledgements followed by
  rejection versus immediate rejection after reload, and 70000
  heartbeats crossing the 32-bit tick boundary were exercised.
- Use the P1 SPC486 fixture, 48 MiB, fresh overlays, four processes at
  a time. Wrap disk access and DIV32. Require exactly one calibration
  division with divisor above 2 and more than 9000 sectors read.
  The current control crossed four times (27, 55, 54, 55 ms). E crossed
  10/10. F crossed 10/10 with 28, 49, 59, 45, 64, 39, 47, 72, 33,
  38 ms in run order. These measure the guest calibration operand.
  They establish neither a speedup nor desktop readiness.

## Before production

The private wake experiment rearms on dispatch with millisecond
rounding and a 50 ms fallback. Check the first deadline immediately
after programming and resume, late wakeups, halted execution, IF and
EOI delays, callback handle reuse, high-rate masking, pause/reset and
old snapshot phase. Check actual Win95 Shell, Me, DOS, audio and host
wake cost. Preserve existing test coverage when integrating the probes.
No release or complete regression was performed in this investigation.
