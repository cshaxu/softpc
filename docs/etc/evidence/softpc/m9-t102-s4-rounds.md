# T102 S4 convergence evidence

The [proposal](../../../proposals/m9-xp-minimal-diff-convergence.md) owns the
coverage contract. `m9-t102-s4-files.tsv` freezes all 480 paths at c360b92f;
`m9-t102-s4-points.tsv` freezes 894 U0 identities, not 894 prior approvals.
Payload hashes include a final LF for every added/deleted line. Point identities
survive later alignment changes. Ordinary sources use the accepted selected-arm
projection and CRLF normalization; templates retain every byte. The projection
does not infer that a whole function is unused. Such exclusions require a separate
reachability disposition and are never reported as source reductions.

Reproduce with `node tools/Audit-MirrorDiff.mjs --selected-original-repository
<XP-checkout> --work <existing-disposable-build-directory>`. The revision and
upstream prefix are fixed in the tool. Reference checkout content is not consumed;
Git blobs are. The tool is research-only, never part of compilation or source
generation. The scratch directory receives two disposable comparison files.

## Round 1

Baseline reconciliation: 480 paths, 89 differing, 894 U0, 615 U3,
+3528/-3723 = 7251 lines. An independent disposable Python projection and the
retained Node implementation agree on all counts and all hunk payloads. Two
beginning-of-file deletion anchors in the initial Node report were corrected
from 1 to 0; neither counts nor source bytes changed. The permanent projection
test covers nested excluded arms, elif, line mapping, multiline conditions,
retained comments/whitespace, an added guard and ambiguous/malformed rejection.
No independently removable comment/whitespace-only hunk was found.

Audited declaration group: 19 points, seven files. These are mechanical interface
repairs, not performance optimizations or defensive runtime branches. All nineteen
remain necessary under the current production type and compiler contracts.

| Frozen point | XP incompatibility and actual production requirement | Root cause; coordinated alternative and minimum | Read-only NTVDM64 comparison |
| --- | --- | --- | --- |
| `base/bios/tape_io.c#1` | INT 15h block move passes a `sys_addr *` limit to `retrieve_descr_fields`; Compat writes a full descriptor limit through that pointer. XP declares `word *`, a 16-bit pointer target. The descriptor test covers full limits and adjacent storage. | The declaration disagrees with both caller storage and the decoder definition. Narrowing the decoder/caller would lose descriptor range. The one pointer-type token corrects the contract without a conversion or second decoder. | Same corrected declaration. |
| `base/ccpu386/c_bsic.h#1` | Protected-mode interrupt/task-switch paths call `c_getEFLAGS`, whose actual definition returns `IU32`; the original header leaves these calls with implicit `int`. | Missing declaration, not a missing implementation. Substituting `getFLAGS` loses upper EFLAGS, including VM; moving the declaration to Compat merely relocates the requirement. One declaration is the direct shared contract. Successful compilation with implicit-function warnings disabled is not proof of compatible C types. | Same declaration. |
| `base/ccpu386/cpu4gen.h#1–13` | The four segment setters and nine flag getters are implemented as `ISM32` in `c_reg.c`. The generated header declares `IUH` or `IBOOL`. On the supported x86 compiler these are unsigned int/int versus long, despite all having 32 bits. External core/host consumers use the generated declarations. | Inconsistent original generated interface and implementation. A direct definition/declaration witness uses the actual 13 header lines appended to the actual `c_reg.c`: current passes, XP has exactly 13 conflicting-type errors, in SPC386 and SPC486. Altering the 13 original definitions would exchange the same number of mirror edits; broad typedef changes alter unrelated contracts. Each retained repair changes only the return type. No runtime adapter/state is added. | Peer retains XP declarations and the same distinct typedefs; peer build success alone cannot justify copying them. Recommend independent interface reconciliation, not whole-file copying. |
| `base/inc/sas.h#1` | `zfrsrvd.c` and the actual `ccpusas4.c` owner declare/define `Length_of_M_area` as `PHY_ADDR` (`IU32`, unsigned long). Original `IHPE` is unsigned int. | Directly restoring only this declaration fails the real `zfrsrvd.c` compile in both profiles. Changing the definition and other declarations costs more mirror edits; changing the global pointer-size typedef affects unrelated APIs. One type token matches the existing owner. | Peer retains the same mismatch, including its `PHY_ADDR` definition; no peer edit made. |
| `base/video/ega_read.c#1` | Byte/word read glue returns `IU32`; string read glue returns void. VGA memory handlers call these real implementations. XP's implicit-int declarations disagree with all three. | Type the existing contracts; no duplicate implementation, runtime checks or conversion. Moving declarations to a new wrapper would not remove the requirement. The three return-type tokens are the minimum local repair. | Same corrected declarations. |
| `base/video/ega_writ.c#1` | Word fill must pass all 16 bits to the real IU16 implementation; an IU8 prototype truncates the high byte at the call boundary. | XP prototype contradicts the word handler and implementation. Narrowing implementation or splitting into byte calls changes behavior/performance. One IU8-to-IU16 token is sufficient. | Same corrected declaration. |
| `host/src/nt_graph.c#2` | Five functions are defined static and called before their definitions. Their original forward declarations give external linkage. Real compilation fails on restoration in both profiles; the current source passes. | Compiler/linkage mismatch. Exporting all five private functions instead moves the edits to their definitions without reducing them. Five `static` qualifiers in one hunk match their existing ownership; no added runtime machinery. | Peer retains external forward declarations with static definitions. Treat as compiler-dependent portability, not proof that SoftPC can restore them. |

