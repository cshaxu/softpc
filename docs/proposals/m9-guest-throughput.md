# Optimize measured guest bottlenecks

Use the preceding profiles to select only repeatable gains. Require paired controls, both CPU profiles and unchanged observable behavior.

Use [the guest profiles](../etc/evidence/softpc/m9-t106-s22-guest-profile.md).
Evaluate in order, allowing parallel preparation. Each item ends with
measured acceptance and tests or evidence of rejection. No speculative
production edits. The coordinator reviews the actual changes and timing.

1. Physical DWORD loads and stores, including wrapping and device boundaries.
2. Operand addressing and translation with precise segment and page checks.
3. Instruction fetch and saved EIP with exact fault and interrupt boundaries.
4. Floating-point environment costs with unchanged flags and rounding.
5. SHA-256 load cost retaining full medium verification.

Run full qualification on the final candidate. Preserve the two original
media and snapshots. No new public API or shared component changes
outside the approved digest experiment.
