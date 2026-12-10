# Runtime Performance Investigation

## Status and origin

Owner requests on 2026-10-22 that the four performance candidates from T98
be grouped into one separate future implementation task and placed in Queue.
This proposal is unnumbered and not admitted; allocate its T identifier only
on admission. T98 was subsequently owner-closed, and the separate handoff
research was admitted as T99 S1. This performance candidate is unaffected;
transferring it did not implement any optimization.

Owner later admits independent non-mirror optimization as T100 S16. Its GDP
direct-index delivery and measurements are recorded in [S16 evidence](../etc/evidence/softpc/m9-t100-s16-runtime-simplification.md).
That candidate is no longer an outstanding linear-search implementation task;
the remaining candidates below still require their own measured justification.

## Scope and evidence boundary

Investigate the following four candidates together. These are source-level
leads from the T98 audit, not measured bottlenecks. Recheck current source and
freeze the implementation baseline on admission; historical counts and sizes
below must not be mistaken for current runtime measurements.

1. **C-VID slot lookup (addressed in S16).** Historically `compat/cvidc/gdp_state.c` linearly searched slot
   records per access, including aggregate carriers for mapped VGA members.
   The original audit counted 22603 textual rule-slot call sites, not dynamic
   calls. Measure slot count, hit positions and cost under controlled VGA work
   before considering a local ABI lookup improvement. S16 supplies a bounded
   measured direct-index change without increasing mirror differences; do not
   re-admit the historical lookup as though it remained unfixed.
2. **Mouse refresh and graphics conversion (conversion addressed in S16).** `machine/machine.c` requests
   original full refresh after mouse delivery; `machine/driver.c` resolves
   complete produced graphics frames before Window damage comparison. A
   1024x768 RGB frame writes 3 MiB; 20 such frames/s would write 60 MiB/s.
   This is arithmetic, not a measured bottleneck. S16 now measures the actual
   Driver conversion and moves RGB packing to one frame-local palette, with no
   persistent cache or partial-frame contract. Retain correct V7 software-pointer
   updates; further refresh/presentation changes need their own evidence.
3. **Execution hot-path checks (addressed in S16 continuation).** The owner
   directs continuation within S16. Read-only pending/exit checks now use the
   existing Types atomic boundary instead of native write-type reads. The
   S16 evidence records controlled CCPU timing and preserved stop/control/HLT
   semantics. Do not re-admit that specific cost as an outstanding candidate;
   further observer or execution changes require fresh measured justification.
4. **Snapshot I/O.** `compat/media_snapshot.c` hashes base media and reads
   base/effective overlay blocks; load validates before mutation and after
   reopening. Measure hashing, reads and validation separately. These protect
   distinct obligations; do not remove validation or introduce an unsafe hash
   cache simply to reduce I/O. S16 tests and rejects a no-copy SHA block
   candidate: timings do not show a stable dual-width improvement. That result
   does not establish that the complete snapshot I/O path is optimal. A further
   S16 delivery measures and retains 64-KiB base-verification reads, without
   changing archive pages or validation boundaries. It also resolves text
   attributes once per produced frame. See S16 evidence before revisiting
   either measured cost. The next S16 delivery also batches capture reads while
   retaining original 4-KiB page comparisons and serialization. Three smaller
   font producers were measured and rejected as slower. Further presentation
   or snapshot changes still require fresh evidence, not assumed duplication.

## Proposed execution

- First S: re-audit all four paths and establish reproducible x86/x64 baseline
  workloads, counters and timings; distinguish instrumentation overhead and
  host/session effects. Zero production changes is an acceptable outcome.
- Subsequent S tasks: propose and admit minimal owner-local changes only for
  demonstrated worthwhile costs. Choose their grouping and diff estimates
  from evidence, not from a preselected cache/index/framework design.
- Final S: compare before/after performance and correctness, account for all
  four candidates, and perform task-level qualification and review.

The finite ledger is these four candidates. Each receives measured improvement,
measured no-change justification, or an explicit owner-approved deferral with
receiver and missing evidence. All four must have a disposition before closure;
no speedup is promised before measurement.

## Constraints and acceptance

Keep one original device/execution/rendering path and complete immutable frames.
No partial-frame ABI, second renderer, speculative cache framework, polling or
lost input/cursor updates. Audit local mirror patches as context; a functional
mirror or public-contract change requires explicit admission before editing.
Do not modify user configuration, guest media or snapshots for benchmarking;
use task-owned disposable data where needed.

For each implemented change, report actual production/test diff, measured cost
and behavior invariants, run focused plus required dual-architecture regression,
publish affected EXEs and complete actual-diff review, commit/push and acceptance
under repository governance. Task-local probes/logs retire after concise results
are promoted; only the prescribed build caches persist.
