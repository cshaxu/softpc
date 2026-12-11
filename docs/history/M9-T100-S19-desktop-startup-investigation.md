# M9 T100 S19 Retained Desktop Startup Investigation

S19 is not closed and no repair or acceptance is claimed. On 2026-12-11 the
owner admits the separate measured C-VID optimization as S20 in the main
worktree. Preserve this earlier admission and the independent investigation
files; do not fold its unfinished findings into S20.

## Retained S19 admission (not the active packet)

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepts S18 and admits S19 desktop-startup debugging. |
| Objective | Reproduce and distinguish guest execution stall, input failure and native worker blockage; identify cause and minimal repair. |
| Non-goals | No original guest/config/media mutation, Computer Use, speculative PIT redesign, optimization expansion or unapproved mirror diff growth. Owner additionally authorizes a disposable disk-copy experiment disabling the guest floppy driver; no guest binary patching. |
| Reference Baseline | 7d02b783bd3306befff669bcee09657d9c3e5fed; supplied x64 EXE hash equals published release. |
| Candidate Proposal | [Desktop startup hang](../proposals/m9-desktop-startup-hang.md). |
| Files And ABI Surface | Read actual Machine/Compat/guest execution paths; task-local native probes only until a failing path is established. |
| Applicable Rules | Execution, architecture, coding, documentation and source/research policy. |
| Verification | Reproduce on supplied media through disposable overlay; inspect execution/input/thread state; compare prior release where applicable. Qualify any admitted fix with focused and dual full regression. |
| Expected Markers | Exact configuration and build identity, reproducible symptom, observed state and causal evidence separated from hypotheses. |
| Asset Needs | Own build/t100-s19, two-hour job and fifteen-minute no-progress budget; preserve independent win98-side-investigation and all original media. |
| Reporting Requirements | Root cause evidence, minimal diff, verified versus unverified boundaries and diagnostic process cleanup. |
| Stop Conditions | No new mirror behavior patch without approval; do not reuse unverified prior probe addresses or leave idle VMs holding media. |
| Exit Criteria | Report confirmed cause and minimal proposal; any fix requires normal qualification/publication/commit/push and owner acceptance. |
| Original Owner Request | "验收通过，收口S18。接下来准入S19，debug一下，o:\assets\softpc-win95\softpc64.exe -> start 后，进入桌面死机的故障" |
| Similar-Issue Sweep | Trace lifecycle observer, timer/interrupt progress and host input/display ownership only as evidence warrants. |
