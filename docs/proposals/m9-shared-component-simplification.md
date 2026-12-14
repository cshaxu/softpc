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
| S3 | lib (internal layering) | 123 (109) | 78 (71) | Recheck internal dependencies after S1 and correct violations in production and tests. |
| S4 | x86-debug | 15 (10) | 9 (6) | Fix false success on zero bytes in assembler tests first. Separate register descriptions from editing. Evaluate mnemonic dispatch and address parsing. |
| S5 | x86-ibmpc | 13 (8) | 7 (4) | Hotkey ownership, key sequences, command routing and fixture checks. |

S3 revisits the S1 paths against the delivered Lib implementation. Count
them once in the 296 unique paths across the four components. S1 stays
closed. S2, S4 and S5 each own their component's internal dependency
review and repairs in both source and tests. Recheck any paths already
reviewed under the earlier scope, including the first S2 batch.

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

## Responsibility across layers

Across all five steps, review dependencies both between components and within
each component, including its tests. Before removing duplication, identify
which layer owns each contract and which layer supplies policy. Trace
includes, types, calls, callbacks and link dependencies against that
ownership. Directory names and runtime call direction alone do not
establish layer order. Keep dependencies inward at every level. When an
inner layer needs an outer service, the outer layer implements an
inner-owned contract. Check for reverse dependencies and cycles after edits.

Give each responsibility one owner. When layers duplicate logic, keep
the inner layer's implementation of its own contract.
Remove a caller's repeated check, conversion or processing only after
verifying that the contract guarantees the same result on that path.
Keep caller-specific limits and policy in the caller. Do not move them
into an inner layer to reduce duplication.

For example, a successful file length query guarantees a nonnegative
length. The caller still enforces its own maximum size.

## S3 Lib internal layering

Map the layers within each Lib component and its fixtures. Use the
following findings as starting points and sweep for similar cases.

- Break the include cycle between `types/types_interface.h` and
  `types/atomic.h`. Verify direct and transitive consumers, including
  standalone header use.
- Trace both directions between `kvm-console/console.c` and
  `kvm-console/win32/component.c`. Separate portable worker decisions
  from platform operations where needed. Preserve frame ownership,
  event detachment and shutdown order. Distinguish callbacks through
  inner-owned contracts from dependencies on outer implementations.
- Review the two KVM keyboard lifetime tests that include
  `kvm-base/input.c` and the shutdown failure test that includes
  `kvm-base/mailbox.c`. Remove unnecessary access to private code while
  preserving fault injection and end-to-end coverage.
- Check whether Storage Medium's direct use of
  `storage_file_platform_open` bypasses File policy. Document the owning
  contract if it is valid. Avoid a forwarding wrapper with no responsibility.
- Extend dependency checks to detect internal header cycles with a
  failing fixture and a valid acyclic control. Keep existing component
  checks and verify the result against the actual source graph.

## Acceptance

Before closing each of S2 through S5, record the internal dependency
directions, corrected violations and reasons for retained dependencies.
Verify that no reverse dependency or cycle remains in the reviewed layers.

Prove equivalent behavior with focused regressions and failure cases,
including state ordering and resource ownership. For register editing,
preserve low-word writes, segment updates and flags. For mnemonic
dispatch compare every spelling, alias, operand parameter and invalid
input against the existing behavior. Use typed handlers without casts.
Finish each step after all paths have dispositions, the applicable
shared gates and full product regression pass, and changes are reviewed.

## S6 Shared Lib unit coverage

The owner reopened T104 after the original five steps. Compare the
independent NTVDM64 cases at 75b18dc47 with SoftPC dae0d50a. Cover right
Control, tall text, wide graphics, allocation failure and reuse, and
invalid Window options in existing units. Inspect fixed-width type
enforcement separately. Defer synchronous freeze and its tests.

P2 enforces scalar.h as the sole owner of raw fixed-width, least, fast,
pointer-width and maximum-width integer type names in shared C sources,
headers and tests. Reuse the production and test boundary scans. Verify
pointer conversions and both accepted and rejected spellings.

The owner admitted the remaining boundary checks in three deliveries.
P3 checks literal includes, path spelling, private implementation access
and compiled fixtures. P4 checks test links across command spellings and
outer targets. P5 checks size and external vocabulary. Preserve legitimate
white-box coverage and exercise each rule with positive and negative cases.

## S7 Asynchronous Window acknowledgement

Place an explicit acknowledgement in the ordinary Window control FIFO.
Check preceding controls and pending frame consumption before delivery
through the existing event sink. Leave serialization, waiting and timeout
policy with the caller. Verify failure and retirement without peer changes.
