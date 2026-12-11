# XP mirror original-first audit method

CURRENT owns admission and status. The owner approved this method on 2026-11-12
and activated S1, with existing #error exclusions skipped without new accounting.

## Original owner request

> 准入一个新T任务，对softpc.new镜像代码做diff审计，仿照隔壁ntvdm64项目正在进行的审计办法，找出每一处diff，做无罪推定，非语义diff直接恢复，语义diff在无法证明必要的情况下也恢复，有证据的话才列入清单，供我人工审批保留还是恢复原样。具体执行规范你先找出来给我，我确认后方可开始。审计和修复以dir /a/b/s文件顺序进行.

Owner supplement: 如果镜像文件清理后不需要被接入，请整体删除该文件。
Each file review therefore verifies remaining production, declaration and
resource consumers. Delete files made unnecessary by cleanup together with
obsolete build/test/manifest wiring. Preserve their frozen order and deletion
disposition; do not silently shrink the audit universe. Do not remove an
independently needed guest/resource asset merely because it is not compiled.

Owner supplement: 如果文件和已有compat的功能重复，则保留镜像文件的实现清理掉compat。
Original implementation takes precedence over duplicate Compat behavior.
Before deleting a mirror file, check whether restoring its original wiring
can replace a Compat implementation. Restore and use the mirror path, remove
the duplicate Compat implementation and obsolete callers/tests, and verify
the resulting single path. Existing Compat consumers do not prove a mirror
deviation necessary. Genuine native host/ABI adaptation remains at its proper
boundary; do not mistake required native bindings for duplicate device logic.

Owner clarification: 类似情况相同规则处理，不得擅自增加 diff 点位或行数。
Final owner instruction: 不要停下来等我批准，类似情况不得发生，一概禁止。
Within this audit, increases in XP-relative diff points or added/deleted diff
lines are prohibited, including removal of unused files/includes/declarations.
Do not seek an exception or stop for approval of an increasing candidate.
Abandon that candidate, preserve the original file and wiring, and continue
ordered auditing. Net source reduction does not justify more mirror differences.
Report point count and line delta separately. This supersedes the earlier
increase-approval clause and broad whole-file retirement interpretation.
The owner rejected bswap.h retirement on this basis; its original file and
include remain. Evidence-backed existing residuals still follow the owner's
original keep-or-restore decision process; this does not authorize new diffs.

## Owner clarification: diff ranges versus differences

Owner confirms: 尽力恢复；diff 区块数不能准确反映实际情况。
A contiguous diff range is not an independent semantic difference point.
Restoring an original line can split one existing range into two without
introducing any new difference. Report ranges transparently, but do not retain
unnecessary adaptations merely to prevent this fragmentation. Prefer exact
original restoration; verify changed locations and added/deleted diff lines.
The prohibition on new unjustified mirror differences remains in force.
Repeated generated lines can also change heuristic alignment and displayed
line totals. When a fixed original correspondence is provable, report that
anchored count alongside heuristic output; do not claim alignment artifacts
as restored code.

## Original-defect decision ownership

Owner correction: original-code defects discovered during this mirror audit
belong to its pending diff-point decisions, not TODO or a separate queued repair.
Record the original behavior, actual consumers, evidence and limits, and the
proposed difference requiring a decision. An unchanged original defect is not
an existing local patch or approved new diff. Preserve the no-increase rule;
record the decision without implementing a new patch or stopping ordered work.

## Method sources

Read on 2026-11-12 in the read-only NTVDM64 comparison tree:

- docs/rules/EXECUTION.md, Original-first mirror diff audit: consolidated
  17-rule policy and file-level reporting clarifications.
- docs/rules/CODING.md, Mirror difference register migration.
- artifacts/mvdm-audit/t483-remaining-reaudit/README.md: burden of proof,
  strict decision admission and complete-file delivery cadence.

These are method references, not SoftPC source or build dependencies. No
NTVDM64 patch is admitted for import. Neighbor worktree rules may be newer
than its committed revision; no immutable neighbor revision is claimed.

## Approved execution contract

Owner later authorizes temporary deferral of desktop-dependent verification:
"允许你暂时跳过需要这个桌面验证的。等到我回到桌面环境再告诉你。你可以继续去做其他的。"
Continue ordered audit, builds, publication and P delivery with explicit pending
online tests. Preserve failed results; do not turn deferral into a pass, remove
tests or claim full native acceptance. Resume these checks when the owner
reports desktop availability. Other evidence and delivery obligations remain.

Owner further clarifies after reconnecting: later batches that do not affect
native desktop, audio or package paths may omit those tests until final
acceptance. Select tests by the actual changed path, not merely because a
production file changed. Required cached builds/publication, focused proofs
and background regression remain; final native acceptance is not waived.

1. Freeze the SoftPC starting commit and local file hashes; use the already
   pinned XP SP1 a2f6d7c93aa4f11efc51147566d5961c59a8ef89 counterparts and
   provenance manifest. Do not consult OpenNT source or substitute another
   upstream because its diff is smaller. Missing provenance is unfinished
   investigation, never permission to invent an original.
2. Capture the literal cmd directory listing from the mirror root using
   `dir /a /b /s`. Preserve its returned order without adding `/o:n` or
   re-sorting. Record directory entries separately; the file subsequence is
   the audit order. Account for non-source assets without altering guest or
   firmware. Within a file process differences in ascending current location,
   retaining original ranges and anchors for deletions. Read dependencies as
   needed without claiming later files audited.
3. Establish a finite file/point ledger from the actual frozen tree, not the
   historical patch register alone. Enumerate identical files too. Reconcile
   every in-scope diff hunk with an audit point; existing #error exclusions
   are skipped without new records, IDs, counts or approval items;
   insert discoveries at their proper position and explain ledger revisions.
4. Preserve established excluded-branch #error and required #line scaffolding;
   skip existing exclusions without new bookkeeping and do not reopen removed
   bodies. Outside that scope audit every difference, including historical accepted fixes,
   comments, declarations, omitted selected content and ABI adaptations.
5. Presume original code valid. Historical approvals, comments, hypothetical
   risk, current adapter dependencies and passing modified-code tests alone
   do not establish necessity. Inspect the real supported build/caller path
   and the coherent original restoration, not an artificially broken partial
   restoration.
6. Restore purely nonsemantic differences exactly to XP, including original
   syntax and formatting; do not substitute an equivalent rewrite. First
   check macro continuation, preprocessing tokens, line mapping and notices.
   Retain SoftPC's required mirror line-ending policy and classify any
   unavoidable format-policy difference explicitly rather than hiding it.
7. For semantic differences, investigate the bounded real context. Restore
   exact original code when no concrete necessity is established, and verify
   the restoration. Unknowns remain unfinished investigation, not approved
   retention or a request for the owner to solve the investigation.
8. Concrete source/ABI proof or observed build/link/runtime failure must
   demonstrate that coherent restoration breaks an actually supported
   contract before a residual difference enters the owner's decision list.
   State evidence type and limits; no claim of runtime reproduction from
   source reasoning. The owner chooses retention or original restoration.
9. Approved adoption of the neighbor's minimization rule: implement proven
   reductions in necessary differences, without new helpers/second paths or
   moving equal complexity outside the mirror. Residual differences still
   require owner approval; increases in original-relative diff points or lines
   are prohibited, not candidates for a new approval request. Existing out-of-mirror caller edits must
   be disclosed and limited to necessary coherent restoration, not redesign.
10. Complete all current-file investigations and reducible edits before a
    substantive batch delivery. Qualified owner decisions may remain pending
    while ordered auditing continues, but are not closed repairs. Coupled
    edits do not complete another file's audit. No fixed ten-file threshold
    is proposed: the neighbor's latest rule explicitly replaces numeric
    batches with complete-file, impact-based delivery.
11. Formatting/reference-only changes may accumulate. A complete file with
    substantive restoration/minimization triggers cached x86/x64 build,
    coherent dual-EXE publication, applicable focused and full regression,
    then commit/push. Do not treat an old candidate's test as final-source
    evidence. Test omission requires demonstrated artifact equivalence under
    the owner's existing equivalence exception, accounting for mandatory
    timestamp/version changes, not merely a claim of equivalent source.
12. Follow SoftPC background execution, fresh build-timestamp, cache and
    scratch-cleanup rules. No foreground timeout termination, new guest
    builds, configuration edits, or sibling-repository mutations.
13. Before/after each diff-bearing file report position, path, point IDs,
    exact XP-relative added/deleted scope, disposition, verification and
    delivery. Per point record initial analysis and independent counter-review
    separately under the single-person dual-role process.
14. Report source additions/deletions separately from XP-relative diff
    additions/deletions and their delta. Reduced source length is not reduced
    mirror diff. Do not create counts or ledger entries for existing #error exclusions.
15. Keep distinct counts for identical files, sequentially audited files,
    restored-and-delivered points, local pending verification, approved
    retention, qualified pending decisions, unfinished investigation and
    unreviewed points. Do not declare T closure with unresolved decisions or
    investigation. Reconcile the existing mirror register as restorations
    land; do not delete history or create conflicting retention authorities.

