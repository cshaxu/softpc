# Execution Rules

Apply the shared [execution-governance skill](https://github.com/cshaxu/skills/blob/main/execution-governance/SKILL.md).
This document is the SoftPC execution authority.

## Lifecycle And Authority

Only the owner admits, reorders, suspends, or closes implementation work.
Admission creates one active subtask in `states/CURRENT.md` with the original
request, objective, non-goals, baseline, affected boundaries, applicable rules,
focused verification, full regression, similar-issue sweep, stop conditions,
and exit criteria. There is one active subtask at a time.

```text
accepted -> planned -> active -> implemented -> verified -> closed
                                  |              |
                                  +-> blocked    +-> deferred
```

Artifact media remains non-mutating unless the active packet explicitly
admits disposable output. Name the focused and regression evidence in
the packet. Do not invent external media or ROM prerequisites.

## Active Packet And Identifier State

Every active S is represented by exactly one `## M<milestone> T<task> S<step>
Packet` or `## M<milestone> Td S<step> Packet` section in `CURRENT.md`.  It
uses the fixed two-column `Field | Required record` table and has a non-empty
record for each of these fields:

`Identifier Mode`, `Admission And Approval`, `Objective`, `Non-goals`,
`Reference Baseline`, `Candidate Proposal`, `Files And ABI Surface`,
`Applicable Rules`, `Verification`, `Expected Markers`, `Asset Needs`,
`Reporting Requirements`, `Stop Conditions`, `Exit Criteria`, `Original Owner
Request`, and `Similar-Issue Sweep`.

The packet is the executable task contract. A material scope, acceptance, or
risk change requires its owner-approved revision before implementation
continues. An idle `CURRENT.md` states that no implementation subtask is
active and contains no packet. While the latest numeric task is open
without an active implementation S, include the exact line
`Open task awaiting owner: T<n>.` with its number, even during a Td.

`Identifier Mode` is one of:

- `New`: the next global numeric T, beginning with S1;
- `Continuation`: the next unused S of the latest open numeric T;
- `Corrective`: a narrow in-scope repair on the latest closed numeric T;
- `Owner-Reopen`: an owner-directed reopening with its next unused S; or
- `Governance`: the next milestone-local Td S and no numeric T allocation.

No mode reuses a T or S identifier. A corrective or owner-reopen must state
the observed failed contract and preserve the original task boundary. The
documentation gate verifies packet shape, state mode, Queue/proposal links,
and TODO form; passing it proves structure, not truthfulness or completion.

## Review, P Commits, And Similar-Issue Sweep

One session may perform both coordinator and executor roles, but it must
switch roles before acceptance. The executor completes the admitted brief,
self-reviews, commits, and pushes one complete P. The coordinator then reviews
the actual worktree/Git changes, original request, applicable rules, and
verification evidence before accepting or closing that S. A test report or
executor summary never substitutes for this actual-change review.

Every defect repair records a similar-issue sweep: defect class, searched
scope and commands, every production-path hit with a disposition, and the
post-fix focused proof. Mechanically detectable forms receive a permanent
static gate when practical. Hits outside scope are explicitly transferred to
`TODO.md` with priority and an admission condition; they are never silently
ignored.

## Completion Audit, Coverage, And P Discipline

An implementation P is a complete, pushed executor delivery for its admitted
S: implementation, focused proof, required regression, evidence, and
similar-issue disposition travel together. It is not a planning marker or a
partial local vector. After that push, the coordinator independently reviews
the actual changed paths against the packet, authorities, and evidence; only a
truthful status/history closure may follow as the next governance P.

An S closes after its exit criteria and applicable gates pass with owner
acceptance. Every numeric T requires the [final review](#numeric-task-closure)
before closure, including after a reopening.

Any task claiming complete, all, closure, audit, qualification, or another
whole-domain result first records a finite convergence ledger in its proposal
or named evidence. The ledger defines its frozen universe, unit of coverage,
permitted dispositions, proof/receiver for every member, and completion
predicate. A discovery may refine the ledger only with a recorded reason and
disposition for affected members. This requirement does not turn a bounded
repair into a whole-domain claim.

## Test ownership review

For every change of responsibility, map the old and new owners to the
affected assertions and build targets before delivery. Apply the
[unit test correspondence rules](CODING.md#unit-test-correspondence).
Record what moved, what remains with the caller and why, and the proof
that error cases and registration survived. Verify actual include and
link closures with positive and negative probes where decidable. Review
the behavior asserted by each affected case separately. A passing gate
or an unchanged test count alone cannot establish correspondence.

## Delivery Tiers

For component work, agents must select the innermost changed owner and
qualify that layer and all outward consumers. Do not rebuild or retest
unchanged inner owners. Include changes to their tests, manifests and
build inputs when determining scope. Name the baseline, selected owners
and exclusions. Stop before compilation on a missing or stale required
inner product. Explicitly prepare the prerequisite baseline separately.
Use global qualification for repository-wide build or gate changes, unknown
impact, explicit whole-repository requests and numeric T closure.

Apply these tiers within that declared scope. Always retain repository gates.
Report layered results separately from global qualification.

- Small suite (小全套) — full cached build, publication, all unit tests, commit and push.
- Full suite (大全套) — small suite plus all integration tests.

Use the [qualification recipe](../design/CODING.md#qualification) for the
complete x86 build including tests. Exercise both supported guest CPU
profiles where applicable. The x64 test supervisor is a host tool only.
Use execution-class labels to distinguish unit and integration coverage;
background-safe tests are not automatically unit tests. Verify the shared
import without desktop or audio dependencies. Verify native drivers in
the importing repository under their integration resource locks. Report
passed, failed and unrun coverage accurately.
Every tier retains required gates, actual-diff self-review and artifact checks.

Use `tools/delivery.cmd` for qualification. The default is full. Small
and full select the corresponding tiers above. Standalone tests do not establish
publication. Use one cached build for the selected targets. Before delivery
tests, prove both timestamp objects were refreshed in that build, reject
stale publication and verify the same fresh candidate at
both destinations by digest and embedded timestamp. Preserve both INIs.
A failed transaction blocks qualification until resolved.

Reconcile the selected names with the complete configured inventory and
actual passing results. Report units, integrations and gates separately.
Full includes desktop and native audio. Missing, skipped, disabled or
failed cases cannot count as passed. Keep evidence of retries and do not
substitute a background preset for full coverage.

Technical success grants no Git authority. Review the actual diff against
the authorized path list and message, exclude unrelated or mixed changes,
and verify the reviewed tree, commit and remote ref. Report a completed suite
delivery only after all required steps succeed.

### Performance acceptance

Target less than 30 seconds for the technical part of warm full delivery,
including both publications and excluding Git. Compare identical scope,
gate selection and four-slot private-desktop conditions. Report fresh trees,
relinks, test package replacement and changed inputs separately. Use at
least three consecutive comparable runs before claiming stability.

Derive work and elapsed time from the current Ninja and CTest run and
package accounting. Report compilation, links, replaced tests, phase slot
seconds and wall spans. Respect the selected inner boundary even on a fast
run. Reject unauthorized inner work. Investigate excess invalidation and
explain stage or total increases above 20 percent before acceptance.
A timing warning alone does not invalidate a passing test. Reproduce
anomalies selectively. Never ratchet the reference upward without owner
approval, run a routine comparison build or add a separate cache.

## Numeric task closure

For **every numeric T**, review the cumulative diff from admission to the
final candidate. Map the original requests, every admitted S, changed
production paths, test evidence and TODO or Queue transfers to the exit
criteria in the T completion audit. Review all eight areas below. Record
evidence, findings, corrections and rechecks for each. Explain any area
with no affected path. A checklist of pass labels is insufficient.

| Area | Required evidence and action |
| --- | --- |
| Performance | Compare affected user workloads under matching conditions. Record samples and variability. Resolve regressions and remove optimizations without demonstrated benefit. |
| Cyclomatic complexity | Use the same method before and after. Report totals, peaks and changed hotspots. Simplify avoidable decisions and justify remaining increases. |
| Components and files | Review cohesion, ownership and file boundaries. Merge misplaced fragments or split unrelated responsibilities. Explain structural changes. |
| Code simplicity | Compare production and test line deltas separately. Remove redundant state, special cases, wrappers and duplicate paths while preserving necessary behavior. |
| Dependencies | Trace internal layers and cross-component dependencies, including headers and build visibility. Correct outward edges, cycles and private API bypasses. |
| Source and test correspondence | Map each changed behavior to its owning source and tests. Check missing, obsolete and misplaced cases, negative controls and registration. |
| Execution efficiency | Review elapsed time, repeated work, cache use, parallel ownership and failed attempts. Correct avoidable waste and record how recurrence is prevented. |
| Architecture and code consistency and symmetry | Compare peer implementations, callers and tests against the [architecture](ARCHITECTURE.md#peer-ownership) and [coding](CODING.md#contract-regularity) conventions. Record discrepancies, corrections, mechanical checks and justified differences. |

Fix in-scope findings and verify the corrections before acceptance.
If a correction needs expanded authority, record the blocker and obtain
an owner decision before closing. Track genuinely unrelated findings
under the similar-issue rule. Do not defer a failed T criterion to TODO.

Run the **full suite (大全套)** on the final corrected candidate for
every numeric T, regardless of earlier P or S tiers. A final S run counts
only if it covers that same final candidate and every T-level requirement.
Repeat after any change affecting the build, behavior, tests or package.
Record the build and published identities, full test inventory by class,
failures and retries, commit and verified remote revision. Missing, skipped
or inconclusive cases do not count as passes. Only then may the coordinator
recommend owner closure. A separate Td uses its own governance checks.

## Changed-Path Accounting And Build Hygiene

Every code-changing S records its counted tracked production and test paths,
excluding documentation and generated/artifact paths. At closure it reports
added, removed, and net lines using a reproducible diff method; it identifies
the retained production path/state owner and either removes obsolete or
duplicate paths in scope or records each retained path's distinct reason and
receiver. Non-positive net code is a design preference, not permission to
delete correct necessary behavior.

`build/` has exactly two reusable roots: `.ccache/` (bounded compiler cache)
and `.ninja/` (reusable Ninja build trees). Everything else
is disposable, including Makefiles builds, task scripts, probes, test media,
captures and raw logs. Do not hide task evidence or recordings in either cache.
Persistent trees reuse stable names, never M/T/S/P-specific copies.
Repeated repository qualification uses the Ninja presets, choosing their
ccache variants consistently when ccache is available. Do not clear/recreate
the persistent trees between P/S tasks or alternate launchers unnecessarily;
that discards incremental work. Makefiles is a disposable diagnostic/fallback
route, not another long-lived build cache.

Each packet names its disposable build children, owner and time/size/no-progress
budget. At the end of a run, P delivery, S or T, stop/join owned jobs and remove
work no longer needed by that still-active packet. Promote concise results,
failure disposition and relevant hashes into tracked task records first;
historical raw build paths are not a retention promise. Failed experiments
must not become permanently retained directories. Reusable probes belong in
tools/test source rather than an indefinitely retained build script.

Use `node tools/Clean-Build.mjs <child>...` to preview, then apply those exact
disposable child names with `node tools/Clean-Build.mjs --apply --quiescent <child>...`.
The caller must verify that the targets are idle before confirming.
Never delete build itself, the two caches, reparse targets, user configuration,
guest media or another live task's files. If legacy build/output/softpc.ini
exists, stop for owner relocation rather than treating it as disposable data.
Do not purge/migrate a user-wide ccache that may belong to other repositories.

Before governance/task closure run `node tools/Clean-Build.mjs --check`. No non-cache
build child may remain. During an interrupted numeric T, only the currently
active packet's explicitly named scratch may remain until its work ends. The
configure step enforces Ninja containment and compiler-cache routing. Cleanup
and its residue check have one owner, `Clean-Build.mjs`; do not duplicate that
policy in preset parsers or documentation validators. Its selftest exercises
the real implementation in-process, including unsafe deletion rejection. Node.js
is needed for this CTest gate and the two maintenance tools. Configure, compile,
publication and standalone shared packages use their existing toolchains. The
optional mirror report runs via `node tools/Audit-MirrorDiff.mjs --original-root <directory>`.
Raw traces are never committed as fixtures or product inputs.

### Build timestamp freshness

Timestamp-bearing production objects must rebuild on every build of their
owning product and bypass compiler launchers/caches. Incremental dependency
skipping is also caching: disabling ccache alone is insufficient. Keep normal
objects cached; never clear whole build trees or touch tracked sources to
refresh a banner. Publication must verify the fresh object's compiler date/time
in each published image (host and backend), not merely its filesystem modification time.
When changing the build or timestamp refresh mechanism, run two consecutive
cached builds with unchanged inputs as a focused check. Verify both objects
and embedded timestamps refresh. Keep this check outside routine delivery.

### Long-running execution

An executor must classify a build, test, probe, or package operation as
long-running before starting it whenever it can exceed the interactive command
time budget. Long-running work runs as one owned background job with a declared
log path, exit-code path, timeout/no-progress budget, and cleanup owner.
Foreground commands may only start or query that job, read bounded log output,
or run a demonstrably short focused check. They must not run a known long
operation and rely on an interactive command timeout to stop it. A timeout or
external termination is inconclusive evidence, never a passed or failed test
result.

## User Package Configuration

`assets/binary/nxvm.ini` is user-owned package configuration. An agent
must not create, rewrite, copy over, normalize, or otherwise modify it. Builds
and packaging may refresh only the matched `nxvm32.exe` and `softpc32.dll` pair in that directory. When the owner has changed the INI, an agent must stage, commit,
and push that change with the current completed task; only the owner may edit
its contents.

## Identifier And Build-Version Policy

`T<n>` is one repository-wide, strictly increasing implementation-task number;
it never resets with `M<n>`. `T<n>` is that task's program build version.
Milestones scope roadmap work only.

`Td` is a standalone documentation/governance identifier and never consumes a
`T` number. Use `M<milestone> Td S<subtask> P<part>: summary` for governance
commits and `M<milestone> T<task> S<subtask> P<part>: summary` for
implementation commits.

Historical milestone-local task labels remain immutable facts. The auditable
historical count is M1=2, M2=1, M3=2, M5=1, M6=1, M7=5: twelve tasks total.
M8 T13 introduced the staged test boundary. No future task may reuse an earlier T number.

Only an admitted Td may edit `docs/rules/`. Before any closure, run:

```cmd
cmake -DSOFTPC_SOURCE_DIR=. -P tools/Verify-DocumentationGovernance.cmake
```

## Change Discipline

Use `git mv` for structural relocation, repair every direct reference, then
run the applicable verification. Discoveries outside the active boundary become
a Queue proposal or TODO debt; do not silently fold them into the task. A
completed change is committed and pushed before it is reported closed.
