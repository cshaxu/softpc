# T100 runtime performance evidence

These historical measurements and admission notes describe their respective
checkpoints. [S20](M9-T100-S20-cvid-local-storage.md) delivered the Win95
optimization. See the [remaining scope](M9-T103-runtime-performance-investigation-proposal.md).

## Owner-admitted idle DEBUG binding follow-up

Within the continuing S23 work, the owner approves the first optimization
in the main worktree, preserving DEBUG semantics, with medium-five delivery
and a performance comparison. Baseline 4f0a5c00. Only Machine debug binding
and the driver callback boundary change. The executor owns plan, pending
stop and watch state at run entry and on return from the paused command loop.
Keep the existing exit unbind. No mirror, shared API or snapshot changes.
Verify both complete cached builds, units, gates, command-provider hits,
trace, cancellation, reset, runtime and snapshot continuation. Compare
inactive SPC486 loops on x64. Own disposable build/boot-perf for the
isolated source, probes and logs, 2 GiB, one hour per step, investigate
after 15 minutes without progress. Preserve the concurrent mirror audit.

P50 on 4f0a5c00 leaves P49 to the mirror audit. Machine debug.c and
driver.c total +9/-6. Existing tests cover the transitions without new test
code. The executor re-evaluates binding after its callback, including the
snapshot rendezvous. An outstanding stop stays bound. Clearing a binding
does not discard results or the skip-first address. Both host builds show
the NULL fast return before the instruction checks. No shared or XP diff.

Both full cached builds and each architecture's 182 units, 15 checks and
four targeted integrations passed (command provider, runtime, snapshot
transaction and cross-process). Command coverage includes paused watch
updates, plain resume, trace past a hit, cancel and reset. No full native
integration or boot-speed claim. Both stale EXEs failed the timestamp check
and both freshly rebuilt EXEs passed. Repository and external publication
hashes verified with both configurations unchanged.

- x86 `3cd756931fd788480f079ac7b2bd296a473d81926b465583ef58f75fb3f485c0`
- x64 `26e161a9440df26cad64cddb07da9a51faa157b96edae0152eba9447fde8ad09`

The x64 SPC486 comparison linked the two versions of Machine debug and
driver against identical dependencies. Each sample ran 64 x 65536 inner
iterations (INC AX, INC BX, DEC BX or INC word [BX], NOP, both using LOOP)
with no active plan or watches. Only machine run was timed on logical CPU 6.
After two warmup pairs per run, 16 alternating pairs gave median paired
thread-cycle changes of -7.58% register and +5.56% memory. A further 40
pairs varying workload order gave -4.77% and -4.22%. Including all 56 pairs
per workload, median paired cycles changed -5.05% and -4.04% (41 and 40
lower), elapsed times -5.07% and -4.23%. Host variance was substantial.
These isolated loops omit the live UI and periodic driver callback cost.

## Owner-admitted DEBUG watch representation follow-up

Owner approves direct main-worktree implementation of the reviewed two-file
watch representation cleanup: "批准直接主工作树里做". This is a bounded
parallel follow-up, not a change to the continuing S23 mirror audit. Preserve
that session's files, builds and publications; deliver on the latest committed
base and keep T100 open. Scope is Machine `debug.c`, `debug.h`, and additional
checks in the existing `machine_smoke.c`; no public package, mirror, guest,
snapshot format, callback or executor path changes.

Replace three enabled fields with one authoritative watch bitset and retain
the three addresses. Do not keep a derived cache alongside the old booleans.
Read/write/execute membership uses the existing checked watch-kind enum.
Ordinary instruction begin/retire checks one word instead of three separated
flags. Stop, instruction retirement, observation lifetime and trace counting
are unchanged. All writers are the existing debug request handler or whole
state initialization/cancellation; the executor remains their sole owner.

The temporary source comparison compiles both versions with the actual x86
and x64 command options. Both disassemblies confirm the three watch checks
become one. The private struct is 840 -> 832 bytes on both architectures.
The production candidate is +14/-13 across two files. This is code-generation
evidence, not a measured startup speedup. `debug_read` already inlines its
access helper; no redundant runtime call is removed there. Retain the
independent timer-count/control notification semantics and complete frame
ownership; do not introduce extra shared flags or partial-frame history.

Verification uses all eight watch combinations and repeated set/clear,
address replacement, isolation and invalid-kind unit assertions. Reuse the
real command-provider integration for watch hits, trace, pause/resume and
snapshot continuation, plus snapshot transaction/cross-process and runtime
regressions. Both complete cached builds, all units and required gates run
in a detached source tree; do not run another session's build tree. Before
publication verify the frozen source against latest HEAD; integrate committed
changes and revalidate if it advanced. Only this follow-up's files are staged.

