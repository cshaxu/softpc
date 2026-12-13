# Runtime performance and architecture optimization

The owner expanded the queued investigation to include architecture as
an independent objective. [Current](../states/CURRENT.md) identifies the
one active step. Preserve the x86 release and both guest CPU profiles.

## Questions and acceptance

Follow an operation from its producer to its final consumer. Identify who
may change state, which thread owns each buffer, what triggers work, and
where a value is converted or copied. Check both normal operation and
shutdown, cancellation or failure. Map each proposed simplification to
the call sites and tests that would replace or retain the current behavior.

A performance change needs a repeatable improvement against the same
workload, including the cost it moves to other threads. An architecture
change can stand on its own if it removes a demonstrated duplicate owner,
unnecessary handoff, representation or dependency and preserves behavior
without a reproducible slowdown. Show the old and new paths, measured
variance, and a before/after count appropriate to the change. Record a
no-change result when evidence is inconclusive. Moving code between
layers or reducing line count alone does not establish either benefit.

## Proposed sequence

| Step | Investigation | Evidence |
| --- | --- | --- |
| S1 | Map the executor, input, presentation and snapshot paths. Establish repeatable baselines and prioritize candidates. | Trace concrete producers, consumers and ownership. Record workload, CPU profile, sample variation and observable correctness. |
| S2 | Follow mouse input through refresh and cursor composition. | Compare idle and repeatable movement. Measure CPU time, refresh count and input latency. Verify cursor position and responsiveness. |
| S3 | Follow frame preparation, exchange, conversion and display. | Count bytes copied and frames produced, replaced and presented. Verify pixels, frame lifetime and shutdown. |
| S4 | Separate snapshot capture, media hashing, overlay reads, validation and restore. | Time stages and count bytes read. Preserve media identity checks, rollback and restored guest state. |
| S5 | Recheck selected changes together and review component boundaries. | Repeat the baseline, reconcile retained paths and regressions, and run full qualification. |

The initial paths come from the queued questions. Record cross-cutting
findings in S1 before choosing implementation order. Preserve one machine
executor and the existing public component contracts during measurement.
Do not assume a process split, a new frame format or a snapshot migration.
Use the [architecture map](../design/ARCHITECTURE.md) and the
[T102 audit](../history/M9-T102-completion-audit.md) to distinguish a
genuine runtime cost from a necessary device or ownership boundary.

## Completed work

T100 already covered [frame conversion and executor reads](../etc/evidence/softpc/m9-t100-s16-runtime-simplification.md),
[snapshot observation](../history/M9-T100-S18-snapshot-observation.md)
and [Win95 256-colour C-VID storage](../history/M9-T100-S20-cvid-local-storage.md).
The [historical measurements](../history/M9-T100-runtime-performance-evidence.md#measured-stack-array-candidate)
apply to the sampled workload. The three sinit units followed in da2cf240.
