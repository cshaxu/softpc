# T100 S16 Runtime Simplification

Baseline f46f13a1. CURRENT owns admission and status. The owner authorizes
autonomous non-mirror simplification/performance work, including shared code;
increasing mirror differences requires separate approval. No sibling code is
imported. This is a bounded candidate audit, not an audit of every source line.

## Original owner requests

> 很好。继续，准入S16，这次我要你做性能优化；目标是非镜像代码的架构/代码结构精简清理和性能提升，如果能减少镜像代码diff的话是最好的，如果要增加镜像diff才需要审批。这个项目有点像隔壁nxvm正在进行的架构和性能优化任务。基本原则来说，就是如果减少了非镜像代码的代码量、减少了镜像代码的diff、减少了冗余计算量、提高了执行效率和性能、减少状态机数量和复杂度，都算是成功的优化，值得合入。请你审计并开始执行，自行根据我的要求设定目标。

> 另一项工作暂不构建／测试

> 请你一起审计和提交所有其他改动

> 啊？这样就完了？没有别的性能和架构优化要做了？

> 自行设定目标继续寻找下一个最大机会

> 非常好，请你继续。目标是不断的完成架构/代码精简和性能优化

## Finite candidate ledger

| Candidate | Finding and decision | Proof obligation |
| --- | --- | --- |
| GDP access | Linear search repeats for raw/rule access; use the already-defined sub-4096 offset domain as a direct index | All call forms and offsets, independent slot storage and aliases, before/after timing and actual C-VID rules |
| Graphics and mouse | Full refresh repairs original software-pointer updates; conversion builds a complete immutable RGB frame | Retain both; partial updates would need a different ownership contract. The third delivery below measures and implements a frame-local palette without altering those obligations. |
| Executor checks | Read-only checks used locked compare/exchange; continuation replaces those reads through the existing Types atomic boundary | Preserve producer release/consumer acquire, pending count/coalescing, wake and stop semantics; actual CCPU timing and concurrent count proof below |
| Snapshot I/O | Base identity hashing, effective-overlay comparison and reopen validation establish different obligations | Retain validation; no persistent identity cache or format change |

The original first-delivery stopping point was too narrow for the owner's
objective. The owner directs continuation within S16, selecting the next
measured opportunity from the same ledger. Remaining candidates are not
declared fully optimized merely because their responsibilities are necessary.

## GDP ownership and proposed change

Only Compat owns native GDP fields; generated mirror code and CCPU use the
existing raw/rule entry points. Rule mapping preserves the single VGA aggregate
and its low-order aliases. The old rule_address entry described a sub-4096 GDP
domain but had no production caller. Repository-wide search confirms only its
definition, declaration and a historical research normalization regex. Delete
the unused runtime entry and stdint include; keep the research regex, which
does not call or link that function. No native-pointer interpretation is added.

A static scan of literal raw/rule calls across App sources finds 692 distinct
offsets, maximum 3516, including unaligned byte/word offsets. Direct indexing
must preserve those separate keys, not divide all offsets by four. Dynamic
callers were audited separately: 5739 register-selected calls have immediate
constant assignments feeding the offset register, in 1280..1552 (61 values).
The scan reports no unresolved expression; manual inspection of the generated
read/write sequences distinguishes those offsets from native framebuffer data.
The 3516 TraceVector key owns a 40001-byte field, not 40001 extra keys: the
index bound constrains field identity, never its native allocation size.
Field storage stays
separately allocated and stable until GDP destruction. No published frame or
guest address changes; original mirror, shared ABI and snapshot remain intact.

Proposed fixed index: 4096 width/pointer records, approximately 64 KiB on x64
or 32 KiB on x86, in the existing GDP allocation. It removes count, capacity,
stored key, linear search and index reallocation. Fields still allocate only
on first use; failed field allocation must remain retryable. Explicitly reject
out-of-domain offsets. Expected production net reduction: about 20 lines;
focused tests about 15-25 added lines. Measurements and exact diff follow.

## Implemented result and measurement

Production: gdp_state.c +9/-41, gdp_state.h +2/-0, gdp_rule_access.h +0/-4:
total +11/-45, net -34. Existing GDP test adds 19 lines. No new production file,
helper, state machine, cache or mirrored-source change. The fixed index itself
is 65536/32768 bytes (x64/x86), plus existing magic/alignment; this is an explicit
memory-for-lookup tradeoff. Separate field allocation and free ownership remain.
The old index started at 128 records and doubled; its cost depended on accessed
keys. We do not claim reduced memory consumption or measured whole-VM speedup.

