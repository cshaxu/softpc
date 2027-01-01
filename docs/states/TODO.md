# Long-Term Review Ledger

- [ ] TODO(High) Win3.1 IRQ0 nesting can overwrite guest memory. Retain current timing pending a design preserving catch-up counts and safe delivery under existing PIC debt. Capture divide and USER cases if reproduced. See [P6](../history/M9-T107-S32-restart-pressure.md#s32-p6-guest-fault-investigation) and [P8 counterexample](../history/M9-T107-S32-restart-pressure.md#s32-p8-focused-pacing-verification).

- [ ] TODO(Low) S28. When Linux execution is admitted, verify Storage writer exclusion against direct and overlay leases before any truncation. Windows probes cannot establish native Linux behavior.

- [ ] TODO(Medium) Investigate package_smoke stage 1 console attachment on the next isolated desktop reliability pass. Two S53 attempts timed out with error 6 and a live child. Capture host and driver timing before changing the five-second limit.