Scratch owner: this follow-up, `build/boot-perf`, including its detached source
and logs. Per-step timeout one hour, fifteen-minute no-progress review, 2 GiB
budget. Shared `.ccache` is retained. Promote concise results, then remove
owned scratch and join its jobs; leave all other task children untouched.
P47 delivers this bounded follow-up on committed baseline b6960bfb; P46 is
reserved by the concurrent mirror audit. Both complete cached builds pass.
Each architecture passes all 182 unit cases (including SPC386/SPC486 Machine
coverage), four targeted integrations (command provider, snapshot transaction,
snapshot cross-process and runtime), and all 15 root gates, on the first run.
The command-provider fixture verifies read/write hits on the second byte of a
word, copied operand data, execute hits and trace continuation without a
repeated stop. This is medium-five coverage, not all desktop/audio/package
integration or a Win98 boot qualification. No performance benchmark was run.

Actual tracked code changes: two production files +14/-13 (net +1), one test
file +34/-0; mirror and shared-eight changes are zero. Self-review verifies
the existing unsigned enum bound before shifts, one state writer, retained
addresses after clear, normalized enabled results and unchanged stop/trace
ordering. No duplicate state, new callback, allocation or test API is added.
Both final objects retain the single mask check on the inactive hot path.

Unchanged-source EXE rebuilds pass timestamp validation; both older published
timestamps are rejected. Dual repository publication and the owner-authorized
external x64 publication pass SHA-256 checks, with both INIs unchanged:

- x86: `c7ba8b4219b59942b2344a1d8a39d06f14b99a223238c8d0884007d787d4be28`
- x64: `90ae73f225236de3ed0c94fedad941bc45d1d89abd36752d4005d4074bd59fc7`

Await owner acceptance of this follow-up; S23's separate mirror audit and
T100 remain open. Other-session modifications are excluded from this delivery.

## Owner-admitted inactive snapshot observer follow-up

On 2026-12-11 the owner authorizes a narrow main-worktree repair after the
Win98 comparison identifies emulated TLS lookup on the unbound checkpoint
path. The owner requires independent x86/x64 builds while the S23 mirror
audit continues, snapshot save/load regression, then publication to both
authorized locations and a scoped commit/push when no other delivery is
overwritten. The owner cancels further performance-benefit measurements.
This does not close or expand the concurrent whole-mirror audit.

Frozen validation baseline: 88c9d277. The finite implementation universe is
Compat `ccpu/lifecycle.c`, its header contract, and the existing Machine
`lifecycle_smoke.c`. No mirror, shared package, guest, snapshot schema or
configuration change is required. Own scratch is `build/boot-perf`, including
a detached validation worktree; shared compiler cache is reused, other build
trees and task scratch are untouched. Each background step has a one-hour
budget; fifteen minutes without log progress requires investigation. Retire
the owned worktree and scratch after promoting final evidence.

The sole observer-binding function counts null-to-bound and bound-to-null
transitions with the existing Types relaxed atomic operations. Checkpoint
returns before TLS lookup when that count is zero. Callback, context and
resume entry remain thread-local; the counter never publishes another
thread's callback. Rebinding does not increment twice and repeated clearing
does not decrement twice. Same-thread binding precedes its own checkpoint;
atomic modification order preserves concurrent threads' counts. Callers
must clear their binding before their executing thread exits.

The production-call sweep finds only Machine driver registration: capture
completion and restored-CPU rendezvous clear before invoking the executor
callback, and the common run exit clears on both success and failure. This
order permits the parked executor to bind its next save and is unchanged.
Existing test callers pair binding/clearing; checkpoint reentry intentionally
replaces an existing binding before its final clear. No callback-globalization,
new capture state machine or second save/load path is introduced.

The existing lifecycle unit adds event-synchronized coverage for an unbound
thread, ordinary binding, context replacement, repeated clearing, and two
simultaneously bound threads. Clearing the main thread must not disable the
worker's callback. Existing checkpoint, failure, boundary, transaction and
cross-process tests remain the verification path for actual guest execution,
nested resume, stop/error handling, paused saves and snapshot restoration.

The original MinGW object calls `__emutls_get_address` before checking the
observer pointer. Both changed x86/x64 objects first read the counter and jump
to return on zero, before any emulated TLS call. This proves elimination of
that inactive lookup, not a measured whole-application speedup. Earlier boot
comparisons had distinct startup contents, serial-port dialogs and intermittent
Welcome failures; they do not establish a reliable SoftPC/NTVDM64 speed ratio.
The diagnostic no-op checkpoint executable was never a release candidate.

Independent validation on 88c9d277 plus these three source/test files passes:
each architecture builds all targets, passes all 182 unit cases, the three
snapshot transaction/cross-process/runtime integration cases, and all 15 root
gates. Both additional x86-to-x64 and x64-to-x86 snapshot save/load runs pass,
including empty media and wrong-machine rejection. All cases pass first try.
The new lifecycle checks execute on both architectures; existing checkpoint,
platform failure and snapshot boundary tests pass as part of the full units.
This is targeted integration coverage, not all native desktop/audio/package
tests or a full Win98 installation qualification.

Production is two Compat files, +9/-0; test code is one existing file,
+58/-0, measured by `git diff --numstat` against the frozen baseline. Mirror
and shared-eight-component differences are zero for this follow-up. No test
registration, production testing API, polling, allocation or snapshot format
change is introduced. No timing gain is claimed.

