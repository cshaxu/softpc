# Lib Console review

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