All seven files were compiled in isolated scratch using production compile-command
entries, in both CPU profiles. These original/current controls are not a new
build path. `sas.h` and `nt_graph.c` fail only in the restored variants. Other
ordinary-source variants compile with the existing permissive flags; their
success is not claimed as proof of interface consistency. The first attempt to
append the entire `cpu4gen.h` to `c_reg.c` also exposed unrelated original
declaration conflicts and was discarded as a group control; the restricted
13-declaration witness isolates exactly the reviewed points and passes current.

Progress: 19 necessary, 875 pending, zero temporary-retention dispositions.
Source reductions: zero points, zero lines. Compat and other non-mirror production
code: unchanged. Audit tooling and its gate are reported separately; they do not
count as mirror reductions. No accounting exclusions were added.
Counted non-product paths are CMakeLists.txt and three audit/check JavaScript
files: +172/-5, net +167 lines. The TSVs are evidence inventories, not product
state or additional source implementations.

Next group: PIC IRET-hook disabling, duplicate snapshot validation/initialization,
and other defensive adapters, with paired production-path controls. Preliminary
PIC tracing finds that restoring mask writes enables hook-depth accounting while
CCPU explicitly ignores the returned hook address. This is not yet a completed
necessity/minimality verdict and remains pending.

Delivery verification: full cached x86 build and unchanged-source repeat passed;
both SPC386 and SPC486 are included. All 182 units passed (zero skips). All 17
checks passed: the cleanup junction selftest first failed with sandbox EPERM and
then passed unsandboxed in owned scratch. No integration run was required for
this tooling/declaration audit, and none is claimed. A further unchanged-source
build rejected the previous timestamp-bearing EXE before final publication.
Both configured publication copies agree; both user INIs are unchanged.
Published `softpc32.exe` SHA-256:
`8c29af66c7922efb37e8166fb6b988de738c8a1c2f1ac881b4d036009ce4dca6`.
The actual Git diff contains no mirror or Compat production change.
This evidence and the tool/gate changes ship together as T102 S4 P1.

## Round 2 partial reductions

Reviewed all added `UNUSED`, `UNREFERENCED_*`, standalone `(void)` parameter
discard and assertion statements in the effective hunk inventory. The complete
parameter-discard hit set is five statements in three points across two files:
`base/system/ica.c#6`, `host/src/nt_sbdsp.c#14` and `#37`. No added assertion
hit was found. Only these five statements are removed.

`base/inc/base_def.h` defines UNUSED as empty on every supported configuration;
lint is an excluded arm. None of the five statements has a producer, side effect,
diagnostic or runtime consumer after preprocessing. They were added to express
unused parameters in the disabled IRET-hook entry and two PCM callbacks. The
actual compiler already accepts these unused parameters. No Compat change,
replacement macro, branch, runtime state or test exception is needed.
Read-only peer sweep found a remaining `UNUSED(unused)` in NTVDM64's audio
implementation, which it can audit against its own macro/configuration. Its
excluded non-NT PIC branch is not a reason to copy SoftPC's implementation.

Isolated current/candidate assembly is byte-identical for both complete source
files in SPC386 and SPC486, using their actual production compile commands.
The PIC entry stays disabled: this does not restore XP hook-mask writes or claim
that the remainder of that difference is necessary. The two audio callbacks
retain their complete existing behavior. Whole-point dispositions remain pending
until their functional remainder is audited; the five removed statements cannot
be used as proof for the surrounding functions.

The PIC boundary now uses `#line 1905` at its original closing brace. Both
preprocessed profiles place `ica_iret_hook_called` at XP line 1909. This corrects
the previous boundary while removing the three empty statements; necessary line
control is excluded under the unchanged statistics policy.

Three points are simplified, zero entire points eliminated. Relative to XP:
+3523/-3723 = 7246 lines, 894 U0 and 615 U3; reduction is 0 points and 5 lines.
Both template trees are unchanged. Compat/non-mirror production net change: zero.
Two tracked mirror production paths change physically by +1/-6 (including the
line-control adjustment); this physical size is not the claimed benefit.
Status remains 19 necessary, 875 pending, zero temporary-retention dispositions.

Full cached build/repeat and old-timestamp rejection passed. All 182 units
passed, zero skips; all 17 checks passed after the same sandbox junction EPERM
was resolved by an unsandboxed cleanup-selftest rerun. Both publications agree,
and user INIs are unchanged. Published EXE SHA-256:
`9eec83e6f17279ace6bab21ba65c382d9db501043d2dae7d87cb7667ba7a3f12`.
The four full-assembly equivalence controls justify no additional behavioral
test for the removed empty statements; this small-five round adds no integration
claim. Deliver as T102 S4 P2.

### Conditional coverage refinement

An independent strict conditional-tree comparison found 14 changed/added guards
in eight files (including two guard additions in video). The inherited selected
body projection does not count conditional directives. They must still receive
necessity review: `m9-t102-s4-conditions.tsv` now records them separately. This
refines proof coverage, not the accepted numerical metric; none is claimed as a
reduction or exclusion. There are 875 pending body points plus 14 pending
conditional records. The root causes and actual supported configurations of
these guards are not yet verified, so no necessity conclusion is imported from
the old statistics. This closes an inventory gap without concealing it in the
894-body-point total.

Next: paired PIC hook behavior, these conditional records, and remaining
initialization/validation candidates. A failed naive restoration is not the end
of the investigation.
