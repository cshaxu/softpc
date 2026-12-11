> Archived on 2026-12-11 after owner acceptance and S22 closure.
> Earlier pending/active statements below are historical; see the
> [closure record](M9-T100-S22-threeway-mirror-audit.md).

# XP, NTVDM64 and SoftPC overlapping mirror audit

Owner admits one integrated audit and, where justified, minimal repair of the
shared XP-relative mirror differences, including the existing SoftPC worktree.
T100 S22 is the next real subtask; the historical S22-labelled C-VID delivery
belongs to S20. S21 remains delivered and awaiting owner acceptance.

## Scope and convergence ledger

Freeze the tracked SoftPC mirror inventory in Windows dir /a/b/s order. For
each retained file identify fixed XP commit a2f6d7c93aa4f11efc51147566d5961c59a8ef89
and the corresponding NTVDM64 host/guest mirror path. Read XP blobs from Git,
not the mutable external checkout. Record NTVDM64 HEAD and each compared
worktree hash; its uncommitted changes are comparison evidence, not an approved
upstream release. The other repository is read-only and not a build dependency.

1. Account for every file: absent peer, identical, exclusion-only, platform
   boundary, shared fix aligned, shared fix divergent, or unresolved evidence.
2. Existing #error bodies are outside semantic review. Do not count their
   removed contents as repairs. Preserve necessary #line in production.
3. Compare active common non-NTVDM bodies against the same XP source. Distinguish
   source-level identity, token equivalence and semantic evidence. None implies
   that two different runtime mechanisms should be forcibly unified.
4. Review every pre-existing uncommitted production/test/configuration/asset
   change. Keep only justified repairs and preserve owner data. No legacy
   snapshot reader or guest binary change is admitted.
5. Record individual shared-defect repair decisions, including counterexamples
   and existing permanent coverage. Restore nonsemantic drift where safe;
   retain necessary platform, ABI, snapshot and lifecycle differences explicitly.
6. Re-scan hashes before delivery. Changed inputs invalidate their prior audit
   result. No whole-domain completion while a file or repair remains unreviewed.
7. Qualify final SoftPC code with dual cached builds, targeted positive/negative
   regressions, full tests, dual EXE publication, actual-diff review and push.
   Report XP-relative and inter-project diff separately from source net lines.

Do not edit NTVDM64, XP, user INI or original external media. Do not use Computer
Use. Preserve in-flight work and do not build concurrently in the same trees.
Scratch owner: S22; build/t100-s22, two-hour jobs, fifteen-minute no-progress
budget and 2 GiB scratch limit. Existing build/threeway-audit is read-only input,
not trusted final evidence. No new generic reconciliation framework is required.

## Owner-ordered first delivery

The owner subsequently prioritizes auditing and delivering all reasonable local
uncommitted changes before continuing the whole-corpus difference report.
P1 therefore qualifies the current convergence changes; it does not claim the
remaining three-way inventory is fully reviewed or that S22 is closed.
The criterion is common XP-defect semantics and minimal original-site repair,
not blind textual equality or importing NTVDM runtime boundaries.

The comparison baseline is NTVDM64 26fb12a10f91c1bd5b3bb312caf103fc96e4cec5
plus the compared working files. No sibling repository is modified. Its dirty
worktree is evidence, not a released upstream revision or a build dependency.

