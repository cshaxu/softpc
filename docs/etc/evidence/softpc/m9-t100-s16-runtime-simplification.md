# T100 S16 Runtime Simplification

Baseline f46f13a1. CURRENT owns admission and status. The owner authorizes
autonomous non-mirror simplification/performance work, including shared code;
increasing mirror differences requires separate approval. No sibling code is
imported. This is a bounded candidate audit, not an audit of every source line.

## Original owner requests

> 很好。继续，准入S16，这次我要你做性能优化；目标是非镜像代码的架构/代码结构精简清理和性能提升，如果能减少镜像代码diff的话是最好的，如果要增加镜像diff才需要审批。这个项目有点像隔壁nxvm正在进行的架构和性能优化任务。基本原则来说，就是如果减少了非镜像代码的代码量、减少了镜像代码的diff、减少了冗余计算量、提高了执行效率和性能、减少状态机数量和复杂度，都算是成功的优化，值得合入。请你审计并开始执行，自行根据我的要求设定目标。

> 另一项工作暂不构建／测试

> 请你一起审计和提交所有其他改动

## Finite candidate ledger

| Candidate | Finding and decision | Proof obligation |
| --- | --- | --- |
| GDP access | Linear search repeats for raw/rule access; use the already-defined sub-4096 offset domain as a direct index | All call forms and offsets, independent slot storage and aliases, before/after timing and actual C-VID rules |
| Graphics and mouse | Full refresh repairs original software-pointer updates; conversion builds a complete immutable RGB frame | Retain both; partial updates would need a different ownership contract. A frame-local palette is a possible later measured optimization, not required for this delivery. |
| Executor checks | Atomic pending checks connect timer/control producers to the single executor | Retain ordering/wake semantics; no speculative lock-free substitution or instruction-count timing changes |
| Snapshot I/O | Base identity hashing, effective-overlay comparison and reopen validation establish different obligations | Retain validation; no persistent identity cache or format change |

Completion means one measured simplification delivered and all four candidates
explicitly disposed; it does not promise optimization of every candidate.
The existing queued broader performance proposal remains unadmitted.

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
CPU clock measures only that loop, excluding machine initialization/shutdown.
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