## Decision record and convergence

Each evidence-backed decision contains file and original/current ranges,
exact original/local difference, real supported compilation and caller chain,
the concrete failure of coherent original restoration, before/after proof,
minimal residual option, XP-relative size, owner choice and delivery identity.

Completion requires every frozen file and every non-excluded difference to
have a reconciled disposition, every retained difference to have owner approval,
every restoration to have final-source verification/delivery, and no unresolved
investigation. The ordered file ledger is frozen after method approval. The
existing 472-file manifest is a baseline reference, not fresh coverage evidence.

## Initial stages

- Method confirmation: read-only comparison and this proposal; no code changes.
- After approval: freeze ordered ledger, then process complete files in order
  through admitted implementation subtasks and P deliveries.
- Final task audit: reconcile every point, owner decision, artifact and test;
  wait for task closure approval. Performance work remains in Queue.

## Planning verification

Owner approved execution with the no-exclusion-bookkeeping correction.
[Task evidence](../etc/evidence/softpc/m9-t100-progress.md) records actual
ordered progress; no historical exclusion ledger is duplicated.

No mirror code, guest assets or binaries were changed or exercised by this
planning record. Documentation checks do not establish restoration safety.

## S2 owner-admitted candidate review

The owner closes S1 and admits S2: "好 加上测试一共发现9个问题待修复 是吧
收口s1 准入s2 我们来过一下". The actual preceding list contains eight items:
seven mirror candidates and one shared-fixture timing issue. Do not invent a
ninth issue or split the timing observations merely to match that estimate.
CURRENT owns activation. This admission authorizes review/design, not blanket
implementation of the proposed new patches or changes to the mirror policy.

| Item | Observed problem | Review outcome required |
| --- | --- | --- |
| D005 | Active PIT backlog reaches zero event delay and stack overflow in the controlled real Machine/PIT probe. | Recheck the two-line candidate's ordering and timing semantics; propose permanent boundary regression and actual diff. |
| D006 | Mode-2 byte write checks bit8 while writing plane2; mask4/value4 yields 00 instead of ff. | Recheck bit4 correction and neighboring masks/paths; give minimal diff and regression scope. |
| L001 | PIC snapshot omits the private ICW sequence phase; restored remaining writes become mask operations. | Specify same-owner archive/schema change and validation, without replay or another state machine. |
| D001 | Generated GenericByteFill loses caller locals across nested GenericByteWrite and crashes. | Establish real consumers and minimal caller-local preservation; do not activate a batch path without need. |
| D002 | Generated DWORD's second WORD goes to +8 rather than +2. | Verify related entries and multi-DWORD fill ordering before prescribing the offset change. |
| D003 | Two overlapping WORD fills produce ten bytes instead of four complete DWORDs. | Establish minimal original-path fill repair separately from D002 and disclose consumer reachability. |
| D004 | Production-wired CHAIN4 mode-2 WORD/DWORD results disagree with the fixture. | Determine actual hardware semantics first; disposition may be test correction rather than production repair. |
| TEST01 | Shared verifier-negative and Types-layout tests time out in aggregate but pass alone within unchanged budgets. | Establish scheduling/startup cost with evidence; preserve negative checks, no blanket timeout increase. |

