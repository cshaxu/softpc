# Initial fullscreen

Session retains the preference in its nested Window options. Window applies it before the native surface is shown.

## T107 S23 review

Baseline 79f42565. The only desired state is kvm_session_options.window.full_screen. During construction Window seeds its existing worker mode, applies placement in prepare and requests capture through the existing transition rule on the native shown signal. Lib owns native visibility and treats initial placement as one move. It saves a visible restoration command if placement was hidden. No startup control is posted. Failed creation leaves no published instance. Frozen windows wait for thaw. Subsequent CAF requests retain the FIFO and accepted preference across CAI.

Rebuild the public components together. Update RunOS controls.c to assign out->kvm.window.full_screen from controls->initial_full_screen. Keep display selection separate. No peer edits or changes to the INI.

## Eight quality checks

- Performance. Same Windows desktop, isolated Release frontend on each revision, 15 interleaved runs each. Timed from starting active fullscreen creation to reading the viewport after first frame ACK and desktop checks. Median fell from 39.730 to 26.738 ms. Samples vary with host scheduling. No general guest speed claim. Every baseline snapshot was revision 2 and every candidate revision 1. Revision counts distinct dimensions, not callbacks.
- Complexity. Same lexical estimate on changed C/H files, one per function plus if, for, while, case, conditional and short-circuit operators. Production 439 to 442, peak 27 unchanged. Tests 669 to 672, peak 36 to 35. New decisions cover preparation, hidden placement and shown dispatch. Session drops the second startup failure path.
- Boundaries. Lib reports completion of native show and focus. KVM owns viewport and capture. No platform implementation outside Lib.
- Size. Production C/H net +13 lines and tests +26. No new preference, timer, thread or product-specific branch. No new source files.
- Dependencies. Session embeds Window options. Emulator and PC fixtures use the same nested contract. No new target edges.
- Coverage. Native show spy covers frozen first show and ordinary styles. Desktop integration checks viewport revision, client dimensions, capture and restored outer rectangle. Session tests cover creation failure, retry, stale identity and preference retention. Emulator checks generation and zero extra requests on recreation.
- Execution. First full passed 245/246. One obsolete test expected a third fullscreen command on recreation. Replaced it with checks for exactly two explicit requests and the constructor preference. Global run-15400-30047 passed 206 unit, 20 integration and 20 checks, including independent KVM build. Technical wall time 51.81 s with 3.665 s build, 1.752 s rebuild, 1.076 s dual publication and 40.058 s tests.
- Consistency. Naming and manifests verified across production and test owners. Linux remains unimplemented. No hardware or guest lifecycle changes.

Microsecond samples in collection order per build

- Baseline 27656, 42823, 42610, 35810, 31335, 54506, 30050, 35814, 50560, 35833, 32652, 56451, 47718, 39730, 55446
- Candidate 62046, 22417, 26185, 58732, 23925, 26206, 26649, 30785, 25120, 25212, 30312, 26738, 34666, 36440, 34069