| Current change | Review and retained boundary | Direct evidence |
| --- | --- | --- |
| c_oprnd.h x87 sizes | Original FNSAVE/FRSTOR accesses are 94 or 108 bytes; correct the original limit check, without a second decoder. | Actual instruction/#GP fixture: eight cases per CPU/host combination; old decoder fails four. |
| c_oprnd.h page spans | One macro checks the last page and selects existing virtual byte transfer for a crossing operand; all six x87 widths use it. Matches sibling repair. | Actual #PF and nonadjacent-page fixture: 72 cases per combination, including reads/writes, permissions and poison guard. Old decoder fails. |
| c_oprnd.h bit indices | Signed register bit offsets use existing address_add, preserving address-width wrapping; no implementation-defined negative right shift. Matches sibling expressions. | Independent floor-division model, 288 BT/BTS/BTR/BTC cases per combination; old decoder fails 136. |
| c_debug.c/h, c_main.c, c_tsksw.c | One CPU-owned pending flag separates sticky DR6 status from an unconsumed event. Existing dispatch/reset/continue paths consume it; 386 TSS sets it, 286 does not. Same shared algorithm as sibling. | Real #DB entry and guest handler, 22 task/data/instruction/fault cases per combination; old main dispatch fails 16. |
| mov.c | Existing CR0.WP invalidation is retained, moved to the same original-site placement and spelling as sibling. No new flush or state. | Existing SPC386/SPC486 write-protect tests. |
| ega_vide.c | Read CRTC port from BDA and the vertical multiplier from that same VM's CRTC; restore index. Physical VGA/EGA remain unchanged. | Expanded existing original BIOS/SAS fixture: both CRTC ports and opposite physical/virtual multiplier; old production code fails row assertion, corrected code passes. |
| Compat archive and snapshot image | Serialize the pending bit at its existing CPU-state owner; reject non-boolean data; SCP7 only. No legacy reader. | Checkpoint capture/read/write/restore/reset coverage and current-format asset roundtrip on both hosts. |
| CPU IRQ acknowledgement test | Keep boundary coverage for rejected, zero and 255 vectors. Restore the proposed extra production temporary: existing `(IU16)-1` check already works. | Old and current production both pass, unlike the four negative defect controls. |
| CMake and new tests | Four fixtures reuse original machine, DEBUG execution and exception paths; each runs SPC386/SPC486 on both host widths. | Optimized builds retain assertions; no production test-only API or new execution counter. |

Negative controls replace only the reviewed old objects in private test archives,
never the reusable product archive. x87 controls replace both c_main and zfrsrvd,
since the latter owns the NPX decoder. The #DB negative control retains the new
event producers but restores old main dispatch: it proves the old sticky-status
decision is wrong, not an all-old-machine comparison. Every old failure returns
normally with an explicit failed assertion count; no timeout is treated as proof.

### Existing asset audit

The supplied snapshot is 18,700,036 bytes, SHA-256
`e055c2f99d1f7d98001634c8dfea611c9e00a30f4f14e541360e346f2164e893`.
The committed input still used SCP5. An independent byte comparison proves the
entire conversion consists of: SCP7 identifier; core section length plus four;
zero pending flag inserted at byte 17,830,178; quick-event remainder 499 counts
to 4,990 microseconds at the corresponding device field. All other bytes match.
The timing conversion belongs to the already adopted S21 time-domain schema;
the extra flag belongs to this repair. Both current x86/x64 image readers decode
the asset, and the actual writers reproduce every byte. This is format/content
proof, not a new claim of guest desktop acceptance.

### Remaining audit boundary

The frozen inventory has 476 SoftPC mirror files, 468 with a same-path sibling
counterpart. Inventory token/exclusion categories are screening, not semantic
approval. Subsequent review must finish the per-file disposition before any
whole-corpus completion claim. In particular, reset BOP return adjustment and
offscreen scroll initialization remain separate candidates, not P1 changes.
Existing SoftPC-only snapshot, native-width GDP and host resource lifecycle
changes must not be erased merely to match NTVDM64's different consumers.

## P1 qualification and self-review

Final cached Release qualification on 2026-12-11 passes 424/424 registered
cases without retries or skips: 204 background and eight desktop/audio/package
cases on each host width. Both SPC386 and SPC486 unit variants run; product
and integration use SPC486. The x86 background/native runs take 95.55/13.60
seconds; the x64 native run takes 12.20 seconds. The four negative controls
fail on both CPU variants and both hosts as expected; x87 page controls fail
48/72 each. Both current-format asset roundtrips pass separately.

All 540 compiler warning occurrences in this incremental full build originate
in preserved mirror headers/code; none originates in shared components, new
tests or other standalone sources. They are not represented as warning-free
mirror builds. Documentation governance, mirror manifest and all shared gates
pass. Final source review confirms one original decoder, one pending-event
owner, no legacy snapshot reader, no polling, no new guest/product special
case and no shared-eight-tree change. XP and NTVDM64 remain read-only.

