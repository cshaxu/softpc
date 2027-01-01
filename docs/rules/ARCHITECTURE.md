# Architecture Rules

Apply the shared [architecture-governance skill](https://github.com/cshaxu/skills/blob/main/architecture-governance/SKILL.md).
The concrete SoftPC ownership map is [System Architecture](../design/ARCHITECTURE.md).

- The recovered SoftPC machine has one owner: the pristine core. CPU, C-VID,
  controllers, BIOS, ROM, BOP semantics, guest RAM, and device state do not
  acquire a second implementation in host or frontend code.
- The standalone host owns only host capabilities: execution orchestration,
  timer delivery, media I/O, input collection, renderer surfaces, audio, and
  process/window integration.
- The runtime has exactly one executor that may mutate SoftPC state. Frontends
  communicate through bounded copied commands/input and consume complete frames.
- Complete presentation frames may cross threads by explicit ownership transfer
  of pointers to bounded, reusable storage. Only the producer writes its owned
  frame; pending, processing and displayed frames are immutable until returned.
  Replacement, failure, retirement and shutdown must return ownership exactly
  once before reuse or final release. Frame exchange must not wait for rendering
  or require steady-state per-frame allocation/free; brief transfer synchronization
  is permitted. Frame formats belong to their consuming KVM components, never
  to an outer machine implementation; transport does not interpret their content.
- Other public cross-module interfaces retain opaque handles and copied values.
  Dedicated presentation storage is not a pointer into live CPU, RAM, controller,
  private renderer or executor state; none of those internals may escape.
- Component-owned code, tests, CMake/configuration and component documentation
  follow a directed graph. The common chain is Lib, KVM, Emulator in
  provider-first order. Above Emulator, x86-debug and IBMPC Product form
  the PC branch. Applications select the required public contracts. Repository-root
  assembly and architecture documentation may describe multiple tiers; they
  are not component-owned dependency declarations.
- A compatibility adapter replaces an original host boundary; it must not
  reinterpret a device protocol, BIOS service, BOP selector, or guest media.
- Transitional adapters state their owner, scope, removal condition, and a
  verification that prevents a second production route.
- Source provenance and research material follow the
  [Source And Research Policy](../etc/operations/policy/source-research-policy.md).
  No external source, binary, firmware, or license conclusion crosses into
  product scope without its separately admitted review boundary.

## Host and backend

The executable owns shared A services and configuration parsing. The backend
owns machine-specific settings and firmware. Only the versioned backend ABI
and declared host services cross this image boundary. Neither image links
the other image's private implementations. Publish and recover the pair together.

## Shared packages

All six source/test pairs use the owner path as the C identifier prefix.
Replace separators with underscores. Test-owned names append test before
the role. Macros and enumerators use uppercase. Local native helpers include
the platform, while implementations and test doubles of an existing binding
keep its declared name. Preserve main, required system names and the published nxvm backend ABI. Only
production C and header symbols under src/lib/types/ and src/x86-debug/
retain historical spelling. Neither exception applies to tests or builds.

CMake functions and macros use the package prefix and test marker for test
helpers. Use lower-case hyphenated targets with the owning package first.
Keep the full component path, including the product in x86-debug-product-linear.
Use package-verify and shared-package-tests for checks and aggregates.
Build a smoke target as package-test-path, turning path separators and
underscores into hyphens. Its CTest identity remains package.path with the
original relative path and underscores, minus the smoke suffix. Script checks
use package.check. Require the final configured graph and negative probes
to agree with these names.

Six public packages form twelve directories under src and test.
Class A comprises lib, kvm, emulator and exe-nxvm. Class B comprises
x86-debug and ibmpc-product. The Windows host owns the launch ABI and
native loader. Keep native host concerns out of the portable packages.
Class A must build and test independently of B and of product backends.
Mirror the following permissions
in production, tests, build targets, support fixtures and verification.
These are upper bounds. Each direct edge still requires specific authorization.

| Consumer | Permitted providers outside the package |
| --- | --- |
| Lib | None |
| KVM | Lib |
| Emulator | Lib, KVM |
| exe-nxvm | Lib, KVM, Emulator |
| x86-debug | Lib, KVM, Emulator |
| IBMPC Product | Lib, KVM, Emulator, x86-debug |
| SoftPC application | Explicitly selected public contracts from the six packages |

Lib INI depends only on Types and parses caller-owned text. Lib Storage
owns medium mode conversion. Emulator Snapshot connects Machine state
streams and Storage files as a separately selectable target. Machine must
remain independent of Snapshot. Products own configuration schemas, mode
restrictions, snapshot formats, commands and lifecycle policies. Optional PC floppy commands
consume Storage directly. Keep all package imports independent of peer trees.

Pair each shared source root with its own test root. The same inward-only
order applies to headers, targets, fixtures, manifests, scripts and checks.
Require explicit direct dependencies within and across packages. Reject
unknown owners, reverse edges and cycles. Outer assembly owns joint tests.
Generic input values belong to Lib Types and decoding belongs to Lib Base.
Console, Storage and Audio are independent services. Console Broker may use
Console. KVM Types depends only on Lib Types. KVM Base uses the contracts,
Window and Console are independent leaves, and KVM Session composes them.
Emulator Machine may use only Types within KVM. Separate the product session
policy from KVM lifecycle. Verify independence against the actual build graph.

## Construction contracts

1. Each component defines its public interface and construction options at
   the boundary it owns.
2. An authorized outer consumer embeds the inner component's public options
   directly when composing a larger contract. All dependency rules still apply.
3. Each layer adds only the fields required for its own responsibilities.
4. Do not redeclare equivalent fields or translate them one by one across
   layers. Keep genuine changes of meaning, units or representation at the
   boundary that interprets the input.
5. Keep component-specific contracts with their owner. Do not move them to
   a general Types package merely to share them.
6. Construction values may pass through several layers. Each mutable runtime
   value has one authoritative owner. Observe it through the owner's public
   contract and respect the lifetime of borrowed data.
7. Let nesting reflect component composition. Preserve meaningful nesting
   during simplification and reject wrappers that add no responsibility.

## Peer ownership

Place equivalent responsibilities at the same layer in each provider.
Use the same private contract and select the implementation at build time.
Implement direct platform operations at their provider. Share validation,
conversion and result policy once when common semantics require it.
Keep logical state separate from native resources and application policy.
Check that opposing lifecycle operations have an owner on every exit,
including failed construction. Explain real differences in capabilities.
Avoid empty files, forwarding layers and copied implementations for symmetry.

## Test ownership

Each unit test has one production owner at the same component,
subcomponent and platform depth. Use the [ownership map](../design/ARCHITECTURE.md#include-ownership)
for both access and behavior. A package, executable or source directory
alone grants no testing rights. Treat a native provider as a separate
boundary even where a historical host binding has no platform directory.

The assembly that coordinates providers owns the unit for that coordination.
An outer unit can exercise real inward dependencies while testing its own
result. Shared test packages have no integration tier. The importing
repository owns real-host qualification and product workflows. A provider
may expose an authorized observation fixture to such a driver without
granting it access to private implementation.
Follow the [unit test rules](CODING.md#unit-test-correspondence) for
fixtures, build inputs and assertion placement.

### Layered regression responsibility

All tests and gates across the repository must verify code in place.
Never copy production or test sources, headers, scripts, build definitions
or templates to qualify them. Use original paths and separate build outputs.
For destructive probes use synthetic inputs or in-memory cases. Do not
modify the originals. Keep runtime data and release artifacts separate
from source inputs.

Keep compile and link dependencies as narrow as actual use permits.
Do not cause unchanged inner owners to rebuild on outer edits. Avoid
revalidating an identical contract, publishing unchanged test executables
or adding per-run scans for performance accounting. New tests identify
the distinct owner behavior they cover.

Use four stages for qualification. Finish setup before starting cases.
Independent checks and L0 may overlap the local queue under one global
four-slot limit. Admit every selected L1 case before starting L2.
A failure in any class blocks delivery. Report each class separately.

| Stage | Responsibility |
| --- | --- |
| Test foundation | Set up only the local environment needed by the selected tests. Self-check prerequisites only where necessary. Never repeat work already verified during this invocation. |
| L0 | Independent unit tests of public Class A and B packages, with their own gates. Preserve inward selection down to each platform provider. |
| L1 | Unit tests of nonpublic components. Exercise their own behavior, wiring and failure handling without duplicating public contract tests. |
| L2 | Product integrations including the host with a loaded backend, real resources and representative user workflows. |

Keep repository gates distinct from unit counts. Run them once when
qualifying local units. An independent L0 run needs no SoftPC setup.
See [execution scopes](../design/CODING.md#qualification).

- The innermost owner of a contract must directly test its normal behavior,
  boundaries, failures and state transitions. Test a coordination rule at
  the first assembly that owns it. Do not make providers test their callers.
- Moving outward, focus on wiring, observable results and representative
  user workflows. Retain a small safety net for real interactions. Keep
  an outer negative case when it proves a distinct outer obligation, such
  as failure propagation, recovery, cleanup or a native host interaction.
  Do not replay a provider's input matrix through every caller.
- When an outer test exposes a missed inner defect, treat it as a coverage
  gap at the responsible owner. Add or extend the smallest regression there
  and demonstrate that it catches the defect. If only a real environment
  can trigger it, document that constraint, test the controllable contract
  inward and retain the essential outer reproduction. A defect in wiring
  belongs to the assembly that performed the wiring.
- Before removing an outer case, identify where each independent assertion
  is covered and preserve any distinct end-to-end result. A passing outer
  suite cannot substitute for missing owner coverage.

## Qualification ownership

Repository tooling owns the [entry points](../design/CODING.md#qualification).
`tools/build.cmd` produces release targets only. `tools/test.cmd` builds
unit and integration programs within the selected scope and the candidate.
Reuse inner products through the normal dependency graph. The App supplies
the build timestamp as data. Shared layers must never recompile to refresh
an outer product banner.
It exercises the selected suite against the build tree without touching
installed products. Only `tools/delivery.cmd` coordinates the shared build,
publication transactions, verification and explicit Git handoff. Keep test supervision and Git out of the product build. Use the
same presets, target locations, test registrations and publisher across
entry points. No component depends on delivery tooling.
