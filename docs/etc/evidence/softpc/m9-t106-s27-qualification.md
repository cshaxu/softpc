# T106 S27 qualification efficiency

## P1 baseline and accounting

Start from 2a9a5b39. Count each root x86 test once by name and execution
class. Record configuration, all-target build, background, native and
publication separately. Use the [qualification recipe](../../../design/CODING.md#qualification).
Keep product flags, both guest CPU profiles, timeouts, desktop resources
and assertions intact. No timing observation licenses skipping a case.

For a cold compiler run copy tracked build inputs into an isolated
tree, use the plain Ninja Release and tests presets, eight jobs and no
compiler launcher. The first fixture omitted the XP manifest and the
ROM gate stopped it. A fresh copy with the pinned manifest configured
in 13.200 s and built in 289.372 s. This measures an empty object tree,
not a flushed OS file cache. Do not reset the persistent trees.

The first warm pass with WinLibs CMake 4.3.3 took 4.211 s to configure
and 12.378 s to rebuild. Background took 337.25 s with 212/216 passes.
Both x86 corpus negatives timed out at 30 s and the Lib test-boundary
and test Types boundary selftests at 60 s. Native tests did not start.
Parallel investigations overlapped this diagnostic pass. Even three
version queries took 0.584/0.489/0.470 s against 0.142/0.123/0.127 s
with Kitware 4.4.1. Process startup is material. These observations
cannot establish a product or verifier regression.

Use Kitware 4.4.1 for both reference and final comparisons, in the
job environment only. Keep compiler, launcher and preset fixed.
Changing CMake invalidates Ninja command lines even on cache hits.
Exclude this transition from steady-state incremental build savings.

The transition build took 6.485 + 153.784 s. The subsequent unchanged
configuration and 11-step rebuild took 3.554 + 11.986 s. The inventory
contains 189 unit, 16 integration and 19 checks. All 216 background
cases ran in 110.43 s. The four earlier timeouts passed, but the
Win3.1 full-screen EXIT roundtrip stopped at stage 8 with a text prompt
after 39.11 s. The unchanged isolated retry passed in 44.61 s, and
8/8 native tests passed in 16.79 s. The earlier 4.3.3 run also passed
this guest case. Cause unproven. Keep the original assertions and
compare stages individually, without counting a failed run as a win.