| Published artifact | SHA-256 | Embedded compiler time (Pacific) |
| --- | --- | --- |
| softpc32.exe | 474337817c6c384445b76eba7d3cf0c7cf16ab5dba813485688327bff5321563 | Dec 11 2026 11:15:00 |
| softpc64.exe | 9f72c444b4b39ffeeafbbd3d7aeb2582db5ee0e91c7e88d79367e646ef23343b | Dec 11 2026 11:17:00 |

Publication uses the existing transaction and verifies destination digests.
The timestamp gate is repeated against the actual published files, not just
candidates. The package INI and external running guest instance are untouched.

Accounting against 684c3afe, using `git diff --numstat` after including the new
fixtures: production ten files +66/-27 (net +39); tests seven files +525/-13
(net +512); root CMake +40/-3. The four new fixtures account for 463 test lines.
The mirror subset is seven files +60/-25 (net +35). These are local patch
counts, not XP-relative reduction claims.

Against fixed XP, comparing LF-normalized blobs with Git's default line diff,
the seven touched mirror files increase added lines by 47 and deleted lines
by 12: 59 more changed lines including required line controls. Existing
excluded bodies are unchanged, so their constant contribution cancels.
The CRTC correction changes no XP-relative added/deleted totals. This batch
accepts proven shared bug fixes; it does not claim to reduce total XP diff.

The sibling HEAD advanced during qualification to
21c171e43934c214d0b9ee87ef242dc6a9c3a114. Rehashing all seven compared
source files confirms their bytes are unchanged from the frozen review.
Their raw SHA-256 identities follow; SoftPC identities are fixed by this P
commit and its updated mirror manifest.

| Sibling relative path | SHA-256 |
| --- | --- |
| base/ccpu386/c_debug.c | cf9871f6164616c27edf882ace815673b944633a5d8b4b4e857efe3918a211dd |
| base/ccpu386/c_debug.h | 4403cf357ff796b913158b5c0cad4b531e5df9e067102a924ebc5b382cfda52e |
| base/ccpu386/c_main.c | d61ff03187bf44fbf0e69f2fba0bb6a885bcc3d437a1219289bc91d0269d0f9c |
| base/ccpu386/c_oprnd.h | 5c75d5cb305a250796f8dac684367001ded6bfc237c91315f3fdff1982085d4f |
| base/ccpu386/c_tsksw.c | e7e1b826fce7851aa68140abd8fa0b24cff2d8e7041e643c502ae195618d66d2 |
| base/ccpu386/mov.c | a102e4630896db7b0cd748e3db58f7e5be32a02c4157ddef41d6a9babaa78fc9 |
| base/video/ega_vide.c | 6b82190ebdaec66fbea807e0475d0841b14d0aada82a35bcc551cf08aec11cd9 |

P1 is a bounded local-change delivery. It is not whole-corpus convergence,
NTVDM64 qualification, or fresh DOS/Win3.1/Win95 manual acceptance. S22's
remaining difference audit and T100 stay open.

## P2 owner-approved mirror scaffolding cleanup

Owner approves verifying the formatting-only candidate list, removing
meaningless differences and redundant line controls, retaining compact excluded
bodies, and providing read-only alignment recommendations to NTVDM64.
Baseline is d20d69d2. This is not permission to change a selected branch, an XP
original directive, or a functional repair. No rules file or sibling is edited.

The fresh screening compares all tracked mirror peers after newline
normalization and removal of comments, whitespace and complete #error/#line
lines; strings and other tokens remain. It finds 61 candidates, rather than
reusing the unverified historical count of 57. This screening does not prove
preprocessing equivalence, since line boundaries, macro spacing and supported
configurations still matter. The finite candidate list and each actual removed
directive are retained with this delivery's evidence.

