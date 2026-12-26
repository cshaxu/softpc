# M9 T107 S24 Construction and publication audit

At 0e13c166 the ledger covers each pair of shared source and test roots.
Inspect construction values, the first observable state, later updates and failure
ownership. Classify each family as retain, change candidate or unresolved with
proof and a receiver. Finish when all five pairs and both priority experiments
have a disposition. The subsequent owner decision below supersedes the initial recommendations.

| Work | Owner and evidence |
| --- | --- |
| P1 | Coordinator inventories all five packages and their tests. |
| P2 | Layout investigator measures native show and first-frame placement. |
| P3 | Queue investigator tests paired controls at capacity. |
| P4 | Coordinator traces CAF acceptance, failure, retirement and recreation. |
| P5 | Library investigator traces Lib audio startup and PC/debug consumers. |
| P6 | Coordinator checks Emulator binding and surface reconciliation. |
| P7 | Coordinator reviews the combined evidence and proposes acceptance criteria. |

## P1 inventory and review boundary

Scan C and H under each named src and test pair for create, open, initialize,
bind, configure and set operations. Trace the owner of the first observable
state through callers, error paths and corresponding tests. Counts are source
inventory, not claims of line or branch coverage. Paths below are relative to
the package owner.

| Package | src / test C and H | Finding and receiver |
| --- | --- | --- |
| Lib | 98 / 73 | Keep primitive setup, file and medium opening, INI parsing and task handoff. Review Console callback timing and audio below. |
| KVM | 44 / 34 | Window placement and controls need work. Keep Base exchange, Console isolation, CAF preference and worker fault ownership. |
| Emulator | 22 / 21 | Fix paired submission and redundant reconciliation. Keep Product binding order and Machine shutdown. |
| x86-debug | 12 / 7 | Keep debugger allocation separate from machine attachment and reopen. Register and watch edits are runtime operations. |
| IBMPC Product | 13 / 5 | Keep independent Command and Hotkey initialization. Clarify registry assignment at Entry. |

## P2 first visibility

On an isolated 1280 x 720 Win32 desktop use the cached x86 release libraries,
the frontend test's ACK barrier and the native desktop fixture. Capture an
800 x 600 graphics publication before Window creation or after first sampling.
In both cases notify the Window after the first sample. Measure again after
another ACK. Three runs per cell, 18 completed. A six-second watchdog attempt
was inconclusive and excluded. The repeat used a sixty-second bound.

| Mode | Outer before and after | Client before and after | Notifications per run |
| --- | --- | --- | --- |
| Scale | 680 x 560 to 816 x 639 | 664 x 521 to 800 x 600 | 0 |
| Adaptive | 680 x 560 unchanged | 664 x 521 unchanged | 1, revision 1 |
| Fullscreen | 1280 x 720 unchanged | 1280 x 720 unchanged | 1, revision 1 |

Six further Scale trials used 80 x 25 text, three per availability condition.
Three additional trials published text to a real raw Console and Broker,
waited for Console ACK, sent a CAI semantic event with its source identity
through KVM Session, retired the Console and presented the same publication
in Window. All nine changed outer bounds from 680 x 560 to 656 x 439 and
client dimensions from 664 x 521 to 640 x 400 with no viewport notification.
This brings the total to 27. The CAI trials did not inject physical keys.

The barrier intentionally separates first show and delivery. This proves
geometry changes, not their duration or perceived flicker. The frame can
already exist when Emulator session/session.c drives creation. KVM
window/events.c still chooses default bounds and window/presentation.c calls
window/layout.c after display. No redundant viewport was found.

Recommend a creation-only hint for windowed Scale when the current run has a
validated publication. Pass its sequence with the create operation, never as
a saved preference. Use the existing protected latest-frame observer and
Window's frame-size calculation. Check publication identity and generation,
retain only scalar dimensions, leave the lock before native calls and reuse
the initial fit in prepare before show. Avoid a second placement for equal
dimensions. No diagnostic copy, duplicate font math, waiting or second
consumer. Missing or superseded data keeps the current first-frame path.
Test work-area bounds, DPI, text fonts, size changes, stale generations, CAI,
frozen recreation and CAF restore before accepting a design.

## P3 paired controls

The isolated x86 probe used the existing leaf capacity fixture, production
Session completion and presentation code and the real 32-entry Window FIFO
with no draining worker. For both running and paused, via both direct and
completion entry points, all twelve observations followed this table.

| Free entries | Accepted | Direct result | Completion |
| --- | --- | --- | --- |
| 0 | none | LIMIT_EXCEEDED | false |
| 1 | title only | LIMIT_EXCEEDED | false |
| 2 | title then frozen value | OK | true |