The same original CHAIN2 fixture and machine archive are linked with either
the frozen baseline GDP object or the changed object, with the same Release
compiler flags. After the existing independent rule assertions (including the
96-case fill matrix), execute 3000000 real read_mode0_evid[1].w_read calls at
100h+(n&7), resetting original r1/r3 for each call and summing returned words.
CRT clock() measures only that loop, excluding machine initialization/shutdown.
Alternate before/after, after/before, before/after; no test speed threshold.

| Host width | Before seconds | After seconds | Median reduction |
| --- | --- | --- | --- |
| x64 | 0.446, 0.510, 0.417 | 0.331, 0.348, 0.359 | 22.0% (0.446 -> 0.348) |
| x86 | 0.485, 0.607, 0.518 | 0.368, 0.389, 0.387 | 25.3% (0.518 -> 0.387) |

All twelve runs produce checksum 2309948416 and pass original rule assertions.
This measures a controlled C-VID read path, not Windows startup or application
FPS. The later removal of unused rule_address has no benchmark call site.
Regression also covers every 0..4095 key in reverse insertion/forward read
order, stable zero-initialized storage, unaligned keys, width mismatch without
mutation, illegal offsets and zero width, then destroy/recreate and existing
aggregate aliases. Allocation failure handling remains local and retryable;
no allocator fault injection or general out-of-memory guarantee is claimed.

## Owner-added concurrent test relocation

During implementation, another chat moved four native Lib tests. Owner confirms
it is not building/testing, then explicitly asks to audit and submit all other
changes together. This revises S16's delivery scope, without a new active S.
All four move from test/integration/lib to test/lib/integration: Console display,
Window modal, Window retirement and native MIDI. Byte/line comparison shows two
files identical; the other two change only the relative window_frame fixture
include. Assertions and native behavior are unchanged.

