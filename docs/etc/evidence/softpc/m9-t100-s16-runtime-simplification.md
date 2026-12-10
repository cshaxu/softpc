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
| Graphics and mouse | Full refresh repairs original software-pointer updates; conversion builds complete immutable frames | Retain both; partial updates would need a different ownership contract. Third/fourth deliveries measure frame-local palette/attribute reuse without altering those obligations. |
| Executor checks | Read-only checks used locked compare/exchange; continuation replaces those reads through the existing Types atomic boundary | Preserve producer release/consumer acquire, pending count/coalescing, wake and stop semantics; actual CCPU timing and concurrent count proof below |
| Snapshot I/O | Base identity hashing, effective-overlay comparison and reopen validation establish different obligations | Retain validation; fourth delivery batches base reads without a persistent identity cache or format change |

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

## Fourth delivery: frame-local attributes and base-read batching

Owner continuation: "再来啊". Baseline cd4fe7f870c251cebb898cb926196dc5bc3833bc;
the worktree was clean. This is another bounded S16 delivery, not a claim that
every runtime optimization is exhausted. No new S or T is admitted.

| Candidate | Decision and boundary | Proof |
| --- | --- | --- |
| Repeated text attributes | Resolve all 256 byte attributes once in each produced frame; keep original Compat underline decision and both owned outputs. | Actual Driver comparison below; existing all-attribute, font-bank, underline, geometry and output-equality assertions. |
| Base-file verification granularity | Read up to 64 KiB instead of archive-page-sized 4 KiB; same loop, hash, size/tail/error checks. | Real Storage comparison below; added positive and corrupted-tail regression. |
| Persistent identity/font caches or new Storage API | Do not introduce them. Lifetime/invalidation complexity is unnecessary for these improvements. | Both accepted changes use automatic local storage and existing calls only. |

The table is this delivery's finite candidate universe. Both retained candidates
must pass the actual before/after fixtures and full qualification. Existing
snapshot validation at prepare and reopen remains necessary: neither is removed.
Archive dirty-page enumeration remains 4 KiB; only verification read size changes.

### Measurements and limits

Use frozen baseline/candidate source copies, existing Release compile commands,
and the same cached objects/libraries. No product source rewriting at build time.
For each architecture run baseline/candidate, candidate/baseline,
baseline/candidate. The copied actual VGA fixture times 100,000 copy_frame calls
after explicitly marking producer damage at its existing 80x25 and 80x60
geometry checks. Its original assertions still run. The copied media fixture
times four actual verify_base calls on a disposable 64 MiB file opened through
Storage. Its 4096-byte repeating pattern has byte i = (i*13+7) mod 256; independent
Node SHA-256 is 8e9f5861d28f21bc6dd13363ca6345a43f91b7ae4bf07bd81883d9621f52ea02.
All twelve VGA and twelve media fixture runs pass; retained production source
hashes exactly match the measured candidate files.

| Path / architecture | Baseline seconds | Candidate seconds | Median reduction |
| --- | --- | --- | --- |
| Text 80x25 / x64 | 2.395, 1.548, 2.417 | 1.737, 1.712, 1.759 | 27.5% |
| Text 80x60 / x64 | 5.071, 5.028, 4.947 | 3.177, 2.264, 3.247 | 36.8% |
| Text 80x25 / x86 | 2.526, 2.741, 2.641 | 2.082, 2.076, 2.119 | 21.2% |
| Text 80x60 / x86 | 5.741, 5.761, 5.592 | 4.159, 4.045, 3.730 | 29.5% |
| Base verification / x64 | 1.579, 2.584, 2.630 | 1.020, 2.336, 2.297 | 11.1% |
| Base verification / x86 | 2.575, 2.650, 2.239 | 2.204, 2.358, 1.781 | 14.4% |

