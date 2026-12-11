# T100 S18 Runtime Opportunities

Owner admits investigation/design on 2026-12-10, baseline 578328ca, then approves
implementation: "非常好，来做一下". S16 evidence remains historical
measurement, not proof of current candidate safety or a new startup speedup.

Finite candidate ledger: (1) remaining executor lifecycle bindings and snapshot
observer dispatch; (2) input-driven full refresh/presentation; (3) remaining
snapshot I/O/validation. Each needs a ranked disposition, proof and limitations.
Do not repeat the already-delivered GDP direct index, debug binding, palette
packing or media read batching as new opportunities.

## Recommended candidate: bind the snapshot observer only while needed

`machine/driver.c` binds `vm_driver_snapshot_observe` for the whole run.
`compat/ccpu/lifecycle.c` consequently reads the TLS context, queries original
simulation depth and dispatches the observer at every instruction checkpoint.
With capture IDLE and no restore rendezvous, the observer does no useful work.
The unbound path already exists and returns immediately. Retain TLS and this
single checkpoint path; do not repeat S16's withdrawn global-pointer change.

Proposed ownership remains executor-local. `emulator_machine_service_state_read`
calls begin_state_read on the executor, including the paused continuation path.
Bind after successful snapshot_begin, and immediately before lifecycle_resume
when a restored CPU needs its first rendezvous. Unbind on capture completion
(including failure) or that first restore checkpoint, BEFORE executor_event.
That ordering matters: executor_event can park and accept another save request;
clearing afterwards could erase the new binding. Keep the run-exit clear.
Do not change original nesting depth, timeout, state-read continuation, snapshot
layout, or stop unwinding. Platform executor callbacks independently check exit;
an in-progress checkpoint still performs its existing post-callback exit check.

Estimated production scope: only `src/app-softpc/machine/driver.c`, +8 to +16,
-2 to -4 lines (net +4 to +14). No shared-eight-tree or mirror changes. Reuse
existing checkpoint/driver/package fixtures; allow roughly +25 to +50 test
lines for consecutive paused saves and restored-first-checkpoint regressions.
These are estimates, not an implemented diff. No new state or public API.

## Local measurement, not a startup result

Both width probes compile the actual driver translation unit and link current
machine/compat objects. Each of six alternating pairs executes 5,000,000 real
lifecycle checkpoints with capture IDLE, first with the actual driver observer
bound and then unbound (order alternates). A disposable 512-byte scratch disk
is used, the host clock is stopped, and no user VM/media is touched.

| Width | Bound times (ms) | Unbound times (ms) | Median reduction |
| --- | --- | --- | --- |
| x64 | 323.890, 301.128, 293.170, 291.012, 314.749, 296.288 | 156.871, 134.130, 142.133, 141.619, 141.197, 139.478 | 52.7% |
| x86 | 344.988, 310.238, 315.396, 338.763, 323.334, 303.712 | 141.935, 142.752, 145.302, 146.385, 149.578, 147.530 | 54.3% |

Both probes exit 0. This loop is outside guest instruction execution; it proves
avoidable local dispatch cost, not a Win95/Win3.1 startup improvement or full
lifecycle safety. The first TLS observer lookup remains. After implementation,
measure actual startup using isolated media and identical before/after builds;
do not claim the local percentage as whole-program acceleration.

## Other candidates and acceptance

- Input-driven refresh is retained: V7 software cursor writes can bypass the
  normal mapped-write damage path. Removing it risks previously fixed residue,
  and mouse input is not a plausible dominant unattended boot cost.
- Snapshot media I/O already batches 64 KiB. Identity verification and changed
  page discovery have separate duties. Removing either is not justified, and
  neither is a steady execution hotspot. No new caching layer is proposed.
- The declined PIT redesign stays excluded. S16 lifecycle-TLS replacement's
  freeze remains unexplained; the recommendation does not rely on its safety.

Implementation acceptance must cover no-save execution/stop; running and paused
save; consecutive paused saves; nested depth and capture timeout/failure; load's
first checkpoint before guest execution; debug stop; reset and destroy. Extend
existing fixtures without test-only production APIs. Then dual EXEs, publication,
full prescribed tests, actual diff/self-review and owner acceptance. Investigation
has not executed these candidate regressions or claimed product qualification.

## Implementation and review

Production change is confined to driver.c: +9/-2 (net +7), using the existing
observer and state-read lifecycle. The two binding sites are successful save
admission and restored CPU entry. Capture completion/failure, restore rendezvous
and run exit clear the binding. No callbacks, state fields, allocations, ABI,
mirror patches or snapshot versions were added. Normal start/resume retain
the existing null-observer checkpoint short circuit.

The similar-issue sweep searches all src/test lifecycle_observe callers. Only
driver.c binds production observation; Compat owns the unchanged TLS slot and
checkpoint dispatch. Other callers are deliberate checkpoint/lifecycle/failure
test probes. Platform executor-event and clock-failure exit checks remain intact.
Bindings are updated by the same executor that calls them; no cross-thread
publication, lock or new synchronization requirement is introduced.

Existing command-provider coverage already checks a running save, paused DEBUG
edits followed by another save, load and restored registers/memory. Existing
transaction coverage compares CPU registers/execution/memory before any restored
guest instruction. The additional 14 test lines exercise writer failure followed
by a successful paused save, and two consecutive saves while initially parked
in the restore rendezvous. Existing nested checkpoint/timeout, runtime, restart,
input-continuation and platform-failure tests retain their distinct coverage.

## Delivery qualification

Cached Release builds pass on both architectures without new warnings/errors.
The focused checkpoint/transaction/command group passes 3/3 on each width
(10.59 s x64; 8.91 s x86). Full background regression passes 195/195 per width
(140.48 s and 108.48 s), including SPC386/SPC486 units and unchanged SPC486
integrations. Native desktop/audio/package coverage reaches 8/8 per width.
x64 initially passes 7/8: package stage16 receives `4pause` instead of `pause`,
with desktop Active and child still running. The unchanged candidate passes
that isolated test in 2.83 s; x86 native passes 8/8 first attempt in 16.95 s.
This is 406 distinct passing cases after one retry, not a clean first run.
The existing package-input TODO records the observed recurrence; no cause is
inferred from the input symptom and no unrelated workaround was added.

Publication uses the existing transactional CMake path. Destination SHA-256
matches the tested candidate on each width:

- x86: `5716983b327d39ddde2fa6ebfc57434d8f2a659790bb495af6fbe4827acb66aa`;
  embedded build timestamp `Dec 10 2026 21:39:40`.
- x64: `0e8f81c04baf8fb55a4c3c63484aebbcc748f6f4c5121e7aee81e72663fad203`;
  embedded build timestamp `Dec 10 2026 21:36:59`.
- Owner INI unchanged: `403b1e1b8b728fb83f2bbf18ff08cbf5696f20a87f580d75caad482905ffd8aa`.

Actual changed-path review confirms production +9/-2 and test +14/-0. The only
production owner remains the existing driver; shared eight trees, mirror source,
snapshot schema, device clocks and media are unchanged. No additional defect
is found in the admitted change. Actual guest startup acceleration has not been
measured; the earlier local microbenchmark is the only performance percentage.
User VM is preserved; no diagnostic VM is left holding media. Owned scratch is
removed after promotion of these results; the unrelated Win98 investigation
directory remains explicitly preserved. S18 awaits owner acceptance, T100 open.
