# Project Status

## Current Work

M9 T105 S4 production mirror convergence.

## M9 T105 S4 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved all six steps and continuous execution. |
| Objective | Clip text repaints to the final visible column and row. |
| Non-goals | No alternate paths, peer writes, unsupported build changes or guest media edits. |
| Reference Baseline | fb407d8e, XP SP1 a2f6d7c93 and peer f031dc7d47. |
| Candidate Proposal | [Production mirror](../proposals/m9-production-mirror.md) |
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

## Current Technical Baseline

T104 closed at 5482705d. S3 effective XP baseline 628 sites and 3923 lines.

## Recent M9 Closures

| Task | Closure |
| --- | --- |
| T104 | [Completion audit](../history/M9-T104-completion-audit.md) |
| T103 | [Completion audit](../history/M9-T103-completion-audit.md) through S4 P7 at 39dd22cd. |
| T102 | [Completion audit](../history/M9-T102-completion-audit.md) through S4 P155 at d4a32426. |
| T101 | [Completion audit](../history/M9-T101-completion-audit.md) through S16 at a4783b2b. |
| T100 | [Completion audit](../history/M9-T100-completion-audit.md) through P58 at 9c90597b. |

## Recent Governance

- [Td S28](../history/M9-Td-S28-production.md) accepted and closed.

- [Td S26 records review](../history/M9-Td-S26-record-reconciliation.md) is closed.
- [Td S25 maintenance script migration](../history/M9-Td-S25-maintenance-script-migration.md) is accepted and closed.
- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.
- [Td S23 timestamp governance](../history/M9-Td-S23-build-timestamp.md) is closed.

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
