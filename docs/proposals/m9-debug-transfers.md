# Debugger transfer performance

Profile XD and XC first, then XM and XF. Compare executor round trips, failure ordering, overlap, device effects and cancellation. Prefer one bounded contract.

Keep byte order and successful writes before faults. Preserve whole-range
preflight for ordinary memory operations. Measure transport counts and
latency on the same paused executor before and after.