Delivery is independent S23 P17; the parallel mirror audit already owns P16
and is not included or closed here. HEAD still equals 88c9d277 at publication,
so the isolated candidate contains the latest committed base plus exactly the
three reviewed source/test files. Its unchanged-source rebuild refreshes both
timestamps; old published EXEs fail and both new candidates pass the timestamp
check. Transactional publication verifies both package EXEs and the authorized
external x64 copy. Both user INIs retain their pre-publication hashes.

- x86: Dec 11 2026 17:36:51; SHA-256
  `6bf644e0a22efd94a365f796ad1cfc52fabc32e1d5821963d40a4c8f7c880921`.
- x64: Dec 11 2026 17:36:47; SHA-256
  `599cd2b01b327ae98ece81392a60a7c91b54cbb5c3a4e6c86a6e04f0a30765c3`.

Self-review confirms one binding owner, balanced production cleanup, preserved
callback-before-stop semantics and same-thread rebind ordering. The count is
only an inactive fast return, never guest state or a cross-thread context
handoff. Source and test formatting checks pass. Only this follow-up's paths
and EXEs are staged; the other session's mirror, gate, manifest and active
packet edits remain untouched. T100 and its active audit remain open.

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

## Win95 16/256-colour supporting investigation

Owner authorizes an overlay-only comparison on 2026-12-10, without production
changes. This supporting investigation does not admit an implementation S or
alter the independent S19 packet. Worktree baseline is ca0f063e; the published
x64 production baseline is 7d02b783. The supplied EXE matches the published
EXE (SHA-256
`0e8f81c04baf8fb55a4c3c63484aebbcc748f6f4c5121e7aee81e72663fad203`).

### Method and finite coverage

The actual Machine/runtime/Driver runs headlessly at 640x480 with 16 MiB RAM.
Guest keyboard events select 16 or 256 colours through Display Properties,
followed by a normal guest reboot. Both modes are checked in guest frames.
An isolated copy of the owner's 504-MiB Win95 disk receives only an authored
i486-compatible GDI benchmark; subsequent guest writes use an overlay. Original
media, configuration and published executables are not changed. No Computer
Use is used. This comparison excludes native Window/Console presentation.

The finite coverage is idle, 300 mouse-movement events, and a fixed GDI workload:
500 alternating-colour FillRect operations on a 320x160 rectangle, followed by
500 overlapping BitBlt operations on that rectangle. Host-visible colour markers
bound the combined workload, including an explicit one-second guest sleep;
frame cadence adds boundary uncertainty. Guest GetTickCount is supplementary,
not interchangeable with host elapsed time. Separate intrusive sampling and
link-wrapper count runs are excluded from the timing comparison.

### Results

| Measurement | 16 colours | 256 colours |
| --- | --- | --- |
| Unprofiled host marker interval, seconds | 14.703, 14.203, 10.093 | 13.891, 17.890, 16.610 |
| Driver frame-copy time during those intervals, milliseconds | 42.156, 38.799, 25.960 | 33.523, 46.777, 40.945 |
| Driver frame-copy time for 300 mouse events, milliseconds | 58.111, 51.600 | 48.149, 48.924 |
| GDP rule-slot calls in a separate counted marker interval | 729,344,466 | 896,331,297 |
| Byte / word read-glue calls in that interval | 13,644,994 / 0 | 83,264 / 12,760,000 |
| Byte / word write-glue calls in that interval | 13,007,541 / 1,601,268 | 88,176 / 15,964,224 |

Counted dword read/write calls are zero. The count window includes marker/sleep
and incidental device activity, not just isolated GDI function bodies. A single
counted pair establishes a workload lead, not a statistical timing result.
Planar and chained accesses have different semantics: do not convert these
counts into a claim about physical bytes transferred or equal per-call cost.

Both idle modes consume close to one host core despite producing almost no
frames. Mouse intervals take approximately 16.6-16.8 seconds in both modes;
frame-copy cost is about 0.3%. During GDI it is likewise approximately
0.24-0.29%. That measurement covers Driver conversion, not original C-VID
painting or native presentation. Guest-reported FillRect times also favour
16 colours (947 ms in an unprofiled run versus 1428/1950/1758 ms in 256-colour
runs), but combined host times overlap substantially. Other live host work and
emulator timing limit repeatability; no stable overall speedup factor is proven.

Executor-thread samples in both modes hit CCPU, generated C-VID rules and
softpc_gdp_rule_slot. The 16-colour painter also appears prominently. Sampling
is qualitative: periodic aliasing and unclassified external-module samples
prevent attributing precise CPU percentages or declaring allocation dominant.

### Disposition after the guest comparison

The observation has a credible measured basis for some drawing operations,
but is not evidence that every 256-colour Win95 workload is much slower.
Both modes already produce indexed 8-bpp DIBs before the same RGB conversion;
the measured conversion is not a useful first optimization target here.
Keep correct original mouse/software-pointer refresh semantics.

