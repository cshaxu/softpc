# Long-Term Review Ledger

CURRENT owns active work; the runtime-performance candidate remains in Queue.

## P2: package Console startup interruption

- Observed in T100 S4 P84: x86 package/compact tests pass in isolation but
  sequential starts sometimes interrupt before Console attachment. Captured
  stage=1, error=6, child exit=0xc000013a; desktop remained Active. No orphan
  product process. This is not diagnosed as an RDP disconnect or DSP regression.
- P86 repeats the compact startup interruption on x64 and reports stage3/error0,
  child 0xc000013a on x86 before the one-line source restoration. Both pass
  isolated against final publications. Root cause remains unproven; see
  [P86 results](../etc/evidence/softpc/m9-t100-owner-decisions.md#s4-p86-nt_cgac-retained-difference-proof).
- Admission condition: owner admits a separate package/host Console lifecycle
  investigation; reproduce and compare baseline before proposing any repair.
- S15 additionally observes x86 package Window restart stage16/error0 with the
  child still running and desktop Active; the unchanged EXE passes in isolation.
  This different symptom is not attributed to the earlier startup interruption.
- S16 fifth delivery observes x64 package/compact stage16 failures with extra
  characters before the injected pause command. Both unchanged tests pass on
  isolated retry with desktop Active. Input origin remains unproven; this is
  evidence for the same deferred package investigation, not a disconnect claim.
- S18 observes the same x64 package stage16 class: injected pause appears as
  `4pause`, child remains running, desktop Active. The compact case passes.
  This is not attributed to the snapshot observer change or a disconnect;
  retain it under this package-input investigation.
- Evidence: [P84 results](../etc/evidence/softpc/m9-t100-owner-decisions.md#s4-p84-restore-dsp-internal-ownership).

## P3: remaining C-VID helper local allocations

- T100 S20's broader scan of base/cvidc finds 81 LocalIUH allocation/release
  pairs outside the admitted sevid000-030 drawing-rule corpus: sinit011.c (20),
  sinit012.c (32), sinit013.c (29). These initialization/state-access helpers
  retain their original storage strategy; no correctness defect or measured
  performance impact is established here.
- Admission condition: a separate owner-approved helper lifetime/performance
  audit demonstrates benefit before extending the mirror optimization. Do not
  expand S20's measured 31-file change merely to remove every allocator name.
- Evidence: [S20 finite ledger](../proposals/m9-runtime-performance-investigation.md#finite-change-ledger).

Shared-fixture timing TEST01 was resolved and accepted in
[T100 S2](../history/M9-T100-S2-candidate-review.md). The ordered mirror review
and final generated-file decisions are completed and owner-closed in
[T100 S4](../history/M9-T100-S4-ordered-mirror-audit.md). They are not TODO debt.
T100 itself remains open pending its separate closure audit.
