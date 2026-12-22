# M9 T106 S61 Lib Console Broker

Accepted and closed through P9 (c3a5f8ae).

## M9 T106 S61 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved the P1 sequence. 好，按照你的规划执行。 |
| Objective | Reconstruct the minimum Console Broker from actual consumer and host contracts. |
| Non-goals | No unrelated shared work, guest policy, Linux implementation, configuration, media or external edits. |
| Reference Baseline | SoftPC c5a671e5 (product 47c5558b), NXVM 06e36772c9 and NTVDM64 1151f1bf0f. |
| Candidate Proposal | [Console Broker audit](#lib-console-broker-review) |
| Files And ABI Surface | Lib Console Broker common and platform code, tests and manifests. Preserve five public operations. |
| Applicable Rules | Execution, documentation, architecture, coding and source layout. |
| Verification | Focused negative controls, isolated measurements, large five from Lib through all consumers with desktop and audio. No inner layer omitted. |
| Expected Markers | File ledger, API consumers, ownership, platform comparison, metrics and bounded experiments. |
| Asset Needs | Coordinator owns build/s61 and delivery run-* logs and exit records. Budget 2 GiB, 10 minutes per job, investigate 120 s without progress. Preserve caches and INI. |
| Reporting Requirements | Seven quality areas, priorities, evidence limits and recommended validation. |
| Stop Conditions | Reject unsafe candidates or gains without evidence. Stop on scope expansion or lost verification. |
| Exit Criteria | Deliver P2–P9, seven-area review, remote verification and owner acceptance. |
| Original Owner Request | 好，验收通过，收口S60，准入T106 S61，按照同样的标准采用多agent并行审计Lib Console Broker，从第一性原理重建的角度，核实三仓实际消费者，给我完整的七项质量审计报告和整改建议，先不实施。 |
| Similar-Issue Sweep | Inspect both logical modes, switch and rollback, cancellation, stream and frame output, native and stub contracts and test substitutes. |

## Lib Console Broker review

## Ledger and evidence limits

At SoftPC c5a671e5 (product 47c5558b), cover every file in the two
console-broker roots, five public operations, thirteen backend operations,
the native and unsupported providers, all direct consumers, and the
desktop combination. For each group record retain, simplify, verify or
measure with an owner and proof below. Require an explanation for every
file and every cross-tree difference. Review existing sources, x86
disassembly and the last test log only. No new build, timing, fault
injection or interactive run was performed. P1 preceded approval of P2–P9. NXVM 728bb97ef and NTVDM64 1151f1bf0f retain the same replace consumers.

## Consumer and dependency findings

The external production caller in SoftPC and NXVM is emulator/ui/ui.c.
Count identifier calls in C/C++ files, excluding the Broker's own two
roots and separating test definitions from real calls.

| Public operation | UI line | Contract to retain |
| --- | --- | --- |
| create | 201 | Claim one process console and bind the cooked monitor. |
| destroy | 222 | Join and restore before disposal. A normal return consumes the object. |
| replace | 269, 274 | Compare the expected owner and commit either direction. |
| request_cooked_line | 393 | Arm exactly one line. Repeated requests are idempotent. |
| cancel_cooked_line | 399 | Distinguish an abandoned fragment from a completed queued command. |

All five remain necessary. Product composition enters UI and Session.
Session/session.c:122–137,150–156 owns pending_line and the prompt.
Consolidate repeated cancellation and newline policy there only in a
separate Session change. No application or KVM leaf directly binds
native I/O. SoftPC uses the IBM PC product entry. NXVM's app-nxvm,
my5160, my5170, mypc110 and myob300 enter via x86-nxvm startup and
the IBM PC entry. MyNES, MyRaidenII and RunOS use emulator_product_run.
This is static reachability, not a launch of all eight products.
The UI composition test supplies five doubles. The external display
integration has three replace sites and one destroy site with creation
in the display fixture.

Rechecked NXVM 06e36772c9 after e26e6b037. Six of eight source files
and eight of nine test files match byte-for-byte. SoftPC moved the
Console binding include from win32/backend.h to win32/reader.c and
added expected_gate assignment in broker_blocking_gate_smoke.c. Bring
the shared fixture, S60 Console contract and checks along when importing.
NTVDM64 1151f1bf0f has no Broker root or public call. Its native
console is independent. No external build or verification prerequisite.

## File and complexity inventory

Count physical lines including blanks and comments. Lexical complexity
counts one per named C function plus if, for, while, case, logical AND/OR
and ternary outside comments and literals. This is a source measure,
including source-level conditional variants, not a compiler CFG.

| Source | Lines | Functions | Total | Peak | Disposition |
| --- | ---: | ---: | ---: | ---: | --- |
| console_interface.h | 39 | 0 | 0 | 0 | Keep opaque handle and five operations. Clarify exclusive final disposal. |
| console_backend.h | 46 | 0 | 0 | 0 | Revisit transaction lock pair. |
| console.c | 331 | 15 | 65 | 12 | Keep ownership, simplify transaction cleanup. |
| win32/backend.h | 53 | 0 | 0 | 0 | Preserve native-only state. |
| win32/console.c | 221 | 9 | 69 | 13 | Separate preparation from activation. |
| win32/reader.c | 260 | 13 | 82 | 15 | Review rearm, event initialization and reader lifetime. |
| win32/output.c | 354 | 13 | 119 | 17 | Retain metadata checks, test coverage continuity and measure buffers. |
| linux/console.c | 47 | 13 | 16 | 2 | Retain unsupported contract only. |

Common and Win32 total 1304 lines, 50 functions, 335 decisions including
function bases. All source files total 1351 lines. CMake selects one
platform at build time. The Linux placeholder has the same thirteen
backend operations. It has no native state or real worker and does not
need empty reader/output files. There is no Linux execution evidence.

## Minimum design

One transaction owner serializes replace, arm, cancel and destruction.
Keep process exclusivity, expected-current checks, generation validation
and the broken state after terminal failure. A candidate and an old
binding can both be reachable by writers. They need distinct immutable
identities until their respective callbacks drain. A single overwritten
context cannot safely implement this.

The backend contract comprises create/destroy, prepare/activate/deactivate,
request/cancel, lock/unlock transaction, lock/unlock output and two
bound writes. Keep the native output gate shared by handover and both
write forms. Consider owning the transaction mutex directly in the common
object. Both native implementations could then lose two private lock
entry points. Verify creation failures, destruction order and Linux
unsupported precedence. Never hold the native output lock while waiting
for logical output replacement. A writer holds the logical lock before
entering the native gate. Keep old cleanup inside transaction exclusion
after releasing native output. Destroy requires caller quiescence.

Prepare without disrupting the current reader, then retire and join,
reset input, invalidate the old generation, activate and publish. On
failure restore the old generation and only its unfinished cooked read.
If restoration fails, retain the failure status and reject further
transactions. Distinguish recoverable preparation, failed retirement,
rollback success and rollback failure. The normal raw path starts a
reader immediately. Normal cooked activation only waits for a request.

## Seven quality areas

1. Performance. In the existing x86 release reader.c.obj, objdump -dr
   shows 0x40c (1036) passed to memset in emit_key, emit_mouse,
   emit_input_reset and reader_failed. S60 removed a downstream copy.
   The producer still clears the whole union. Base input.c:43 clears
   the key value independently. Before narrowing initialization, prove
   every active field is written and no consumer observes the inactive
   data. Do not remove initialization of the fixed line payload copied
   in ui.c:83. Measure from native record decoding through the actual
   sink with held keys, focus loss, surrogate fragments and mouse buttons.
   The old S60 event harness began too late for this question.
2. Complexity. Hotspots include apply_display 17, retire_reader and
   write_cells_locked 15 each, write_bound 14 and backend_activate 13.
   Keep viewport verification before and after destructive host operations.
   Prefer removing redundant decisions to moving them to helpers.
   In reader.c:189–193 a zero-time poll immediately followed by a wait
   on timeout has no intervening action. Compare one wait after pending
   clears. Do not remove the distinct retirement probe at 210–211 that
   decides whether a synthetic Enter is needed.
3. Components and files. Keep one common owner, the three native units
   and one native private state header. Move only transaction ownership
   inward. No additional routing layer. The production graph is Types,
   Base and Console into Broker, then UI. KVM Console is a peer through
   the logical Console, never a Broker dependency.
4. Simplicity. Combine reset and activation notification construction
   at console.c:74–109 while preserving order and missing-sink behavior.
   The S60 dispatcher returns success or missing sink for a valid
   control event. Only the test double injects reset I/O error. Do not
   present that as a production failure. If keeping fallible notifications,
   ensure a failed reset invalidates its generation and creation publishes
   the output only on success. Keep ordinary reader failures distinct.
   Audit dead stores in failed creation at console.c:151–153 and native
   disposal at win32/console.c:55,60, and the never-allocated cells at
   line 38. The sole raw focus helper caller has just started a reader.
   Retain the mode check for cooked rollback and the native window check.
5. Dependencies. CMake links Types, Base and Console publicly and user32
   privately on Windows. S60 restricts the adapter header to the direct
   source users. Retain the shared forbidden-edge and relative-include
   tests. Audit actual resolved include paths after changing ownership.
   Keep the platform API private and the five public signatures stable.
6. Test correspondence. The table below maps all nine files. Preserve
   the seven registered Broker tests and the separate desktop integration,
   including its resource lock. Strengthen behavior with existing fixtures.
7. Execution efficiency. Parallel reviews separated ownership, consumers
   and tests. Existing S60 LastTest.log reports 0.05–0.31 s per Broker
   self-test and 0.58 s for the display combination. These single-run
   observations are not a benchmark. CTestCostData is scheduling data.
   Prioritize test determinism over merging executables. Use isolated
   multi-variant experiments before approved product changes, then
   qualify from Lib including desktop and audio.

### Tests

| Test file | Lines | Total / peak | Action |
| --- | ---: | ---: | --- |
| broker_failure_output_smoke.c | 10 | 2 / 2 | Retain real-linked null-output creation check. |
| console_broker_smoke.c | 467 | 68 / 13 | Cover cancellation errors and synchronization. |
| linux/console_smoke.c | 19 | 2 / 2 | Preserve unsupported contract. Host fixture only. |
| win32/broker_blocking_gate_smoke.c | 49 | 6 / 4 | Exercise allocation tracking through the real creation path. |
| win32/console_broker_cancel_smoke.c | 119 | 33 / 19 | Retain four native failure cases. |
| win32/console_broker_reader_failure_smoke.c | 133 | 32 / 23 | Preserve failure, stopping and retry distinction. |
| win32/console_smoke.c | 618 | 156 / 27 | Separate scenarios in the same fixture. Test stale tail across handover. |
| win32/display.c | 515 | 92 / 27 | Keep real display, cursor, capacity and handle deltas. |
| win32/display_interface.h | 12 | 0 / 0 | Retain narrow integration bridge. |

Total 1942 lines, lexical 391, peak 27. No density target justifies
dropping native behavior. The extra integration driver is outside this
directory. The blocking fixture creates locks after undoing its tracking
macros, so its live count alone proves little. The display fixture
already injects both creation failures at lines 396–406. Reuse the
tracking fixture without losing native handle accounting.

## Approved sequence

- P2. Establish deterministic regression tests first. Replace five
  infinite waits in console_broker_smoke.c and prove the competing
  replacement reached retirement before interpreting the immediate
  timeout at 448. Keep the separate cleanup contention check. Inject
  backend cancel failure through the public API, verify error, terminal
  rejection, safe disposal and recreation. Contrast stale cancellation
  that leaves a usable broker. Check completed is consumed only on success.
- P3. Investigate raw surface continuity. The raw buffer survives a
  switch, but win32/console.c:173–176 resets both valid-frame dimensions
  and clearing coverage on activation. output.c:239–251 uses the latter
  to clear the old tail. Try a marked 80x50 frame, cooked handover, then
  80x25, plus 100 to 40 columns, raw-to-raw, rollback and external
  shrink. Check native cells outside the new frame and cooked scrollback.
  Preserve per-raw coverage across handover only if confirmed. Do not
  confuse this hypothesis with the already tested same-binding shrink.
- P4. Consolidate common notification and failure ownership. Retain the
  complete transaction matrix, avoid dead cleanup assignments and
  document exclusive destroy. Keep the error that matters on double failure.
- P5. Evaluate the common transaction lock and removing two backend
  forwarding entries. Keep output gating independent. Prove contention,
  cleanup and failed creation for each remaining allocation.
- P6. Compare raw preparation once per transaction with today's repeated
  Get/SetConsoleMode from prepare and activate. Keep initial creation,
  retry on retained-handle failure and rollback correct. Do not assume
  external native mode never changes. Simplify focus and rearm only
  after testing all reader failure paths.
- P7. Isolate active-member input initialization and compare event and
  output checksums plus matched timings. Preserve copied asynchronous
  boundaries. Keep the original if valid semantics or gains are unclear.
- P8. Measure binding and native allocation policy separately.
  Compare heap binding per switch against two stable embedded slots.
  Do not recycle the old slot until unbinding drains. Exercise A-B-A
  with a delayed old writer, failure and rollback. Compare exact-size
  cells against grow-only reuse on alternating grids. Bound retention.
  Measure stream conversion separately before adding any scratch state.
  Keep current storage if benefits do not justify lifetime complexity.
- P9. Consolidate test ownership, verify all seven areas and three-tree
  handoff. Keep product-specific Session policy outside Broker. Run the
  complete approved qualification with no verification reduction.

The sequence is a decision aid. No source change or performance gain
is claimed in this audit.

## P2 — Bound Broker handover waits and verify terminal cancellation

The competing thread now reaches retirement before the nonblocking check. Actual thread handles replace completion events. All waits bounded. Isolated x86 passed 20/20. Removing terminal cancellation or releasing the transaction before cleanup failed the corresponding assertions. Stale requests and successful recreation remain covered.

Lib outward, two cached passes and both publications verified. 20 gates, 193 unit and 19 integration passed. Stage seconds {'configure': 2.162, 'build': 3.788, 'rebuild': 2.051, 'publish': 1.384, 'tests': 32.066}. SHA-256 0b68b4c179197645732ae601bb35a621f959b8e3bfcef3c3c3422f746f879e06.

## P3 — Preserve raw clearing coverage across console handover

A retained raw buffer outlives frame validity. Old x86 display test with the new raw-to-raw shrink assertion aborted (3221226505), fixed passed. Native 80x50 via cooked to 40x25 left (79,24) dirty before the fix. Search coverage_ and previous_ in Win32 output and activation found only the activation reset discarding the tail. Keep existing host shrink clamping, retry coverage and full invalidation. Only KVM Console submits production frames.

Lib outward, two cached passes and both publications verified. 20 gates, 193 unit and 19 integration passed. Stage seconds {'configure': 1.892, 'build': 5.324, 'rebuild': 2.107, 'publish': 1.374, 'tests': 30.432}. SHA-256 0184b0efa6a98f674729eb7de2e8eb0d288081643513b1deb2bf601b305c729d.

## P4 — Unify Broker notifications and cleanup

Reset and activation share the no-sink rule. Injected activation failure leaves no handle or published generation and allows recreation. The real sink returns void, so this is a contract test, not an observed product failure. Destroy requires quiescence. Removed dead disposal stores. P3 supplemental native reads at (0,25) after 80x50 via cooked to 80x25 and (99,0) after failed raw reader rollback from 100 to 40 columns both changed from stale X to blank.

Lib outward, two cached passes and both publications verified. 20 gates, 193 unit and 19 integration passed. Stage seconds {'configure': 1.461, 'build': 4.948, 'rebuild': 1.764, 'publish': 1.292, 'tests': 29.749}. SHA-256 8be72742cd6ece85283dfed7f1d575cd7394c7d88cfb5c7c26011f96fefffeb3.

## P5 — Own the transaction mutex in the common Broker

Search lock_transaction and transaction_lock across both providers and all doubles. Common replace, request, cancel and exclusive destroy now use Base directly. Native gate still serializes bound output. 13 to 11 backend operations. Backend first preserves unsupported precedence. Display injects failures at both allocations through public create with native handle deltas. Gate test reaches request and counts real locks. The compiler caught an omitted cooked setup in a second test fixture during migration. Restored it before repeating qualification.

Lib outward, two cached passes and both publications verified. 20 gates, 193 unit and 19 integration passed. Stage seconds {'configure': 1.457, 'build': 3.847, 'rebuild': 1.774, 'publish': 1.171, 'tests': 29.918}. SHA-256 eb0d228eb2bfcf693ee8139de63cfd291ba4fd94a47f2bdb50c47d5fc83631a9.

## P6 — Simplify reader rearm and raw focus while retaining mode repair

A hidden Win32 probe cleared ENABLE_LVB_GRID_WORLDWIDE between prepare and activation. Revalidation restored it, moving preparation solely to create, replace and rollback did not. Five batches of 300 native cycles in ms, original 223/219/231/218/232 vs isolated alternative 287/264/270/243/296, non-interleaved. Reject that candidate despite four green fixtures. Keep explicit failure regression. After successful start only raw and HWND checks matter. Rearm joins once after pending clears. Retirement still polls to decide on synthetic wake.

Lib outward, two cached passes and both publications verified. 20 gates, 193 unit and 19 integration passed. Stage seconds {'configure': 1.579, 'build': 4.407, 'rebuild': 1.817, 'publish': 1.142, 'tests': 29.345}. SHA-256 11f2225b8fca9ed4c29b8efe933e63346443267230682f7d13508bbe0ce40f3e.

## P7 — Initialize only active native input payloads

Isolated x86 GCC release, ten alternating runs of one million events through Base decoding and real synchronous Console dispatch. Median ns per event key 93.11 to 57.645, mouse 74.32 to 46.805, reset 70.64 to 46.315, unchanged line control 110.105 to 111.57. Cumulative checksums matched 97500000/199997952/206997952/213997952. Only selected payload fields are read by KVM Console. UI queues a whole line, so keep line initialization. Standard reader tests retain surrogate, repeat, mouse, reset and failure coverage. No application speed claim.

Lib outward, two cached passes and both publications verified. 20 gates, 193 unit and 19 integration passed. Stage seconds {'configure': 1.5, 'build': 5.355, 'rebuild': 1.832, 'publish': 1.173, 'tests': 30.169}. SHA-256 76e7554caa16dcc6fdaa24d808c414aa58ef31d39b2ecd9b5128c3dc58db28d2.

## P8 — Retain binding and native allocation policy

Evidence only. Isolated x86 variants against f64541ef. A two-slot binding
reduced ten alternating batches of 400,000 simulated replacements from
481.14 to 387.96 ns median, same count 1200002. A delayed writer retained
its old identity through A-B-A contention. Rejection of stale output,
activation failure and rollback passed in both. Native cooked switching
at 120 replacements per sample measured 231.40 to 228.46 microseconds,
only five wins in ten, generation 121. No demonstrated native benefit.

Grow-only cells in alternating 80x25/50 stub writes (20,000) measured
6584 to 6293 ns. Stack storage for short streams (one million) measured
212.30 to 108.84 ns. Separate process native samples (ten) suggested
189.25 to 177.93 and 59.49 to 52.34 microseconds respectively. In the
same hidden 120x30 native console, twelve ABBA pairs reversed both
results. Alternating 80x25/30 frames (400 per sample) measured 158.01
to 158.46 microseconds, native first cell 399. Short writes (1000 per
sample) measured 46.59 to 47.57 microseconds. Keep exact storage and
one allocation path. No permanent peak retention or slot reuse protocol.
No technical inputs changed since P7. P9 repeats complete qualification.

## P9 — Consolidate native frame checks and review Broker delivery

Against f64541ef, git diff --numstat within the two Broker roots, excluding manifests.

1. Performance. P7 reduced producer work, P6 kept native revalidation and P8 rejected three speculative changes. No guest throughput extrapolation.
2. Complexity. Same P1 lexical count over all C bodies including the stub, 351 to 342, peak 17 in display metadata handling. Create now reaches 15 for ordered acquisition and failed publication. Tests 391 to 403 with negative controls and rectangle checks. Peak 27 to 23 after sharing full readback and separating palette, cursor and stream cases.
3. Structure. Same eight source and nine test files. Common transaction, native output. No additional component or guest policy.
4. Size. Seven changed production files +53/-92 (1351 to 1312), four changed tests +121/-96 (1942 to 1967). Real failure checks replace unused synchronization and duplicate frame loops.
5. Dependencies. Five public operations unchanged, eleven internal operations on both providers. Base already supplies mutual exclusion. No Linux build or implementation. Rechecked NXVM 58a438d73 (only UI calls, one of eight source and five of nine test files identical). Import both Broker roots together with the S60 Console and gate fixture, refresh destination manifests. NTVDM64 7439d55249 has no direct consumer.
6. Correspondence. Common tests cover cancellation, activation and cleanup exclusion. Native tests own reader, output and both mutex failures. Desktop tests retain before-repair and after-repair checks, now both verify all rectangle edges. All seven Broker registrations and display integration retained.
7. Efficiency. Parallel isolated controls, cached tree reused. Seven full successful qualifications, one rejected compile during fixture migration fixed in P5. P8 evidence alone required no binary changes. No pending implementation.

Lib outward, two cached passes and both publications verified. 20 gates, 193 unit and 19 integration passed. Stage seconds {'configure': 2.036, 'build': 4.74, 'rebuild': 2.245, 'publish': 1.402, 'tests': 30.46}. SHA-256 bdfbc5511009b72889f46cf0d224f116bace131fcff6691f4a7d6f6bd279bd7e.
