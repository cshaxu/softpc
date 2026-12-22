# M9 T106 S60 Lib Console

Owner accepted and closed through P7 (47c5558b). The audit and six
implementation deliveries are retained below. Shared components are frozen.

## M9 T106 S60 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved P2 through P7 after P1. Unfreeze Lib only for this work and adapt affected consumers. |
| Objective | Strengthen Console coverage and ownership, simplify synchronization and output, and isolate event-copy experiments. |
| Non-goals | No external repository edits, new Linux implementation, guest changes or manual INI edits. |
| Reference Baseline | SoftPC 916287b8. NXVM 77dfb902 and NTVDM64 2a1ec8ba are read-only references. |
| Candidate Proposal | [Lib Console audit](#lib-console-review) |
| Files And ABI Surface | Logical Console and tests, shared include checks, affected consumers and contract documentation. |
| Applicable Rules | Execution, documentation, architecture, coding and source layout. |
| Verification | Parallel research, focused cases, isolated before/after performance and behavior for optimizations, full delivery from Lib including desktop and audio. |
| Expected Markers | Disposition for every Console file and operation, with direct and indirect consumers separated. |
| Asset Needs | Own build/s60 and delivery runs. Four hours, six GiB and five minutes without progress. Preserve both INIs and media. |
| Reporting Requirements | First-principles design, dependencies, seven areas, evidence limits and staged recommendations. |
| Stop Conditions | Reject unmeasured optimization, semantic regression, lost coverage or unrelated changes. |
| Exit Criteria | Complete P2–P7 with evidence, seven-area review, publication and remote verification. Await acceptance. |
| Original Owner Request | 好，准入T106 S60，采用多agent并行审计Lib Console，按照S57、S58的标准，从第一性原理重建的角度，根据架构、接口、职责、依赖关系及七项代码质量，核实三仓实际消费者，给我完整的审计报告和整改建议，先不实施。 |
| Implementation Request | 好，批准S60追加P2至P7，按照你的建议依次实施。公共Lib仅限本次整改解冻，允许同步整改受影响的外层消费者。采用多agent并行预研，性能优化先隔离实测，确认有收益且不影响正确性后再实施。保持架构统一、代码极简、圈复杂度最低，不降低有效测试覆盖，自行设定目标持续执行到全部完成，老规矩大五件套。 |
| Similar-Issue Sweep | Compare all event kinds, adapters, output paths, test substitutes, negative checks and ownership gates. |

## Lib Console review

## Audit ledger

Freeze the logical Console at SoftPC 916287b8. Cover every file under
src/lib/console and test/lib/console, each of ten operations, seven events
and both output forms. Compare NXVM 77dfb902 and NTVDM64 2a1ec8ba without
using either as a build input. Classify each as keep, simplify, test or
experiment. Require a named owner, production path or exclusion and a
verification route for every recommendation. This is a source review.
No runtime performance or new test result is claimed.

## Minimal design and consumer proof

A logical Console owns reference lifetime, one replaceable input sink,
a binding generation and a copied pair of output callbacks sharing a
borrowed context. Calls are synchronous. A disconnect waits out old uses.
The Broker owns native I/O, handover and rollback. KVM Console owns raw
translation and text mapping. Emulator UI owns the cooked monitor and
presentation choice. Session consumes copied lines. Keep these boundaries.

The four source-directory files and three tests match NXVM byte for byte.
During review NXVM advanced from 7e044ae65 through a986f6c7d. Its former
Win32-only test include difference disappeared. Recounted at 77dfb902.
NTVDM64's lib-nxvm subset contains no logical Console. Its native console
is independent. No application directly calls these operations.

Count literal lib_console_ operation calls in C/C++ sources and headers,
excluding each Console's own directory. Both SoftPC and NXVM have 35
production sites in six files and 106 external test references in nine
files (including fixture substitutions). NTVDM64 has zero. Counts describe
source, not frequency. In src/lib, console-broker/console.c accounts for
18, its win32/reader.c for five, kvm-console/console.c and worker.c two
each and win32/component.c one. src/emulator/ui/ui.c accounts for seven.
Session control.h and control.c use lib_console_line without object calls.

| Operation (prefix omitted) | Sites per consuming tree | Disposition and evidence |
| --- | ---: | --- |
| create | 2 | Keep separate cooked UI and raw KVM lifetimes. |
| retain | 2 | Broker retains initial and next objects before switching. Consider adapter-only visibility after checking all external tests. |
| release | 10 | Keep partial setup cleanup, rollback and final release. |
| set_event_sink | 5 | Keep attach and quiescent detach at UI and KVM retirement. |
| write_text | 1 | UI monitor UTF-8 output. Preserve invalid input rejection and empty no-op. |
| write_text_frame | 1 | KVM worker publishes mapped cells. Keep complete frame and cursor. |
| set_output_binding | 2 | Broker installs and removes both outputs. Valid calls cannot fail. Keep current status until a contract change justifies migrating null tests and substitutes. |
| deliver_event | 7 | Five reader sites and two Broker notifications. Keep missing-sink status distinct from stale success. |
| bind_generation | 1 | Broker activation rejects zero. Preserve the nonzero contract. |
| invalidate_binding | 4 | Failed activation, broken handover, switch and destroy. Keep zero internal to invalidation. |

Reader raw key and mouse reach kvm-console/worker.c:11–54. Cooked and
rejected lines reach emulator/ui/ui.c:69–84. Reader failure reaches both.
Input reset clears held state before new input. Activation requests redraw.
Broker console.c:74–108 accepts absent listeners for reset and activation.
Reader line delivery at win32/reader.c:95 treats failure as a reader fault.
Do not flatten those statuses. Generation zero or mismatch silently drops
an otherwise valid stale event. Reject invalid kinds and oversized lines.

## Seven quality areas

1. Performance. console.c:109 copies the whole event, including space for
   a 1024-byte line even for a key. Producers currently use stack values.
   Evaluate a synchronous immutable borrow only after proving lifetime
   through callbacks. Keep copies into UI and Session queues. Compare
   original, locks only, borrow only and combined variants with equal raw
   input, command lines and binding churn. Measure CPU and latency over
   alternating runs with event counts and ordering. Inspect optimized code
   before attributing memory traffic. No speedup is established.
2. Complexity. Count one per function plus if, for, while, case, logical
   AND/OR and ternary, excluding comments and literals. console.c has 11
   functions, total 60, peak 20 in write_text_frame. Other hotspots are
   event_valid 8, create and deliver_event 6 each. Separate structural
   bounds from cell checks only if readability improves. Count aggregate
   as well as peak. Splitting alone adds function bases.
3. Files. Keep console.c (195 lines), console_interface.h (106, six
   operations), binding_interface.h (33, four operations) and README.md
   (28). No platform leaf exists or is needed. Win32 synchronization is
   Base's responsibility. Linux needs no empty provider. Clarify copied
   descriptors versus borrowed buffers and the reset callback restriction.
4. Simplicity. The input gate covers every event sink/context access
   including dispatch. The metadata mutex independently protects only
   generation. See the synchronization decision below. Output callbacks
   can use the bound context directly under output_lock. Do not invent
   a generic callback dispatcher for different signatures. Preserve
   frame overflow, capacity, stride, array, BMP, palette and underline
   checks. A cells_unchanged hint cannot authorize invalid data when
   Broker win32/output.c:322 needs to rebuild a surface.
5. Dependencies. src/lib/CMakeLists.txt:56–58 and component_dependencies.cmake
   agree on Types and Base. No outward production edge found. The binding
   header is adapter-only by contract. App checks exist in x86_boundary.mjs
   and standalone_source_boundary.cmake. Shared verify_includes.cmake
   restricts the Base adapter but lacks an equivalent Console rule.
   KVM Console legitimately depends on Console and must not thereby gain
   binding authority. Check resolved ownership for production, exports and
   tests. Allow Console, Broker and the specific KVM shutdown and retirement
   fixtures that inject events. Reject production KVM, unrelated tests and
   public forwarding. Exercise the standalone shared tree and root checks.
6. Source/test correspondence. Three tests, 369 lines. See the cases below.
   Preserve black-box production linkage and separate white-box fault
   injection. No new executable is required.
7. Execution. Parallel reviews covered neighboring consumers, lifetime
   and verification separately. Rechecked the moving NXVM baseline and
   recounted both trees. Run cheap contract and gate negatives first.
   Reserve isolated measurement for performance candidates and full Lib
   outward qualification for approved implementation. No new test run,
   build, binary or media operation belongs to this review.

## Synchronization decision

Keep event_gate and output_lock separate. A writer holds the logical
output lock while entering the native output lock. Broker console.c:193–245
holds the native lock during reset delivery and therefore takes the input
gate. One shared input/output mutex would reverse that order. Output
replacement waits for writers before releasing the old binding context.
Input detach waits for callback completion before source retirement.

First isolate generation from the sink pair. Compare retaining a mutex
solely for generation against an initialized lib_atomic_u32 with release
stores on bind/invalidate and an acquire load inside event_gate. Zero
remains unbound. An event admitted before invalidation may finish.
Invalidation is not detach. Do not silently make generation updates wait
for a blocked sink. With the atomic option remove only the metadata lock,
use the sink and context protected by event_gate, and keep one unlock
after admission. Avoid an atomic pair of callback and context.

The atomic option removes one heap-backed Base mutex per Console
(base/win32/sync.c:10–29) and one mutex pair per valid delivery.
This is a structural estimate. Test callbacks in flight, rollback,
old/new generation delivery, source retirement, current-generation
missing sink, output replacement and allocation failure. Reject the
candidate if semantics or measured performance regress.

## Test ownership and recommended order

- P2. Strengthen lib_console_smoke.c (148 lines) for valid and rejected
  lines at lengths 1023/1024, unknown kind, legal padded stride, invalid
  visible underline, output failure propagation and recovery, partial
  bindings and unchanged-cell validation. Keep the incomplete UTF-8,
  generation, copied binding, null sink and palette checks.
- P3. Use existing shared dependency checks for adapter ownership with
  positive and negative cases. Verify the two KVM exceptions against
  kvm_shutdown_failure_smoke.c and kvm_console_retirement_barrier_smoke.c.
- P4. Harden lib_console_event_gate_smoke.c (89 lines). The immediate
  zero-time detach poll at line 69 can precede scheduling of the detacher.
  Use bounded waits and callback completion evidence. Keep deterministic
  lock-entry observation in console_blocking_gate_smoke.c (132 lines)
  mode 2 and retain all five contention cases. Remove the empty alternate
  main only after verifying platform-only registration. Prove the test
  rejects a broken detach before relying on it.
- P5. Measure and choose the synchronization option above. Replace the
  third-lock address test and hard-coded three allocations only if the
  lock goes away. Require all remaining failure points to unwind. Test
  generation change during a held callback with bounded waits.
- P6. Compare event borrowing against the copied contract. Keep the copy
  unless measurement, caller ownership and contract review justify change.
  Do not add per-kind partial copying or another event representation.
- P7. Simplify output locals and make frame validation easier to audit.
  Check full and padded frames, palette/cursor-only changes, rebind and
  resize. Do not add cached validity state. Record before/after aggregate
  complexity and line counts. Preserve all behavior and document the
  selected semantics. Recheck both shared consumers before handoff.

The owner approved this sequence after P1, subject to the measurement and correctness gates.

## P2 Cover Console line, frame and sink boundaries

Extend the existing public test only. Both line kinds cover 1023/1024
bytes and an unknown kind is rejected. Check padded stride, visible
underline despite reuse, callback failure and recovery, and partial
binding counts. No new executable or production path. Preserve the
owner's removal of display=window verbatim. The first publication left
a committed journal while PID 7548 held the old image. With permission
closed that instance, recovered the transaction and repeated qualification.
Full from Lib, run-31540-26847, passed 20 gates, 193 units and
19 integrations in 35.435 s including both publications.

## P3 Restrict logical Console binding to its actual adapters

Move the private Win32 backend header's binding include to reader.c.
Only Console and Broker C sources and two named KVM injection tests
may consume this adapter. The shared checker rejects header forwarding.
Four positive and five negative cases cover ownership and test scope.
Both standalone self-tests and all eight source/test boundary checks
also passed in a copy of the shared roots. Runtime code, native ABI
and complexity are unchanged.
Full from Lib, run-31880-30569, passed 20 gates, 193 units and
19 integrations in 40.198 s including both publications.

## P4 Check actual detach contention and bound Console waits

Keep a linked public test and five white-box contention cases. The
public test announces detach while the sink is live, observes a bounded
20 ms interval and verifies subsequent rejection. Timing alone cannot
prove contention. The existing shared fixture checks the first actual
mutex identity, including both Broker locks. Removing the detach gate
in isolation was rejected at the final fixture's mutex assertion.
The test-only change removes one thread, one event and infinite waits.
C and header test lines drop by 14 overall.
Full from Lib, run-32200-2569, passed 20 gates, 193 units and
19 integrations in 35.458 s including both publications.

## P5 Use two independent Console gates and atomic generation

Isolated x86 GCC release O3, QPC, 280000 operations per sample,
one warm-up and eight interleaved rounds per variant in orders 0132,
1203, 2310 and 3021. 0 original, 1 atomic generation, 2 borrowed
event alone, 3 both. Use the KVM worker and UI callbacks with a counting
checksum sink. Alternate key transitions, move the mouse, deliver a
1023-byte line, or invalidate, drop a stale event, rebind and deliver.
Each sample yielded the expected count with matching output checksums.
These timings exclude Session, native I/O and the guest.

Choose 1 over 0. Median times fell 23.0%, 10.0%, 11.0% and 41.4%
respectively. 31/32 paired observations improved. No additional state
or header. Remove a mutex allocation and nested lock acquisition.
Keep the gate until the callback returns. A held callback allows a new
generation but blocks detach. Test old, missing and replacement sinks
and inject each observed mutex creation failure. The public and
white-box probes also passed four isolated repetitions per candidate.
Production complexity falls from 60 to 59, peak still 20.

| Variant | Event | Samples in ns | Median |
| --- | --- | --- | ---: |
| 0 | Key | 219.609, 199.183, 183.171, 178.482, 219.561, 212.833, 183.082, 202.43 | 200.806 |
| 0 | Mouse | 148.181, 140.773, 133.791, 135.072, 137.993, 139.587, 151.76, 160.175 | 140.180 |
| 0 | Line | 135.728, 144.086, 164.755, 132.791, 139.662, 147.16, 158.678, 138.562 | 141.874 |
| 0 | Rebind | 307.519, 301.658, 330.734, 294.255, 301.935, 307.343, 300.91, 289.634 | 301.797 |
| 1 | Key | 153.394, 148.268, 163.836, 150.781, 152.242, 155.871, 182.542, 181.969 | 154.632 |
| 1 | Mouse | 120.308, 122.733, 133.395, 117.453, 124.46, 145.636, 127.954, 132.71 | 126.207 |
| 1 | Line | 133.01, 115.685, 130.097, 114.891, 117.745, 140.03, 122.31, 137.484 | 126.204 |
| 1 | Rebind | 165.177, 173.863, 202.135, 177.97, 168.99, 175.914, 201.267, 187.257 | 176.942 |
| 2 | Key | 168.024, 177.159, 175.309, 160.534, 167.655, 179.649, 176.178, 182.401 | 175.743 |
| 2 | Mouse | 109.335, 143.832, 137.458, 163.595, 121.086, 144.113, 122.365, 147.57 | 140.645 |
| 2 | Line | 116.521, 111.274, 103.892, 103.608, 118.565, 131.319, 104.011, 124.576 | 113.898 |
| 2 | Rebind | 287.362, 271.619, 287.616, 272.892, 312.776, 286.598, 314.401, 280.187 | 286.980 |
| 3 | Key | 126.256, 127.404, 138.965, 147.611, 129.931, 145.651, 125.058, 140.106 | 134.448 |
| 3 | Mouse | 88.408, 106.054, 86.364, 93.073, 87.209, 107.3, 87.175, 109.92 | 90.740 |
| 3 | Line | 84.408, 89.311, 83.637, 92.419, 92.284, 91.989, 83.966, 85.438 | 87.375 |
| 3 | Rebind | 126.321, 120.335, 127.582, 135.972, 122.756, 140.821, 155.925, 140.501 | 131.777 |

Full from Lib, run-32523-18085, passed 20 gates, 193 units and
19 integrations in 40.824 s including both publications.

## P6 Borrow immutable Console events until callback return

Choose variant 3 over 1. Across eight paired rounds per workload all
32 comparisons improved. Median keyboard, mouse, line and rebind costs
fell 13.1%, 28.1%, 30.8% and 25.5% beyond P5. Borrow alone did not help
the baseline mouse case. Preserve the ownership boundary at asynchronous
queues. Both production producers keep stack events alive across the
synchronous call. A receiver asserts source identity and keeps its own
copy after producer mutation. No new symbol, storage or decision.
NXVM 77dfb902 uses the same sites and must import the lifetime contract
with the implementation. NTVDM64 2a1ec8ba has no logical Console.
Full from Lib, run-118-31510, passed 20 gates, 193 units and
19 integrations in 51.117 s including both publications.

## P7 Separate frame layout validation and simplify Console output

### Implementation review

1. Performance. Reject the initial layout-only extraction. In ten
   alternating 22000-write samples the padded median rose from 4562
   to 6105 ns. Retest P6, isolated cell extraction, layout with combined
   palette check and output-local cleanup alone in rotation. GCC x86 O3
   emitted identical disassembly for cleanup alone and P6. Adopt combined
   validation. The bitwise OR fits four bits exactly when both unsigned
   indices fit. Both original and candidate accepted exactly 256 of 65536
   index pairs with independent comparison and callback counts.
   For the measured candidate see the samples below. The input results
   above and output results here are component timings, not VM speedups.
2. Complexity. Using P1's lexical measure, console.c total 60 to 59,
   peak 20 to 10. One new private layout predicate separates bounds
   and overflow from visible-cell traversal. Both now score 10.
3. Boundaries. Keep one implementation, the two distinct interface
   headers and three Console tests. No additional runtime or platform
   provider. No native details entered Console.
4. Simplicity. Against fc1b2954, console.c 195 to 173 lines, all
   production C/headers net minus 19. Use bound outputs directly
   while holding their gate. No cached validity, duplicate conversion
   or unbound special path. Keep null, generation and output contracts.
5. Dependencies. Only Types and Base below Console. Broker reader
   consumes its own binding header directly. Rechecked NXVM 77dfb902
   and NTVDM64 1151f1bf. No native Console adoption needed in the latter.
6. Tests. Console tests 369 to 377 lines, Windows lexical total 45 to
   50 due to extra boundary cases and assertions. Other fixture and
   Broker C/header changes add six lines. Keep visible index pairs
   15/15, 16/16, 16/15 and 15/16 and recheck frame delivery after
   failure. No test removed or disabled.
7. Execution. Four isolated variants shared a harness. Use the same
   registration and full delivery from Lib for each P. The P6 public
   header change took 15.263 s in its first cached build. Reused
   existing tests without another target. All product runs retained
   desktop and native audio. P2 journal recovery is recorded above.

### Output evidence

12 measured rounds after warm-up. Time in ns per synchronous write
including validation, locking and counting sink. 80x25 normal and
unchanged, then 79x50 with stride 80. Paired improvements in 11, 11
and 12 rounds respectively, median reductions 14.2%, 20.8% and 20.1%.

| Variant | Cells | Raw samples (ns) |
| --- | --- | --- |
| P6 | Normal | 2185.777, 2954.314, 2211.568, 2123.482, 2486.977, 2297.727, 2269.768, 2369.959, 2687.536, 2746.395, 2242.6, 2391.445 |
| P6 | Unchanged | 2180.091, 2545.332, 2655.791, 2365.536, 2113.673, 2222.432, 2255.232, 2412.127, 2470.377, 2430.623, 2201.014, 2528.786 |
| P6 | Padded | 4164.45, 4559.459, 4660.809, 4228.35, 4675.614, 4350.809, 4223.291, 4525.014, 4847.35, 4603.4, 4662.723, 4493.564 |
| Cells | Normal | 2424.645, 2720.732, 2422.123, 2879.218, 2640.014, 2400.986, 2375.259, 2203.573, 2680.332, 2338.305, 2900.8, 2492.609 |
| Cells | Unchanged | 2936.341, 2369.005, 2324.155, 2657.541, 2549.982, 2311.205, 2345.55, 2397.473, 2305.55, 2320.932, 2647.455, 2282.891 |
| Cells | Padded | 4746.336, 4674.318, 5169.095, 4601.782, 4713.859, 4493.814, 4960.677, 4812.723, 5145.241, 4856.945, 5282.891, 4639.177 |
| Adopted | Normal | 1945.4, 1977.968, 2011.5, 1904.273, 1820.009, 2427.923, 2118.214, 2006.973, 1999.414, 2092.65, 1853.314, 2159.973 |
| Adopted | Unchanged | 1966.8, 1917.868, 1999.359, 1828.295, 1860.073, 2277.036, 1789.436, 1767.559, 1836.609, 1900.345, 1890.036, 1893.864 |
| Adopted | Padded | 3424.691, 3623.132, 3448.714, 3756.805, 3443.295, 3363.055, 3639.018, 3453.455, 3843.755, 4149.7, 3852.141, 4012.305 |
| Locals | Normal | 2403.255, 2390.723, 2361.364, 2547.468, 2563.609, 2566.905, 2249.627, 2242.914, 2209.927, 2231.586, 2835.732, 2400.636 |
| Locals | Unchanged | 2185.564, 2458.232, 2278.564, 2460.105, 2259.773, 2390.786, 2193.223, 2212.291, 2292.545, 2224.264, 2566.5, 2791.123 |
| Locals | Padded | 4388.85, 4974.518, 4385.282, 4792.15, 4611.468, 4387.2, 4205.441, 4916.786, 4777.336, 4860.573, 4397.032, 4244.155 |

Full from Lib, run-761-19026, passed 20 gates, 193 units and
19 integrations in 40.923 s including both publications.