Another repository's build was active; the variation is material. These are
local path timings, not whole-emulator speed or a guaranteed percentage.
One 80x25 x64 pair reverses, despite lower candidate medians on both widths.
The deterministic work reduction is independent of timing: attribute resolution
falls from 2000/4800 to 256 calls per measured frame, and the unchanged read loop
requires 1024 rather than 16384 Storage reads per 64 MiB verification (derived
from the loop bounds, not a separately instrumented I/O counter).
This is the public Storage-call count. Restoring an overlay still lets Storage
split that read into its own 4-KiB pages; no 16-fold kernel-I/O reduction is
claimed for that path. Preparation opens or borrows a non-overlay base, matching
the measured path. No Storage behavior or error contract changes.

The initial scratch fixture used wrong geometry field names; compilation failed
before measurement. A second probe placed its loop before a later assertion
that intentionally expected pending damage, consuming that damage in baseline.
Move measurement after the existing completed-frame assertion in the geometry
loop; do not alter the product or weaken the original assertion. These discarded
probe attempts are not product failures or successful qualification runs.

### Implementation and focused review

Two production files: +9/-5, net +4. Existing media test: +29/-0. No new tracked
file, public API, shared tree, mirror diff, snapshot schema or configuration
change. Text cells remain separately owned by Console and Window; glyph indices
come from each actual source cell. Font selection, colours and underline share
only a call-local 256-entry table. Hardware semantics remain in Compat, and the
single executor makes mode state stable for this call. There is no persistent
cache, invalidation flag, extra frame copy or alternate small-frame route.

The table costs 1280 bytes of automatic storage; very small synthetic frames
can cost more than before. Normal measured text frames contain thousands of
cells. Media verification adds 60 KiB of automatic storage, allocated only on
the existing nonrecursive verification call. No heap allocation/failure branch
is introduced. The archive page size, serialized bytes and all hash/error checks
are unchanged. The existing golden serialized-media digest remains a regression.
The same Release compiler with -fstack-usage reports verify_base at 65,808
bytes on x64 and 65,736 on x86. Both PE headers reserve 2 MiB stacks; the Base
worker creation uses that default. This measures this function, not an exhaustive
maximum-stack bound for every future caller.

New check_base_tail writes 64 KiB plus 512 bytes through the existing fixture,
verifies the correct digest, then changes the final byte and requires rejection.
It closes each medium before mutating the disposable file. The ordinary fixture
then overwrites that same disposable path and runs its prior archive coverage.
Text coverage reuses the existing exhaustive 256-attribute and both font-bank
selection loops rather than duplicating them in another test.

Similar-work sweep: inspect vm_driver_copy_text/graphics, Compat font/style
production and verify_base/capture_slot/media_prepare_slot/archive restore.
Keep the now per-entry palettes; font gathering still owns two distinct output
banks; character maps still populate separately owned Console resources.
Capture compares effective content with base pages for archive semantics, so its
4-KiB operations are not replaced blindly. Prepare and reopen identity checks
protect distinct lifetime boundaries. No additional defect is claimed.

### Fourth-delivery qualification and executor review

Cached x64/x86 builds pass without warnings or errors in their build logs.
Both widths pass 195/195 background and 8/8 desktop/native tests on the first
qualification run: 406/406 total. SPC386 and SPC486 units remain in the matrix;
production/integration remain SPC486. VGA frame, media archive, cross-process
snapshot, package, native audio and all source/manifest/dependency gates pass.
No new manual guest or whole-emulator performance acceptance is claimed.

Transaction publication and independent hashes agree:

| Artifact | Compiler timestamp | SHA-256 |
| --- | --- | --- |
| softpc32.exe | Dec 10 2026 13:16:21 | 608840e1d6514d393d1c225aa4fdfa4de503efe07376a31d8a273f4023ff086f |
| softpc64.exe | Dec 10 2026 13:16:12 | 8e27fa028c4b764446053f68655f80068a4971f4f517bf651f7788cf9eff07f0 |

INI remains 403b1e1b8b728fb83f2bbf18ff08cbf5696f20a87f580d75caad482905ffd8aa;
guest media and snapshots are untouched. Public eight trees and mirror have
zero delta. Documentation governance and whitespace checks pass.

