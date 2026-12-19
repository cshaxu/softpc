# M9 T106 S41 global qualification budget

Research only. Compare ee9f5c6f across all five owners and every configured CTest identity. Preserve all binaries, workloads, checks, native locks, two builds, eight total slots and both publication transactions in the experiment. Use isolated destinations. Any scheduling variation is diagnostic only. Report every failure and compare total wall time with measured stage time before recommending changes.

## Method and scope

On ee9f5c6f use the warm x86 Release Ninja tree and CMake/CTest 4.4.1. Redirect the entry and both release destinations to disposable copies, seeded with the two original EXEs and INIs. Keep both cached builds, timestamp refresh, headless supervisor, every configured command, original working directories, locks, labels, both CPUs, desktop, audio and the same 189 units, 16 integrations and 20 gates. Check plan, JUnit identities, status and publication digests. No change to the formal eight-slot restart reservation is authorized by these measurements.

- A uses the current serial publication and eight-slot exclusive restart.
- B uses two slots for restart at cost 100 from the beginning of the same eight-slot CTest queue. It also trials overlapping two publication transactions with destination-based locks. It reuses the unique timestamp already validated by the product post-build and checks the terminated bytes on old, new and final copies. The prototype uses the rebuild log. Prefer an explicit object-bound proof over parsing logs for any implementation.
- C isolates scheduling by retaining the complete original publication path. Compared the shadow schedule against the original CTest inventory. Only the restart's PROCESSORS and COST differed. No timeout or assertion changed. C1 failed and stopped the sequence. C2 and C3 are independent follow-ups, not substitutes for C1.

## Results in seconds

The five-stage sum covers configuration, both builds, publication and testing. Wall covers launching the entry through technical exit, including preflight, inventory, hash and post-run checks. No Git handoff was performed.

| Trial | Configure | Build | Rebuild | Publish | Test | Sum | Wall | Passed |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| A1 | 2.557 | 4.666 | 4.737 | 7.612 | 53.459 | 73.031 | 79.130 | 225 |
| B1 | 2.224 | 3.640 | 3.496 | 2.415 | 27.641 | 39.416 | 43.658 | 225 |
| B2 | 2.349 | 3.905 | 3.650 | 2.265 | 27.772 | 39.941 | 44.258 | 225 |
| B3 | 2.639 | 4.608 | 4.470 | 2.962 | 29.285 | 43.964 | 48.305 | 225 |
| C1 | 2.145 | 4.113 | 3.779 | 6.219 | 28.993 | 45.249 | 48.829 | 224 |
| C2 | 2.114 | 3.714 | 3.435 | 5.566 | 28.461 | 43.290 | 48.712 | 225 |
| C3 | 2.110 | 3.961 | 3.398 | 5.398 | 27.697 | 42.564 | 48.113 | 225 |
| A2 | 2.861 | 3.763 | 3.615 | 7.120 | 53.327 | 70.686 | 77.693 | 225 |

## Findings and decision gates

Restart lasted 25.68–26.05 s across the eight trials. Its overlap with background tests accounts for most savings. The C-VID test kept all nine builds and negative controls. Retain its implementation, the guest workload and idle assertion. C1 recorded an interrupt in lib.integration/console_broker_display after 6.59 s without diagnostic output. No evidence identifies its source. Keep the interactive lock and investigate before admission to release. Two isolated forced-busy copies under concurrent fixture load consumed 1968.75 and 1921.88 ms and failed the unchanged 500 ms CPU limit as required. Normal idle used 0–15.62 ms. This does not prove reliability under arbitrary contention.

All eight trials verified both candidate hashes, stale rejection and unchanged INIs. Parallel publication with an interrupted second journal returned failure, preserved the blocked destination and journal, and allowed the first independent transaction to finish. A separate clean control passed. No formal release changed. Before adoption verify same-target contention, aliasing, transaction recovery, timestamp tampering and phased resume. Keep independent approvals and never run tests before both releases pass.

The review, commit and push entry preambles alone measured 1.342, 1.250 and 1.283 s, stopping before Git handoff. Adding the preceding S40 internal review, commit and push timings (1.083, 1.245 and 5.534 s) gives an illustrative 11.737 s above technical wall. B would then span 55.40–60.04 s excluding manual review. Network time varies. Warm repeat results cannot bound cold or core-changing builds. No sustained end-to-end guarantee.

Prioritize scheduling validation first, then independent publication, then avoiding repeated entry work without bypassing input, index, authorization or remote checks. Use a reviewed, explicitly authorized commit-and-push invocation to reuse one preflight only if equivalent. Before accepting a stability claim run at least 20 consecutive warm global trials across normal and busy periods, track failures, maximum and p95 separately, require complete case identities and no retries. Measure actual Git only during authorized deliveries. Keep core-changing and cold samples separate. No formal implementation in this packet.