The same-class sweep covers all tracked mirror files. Only two deletion forms
are eligible: numeric local #line followed solely by whitespace to EOF, or
followed solely by whitespace and another numeric #line. The latter effective
directive is retained. XP-original directive spellings are conservatively
protected. Apparent identity mappings are not removed: preceding conditionals
can change which #line is active. No retained source, exclusion condition,
diagnostic message, original comment or meaningful repair explanation changes.

Qualification: cached dual builds, exact object comparison excluding the
mandatory timestamp object, mirror/documentation gates, and fresh dual EXE
publication. Unchanged runnable objects do not require repeating P1's 424-case
runtime suite; any nonmetadata executable difference must be investigated and
qualified before delivery. Preserve S22's continuing comparison material;
remove finished P2 temporary objects/evidence after promotion. S22 remains open.

P2 completes that bounded cleanup: [candidate dispositions, all 73 removed
directives and delivery proof](../etc/evidence/softpc/m9-t100-s22-line-cleanup.md).
Production is +0/-73 in 55 files; no test changes. XP-relative added differences
fall by 73 with deleted differences unchanged. The 54 available same-path
NTVDM64 comparisons fall by 72 lines. Dual full builds and 8/8 scoped gates
pass; 1,776 non-timestamp objects are byte-identical. Dual EXEs are published.
The fresh candidate screen has 61 files; it is not a claim of 61 equivalent
preprocessor programs. NTVDM64 alignment advice is read-only. S22 remains open.

## Owner-accepted P2 and continuing source audit

Owner accepts P2 and requests individual remaining-boundary and shared-repair
explanations before further changes. [Remaining audit and minimal proposals](../etc/evidence/softpc/m9-t100-s22-remaining-audit.md)
records the refreshed inventory, necessary runtime boundaries, asymmetric
repairs, equivalent repairs, and explicit dynamic proof still required.
This continuation changes no production source, test, artifact or sibling.

## P4 approved local repairs

Owner approves F1/F2 together as one small delivery. Production plan: two
CPU_40 reset compensation guards and one initialized scroll result (+3/-3),
no new ABI/state/schema. Extend device_contract_smoke and vga_frame_smoke
through their real BIOS/controller entry points; run old-code negative controls
and corrected tests on x86/x64, cached dual builds, affected App tests and
repository gates. Publish both EXEs, review actual diff, commit and push.
No full desktop/audio suite is claimed by this small delivery. Keep the scope
within S22; do not close the broader audit or edit NTVDM64.

P4 implemented and verified: [same-fixture evidence, scope and published
hashes](../etc/evidence/softpc/m9-t100-s22-p4-reset-scroll.md). Old code fails
both new assertions on x86/x64; corrected code passes each architecture's
79 affected tests/gates. Production +3/-3, tests +58/-0; no public-eight or
snapshot change. Both EXEs are published; await acceptance of this P.