TEST01 is transferred from TODO into this active review. Its historical evidence
is [P37](../etc/evidence/softpc/m9-t100-progress.md#p37-final-qualification-and-actual-change-review)
and [P48](../etc/evidence/softpc/m9-t100-progress.md#p48-final-qualification-and-actual-change-review):
verifier-negative x86/x64 60.09/60.16 seconds time out, isolated 22.67/19.20
seconds pass; x64 Types reaches 180 seconds then passes alone in 58.65 seconds,
and x86 aggregate passes in 174.99 seconds. No established scheduling root cause.

For each of these eight review units, record actual path, reproducible failure
or unsupported inference, smallest coherent correction, source/XP diff estimate,
regression and remaining uncertainty. Finite completion means every item has a
review disposition; no unproved defect is called fixed and no proposed patch
is silently implemented. Inactive native MIDI observations remain with their
existing S1 decisions, not silently added as a ninth active candidate.

Owner subsequently authorizes D005 and D006 implementation with minimal permanent
regressions and full cached dual-width qualification as S2 P2. The bounded
[repair evidence](../etc/evidence/softpc/m9-t100-s2-repairs.md) records their
actual changes and verification; the other six items remain review-only.

Owner review after P2 declines L001 and D001-D003 repairs for this round.
L001 has a narrow partial-initialization snapshot trigger without a reported
user incident; D001-D003 have no established current guest bulk-entry consumer.
Retain their evidence without patching, activating entries or changing snapshots.
The later owner-approved S4 P53 supersedes only the L001 deferral; see the
[PIC/PPI implementation record](../etc/evidence/softpc/m9-t100-owner-decisions.md#s4-p53-pic-phase-and-ppi-snapshot-correction).
Owner requests D004 hardware semantics and actual production-path investigation
before deciding whether to repair; this does not authorize a production patch.

D004 now has [fresh hardware and dual-width evidence](../etc/evidence/softpc/m9-t100-s2-d004.md):
the scalar BYTE path shares the WORD defect, and actual CCPU DWORD writes
inherit it. A twelve-line replacement candidate passes the bounded matrices
in isolated objects; no production repair is yet authorized or applied.

Owner approves D004 implementation after reviewing the twelve-line candidate.
P4 delivers those scalar stores and permanent regression; all other stated
dispositions and TEST01 pending investigation remain unchanged.

### TEST01 investigation scope

Owner says "好 下一个" after P4, then approves "批准调研". This is a
read-only investigation of test scheduling and fixture cost, not permission
to change production code, timeout budgets or test coverage. Its finite scope
is `emulator.verifier-negative` and `lib.types-layout-selftest`; inspect the
two X86 verifier-negative scripts only for the same process-launch pattern.
Measure the unchanged scripts in isolation and the unchanged x86/x64
eight-job background suites. Separate host-load inference from measured
elapsed time and preserve setup failures. No native desktop run or EXE rebuild
is required for this investigation because no runtime code changes.

### TEST01 measured findings and proposed disposition

Investigation baseline: `403ee272`, November 14, 2026. Unchanged registered
eight-job background suites pass 188/188 on each architecture, without retries:
x86 158.71 seconds, x64 157.65 seconds. No historical timeout reproduces in
this run; this is 376 background tests, not a fresh 392-test desktop qualification.

| Fixture | Isolated script | Aggregate x86 | Aggregate x64 | Child checks |
| --- | ---: | ---: | ---: | ---: |
| Emulator verifier-negative | 20.557 s | 54.64 s | 52.77 s | 103 |
| Types layout selftest | 71.255 s | 106.63 s | 106.22 s | 321 |

Isolated timings use the original scripts with parent-only CMake JSON tracing
and task-owned fixture directories. Trace intervals around `execute_process`
total 20.212/70.470 seconds respectively, roughly 99% of their script duration.
These intervals include process startup and verifier execution, not CPU time.
A separate 100-launch empty `cmake -P` control takes 18.246 seconds: startup
alone is a substantial cost. The Types direct-edge matrix accounts for 200
checks (ten by ten owner/dependency combinations, include and link separately).
Both fixtures use script mode, not compiler invocation or CMake configuration.
Fatal-error rejection is deliberately isolated in child processes; replacing
it with an in-process error protocol would change the checker design.

Emulator has no fixture lock. Types' process-scoped file lock has a measured
sub-millisecond wait in the corrected run. Its registered x86/x64 work paths
are distinct. No shared-lock deadlock is demonstrated. Aggregate runtime
amplification is measured; the precise OS contribution (CPU scheduling, file
scanning, security software or other builds) is not isolated. An unrelated
repository's CMake process was present and was not modified or stopped.

Setup failures are not product failures: the first hidden launcher produced
no test execution evidence; the confirmed replacement completed. The first
Types trace attempt passed Windows backslashes into its generated include and
stopped after 34 checks with an invalid escape. Using forward-slash roots,
as registered CTest already does, completes all 321 checks. The failed setup
is excluded from the timing comparison. A later inline trace-summary command
had a shell quoting error; the file-based analyzer produced the figures above.

Recommended minimal implementation, pending owner approval:

```cmake
# test/emulator/CMakeLists.txt: extend the existing property assignment
set_tests_properties(emulator.verifier-negative PROPERTIES TIMEOUT 60 RUN_SERIAL TRUE)
# test/lib/CMakeLists.txt: extend the existing property assignment
set_tests_properties(lib.types-layout-selftest PROPERTIES TIMEOUT 180 RUN_SERIAL TRUE)
```

Expected code/config diff: two replaced lines (+2/-2), plus two manifest hash
updates and documentation. No source, test case, budget or EXE change. CTest's
documented RUN_SERIAL property excludes every other test in the same invocation;
a shared RESOURCE_LOCK on just these two would still permit unrelated expensive
checks alongside them. All other tests remain parallel. This does not control
another CTest invocation or external machine load and is not a guarantee under
arbitrary host contention. Actual aggregate qualification of the proposed
property is still required after implementation; it was not applied here.

Retain the positive/negative cases and exact dependency matrix: no redundant
case has been proved safe to delete in this investigation. The two X86 negative
fixtures have the same child-process technique but only 13/12 launches by source
enumeration, with fresh aggregate maxima 13.84/10.79 seconds against 30-second
budgets. No scheduling change is proposed for them. Do not introduce a test
runner framework, automatic retry, larger blanket timeout or checker error API.

Single-person counter-review checked actual scripts, original timeout records,
trace counts, registered budgets and the distinction between fresh measured
amplification and an unproven historical OS-level cause. Only this proposal and
CURRENT change. Task-owned traces/scripts are discarded after recording these
results; cached build trees are retained. TEST01 remains implementation-pending,
not fixed; S2/T100 remain open.

### TEST01 P6 implementation approval

Owner: "批准，就按这两行极简方案修复，保留现有超时和测试覆盖，跑完双架构全量测试，提交推送后等我验收。"
P6 changes only the two existing property assignments and their test manifests.
Configure the cached x86/x64 trees, compare registered tests before/after and
prove that only RUN_SERIAL changes for these two tests. Run all 188 background
and eight native tests per architecture. Inspect scheduling output to verify
these fixtures actually run without another test in that CTest invocation.
No production change means no EXE rebuild/publication is necessary; preserve
the already published P4 binaries and verify their hashes remain unchanged.

### TEST01 P6 delivery

Implemented exactly the two approved RUN_SERIAL assignments (+2/-2), plus
their two manifest hashes. No production or test-case source changes, new
runner, timeout adjustment, retry or coverage deletion. Reconfigured both
cached Ninja trees; before/after CTest JSON comparison confirms all 196 tests
per architecture retain identical names, commands and properties except these
two RUN_SERIAL additions. The 60/180-second budgets are unchanged.

Fresh qualification passes 392/392 without retries or skips: each architecture
passes 188 background and eight native desktop/audio/package tests. x86
background/native take 181.64/16.47 seconds; x64 background takes 182.98 seconds
and native 24.26 seconds (CTest elapsed). Types takes 68.38/72.16 seconds and
Emulator 23.33/23.22 seconds on x86/x64. Parsing actual Start/completion records
confirms neither fixture overlaps another test in the same invocation.
The modest whole-suite cost versus P5 is expected; scheduling protects the
existing budgets instead of deleting checks. External load remains outside
CTest's authority; this is not a guarantee against arbitrary host starvation.

Single-person actual-diff counter-review confirms agent edits are limited to
the approved properties, matching manifests and task documents. An external
owner-configuration change appeared during qualification (`display=window` to
`display=console`); it is preserved byte-for-byte and committed under the
existing user-configuration rule, not attributed to the scheduling repair.
No claim is made that both package runs used the same unchanged INI.
Whitespace and documentation
governance checks pass; configure logs contain no warnings. P4 EXE SHA-256
identities remain exactly unchanged before/after all tests:
32-bit `c28cf648118e7f8635f431b7f1af823e2a10094a880929fc25016255d47868ab`;
64-bit `b33fd04f544181e3ad6a7a4a2e503107187545d6699132224f97ed2ea24d111f`.
No binary rebuild/publication is claimed or needed for test scheduling only.
The existing bounded similar-issue sweep stands; no wider scheduling policy
is introduced. Disposable task scripts/logs are removed after jobs terminate;
reusable caches remain. P6 awaits owner acceptance; S2/T100 stay open.

## S3 owner-admitted remaining-difference review

Owner: "批准收口s2 准入s3 一起来审批剩余diff清单". S2 is accepted and
closed; S3 begins at `62474beb`. Review the existing S1 residual IDs with the
owner, in the frozen `dir /a/b/s` file order. The finite ledger is 381 S1 IDs
(375 semantic/ABI and six compiler/format), plus nineteen separately identified
historical notices. S2's approved new repairs and declined candidates keep
their explicit decisions; they are not silently reset or counted as approvals
of other existing changes in the same files. Excluded #error bodies are not
enumerated or re-audited.

Use the [existing decision view](../etc/evidence/softpc/m9-t100-owner-decisions.md#s3-approval-progress)
as the only point-level approval ledger. For each batch show original/current
behavior, actual consumer, evidence and limitation, exact local diff and the
consequence of restoring XP. Record owner retain/restore decisions explicitly;
missing evidence requires investigation, not presumed necessity. No production
restoration or new repair follows merely from admitting this review. Start
with the first three pending points R0006/R0008/R0010 (BIOS files 6/8/9).

Owner subsequently approves R0038-R0050 and adds: "有强烈证据，且每处修改在2行以内的，自动批准。继续。"
This delegates retention of individually evidenced existing points with added
plus deleted lines at most two. Do not use net line count, split larger blocks,
or infer approval from passing tests alone. Record the ID, exact size, evidence
and delegated status in the existing decision ledger. Larger or uncertain
points still require owner review; no new production patch is authorized.

Owner later expands the threshold: "批准 所有小于5行diff的点位自动通过".
Use added plus deleted lines strictly below five (at most four) for each
existing ID, superseding the two-line threshold. Keep necessity/caller evidence,
never split points or use net growth, and record automatic decisions in the
same ledger. Uncertain points remain under investigation; this does not
authorize new repairs. Present the next reviewed group after recording each
batch without waiting for a separate owner request to show it.

### Superseding owner instruction: full re-audit and revoked approvals

Owner revokes all previous mirror-difference approvals and automatic small-diff
delegation. Audit all current differences, not only the 76 former approvals.
Keep production unchanged while collecting fresh evidence. Use the frozen
472-file order and pinned XP identity; reconcile current changes to historical
IDs and subsequent repairs rather than assuming 381 is still a complete count.
Existing #error exclusion bodies remain outside review and accounting.

Each included point records file, XP/current ranges, actual changed content,
purpose category, caller/ownership evidence and limitations. Category totals
must report diff blocks, added and deleted lines, added-plus-deleted lines and
semantic points. Fix one comparison method and context width; do not confuse
textual hunks with semantic decisions, double-count mixed groups, or use net
growth as difference size. Mixed hunks need explicit line ownership or a mixed
category rather than arbitrary allocation. Source/ABI proof, historical tests
and fresh dynamic verification remain distinct. Finish only when every current
nonexcluded change is covered and category totals reconcile with the all-file
inventory. Prior P15 purpose counts are historical and insufficient.

### P16 authorized text restoration

Owner authorizes restoring the audited condition-comment/whitespace candidates
as one P. The [P16 delivery](../etc/evidence/softpc/m9-t100-s3-p16.md) and its
range inventory distinguish restored text from remaining semantic choices.
176 hunks across 37 mirror files are restored; necessary ABI notices and
behavior-dependent original comment omissions remain. Selected text diff falls
by 277 lines; raw fixed-XP Git diff falls by 243. Final cached dual EXEs differ
only in timestamp/PE metadata, allowing the owner's no-runtime-retest exception.
This limited implementation does not close S3 or reinstate revoked approvals.

### Remaining work after S3 owner closure

Owner subsequently accepts P16 and closes S3; see the
[closure record](../history/M9-T100-S3-mirror-review.md). T100 remains open and
no next S is admitted. The earlier full re-audit/classification request is not
declared complete by this closure. Its remaining scope is to re-enumerate the
current nonexcluded differences after P16, establish each semantic purpose and
necessity with evidence, reconcile category block/line/point totals, and present
the remaining retention decisions for fresh owner review. Earlier approvals
and automatic small-diff delegation remain revoked. The S3 text-restoration
delivery is complete; it is not a substitute for that outstanding work.

### S4 fresh ordered re-audit

Owner admits S4 on 2026-11-14 to compare and audit all mirror differences again
in literal `dir /a /b /s` order. Freeze current SoftPC `6ff24aee` and pinned XP
SP1; recapture directory/file order without sorting, and verify its relation to
the previous 472-file sequence. The current tree, not historical residual IDs,
defines coverage. The [S4 evidence](../etc/evidence/softpc/m9-t100-s4-audit.md)
owns the file frontier, classifications and reviewed-point evidence.

Existing excluded bodies receive no new records or counts. Separately verify
necessary diagnostic anchors, historical notices and nonsemantic spelling.
Classify retained changes by original defect correction, host/standalone
boundary, native ABI/compiler representation, snapshot/lifecycle observation,
debug observation, product selection or documentation/format policy. Split a
mixed hunk into evidenced points rather than assigning all lines to one purpose.
Keep semantic-point counts distinct from textual hunks and source net growth.

Audit all files in order, including identical/no-in-scope-diff dispositions.
Evidence-backed retention candidates remain unapproved; historical approvals
stay revoked. Read relevant dependencies without declaring later files done.
Unknowns are investigation, not retention. No new production change is implied
by the admission or by a read-only P delivery.

Owner subsequently narrows repeated review: exclude the 254 identical files,
screen the other 218 for exclusion-only differences, and first deliver the
remaining real-diff file list. Screening finds 97 exclusion-scaffolding-only
files and [121 real-difference files](../etc/evidence/softpc/m9-t100-s4-real-diff-files.md).
Only those 121 remain in the substantive audit workload, preserving their
literal dir ordinals. Do not re-audit the other 351 unchanged files.

S4 P6 owner explicitly authorizes removing the instruction-rate limiter after
file 80 review. Remove its mirror declaration/call and complete private Compat
implementation/state; retain event timing, wait and budget mechanisms. This
behavior-changing reduction uses cached dual build/publication and full
background/native regression. Other pending retention decisions are unchanged.

S4 P7 owner approves consolidating the three pending clock/wake consumption
bodies into one Compat dispatch implementation, retaining their positions and
order. Retain the interrupt-map accessor after original-interface/caller review.
Remove obsolete consumption exports; use the existing fixture and full cached
dual build/publication/regression. No broad retention approval or file-frontier
advance follows from this narrowly approved implementation.

S4 P8 owner approves deleting the finite-run counter and mirror hook after
actual caller review. Machine execution remains continuous; tests use the
existing DEBUG trace and execution-breakpoint path, with a test-local completion
to stop adapter. No second counter or compatibility API remains. Deliver cached
dual builds, publication, full regression and actual fixed-XP diff accounting;
wait for owner acceptance without advancing the ordered file review frontier.

S4 P9 owner approves original simulation-depth unification after discussing the
mirror-diff tradeoff. Reuse ntthread's actual stack level as the sole authority;
remove Compat's counter and c_main entry/leave hooks, with safe TLS detachment
and narrow test updates. Include P8's leftover unused declaration cleanup.
Snapshot schemas and guest data remain unchanged. Verify real nested/exception/
outer exit and HLT paths, old/new snapshot interoperability, dual cached builds,
publication and full regression. Wait for owner acceptance; no S4 closure.

S4 owner subsequently approves all already-reviewed points in files 1-11,
through c_main.c after P6-P9. Record retention approval in the current
file-by-file decision ledger without reviving removed differences or upgrading
evidence strength. Continue with c_page.c; unreviewed points remain pending.

## Status after S4 owner closure

Owner accepts the34-file generated C-VID audit and retains the eight unwired
entries for consistent native ABI semantics. S4 is closed; its earlier
restoration candidate is withdrawn. See the [closure record](../history/M9-T100-S4-ordered-mirror-audit.md).
The earlier S3/S4 admission paragraphs are history, not outstanding S work.
T100 remains open for a separately authorized completion audit. No next S is
admitted by this status update; existing TODO/Queue ownership remains unchanged.

## S5 ordered Compat simplification audit

Owner request: 现在准入一个新s 按照dir固定顺序审计compat 目标是精简compat代码规模 减少文件数和行数。
S5 is admitted at2464862d; S4 remains closed. Scope is all50 tracked
Compat files,8957 physical lines, in captured cmd /d /c dir /a /b /s order.
The [frozen ledger](../etc/evidence/softpc/m9-t100-s5-compat-files.tsv) removes
only directory rows; no lexical re-sort. A rename/deletion retains its original
ordinal. New discoveries are appended explicitly, not silently reordered.

For each file, prove production/test/build consumers, original mirror overlap,
resource/state ownership and supported configurations. Report concrete removal,
merge or existing-owner reuse candidates with source and repository-wide line/file
impact, expected behavior, regression requirements and evidence limits. Moving
code into another directory is not a code reduction. Smaller files do not justify
unrelated aggregation; no macros, aliases, compressed statements, second paths,
new state machines or public-package changes merely to improve size metrics.
Prefer original functionality when equivalent, but do not increase mirror diff
or silently undo S4-approved boundaries. Needed platform/ABI/failure handling
remains even without a recorded customer failure.

Owner subsequently authorizes continuous execution across the frozen inventory.
Proceed in frozen order; dependent-file reads do not advance their audit status.
Record each reviewed file's evidence before semantic implementation. Proven
changes receive cached dual builds, relevant/full regression and publication as
required, actual-diff review and commit/push. Audit-only work gets documentation,
whitespace and inventory checks; never invent new runtime results. Completion
requires every ledger row to have evidence and final disposition, and all approved
implementation candidates to be qualified or explicitly deferred by the owner.

## S6 Monitor argument ownership

Original admission: 准入S6修复路径引号解析，save/load这些类似的路径入口也一起审计，极简统一处理，补必要测试。引号内就允许空格的存在了。老规矩编译双EXE、发布、全量测试、提交推送、自审后等我验收。
Owner amendment: 统一由 Emulator Monitor 解析参数，不再让各 App 命令重复处理引号。
Owner clarification: x86-debug和emulator组件仍然各自负责解析各自的参数列表。

Baseline e3e75612. The owner supersedes the initial App-level solution: Monitor
owns all lexical splitting; App owns argument counts, keywords and business
meaning. DEBUG retains its own parser. INI changes from the initial solution are
withdrawn. In-flight old-plan jobs finished without interruption; their passed
results are not qualification of this new ABI. One old-plan config expectation
missed the changed filename and was corrected/retested; that fixture edit is now
also withdrawn with INI changes.

Design: one bounded 1024-byte Monitor copy, at most 512 word pointers, no heap or
per-argument allocation. The complete line is parsed before dispatch. The fixed
callback receives a counted read-only argument view; extension receives name and
the same view. Borrowed strings/view live until synchronous callback return;
retaining consumers must copy. Existing synchronous snapshot I/O finishes before
the callback returns. No queues/threads change. The old public raw-tail parser is
removed, not wrapped. Space/Tab delimit tokens, whole double quotes preserve
bytes, empty quotes are an empty argument, malformed/concatenated quotes reject
without partial dispatch. Unquoted spaces now separate arguments deliberately.

Estimate before implementation: production +100..150/-120..170; tests
+100..160/-60..100. Remove App splitting/unquoting/line-copy paths and the INI
helper exposure; retain file cleanup, failure protection and command state rules.

### Finite entry and migration audit

Coverage unit: host file-path grammar plus every Monitor callback/parser consumer.
Complete when each row has implementation/disposition and test proof. This is
not an audit of guest DOS filename syntax or external downstream applications.

| Entry | Owner and disposition | Proof |
| --- | --- | --- |
| All Monitor commands | Emulator Product lexes once; no raw-tail fallback. | Existing Monitor test covers both callbacks, whitespace, UTF-8, empty arguments, invalid quotes/concatenation, capacity and no effects. |
| X86 IBMPC routing | Monitor complete-line input retained; callbacks forward name/list without parsing. | Existing command fixture receives spaced paths and mode tokens. |
| App floppy | Counts/keywords/mode/nonempty path only. Existing case-insensitive keywords retained. | Extension test runs real Monitor dispatch, all three modes and exact UTF-8 path bytes. |
| App save/load | Exactly one nonempty path; existing state and file ownership/protection retained. | Monitor to App to real Storage roundtrip using space/CJK/emoji filename; capture/open failures and invalid-argument no-effects. |
| DEBUG N/L/W | Own tokenizer/string decoder; quoted N reuses scanlist. | Real W/L roundtrip and rejected names preserve previous selection. |
| INI disk/COM/LPT | Existing private configuration grammar unchanged. | Original config tests retained. |
| Startup | Adjacent INI, no argv command grammar. | Product source/UI contract. |

Search monitor_parse, submit_fixed, submit_extension, submit_snapshot and
command_extension_submit across src/test; changed consumers are Monitor tests,
X86 IBMPC command/tests and App extensions/tests. Review Storage open call sites
in App Product and DEBUG; neither file API nor mirror changes. No NXVM reads,
changes or synchronization claim. Shared manifests accompany changed corpora.

### S6 P1 delivery evidence

Final cached Ninja/ccache builds publish both EXEs. x86 and x64 each pass all
188 background tests and all eight native tests (five desktop, three audio):
392/392. Final full-suite runs have no failures. Background elapsed: x86 182.70s,
x64 194.32s; native elapsed: x86 24.38s, x64 24.29s. Final compilation has zero
warnings/errors. Publication verifies embedded build timestamps: x86 Nov 18 2026
21:34:07; x64 Nov 18 2026 21:37:17. A final test-only addition asserts successful
uppercase FLOPPY EJECT, alongside existing extra-argument rejection; only that
target was rebuilt and retested on both architectures, 1/1 each, with no EXE change.

Against e3e75612, git diff --numstat on tracked C/H reports production +110/-119,
net -9 (App extensions, Emulator monitor C/H, X86 IBMPC command C/H, DEBUG command).
Tests +153/-75, net +78 (App extensions and three owning shared command fixtures).
Root CMake +2/-2 removes the config test-source dependency and links the existing
Emulator Product target for real Monitor dispatch. Metadata/docs/manifests and
binary artifacts are excluded from source/test counts. Mirror diff is unchanged.

Self-review checked actual source/test diffs: one lexer and dispatch path;
whole-line validation before side effects; pointer-array bound derived from the
1023-byte limit; borrowed view lifetime; callback forwarding without copies;
case-preserving arguments; App count/mode/state validation; existing deferred
snapshot writer/reader cleanup and error behavior; DEBUG bounded decode without
replacing the previous filename on failure. Near-capacity token input, malformed
quotes, all media modes, normal eject, extra arguments and file roundtrips pass.
Source/test LF, all changed shared manifests, dependency/naming/boundary and
documentation gates pass. No new test API, allocation framework, compatibility
callback or thread/queue change. Existing separate package-startup TODO remains
unproven; this passing run does not resolve it.

Downstream migration: fixed and snapshot callbacks replace raw tail strings with
const emulator_product_monitor_arguments pointers. Extension callbacks replace
raw lines with command name plus that view. Validate counts/keywords, do not parse
quotes again, and copy values if retaining beyond the callback. The old public
monitor_parse API is gone. Import Emulator, X86 IBMPC and DEBUG source/test corpora
with their manifests; adapt external App callbacks. NXVM was neither read nor
updated. No manual guest/media roundtrip is claimed beyond recorded automated
regressions; owner subsequently accepts and closes S6.

Artifact SHA-256:
- softpc32.exe: B11C4719CD779A608EF55E3F57663145912C3DB7EE9F7F2C721F19B07C960F94
- softpc64.exe: 0DE1F625928133B2C7828D219482286BD043A24FB27E8343AC905676E5755B3B

S6 delivery 4cd56d01 is owner-accepted and closed; T100 remains open.
See the [closure record](../history/M9-T100-S6-monitor-arguments.md).

## S7 verbatim shared import

Owner request: 批准，准入S7原样导入nxvm最新公共八组件，老规矩，编译双EXE、发布、跑全量测试、提交推送、自审代码质量，确保工作区干净后等我验收。

Baseline SoftPC 549714c167c41c83c1836e20af0d0988c638668c. Import pinned NXVM
f45c34b85f01587aad1d830def04551a781bdc13; its shared tree identities equal the
previously audited 8018a03dd. Later upstream App/profiling work and uncommitted
upstream documentation are excluded. Origin and destination are the same eight
src/test paths: lib, emulator, x86-debug, x86-ibmpc. Existing repository-maintained
shared provenance/notices remain unchanged; no new third-party material or
license/redistribution claim is introduced. Owner authorization above admits
this exact import, with no external build/runtime dependency.

Only X86 IBMPC differs: optional borrowed App hotkeys join the five built-ins
in one registration/help table. KVM registry/matcher owns chord matching;
Product configures registrations, rejects identifier/chord conflicts and owns
action dispatch; Session remains the sole event consumer. Help-only rows retain
an existing App input route without registering an additional action. SoftPC
supplies zero-initialized extension additions, preserving its five bindings.
Removed helper names have no App consumer. No App, mirror or snapshot change.
Estimate: six production files +89/-37, two tests +71/-14, two manifests +8/-8.

Finite convergence ledger: universe is 296 files at the pinned eight-tree
revision; units are exact file bytes, manifests and all affected real callers.
Complete when all eight trees match, all registered local tests pass on both
architectures, dual published EXEs match fresh builds, actual-diff review is
complete and owned scratch is removed. Dispositions are unchanged (286 files)
or exact import (10 files); qualification is local, never inferred from NXVM.

| Boundary | Required proof |
| --- | --- |
| Eight shared trees | Complete path/byte equality to pinned Git blobs and manifest checks. |
| Registration and dispatch | Existing command fixture uses real matcher; duplicate chord/identifier reject before startup; no old-helper production callers. |
| Entry and lifetime | Entry fixture forwards same help/registry; borrowed extension lifetime covers synchronous run and teardown. |
| SoftPC integration | Existing extension initialization leaves additions zero; local full dual builds and all background/native tests. |
| Delivery | Fresh embedded timestamps and matching EXE hashes; reviewed pushed diff; protected inputs unchanged and task scratch removed. |

Execution uses existing cached Ninja/ccache presets and tools/build.cmd, with
captured background logs and serial native tests. No alternate build runner or
production source patch is added. Existing package-startup TODO remains separate;
a retry, if needed, must be reported without disguising first-pass failure.

### S7 P1 delivery evidence

Exact-import verification passes for all 296 files against pinned Git blobs:
source counts Lib 123, Emulator 28, X86 DEBUG 15, X86 IBMPC 13; corresponding
test counts 78, 23, 9 and 7. All 288 manifest entries match. No missing/extra
paths or local shared patches; only the ten planned files differ from SoftPC's
baseline. Other upstream working-tree changes are neither imported nor modified.

Local cached Ninja/ccache Release builds and publication complete on both widths.
The CMD package entry runs first, followed by complete test builds; both rebuild
the timestamp object with unchanged source, bypassing its compiler launcher.
Each publication check verifies fresh compiler literals against the object and
EXE. Final timestamps are Nov 21 2026 11:22:52 (x86) and 11:22:57 (x64).
No build warnings or errors. Independent PE checks confirm 014Ch/8664h.

| Local qualification | Result | Elapsed seconds |
| --- | --- | --- |
| x86 full background | 188/188 | 111.70 |
| x64 full background | 188/188 | 167.41 |
| x86 serial native | 8/8 (five desktop, three audio) | 24.92 |
| x64 serial native | 8/8 (five desktop, three audio) | 24.99 |

All 392 cases pass first attempt, without assertion/timeout/registration changes
or retries. This includes shared unit suites, manifest/types/dependency/naming/
source/test gates, App Monitor/snapshot/worker regressions and real package,
Console, Window, PCM/MIDI tests. No manual guest-experience or downstream-product
acceptance claim is made. Existing package-startup TODO is not declared resolved.

Actual git diff --numstat against 549714c1: six production C/H files +89/-37,
net +52; two test C files +71/-14, net +57; two manifests +8/-8. Thus shared
source/test/manifest total +168/-59. No root build/test infrastructure, App,
Compat, mirror, snapshot, INI or media change. Mirror diff remains unchanged.

Executor actual-diff review checks the imported source and tests, inward C11/
Lib Types dependencies, copied registration/borrowed help lifetimes, failure
before Debug allocation, normal reverse teardown, identifier/chord conflict
rejection, sole matcher/provider route and unchanged default five bindings.
Search across all src/test for keyboard_hotkeys, keyboard_hotkey_help,
keyboard_configure, command_extensions and submit_hotkey finds no obsolete
helper consumers. App's designated initializer zeroes all new optional fields;
no compatibility alias, wrapper, test-only production API or local fork needed.
Existing command tests exercise a real matcher and both conflicts; entry tests
verify registry/help forwarding. No blocking quality defect was found.

The owned CMD qualification job exited zero and all child tests completed.
Concise evidence/hashes are retained here; disposable task logs/scripts are
removed before delivery, leaving only reusable build caches. Owner subsequently
accepts and closes S7; T100 stays open.

Published artifact SHA-256:
- softpc32.exe: `76d64c1f5df0c3acbc5d73d128c73bfbcdd9e4dec89f4b18c7a40e9aca31440b` (3473771 bytes).
- softpc64.exe: `43afcce9acf66067879888316c9abfcee52c9d72c75336a4bb0e61251b118af8` (3092966 bytes).

Qualification log SHA-256 (raw disposable logs are not retained):
- background-x86: `b2beae14859d22f91c4ad768850907797a30bb23749d8654c3c19bad2a3898d3`.
- background-x64: `d2ac9a284a2c3a8ba1c5355c2f2464cd0253310de5fa215e2fbc44c236fcf5cf`.
- native-x86: `d57e0912fefa1fdc6f0a98551f61b2ea56468206340a7b9075de5543e8f6e3b8`.
- native-x64: `eba2b9a1d16c72a2f400f8d216ec666ed994575f94e6522b62d6700d63e72b40`.

S7 delivery cd218746a12dd6e5a6e66d1551ddc4177015b151 is owner-accepted and closed.
See the [closure audit](../history/M9-T100-S7-shared-import.md). No next S is admitted.

## S8 component quality audit

Freeze the tracked source and test ownership at bd4e823f. The units are the
source and test trees for Lib, Emulator, X86 DEBUG, X86 IBMPC and App SoftPC,
plus their repository-root assembly. App source has three audit owners:
Product, Machine and Compat. The preserved mirror is excluded except for
candidate reductions at a proven existing boundary. Each row needs an
ownership disposition and evidence. Candidate changes require separate
approval and focused equivalence/performance proof.

### S8 coverage and decisions

Inventory: `git ls-tree -r --name-only bd4e823f -- src test`. The shared
trees contain 296 tracked files and 154 C translation units. Non-mirror App
source/test contain 128 files and 86 C translation units. Eight root test files,
root CMake and the current workflow were checked as wiring. The file counts
freeze the comparison universe. The review unit is a component's production
boundaries and relevant tests, not a per-line correctness certification.

| Owner | Files src/test | Source review and disposition |
| --- | --- | --- |
| Lib Types and Base | In Lib totals below | Types aliases carry no runtime policy. Base's native/neutral input and synchronization, clock, text, process adapters use direct platform-selected functions. Keep Win32/Linux files apart. No extra dispatcher needed. |
| Lib Console and broker | In Lib totals below | Keep Console logical sink callbacks and broker's synchronous binding/rollback. Broker owns native reader and generation; direct Console-to-broker dependency would invert ownership. Broker Win32 I/O remains separate from the logical transaction. |
| Lib Storage | In Lib totals below | Keep synchronous direct file and medium calls, separate Win32/Linux adapters. Read-only, direct, overlay and page ownership are distinct semantics. A queue introduces completion policy not currently needed. |
| Lib PCM/MIDI | In Lib totals below | PCM FIFO owns copied samples and feeds the device worker. Its notification only wakes the consumer. MIDI submits complete messages using native completion, so no additional software FIFO to unify with PCM. Linux unsupported endpoints remain capability boundaries. |
| Lib KVM Base/Console/Window | 123/78 for all Lib | Keep shared four-slot ownership, separate frame/control and native wake mechanisms. Raw/translated keyboard and capture use Base/KVM direct helpers. Window native surface separation and geometry candidates below. Existing Console update comparison and frame fixtures establish retained behavior. |
| Emulator | 28/23 | Keep executor boundary, control loop and direct Session-to-UI actions on owner thread. Frame wake, input ledger, lifecycle, provider and monitor findings below. Test entry points: machine wait/input ownership, control reconciler/state matrix, UI composition and product monitor. |
| X86 DEBUG | 15/9 | Keep XASM32 assembly/disassembly and DEBUG's own grammar; callbacks cross machine ownership. Small repeated length scan below. The large command TU is not itself cause to expose parser state or merge with Monitor. |
| X86 IBMPC | 13/7 | Keep entry assembly and DEBUG routing in Product. Hotkey help, chord and identifier validation have separate meanings. Keep synchronous App command/snapshot/hotkey extension callbacks. No PC-specific behavior in common KVM/Session. |
| SoftPC Product | 8 source | Keep direct assembly/config and separate Monitor extensions. INI and Monitor syntax are separate. Config token parsing already reuses media mode validation. Main is wiring, not another owner. |
| SoftPC Machine | 13 source | Keep machine lifetime, debug, input, snapshot image and snapshot transaction owners. Remove dead display accessors candidate; frame conversion and executor integration split candidate below. |
| SoftPC Compat | 49 source | Preserve direct original host entry points, memory/disk/serial/parallel/BIOS service semantics, sound stream ownership, original timer scheduling and archive callbacks. No extra product dispatcher. DIB/video and archive candidates below. |
| App tests and root | 58 App test + 8 root test files | Existing unit/integration boundaries remain. Root configures real targets, manifest/naming checks and verified public inputs. Tests to change in a follow-up are named per candidate. No duplicate coverage deletion is justified solely by similar names. |

### Local simplification candidates

1. **Delete a dead direct path.** Whole-repo search
   `rg -n "softpc_machine_presentation_state|softpc_platform_presentation_state"`
   finds only declarations, the machine wrapper and its Compat implementation.
   No App, test or mirror consumer. Remove both functions and both declarations
   in machine/machine.c/.h and compat/video.c/platform.h. Keep the live graphics,
   DIB and text paths. Estimate 16–22 lines removed, four files, no replacement.
   Verify symbol and caller search, both architecture builds and existing frame
   and snapshot regressions. No shared or mirror change.
2. **Unify one synchronous Console transaction.** Session session.c around
   126 and 155 duplicates pending-read cancellation, copying the completion
   result back into pending_line and writing a separating CRLF only if the
   reader did not complete. Extract one private function and call it directly.
   No extra callback, queue, state or public header. Preserve no-pending success,
   the already-completed queued line and exact error order. Expected small net
   reduction. Test with control/session prompt fixtures and real package Console.
3. **Text style reuse, downgraded after counter-review.** driver.c around
   371 calls compat/video.c around 46 twice, for two distinct payloads on one
   executor. The function assigns only cursor position/mode/phase, the two
   spans, and underline row from original getters. Populate once and copy those
   fields to the second descriptor. Do not copy the whole frame header or
   substitute shared backing storage. Inside the same function, cache each
   cursor height once. However these getters are field macros (gvi.h:267-273),
   not expensive queries. The current two calls already share one assignment
   authority; hand-copying fields creates a second maintenance list. Retain the
   current implementation unless measurement justifies a simpler alternative.
   Test split cursor, visibility, underline and mode changes on both routes.
4. **Reuse the DEBUG line length.** x86-debug/product/command.c:1769 calculates
   the same length repeatedly during a read-only byte dump. Read once, decrement
   when removing the final LF, and use the retained length for the loop and
   delimiter. Keep formatting (including existing byte formatting) unchanged.
   Compare exact output for empty, partial, and 8/16-byte groups.
5. **Local display query de-duplication, conditional.** Win32 geometry.c around 33 reads
   client rect, then the shared decoration helper reads it again. Pass the
   captured rect to an internal helper for that synchronous computation,
   retaining existing bounds. Removing a native query necessarily removes its
   failure opportunity; exact error-order equivalence is not established. Other callers that lack a client
   rect still obtain it once. Do not add a persistent geometry cache. Lower
   priority than the first two; verify eight-edge, snap, restore and DPI probes.

### Conditional candidates and rejected bypasses

- **Latest-frame wake versus FIFO history.** Machine completion callback in
  product/composition.c:39 ignores sequence and graphics. Session control.c:141
  enqueues each frame wake as required FIFO work, and session.c:188/270 reads the
  latest published state after consumption. UI ui.c:311 already avoids re-sending
  a sequence to the same active target (status surface has its own condition).
  This makes frame notices different from state completions. First instrument
  consecutive pending wakes, FIFO high-water, delivery and wake failures. If it
  matters, try only merging adjacent, still-pending frame wakes of the same
  generation under the existing queue mutex. Never move a frame wake across
  lifecycle/command/input barriers or swallow a reset/failure. Tests must prove
  routing and UI restarts, target readiness, paused/reset transitions, producer
  publication while a notice is processing, and error behavior. No replacement
  state machine or separate queue. Keep UI delivery on the Session owner thread.
- **Drive actions and notifications.** Session-to-UI configure/apply/format
  works on the control thread and should stay a direct call. UI intake and
  machine completion already use callbacks for capability inversion, with the
  receiver choosing to enqueue copied facts. This is intentional: UI workers
  must not mutate Session, and the executor must not take over the presentation
  consumer. Ordinary keys can traverse both FIFOs because Session owns source
  retirement and hotkey/monitor arbitration while Machine owns atomic guest
  admission and execution. Control.c's inner input sink is synchronous,
  non-owning policy injection with real isolated tests. Removing it would move
  the policy seam into Machine or require a different fixture for no runtime
  benefit. Command results, Monitor fixed/extension callbacks, snapshot byte
  visitor and DEBUG rendezvous all return results to the caller; no extra queue.
  No concrete boundary warrants promoting a direct call into a new queue or
  replacing a necessary asynchronous FIFO with a synchronous callback.
- **Callbacks unused by SoftPC can be real shared contracts.** Read-only NXVM
  source search confirms MyNES supplies map_state and lifecycle_preflight, and
  MyPC110/MyOB300 and X86-NXVM supply configure_extensions. Keep them. Machine's
  public full-frame copy currently has only test call sites in the inspected
  sources; report as possible API trim only after preserving atomic generation
  and capture proof. Its observer callback holds the frame safely under the
  exchange lock. Do not replace it with an unlocked raw pointer, duplicate
  cross-thread reads in each test, or claim this helper costs steady-state time.
- **Window geometry and rendering.** On each new frame component.c:573 calls
  the resize helper, but component.c:287-290 already returns when the source
  surface dimensions match. The previous claim of a native resize per frame
  was incorrect; withdraw that redundant-short-circuit candidate. A different
  source size that rounds to the same target is not proof of worthwhile waste.
  Preserve sizing state updates. Independently
  investigate repeated IsWindowArranged symbol resolution only if measured;
  current missing-symbol branch is legitimate Windows capability handling.
  Exact pixel comparisons in render.c avoid writing equal pixels; dropping
  render solely on dimensions or guest dirty rectangles would miss palette,
  text, font and cursor effects. VM's existing dirty gate already skips clean
  frames. For dirty graphics, palette expansion into a complete frame and
  Window comparison against the retained native surface are separate work.
  A small per-frame RGB palette expansion table is a benchmark candidate,
  preserving exact values and complete frame ownership, not partial copying.
  Mouse-triggered refresh preserves a documented V7 virtual path. Use the
  existing performance Queue for measurement instead of comparing pointer or
  motion alone and suppressing refresh.
- **Storage and snapshots.** verify_base in media_snapshot.c is called before
  mutating machine configuration and again on the actual reopened attachment.
  Repeated hashing is real, but it checks different observations. Only a
  stable handle/identity proof could eliminate the second read. Preserve
  byte/count/position and rollback/error behavior; existing performance Queue
  already covers this. Do not merge archive lifetime/capture with wire length
  counting just to skip its dry run. Do not cache a pathname hash.
- **Special-case classification.** Keep guest-visible distinctions (V7 full
  redraw, original screen/painter readiness, split cursor shapes, device/BIOS
  mappings) and platform capability changes (snap, raw vs cooked Console,
  unsupported backends). Console console.c:194 uses two expressions for one
  representability rule (a full-height logical cursor uses an inverted range;
  the broker maps that range to 100 percent height, not hidden). If touched,
  use one named predicate and test encoded native bounds;
  do not silently change the display rule. X86 IBMPC's zero-key help row is
  an explicit help-only entry supplied by another product, not a hidden device
  exception. Separate failure and unsupported behavior from speculative
  handler pruning. No concrete guest-name or RDP-specific patch to the public
  code was found in the inspected presentation, input and lifecycle routes.

### File ownership and mirror boundary

- **First consolidation is intra-file**, Session prompt cancellation. Avoid
  collapsing session/control, control_state and presentation_plan: event queue
  and physical key policy, planning, and the run loop should not acquire new
  cross-dependencies. If keyboard policy grows, split its ledger from the FIFO
  under the same Session owner and test both without exposing queue state.
- **Best ordered split candidate:** Win32 KVM Window component.c separates
  native surface lifetime/render/present (169–235 and 536–605) from worker,
  message dispatch and input. Sketch a private surface contract before splitting;
  no benefit if most worker state must be exported. Existing geometry, mouse,
  input and portable render files are already justified separations. A smaller
  candidate is moving SoftPC driver frame extraction into one Machine-local
  translation unit with driver lifecycle and dispatch remaining in driver.c.
  Do not combine Lib frame types with App painter structures.
- **Defer medium-priority splits:** devices/archive.c wire field tables and
  encode/decode are separable from logical capture/restore when private state
  can stay private. Keep one wire-version owner and byte-identical snapshot
  fixtures. x86-debug command.c is large but parser context/continuations are
  shared; split only a cohesive group with a private interface small enough to
  justify the move. No clear production file pair merits a wholesale merge.
- **Mirror diff:** checked C-VID/GDP ABI, CHAIN2 painters and native audio
  handoff as candidate seams, using the pinned XP owners and accepted T100
  ledger. GDP raw offset restoration conflicts with x64 pointer slots, CHAIN2
  pointer/stride pairs are behaviorally coupled, and restoring the XP native
  MIDI ring would duplicate the current Lib endpoint. Existing witness IDs
  R0254/R0263, R0589/R0593 and R0667 record why. Removing the unused
  presentation accessors and simplifying frame metadata work affect Compat/
  Machine only. No reduction of existing mirror diff is established in this
  scoped audit. No claim of a new full mirror review.

Recommended order: dead accessors, local Session dedup and DEBUG length reuse
first. Leave text-style copying and native-query restructuring out of that
batch; their simplicity benefit is not established. Profile frame wakes/geometry/
pixel conversion with the existing performance candidate before changing their
behavior. Structural splits come last and only if the private interfaces stay
small. Source findings are static; no new runtime timing or guest result is
claimed. Existing verification names are follow-up plans. This S delivers a
review and does not fold undocumented repairs into the accepted baseline.

### S8 P1 verification

The documentation-governance, whitespace and build-residue checks pass.
The baseline-to-delivery diff touches documentation only. Source and tests,
including all eight shared trees and the XP mirror, package binaries and build
wiring are unchanged. No new build, runtime test or speed measurement is
required for this audit-only delivery. Td S25 remains awaiting acceptance and
T100 remains open.

### S8 P2 counter-review

Owner request: 再次审计，看看结论是否坚固。 Reviewed against 661b0927,
with no source/test/binary changes. This is a challenge of the P1 decisions,
not another all-lines audit or a new runtime qualification.

- Confirmed dead-accessor evidence: tracked src/test search contains exactly
  the two declarations, two definitions and the wrapper's sole forwarding call.
  The earlier 16-22 line deletion estimate remains an implementation estimate.
  This is a local unused path, not permission to prune public callbacks.
- Session's two cancellation blocks are identical and occur under the same
  pending-line condition. Preserve cancellation failure before assignment,
  assignment before CRLF, and completed-line ownership. Existing relevant
  fixture is test/emulator/session/session_monitor_smoke.c, including its
  cancellation stub and result/pending-text checks; add a matrix for both
  call paths if implemented. No runtime equivalence test was run this round.
- DEBUG v() owns its local string; after trimming LF, its print loop does not
  mutate it. One retained length is a sound local simplification. Preserve the
  existing byte formatting and final newline; no speed claim is established.
- Corrected two factual errors in P1: Window already short-circuits unchanged
  source dimensions; the Console full-cell range maps to 100 percent height.
  Broker source at console.c:802-806 and its console_smoke.c full-cell case
  corroborate the latter. Neither observation warrants a new production fix.
- Text getter macros are direct field reads. Duplicating their field list in
  the driver is not a demonstrated simplification. Geometry query elimination
  likewise changes a native failure observation and remains optional research.
- Adjacent frame-wake coalescing has no equivalence proof yet. control.c:38-72
  can allocate and signal for each enqueue; its failure fixture injects both.
  take() drains FIFO before latched faults and resets the manual-reset event
  only when both are empty. Any proposal must explain changed allocation/signal
  failure opportunities, wake preservation and publication concurrent with
  consumption. Same generation and adjacency alone do not settle that contract.
- File splits remain design candidates, not confirmed defects. No small private
  surface API or measured maintenance benefit has been demonstrated. Retain
  current files rather than expose context just to shorten a translation unit.

Disposition: three well-supported local cleanup candidates; two downgraded
micro-optimizations; one withdrawn existing-short-circuit claim; corrected
Console semantics. Existing ownership/queue retention remains supported by
the inspected call chains. Do not call the entire P1 list implementation-ready.

### S8 retained admission packet

S8 delivery remains recorded without implementation of its cleanup candidates.

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner requested admission and autonomous execution of the audit as the next S of T100. |
| Objective | Audit all non-mirror components and public test ownership for file shape, connection mechanisms, valid short circuits and special cases. |
| Non-goals | No production patches or benchmark claims. Inspect mirror only at concrete diff-reduction boundaries. |
| Reference Baseline | SoftPC bd4e823f, source retained from accepted T100 S7 except Td tooling. |
| Candidate Proposal | [S8 audit scope and evidence](../proposals/m9-xp-mirror-original-first-audit.md#s8-component-quality-audit). |
| Files And ABI Surface | All shared source/test trees, App Product, Machine and Compat, with root test/build wiring. Documentation-only delivery. |
| Applicable Rules | Execution, architecture, coding, documentation and source research policy. |
| Verification | Inventory frozen tracked scope, inspect live paths and fixture coverage, validate documentation and worktree. |
| Expected Markers | Each component has a disposition, candidates cite evidence and invariants, source and binaries match baseline. |
| Asset Needs | None. No build scratch or desktop required. |
| Reporting Requirements | Separate source findings, measurements still required and deliberate boundary choices. |
| Stop Conditions | Keep risky behavior or ownership changes as proposals. Preserve unrelated work and Td acceptance. |
| Exit Criteria | Complete scope ledger and prioritized audit documented, checked, committed and pushed. T100 stays open. |
| Original Owner Request | 准入新 S 审计所有组件，包括公共八组件：文件合并或拆分、直连与回调和队列的取舍、重复计算的短路、清理特判。镜像仅限能减少 diff 的情形。自行设定目标并执行 T100 新 S。 |
| Similar-Issue Sweep | Compare all owners for same-thread indirection, admission and wake semantics, repeated state reads and unsupported platform or guest-specific branches. |


## S9 video dispatch and read-mask verification

Owner admits verifying three reported NTVDM64 fixes through SoftPC actual paths,
then minimal repairs only for reproduced errors, dual EXE build/publication, full
tests, commit/push and self-review before acceptance. Baseline 1d6b7388.

Finite ledger: (1) EGA/VGA mask and rotation dispatch; (2) CHAIN2 mode1
mask production and plane selection; (3) CHAIN4 mode1 word mask width.
Use original register handlers and SAS/glue reads and writes, with independent
plane expectations; isolate negative controls for each repair. Keep the current
CHAIN2 layout and existing rule-entry regression coverage. No public package,
guest, snapshot or platform-policy changes. NTVDM64 is read-only evidence, not
a source import or acceptance dependency.

Estimated production delta: 20-40 changed/added lines across five mirrors and
the existing GDP adapter; tests about 100-180 added lines in existing fixtures.
Actual scope follows demonstrated failures. Scratch build/t100-s9 is owned by
this packet (2 hour job, 15 minute no-progress budget, remove before delivery).

### S9 P1 implementation and evidence

All six changed sources are compiled with CPU_40_STYLE/CCPU/V7VGA in both
host widths. No NTVDM-only implementation or external test result is imported.
The existing VGA fixture creates the real SoftPC machine, selects BIOS modes
12h/03h/13h, writes GC/Sequencer ports, and reads original EGA plane storage.
Port -> GC update -> Video state -> c_ev_read/write_ptr -> generated rules is
the tested chain; c_sas_dw_at additionally exercises the real SAS dispatch.

| Confirmed defect | Minimal repair and proof |
| --- | --- |
| Mask changes call the empty CPU40 Glue_set_vid_wrt_ptrs. Plain writes can conceal it: most lookup pairs share a writer. With Set/Reset plus XOR, mask transitions select different handlers. | EGA and VGA mask handlers now call the existing SetWritePointers. Exhaustive 256 masks, four ALU functions, enabled/disabled Set/Reset and four planes expose 510 wrong bytes before repair. Example: Set/Reset plane 0 on, XOR, mask zero must retain latch 5Ah, not write A5h. |
| Rotation returning to zero leaves the generic rotated writer selected. | Move the existing selector outside the nonzero trace condition. Test holds ALU function constant and verifies the unrotated pointer is restored; the old selector fails. |
| CHAIN2 mode1 updates legacy comp/dont_care variables but leaves generated Video masks stale; its generated byte/word/string consumers also use only plane 0's mask. | Populate Video masks through the existing sr_lookup, as in unchained mode. Select the mask byte using the current plane address in scalar and both string directions. No layout, GDP alias, bank, latch or ownership change. |
| CHAIN4 mode1 produces only a low-byte mask, although its WORD/DWORD consumers read the full width. | Expand that scalar decision to all four bytes at the producer. Keep all existing consumers and use the same mask representation throughout. For bytes 53h/78h, compare=0 and care=1, expected 87ACh previously became 78ACh. |
| Expanded coverage found CHAIN4 mode1 DWORD packed nine-bit fields and placed its final byte at bit 23. | Correct the two widths to eight and the final position to 24, matching mode0's existing byte assembly. With mask repairs alone, the same fixture still failed 1,024 DWORD assertions; all pass after these three constant changes. |

Definitive same-fixture negative controls used the six exact pre-S9 bodies,
then the six repaired bodies. Source timestamps were explicitly refreshed
after copying: an earlier harness copy preserved timestamps and did not force
Ninja to rebuild; its before/after labels are not evidence. The earlier
rotation probe also changed ALU mode; the final probe holds it constant.

| Group, per architecture | Before failures / checks | After failures / checks |
| --- | ---: | ---: |
| Mask writes and rotation selection | 511 / 8,193 | 0 / 8,193 |
| CHAIN2 mode1 | 22,812 / 24,576 | 0 / 24,576 |
| CHAIN4 mode1 | 5,120 / 24,576 | 0 / 24,576 |

Both x86 and x64 produced those counts. Read coverage enumerates all 16 compare
and 16 care register values, eight consecutive even/odd offsets, byte, word,
generated DWORD, SAS DWORD, and forward/backward strings. Independent expected
values use the seeded plane bytes and register inputs, not GDP state or another
reader. Existing CHAIN2 Copy/DWORD-fill coverage also remains 96/96. Redundant
direct-reader assertions in the GDP alias test were removed: their arbitrary
low-byte oracle encoded the very defect being fixed; alias assertions remain.

Similar-issue sweep: searched SetWritePointers/Glue_set_vid_wrt_ptrs across
base/video and all mode1 mask consumers in sevid000/001. CGA and EGA initialization
already select CPU40 pointers; their later legacy no-op does not replace that
selection. Other normal updates call the selector. Unchained already supplies
expanded masks; CHAIN4 byte/string consumers accept the expanded value unchanged.
CHAIN2 DWORD delegates to word reads. Mode0 CHAIN4 DWORD already uses 16/24
positions and eight-bit fields; it needs no change. Remaining GDP subfield
aliases are intentional low-order aliases and were preserved.

Source/runtime limits: VGA-profile port behavior is dynamically covered; the
matching EGA mask handler is compiled and source-reviewed, not a separate EGA
adapter guest run. These register-level failures do not prove a particular
DOS, Win3.1 or Win95 visible symptom. No new interactive guest reproduction or
claim of fixing all video modes. Existing full integration coverage is reported
separately below. No guest, INI, snapshot, public package or Compat change.

Production diff: +47/-45 (net +2), six mirror files. Tests: +100/-8 (net +92),
two existing fixtures, no new production test API. The initially estimated
20-40 production lines grew to cover both string directions and the demonstrated
DWORD packing error; no helper layer was added. Relative to pinned XP, retained
diff grows +11/-9: generated mask operands were already local GDP-adaptation
lines, so changing them does not add another XP-different line. Real diff files
106 -> 108; zero-context retained blocks 15,751 -> 15,758; total +24,596/-24,023.
Existing excluded bodies receive no new ledger entries. Original/subset hashes
remain fixed; six local manifest hashes and the current inventory are updated.
The count deltas strip #line scaffolding; raw-hunk deltas would incorrectly
merge two new mask fixes with existing line-control hunks.

Cached dual EXE publication and full qualification completed. Each architecture
passed all 188 background tests and eight native tests (392 final passes).
The first x86 background run passed 187/188: documentation governance found the
missing S8 history handoff. Recording the completed read-only S8 delivery fixed
the numbering record; that exact test passed on retry. x64 passed 188/188,
and the final documentation check passed there again. Both native suites passed
8/8 without skips or a desktop reconnect. Package and test-build logs contain
no diagnostics; focused mirror recompiles retain existing source warnings,
not a claim that the original generated mirror is warning-free.

Published artifacts (timestamps reported by the build, not source mtime):

| Artifact | Bytes | Build timestamp | SHA-256 |
| --- | ---: | --- | --- |
| softpc32.exe | 3474795 | Dec 6 2026 10:27:36 | 02f31d6fd4e011a2c5cca94b333c05cc9bb706ccb08730595e77b10123ca6062 |
| softpc64.exe | 3093351 | Dec 6 2026 10:27:40 | 737e1812513c9f66db40f3c783eb2d89f1cc0181d38be6b03b858cf58de1177c |

Executor self-review examined the actual six source deltas and two fixtures:
mask shifts are bounded to 0/8/16/24, preserve the existing low-order GDP aliases,
and apply to the same physical plane as each memory read; DWORD packing uses
nonoverlapping byte fields. No test-only production API, duplicate path, polling,
allocation or callback changes. The eight public trees are untouched. Register
snapshot restore already replays GC registers via vga_gc_outw, so derived masks
are rebuilt by the existing producer; no snapshot layout/migration is needed.
Generated statements retain original trailing whitespace rather than formatting
the mirror. Non-mirror whitespace checks and the manifest/source-boundary gates
pass. The six source hash changes are the entire new mirror footprint.

S9 is delivered for owner acceptance, not closed. T100 remains open and Td S25
acceptance is unchanged. Scratch controls/logs are summarized here and removed
before delivery; caches remain. No new DOS/Win3.1/Win95 interactive acceptance
is claimed beyond the identified register/SAS and existing integration tests.

### S9 P2 owner acceptance and closure

Owner reports that the old SoftPC program reproduced the Win95 Setup input-caret
problem and the new program fixes it, then explicitly directs S9 closure. This
adds owner-observed guest acceptance to the prior automated evidence; architecture
and old EXE hash were not specified. S9 is closed, T100 remains open. See the
[completion audit](../history/M9-T100-S9-video-dispatch-read-masks.md). The P1
statement about no interactive acceptance describes the earlier delivery boundary.

## Owner-ordered continuation after S16

Owner requests that S16 stop adding optimizations after the debug-binding change
and close following dual builds, publication, full regression, push and review.
T100 remains open. This is the T100 S order, not a new T in Queue:

1. S17: investigate and repair the Win98 second-stage installation failure.
   Verify the current installed medium and executable before reproduction;
   preserve the existing side-investigation evidence and any live debugger.
   Its captured guest exception 0E is a lead, not proof of an emulator cause.
   Establish the failing instruction/state and a minimal original-path repair;
   do not import sibling fixes by analogy or patch guest binaries. Reproduce
   before/after, qualify both widths and the actual installation path, then
   complete the normal delivery and review.
2. S18: resume evidence-led non-mirror simplification/performance work only
   after S17 is complete. Carry forward the remaining runtime-performance
   proposal and the withdrawn lifecycle-TLS candidate's unresolved failure.
   No speculative optimization or mirror-diff expansion is authorized merely
   by this ordering; existing measurement and approval boundaries still apply.

S17 is owner-closed after the qualified RTC/SENSE repairs and startup
investigation; the broader WELCOME/PIT redesign is declined. See
[S17 closure](../history/M9-T100-S17-win98-startup.md).
CURRENT remains the sole active-work authority. Owner has now separately admitted
S18 investigation/design; see the [ranked findings and estimate](../etc/evidence/softpc/m9-t100-s18-runtime-opportunities.md).
Owner approves implementation of demand-bound snapshot observation; T100 remains open.
