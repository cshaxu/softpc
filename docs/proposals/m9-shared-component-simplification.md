# Shared component simplification

Review each component with its own tests, in the order below. Reduce
cyclomatic complexity, redundant checks, duplicated special cases and
competing control paths. Keep one owner for setup, transitions and cleanup.
Require a common release point for shared resources where practical.
Retain useful guard returns and real differences in device or platform behavior.

## Coverage and sequence

Freeze tracked paths at 39dd22cd with `git ls-files src/<name> test/<name>`.
Counts show all files with C source and headers in parentheses.

| Step | Component | src | test | Priority |
| --- | --- | ---: | ---: | --- |
| S1 | lib | 123 (109) | 78 (71) | Console output locking, mouse button handling, PCM control and lifetime tests. |
| S2 | emulator | 28 (19) | 23 (19) | Session invariants, completion routing, executor notification and teardown. |
| S3 | x86-debug | 15 (10) | 9 (6) | Fix false success on zero bytes in assembler tests first. Separate register descriptions from editing. Evaluate mnemonic dispatch and address parsing. |
| S4 | x86-ibmpc | 13 (8) | 7 (4) | Hotkey ownership, key sequences, command routing and fixture checks. |

For each path record changed, retained with a reason, or supporting
material checked for dependencies. Track additions, moves and removals.
Audit C and headers in directory order. Check scripts, documentation,
build declarations and manifests for boundary and packaging effects.
Report per-function and aggregate CCN, peak, line deltas, file changes,
coupling and the retained receiver of each path. Count one per function
plus if, for, while, case, conditional operator and short-circuit operators.
Distinguish fixed mappings from duplicated behavior. Do not hide branches
in macros or split functions solely to lower peaks.

## Dependency review

Apply the [inward dependency rules](../rules/ARCHITECTURE.md) to both
trees. Lib has no outer dependency. Emulator may consume Lib. x86-debug
may use Emulator and Lib. x86-ibmpc may additionally consume x86-debug.
Keep each target's narrower existing boundaries. Inspect includes, calls,
link targets, test fixtures and configuration. No direct outward calls,
outer types in inner contracts or dependency cycles. Outer composition
supplies implementations of inner-owned contracts. Preserve manifest
checks and negative dependency tests. NXVM stays read-only.

## Acceptance

Prove equivalent behavior with focused regressions and failure cases,
including state ordering and resource ownership. For register editing,
preserve low-word writes, segment updates and flags. For mnemonic
dispatch compare every spelling, alias, operand parameter and invalid
input against the existing behavior. Use typed handlers without casts.
Finish each step after all paths have dispositions, the applicable
shared gates and full product regression pass, and changes are reviewed.