The initial lead was the existing Compat C-VID GDP boundary: this workload makes hundreds
of millions of rule-slot accesses, with approximately 23% more in 256 colours.
S16's direct index already exists. The follow-up below measures
remaining offset translation, aggregate-slot lookup and validation cost at
compat/cvidc/gdp_state.c before proposing a change. Any retained optimization
must preserve one owner, VGA aggregate/subfield aliasing, native widths and
create/destroy lifetime; it must not introduce a second state cache or remove
validation without an equivalent contract. No particular implementation or
speedup is established by the present evidence.

Generated per-rule allocation was another source-visible candidate, whose
contribution the guest comparison alone did not measure. Native frontend
cost and broader application workloads remain outside this bounded comparison.
The evidence belongs to this existing performance candidate; no production
repair, release qualification, task closure or new task admission is claimed.

### Follow-up: original-rule cost and temporary allocation

Owner requests continuation. The same production baseline is used. This round
does not reopen guest media. Temporary executables link the existing original
Release objects; no production source or release artifact is changed.

Release disassembly shows that the GDP offset switch already becomes a lookup
table and the internal slot operation is inlined. Replacing that source switch
with another table or removing a presumed extra function call is not a supported
optimization. Seven 50-million-call microbenchmark rounds give these medians:

| Original entry | x64 ns/call | x86 ns/call |
| --- | ---: | ---: |
| Rule entry, mapped VGA fields | 5.18 | 4.83 |
| Ordinary slot, VGA aggregate | 3.01 | 3.93 |
| Rule entry, ordinary fields | 3.94 | 4.40 |
| Ordinary slot, ordinary fields | 2.99 | 4.45 |

These warm synthetic loops are not a Win95 access distribution or additive
component-cost decomposition. A trivial external pointer-return control costs
3.38/3.50 ns itself, illustrating why subtracting these loops cannot yield a
reliable exact validation cost. A separate 24-byte calloc/free loop costs
74.21/121.59 ns per pair; production allocation sizes and calling context differ.

The actual Machine fixture then selects BIOS mode 12h (640x480, 16 colours) or
V7 mode 67h (640x480, 256 colours). For each mode, five rounds perform one million
byte reads, word reads, byte writes and word writes through the original glue,
cycling addresses within A0000h-AFFFFh. Mode order alternates. No frontend or
CCPU instruction loop is timed. This isolates device-rule cost, not complete
Win95 GDI or its driver-programmed register states.

Separate link-wrapper counters find the following per-access allocation counts
on both architectures. All counted allocations are matched by non-null frees:

| Access | Mode 12h | Mode 67h |
| --- | --- | --- |
| Byte or word read | 1 calloc | 1 calloc |
| Byte or word write | 1 calloc + 1 malloc | 3 calloc |

Byte writes also perform approximately 32 versus 40 GDP rule-slot accesses;
word writes approximately 42 versus 48. Small extra accesses depend on existing
rule bookkeeping. Thus this state reproduces a greater *write* cost in 256
colours; reads need not be slower. Without counting wrappers, x64 byte/word-write
medians are 256.33/311.73 ns in mode 12h and 353.96/364.72 ns in mode 67h.
The corresponding x86 medians are 354.70/411.14 and 466.09/483.53 ns.

For causal attribution only, a separate executable wraps allocation during
these operations. Its control uses the original allocator; its experimental
mode uses preallocated aligned temporary blocks, retains calloc zeroing and
asserts strict LIFO release and empty storage after each operation group.
The original rules, GDP state and rendering algorithms remain the same.
This is a deliberately bounded diagnostic, not a production allocator proposal:
32 blocks of 4096 bytes, maximum observed simultaneous depth three, no fallback.
It must not become a runtime switch, generic Lib pool or hidden mirror override.

Each architecture runs control/experimental/control/experimental in separate
processes, with five rounds per process. Ten samples per cell yield:

| Write operation | x64 control / temporary blocks, ns | x86 control / temporary blocks, ns |
| --- | ---: | ---: |
| 16-colour byte | 346.60 / 192.32 | 405.29 / 197.36 |
| 16-colour word | 402.64 / 249.63 | 475.41 / 269.18 |
| 256-colour byte | 441.73 / 198.52 | 539.62 / 225.76 |
| 256-colour word | 472.99 / 241.53 | 579.12 / 263.73 |

These controls include allocation-wrapper/counter overhead and are not the
unwrapped timings above. Compare within this table only. Across all 80
architecture/round/mode/operation groups, read-result sums and full-plane
32-bit FNV hashes agree across control and experiment; all storage assertions
pass. Hash agreement is bounded diagnostic evidence, not complete device,
snapshot or recursive-continuation qualification. Both job suites exit zero.

**Updated priority:** short-lived rule allocations are now a measured,
worthwhile optimization target, particularly on this 256-colour write path.
GDP remains a secondary lead; a field-call count alone does not establish the
best repair. No whole-Win95 speedup follows from these device-only timings.

The generated sevid corpus has 31 files and 981 LocalIUH allocation sites
(740 malloc, 241 calloc by the stated assignment pattern). Do not blindly
rewrite them all or substitute one global reusable buffer. The original rules
save/restore LocalIUH and permit nested rule/continuation execution. A production
design must first delimit the actual hot rule families and prove their storage
lifetime, zero-initialization, alignment and reentrancy. Prefer invocation-owned
temporary storage where that proof permits it; shared scratch state is not a
default replacement. Preserve one original device implementation and explicitly
admit any required mirror/ABI changes. The present experiment establishes the
target and benefit potential, not a qualified minimal patch or its final diff.

