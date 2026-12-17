# M9 T100 S11: BIOS default DAC width

Owner acceptance: "本s验收通过 批准收口本s 保持t开放".
S11 is accepted and closed. T100 remains open.
Implementation delivery: 3c0737cb. Closure baseline: b02e098d.
[Detailed evidence](../etc/evidence/softpc/m9-t100-s11-default-dac-width.md)
retains the bounded requirement ledger, negative controls, actual runtime
colour checks, peer sweep and artifact hashes.

## Coordinator closure audit

Reviewed the actual P1 production/test diff against the original admission,
not only its summary. The single init_vga_dac change restores six-bit width
through existing C1 port dispatch before all three BIOS default tables.
Other C1 bits, sequencer index and extension enable are preserved. No second
state owner, rendering compensation, guest selector or new ABI is introduced.
Production: one file +17/-0; tests: two files +43/-2, net+41. The mirror has
one additional patch location, +17/-0, with updated local provenance hash.

Both published architectures passed188 background and8 native tests each,
392/392 total; focused negative/positive controls and real Win31 mode switches
are recorded. Owner now accepts the result. All scoped requirements have
proof; no blocking S11 item remains. Existing Console-startup debt and the
performance Queue candidate remain outside this repair. The NTVDM64 follow-up
is a separate project's audit/handoff, not unfinished SoftPC implementation.

This P2 records acceptance and retires the active packet only. No code,
executable, user INI or guest media changes; no new build/runtime run claimed.
Documentation governance, mirror identity, whitespace and build-residue
checks verify closure. S10's newer independent delivery is preserved without
changing its acceptance state. T100 expressly remains open.

## Retained admission packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner: 在当前t任务准入新s修复这个bug. Approves the demonstrated single BIOS default-palette initialization repair and established dual build/publication/test/commit/push delivery. |
| Objective | Default BIOS DAC tables initialize matching six-bit width after an eight-bit Windows mode, restoring fullscreen DOS text brightness. |
| Non-goals | No brightness compensation, Win3.1 branch, new state owner, shared/Compat/Machine change, firmware/media/INI edit, snapshot schema change or unrelated repair. |
| Reference Baseline | 2a2bd54b; existing investigation at 8f6a95c1. |
| Candidate Proposal | [T100 proposal](M9-T100-xp-mirror-original-first-audit-proposal.md); [Probe evidence and minimal design](../etc/evidence/softpc/m9-t100-owner-decisions.md#win31-fullscreen-dos-text-dac-width-investigation); [S11 record](../etc/evidence/softpc/m9-t100-s11-default-dac-width.md). |
| Files And ABI Surface | base/video/vga_vide.c:init_vga_dac; existing VGA and Win31 runtime tests; mirror manifest and evidence. No new ABI. |
| Applicable Rules | Documentation reading set, execution/architecture/coding/document rules and source research policy; approved narrow mirror BIOS repair. |
| Verification | Before/after negative controls; all three default tables; port-owned width/mask, preserved index/enable/other C1 bits, explicit eight-bit reentry; real Win31 fullscreen palette; dual cached builds/publication and full background/native suites. |
| Expected Markers | Old code fails six-bit/default-colour assertions; final text RGB A8A8A8 and FCFCFC; eight-bit graphics remains intact. |
| Asset Needs | Own build/t100-s11 only, two-hour job/fifteen-minute no-progress budgets; hidden jobs, runtime overlays, preserve original media/configuration and concurrent work. |
| Reporting Requirements | Actual production/test and mirror diff, negative controls, full results, hashes, self-review and limitations. |
| Stop Conditions | No speculative scope expansion or unexplained test failure; inspect actual changed paths before delivery. |
| Exit Criteria | Qualified dual publication, all required tests, independent P commit/push and self-review; await owner acceptance. |
| Original Owner Request | 在当前t任务准入新s修复这个bug |
| Similar-Issue Sweep | All init_vga_dac callers and C1 width/mask writers, bootstrap and snapshot restore; retain explicit eight-bit programming. |
