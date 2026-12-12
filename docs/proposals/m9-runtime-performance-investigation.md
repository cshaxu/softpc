# Remaining runtime performance investigation

On admission, measure two outstanding questions on the current x86 release.

1. How much CPU time do mouse-triggered refresh and presentation consume?
   Check input responsiveness and software cursor correctness alongside cost.
2. How much snapshot time goes to base-media hashing, overlay reads and
   validation? Preserve verification and restore semantics.

Establish repeatable workloads and compare each change with the same
baseline. Keep only measured improvements. Record a no-change outcome
where the evidence does not justify a production change.

## Completed work

T100 already covered [frame conversion and executor reads](../etc/evidence/softpc/m9-t100-s16-runtime-simplification.md),
[snapshot observation](../history/M9-T100-S18-snapshot-observation.md)
and [Win95 256-colour C-VID storage](../history/M9-T100-S20-cvid-local-storage.md).
The [historical measurements](../history/M9-T100-runtime-performance-evidence.md#measured-stack-array-candidate)
apply to the sampled workload. The three sinit units followed in da2cf240.