### Follow-up: invocation-owned storage design

Owner requests continued research. A source-only lifetime audit freezes the
31 sevid files at the same baseline; it introduces no compiled replacement
mirror, production change or new task admission. Its finite ledger covers
entry allocation, exit restoration, local accesses, continuation transfers
and prospective source-diff size.

- There are 982 S entry cases. 981 have exactly one ENTER_SECTION and one
  LocalIUH allocation, with 981 matching free and restore sites. The remaining
  S_2126_SimpleMark entry has no local allocation and remains unchanged.
- Allocation sizes are constants. Per-file maxima range from 6 to 12 IUH
  elements; the largest payload is 96 bytes on x64 or 48 bytes on x86.
  All 26,706 literal LocalIUH index occurrences are below their owning entry's
  declared capacity. The source-pattern sweep finds no unclassified local
  pointer-use form; this is not a compiler alias-analysis proof.
- The floating-point allocation placeholders request zero bytes behind false
  conditions. There is no nonzero LocalFPH allocation in the frozen corpus;
  leave this unrelated original structure intact.
- There are 402 direct continuation calls followed immediately by return.
  Every target is an L case in the same S rule. No goto enters another S case,
  no j_L address is used inside a crules body, and no setjmp/longjmp occurs
  there. CrulesRuntimeError prints and returns; it does not unwind a frame.
- A conservative per-rule graph includes goto edges, continuation-call edges
  and fallthrough even across exits. None of its cycles contains a continuation
  call. The maximum continuation-call path in that graph is seven, in
  S_2238_GenericByteWrite. This bounds the audited continuation contribution,
  not the entire device callback graph or total process stack usage.

**Preferred candidate design:** each crules invocation declares its own IUH
array, sized to that file's verified maximum. Keep the existing SAVED LocalIUH
pointer and CopyLocalIUH save/restore operations. An ordinary S entry binds
LocalIUH to its invocation's array. A continuation does not rebind it: it
borrows the already-active frame while its caller remains on the C call stack.
Nested S calls receive different automatic arrays. Remove only the matching
LocalIUH heap frees. Preserve existing calloc zeroing at the entry that requires
it; do not replace calloc with uninitialized memory or silently change all
malloc entries to zero-initialized storage.

Illustrative change, not a compiled or qualified patch:

```c
IUH LocalStorage[12]; /* actual per-file verified maximum */
/* Existing pointer declarations and save/restore remain. */

/* At an entry previously using malloc: */
LocalIUH = LocalStorage;
/* At an entry previously using calloc(3, sizeof(IUH)): */
LocalIUH = (IUH *)memset(LocalStorage, 0, 3u * sizeof(IUH));

/* At the existing exit, remove free(LocalIUH), retain: */
LocalIUH = CopyLocalIUH;
```

This adds no allocator, persistent scratch owner, public ABI, platform branch,
runtime selection or fallback. Compat, Lib, Machine and the original GDP state
need no production changes for this design. A global reusable array would
violate nested-call lifetime; changing LocalIUH itself to an ordinary local
pointer would break continuation borrowing. Neither is the candidate.

An in-memory textual diff estimate, never used as a build input, replaces the
981 allocation expressions, removes 981 LocalIUH free lines, adds 31 local
arrays and adds string.h to the 29 files needing memset. It yields 31 mirror
production files, +1041/-1962 lines, net -921, before rationale markers,
provenance registration, tests and documentation. This is broad mechanical
source coverage, not a promise of a small mirror ledger. Selectively retaining
heap allocation in other rule families would leave two storage strategies and
does not meet the proposed uniform end state.

The design is now concrete enough for review, but is not runtime-qualified.
Any implementation requires explicit admission of the mirror performance
change. Verification must cover x86/x64 original byte/word/dword, fill/move,
forward/backward and chain modes; nested calls and continuation restore;
calloc zeroing across reuse; frame capacity/index checks; unchanged guest
pixels and snapshot behaviour; stack/code-size effects; and the original
Win95 GDI overlay comparison. Retain the original rules as the sole device
implementation. Do not introduce build-time source rewriting or macro/allocator
interposition into the product. This audit alone cannot certify the proposed
array patch or transfer the diagnostic allocator's measured speedup to it.

### Measured stack-array candidate

On 2026-12-11 the owner explicitly requests actual performance measurement.
The proposed edits are materialized as 31 reviewable experimental source copies,
not changes to production sources or inputs to the product build. The candidate
patch SHA-256 is
`7e16f37b464bd19675d54e3470229fe5f03ff900de2abdf2f0a45f5c247af732`.
It implements the previously counted +1041/-1962 transformation, preserving
calloc zeroing and original continuation/save/restore logic. Candidate objects
replace the original sevid archive members only in task-owned test executables.
There is no runtime variant flag, allocation interposition or temporary pool.

