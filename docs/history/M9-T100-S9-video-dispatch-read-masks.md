# T100 S9 video fixes closure

Owner accepts and closes S9 on 2026-12-06. T100 remains open; S10 is the next
unused S and is not admitted. Td S25's pending acceptance is unchanged.

## Acceptance and completion audit

Accepted delivery: 18514f29fe3b8f798cc26590447117c0961e192f.
The owner reports a real SoftPC Win95 installation comparison: the old program
showed the discussed abnormally wide input caret; the new program fixes it.
This is owner-observed guest evidence, not a newly automated installation test.
The owner did not specify an EXE architecture or the old build hash. Do not
extend this visual acceptance into an isolated proof for every read-mask repair.

All three admitted groups are complete: mask/rotation write dispatch, CHAIN2
mode1 mask production and plane selection, and CHAIN4 mode1 mask width. Expanded
coverage also proved and corrected CHAIN4 DWORD byte packing. Same-fixture
x86/x64 negative controls failed before repair and passed afterward; full
qualification ultimately passed 188 background plus eight native tests per
architecture, 392 total. The initial x86 documentation-gate failure was corrected
and retested; no runtime failure is omitted. [P1 evidence](M9-T100-xp-mirror-original-first-audit-proposal.md#s9-p1-implementation-and-evidence)
retains the counts, published EXE hashes, similar-issue sweep and limits.

Coordinator review rechecked the actual P1 source/test diff, task scope and
published evidence. Six mirror files retain the existing selectors, generated
rules, GDP ownership and register producers. No new public API, Compat path,
polling, guest modification or snapshot format change. Production +47/-45
(net +2); tests +100/-8 (net +92); added XP-relative difference +11/-9.
The eight public trees are unchanged. No blocking S9 issue remains.

This P2 changes documentation only, records manual acceptance and retires the
active packet. It does not rebuild EXEs or claim another runtime test run.
Documentation governance, whitespace and build-residue checks pass.
The prior scratch is already removed; only reusable caches remain. Existing
package-Console TODO and performance Queue candidate remain outside S9.

## Retained admission packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner admits actual-path verification and minimal repairs of the three video groups. |
| Objective | Prove and repair stale write dispatch and CHAIN2/CHAIN4 mode1 mask errors in SoftPC. |
| Non-goals | No blind patch import, new path, guest modification, shared package or snapshot change. |
| Reference Baseline | SoftPC 1d6b7388; NTVDM64 b4618e921 read-only comparison. |
| Candidate Proposal | [S9 investigation](M9-T100-xp-mirror-original-first-audit-proposal.md#s9-video-dispatch-and-read-mask-verification). |
| Files And ABI Surface | Six EGA/VGA and generated-reader mirrors, existing VGA fixtures; mirror manifest/evidence. No GDP or shared-package change. |
| Applicable Rules | Execution, architecture, coding, documentation and source research policy. |
| Verification | Same real register/SAS fixture before and after; x86/x64 cached EXE publication, full background and native tests. |
| Expected Markers | Independent expected bytes fail before each confirmed fix and pass after; no skipped failures. |
| Asset Needs | Existing immutable assets only; preserve INI/media/snapshot. |
| Reporting Requirements | Actual production/test and XP mirror delta, negative controls, runtime limits and self-review. |
| Stop Conditions | Investigate unsupported assumptions; no speculative fixes or new policy. |
| Exit Criteria | Qualified dual publication, full tests, reviewed commit/push and clean workspace; await acceptance. |
| Original Owner Request | 准入一个新S，把这三组问题在SoftPC实际路径中验证清楚，确认有错再做极简统一修复，不直接照搬补丁。老规矩，编译双EXE、发布、全量测试、提交推送、自审后等我验收。 |
| Similar-Issue Sweep | Other write-selector transitions and mode1 byte/word/dword/copy mask consumers. |

Evidence: [S9 P1](M9-T100-xp-mirror-original-first-audit-proposal.md#s9-p1-implementation-and-evidence).
Dual cached publication and 392 final test passes completed; S9 remains open for acceptance.
Scratch build/t100-s9 is retired after promoting evidence; reusable caches remain.

