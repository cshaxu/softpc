# Sound Blaster DSP reset and MPU lifetime

Preserve MIDI when guest PCM startup resets the DSP. Keep the existing initialization sequence on device attachment and explicit MPU reset semantics.

## Evidence

Baseline 810fb1c7. XP SP1 a2f6d7c93 host/src/nt_sb.c at 826 left ResetMidiDevice disabled. T93 S8 980984d0 initialized MPU state inside ResetAll. Both device attachment and DspResetWrite call it, so guest writes 1 then 0 to 226h during PCM startup discarded the parser and pending reply, reset the MIDI sink and switched UART to intelligent mode. Subsequent guest data writes were ignored until another UART command.

Move the existing four operations to SbInitialize after resource validation, before ResetAll. Explicit MPU reset, repeated attach, snapshot prepare and restore, DSP, FM and mixer code remain intact. XP selectedBodies with Git U0 for nt_sb.c gives 22 to 21 hunks, +141/-366 unchanged. The old insertion after XP line 826 disappears into the existing initialization adaptation.

The old port test expected the bug. Before the production change the revised sb_commands test failed on the unexpected MIDI reset (10/11 device cases passed). Afterward 11/11 passed. Check an incomplete note across a DSP pulse after snapshot restore, pending FE then FF, unchanged host reset count and correct message. Keep explicit MPU reset cancellation and check clean MPU state on reattachment.

## Guest experiment

Use the transaction fixture with real driver, PCM and saved overlays on the same host. Count short messages and nonzero note starts in a silent MIDI sink. Trace DSP reset writes and discarded MPU data on both variants. Sample 14 times at one-second intervals plus input delays. The totals are evidence of continuity, not timing targets or a listening test.

| Guest | Baseline messages / starts | Fixed messages / starts |
| --- | --- | --- |
| snapshot.95 | 136 / 56 | 658 / 316 |
| snapshot.me | 113 / 26 | 1213 / 379 |

Win95 after the first second: wait 200 ms, move (-62,-35), wait 200 ms, double-click Recycle Bin. Two samples later move (122,14), wait 250 ms and click Up. Mouse holds and gaps 65 ms. The resulting warning frame matched byte for byte. WinMe resumed in maximized Media Player. Send extended 5B make, 13 make/break and extended 5B break with 65 ms gaps after the first second. This exercised the same 226h pulse with the player visible, without assuming a Run dialog. Baseline discarded at least 1501 and 3201 bytes respectively. Both fixed runs saw the pulse with no discarded bytes and new notes through the final sample.

## Quality review

No extra work per sample or input byte. No performance benchmark claimed. No production decisions added or removed, no new files in production or tests, no new helper, API or state. Four production lines moved in one mirror file. Dependencies unchanged. Existing device fixture gains one counter and checks both sides of the reset contract. Focused failing and passing checks preceded one full candidate. Initialization and teardown remain device-scoped. Both MPU ports share the same handler.

First full run passed 245/246. The documentation link check could not see the untracked proposal. Added it to the index and verified governance and links. Full run-8661-5136 passed all 246 tests in the global delivery (206 unit, 20 integration, 20 checks). Technical wall time 51.31 s including build 1.849 s, rebuild 1.906 s, publish 1.317 s, tests 40.611 s. Both releases matched SHA-256 97045b6f2288c30eafa91c0ab086ebd6f5009967593cb72ee8840b6c356234ce with INIs preserved.
