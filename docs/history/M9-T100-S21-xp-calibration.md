# M9 T100 S21 Retained XP Calibration Work

S21 remains unclosed. Preserve its admitted implementation scope and research;
The S20 completion supplement does not change calibration or claim acceptance of S21.

## Retained S21 admission (not the active packet)

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner: "好，准入S21，调研如何恢复我们softpc的xp校准". Extended by owner goal: "调研设计和实现 恢复 XP SoftPC 原有校准". |
| Objective | Establish whether the existing XP quick_ev calibration can be correctly wired to current CCPU and lifecycle with minimal mirror differences. |
| Non-goals | No fixed-ratio delivery, NTVDM queue import, second timer/queue, new thread, Computer Use, original media mutation or floppy-driver re-enablement. |
| Reference Baseline | 27146290; S19 diagnostic timing results precede the independent S20 C-VID optimization and must not be relabelled as current-baseline measurements. |
| Candidate Proposal | [XP quick-event calibration research](M9-T100-S21-xp-quick-event-calibration-proposal.md). |
| Files And ABI Surface | Existing quick_ev.c algorithm, CCPU calibration counter, Compat clock/lifecycle and necessary queue snapshot representation; no shared-component redesign. |
| Applicable Rules | Execution, architecture, coding, documentation and source/research policy; fixed XP comparison only, NTVDM64 read-only reference. |
| Verification | Frozen ledger covering counter units, actual compiled paths, initialization, lifecycle, arithmetic, queue semantics and controlled x86/x64 experiments; driver-disabled paired Win98 replay where needed. |
| Expected Markers | Source evidence versus runtime proof distinguished; exact proposed XP-relative diff, no unsupported claim that calibration alone guarantees stability. |
| Asset Needs | Own build/t100-s21; two-hour job and fifteen-minute no-progress budget, 2 GiB new scratch. Preserve S19 paired checkpoints in build/t100-s19 as research inputs and independent investigations. |
| Reporting Requirements | Feasible minimal design, retained original algorithm, necessary adaptations, mirror/non-mirror/test diff estimates, experiment results and limitations. |
| Stop Conditions | Do not copy another queue, weaken snapshot/CPU safety checks or expand into unrelated PIT/floppy behavior; qualify before publication. |
| Exit Criteria | Verified implementation, dual EXE publication, full regression, diff review, commit/push and owner acceptance. No automatic S19/T100 closure. |
| Original Owner Request | "好，准入S21，调研如何恢复我们softpc的xp校准" |
| Similar-Issue Sweep | Enumerate quick-event conversion and calibration consumers, reset/pause/resume/state-read/restore/HLT boundaries and all supported CPU/build variants. |

Prior admissions remain in [S19](../history/M9-T100-S19-desktop-startup-investigation.md)
and [S20](../history/M9-T100-S20-cvid-local-storage.md); S19 remains unclosed; S20 is owner-accepted and closed.
