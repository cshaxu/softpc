# Lib control transaction simplification

Branch-local S55 P1 after [S54](../history/M9-T106-S54-library.md).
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
