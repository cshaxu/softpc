# Library follow-up review

Owner-authorized branch-local work following [S50](../history/M9-T106-S50-library.md).
No public layout or policy change. Keep the native Fixed behavior,
source identity and latest pending adaptive viewport. Keep T106 open.
Run Windows test.cmd full from lib per step with the same Ninja and ccache
trees. No package publication, main checkout changes or push.

| Step | Focus | Proof |
| --- | --- | --- |
| S51 | Native state ownership and message handlers | Modal, capture, sizing, reentrancy, GDI failure and retirement |
| S52 | Graphics and text rendering | Exact baseline after drops, padding, palette, font, cursor and measured cost |
| S53 | Broker and normalized input | Cancel, UTF-16 fragments, raw input, mouse and keyboard order |
| S54 | Test seams and final seven-point review | Keep registered coverage, compare sources, complexity and costs |

Each run owns build/current/qualify.log and its run directory with exit and report.
Retain concise results here. Compare with S50, never infer product speed from a fixture.


## S51 local verification

Compared Win32 window source and fixtures with S50. All 32 component case labels retained, counts in four changed fixtures unchanged (30, 39, 119, 362 assertion or case lines). One native dispatch, same order for frame consumption, clip refresh, Fixed sizing and default raw input. Surface lifecycle takes only surface state. Geometry, normalized input and latest viewport have separate storage. Paint transaction and reentrant mailbox drain remain on the same thread. No ABI changes.

Windows test.cmd full from lib through App at c2ebfb5d plus this change. {"checks":20,"unit":193,"integration":19}. Seconds {"configure":2.05,"build":8.28,"tests":27.4}. Built executable SHA-256 5b61a2182acba41428d7fc5cd60d936e1b6b5003bd16c0935da37cd79c5d7089. Tracked source and test additions/deletions including manifests {"src":[236,207],"test":[141,141]}. Local only per owner. No release or push.


## S52 local verification

Windows x86 QPC over 96 frames each. RGB 1920x1080 static, one pixel, full rewrite including generation and 640x400 text static, palette change in ms/frame. S51 object 1.602 / 1.433 / 1.074 / 0.441 / 0.604. Concurrent with qualification 1.107 / 1.111 / 1.525 / 0.333 / 0.630. After process exit 0.981 / 0.857 / 0.944 / 0.286 / 0.480. Host load affects results. No guest speed guarantee. Test all seven positions of padded scanline. Keep private surface bounds check in render_frame because independent callers test mismatches and rejection must preserve pixels. No producer hint or additional cache. Damage still resolves dropped frames, palette and fonts.

Windows test.cmd full from lib through App at 1045efce plus this change. {"checks":20,"unit":193,"integration":19}. Seconds {"configure":1.769,"build":6.368,"tests":24.74}. Built executable SHA-256 c2170552d109606252508b1d94ce6f67dff92346b2b78cf23624fd1f38c42768. Tracked source and test additions/deletions including manifests {"src":[17,7],"test":[19,2]}. Local only per owner. No release or push.


## S53 local verification

Reviewed both native read loops, pending release before delivery, cancellation during draining, overflow, UTF-16 split and empty lines. Keep one stop/failure path per mode. Shared private modifier mapping covers Control, Alt and Shift for chord press, release and hotkey classification. Keep existing key ledger, preserve order, release ownership, allocation failure and orphan release semantics. No public type or thread change. Windows input and broker cases included in the regression.

Windows test.cmd full from lib through App at 08e58481 plus this change. {"checks":20,"unit":193,"integration":19}. Seconds {"configure":1.505,"build":7.327,"tests":24.906}. Built executable SHA-256 1fb70f23a758fdc09c67cd8b89317d3c427d957b950cbcc63c370a03cbc45c93. Tracked source and test additions/deletions including manifests {"src":[119,92]}. Local only per owner. No release or push.


## S54 local verification

Five Windows test targets now link the real platform-neutral library objects with their test platform definitions. Checked all five CTest identities and unchanged unsupported statuses, native file failures and keyboard layout flags. The initial run passed 231/232. Restart test 64 failed at prompt_roundtrip(runtime, 0), stage 3 after 24.74 s. Text frame 28 showed ls instead of CLS and Bad command or file name. The fixture enqueues scan codes directly into Machine, bypassing host chord mapping. No test edit, timeout adjustment or synthesized input. Same executable isolated passed 24.82 s. Final full run passed including restart 25.06 s. Cause unresolved. Retain as a separate App timing investigation.

Windows test.cmd full from lib through App at 322420a9 plus this change. {"checks":20,"unit":193,"integration":19}. Seconds {"configure":1.639,"build":2.053,"tests":25.177}. Built executable SHA-256 b9759fdbdc4d631cb37a2d7b3d498e6061f3607aa6b1288cdd00610eeb2de16d. Tracked source and test additions/deletions including manifests {"test":[146,136]}. Local only per owner. No release or push.

## Seven-point review against c2ebfb5d

Review scope is Lib C and headers plus registered consumers. Names and contracts
in public interface headers stayed unchanged. Only the isolated branch changed.

1. Keep producer RGB and shape validation. Render has independent callers
   requiring rejection of mismatched destination dimensions. Do not accept an
   unchecked surface or infer damage from dropped producer frames.
2. rg over src/lib include edges found no new cross-owner private header.
   Window only consumes types, base and kvm-base. GDI allocation and retirement
   operate on surface storage. Geometry and input remain local to the window
   thread. The viewport slot alone carries the shared latest viewport under
   its original lock. No new dispatch, runtime switch or public state.
3. Share clip refresh and modifier mapping. Direct production C includes in
   test/lib decreased from 59 to 54. Preserve private allocation, platform
   substitutions, static helper and identity exhaustion probes. Linux file
   close is intercepted inside the common source. The Win32 storage probe
   intercepts platform calls only. Source includes are not build counts.
4. Same branch-count heuristic as S54. Production peak 66 to 55, functions
   above 15 from 25 to 24. Sum 2591 to 2595 across 481 to 488 functions.
   Test peak 62 to 58. The 32 native message cases, 28-point frame consumer
   and 26-point mouse movement retain ordering and ownership. Do not split
   solely to reduce the score. These counts are estimates.
5. Production C/header files 115 to 116 and lines 10644 to 10709. Test files
   78 unchanged, lines 11591 to 11618. Compare S54 geometry.c after undoing
   member qualification and it matches exactly. Reviewed native paint,
   reentrant notification, capture, raw default handling and zoom paths.
   No changed Fixed policy. This does not prove all desktop configurations.
6. See S52 rendering measurements and per-step Windows timings. No PGO,
   guest or end-to-end speed claim. Full-frame cost varied under contention.
7. Retain 232 identities. Test assertion lines 3138 to 3142. Same broker
   backend and frame across palette/cursor/stream, attribute retries and
   output extent tests. Keep all five platform fixtures linked against their
   own test substitutions. Windows-only qualification, no Linux product build.
   The restart anomaly remains in the review ledger.

S54 local code review at d1c82099. All four branch steps are local only. No push, external delivery or T closure. Main owns the independent research.