Owner requests another independent scan. The [post-P4 rescan](../etc/evidence/softpc/m9-t100-s22-remaining-audit.md#independent-rescan-after-p4)
refreshes all 476 files, confirms actual NT worker membership/width, separates
165 in-progress text-only peer changes, and adds the explicit 13-declaration
consistency recommendation. No further SoftPC production repair is established;
remaining dynamic proof obligations are preserved. This is an audit-only P.

## P6 video glue declaration correction

Owner request: "好，请你在同一个S任务里面修复，跑小五件套。"
The approved finite scope is three explicit return types (IU32, IU32, void)
in ega_read.c and IU8 to IU16 for fill_word_ev_glue in ega_writ.c. Preserve
the original spacing and CRLF, all function bodies, callback tables, IPT/IFN
and ANSI configuration. Keep XP's local ega_read_dot declaration in video.c;
do not modify egavideo.h or introduce an ABI header. NTVDM64 is read-only.
Baseline a4634d5e; production expected +4/-4, no new tests or state. The actual
definitions establish declaration consistency, not a reproduced WORD truncation
or guest fault: current IPT parameters expand to (). Use existing App/video
tests and gates on both cached architectures, publish both EXEs, review the
exact diff, commit/push only task files and await acceptance. No full desktop
or audio acceptance is claimed by this small delivery.

Owner subsequently defines small = full cached build/publication/all unit
tests/commit/push, medium = small plus targeted integration, large = small
plus all integration; explicitly requests these rules in EXECUTION.md and
selects medium for P6. This supersedes the earlier affected-test-only plan.
Run all unit-labelled tests (including vga_frame_smoke), all checks, and the
runtime_smoke/runtime_restart_boot_smoke integrations on both architectures.
These exercise composed Machine execution and boot/frame delivery; there is
no integration test named video. No new runtime-fault reproduction is claimed.

P6 completes medium delivery: both full cached builds, 182/182 unit tests,
15/15 gates and 2/2 integrations per architecture, transactional dual EXE
publication, timestamp/hash proof and actual-diff self-review. See the
[delivery evidence](../etc/evidence/softpc/m9-t100-s22-remaining-audit.md#p6-video-glue-declaration-delivery).
Production and incremental XP diff are +4/-4; tests unchanged. Await acceptance.

## Follow-up investigation: playing-MIDI snapshot restart

Owner asks why the supplied playing-MIDI Windows 95 snapshot restarts shortly
after load while the adjacent ordinary-desktop snapshot does not. This is a
read-only runtime investigation, not permission to implement a timer repair or
change snapshot compatibility. Use isolated build scratch, overlay media and
CLI/debugger control; preserve original snapshots, disk and user configuration.
Evidence is recorded in the [restart investigation](../etc/evidence/softpc/m9-t100-s22-remaining-audit.md#playing-midi-snapshot-restart-investigation).

## P7 redundant capture guards

Owner approves reducing the audited diff: remove exactly the two-line null
return in each of capture_dma, capture_cmos, capture_fdc and capture_ppi.
All production consumers pass member addresses after archive_capture checks
its archive; direct tests pass concrete local objects. These internal void
capture functions have no optional-null operation. Keep outer validation and
all restore/content checks. Baseline 83376536, source +0/-8 in four files;
no new interface, state, test or NTVDM64 edit. Update only their local manifest
hashes. Qualify dual full cached builds, all unit tests/gates and transactional
publication, then review and push one P. This does not close S22 or T100.

P7 verification: both full cached Release builds passed; each architecture
passed 182 unit tests and 15 gates, 394 executions total without retries or
skips. No integration suite was run for this small delivery. Existing capture
and checkpoint tests exercise the four valid-object paths. Exact reconstruction
from HEAD plus the four deletions confirms no other production-byte changes
after newline normalization; original CRLF is retained. Source +0/-8, tests
unchanged. Against pinned XP, Python difflib line comparison reports the four
files at +579/-502 before and +571/-502 after: eight fewer added lines, no
increase in removed original lines. This is not whole-mirror convergence.

Publication transaction and actual-destination timestamp verification passed:

| Artifact | Compiler timestamp | SHA-256 |
| --- | --- | --- |
| softpc32.exe | Dec 11 2026 12:44:34 | 10321cd5ba202215069d9d943872ff4ab3aa4b0a7a3907c96b85af4c78e95fe4 |
| softpc64.exe | Dec 11 2026 12:45:31 | 33b92c540cab011132e392849e0ee438bfd38ed52d4ec4af80dacd013bd1a38d |

The user INI hash is unchanged. Self-review retains the archive-level null
check and every restore/content check; no new branch, ABI, state or test was
added. The finite approval covers only these four void capture guards; other
candidate guards remain unchanged. Remove only P7-owned completed scratch;
preserve ongoing S22 comparison material. S22 and T100 remain open.

## P9 calibrated event snapshot handoff

Owner approves: implement the minimal P8 design in S22, reuse existing
calibration, add no fixed multiplier or second timing path, retain no old
snapshot compatibility, add necessary tests, complete large-five delivery,
self-review and report actual mirror diff before owner acceptance.

The finite scope is quick_ev.c/h, device archive serialization, snapshot format
identity, and the two existing queue/checkpoint tests. All four conversion
parameters remain owned by quick_ev.c. Restore commits them only after queue
validation/allocation and before converting the pending delay; existing
rebaseline discards stale samples. Live execution, PIT and MIDI are unchanged.
The format adds sixteen device-section bytes and accepts SCP8 only.

See the P9 section in the [remaining audit](../etc/evidence/softpc/m9-t100-s22-remaining-audit.md)
for negative-control, full regression, live replay, mirror counts and limits.

## P10 XP-relative redundant guard reduction

Owner approves only the 28 points with measured fixed-XP diff reduction, main
worktree execution, small-five delivery and independent commit/push; preserve
the other session. Baseline 4a187af0, after P9 committed and released the shared
worktree/build trees. No code is moved into Compat. Mirror source size is not
an acceptance criterion; non-mirror production changes are zero. Keep the ten
zero-XP-line-benefit points unchanged. No new tests, ABI or runtime path.

The finite ledger below uses audit-baseline 1263a786 line numbers; P9 shifts
quick_ev locations. Its new calibration validation remains intact.

| Mirror path | Approved audit lines | XP added-line reduction |
| --- | --- | --- |
| base/comms/com.c | 2264, 2289, 2333 | 3 |
| base/comms/printer.c | 808, 833, 851 | 3 |
| base/disks/fdisk.c | 1901, 1955 | 4 |
| base/disks/fla.c | 261 | 1 |
| base/keymouse/keyba.c | 2351, 2383 | 2 |
| base/keymouse/mouse.c | 106, 127 | 2 |
| base/system/at_dma.c | 1080 | 2 |
| base/system/cmos.c | 1184 | 2 |
| base/system/ica.c | 1991, 2040 | 4 |
| base/system/quick_ev.c | 1078, 1102, 1198 | 9 |
| base/system/timer.c | 2595, 2634 | 3 |
| host/src/nt_sbdsp.c | 447, 491, 493, 604, 612, 616 | 7 |

Archive-level checks and member addresses establish state/output-ID validity;
queue allocation and concrete callbacks establish buffer/function validity.
Keep all capacity, content, membership and allocation checks. The timer state
ID helper already returns zero for an unmatched/null function. DSP private
callers establish status/armed/rate preconditions; PCM enqueue caps accepted
frames and never reports OK with zero accepted on a nonzero request. Retain
actual host statuses and backpressure handling. No test-only fallback is added.

Verification: both full cached builds, all unit tests and checks, existing
checkpoint/device/sound coverage, exact actual-diff review, publication and
fresh compiler timestamp verification. Report XP-added and XP-deleted counts
separately; the compared original is pinned XP Git blobs, never a build input.

P10 delivery verified: both full cached builds passed; all 182 unit tests and
15 gates passed per architecture (394 successful test executions, no retries
or skips). This small delivery does not claim integration-suite execution.
Native Git LF-normalized diff against XP commit
a2f6d7c93aa4f11efc51147566d5961c59a8ef89 measures the twelve touched files:
XP-added lines 3673 -> 3631; XP-deleted lines 7468 -> 7468. Other mirror files
are unchanged, so the global incremental reduction is 42 XP-added lines.
Non-mirror production and tests are unchanged. Actual patch review confirms
all 28 approved points, ten excluded points retained, and P9 calibration
validation/serialization/handoff preserved. Manifest hashes match the files.

Transactional publication and object/stamp/EXE timestamp checks passed:

| EXE | Compiler timestamp | SHA-256 |
| --- | --- | --- |
| softpc32.exe | Dec 11 2026 13:15:16 | 24cf4a25ebafe0018437d44f0a0e84a72a3a40d4bebab2e051b8956971e3deab |
| softpc64.exe | Dec 11 2026 13:16:34 | 1c6ac961a7ffd3f24d8207888916120fe4c27ba92a21c4821d73af97ca434af3 |

Published INI SHA-256 remains
403b1e1b8b728fb83f2bbf18ff08cbf5696f20a87f580d75caad482905ffd8aa.
Remove only completed P10 scratch; preserve other sessions' scratch and work.
Await owner acceptance; S22 and T100 remain open.