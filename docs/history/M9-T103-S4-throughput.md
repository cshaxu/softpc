# M9 T103 S4 guest execution throughput

The owner closed S4 through da88565e and kept T103 open. The
[measurements](../etc/evidence/softpc/m9-t103-s4-throughput.md) cover
P1 through P6. P1 established the baseline. P2 kept the executor as
sole event consumer and skipped empty exchanges. P4 superseded P3
by keeping the debug binding private and using scoped link-time
optimization. P5 rejected the masked interrupt shortcut. P6 found
cross-page gains without a consistent general speedup. Both retained
regression tests and left CPU dispatch and translation unchanged.

`git diff --numstat 79878b49 da88565e -- CMakeLists.txt src test`
counts platform.c (+1/-0), machine/debug.c (+1/-2), CMakeLists.txt
(+9/-1) and cpu_profile_smoke.c (+71/-10). Production C is net zero,
build configuration +8 and tests +61. No XP mirror changes.

Closure reuses P6 full cached x86 qualification and both matching
publications as directed by the owner. All 184 units, 15 integrations
and 17 checks passed. Closure changed documentation only.
