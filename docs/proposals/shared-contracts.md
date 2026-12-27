# Shared component contracts and redundant work

Next candidate after the active restart investigation. No unfreeze or
implementation until owner admission. Scope is src/test for Lib, KVM,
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