Executor actual-worktree review confirms: all 256 table entries are initialized;
the index remains an unsigned byte; every cell supplies its own glyph; no table
pointer escapes the call; original Compat remains the sole underline authority.
Read size is bounded by remaining bytes, failures still return before hashing
unread bytes, and allocation/ownership/stop paths are unchanged. Tests retain
the prior golden archive, both font banks and complete frame comparisons.
Only owned task scratch is retired after evidence promotion; stable caches stay.

### Fourth-delivery coordinator actual-commit review

Reviewed pushed 6c4acb2b17e18339a65badd4b933c7a9d241f6fe against cd4fe7f8,
the owner continuation and the active packet. The two production changes match
the measured candidates exactly. The read-size change is independent of archive
page size; the text table is fully initialized and call-local, with no mutation
or borrowed-pointer lifetime added. Existing hardware decoding, frame ownership,
snapshot checks and failure paths remain the single production routes.

The committed regression covers a real file spanning the new read boundary,
including last-byte corruption; existing text coverage remains exhaustive over
byte attributes and font selection. Build logs contain no warnings/errors and
all 406 qualification cases pass. Published candidates and destination hashes
match, INI/media/snapshots are unchanged, and public/mirror diffs are empty.
The actual source delta is +9/-5 and test delta +29/-0. No new quality issue
was found in this bounded review. Disposable work is removed and the cleanup
residue check passes. Await owner acceptance; S16 and T100 remain open.

## Fifth delivery: measure fonts, retain batched media capture

Owner continuation: "继续啊". Baseline ac9b0a85b393842b0b5da34c1b2b4f6e274e8129,
clean worktree. Existing S16 ownership, two-hour/no-progress budgets and scratch
root apply. The finite candidate set is three isolated font simplifications and
one media-capture batching change; only measured non-regressing work is retained.

### Rejected font candidates

Keep video.c unchanged. Test (1) a flat conditional glyph/padding loop,
(2) a flat masked loop, and (3) one bank-copy loop shared by the two banks.
All preserve output in the existing real VGA fixture, but none provides a
consistent performance improvement. Fewer source lines alone do not justify
slowing normal text production. No new font cache or output path is introduced.

Compile frozen baseline/candidate objects with their actual Release command;
link each into the existing complete VGA fixture with the same remaining
objects. Time 200,000 actual Machine font calls at heights 8/16/32 and 100,000
dirty Driver frame calls at 80x25. Alternate before/after, after/before,
before/after on each width. All 36 fixture runs pass. Median seconds below are
ordered height 8 / height 16 / height 32 / complete text frame workload:

| Candidate / width | Baseline | Candidate |
| --- | --- | --- |
| Flat conditional / x64 | .515 / .866 / 1.000 / 1.583 | 1.631 / 1.565 / 1.702 / 1.864 |
| Flat conditional / x86 | .505 / .861 / 1.695 / 1.851 | 1.387 / 1.619 / 2.169 / 2.277 |
| Flat mask / x64 | .475 / .897 / 1.034 / 1.607 | 1.120 / 1.169 / 1.190 / 1.739 |
| Flat mask / x86 | .579 / .980 / 1.832 / 1.904 | 2.910 / 2.864 / 2.847 / 2.958 |
| Bank loop / x64 | .480 / .860 / 1.085 / 1.537 | .700 / .904 / 1.076 / 1.666 |
| Bank loop / x86 | .495 / .818 / 1.546 / 1.829 | .636 / .995 / 1.934 / 1.947 |

The flat candidates visit every slot row even for short fonts; the retained
original combines bulk clearing with extraction of active rows only. Timing
does not establish a complete compiler/microarchitecture explanation, and no
whole-guest speed claim follows from these probes.

### Accepted capture change

capture_slot reads base/effective bytes in 64-KiB blocks, then compares their
original 4-KiB archive pages. Only changed pages allocate records, in the same
order and with the same tail lengths. SHA-256 sees identical ordered bytes.
Readonly/direct capture still creates no overlay records. No private Storage
access, dirty-page enumeration API, persistent cache or snapshot format changes.