Both x64 and x86 candidate executables pass the existing chain2_rule_smoke and
vga_frame_smoke tests, including their chain continuation, read/write/fill,
mask, mode, palette and snapshot-related checks. Each chain2 run reports 96/96
Copy DWORD fill checks; each VGA run reports zero failures in its 8193, 24576
and 24576 mask groups. These are focused tests, not full release qualification.
The only compile diagnostic category is the original generated switch's
unreachable pre-case statement.

The unwrapped device benchmark uses the same million-operation groups and
mode order as above, running base/stack/base/stack per architecture. Ten samples
per cell produce these medians (nanoseconds per access):

| Mode/access | x64 base | x64 stack | x86 base | x86 stack |
| --- | ---: | ---: | ---: | ---: |
| 16-colour byte read | 88.96 | 51.87 | 171.97 | 66.97 |
| 16-colour word read | 95.20 | 65.59 | 185.46 | 77.30 |
| 16-colour byte write | 227.14 | 149.92 | 403.07 | 185.28 |
| 16-colour word write | 274.51 | 193.88 | 491.87 | 263.59 |
| 256-colour byte read | 104.86 | 42.71 | 160.19 | 49.27 |
| 256-colour word read | 118.93 | 56.35 | 167.84 | 53.43 |
| 256-colour byte write | 315.48 | 182.77 | 519.66 | 165.96 |
| 256-colour word write | 339.70 | 194.87 | 573.44 | 238.70 |

All 80 architecture/round/mode/operation groups agree in read-result sums and
full-plane hashes across variants and repeated processes. The x86 and x64
toolchains have different native CRTs; compare within an architecture, not
as a controlled experiment about host pointer width. Candidate objects have
no malloc/calloc references; the unchanged LocalFPH free placeholders remain.
Combined rule-object text changes by -4964 bytes on x64 and +1720 on x86.
GCC reports static crules frames no larger than 272 bytes on x64 or 92 on x86;
these include compiler spills and call overhead, not just the IUH array payload.
They do not prove a bound on the complete application's call stack.

The actual Win95 comparison runs x64 base/stack/stack/base, each in a fresh
process and fresh overlay of the same disposable copy of the original disk.
Only the authored benchmark is added to that copy; original media, INI and
published EXE remain untouched. Each process boots 256-colour Win95, performs
three workloads, switches normally through Display Properties and reboots into
16 colours, then performs three more. Guest captures verify 640x480 and the
selected colour mode. The benchmark performs the same 500 FillRect and 500
overlapping BitBlt operations, with an additional yellow marker separating
the two phases. Its SHA-256 is
`4b31dc9b08baaef77af80675567f5bcaf0a613f54cf8e5bd6e16c202633a89c7`.

Host marker intervals, in seconds, for all six samples per variant/mode:

| Mode | Original samples | Stack-array samples |
| --- | --- | --- |
| 16 colours | 9.093, 9.203, 9.703, 10.094, 12.890, 13.500 | 10.719, 7.203, 7.906, 10.093, 14.390, 9.390 |
| 256 colours | 16.407, 14.610, 11.500, 15.593, 16.594, 12.203 | 8.312, 8.078, 8.406, 8.000, 7.610, 10.110 |

| Median interval | Original | Stack array | Elapsed-time reduction |
| --- | ---: | ---: | ---: |
| 16-colour complete marked workload | 9.8985 s | 9.7415 s | 1.6% |
| 16-colour BitBlt phase | 8.3435 s | 8.1950 s | 1.8% |
| 256-colour complete marked workload | 15.1015 s | 8.1950 s | 45.7% |
| 256-colour BitBlt phase | 12.5465 s | 6.4995 s | 48.2% |

Complete marker intervals include the explicit one-second guest sleep and
frame-publication boundary uncertainty. BitBlt-phase markers exclude that sleep
but include marker drawing/publication; neither is exact isolated GDI function
timing. Native Window/Console rendering is absent in both variants. Host and
guest background scheduling are not isolated, so retain all observed variance.
The 16-colour change is smaller than that variance and establishes no stable
gain or regression. Every measured 256-colour candidate sample is faster than
every measured original sample in this fixed workload. That is evidence of a
substantial benefit here, not a universal Windows/application speedup claim.

All 24 workloads complete. All four guest processes exit zero. Eight captured
mode/resolution regions and 24 completed drawing regions match their controls
(32/32 SHA-256 region checks); this does not assert equality of clocks, cursor
animation or timing text. The original disk, configuration and published EXE
hashes remain unchanged. This is actual stack-array candidate evidence, not
an extrapolation from the previous diagnostic allocator.

**Disposition:** the candidate is worth an admitted implementation task for
the 256-colour path. It improves the isolated device operations on both host
architectures and substantially reduces this Win95 256-colour drawing workload.
Do not promise an appreciable 16-colour Win95 gain. Production sources and
published binaries are still unchanged; focused tests and these experiments
do not replace full regression, mirror/provenance review or release acceptance.

## Admitted T100 S20 implementation brief

### Admission and scope

