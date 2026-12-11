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

A build or one smoke does not close a task. Runnable-path work needs x64 and
x86 build/test evidence proportional to the change. Artifact media remains
non-mutating unless its active packet explicitly admits disposable output.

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
active and contains no packet.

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

An S closes only after its exit criteria and applicable gates pass. A numeric T
closes only after a separate T-level audit maps the original owner request,
every admitted S, relevant open TODO/Queue transfers, changed production path,
and applicable full regression evidence to its stated completion standard. A
passing narrow test, artifact build, or one S is never evidence that a T is
closed.

Any task claiming complete, all, closure, audit, qualification, or another
whole-domain result first records a finite convergence ledger in its proposal
or named evidence. The ledger defines its frozen universe, unit of coverage,
permitted dispositions, proof/receiver for every member, and completion
predicate. A discovery may refine the ledger only with a recorded reason and
disposition for affected members. This requirement does not turn a bounded
repair into a whole-domain claim.

Runnable-path verification names the actual focused and full regression
evidence in its packet. x86/x64 build and test evidence remains required in
proportion to the changed path; a task must not invent an unavailable external
media/ROM integration gate merely to make a closure look stronger.

## Delivery Tiers

Owner-defined delivery terms have these exact scopes:

- Small five (小五件套): full cached build, publication, all unit tests, commit and push.
- Medium five (中五件套): small five plus targeted integration tests.
- Large five (大五件套): small five plus all integration tests.

Run the applicable x86 and x64 configurations. Full cached build means the
complete build using the persistent Ninja/ccache trees, not only the EXE target.
Use execution-class labels to distinguish unit and integration coverage;
background-safe tests are not automatically unit tests. Name targeted
integration cases and report passed, failed and unrun coverage accurately.
Every tier retains required gates, actual-diff self-review and artifact checks.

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
in each EXE, not merely its filesystem modification time. Qualification includes
an unchanged-source rebuild and rejection of an older published timestamp.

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

`assets/binary/softpc.ini` is user-owned package configuration. An agent
must not create, rewrite, copy over, normalize, or otherwise modify it. Builds
and packaging may refresh only `softpc32.exe` and `softpc64.exe` in that
directory. When the owner has changed the INI, an agent must stage, commit,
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
The completed staged test-boundary task is M8 T13; future queued M8 tasks use
T14 and above. No future task may reuse an earlier T number.

Only an admitted Td may edit `docs/rules/`. Before any closure, run:

```cmd
cmake -DSOFTPC_SOURCE_DIR=. -P tools/Verify-DocumentationGovernance.cmake
```

## Change Discipline

Use `git mv` for structural relocation, repair every direct reference, then
run the applicable verification. Discoveries outside the active boundary become
a Queue proposal or TODO debt; do not silently fold them into the task. A
completed change is committed and pushed before it is reported closed.
