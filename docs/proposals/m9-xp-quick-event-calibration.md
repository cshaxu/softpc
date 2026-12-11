# XP Quick-Event Calibration Research

Owner request: "好，准入S21，调研如何恢复我们softpc的xp校准".
[CURRENT](../states/CURRENT.md) owns T100 S21 admission and status. This proposal
is research, not authorization to implement a new timing policy. S19 remains
unclosed; S20 P1 at 27146290 is owner-accepted and closed.

## Objective and boundaries

Determine whether the existing XP quick_ev.c calibration can be restored for
the current CCPU without importing qevnt.c, replacing the queue, adding a timer
or state machine, or hiding a fixed-ratio heuristic behind a correctness claim.
Preserve original device semantics, one executor and current snapshot safety.
The original guest is not modified. Win98 experiments use only the verified
floppy-disabled disposable paired checkpoint; do not re-enable HSFLOP.

Fixed XP reference: a2f6d7c93aa4f11efc51147566d5961c59a8ef89.
NTVDM64 is read-only comparison material (inspected HEAD 5ffdef881); its runtime,
builds and tests are not SoftPC acceptance dependencies. The existing mirror
and independent S20 optimization remain unchanged during research.

## Starting evidence and corrections

- Fixed XP quick_ev.c explicitly disables calibration under CCPU. The current
  host heartbeat calls the recalibrator, but that disabled path returns early.
- Compat host_get_q_calib_val and host_get_jump_restart both return one. Merely
  removing the disable statement does not supply actual execution samples.
- CCPU already decrements the quick-event heartbeat at its execution points.
  NTVDM64 adds a separate accumulated calibration count at these points; its
  qevnt.c uses a different queue/calibration implementation.
- The instruction-event name is not proof of an exact retired-instruction
  contract. Both historical paths interpret it through a time estimate. S19's
  1000-to-100 observation proves a fixed conversion difference, not by itself
  a defect. Its identity candidate remains a diagnostic control, not an
  approved production repair.
- S19's IRQ recursion and near-stage save/reload evidence is retained in its
  [investigation](m9-desktop-startup-hang.md). Those runs predate S20's changes;
  do not claim they qualify the newer baseline or dynamic calibration.
- Rechecking reset.c finds soft_reset set to one during BIOS initialization.
  Therefore the recalibrator's !soft_reset guard does not prove the user must
  perform a second/warm boot. Trace the actual initialization order before
  proposing removal of that guard.
- AVERAGED is excluded in the selected quick_ev path. Existing history-buffer
  code does not establish that smoothing is active. Arithmetic and sampling
  stability need explicit examination before enabling the path.

## Finite research ledger

| ID | Question and boundary | Current disposition | Required proof |
| --- | --- | --- | --- |
| C1 | Counter unit, execution points and read/reset ownership | Source tracing started | CCPU/SPC386/SPC486 paths, REP/HLT and no concurrent lost increments |
| C2 | Cold boot, reset and calibration startup | soft_reset assumption corrected | Ordered calls, FIRSTFEW initialization and real sample establishment |
| C3 | Sampling arithmetic and time conversion | Open | Zero samples, multiplication width, wrap, positive ratios and inverse conversion behavior |
| C4 | Pause/resume, state-read, restore, HLT and host stalls | Open | Define sample invalidation/rebaseline using existing lifecycle; no paused-time speed pollution |
| C5 | Queue/event ownership and consumers | Known keyboard/floppy/disk/timer/EOI consumers | Inventory actual paths; remaining delay and event ordering across ratio changes |
| C6 | Controlled candidate comparison | No dynamic candidate yet | Current baseline versus identity control versus original-calibrator wiring, x86/x64 and both supported CPU unit variants |
| C7 | Minimal design and mirror accounting | Preliminary ranges only | Concrete source diff against current and pinned XP, retained state justification, tests and remaining limits |

A ledger item is complete only with source or measured evidence appropriate to
its claim. A failed candidate is a recorded rejection, not a reason to silently
expand the algorithm. All seven need disposition before claiming research
complete; implementation and full product acceptance remain a later approval.

## Proposed investigation order

1. Freeze the current production/build identities and enumerate actual callers.
2. Trace original startup and lifecycle behavior; identify the minimum missing
   counter and host wiring before considering changes to the algorithm.
3. Build task-local fixtures for count/time samples and queue behavior. Exercise
   initialization, stable rate, changing rate, zero/idle intervals and arithmetic
   limits with controlled inputs, not fixed sleeps as correctness evidence.
4. Only if those checks support the candidate, run bounded driver-disabled
   Win98 replay with IRQ nesting and elapsed-time evidence. Reuse the existing
   valid checkpoint rather than creating evidence from an already failed guest.
5. Present the exact candidate diff and any independently necessary adaptation.
   Do not approve the candidate solely because it reaches one desktop stage.

## Preliminary change envelope (not a patch promise)

Likely mirror owners are c_main.c (actual calibration count/provider) and
quick_ev.c (enable and, if proved necessary, calibration adaptation). Both
already have recorded mirror differences. Compat owns host counter/time access;
Machine owns lifecycle transitions. No public shared component change is
currently justified. Earlier +10..20/-2..5 experimental and +30..60/-10..25
qualified estimates are only rough planning ranges, not measured XP deltas or
an authorization to grow the patch to those sizes. Replace them with a concrete
count after a viable candidate exists. Do not weaken checks to meet a line budget.

## Delivery

Return a research report explaining original behavior, missing connections,
recommended single path, actual experiments, mirror and autonomous-code diff,
necessary test changes and unverified boundaries. No release, guest change,
production calibration change or task closure follows from admission alone.