Root CMake drops the separate subdirectory; Lib's existing registration helper
now owns all four. The duplicate 39-line integration CMake file is removed.
Names become lib.integration/*; integration class, desktop/native_audio labels,
30-second budgets, native resource locks and -UNDEBUG are preserved. MIDI stays
available as a capability probe on non-Windows; actual native Window/Console
tests remain Windows-only. Imports must include test/lib and root register.cmake,
verify_test_boundaries.cmake and test_boundaries_selftest.cmake together; the
old integration tree/root registration must be removed. No public runtime API
or production shared file changes. NXVM is not claimed synchronized.

The boundary gate permits owning integrations without requiring a matching
source subdirectory, but still rejects outward includes and foreign fixtures.
Its added positive/negative probes cover both facts. Existing registration
negative cases reject mixed/missing execution classes and native unit labels.
Manifest and current source-layout/test documentation follow the relocation.
Independent Lib configuration/build and final qualification are recorded below.

## Final qualification

- Cached Release x64/x86 builds complete. Existing mirror diagnostics remain;
  changed non-mirror code and standalone Lib build have no warnings/errors.
  An initial test variable named byte collided with an original macro; rename
  that local to field and rebuild before qualification. No production workaround.
- Each product width passes 195/195 background and 8/8 desktop/native-audio
  tests on the first full test run: 406/406, no skipped cases. These include
  actual generated C-VID, both CPU profiles, snapshots, frame/mode switching,
  runtime restart and package routes. This is not new manual guest acceptance.
- Independent test/lib configures and builds all targets under the stable
  gcc-x64-lib-tests Ninja tree; 73/73 background tests pass. CTest JSON confirms
  all four native cases in both standalone and embedded trees, with identical
  classes, native labels, 30-second timeout and resource locks. Native bodies
  execute through the product trees, not an extra standalone desktop campaign.
- Self-review clarifies that the 4096 bound describes field offsets, not the
  payload extent (TraceVector is larger). After that comment-only edit both
  CPU-profile Compat targets rebuild; both GDP tests pass again. Production
  GDP object hashes are unchanged, so the qualified published machine code is
  unchanged: x64 49f7efae2b675afe525b12ffc00f7529b4cc31287d32ff4d9f15cfdfc303ad3c;
  x86 693277b95d33d39cfff6f67ec01a648d24b84d77b19f34e17353a2091fd9afe4.
- Root documentation, mirror, dependency, Types, manifest and test-boundary
  checks pass. No change under mirrored sources or any public production tree.

Publication transaction verifies candidate/destination SHA-256 equality:

| Artifact | Embedded compiler timestamp | SHA-256 |
| --- | --- | --- |
| softpc32.exe | Dec 10 2026 11:42:36 | 4ddbe793be76af1f171b96d81b694827d9395c35392326611126e840899f9028 |
| softpc64.exe | Dec 10 2026 11:42:29 | 4c5c2db8bced1a4455f93ceb1f0c8f9c3f62bc930bfa30f6e55419a4b99cf2fe |

INI remains 403b1e1b8b728fb83f2bbf18ff08cbf5696f20a87f580d75caad482905ffd8aa;
guest media and snapshots are unchanged. Timestamp gates verify fresh compiler
literals in both candidates; final publication is independently hash-checked.

Git diff --numstat f46f13a1 cd8f82ca, with rename detection, separates:
production C/H +11/-45 (net -34); test C/H +21/-2 (net +19); CMake build/test/
boundary scripts +23/-47 (net -24). Code plus build/check scripts total net -39,
one fewer build file. Documentation and manifest lines are reported separately
by Git and are not presented as executable-code savings. Mirror delta is zero.

Executor review confirms stable field pointers, unchanged aggregate aliases,
single allocation owner, failure-before-publication and complete cleanup.
All user-authorized concurrent changes have been reviewed, including retained
assertions and standalone package dependencies. No sibling repository was
modified or declared synchronized. Task scratch is removed after these results
are promoted; stable caches persist. Coordinator reviews the actual pushed
implementation before reporting S16 ready for owner acceptance; T100 stays open.

## Coordinator actual-commit review

Reviewed pushed cd8f82ca against the original admission and the subsequent
all-changes authorization, including the concrete GDP implementation, complete
test relocation, registration/boundary changes, manifests, documentation and
published artifacts. No additional defect was identified in this bounded diff.
Stable native field ownership, low-order alias behavior and raw/rule single
storage authority remain intact. The metadata tradeoff is explicit. Four native
test bodies retain their assertions; imports have the required root helper
changes listed above, and no test acquires an outward dependency.

Cleanup and documentation checks pass; no temporary task directory remains.
The coordinator records delivery readiness, not owner acceptance or S closure.
S16 awaits the owner and T100 remains open.

## Continuation: executor read-only atomics

Continuation baseline 873d708b. The next selected opportunity is the ordinary
CPU instruction boundary, ahead of dirty-frame conversion and explicit snapshot
I/O: c_main.c checks has_pending_executor_event after each quick-mode instruction.
This ranking follows call frequency and measured cost, not a claim to have
profiled every guest workload. Graphics conversion still admits a frame-local
palette experiment; snapshot hashing and reopen checks remain distinct duties.
Neither is rewritten in this batch.

The two pending sources used InterlockedCompareExchange(value, 0, 0) for a
read. Convert their storage and every writer/reader together to existing
lib_atomic_i32. Acquire loads observe release producers. Consumption keeps
its existing compare/exchange decrement, now using the observed value supplied
by a failed CAS instead of issuing another locked read. The timer remains a
count; control wake remains a coalesced bit. No new flags, wait loops, queues,
threads, public functions or synchronization wrappers are introduced.

The same-pattern scan of non-mirror App production C finds one additional
read-only InterlockedCompareExchange in compat/ccpu/lifecycle.c. Convert that
exit flag and both stores consistently, removing windows.h from this file.
Do not change its executor-depth condition, observer ownership, outer unwind,
stop/wake ordering or reset. All non-mirror production hits are now handled;
test-only synchronization is not a production performance target. Shared
Types is unchanged; its MSVC fallback may still use Interlocked internally.
The measured compiler is the supported GCC build, not an MSVC speed claim.

There is no atomic snapshot of both pending sources, before or after this
change. Their individual publication remains atomic and release/acquire.
The auto-reset Windows event still latches a producer signal between the idle
check and wait; no wait or SetEvent is removed. A wake posted before consumption
may coalesce exactly as before, and one after successful consumption survives.
Clear/reset is still performed by its existing lifecycle owner. The guest and
all device mutations remain on the single executor; no timer callback executes
guest code. Neither timing frequency nor mirror source is changed.

### Measurement

A disposable probe extracts the exact pending globals and function from the
frozen baseline/current source, uses the same Release compiler flags, and makes
50000000 empty-pending queries. Three before/after pairs, seconds:

| Width | Before | After | Result |
| --- | --- | --- | --- |
| x64 | 1.063, 1.058, 1.049 | 0.074, 0.059, 0.065 | All query sums zero |
| x86 | 1.095, 1.060, 1.080 | 0.039, 0.036, 0.051 | All query sums zero |

This isolated function result is not a whole-emulator speedup. A second probe
links the real platform translation unit, real CCPU and existing machine/mock
PCM/MIDI objects. It creates a disposable floppy, resets the real machine and
runs a CLI / ECX=3000000 / EAX=0 / INC EAX / DEC ECX / JNZ loop, then exits by
an isolated fixture BOP. No guest asset is modified. The host timer is stopped
and pending ticks cleared before the timed interval. DEBUG instruction tracing
is not used, so the original quick path is exercised. Initialization and cleanup
are outside the interval; CRT clock() readings measure host elapsed duration.
The same archive is used on each side; only the platform translation unit is
replaced. This isolates the pending-access change, before the separate lifecycle
flag conversion. Every run verifies EAX=3000000 and ECX=0.

| Width | Before seconds | After seconds | Median elapsed reduction |
| --- | --- | --- | --- |
| x64 | 0.896, 0.833, 0.809 | 0.832, 0.751, 0.767 | 7.9% |
| x86 | 0.860, 0.870, 0.857 | 0.738, 0.796, 0.813 | 7.4% |

This is a CPU-bound controlled workload, not DOS/Windows FPS or boot timing.
No noisy timing threshold is added to the test suite. Temporary probe source,
objects, executables and logs are removed after qualification.

### Correctness and scope

Extend the existing platform_failure_smoke inclusion fixture: a real producer
thread invokes the actual clock callback 100000 times while the controller
consumes through the actual CAS helper. The test asserts exact total delivery,
empty completion, wake coalescing and a new wake after consumption. It adds no
production testing entry. Existing dispatch tests retain tick-before-control,
callback exit leaving the pending wake intact and reset/clock failure checks.
Existing machine lifecycle and runtime tests cover cross-thread stop, HLT wake,
restart and continuation. The test controller's CTest timeout remains the hang
budget, not a new product timeout.

Production delta for this batch: platform.c +19/-14; lifecycle.c +8/-5;
combined +27/-19, net +8, principally explicit memory-order line wrapping.
The substantive simplification removes write-type reads, a redundant CAS reload
and a Windows include, with no extra state. Existing test C +50/-9, net +41:
41 lines add the concurrent/count/coalescing regression; nine existing native
stores migrate to the same atomic contract. Mirror and public package deltas
are zero. Full qualification and publication results follow when complete.

Disassembly of both widths confirms the two locked CMPXCHG reads become MOV
loads; the consumption compare/exchange remains atomic. The root source-boundary
gate initially rejected atomic.h because its Types exemption named only file.h.
Types already owns compiler atomics and permits every component to depend on
them; Machine already uses this exact header. Extend that existing exemption
to atomic|file (+2/-2), retaining all other private-header restrictions. This
is a root governance correction, not a public package API change.

### Continuation qualification and publication

Cached full Release builds pass on both architectures, with no non-mirror
warnings/errors. Initial x64 qualification passed 194/195 background cases;
the sole failure was the Types include-boundary omission described above.
After the two-line rule update, that check passes. x86 passes all 195/195;
both widths pass all 8/8 desktop/native-audio cases. Final total is 406/406
unique cases; this is not a claim that the first run was entirely green.
Both SPC386/SPC486 unit profiles are included by the existing matrix; production
and integration remain SPC486. No new manual guest acceptance is claimed.

The independent Types/private-boundary rules, mirror manifest, input/lifecycle,
continuation, snapshots, native audio and package regressions pass. Documentation
and diff checks also pass after the final evidence changes. Public source/test
trees are unchanged in this continuation, so no public manifest is rewritten.
The root include gate changes +2/-2; production +27/-19 and tests +50/-9 remain
as itemized above. There are no added files, production states or mirror points.

Transaction publication and independent SHA-256 checks agree:

| Artifact | Compiler timestamp | SHA-256 |
| --- | --- | --- |
| softpc32.exe | Dec 10 2026 12:01:13 | 2aa9dd0deba78b3af2f9912f464910be95bf56b0ecb81ed9618d7f5d83c63115 |
| softpc64.exe | Dec 10 2026 12:01:08 | 59050eb6a2178e7965f5c90540c084bf483e6beb2ee059b5dd09a2fe92a776b1 |

INI SHA-256 remains 403b1e1b8b728fb83f2bbf18ff08cbf5696f20a87f580d75caad482905ffd8aa;
media and snapshots are untouched. Temporary benchmarks and logs retire after
these measurements are promoted; reusable Ninja/ccache caches remain.

Executor self-review checks all readers and writers of the three atomic values,
release/acquire pairing, failed-CAS expected-value reuse, timer count versus
coalesced control semantics, event-wait ordering, lifecycle clear/exit ownership,
and unchanged public ABI. Existing source authority allows Types compiler
atomics; no outward dependency or test-only production entry is introduced.
The concurrent regression does not prove every scheduler interleaving or counter
overflow, and the CPU benchmark does not measure graphical guest workloads.

### Continuation coordinator actual-commit review

Reviewed pushed d0e55203 against 873d708b, the owner continuation request and
Types/Compat ownership. Rechecked the actual three atomic storage sites and
all readers/writers, pending-consumption loop, original event-wait path,
executor-depth condition, extended fixture and root boundary rule. No further
defect was identified in this bounded change. All 406 cases are accounted for,
including the corrected initial gate failure; only the pending change is
attributed the measured CPU benefit. Public eight-tree and mirror deltas are
zero, and candidate/official EXE hashes agree. No downstream sync is claimed.

Task scratch is removed and cleanup check passes. A separately running CTest
process was confirmed to target the NXVM tree; it was neither stopped nor
modified and did not own this task scratch. S16 awaits owner acceptance; T100
remains open. This delivery does not declare graphics/snapshot optimization
exhausted.

## Third delivery: frame-local graphics conversion

Baseline 1830edd8. The owner directs continued architecture/code simplification
and performance work in S16. Select two bounded experiments: actual graphics
frame conversion and SHA block-copy avoidance. Keep only demonstrated benefits;
there is no whole-project optimality claim.

### Implemented path

Driver previously assembled 0x00RRGGBB from three RGBQUAD members for every
pixel. Assemble the 256-entry palette once per produced frame, then use one
indexed lookup per pixel. The palette is 1024 bytes of call-local stack storage,
not a persistent cache. It exists only after valid DIB geometry/format, dirty
admission and successful frame preparation. No new allocation, generation tag,
invalidation state, helper, public interface or renderer is added.

Remove the three repeated width/height/stride assignments: the existing Lib
frame_prepare_graphics contract already verifies those values for reused frames
and initializes them for newly allocated storage. Lib remains the sole owner of
storage geometry. All pixels are still generated into the producer's reusable
owned slot; no host DIB pointer is retained or published. Mouse refresh and
complete-frame/dirty/slot semantics remain unchanged.

Similar-issue search of non-mirror Machine/Compat RGB packing finds the other
occurrence in Driver's 16-entry text palette. That already operates once per
palette entry rather than per character, so retain it. Do not combine the two
loops into a new abstraction. Text glyph and code-page resources have distinct
formats and ownership; no unrelated text path rewrite is included.

Production driver.c +8/-8, net zero; existing vga_frame_smoke.c +10/-0. No new
file or production state. Extend its real 3x2 padded-row publication case to
all 256 indices, set a nonzero reserved byte, and require exact 0x123456 output.
Its existing full-frame independent RGB oracle also checks every result.
Existing palette-only, no-dirty, invalid header/format and real mode transition
assertions remain. No production testing API is introduced.

### Graphics measurements

Compile a task-owned copy of the existing real VGA fixture with the same
Release flags. Link either the frozen baseline or changed Driver object with
the identical remaining machine/archive/mock-audio objects. Inside its normal
mode 63h and 12h paths, mark damage and call the actual public driver.copy_frame
2000 times on the prepared reusable frame. Compare all final pixels using the
existing independent oracle. The full existing fixture, including original
mode transitions and the added 256-index regression, must pass on both sides.
Clock readings bracket the 2000 calls, not machine boot or teardown. Runs are
before/after, after/before, before/after; no timing threshold becomes a test.

| Width / content | Before seconds | After seconds | Median elapsed reduction |
| --- | --- | --- | --- |
| x64 / 1024x768 | 2.411, 2.729, 2.637 | 1.234, 1.248, 1.309 | 52.7% |
| x64 / 640x480 | 0.995, 1.077, 1.017 | 0.545, 0.542, 0.566 | 46.4% |
| x86 / 1024x768 | 2.576, 2.677, 2.450 | 1.298, 1.323, 1.215 | 49.6% |
| x86 / 640x480 | 1.141, 1.057, 1.092 | 0.530, 0.517, 0.514 | 52.7% |

These are conversion/publication-boundary costs, not whole-guest FPS or window
painting timings. All twelve full fixture runs pass. Very small synthetic
frames pay a fixed 256-entry conversion; no size-based fallback is added.

### Rejected snapshot candidate

Keep production media_snapshot.c unchanged. A scratch-only candidate let the
same SHA compression function consume complete input blocks directly, retaining
the existing partial-block buffer. Measure 64 MiB in 4096-byte updates using
exact baseline/candidate hashing bodies with current Release flags. An independent
Node crypto hash verifies every result:
8e9f5861d28f21bc6dd13363ca6345a43f91b7ae4bf07bd81883d9621f52ea02.

| Width | Baseline seconds | Candidate seconds |
| --- | --- | --- |
| x64 | 0.508, 0.544, 0.549 | 0.532, 0.548, 0.525 |
| x86 | 0.497, 0.460, 0.501 | 0.483, 0.514, 0.524 |

The small x64 median difference is within observed variation and x86 is slower.
Reject the candidate rather than add an unproved fast path. This experiment
measures hashing alone, not total disk I/O. Base identity, effective-overlay
comparison, reopen validation and the snapshot format remain intact. Larger
I/O changes require separate evidence and a simpler valid ownership contract;
no persistent hash cache or new Storage enumeration API is introduced here.

### Third-delivery qualification and executor review

Cached x64/x86 builds pass without non-mirror warnings or errors. Each width
passes all 195 background and 8 native/desktop tests on its first qualification
run: 406/406. The existing matrix includes both SPC386 and SPC486 unit coverage;
production/integration remain SPC486. The full actual VGA fixture, package,
audio, frame/lifecycle, snapshot and architecture/manifest gates pass. No new
manual guest acceptance is claimed.

Transaction publication and independent hashes agree:

| Artifact | Compiler timestamp | SHA-256 |
| --- | --- | --- |
| softpc32.exe | Dec 10 2026 12:17:18 | f6c1b40ae10646e30ffc02bef50f3b884a707a9b3e36b57f16e47681eeb13841 |
| softpc64.exe | Dec 10 2026 12:17:11 | 5272dd1ff8e74f3d29cfdabb3b4077419170e8394ae290c0d123688a26092fc9 |

INI remains 403b1e1b8b728fb83f2bbf18ff08cbf5696f20a87f580d75caad482905ffd8aa.
No guest media or snapshot changed. Public eight trees and mirror have zero
delta; no manifest or interface migration is needed. Source +8/-8, test +10/-0,
no new file, and no build/gate script changes.

Executor self-review confirms complete palette initialization, unsigned-byte
indices, zero high byte, unmodified row padding, success-only frame production,
and frame-local lifetime. Lib preparation already owns all three removed
geometry assignments on both allocation and reuse. Existing failure/dirty
ordering is unchanged. Keep the existing separate text-palette loop, whose work
is already per palette entry. Task scratch and rejected experiments retire
after evidence promotion; stable caches remain.

### Third-delivery coordinator actual-commit review

Reviewed pushed a728026d against 1830edd8 and the owner continuation request.
The actual diff confines production changes to one Driver function; its 256
initialized entries cover every byte index, preserve the zero reserved output
byte and use call-local storage only. Removed geometry writes duplicate the
existing Lib prepare contract on both new and reused slots. The test invokes
the real Driver and independently checks all pixels, including padded rows.
No public/mirror/format or stop/ownership semantics changed. The rejected hash
experiment left no production diff.

All 406 qualification cases pass, published hashes agree, and cleanup is complete.
No new issue was found in this bounded actual-diff review. S16 remains open for
owner acceptance and further direction; T100 remains open.
