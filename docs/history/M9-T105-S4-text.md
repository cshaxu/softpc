# T105 S4 accepted at 5645507f

## M9 T105 S4 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved all six steps and continuous execution. |
| Objective | Clip text repaints to the final visible column and row. |
| Non-goals | No alternate paths, peer writes, unsupported build changes or guest media edits. |
| Reference Baseline | fb407d8e, XP SP1 a2f6d7c93 and peer f031dc7d47. |
| Candidate Proposal | [Production mirror](M9-T105-production-mirror-proposal.md) |
| Files And ABI Surface | nt_cga.c, reviewed digest and VGA unit. Preserve runtime stride. |
| Applicable Rules | Execution, coding, architecture, documentation, source layout and UI. |
| Verification | Verify 40/80/100/132 columns, two pitches, both edges and fully outside requests. Full cached x86 build twice, stale control, units, checks, integrations and both publications. |
| Expected Markers | Stable production behavior on SPC386 and SPC486, traceable U0 counts. |
| Asset Needs | Executor owns build/t105-s4 logs, exit status and probes, 2 GiB, one hour per job, 15 minutes idle. |
| Reporting Requirements | XP sites and lines, peer differences, non-mirror size, complexity and test results. |
| Stop Conditions | Stop on an unintended cell write. |
| Exit Criteria | Review actual diff, verify large delivery, commit and push. |
| Original Owner Request | 全部采纳。 好 就按你的建议来 自行设定目标持续执行 |
| Similar-Issue Sweep | Check both profiles, indirect consumers, test-only assumptions and analogous registrations. |

Previous step [review](../history/M9-T105-S3-bulk.md).

## Delivery

S4 P1. The old comparisons failed vga_frame_smoke at line 404.
Both CPU profiles pass 72 rectangles each (four column counts, two
strides, nine cases). ScreenX and ScreenY now reject only coordinates
outside the surface. No other such comparison found in App-SoftPC.
Mirror +2/-2, no new decisions or non-mirror production lines, unit
+19/-13. XP effective 630 sites / 3927 lines (+2 / +4), raw 636 / 4894.
Repeated cached x86 build and stale control, 185 units, 17 checks and
15 integrations passed. Reviewed source and digest against S3.
Both publications match SHA-256
a7c61020f115f9ef1d985efaf5cc92b24b26771ef87599a1a3fa1d9269cc492d.
