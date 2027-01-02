# M9 T107 S57 Win32 first paint

Owner accepted P1–P3 and closed S57 at 451bfeca15916b70b5e775378974d725046e8f64.
T107 remains open. The shared packages are frozen again.

The owner reported host content visible before a usable frame and enlarged
under desktop scaling. Preserve the existing DPI context, incremental
drawing, window policy, input and ownership. Do not infer the full incident
timeline from a matching visual signature.

## Verification plan

P1 trace the actual surface producer and native paint transaction. Compare
the original against a minimal platform repair on the same desktop. Separate
window DC readback from screen composition and reject unreadable samples.

P2 exercise absence, recreation, declined paint and failure in the platform
fixture. Check valid graphics, text, margins, clip, partial and repeated input,
exposure, sizing, minimize, maximize, restore, fullscreen, DPI and teardown
through existing owners and focused native checks. Account for each case by
measurement, test or an explicit limitation.

P3 verify manifests, full delivery, both releases and the eight quality
criteria. Record the affected packages for independent imports.

## P1 Decision

The erase handler assumes paint owns the background. Before a usable frame,
paint reported success without drawing. EndPaint validated stale client pixels.
The class brush alone cannot handle damage submitted without erase, including
the native damage API. Paint now fills through its clipped DC on the existing
empty path. A newly allocated DC alone cannot authorize presentation. Creation
and teardown clear validity. Native sizing can dispatch before rendering, and
the renderer sets validity only after completing the image. A declined layout
also gets black. A failed fill follows the same EndPaint and I/O error path as
a failed border. No request for a second pass.

## P2 Pixel evidence

Local native probe, Windows default desktop at 1920×1080 and 150%, frozen
adaptive Window, real frame exchange, ACK and compositor settling. Compare all
logical client pixels from the window DC and separately the central 310×220
physical screen pixels after checking window ownership. The first 664×521
client measured 996×781 physical. Counts below are wrong pixels.

| Before usable content | DC before | DC after | Screen before | Screen after |
| --- | ---: | ---: | ---: | ---: |
| First show | 345944 | 0 | 68200 | 0 |
| Backdrop removed | 345944 | 0 | 68200 | 0 |
| Maximized (830720 pixels) | 549112 | 0 | 68200 | 0 |
| Restored | 345944 | 0 | 68200 | 0 |
| Injected marker, invalidate without erase | 345944 | 0 | 68200 | 0 |

58425 initial DC pixels matched the marker exactly. Other nonblack pixels
are counted as errors without assigning their origin. The injection matched
the marker throughout both samples before repair. First graphics, 16×21 update,
repeat, maximize, restore, minimize/restore, fullscreen round trip and 480×320
surface replacement had zero errors before and after. The rebuilt libraries
also passed a 640×400 text glyph and border check, repair of a 24×39 local
overwrite and full exposure with zero mismatches. One probe run failed the
visibility prerequisite and was discarded before screen sampling. A fresh run
passed all 17 observations. Samples exclude animation and do not establish
the original T46 event order or autonomous repair of damage without invalidation.

## P3 Delivery and review

Full run-10042-16917, four slots, isolated suite, both publications verified.
228/228 passed. Wall 48.11 s before Git including 26.40 s CTest. Build
28.098/10.770, foundation 4.489/4.489, L0 19.886/5.620, repository gates
22.205/11.966, L1 17.504/6.310 and L2 43.370/18.163 slot seconds/wall seconds.
Intervals overlap.

1. Valid frames use the same blits and damage calculation. One clipped fill
   on a paint without content. No claim of measured frame-rate change.
2. Same conditional and short circuit, unchanged production branching.
3. Only Win32 presentation owns background coverage.
4. Production +4/−4, reuse existing validity and black operation.
5. No interface, dependency, DPI policy, product or XP source change.
6. Lib host fixture checks absent and unready surfaces, callback refusal and
   fill failure. KVM capture contract and frame damage tests retain text,
   cursor, clipping, duplicate, reentrancy and partial update assertions.
7. One full acceptance. Shared library change relinked 30 binaries.
8. Existing platform naming, paint conventions and matched manifests.
   Both peer repositories shared the same two pre-change Lib trees.