Use a copied existing media fixture and the actual capture implementation with
its Release fixture flags. Compare four captures of a disposable 64-MiB base
per timed interval, including archive disposal and result assertions. The base
uses the prior 4096-byte i*13+7 repeating pattern and independent Node digest
8e9f5861d28f21bc6dd13363ca6345a43f91b7ae4bf07bd81883d9621f52ea02.
An empty overlay and an overlay with one 4096-byte 0x55 page per MiB both assert
the expected digest, exact changed-page count/order and every changed byte.
All twelve full media fixture runs pass, including the prior golden codec.

| Width / overlay | Baseline seconds | Candidate seconds | Median reduction |
| --- | --- | --- | --- |
| x64 / empty | 2.475, 2.558, 2.717 | 2.337, 2.200, 2.539 | 8.6% |
| x64 / sparse | 2.495, 3.126, 2.542 | 2.206, 2.249, 2.400 | 11.5% |
| x86 / empty | 2.777, 2.410, 2.898 | 2.380, 2.248, 2.255 | 18.8% |
| x86 / sparse | 2.681, 2.518, 2.749 | 2.524, 2.233, 2.578 | 5.9% |

These local fixture timings vary with host load; they do not measure complete
snapshot save latency or whole-emulator performance. The two public read calls
per block fall from 32,768 to 2,048 per 64 MiB (derived from loop bounds).
Storage still splits overlay reads internally, so this is not a claim of
16-fold fewer kernel reads. No timing threshold is added to tests.

### Boundary, failure proof and actual scope

Production media_snapshot.c +13/-8, net +5; existing media test +36/-0. No new
tracked file or public/mirror changes. The additional local loop expresses the
two distinct granularities, not a second capture implementation. Buffer storage
grows by 120 KiB during nonrecursive capture. The actual GNU89 Release compiler's
stack report is 131,392 bytes on x64 and 131,264 on x86 for capture_slot; both
product stacks reserve 2 MiB. No allocation state or cleanup mechanism is added.

The expanded existing 64-KiB-plus-512-byte test checks changes before and across
the batch boundary, an allocated but unchanged overlay page, exact output offsets
and lengths, and a one-shot allocation failure after the first saved page.
Failure must leave the caller's prior archive intact. The test-local allocation
wrapper affects only this existing private compilation unit, never Storage or
production exports. Original and retained code pass on both widths. A scratch
mutant that removes the outer error guard fails the intended NO_MEMORY assertion
on both widths: x64 exit 3, x86 exit 0xc0000409. This proves the test catches
an inner-loop failure being overwritten by a later successful read/allocation.

Initial full x64 compilation rejected a C99 for-declaration in this GNU89 Compat
target. Move the local into the existing declaration area and declare the page
pointer at block entry; do not change target language or algorithm. Rerun both
positive/negative probes and complete qualification after this mechanical fix.
The performance candidate differs only by those declaration placements.

Similar-work review keeps original font extraction, mandatory identity checks,
Storage overlay ownership and 4-KiB serialization. Win32 base handles retain
their existing read sharing; no media mutation or guest concurrent access is
introduced. Batching is confined to capture_slot, with existing first-error
handling, base close and archive disposal. Retire all rejected probes and raw
logs after promoting evidence; no rejected font implementation ships.

### Fifth-delivery qualification and publication

Final cached x64/x86 builds pass without warning/error diagnostics. Background
tests pass 195/195 on each width (139.13 and 101.87 seconds). x64 native first
run passes six of eight; package and compact package fail at monitor pause
handoff with extra characters preceding pause (stage16, child still running).
Both unchanged tests pass in a serial isolated retry (5.43 seconds). Desktop
is Active on inspection; no disconnect or capture-batching root cause is
asserted. The existing deferred package investigation receives this observation.
x86 native passes 8/8 on its first run (14.14 seconds). Thus all 406 registered
cases have passing results, not a first-pass all-green claim; no skips.

Publication uses the existing CMake transaction and verifies both destination
SHA-256 values against the tested candidates. Compiler timestamp literals are
fresh, and each executable reserves 2 MiB of stack:

| Artifact | Compiler date/time | SHA-256 |
| --- | --- | --- |
| softpc32.exe | Dec 10 2026 13:42:03 | 5a30276cf142626442f3feeedfe91fbbfe1fb1c52508a6e1de4e3fe66e8eee0e |
| softpc64.exe | Dec 10 2026 13:41:57 | e1d81374f83f2793752d3704fb2c7052367e3c49af5e517d49bf359ec8626566 |

The user INI remains SHA-256
403b1e1b8b728fb83f2bbf18ff08cbf5696f20a87f580d75caad482905ffd8aa.
Guest media and snapshots are unchanged. Public eight trees and mirror diff
are unchanged. Source +13/-8 and test +36/-0 are counted against ac9b0a85;
documents and the two executable artifacts are separate delivery changes.

Executor review checks the actual loop bounds, final short block, unchanged
4-KiB page ordering, first-error propagation, partial archive disposal and
prior archive preservation. The only production caller remains snapshot_image;
no public API, persistent state or alternate capture route is added. The local
buffer tradeoff is explicit, not an unbounded memory-growth claim. Existing
golden serialization and new boundary/failure assertions pass on both widths.

### P10 actual-commit review

Coordinator reviews pushed implementation bc1da682b61718c7b4ece549d05950db5f5b6ce5
against baseline ac9b0a85, the owner request, applicable boundaries and recorded
proof. Nine changed paths comprise one production file, its existing test,
five documentation records and two EXEs. Production +13/-8, tests +36/-0;
documentation +149/-9. No public-tree or mirror change, persistent cache,
second implementation, new framework or snapshot compatibility change appears.
The failure test's one-shot behavior proves that a later successful allocation
cannot overwrite an earlier failure. The extra 120-KiB temporary stack and
local-only performance claim remain explicitly bounded. No blocking quality
issue is found in this change. The unrelated intermittent package input failure
is recorded without claiming it fixed.

All S16 jobs have ended and its disposable scratch is removed. The global
cleanup check reports a newly created win98-side-investigation directory;
preserve this unrelated work rather than deleting another investigation.
Tracked worktree is clean after P9. This review does not claim the entire
build directory contains only caches, nor close S16 or T100. Await owner acceptance.

## Startup investigation continuation

Owner: "自行设定目标执行。我对比的对象主要是，比如win3.1从输入win到完成桌面加载这种"
and "或者win95的启动". Owner supplies existing NTVDM64 Win3.1/Win95 launchers
and permits the installed SoftPC Win95 medium plus current published package
for comparison. Baseline dcb1cdb43add197a7dc2ddda7a6fbe59929458f9. Preserve original
configurations, media and installations; use S16 disposable copies/overlay.

Finite investigation ledger: (1) launcher/CPU/driver/media comparison;
(2) Win3.1 command-to-ready baseline; (3) Win95 start-to-ready baseline;
(4) dominant execution/wait/presentation attribution and minimal candidate.
Each member requires measured evidence or an explicit limitation; no whole-guest
speed claim derives from earlier microbenchmarks. NTVDM64 is comparison only,
never a build or acceptance dependency. Its launcher-specific host adapters
must not be mistaken for an equivalent full-machine hardware boot.
Existing S16 scratch owner/time budgets and mirror-growth approval apply.

Owner subsequently stops the NTVDM64 comparison and prioritizes Win95 startup.
An unprofiled published-x64 run reached the taskbar in 29,031 ms (process CPU
27,718.75 ms). Readiness is the fixed Start-button pixel marker, not proof that
all background initialization is complete. Sampling suggested substantial
MinGW emulated TLS overhead; this is a hotspot hypothesis, not a safety proof.
The four-pointer plain-static candidate built on both widths but did not reach
the desktop within 35 seconds. Owner reports guest Win95 frozen. This candidate
is not qualified: its source, test and architecture changes were reversed using
a preserved exact patch. The subsequent baseline comparison was stopped on the
owner's failure report and is inconclusive. Formal EXEs retain their P9 hashes;
no optimization, guest/media change or publication is claimed. Next isolate the
failure against the frozen baseline before accepting any performance result.

