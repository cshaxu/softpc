# Lib control transaction simplification

Branch-local S55 P1 through P3 after [S54](../history/M9-T106-S54-library.md).
Read both peers' src call sites with rg for lib_audio_pcm_stream_,
console_broker_ and kvm_window_. Recheck Windows test.cmd full --from lib
including the complete consumer chain. No external publication or push.

- SoftPC compat/audio.c needs ordered speaker flush. compat/sb_pcm.c
  needs pause and discard. NXVM MyNES and MyPC110 use set_active.
  PCM owns admission, waiting and completion. Do not ask the backend
  to cancel writable waits for flush. Base Sync owns the wait primitive.
- Both Emulator UI implementations use the monitor's cooked-line request
  and cancellation. Broker checks the current binding under its transaction
  lock. Only a failed native cancellation marks the broker broken.
- UI sends scalar commands and copied titles. Window owns title bounds,
  Base owns UTF-8 validation and the KVM mailbox owns FIFO storage.
  The reserved stop slot and failure after acceptance do not change.
- Keep platform aliases, shared structures, ABI, guest behavior, Fixed
  geometry, frame exchange and hardware paths intact. No cross-owner
  callback, extra cache or alternate control transport.


## S55 local verification

Reviewed callers and git diff against 56550fe4. Scanned both src trees with rg for window commands, line bindings and PCM controls, then checked the single mailbox copy, synchronous completion waits and native cancellation. Keep the public null checks, typed public entry points and lock ordering. Reuse the bounded title length at both Window entry points. Empty title and zero ACK padding cases extend the existing capacity test. Frame and control storage, native sizing, admission errors, PCM epochs and queue order are unchanged.

Lib production C and headers 10709 to 10682 lines, 9106 to 9075 nonblank code lines (same S54 heuristic), 116 files unchanged. PCM -17, Window -10, Broker unchanged in length with a single locked binding predicate. Estimated total complexity 2595 unchanged. Five added test lines. No speedup claim. No new component, callback, public declaration or extra test identity.

Initial run failed only the source boundary gate because a helper reused the prohibited console_broker_cooked prefix. Named it for the line binding check without changing the gate. Next run passed that gate but failed restart test 64 at prompt_roundtrip(runtime, 1) stage 3, graphics 640x480 sequence 81. Isolated same executable passed in 24.15 s. No timeout, guest, or test pacing change. S54's restart TODO remains open, same stage with a different initial mode and no proof of identical cause. No NXVM build or import.

Windows test.cmd full from lib through App at 56550fe4 plus this change. {"checks":20,"unit":193,"integration":19}. Seconds {"configure":1.725,"build":2.128,"tests":24.818}. Built executable SHA-256 76f1e8c3cdcc7244f6ff9269fb0c5106168af82cde9d739dc3435171238b4c50. Tracked source and test additions/deletions including manifests {"src":[72,99],"test":[6,1]}. Local only per owner. No release or push.

## S55 P2 native ownership

Broker activation coordinates reader retirement and output selection. Only native reader code manages line completion. Only output code manages cell writes and display restoration. Test doubles include the units they intercept and resolve other functions from the same archive. Window dispatch retains input, policy and notification order. Geometry owns initial bounds. Presentation consumes frames and paints. Audit blink ownership across both dispatch and presentation. No public interface change.


## S55 P2 local verification

Win32 function comparison ignoring private linkage found 33 unchanged Broker bodies and 67 of 68 Window bodies unchanged. Blink rejects missing text or present graphics with the same truth table. Fixed resize and zoom, viewport notifications, input, cancellation and native call order are preserved. No new library, public API, state copy, dispatch or test identity. Five Broker probes directly include 2968 implementation lines instead of 4350, excluding headers. Two full native mocks still need all three units. Production gains two compilation units. Lib C and headers 10682 to 10704 lines, 116 to 120 files, estimated complexity 2595 to 2594, peak still 55. No speedup claim.

Three compile stops before tests identified missing Win32 text, color and invalid handle declarations. Added direct includes to their users. Final Windows run passed without any assertion or timeout changes.

Windows test.cmd full from lib through App at 43bd8758 plus this change. {"checks":20,"unit":193,"integration":19}. Seconds {"configure":1.801,"build":5.655,"tests":25.021}. Built executable SHA-256 6843ca1985c5db2c8636ea5b858ed9ed602f11ee53ab9df89218e3b01ffad17b. Tracked source and test additions/deletions including manifests {"src":[933,903],"test":[14,10]}. Local only per owner. No release or push.

## S55 P3 message ownership

All 32 case labels preserved. Input, timers, paint and mailbox dispatch remain direct. Native management handles sizing, zoom and lifecycle. Focus loss shares release then reset. WM_INPUT still reaches native cleanup. Fixed tests unchanged. Added three Adaptive default processing checks to the sizing probe. No new test process or API. Estimated branch complexity 55 to 30 for the callback, 26 for management and 1 for focus loss. Total decision count unchanged. Production adds 12 lines. No runtime gain inferred.

Local Windows test.cmd full from lib at 87769ef7 plus this change. {"checks":20,"unit":193,"integration":19}. Seconds {"configure":2.756,"build":10.883,"tests":28.179}. Built executable SHA-256 e24a4f186c282794c726be198880ae05139de291827d129c5a8829bad8fbfb39. No release or push.

## S55 P4 and P5 integration

The owner subsequently authorized Windows publication, main integration and push, including separate review of the staged S46 study. Main records that research in 5b2b3f32. Its original proposal blob matches the [handoff](M9-T106-S46-research-handoff.md). No x64 port adopted. Retain S46 for owner review.

At e1b23f43 the Windows full delivery from Lib rebuilt twice (2.512 and 2.450 seconds), verified freshness and published both destinations in 1.822 seconds. Preserved INIs. Package SHA-256 fc802316c58660c4055271218effaea0865aecc6313c516addf236baa695b8f0, timestamp Dec 22 2026 07:51:27. P4 cf476ae1 tracks that executable.

Run 26014-28759 first passed 231/232. The native compact console supervisor reported User interrupt after 1.09 s. Cause unconfirmed. CTest 4.4.1 repeated the unchanged selected list with eight jobs on the same binaries, 232/232 in 25.42 s including compact console in 3.82 s. Reconciled retry XML against the original plan, 193 units, 19 integrations and 20 checks. Verified package and both release digests again. Original delivery process exited 8, subsequent standalone CTest exited 0.

Accounting correction from tracked files. P2 output.c has 353 lines and Lib has 10705 C/header lines at P2, 10717 at P3. Broker source inclusions total 2971 lines. S55 closes on main. The subsequent read-only size review introduced no removal of public aliases or other implementation changes.