Session returns failure from the loop. No asynchronous failure was needed.
Repeating one paused completion succeeded sixteen times before refusal.
A separate state-machine probe retained the real Console lifecycle, Window
queue and event processing with successful Broker replacement, focus and
product callback substitutes. With Console selected and graphics active,
console_control=0 queued paused title and freeze twice (runtime, then Broker).
Resume needed the Broker completion and queued one pair. With the default
console_control=1 only one pair per transition was sent. With consumption
deliberately stopped, the sixth and ninth pauses respectively failed. Normal
desktop exhaustion has not been demonstrated.

Recommend one Window FIFO record per joint update. Two explicit control
kinds can carry the freeze choice while the existing payload holds all 128
title bytes including NUL. Keep standalone title and freeze for NTVDM64
ntcon-exe/frontend_session.c. Preserve title checks, ACK order, native failure
reporting, single capture and input reset. This guarantees queue admission
only, not atomic host calls. Do not grow Base, retry or add a state cache.
Restrict Broker-triggered updates to necessary running readiness transitions.
Check in-flight attach/detach and resume before removing duplicate submissions.
Require zero-or-one admission at 0/1/2 slots, maximum UTF-8 title, both Console
policies, failure and ACK tests in existing fixtures.

## P4 to P6 other contracts

- KVM session/session.c owns the requested fullscreen preference after
  admission. Window worker.c handles actual state. On native failure Base
  component.c closes the mailboxes and reports failure to Emulator's terminal
  event path. Preserve this separation. Test asynchronous failure after
  acceptance separately from enqueue refusal. No extra persistent flag or ACK.
- PCM stream.c and SoftPC sb_pcm.c set gain and notification before guest
  writes. Same-rate reuse still requires mutable settings. Notification can
  immediately call back. MIDI sb_midi.c first saves host volume. Keep both
  sequences. No real endpoint performance claim.
- Console Broker can signal activation and reset before create returns.
  Document callback timing at its interface. Session queues the initial
  runtime fact first and monitor input ignores these binding events.
  Keep cooked/raw isolation. Base task entry receives its own task argument.
- Product composition.c starts with a stopped Machine, creates Session, then
  installs its sinks before running. The normal worker waits for commands.
  Shutdown precedes Session disposal. Keep late binding. KVM binding can
  change when no leaf exists, as exercised in integration/frontend_smoke.c.
- PC Entry publishes the provider after initialization. Clarify in
  ui_interface.h that Entry supplies both hotkey registries and Presentation
  supplies delivery. No duplicated option structures. Debugger open remains
  lazy. Eight existing cached checks passed in isolation covering PCM
  lifetime including injection, Win32 PCM and MIDI, Broker, PC Entry,
  Hotkey, Command and debugger Machine. These do not qualify a release.

## P7 decision

Prioritize P3 admission and repetition, then P2 known dimensions. Document
the two initialization contracts separately. Retain all other reviewed
families. NXVM 39f8a24361 shares the paired call pattern. NTVDM64 4401a5b9ce
uses independent setters. Neither peer was changed or required for probes.

Eight-area review covers observable work (geometry and enqueue counts only),
unchanged control flow and complexity, owner-local remedies, zero tracked
production/test line change, inward dependencies, matching fixture gaps,
parallel probes reusing cached builds and consistent lifecycle semantics.
No candidate performance, visual latency, physical keyboard or full guest
regression is claimed. No production changes or release authorized.

## Owner review after P1

Keep the initial Scale layout, independent title and freeze operations,
fullscreen preference and audio behavior. The observed geometry change
does not establish perceptible flicker. The single-slot case concerns
two independent operations with existing failure propagation.

Only the Console Broker callback timing and PC UI field ownership comments
and corresponding hashes are approved. No production logic change.

## Final disposition

Owner accepted S24 and kept T107 open. Original request:

> 好，准入T107 S24，按照你的建议采用多agent并行审计公共十组件的构造契约与状态发布一致性，重点调查P2和P3，先隔离实测，给我完整的审计报告和整改方案，暂不实施。

Retain the uniform runtime and Broker reconciliation rule. The candidate
kept lexical CC at 10 but required readers to reason about the event source
in each machine state. The occasional repeated pause update has no demonstrated
user impact under normal consumption. Keep the two independent controls.
This decision supersedes the P2 and P3 recommendations above.

Audit 65c56329 and interface comments 8d0d13b7 verified. Both headers
were byte-identical outside comments. Against 0e13c166, git diff --numstat
reports +6/-2 in the two headers, +2/-2 in their manifests and no test changes.
No runtime logic changed. S23 remains the latest qualified release.
Shared components remain frozen.
