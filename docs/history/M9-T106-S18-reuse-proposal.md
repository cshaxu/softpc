# Reduce repeated work at the owning layer

Process the [S17 candidates](../etc/evidence/softpc/m9-t106-s17-reuse.md) in order as one release.

1. Check visible RGB high bits by reduction while preserving stride and shape checks.
2. Avoid backing reads on complete new overlay pages for both writes and fills.
3. Transfer PCM FIFO samples in contiguous spans, preserving worker ownership.
4. Reuse a stable graphics notice across frames with correct invalidation.

For each record baseline and candidate timings or operation counts, a
correctness oracle and affected contracts. Preserve dynamic callbacks,
restart, partial transfers and failures. Check both suites against the
full CTest inventory, publish the same x86 candidate twice and review
the actual changes.
