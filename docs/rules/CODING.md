# Coding Rules

Apply the shared [coding-governance skill](https://github.com/cshaxu/skills/blob/main/coding-governance/SKILL.md).
The concrete SoftPC source layout is [Source Layout](../design/CODING.md).

## Contract regularity

Use a stable owner prefix and the same vocabulary for equivalent operations
across declarations, definitions, providers, callers and fixtures. Keep
matching duties at corresponding paths. For project APIs put the receiver
first, inputs next and output parameters last. Name outputs `out_<role>`.
Keep registered callbacks next to their context, callback first. Invocation
passes context first. Distinguish owned creation/destruction, shared
retain/release and borrowed access. State whether failure consumes ownership.
Use void for infallible updates, predicates for truth, a result enum for
multiple normal outcomes and status for reportable failures. Preserve
external ABI and mirror constraints. Document any other exception by
semantic need. Avoid alternative spellings and compatibility wrappers.

Enforce mechanically decidable conventions with positive and negative
cases at the owning boundary. Review semantic equivalence and necessary
asymmetry against real callers and failure behavior.

## Direct project includes

Use the [ownership map](../design/ARCHITECTURE.md#include-ownership).
For every direct include, resolve the actual file with the compiling
target's quote and include search order. Check each supported resolution,
including short names, relative paths, qualified paths and macro expansions.
Normalize separators, dot segments and case according to the target filesystem.
Angle brackets alone do not identify an SDK or third-party file. Classify
those by origin. XP mirror sources, their generated code and corresponding
templates follow the mirror rules below. Keep edges to the mirror under its
port ABI. Tests of the mirror still obey these rules for all other owners.

Across owners, every project header must end in `_interface.h`. Apply this
to each edge, including those originating in an interface header. Require
both an allowed dependency direction and an authorized consumer of the
specific interface. A support contract may have narrower consumers than
its component. Never include another owner's implementation file. No
reverse dependencies, private umbrella headers, forwarding shims,
permanent aliases or copied implementations.

Keep private headers inside their owner. Same-owner white-box unit tests
may exercise private code. External unit tests, integration tests and
shared fixtures have no such privilege. A test-only contract cannot be
consumed by production. Keep white-box probes with the implementation
and verify externally observable behavior through the authorized interface.

Rename an existing pure contract in place. For mixed files expose only
the required declarations, leaving implementation details private.
Update consumers, build inputs, manifests and checks together. Exercise
permitted use, private and implementation imports, and a wrong-direction
interface in boundary tests.

## Unit test correspondence

Apply [test ownership](ARCHITECTURE.md#test-ownership) to every unit,
including white-box probes, and check these eight properties.

1. Place each unit with its exact source owner. Match component, subcomponent
   and platform in the test path, registration and build target. One source
   file may have several cases and a case may cover several files of one owner.
2. Inherit only the owner's authorized production dependencies. Extra access
   is limited to its own private implementation and explicitly authorized
   test support. Resolve actual include paths and build inputs.
3. Assert the owner's behavior, contracts, state transitions, errors and
   boundaries. Setup may check prerequisites. Move independent checks of
   provider internals to that provider even when its interface is visible.
4. Win32 and Linux units exercise their respective native bindings only.
   Keep common policy tests at the parent. Portable tests must not use
   native SDK types, platform headers, implementations or calls, including
   through transitive headers. Exercise OS-backed behavior through neutral
   contracts. Keep native observations and fault injection with the provider.
5. Fixtures, doubles, helper libraries and generated drivers obey the same
   boundaries. An authorized fixture exposes a narrow test contract.
   It cannot grant access to private state or carry another owner's assertions.
6. Compile and link only what the case needs. Inspect direct and transitive
   sources, object libraries, link interfaces and options. Sharing an
   executable does not expand a case's permissions.
7. Classify a unit by the production contract it asserts. An assembly
   unit may exercise real inward components under that owner's permissions.
   Keep provider-specific checks with each provider. Shared packages register
   only units, including their self-checks. Never open a real desktop window
   (even hidden), interactive console or audio/MIDI endpoint in a unit.
   Use controlled substitutes. Keep real-host drivers and end-to-end tests
   in repository integration with the applicable resource labels and locks.
8. When behavior moves, review and move its white-box cases, assertions,
   fault injection, fixtures, targets, registrations and gates in the
   same change. Preserve independent failures and observable caller tests.
   Follow the [migration review](EXECUTION.md#test-ownership-review).

## XP mirror

Keep original SoftPC source formatting and behavior intact. New standalone
code is C17 and belongs outside `src/dll-softpc/softpc.new/`. A narrow source-level
portability adjustment may be made directly at its affected point only for a
mechanical compiler, declaration, calling-ABI, or pointer-representation
correction. Record the reason, current target evidence and
disposition in the mirror ledger. Keep change rationale out of mirror
sources and adaptation templates. Preserve upstream comments and accurate
interface contracts. Verify semantics directly without matching annotations.
A portability correction must not change guest or machine
behavior or add host policy, lifecycle, ownership, capability, or state;
those larger functional differences belong in external host compatibility
code. Build-time source transformation and generated C/H build inputs are not
permitted for such portability corrections.

## Selected mirror conditional branches

For every retained `src/dll-softpc/softpc.new/` source subset, preserve the
original conditional-compilation structure, including the applicable `#if`,
`#ifdef`, `#ifndef`, `#elif`, `#else`, and `#endif` directives. Restore any
such structure previously removed from a retained file when reconciling that
subset with its pinned original. Preserve selected bodies and necessary local
repairs; do not convert a supported or shared branch into a failure.

When a branch body is deliberately excluded from the retained subset, replace
its excluded body with a single `#error` directive that identifies the
unsupported mirror configuration. Do not use an explanatory comment as the
replacement; existing comment-only exclusion placeholders must be converted
to `#error`. Process conditions from the outside inward: when an entire
branch body is excluded, its single `#error` replaces that entire body,
including any nested conditional directives. Preserve the excluded branch's
own condition and its surrounding and sibling conditional structure; do not
recreate inner conditions whose enclosing body has already been excluded.
Retain or restore original `#line` directives needed for correct diagnostics
and source locations; where exclusion shifts retained code, use correctly
verified line-control directives at the applicable boundary. `#line` is line
control, not a substitute for `#error` or an explanatory placeholder.

Apply this rule recursively, branch by branch, using the actual supported
compile configurations. If an outer branch is selected in any supported
configuration, retain its selected code and restore the original nested
conditional framework in the retained subset; audit each inner branch in turn. If an inner branch is selected, continue the
same inspection inside it. At the first branch proven excluded from every
supported configuration, stop descending: replace that entire branch body
with exactly one `#error`, removing all nested directives and code inside it.
A selected sibling such as `#else` remains a separate branch; its original
nested conditions must still be retained and audited. Do not replace an
outer selected body merely because one of its inner branches is excluded.
Keep any necessary `#line` at the appropriate boundary for retained code,
without leaving extra content or nested structure in the excluded body.
This rule concerns excluded branch bodies, not ordinary original comments,
include guards, runtime diagnostics, or whole files excluded from the project.

If the condition is selected in a supported build but particular original
content is intentionally outside the needed source subset, retain the original
condition, omit or comment out that content, and record a specific mirror
exception explaining why. A brief in-source explanation may identify the
omission. Do not insert `#error` on that selected path: exclusion of content
from the subset is not evidence that its enclosing condition is false.

A branch proven unreachable in every supported production and test
configuration because a single condition is false or because at least one
required conjunct is false must be excluded the same way, even when its body
contains previously registered local patches. Remove those excluded patches
and their individual patch registrations; keep registrations for any selected
patches still present. Do not treat an unknown condition or one false operand
of an OR expression as proof that the complete branch is unreachable.

Classify each exclusion against the pinned original, all supported production
and test configurations and the local patch ledger before changing it. Keep
raw original, selected-subset and local differences separately auditable;
record restored directives in provenance and retain each `#error` as a visible
local difference rather than concealing it in the subset baseline. Validate that
supported x86 paths for SPC386 and SPC486 still compile and retain their behavior, and that
deliberately enabling an excluded configuration fails at its `#error`. Verify relevant diagnostic
file/line mappings when line-control directives are restored or added. Do not
generate transformed source as a build input.

No frontend may take a lock around a call into SoftPC and then paint or wait on
the Windows message queue. No host callback may create a second device-state
owner. New code names its ownership path (`softpc_host_*`, `softpc_vm_*`, or
`softpc_frontend_*`).

Structural relocation uses `git mv`; formatting-only and behavioral changes
remain distinguishable in review. Tests preserve their declared unit or
integration input boundary.

## XP production reachability

Apply the same standard to physical mirror bodies and adaptation templates.
Use pinned XP as the default implementation. Judge results against the
emulated hardware and supported product contracts. Record the applicable
grounds and evidence for each site or linked group in the ledger.

- L1 — Build and ABI. Show the active compiler, type, calling convention
  or host binding requirement on the affected targets.
- L2 — Product contract. Identify the supported capability, its production
  consumer and the internal state or execution point it genuinely needs.
- L3 — Hardware correctness. Demonstrate a reachable input, an independent
  expected result and an XP counterexample. A guest crash is unnecessary.
- L4 — Guest defect. Trace the reproduced failure to its cause and compare
  the original and corrected behavior under matching conditions.
- L5 — Performance or stability. Require a meaningful, repeatable benefit
  on real guest workloads. Record samples, variation and correctness
  controls. A microbenchmark or a lower theoretical risk alone cannot qualify.

Trace callers through dispatch tables and nested calls on each supported
profile. Registration, linkage of a body and a direct test alone do not
establish use. Restore unused code to pinned XP even when direct invocation
has a known defect. Record the defect and revalidate before admitting a
new caller. Keep independent expected results at the production boundary.
Never discard reachable coverage to justify restoration.

Review necessity and minimality separately. Historical approval, passing
tests, implementation-specific assertions and speculative defenses do not
justify a change by themselves. Check upstream producers and downstream
consumers before interpreting a failed reversion. Prefer existing host
bindings, Compat or caller fixes where they own the behavior. Preserve XP
structure and restore redundant edits, including incidental text, without
reviving inaccurate contracts. Avoid guest-specific workarounds, duplicate
paths and moving code merely to improve counts. Minimize effective XP sites
first, then added plus deleted lines. These grounds do not expand the
authorized mirror boundary or replace task admission.

## Test registration and qualification checks

The test entry defaults to full. Small selects every in-scope unit and all repository checks.
Full adds every in-scope integration. Delivery accepts only small and full.
Targeted checks do not replace either suite.
Use a single layer order for target and test selection. Require a unique owner
for component cases and preserve scope across delivery phases. Reject any
attempt to exclude a changed inner owner or request an out-of-scope case.

Register each case with a unique owner-qualified name, one execution
class (`unit`, `integration` or `checks`) and its real resource needs.
Limit builds and test scheduling to four concurrent jobs globally. Run
desktop cases on private Windows desktops without switching the user's
input desktop. Preserve resource locks, both CPU profiles and native labels. Derive selection from CTest registration and compare actual
passing identities, never a fixed total. Test scope changes with positive
and negative controls for omitted, skipped and misclassified cases.

Select matching Kitware CMake and CTest 4.4.1 before configuration, including
child invocations. Resolve tools for the selected stage, bind helpers to
the candidate and verify the pinned supervisor digest. Exercise publication
failures only in isolated fixtures. Propagate nonzero status and retain
failure context under the run directory until evidence is recorded.
