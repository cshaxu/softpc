# Restart and template test timing

At ac7526e3 the scope is the live restart smoke test, the C-VID round trip
and their actual CTest registrations. Compare isolated original and candidate
runs. Map each observable, negative control and lifecycle transition to a
retained check. Accept a change only for repeatable savings without weakened
coverage. Otherwise retain the original and record why. Preserve time limits,
CPU ownership, the eight-slot live restart reservation and the pinned
renderer. Verify final selection against the original CTest inventory.

## P1 evidence and review

Global qualification applies because C-VID is a repository check.
The shared components remain frozen. The original test scripts and
candidate inputs were isolated below build before editing tracked code.

### Restart

- Baseline 44.463 s uninstrumented and 44.720 s with frame capture.
  The first readiness prototype took 26.022 and 25.717 s. The final
  complete-prompt variant passed in 25.550 and 24.936 s (median 25.243).
  A missing first CLS was rejected by the final variant at stage 3 in
  25.46 s despite a fresh text frame (sequence 31) and correct palette.
- Removed 20 s of unconditional UI sleeps. Kept the real initial cold
  boot, three pause/stop/start cycles and final Windows stop/start on
  the same machine, normal overlay media, new run generation and sequence,
  actual DOS prompt, padded-row controls and the 10 s boot wait.
  Idle still settles for one second before the two-second CPU sample
  with a 500 ms bound. No synthesized guest acknowledgements or retries.
- Kept keyboard delivery and pacing, Program Manager and Main, Run,
  both installed PIFs, six Alt+Enter and CLS inputs each, EXIT and
  fresh graphics followed by the Program Manager caption. A new mode
  alone cannot prove the PIF is ready. Seven captured 640 by 480 frames
  matched the active window title and prompt, rejected the opposite
  row and rejected the Program Manager. Seven text captures confirmed
  the same first and cleared rows (13 and 1, zero based). Fullscreen
  checks the complete C:\WINDOWS> prompt, stride and both palette entries.
  Coordinates and hashes belong to this installed image. Recheck on
  fixture changes. Timing success does not assert a separate key echo
  after every repeated CLS.

### C-VID

- Kitware 4.4.1, Ninja. Original and trial in alternating order
  22.208, 18.626, 20.209, 16.272 s. Final version with a common
  template restore operation in candidate/original/candidate order
  25.238, 25.592, 18.815 s. Host variation is substantial. Retained
  CMake build invocation over a backend-specific shortcut.
- Keep original tree and renderer identity, direct XP expansion,
  34 Git blob checks, LF, exact names, actual compiler inputs and
  34 adapted hashes. The empty isolated build expands the same new
  inputs using the pinned renderer and proves the same output bytes.
  Removed the redundant standalone new expansion. Kept all nine real
  build invocations including unchanged mtimes, missing sevid016 output,
  input edit, independent restoration and full recheck.
- After a successful clean restoration only the fixture renderer changes
  to signal its probe immediately. The invalid token uses the first
  unit to fail early. Restore inputs between invalid token, missing
  fragment and deleted unit checks. Each checks a nonzero exit and
  expected diagnostic. No change to templates, offsets or generator.

### Seven review areas

- Performance and scope are measured above. Guest performance is unchanged.
- Complexity estimate counts one per function plus lexical decisions,
  boolean short circuits and ternaries. C total 107 to 113, peak 20
  unchanged. The mode waiter drops from 14 to 9. The new predicate
  costs 11 for explicit text bounds, colours, complete prompt and
  foreground window checks. JS drops from 19 to 18 counting script
  body and arrows. No second polling loop.
- Ownership stays in the two existing test files. The PIF check uses
  the same published frame and region matcher as the existing UI proof.
- Simplicity. C +29/-21, JS +14/-13. Net nine test lines. No product
  code, new files of implementation, runtime states or new dependencies.
- Dependencies remain inward through existing frame and input APIs.
  Existing build target, tool pinning and eight-slot reservation retained.
- Correspondence. Reviewed T47 S9, T71 and T99 readiness evidence and
  the T101 template contract. CTest inventory compared equal including
  all commands, labels, processors and timeout properties.
- Execution efficiency. Isolated workers compared proposals. Final
  candidate timings were run separately. Preserved all checks and kept
  the long idle and lifecycle proofs independent of fixture speed.

## Full delivery

The preceding S34 delivery measured 44.42 s restart, 36.69 s templates
and 81.38 s elapsed. S35 measured 25.03, 18.76 and 52.56 s respectively.
These runs were on the same host, not controlled for identical load.
Do not add the timings of overlapping tests. The complete qualification
passed 189 units, 16 integrations and 20 checks including both CPU
profiles, desktop and native audio. Configure 3.582 s, cached builds
11.220 and 4.076 s, publish 5.010 s, test stage 52.653 s. Both destinations
verified SHA-256 8fb5c33133f855ea975d1211c639cdfcc19ecb5fcff54e1f4f0a6f61e0f19aff
and retained their INIs.

## Closure

The owner accepted T106 S35 P1 at b12d539e. Both test optimizations
passed full qualification. Remote identity and cleanup were verified.
T106 remains open.
