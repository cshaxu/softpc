# Maintenance script migration

The frozen inventory is six PowerShell scripts and zero Python scripts at
6d142b6a. All eight public source/test trees are free of both. Retire the three
obsolete OpenNT/T14/T16 generators under scripts/ and preserve their historical
ledgers in place. Port the optional mirror audit and build cleanup to Node.js
built-ins, and port the cleanup selftest with its CTest registration. Use CMD
for the Windows Lib workflow. Keep product builds on CMD/CMake/Ninja.

| Scope | Disposition and verification |
| --- | --- |
| Three scripts/ generators | Delete; no current caller. Keep historical evidence and Git reproducibility. |
| Mirror report | Compare JSON against the former implementation or independently verified fixture; preserve raw hashes, diff modes and research-only result. |
| Cleanup and selftest | Verify exact targets, preview, residue, protected caches/configuration/Git, reparse points and multi-target preflight. |
| CTest and Windows CI | Use Node only for the root cleanup test; CI uses CMD for its unchanged CMake commands. |
| Dual delivery | Cached x86/x64 builds and full background/native suites, PE/timestamps, protected-input and Git audit. |

Completion requires a disposition for every row, green local verification,
fresh dual publications, a pushed delivery, and a clean worktree. Keep T100 open.

## Mirror and cleanup verification

The new report ran against both working trees at the pinned XP SP1 revision.
It found 472 retained files, 254 byte-identical counterparts, no missing
counterparts and 525 original-only files. All local/original SHA-256 pairs
match independent reads; normalizing checked-out CRLF to Git LF for text also
matches the tracked manifest. The legacy report from 6d142b6a was compared
from disposable scratch. Every report field agrees except four deletion
counts, in both diff modes. The old header filter skipped real hunk-body
lines starting with two minus signs. The new parser counts those 18 lines
inside hunks, confirmed directly from Git output. An isolated fixture checks
trailing whitespaces, a plus-prefixed source line, a missing counterpart,
an unselected file and explicit failure on differing binary bytes.

The cleanup selftest invokes the production implementation in an isolated
temporary repository layout. It proves preview is non-mutating, exact names
and quiescence are required, a protected INI and embedded Git data are
refused, a junction is not traversed, and a bad second target leaves the
first intact. It also checks junctions at the cache and build roots and
successful exact deletion. Node checks the Windows reparse attribute through
CMD directory filtering before descent, including entries that a generic
symbolic-link predicate could miss. The caller still owns quiescence.

## Td S25 P1 delivery

The cached CMD/CMake/Ninja/ccache builds refreshed and verified both embedded
timestamps with no compiler warnings or errors. SoftPC passed 188 background
and eight native tests on each architecture, 392/392 first pass. The final
cleanup path check was subsequently qualified by rerunning the affected
CTest gate on both widths, 1/1 each.

| Suite | x86 | x64 |
| --- | --- | --- |
| Background | 188/188 in 130.89s | 188/188 in 198.47s |
| Desktop and audio | 8/8 in 24.94s | 8/8 in 23.63s |

Final binaries, independently checked as PE 014Ch and 8664h:

- softpc32.exe: Dec  5 2026 23:39:35, SHA-256 `1f06f7457fba6c8a0c3c1e072637d9a9d5c21536bf56fedb65732f6ac0b53583`.
- softpc64.exe: Dec  5 2026 23:39:37, SHA-256 `3c5fa2ae5a186d27db382d769ad67819877a1f615582bd2b047809f055e8334d`.

Actual-diff review verified the six retired files, the three Node replacements
and their CTest, CMD CI and execution-rule consumers. No shared tree, production
source, mirror, historical ledger, INI, media or snapshot change. The remaining
`python3` token in a CMake verifier is a pattern for detecting prohibited
generators. The Windows workflow selects CMD for its run steps. This local
qualification does not claim a hosted Actions result.

No dependency or product behavior changed in the compiled code. Node is
required by the maintenance commands and root cleanup gate. The cleanup tool
uses the actual directory entry name for preflight and apply, and rejects
ambiguous case variants. The release build, shared standalone tests and
public packages retain their existing interpreter dependencies.

The completed jobs were joined before the exact task directory was previewed
and removed with the new tool. Only reusable caches remain under build.
T100 remains open. Td S25 awaits owner acceptance.

## Suspended acceptance packet

M9 Td S25 maintenance script migration is verified and awaiting owner acceptance.
T100 remains open with S1-S7 closed and S8 unadmitted. Open task awaiting owner: T100.
[Delivery and evidence](../proposals/m9-maintenance-script-migration.md#td-s25-p1-delivery).

## M9 Td S25 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Governance |
| Admission And Approval | Owner approved script retirement, Node.js migration, CMD CI and full dual qualification. |
| Objective | Eliminate maintained PowerShell scripts and the Windows CI shell dependency. |
| Non-goals | Preserve historic ledgers, shared eight trees, App, mirror, INI, media and snapshots. No T100 closure. |
| Reference Baseline | SoftPC 6d142b6a. |
| Candidate Proposal | [Maintenance scripts](../proposals/m9-maintenance-script-migration.md). |
| Files And ABI Surface | Six PowerShell scripts, three Node scripts, root CTest, Windows Lib workflow and active governance references. No product ABI change. |
| Applicable Rules | Execution, documentation, architecture and coding rules. |
| Verification | Cleanup safety and mirror-report comparison, dual cached build/publication, complete background/native regression, byte and diff audit. |
| Expected Markers | No tracked PowerShell/Python scripts or live invocations, full test passes, two fresh EXEs, historical ledger bytes preserved. |
| Asset Needs | Existing test assets and dual EXE publication. Own build/td-s25 and disposable cleanup test fixtures. Two-hour job, fifteen-minute progress budget, 1 GiB scratch. |
| Reporting Requirements | Account for each script, test/EXE evidence, CI qualification status and final Git state. |
| Stop Conditions | Stop on unsafe cleanup, foreign work conflicts, missing required test environment or failed qualification. |
| Exit Criteria | Verified, reviewed, committed and pushed with task scratch removed. Await owner acceptance. |
| Original Owner Request | 批准，准入一个 Td 按这个方案实施。删掉三个历史脚本，保留历史账本，镜像审计和清理工具连同自测迁到 JavaScript，Windows CI 改用 cmd。保持 T100 开放，验证双架构构建发布、全量测试和清理安全门禁，提交推送后等我验收。 |
| Similar-Issue Sweep | Search the tracked and working repository including the eight public trees for script files, shell launch sites and historical references. |
