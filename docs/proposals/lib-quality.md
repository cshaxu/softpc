# Lib quality review

Scope and approval live in [Current](../states/CURRENT.md).
Use the cc2129c6 Lib source and test inventory, active Windows identities
and fault invocations. Each group receives a verified change or a
reasoned retention. Include the same callers and checks in the final
comparison. The coordinator integrates in order and owns qualification.
Parallel readers prepare isolated candidates for P2–3, P4–5 and P6–7.

| Part | Boundary | Required evidence |
| --- | --- | --- |
| P1 | Registration and scheduling | Compare isolated gates, names, classes and fault invocations. |
| P2 | Base Sync | Trace both callers, cancellation, priority and count edges. |
| P3 | Base Process | Check root paths, capacity and unchanged output on failure. |
| P4 | PCM | Retain queue, control, failure and lifetime checks. |
| P5 | Broker and Console | Preserve native transaction and retirement checks. |
| P6 | Window fixtures | Separate responsibilities, preserve native ordering and faults. |
| P7 | Window | Review frame ownership, reentrancy, geometry and input boundaries. |
| P8 | Shared Lib | Independent Windows build and tests, full delivery and seven-area review. |

## P1 Unify Lib fault registration and scheduling

Windows x64 Release standalone, eight slots. Interleaved new/old, old/new, new/old for 12 checks gave old 5.22/5.23/5.26 s and new 4.47/4.06/4.44 s. Lib now owns the existing product two-slot layout policy. All 80 names, labels, locks, timeouts and fault counts match. Four normal and 13 fatal child runs passed. No product speed claim.

## P2 Centralize sync contracts at the public boundary

Task construction publishes a valid cancellation event. The common wait supplies both outputs and 1–64 native handles. Poll through the same zero-time wait. Windows exercises 63 plus cancellation, rejects 64 public events, checks lowest ready index, cancellation priority and null inputs. Linux fixture checks failed initialization via the same public contract. Linux reviewed only.

## P3 Keep process directory validation at its owner

The common entry checks output and capacity before allocating. Native size ceilings remain. Temporary output protects caller bytes on failure. Retain root and path handling and verify null output alongside the existing Windows cases.

## P4 Share PCM wait fixture lifetime

Use the event pair itself to represent a blocked native wait. Remove inert status and unused fields. Exercise ring wrap in the normal process and keep fatal shutdown isolated. Normal Windows x86 and x64 probes passed three times each. CTest also checks the fatal exit and output.

## P5 Consolidate console extent fixtures

Broker checks each cleared cell in the same three ranges. KVM uses one full backing store across four viewports, varies inactive cells and checks stride, length and all active characters and colors. Both native probes passed three times per Windows architecture.

## P6 Separate Window sizing scenarios and reuse frame operations

Keep one native fixture and its ordered state. Split resize and snap responsibilities, share 19 publish/consume pairs and preserve queued ACK and latest-frame sequences. Instrumented x86 normal path executed 1837 assertions before and after. Verify all four fatal children too.

## P7 Use established Window worker and surface invariants

Thread creation follows state publication and join precedes release. Destruction uses the embedded surface. The frame size owner validates dimensions. Use the committed surface for display geometry. Retain native failures, rollback, resize reentry and frozen input checks. Windows fixture retained 1837 assertions and four fatal checks.

## P8 Windows qualification and seven-area review

Compared cc2129c6 to ab89d1cd. The seven rows above cover the admitted
change groups. No public header, new platform file or dependency edge.
Independent Windows Release from src/lib and test/lib passed all 80
registrations in 7.58 s (76 unit and 4 integration labels). Existing
Windows-hosted Linux fixture tests retained. No Linux target or runtime
validation. The Lib and outward scope covers the entire product.

1. Performance. The isolated layout scheduling comparison reduced median
   wall time by 0.79 s. No product throughput claim. Cancellation polling
   uses the common wait scratch array, still one native wait.
2. Complexity. Same C/header lexical estimate for both revisions, one per
   matched function plus if, case, while, for, ternary and short circuits
   after stripping comments and literals. Production 2594 to 2548 across
   493 functions, peak 30 unchanged. Tests 2399 to 2395 across 537 to 547,
   peak 60 to 49. Counts above 15 fell from 25 to 24 and 32 to 31.
3. Boundaries. Keep lifecycle-sensitive scenarios in one fixture per owner.
   Separate sizing operations inside the fixture. No file split needed.
4. Simplicity. C and header lines 10717 to 10684 and 11639 to 11630.
   Registration and scheduling net minus 16 lines including the root.
   Preserve caller argument errors, OS errors and capacity constraints.
5. Dependencies. Public Base owns validation. Native leaves keep resource
   acquisition and release. No reverse edges or interface growth.
6. Correspondence. All 80 Lib registrations compared by name, labels,
   timeout, resource locks and fault counts. Real windows supplement
   worker substitutes. Full Windows run includes desktop and native audio.
7. Execution. Three parallel candidate areas, ordered review and targeted
   checks, then one cumulative large delivery. Reuse the configured
   standalone tree between groups. The first build ran 291 steps.

Run 31935-18660, tools/delivery.cmd full --from lib. Passed {'checks': 20, 'unit': 193, 'integration': 19}.
Seconds {'configure': 2.748, 'build': 54.79, 'rebuild': 2.618, 'publish': 1.939, 'tests': 31.057}. Both publications matched the refreshed package
ba66dae61a617db8c4b4f94a236034d1cd3525f0a3ed0b401aa9ef3e66edcffe and preserved INIs.