Owner request: "批准在主工作树中实施."
This admits the measured uniform stack-array design on 2026-12-11, including
the explicit mirror changes. Main worktree only; one implementation P with
dual builds, tests, publication, commit and push. T100 remains open and S19
is not closed by this work. Preserve its independent research and scratch.

Baseline: ca0f063e (production 7d02b783). The design, complete performance
measurements and limitations are retained in the existing
[runtime-performance proposal](#measured-stack-array-candidate).

### Finite change ledger

The universe is sevid000.c through sevid030.c: 31 crules functions, 981 local
allocations and matching releases. Each receives a bounded automatic IUH
array; malloc entries bind it and calloc entries retain exact-length zeroing.
Original SAVED pointers, saves/restores, continuation calls, device algorithms,
floating-point placeholders and all existing repairs remain unchanged.
No allocator pool, new ABI, build transformation, runtime selector or fallback.
Compat, Machine, Lib and guest state/schema are outside production scope.

The source gate covers per-file capacity/index bounds, storage binding counts,
zeroing sizes and absence of LocalIUH heap lifetime. It includes negative controls.
The existing dual-width chain2 and VGA tests cover actual rules, nested calls,
mode/mask paths, fills/moves and snapshot-related rendering. Full background and
isolated native/package suites remain required. Verify final source equivalence
to the previously measured candidate except its local reason comment.

Scratch owner: this task, build/t100-s20; two-hour job budget, fifteen-minute
no-progress review and 2 GiB. Long jobs run hidden with logs, exit status and
bounded timeout. Original guest media/INI and unrelated changes are preserved.
Retire owned temporary files after promoting concise evidence; do not remove
the independent S19/Win98 research directories.

The final source-equivalence check reconstructs only the approved substitutions
in memory from baseline Git bodies and compares all 31 complete files. All
match, including preserved source outside those substitutions. Totals are
740 malloc bindings, 241 exact-length calloc zeroings and 981 removed releases.
All 31 manifest changes affect only the local hash column; pinned original,
selected-subset hashes and existing reviewed dispositions remain unchanged.

The expanded scan `rg -n 'LocalIUH.*(malloc|calloc)|free\(LocalIUH\)'
base/cvidc -g '*.c'` finds no remaining sevid hits. The 81 remaining pairs in
sinit011/012/013 (20/32/29) are outside this admitted drawing-rule universe;
their separately admitted audit condition is recorded in TODO. This is not a
claim that every C-VID helper has stopped allocating.

### Delivery

Implemented and published as S20 P1 at 27146290; owner accepts and closes S20.
T100 remains open. The original device rules remain the sole implementation.

- Production: 31 mirror C files, +1041/-1962, net -921, measured with
  `git diff --numstat ca0f063e -- src/app-softpc/softpc.new/base/cvidc`.
  No other production source or shared component changes.
- Verification code: one new 47-line source gate with in-memory negative
  controls; root CMake registers it with four added lines. No runtime test
  implementation changes. The mirror manifest updates 31 local hashes only.
- Both cached Release architectures build. Focused chain2/VGA/source/mirror
  suites pass 5/5 each. Full background suites pass 196/196 each, and isolated
  native desktop/audio plus package suites pass 8/8 each: 408 distinct cases,
  no skips. All runtime cases pass first attempt.
- The first x64 source-gate attempt was Not Run because CMake cached a removed
  Node executable path. Refreshing that cache to the installed Node resolved
  it; no production or shared build-policy change was needed.
- Unchanged-source rebuilds refresh compiler timestamps. Both prior committed
  EXEs are rejected by the current timestamp gate. A final x86 timestamp-only
  rebuild overlapped the first publication, so the final hash check correctly
  stopped that delivery. The final pair was republished transactionally and
  both x86 package cases passed again against the final EXE. No runtime code
  changed between those publications.
- Final x64 compiler timestamp: Dec 11 2026 08:29:28; SHA-256
  `104462a388cf980fd13c49a862c95dee36be7a0431ef1f9f4e1698074ceda386`.
  Final x86 timestamp: Dec 11 2026 08:34:29; SHA-256
  `6e83bc0cf6a5cf64446fa5a7e916412e7db6a6d4cf5183de98490863ca28ff9a`.
  Both published package files match their build candidates. The owner-requested
  external x64 EXE copy matches as well; only that EXE was copied.
- Original external disk and configuration, and repository package configuration,
  retain their pre-delivery hashes. Original ROM inputs pass the fixed-XP gate.
  No guest files, INI, snapshot schema, new runtime path or allocator is introduced.

The prior 24 Win95 drawing workloads and 32 capture-region checks apply to
this exact approved source transformation; they were not rerun or relabelled
as new full-application measurements. Their 45.7% median 256-colour interval
reduction remains workload-specific. No stable 16-colour gain is claimed.
The freshly run dual full suites qualify the formal implementation separately.

Executor review compares all 31 full file bodies to the approved transformation,
checks the exact manifest columns, original allocation capacities and retained
continuation/zeroing logic, and accounts for every broader scan hit. Source and
documentation gates pass. S19 and Win98 research and unrelated worktree edits
are preserved; no S19 closure is implied. Owned S20 scratch is retired after
these concise results are promoted. Global build cleanup is not claimed while
the independent investigations retain their scratch.

## S20 completion supplement: sinit uniform storage

Owner request: "好，批准在主工作树把剩下三个 sinit 文件也统一处理，保持极简，不要第二路径。老规矩五件套，编译、测试、发布、提交、推送。"

Baseline 33447298 (production 27146290). The admitted universe is the remaining
three generated files: sinit011 (20 entries, 12 calloc), sinit012 (32, 9 calloc),
sinit013 (29, no calloc). Arrays have capacities 1, 1 and 2 IUH. Preserve all
saves/restores, exact zeroing, labels and algorithms. Five byte getters originally
use malloc(4); they also fit one IUH. No other source or ABI change is needed.
The candidate diff is +86/-162, net -76, across three production mirror files.
The existing source gate extends to all 34 files, 1062 entries and 262 zeroings.
The existing VGA fixture exercises the installed accessors with nonzero/zero
round trips and restores their original state. Both host widths require focused,
full background and isolated native/package regression and publication checks.

The 78 accessors are present in C_Video. Three generated pointer-setting entries
have no found external wiring; ev_glue owns current pointer selection. Uniform
storage does not wire those entries or promise runtime gains from them. No new
performance measurement is claimed; S20's drawing speedup must not be reused as
an estimate for this change. S21 calibration and S19 work remain independent.

Scratch was originally labelled S22: build/t100-s22, two hours, fifteen-minute no-progress
review, 2 GiB. Publish concise results before removing owned scratch. Preserve
all other task directories and user assets. Acceptance is reserved for owner.

Owner additionally requires: "做完了以后跑一个大五件套：全量cached编译、发布、全量单元和全量集成测试、提交、推送" and "另一个会话的不相关改动请你从提交中排除掉，以免干扰。"

Both architecture jobs therefore build all targets in the existing ccache/Ninja
trees, publish the pair, then run every registered background and isolated
native/package case. Tracked source/test/tool inputs are hashed before building,
before publication and after regression to reject concurrent input changes.
Only explicitly named task paths are staged; unrelated changes remain uncommitted.

All three complete source bodies match the admitted transformation reconstructed
in memory from 33447298. Only their three local manifest hashes change; upstream
and subset hashes do not. The existing gate has +7/-7 lines; the existing VGA
fixture adds 58 lines to test all 39 installed accessor pairs with nonzero,
zero and restored values. The source gate also covers all three unwired generated
pointer setters without adding a runtime call path for them.

### S20 completion supplement delivery

Production is exactly three files, +86/-162, net -76 against 33447298:
sinit011 +22/-40, sinit012 +34/-64, sinit013 +30/-58. Tests/gate are two
files, +65/-7, net +58. No other production code, public ABI, shared tree or
build registration changed. All 34 generated files now use invocation-owned
LocalIUH arrays; no heap alternative remains for those 1062 entries. The 262
calloc-derived sites retain exact zeroing. Original LocalFPH placeholders remain;
actual x86/x64 sinit objects have no malloc/calloc imports, but retain free for
those untouched placeholders. This is not an all-SoftPC allocation claim.

Both full cached Release builds pass. Unchanged-source rebuilds refresh the
compiler timestamps, and the old published EXEs fail the timestamp gate as
expected. Both focused suites pass 5/5. Each architecture passes 196 background
cases plus 8 native/audio/package cases: all 408 distinct registered cases have
passing results, no skips. The x86 standard package case initially failed at
stage16/error0 after receiving `supause` instead of `pause`, with child still
running. Its unchanged EXE passes the isolated retry; compact Console passed
first attempt. This input anomaly remains under the existing TODO investigation,
not attributed to C-VID and not hidden as a first-pass success.

Final compiler timestamps and SHA-256:

- x64: Dec 11 2026 09:04:11,
  `9168e15e255733a4b4972dff5eeed9e15db34003511a02ac97f624adb6bc0b4f`.
- x86: Dec 11 2026 09:04:34,
  `8754eb13fce3c3815de8e62624db12d8e47114c7e9e4bbe6174c0dd6014d1760`.

The transactionally published pair matches its build candidates. The requested
external x64 copy matches the same hash. Source/test/tool input hashes remain
unchanged throughout qualification; package/external INIs and original guest
disk retain their pre-run hashes. ROM and mirror provenance gates pass.
No new performance gain is claimed for sinit without a paired workload measure.

Executor review covers the exact three full-file transformations, capacities,
all original saves/restores and clear lengths, installed accessor round trips,
and the finite all-34-file gate with negative controls. The previously deferred
sinit storage item is implemented and removed from TODO. Temporary supplement work is
retired after evidence promotion; S19/S21/Win98 scratch remains untouched.
Unrelated S18 and startup-investigation edits are excluded from staging. The
retained S21 admission staged for this delivery is copied from committed
33447298; the other session's uncommitted S21 extension remains unstaged.
Owner corrects the task identity: this is S20 completion work, not an independent S22.
Commit da2cf240 retains its historical S22 P1 subject; no commit is rewritten.
S21 remains the latest active task; S19/S21 and T100 are not closed by this correction.
