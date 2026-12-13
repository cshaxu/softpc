# Elapsed heartbeat repair

The owner approved this bounded main-worktree Compat repair, small-five
delivery, no defensive additions and lower cyclomatic complexity. It does
not reopen or replace the parallel mirror-convergence audit. Implementation
baseline: `300731e8`; investigation also froze the preceding `de5e2a27` product.

Original approval: “批准，请你照此在主工作树中直接修复然后跑小五件套。
要求禁止防御性编程，保证cyclomatic复杂度降低。”

## Root cause and controls

The fixed XP SP1 baseline is `a2f6d7c93aa4f11efc51147566d5961c59a8ef89`.
Its `host_gen.h` defines `HOST_IDEAL_ALARM` as 54925 microseconds; `timer.c`
advances ideal time by this amount and clamps sampled host time to ideal time.
Compat previously advanced that heartbeat for every 50-millisecond native
callback. Sustained delivery therefore advanced ideal time 9.85% too quickly.

WinME setup's PIT channel-2 mode-0 calibration compares ten loaded loops with
ten empty loops. In the reproduced failure both totals were 20; their difference
was zero. W9XSETUP.BIN segment 1 helper 077C executed DIV CX at 0790 with
dividend 948000 and divisor zero, called from segment 2 at 8476. These are
addresses in that tested image, not general-purpose patch locations.

The independently instrumented original control recorded 40/40 clamped samples
and ideal time 4.261760 seconds ahead. The elapsed-time candidate recorded
0/41 clamped samples and reached the installer welcome page. Before adding
instrumentation, a frozen relink reproduced every published PE section
byte-for-byte. A 55-ms-only candidate still produced 40/41 clamped samples and
was rejected. An initial multi-heartbeat-per-dispatch prototype was also
rejected after a later exception; that exception's cause was not established.
The accepted implementation preserves one heartbeat per executor boundary.

The formal, uninstrumented product subsequently reached the same welcome page
with SMARTDRV and SETUP /IS on a disposable overlay. The internal displayed
frame was read from the owned test process, independently of window occlusion.
This verifies the reported initialization failure, not a complete installation.

## Single ownership path

Only `compat/platform.c` changes production behavior. Native callbacks set one
atomic notification flag and signal the already-owned event. The existing
executor reads the full-width Lib monotonic clock and advances its elapsed
baseline by `HOST_IDEAL_ALARM` before issuing the original heartbeat. Outstanding
elapsed credit remains on that same path for the next instruction boundary.
No guest-specific condition, synthetic PIT result, additional timer thread or
alternative dispatch is introduced.

Two 64-bit values retain the running baseline and paused elapsed credit.
Stopping joins the producer before capturing credit. Resume rebases against
current monotonic time; paused time earns no credit. Existing reset and
snapshot-restore bootstrap clearing starts a fresh interval. The existing
quick-event timestamp ABI still explicitly narrows at its original boundary.

The old CAS decrement loop is removed; both notification mailboxes coalesce.
The callback's null-event check is removed because initialization creates the
event before starting the producer, and shutdown joins before closing it.
Lib's successful counter read already guarantees a positive frequency, so its
duplicate check is removed. A real counter API failure uses the existing clock
failure/lifecycle exit state; it never earns a heartbeat through unsigned
subtraction. Joined timer ownership is cleared before reading the clock.

## Complexity and scope

Lizard 1.26.1, identical options on the complete unpreprocessed `platform.c`:

| Measure | Before | After |
| --- | ---: | ---: |
| Sum of function cyclomatic complexity | 156 | 153 |
| Function count | 58 | 57 |
| Decision contribution (sum minus function count) | 98 | 96 |
| Removed CAS consumer | 3 | 0 |
| Native callback | 2 | 1 |
| Clock read | 3 | 2 |
| Executor dispatch | 4 | 6 |

Dispatch contains the necessary elapsed-time decision; overall complexity
decreases rather than being moved into another production file. Reproduce
with `lizard.analyze_file.analyze_source_code` on the baseline Git blob and
current source, summing `function_list[*].cyclomatic_complexity`.
Mirror, ROM, original/new templates and shared components are unchanged.
The existing 891-point/7154-line effective XP mirror total is unaffected.

## Verification and similar-issue sweep

The existing platform fixture now exercises early/repeated notifications,
exact interval boundaries, three delayed intervals delivered separately,
fractional pause credit, a pause spanning the x86 timestamp range, fresh
bootstrap rebasing, native counter failure and real CCPU dispatch/unwind.
Its concurrent producer test now verifies coalesced notification consumption
with the correct event lifetime, not one heartbeat per callback. The same
fixture links both SPC486 and SPC386; no second test implementation is added.

Search scope: Compat heartbeat producers and consumers, Machine reset and
snapshot lifecycle, runtime pause/resume and original timer interval/clamp.
`rg 'host_timer_event\(|HOST_IDEAL_ALARM|50u, 50u' src/app-softpc/compat`
finds the single native producer and executor dispatch. Device work remains
in `host_timer_event`; control wakes are independent coalesced notifications.
No other callback-count-to-heartbeat path was found in that bounded scope.

## P14 delivery

Full cached build, unchanged-source repeat and timestamp freshness passed.
The older EXE was rejected by the build-timestamp verifier with exit 1.
All 184 units and 17 checks passed, including the two CPU-profile clock
fixtures. The first cleanup selftest encountered sandbox EPERM when creating
its test directory link; the unchanged test passed outside that restriction,
and the final complete 201-test run passed with temporary files under build.
Seven affected non-desktop/non-native-audio integrations passed: runtime,
restart boot, input continuation, command provider, snapshot transaction,
cross-process snapshot and presentation shutdown. The remaining eight
integrations are not claimed as run for this small-five delivery.

Production: one path, `platform.c`, +39/-33 (net +6). Test source:
`platform_failure_smoke.c`, +135/-25 (net +110). Build registration:
`CMakeLists.txt`, +15/-1 (net +14). These are `git diff --numstat` against
`300731e8`, excluding documentation and the published binary. No effective
mirror point or line is added or removed by this repair.

Both publication destinations contain the same final EXE SHA-256:
`dab072a6410aa916eba69ff1584fe23d13db9071291c2283c5345ca8aaee651a`.
Both adjacent owner INIs retain their pre-publication hashes. The disposable
overlay's frozen base retains SHA-256
`0d1d1bec2cfa539a0326f4ac7fe517a3cec2619135f4122005f8b4c23897eb5e`.
No user guest media or configuration was rewritten.
