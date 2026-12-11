# M9 T100 S21 Retained XP Calibration Work

S21 remains unclosed. Preserve its admitted scope and research;
S22 does not change calibration or claim acceptance of S21.

## Retained S21 admission (not the active packet)

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner: "好，准入S21，调研如何恢复我们softpc的xp校准". Research and task-local experiments only. |
| Objective | Establish whether the existing XP quick_ev calibration can be correctly wired to current CCPU and lifecycle with minimal mirror differences. |
| Non-goals | No formal production patch, fixed-ratio delivery, NTVDM queue import, second timer/queue, new thread, Computer Use, original media mutation or floppy-driver re-enablement. |
| Reference Baseline | 27146290; S19 diagnostic timing results precede the independent S20 C-VID optimization and must not be relabelled as current-baseline measurements. |
| Candidate Proposal | [XP quick-event calibration research](../proposals/m9-xp-quick-event-calibration.md). |
| Files And ABI Surface | Read quick_ev.c, CCPU heartbeat and host callbacks, Compat clock and Machine lifecycle/snapshot consumers; formal interface changes require a reviewed proposal. |
| Applicable Rules | Execution, architecture, coding, documentation and source/research policy; fixed XP comparison only, NTVDM64 read-only reference. |
| Verification | Frozen ledger covering counter units, actual compiled paths, initialization, lifecycle, arithmetic, queue semantics and controlled x86/x64 experiments; driver-disabled paired Win98 replay where needed. |
| Expected Markers | Source evidence versus runtime proof distinguished; exact proposed XP-relative diff, no unsupported claim that calibration alone guarantees stability. |
| Asset Needs | Own build/t100-s21; two-hour job and fifteen-minute no-progress budget, 2 GiB new scratch. Preserve S19 paired checkpoints in build/t100-s19 as research inputs and independent investigations. |
| Reporting Requirements | Feasible minimal design, retained original algorithm, necessary adaptations, mirror/non-mirror/test diff estimates, experiment results and limitations. |
| Stop Conditions | Do not modify production timing or publish experimental EXEs without approval; do not copy another queue or weaken snapshot/CPU safety checks. |
| Exit Criteria | Deliver an executable research/design proposal with evidence and bounded diff; owner decides implementation. No automatic S19/S20/T100 closure. |
| Original Owner Request | "好，准入S21，调研如何恢复我们softpc的xp校准" |
| Similar-Issue Sweep | Enumerate quick-event conversion and calibration consumers, reset/pause/resume/state-read/restore/HLT boundaries and all supported CPU/build variants. |

Prior admissions remain in [S19](../history/M9-T100-S19-desktop-startup-investigation.md)
and [S20](../history/M9-T100-S20-cvid-local-storage.md); S19 remains unclosed; S20 is owner-accepted and closed.