Isolation now retains lifecycle TLS and changes only `active_debug` in Machine.
The actual driver binds/clears it around run; all access hooks are called on
the executor, and process-wide machine admission already excludes a second
core owner. Cross-thread stop remains atomic. Existing command-provider tests
exercise trace, watchpoints, pause/resume and snapshot restore on that executor;
the fixture execution helper also binds and clears its borrowed debug state.
No public API, mirror, guest or snapshot change is needed.

Native x64 Win95 taskbar observations, identical read-only medium/overlay,
16 MiB and 640x480 output: frozen baseline 25,969/27,110 ms; debug-only candidate
15,579/15,547 ms. Respective process CPU times are 24,328.12/25,500.00 and
13,984.38/14,046.88 ms. Mean wall reduction is 41.36%. A further candidate run
reached ready at 15,625 ms but overlapped the previous observer briefly, so it
is excluded from the comparison. The first combined four-pointer candidate's
startup failure remains unexplained and is not attributed conclusively to
lifecycle TLS. That expansion is withdrawn; only the narrower tested candidate
proceeds to qualification. No speed result is claimed for x86 yet.

Owner now directs final S16 qualification/closure, S17 Win98 second-stage
installation investigation/repair next, and remaining optimization as S18 only
after that repair. This withdraws further optimization from S16's exit criteria.
The NTVDM64 comparison is canceled, not reported successful; its two task-owned
short-path temporary copies have been removed after confirming no owned process
uses them. Original installations and the separate Win98 investigation remain.

Executor source review: this delivery changes only the storage qualifier of
Machine's private borrowed debug-state pointer (+2/-5, net -3). All three hook
consumers (`begin`, `retired`, `access`) run on the CPU executor; driver run and
the controlled execution fixture both bind before CPU entry and clear after
return. `vm_owned` already rejects another product core in the same process.
Emulator queues debug requests to its executor; no new cross-thread state access,
callback, synchronization primitive, allocation or fallback is introduced.
The similar-issue scan finds the three lifecycle bindings, which remain TLS;
original thread/simulation-stack TLS is also unchanged. No tests or manifests
change: existing real command-provider, checkpoint, lifecycle, CPU-profile and
restart tests cover the affected behaviors without a new production test API.

### Final delivery qualification

Cached Release builds succeed on x86/x64 without new warnings. Both widths pass
195/195 background and 8/8 native desktop/audio/package cases on the first run:
406/406, no retry or skip. Background times are 126.81 s (x64), 98.28 s (x86);
native times 15.25 s and 15.66 s. Existing SPC386/SPC486 units and SPC486-only
production integrations remain unchanged. These tests exercise actual debug
execution, watches, pause/resume, snapshot continuation and process ownership;
they do not prove every historical Win95 or Win98 installation works.

The published bytes match the tested candidates:

- x86 SHA-256 `6299f8ce34fa4e636c70472bc24d4753336bf97623d9cbcb6ec52a03d000b542`;
  embedded timestamp `Dec 10 2026 14:25:07`.
- x64 SHA-256 `6d0a636662bcf153ffe02a9b179c091315389634c5406903ce99dec9b35aaa20`;
  embedded timestamp `Dec 10 2026 14:25:05`.
- INI remains `403b1e1b8b728fb83f2bbf18ff08cbf5696f20a87f580d75caad482905ffd8aa`.

Publication uses the existing transactional CMake path and verifies destination
hashes. Final production +2/-5, test +0/-0; mirror and shared-package diff zero
for this delivery. Rejected broader TLS changes are absent. Self-review finds
no additional changed-path defect. Remaining optimization and the unexplained
broader candidate failure are explicitly deferred to S18 after Win98 S17.

All S16 jobs ended and its scratch was removed after this bounded evidence was
promoted. Cleanup check reports only `win98-side-investigation`, deliberately
preserved for the owner-ordered S17 and its existing debugging session. This is
not an assertion that the entire build tree contains caches alone. No user
media, snapshot, configuration or other investigation output was deleted.
