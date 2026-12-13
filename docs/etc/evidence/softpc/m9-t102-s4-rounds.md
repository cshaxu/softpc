# T102 S4 convergence evidence

The [proposal](../../../history/M9-T102-S4-mirror-convergence-proposal.md) owns the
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

## Round 3 PIC hook capability

Frozen `base/system/ica.c#6` is now represented by the existing
`host_valid_iret_hook()` capability definition, not a rewritten control body.
The selected non-NT `ica_iret_hook_control` is restored exactly to XP text.
No new macro, wrapper, dispatch route or capability state is introduced. The
predecessor ID remains in the ledger so moving the necessary decision cannot
make coverage disappear. The original deleted body hash remains a frozen fact.

The actual chain is timer/keyboard initialization -> hook mask setup ->
CCPU `ica_intack` -> `ica_iret_hook_needed` -> incremented `isr_depth`.
CCPU explicitly ignores the returned hook address and never calls
`ica_iret_hook_called` on guest IRET. Original PIC `ica_scan_irr` rejects a line
after MAX_ISR_DEPTH=3. Therefore XP's TRUE capability is false for this backend.
This is the causal requirement; an old approval or test assertion is not its
proof. The original host capability gate can prevent creating these bookkeeping
entries while preserving the original mask-control function.

An isolated IRQ fixture booted through the real ROM, retained its IRQ0 handler,
and counted actual deliveries through an INT 1Ch callback. It made eight explicit
IRQ0 requests and executed 256 guest instructions after each. The same fixture
was linked to three otherwise identical archives for each supported CPU:

| Variant | SPC386 | SPC486 |
| --- | --- | --- |
| Current disabled control entry | Eight deliveries, hook depth always zero; pass. | Same. |
| Restored XP control, original TRUE capability | Depth 1,2,3; fourth request leaves callback counter at 3; assertion failure. | Same deterministic failure. |
| Restored XP control, FALSE capability | Eight deliveries, depth always zero; pass. | Same. |

These were completed failures, not timeouts. The fixture does not directly call
an IRET callback to simulate missing CPU behavior. The permanent IRQ regression
now requires eight actual deliveries, and the existing SPC386 fixture loop also
builds/runs it. Diagnostic-only state prints from the experiment are not retained.
Both preprocessed profiles place the following original hook function at XP
line 1909; the restored body no longer needs the local closing-brace #line.

The only actual callers enabling masks are timer and keyboard initialization.
No production caller disables them or consumes `ica_iret_hook_needed` outside
`ica_intack`; NT sound call sites are commented out. The original stale-hook
tick still has its own purpose, but without a producer of nonzero depth it has
no entries to age. Snapshot restore does not need a new field: initialization
recreates the same mask and no new guest state is introduced. Existing PIC
archive and startup tests remain required. Implementing CPU hook tracking or
changing each initialization caller would be a larger and unnecessary repair.

The necessary adaptation is now one TRUE-to-FALSE token at the original
capability gate. It replaces six deleted original body lines with two changed
lines: net 0 U0 points and -4 diff lines. This is a causal capability correction,
not a new macro concealing project code. NTVDM64's NT-specific hook path is a
different host contract; this standalone result is not permission to change it.

This round uses the large five because PIC capability selection must preserve
startup and snapshot behavior.
The initial full-unit run passed 182 cases but the newly added SPC386 IRQ target
faulted: it was omitted from the existing assertion/firmware and mock-audio
target lists. Its compile command still had NDEBUG without UNDEBUG, removing
assert-wrapped fixture initialization; its link also lacked firmware resources.
Registering it alongside the other CPU clones fixes the test boundary. This is
neither a product counterexample nor a passed test. All eight SPC386 clone
compile commands were checked for enabled assertions; the full delivery is
repeated after the registration fix.

Final delivery: full cached x86 build/repeat, timestamp freshness and stale-EXE
rejection, both publications, all 183 units, all 15 integrations and all 17
checks passed. Tests had zero skips. The cleanup junction selftest required its
documented unsandboxed rerun after sandbox EPERM. Both user INIs are unchanged.
Published EXE SHA-256:
`ae3afaf6bbede6db71b07adc4d8a0e2c4c69a325618a78baf8150a1a6bc7b196`.

Reviewed one remaining adaptation in one mirror file and its production chain.
Restored one old point, introduced one smaller necessary replacement: net zero
U0 points, four fewer lines. Remaining: 480 paths, 89 differing, 894 U0,
614 U3, +3524/-3718 = 7242 lines. Cumulative reduction from S4 entry is nine
lines and zero U0 points. Twenty body points have current necessity evidence;
874 body points and 14 conditional records remain pending. No new exclusion
or temporary-retention disposition was used. The changed tracked code paths
are one mirror file (+7/-2), one test (+10/-4), and CMakeLists.txt (+3/-3).
Compat/non-mirror production net change is zero; the test net is +6 lines.

Next: audio command/snapshot field invariants and redundant transfer checks.
In particular, verify the low-byte intermediate field before removing its
downstream size check; a direct test-only assignment of an impossible block
size is not production evidence. The 14 conditional records stay in coverage.
No full semantic no-reduction scan has yet qualified toward final closure.

## Round 4 DSP block length invariant

Reviewed the length checks within frozen `host/src/nt_sbdsp.c#39` and `#65`.
Both contain other adaptations, so these partial findings do not certify their
whole hunks. Their ledger disposition remains pending with this proof attached.

The production chain is SB port write -> `DspWrite(BYTE)` -> one of three
first-byte states storing `blockSize` -> the corresponding second-byte state
forming `SBBlockSize = blockSize + (data << 8)`. The only other live writers are
initialization/reset (0x7ff) and device snapshot restoration. Repository-wide
assignment search found no additional production writer. XP has the same
8-bit command input and does not have the added transfer-size rejection.

The snapshot boundary previously admitted `blockSize` through 0xffff even
though it is a saved low byte. That permits restoration to manufacture a state
the command parser cannot generate. Keep the existing boundary check but use
its actual 0xff limit; remove the downstream `SBBlockSize >= sizeof(DspBuffer)`
check from `DmaDataToDsp`. A valid command or restored state now always yields
0..65535 and therefore 1..65536 transfer bytes in the existing 65536-byte array.
No check is moved to a new layer, and no new branch, state, format or conversion
is introduced. All legitimately captured snapshots already satisfy the bound.

The original transfer routine is not transplanted wholesale: it owns a different
NT audio threading/buffer protocol. The narrow original behavior under test is
absence of this extra length rejection. Both supported CPU profiles used private
archives replacing only nt_sbdsp.c and the real device-contract fixture:

| Control | Commands, DMA and valid archive cases | Invalid saved low byte |
| --- | --- | --- |
| Current | Pass on SPC386 and SPC486. | Incorrectly accepted; rejection assertion fails on both. |
| Remove downstream guard only | Pass on both. | Still incorrectly accepted; same failure on both. |
| Correct existing restore limit and remove guard | Pass on both. | Rejected on both; the original live parser still completes and round-trips. |

Each rejection failure completed at the intended assertion, not by timeout or
an out-of-bounds transfer. Valid archive cases now include block commands with
0x0000 and 0xffff, saved after each prefix, alongside existing write/read and
other parser states. Existing command tests retain 32-, 700- and 65536-byte PCM
transfers, wrapping addresses and DMA masks. Remove only the test that directly
assigned an impossible 65536 to the private block-length global to justify the
old guard. This is replaced by a test at the real snapshot boundary. The first
isolated fixture compile lacked its original parent include directory; adding
that directory to the disposable compile command resolved it without a product
change. No external reference is a fixture or build dependency.

Read-only NTVDM64 comparison finds no downstream block-length guard and no
SoftPC snapshot restoration interface. The removal aligns this transfer behavior;
the stricter SoftPC restore contract has no peer endpoint to synchronize. Moving
the command parser to Compat would duplicate device ownership and cannot justify
another path. The unrelated DMA-count checks are original XP decisions and were
not removed as if they were added defense.

The full projection is 480 paths, 89 differing, 894 U0, 614 U3,
+3523/-3718 = 7241 lines: one fewer added line, zero net U0 points. S4 cumulative
reduction is ten lines, zero net points, with no exclusion or accounting change.
Two partial sites in one mirror file were reviewed; 20 body points remain fully
proved necessary, 874 pending and no temporary retentions. The 14 supplementary
conditional records remain pending. Mirror source changes are +1/-2; the one
test changes +8/-3. Compat and other non-mirror production code change by zero;
test code nets +5. Full snapshot integration is included in this delivery.

Delivery passed: full cached x86 build and unchanged-source repeat; both
publications; 183 units, all 15 integrations and 17 checks, zero skips. The
cleanup selftest's sandbox junction EPERM was resolved by its isolated
unsandboxed rerun. The first stale-EXE probe supplied the source directory
instead of the binary directory for build.stamp and was inconclusive; the
corrected invocation reached the intended "Published EXE does not contain this
build timestamp" rejection. No product timestamp logic changed. Both user INIs
retain their pre-run hashes. Published EXE SHA-256:
`99330e89bdd90965abcb521e53257650e997d987ca2cb0eaeba22cae70cc3ef3`.

Next: the two added V7VGA guards, verifying every actual producer configuration
and complete translation-unit output before removal. Remaining conditional
controls and all pending body points stay in scope; this local reduction does
not count as a complete no-reduction scan.

## Round 5 redundant video conditions

Reviewed supplementary records `base/video/vga_vide.c@146` and
`host/src/nt_graph.c@1569`, plus the trailing blank line of frozen body point
`host/src/nt_graph.c#5`. Removed the two added V7VGA wrappers and the extra
blank line; neither enclosed functional repair is removed or certified by
this round. The body point remains pending.

The production source lists put both files solely in softpc-machine-devices.
Its target always defines V7VGA, independently of Release optimization. The
SPC386 test archive copies those definitions and removes only SPC486. All four
actual compile commands contain V7VGA. A source/build/test search found no
direct include or separate fixture compilation of either C file. Therefore the
added conditions select the same body for every supported producer and have
no consumer requiring an alternate path. Keeping the existing build contract
restores their unconditional shape without adding a macro or configuration.

Four whole-translation-unit assembly comparisons, before versus candidate,
are byte-identical. For both CPU profiles the vga_vide assembly SHA-256 is
`8314c8442d5ce06878b4cc0640e9635ca90e796924a338950fb40c4008db646d`;
nt_graph is
`92bb687a9b19bcbcc025f65d82691ce9a4940cc6eb4871a00a1e477edc10850a`.
The V7 DAC register sequence and high-graphics width calculation are unchanged.
No runtime or test compatibility layer is added.

Preprocessed diagnostic mapping also exposed an existing five-line drift:
the original nt_graph text-mode comparison is XP line 1944, but current
expansion mapped it to 1949. A single #line 1940 before the original resize
comment restores that comparison to 1944 and the following graphics comparison
to 1963 in both profiles. vga_vide's table switch remains at XP line 161 through
its existing control. This necessary line compensation is not a diff saving.

NTVDM64 already has the same unconditional width calculation and #line 1940.
Its vga_vide still has the wrapper and an added rationale comment. Its supported
configuration set must be checked independently before adopting this wrapper
removal; no peer source was changed. The inner DAC and width repairs remain
separate necessity questions, not proven by assembly equivalence of wrappers.

Selected-body totals are now 480 paths, 89 differing, 894 U0, 614 U3,
+3522/-3718 = 7240 lines. This round reduces one body line and zero body points.
Separately, two of the 14 supplementary condition records are restored,
removing four directive lines; 12 remain pending. Do not add those four lines
to the inherited body statistic. Cumulative body reduction is eleven lines,
zero net U0 points. Fully proved body points remain 20, pending 874, temporary
retentions zero. Physical tracked source changes are +1/-5 across two mirror
files; Compat, non-mirror production and tests have zero code change. Existing
tests, rather than tests mirroring deleted preprocessing directives, validate
this equivalent-source delivery.

Small-five verification passed: full cached build/repeat, fresh timestamp and
stale EXE rejection, both publications, 183 units and 17 checks. Zero skips.
The cleanup junction selftest again required its isolated unsandboxed rerun
after sandbox EPERM. No new integrations were needed for byte-identical code;
P4 remains the latest all-15 integration result. Both INIs retain their hashes.
Published EXE SHA-256:
`2c7608ff48e93e2aa9d08ae4d25044439b8985990b96dba562724c24b458576b`.

Next: CPU/PIC enum selection and BIOS conditional contracts, then remaining
initialization and validation candidates. No final no-reduction scan is claimed.

## Round 6 BIOS return offset

Reviewed `base/bios/reset.c@483` and `@547`, the two supplemental BIOS conditions.
Both now match XP. Their necessary effect is represented by the existing host
contract HOST_BOP_IP_FUDGE, corrected from -2 to 0. The new body identity
`host/inc/host_def.h#S4-P6-BOP` explicitly succeeds both conditions. It is added
to the frozen ledger rather than silently assigning it an old ordinal; all
original 894 IDs and hashes remain intact. This is a source change, not an
exclusion or redefinition of the accepted projection.

CCPU advances the instruction pointer before dispatching either supported BOP
encoding (c_main.c's C4 and D6 paths), then invalidates its host instruction
pointer. The reset handler consumes guest return CS:IP from the BIOS data area
or the block-move stack. There is no post-handler addition of two to compensate.
Thus the NT host value -2 is wrong for this backend. The previous repair repeated
that knowledge at both callers. No other production use of HOST_BOP_IP_FUDGE
exists in the repository; both CPU profiles use this same CCPU/BIOS contract.

Private-archive controls kept all other product code and the real ROM fixture:

| Variant | SPC386 | SPC486 |
| --- | --- | --- |
| Current CPU_40 exclusions, host -2 | ROM/reset cases pass. | Pass. |
| XP conditions, host -2 | Actual reset return-address assertion fails. | Same failure. |
| XP conditions, host 0 | ROM/reset cases pass; entire reset.c assembly equals current. | Same. |

The cases exercise BLOCK_MOVE, JMP_DWORD_NOICA and JMP_DWORD_ICA through the
real CMOS and keyboard receivers and reset body, checking return address,
stack adjustment and shutdown-byte clearing. Their expected CS:IP is the guest
supplied value, not a compensating test expectation. Whole-unit assembly identity
also covers the real CPU/BOP callers beyond the direct reset fixture. The first
disposable compile bypassed the existing BIOS include shim and enabled LIM;
it was rejected and corrected to preserve that shim's existing LIM exclusion.
No production include selection was changed to obtain the passing controls.

No new macro, dispatch branch, wrapper or guest state is introduced. Correcting
the existing host offset is the single source of this capability; defining
CPU_30_STYLE instead would select an explicitly unsupported host CPU branch.
The two original expressions and original conditions now execute with the proper
host value. Moving another override into Compat would duplicate the same constant
without reducing the required host contract. NTVDM64 currently retains both
CPU_40 exclusions and -2; the same consolidation is a candidate only after its
own backend/return-path controls, never by copying this conclusion blindly.

Separately tested supplemental `base/inc/ica.h@87`: removing its CPU_40 guard
while retaining the rest of the current code makes actual c_main.c compilation
fail in both profiles with duplicate switch values. The legacy header macro
CPU_HW_INT=0 collides with cpuint_c.h's hardware-event enum=2 and reset enum=0.
This is an actual CPU dispatcher conflict, not an impossible-state check.
NTVDM64 uses a combined !CPU_30_STYLE && !CCPU condition instead. The common
shape and minimum-placement comparison remains pending; this partial proof is
not yet marked as a complete necessity review of the condition.

Body accounting increases honestly by one point and two lines to 895 U0,
615 U3, +3523/-3719 = 7242 lines (480 paths, 89 differing). The supplementary
condition ledger separately restores two points/four changed directive lines.
Across both already-recorded categories, this round removes one actual adaptation
point and two diff lines. Do not report a decrease in the inherited body count.
The initial S4 body baseline is now reduced by nine lines with one extra body
point; four of the original 14 conditions are restored, ten remain pending.
There are 21 necessary body identities, 874 pending and no temporary retentions.
Two complete conditional contracts in two changed files were reviewed, plus
the partial PIC condition in a third file. Source changes are +3/-3, with no
Compat, other non-mirror production or test code change. Existing reset tests
provide the direct regression; the full integration suite is run for delivery.

The matching reset.c assembly SHA-256 for both profiles is
`8a59e98b07afb49bd8a18f06d4e9590e976767134142bb29f2412e0e8663e70b`.
The first delivery completed its full build but was externally interrupted
during the repeat; it is not counted as completed verification. Process
inspection confirmed no surviving owner job before restarting delivery.

Follow-up PIC shape controls completed independently: the peer's combined
condition produces byte-identical complete c_main.c and platform.c assembly
on both profiles. This establishes the next candidate without changing P6's
production scope. The current nested guard remains pending until that candidate
is implemented and verified in its own delivery.

Final delivery passed: full cached build/repeat, timestamp negative control,
both publications, 183 units and all 15 integrations. Thirteen checks passed
initially; four Node-based checks could not start because an external runtime
update removed the executable referenced by CMake's cached
SOFTPC_NODE_EXECUTABLE. Removing only that cache entry and reconfiguring selected
the installed tool. All four reran successfully, completing 17 checks without
remaining skipped coverage. No product source or compiler cache was changed
to resolve the environment issue. Both INIs retain their pre-run hashes.
Published EXE SHA-256:
`16b581eb718231425818a27f4311e91cecfd5e632ae2b8b725a8cbc279742593`.

Next: implement the common PIC condition and verify the remaining conditional
contracts. The whole mirror remains under audit; no final scan or closure is claimed.

## Round 7 common PIC condition

Completed supplementary `base/inc/ica.h@87`: replace the nested CPU_40 exclusion
with the peer's `#if !defined(CPU_30_STYLE) && !defined(CCPU)` at the original
condition. The frozen record retains its starting identity and condition text;
this paragraph traces its current placement. Original diagnostic controls are
retained. NTVDM64 is unchanged.

The actual CPU dispatcher uses CPU_HW_INT=2 from cpuint_c.h; legacy ica.h
defines the same name as the bit index 0. Restoring that legacy branch makes
c_main.c's hardware-event case collide with CPU_HW_RESET=0, as demonstrated by
real compile failures in both profiles in round 6. The hardware acknowledgement
regression enters through actual host_set_hw_int and consumes/distributes
vectors -1, 0 and 255, so an integer cast or renamed private caller constant is
not a valid replacement for the shared contract. Changing include order cannot
make a macro and distinct enum of the same name coexist at the consumer.
Removing the header would lose the PIC declarations and require new copies;
defining CPU_30_STYLE selects an explicitly unsupported host CPU branch.

The combined expression excludes precisely the CCPU legacy-map conflict without
a new macro, wrapper, state or dispatch path. Every actual compile-command entry
was checked: none defines only one of CCPU and CPU_40_STYLE. Consequently the
replacement also covers test consumers with neither symbol. The whole-unit
assembly controls in round 6 compared both current/combined forms for c_main.c
and platform.c under both profiles and were byte-identical. This completes the
minimum single-condition form and aligns the common repair with NTVDM64.

Also investigated `base/keymouse/ppi.c@157`, which remains pending. Private
archives restored only its NTVDM condition, then ran the existing sound_smoke
on both CPUs. Current passes; restored fails at `PpiState != FALSE` after the
actual boot program writes PIT channel 2 and PPI port 61h. This is a completed
missing-notification result, not an audio-device timeout. The same fixture tests
PCM delivery, while audio_lifecycle alone tests only opening/closing the sink.
The original non-NT branch separately calls host_enable_timer2_sound and
host_disable_timer2_sound on SPKRDATA transitions. That deleted block must be
included in a coordinated-restoration candidate before deciding the notification
adaptation is irreducible. Gate-only transitions, reset, and snapshot restoration
must be checked too; a failure from dropping only the post-gate notification is
not enough to rule out the alternative. No PPI production source changed here.

Reviewed two conditions in two files, completing one and leaving the other
explicitly pending. This round reduces zero XP body points/lines and zero
conditional adaptation points/lines: combining a two-line added guard into a
one-line replacement still costs two changed lines against XP. Physical source
is +1/-3 in one header; that source-size change is not reported as mirror-diff
savings. Compat, other non-mirror production and tests have zero code change.
The body projection remains 480 paths, 89 differing, 895 U0, 615 U3,
+3523/-3719 = 7242 lines, with 21 necessary and 874 pending body identities.
Supplementary conditions: four restored, one necessary, nine pending.

Small five passed: full cached x86 build and repeat, stale EXE timestamp
rejection, both publications, 183 units and 17 checks, zero skips. Existing
SPC386/SPC486 acknowledgement and IRQ tests pass. P6 remains the latest full
15-integration run; no new integration is needed for identical compiled code.
Both user INIs retain their pre-run hashes. Published EXE SHA-256:
`77eccbf62ed4f169db1ad09b0ff72731bf6f0bd4d39a0a985a7b8add039dac0c`.

Next: paired original PPI callbacks and the full speaker state sequence, then
the remaining conditional contracts. No final no-reduction scan is claimed.

## Round 8 original PPI callbacks

Reviewed three body identities and the supplementary condition in ppi.c.
Restored the exact fixed-XP non-NT speaker enable/disable block and its original
NT-only post-gate condition. The now unsupported NT body follows the existing
single-error rule; its removal contributes no body-diff savings. The two timer
gate calls retain XP diagnostic lines 160/167 and ppi_init remains at 194.
An inherited one-line offset after the snapshot header is corrected: actual
preprocessing now places ppi_outb at XP line 112 on both CPU profiles.

The restoration requires correcting the existing host boundary, not merely
deleting its notification. The old complete-port adaptation mixed gate tracking
with the host speaker route. XP's non-NT callbacks describe speaker enablement;
the actual PIT state machine already owns the gate and waveform. In level modes,
gate removal emits a constant output, and host_timer2_waveform sets FreqT2 to
zero. Edge-triggered one-shot modes retain their original counting semantics.
Compat's enable entry selects the existing nt_sound route with HostPpiState(3);
disable selects zero. No PPI register read, duplicate gate state, queue or device
algorithm is introduced. Reading ppi_inb to reconstruct a complete value was
rejected: it also toggles the emulated register's status bits and still fails
the separate gate-only transition control.

The coordinated controls used private core archives for both SPC386/SPC486,
with real guest port instructions, original PIT/PPI, Compat and Lib delivery.
Current code passes the original combined-enable boot case but fails the added
data-first/gate-later case. Restoring only the callback condition fails because
the deleted non-NT callback block is missing. Restoring the full block also
requires reinitializing its existing SPKRDATA cache on cold reset and deriving
it from the saved register on restore; no archive field or format is added.

The first complete callback candidate exposed a separate Compat handoff defect:
a preserved one-millisecond onset may precede an already queued continuous
request. The worker used to finish the finite request and leave its loop,
although the pending wake had been consumed. The same loop now continues to
the latest request; its existing zero-frequency path owns the final flush.
No extra worker or retry state is added. A deterministic real-worker fixture
requires the 48-frame onset followed by a 512-frame continuous block and one
flush. Current fails; the candidate passes. Existing finite/continuous output
failure cases still pass. Production heartbeat calls PlayContinuousTone, so the
stopped-guest control does not establish permanent silence during guest progress.

A second counterexample prevented accepting that first candidate: the old
disable helper had been used only during reset, and canceled an unheard onset.
Using it for ordinary guest disable would swallow a short speaker pulse. A
real-waveform enable/disable negative control fails with that old helper; the
final candidate passes. The old cancel-only helper is removed. The existing
host_reset boundary calls one audio reset function which clears requests through
the already existing stop_request implementation. Ordinary disable does not
discard accepted/pending onset delivery. The permanent fixture distinguishes
ordinary gate-off (one output) from reset (no old output). An earlier probe
incorrectly injected a tone below LazyBeep's cached state; it was corrected to
use host_timer2_waveform and the real host callbacks before drawing conclusions.

The permanent sound fixture additionally covers 6 PIT modes x 4 saved PPI
states x 4 intervening states, then toggles speaker data after restore. It uses
the production PIT-before-PPI archive ordering, checks restored port state and
cache transitions, and requires the saved continuous tone in modes 2/3. Current
fails that immediate-tone assertion; the final candidate passes all 96 cases
on both CPUs, along with cold reset, repeated boot, combined and separate
enable sequences and actual PCM delivery. This is device-state verification,
not a claim of exhaustive physical speaker waveform emulation.

Body #1 is necessary: the archive calls capture/restore through the typed shared
snapshot contract; removing its one include produces unknown-type compilation
failures in both CPU profiles. Duplicating declarations or moving state ownership
would not restore the contract more simply. Body #2 and the supplemental guard
are restored. Body #3 is adapted for the restored callbacks but stays pending: the minimum of
the whole snapshot-field/reset addition still needs its own complete review.
History or a passing archive round trip is not treated as that proof.

NTVDM64's latest PPI retains the NT host route and explicitly excludes the
non-NT callbacks. It has no SoftPC asynchronous PCM or SCPA ownership, so copying
this adapter into that project would be unjustified. The common device code
now uses each original XP host branch; no reference repository was modified.
Similar-issue search covered all host_enable/disable_timer2_sound consumers,
speaker onset/stop helpers, T2State/PpiState consumers, PIT waveforms, host reset
and archive restore. The only production T2State consumer is nt_sound PlaySound;
no additional port-state consumer or alternate sound delivery owner was found.

The inherited projection is now 480 paths, 89 differing, 894 U0, 614 U3,
+3526/-3708 = 7234 lines: one body point and eight lines fewer than P7.
The supplementary condition adds one restored point/two directive lines, giving
two actual adaptations and ten diff lines removed across the separate ledgers.
No generated code, error body or line-control exclusion is claimed as a saving.
Four production and two test paths change. Non-mirror production is +19/-15,
net +4; tests are +74/-4. The frozen body ledger now has 22 necessary, 872 pending
and one restored identity; conditions have five restored, one necessary and
eight pending. No temporary retention or final no-reduction scan is claimed.

Next: the ios.h condition and remaining conditional contracts, followed by
the unresolved snapshot-field minimum.

Large five passed on final source: full cached x86 build and unchanged repeat,
stale timestamp rejection, 183 units, all 15 integrations (including the explicit
desktop/native-audio cases), 17 checks, and both x86 publications. No tests were
skipped. The preliminary gate selector used singular `check` and matched zero
tests; this was not counted as verification. Final qualification used `checks`
and `--no-tests=error`, and all 17 executed. Both INIs retain their original
hashes. Published EXE SHA-256:
`3f34e2c1bfcdd47bd3a00b194cc1bfb6a0cac413245afa61698262ff49102f2f`.

## Round 9 I/O map condition

Reviewed supplementary `base/inc/ios.h@23` and its consumers in ios.c, in.c,
out.c and the device port registrations. The fixed XP condition chooses 1024
entries for this non-NT build; SoftPC's added condition selects XP's existing
65536-entry form. All actual PC_IO_MEM_SIZE uses are in those three C units and
the defining header. Independent archives recompiled all three with the original
condition, in both CPU profiles, leaving production unchanged.

Seven existing device cases (DMA, CMOS, EOI, IRQ, SB DMA, SB commands and disk)
and the full sound fixture pass for both current and original forms in both
profiles: 32 executions. The registered device ranges fit in the small table.
Neither these passes nor the generic existence of a 16-bit x86 port operand
is enough to decide that the full table is necessary.

The distinguishing control uses the real initialized PIC and CCPU IN8 path.
After programming the slave PIC mask to A5, generic inb at unregistered 0421
returns FF currently but A5 with the original table. After enabling the slave
PIC poll command at A0, CCPU IN8 at unregistered 0420 currently returns FF and
leaves slave mode 1011 unchanged. The original table returns 07 and changes
slave mode from 1011 to 0011: an unrelated high-port read consumes the slave
PIC poll state. Both profiles reproduce these exact values. The new permanent
regression checks both the returned values and the real PIC state transition,
not a table-size macro or a private initialization assumption.

The cause is the 03FF dispatch mask: the high addresses select the table entries
for master PIC ports 20/21, but the handler receives the original full address.
SWPIC's actual adapter_for_port selects the slave for anything outside 20/21.
This is not a faithful alias to the master PIC. Similar checks found device
handlers with full-address validation, bit-masked decoding and register side
effects, so restoring the mask while assuming every handler ignores aliases
would be unsound. No claim about all physical ISA alias behavior is needed for
this concrete cross-device misdispatch.

The real production chain is the decoded guest IN instruction -> IN8 -> the
shared table -> SWPIC_inb; BIOS generic I/O uses the same table separately.
Compat does not intercept either dispatch, and a wrapper solely around generic
inb would miss the CPU path. Restoring 1024 entries while validating or remapping
every high port at callers/device handlers would add branches and multiple
device adaptations instead of removing this one condition. Defining NTVDM,
GISP_SVGA or SFELLOW merely to select the table would select unrelated explicitly
unsupported host/CPU/video branches; a hidden build-time override would only
move the same adaptation. The retained condition chooses the existing XP map
without a new dispatch path, runtime check, duplicate state or conversion.

NTVDM64 selects the same original 65536-entry branch through its genuine NTVDM
configuration and excludes the alternative branch. The projects already share
the actual map algorithm; no peer edit or source-shape substitution is justified.
This completes the necessity/minimum review of the condition, with no production
change. One conditional point in one header was audited; zero body or conditional
points/lines were restored. Compat and other production net change is zero.
The body total remains 894 U0/7234 lines, with 22 necessary, 872 pending and one
restored identity. Conditions now have five restored, two necessary, seven pending.

Next: the SPC486 MOV condition and the six CCPU simulation-context conditions.
The unresolved snapshot-field minimum remains in the active audit, not dropped.

Small five passed: full cached build and unchanged repeat, stale timestamp
rejection, 183 units, 17 checks and both publications. The new test lives in the
existing device-contract EOI case; one test path changes +21/-1, net +20 lines.
P8 remains the latest all-15 integration run; no new integration is necessary
for this test-only delivery. The first build attempt found the fixture does not
expose CCPU private include directories. Its existing local-declaration boundary
was used for IN8, without adding production declarations or changing build scope;
the complete qualification then passed. Both INIs retain their hashes.
Full mirror re-scan confirms unchanged 480 paths, 89 differing, 894 U0, 614 U3,
+3526/-3708 = 7234 lines. Published EXE SHA-256:
`bc2caaa15c64971e04b9260d8eaef2f992d20c80147351b25ac3c1db947ace4a`.

## Round 10: original simulation stack

P10 reviews six context conditions plus three existing body identities in
c_main.c and ntthread.c. A new capacity identity explicitly succeeds the old
NT stack's capacity; it is counted, not hidden. MOV's one condition and one
body candidate in a third file received partial controls and remain pending.

The former NT selection was not required by the production ownership contract.
vm_create admits one process-wide machine; the one executor performs CCPU
simulation, nested BIOS calls and exception dispatch. The production consumers
of depth are Compat lifecycle checkpoint/resume/exit, executor event/halt paths,
and executor-side MIDI submission/reset. Cross-thread stop/cancel only publishes
requests and wakes the executor. The enter/leave wrappers had only lifecycle and
BIOS-access test callers. Existing observer TLS is a separate borrowed binding;
it remains intact, including its thread-isolation test.

Independent archives selected the fixed XP non-NT branches for both SPC386 and
SPC486. Checkpoint, lifecycle, BIOS-access and sound controls all passed (eight
executions). Research-only registration stubs permitted those old fixtures to
link; production removes the unused wrappers and their test calls entirely.
The original globals already existed, so no second state owner is introduced.
Compat's existing lifecycle boundary now reads simulate_level and uses the
original c_cpu_unsimulate after selecting the outer frame. Heap allocation,
TLS lookup and NT thread registration disappear from the compiled CPU path.
ntthread.c returns to fixed XP content and is no longer compiled. Its normalized
SHA-256 is 4b5629b1fc2fa6b3eada0d6451297bf937bbf53613a7bd750811251a21bfb57b.

The original non-NT FRAMES=9 would reduce the already delivered NT MAXDEPTH=20
capacity. A guest INT 10h hook chains the actual ROM vector, reenters teletype
only for AH=0Ah nineteen times, and passes cursor/other services unchanged.
This executes real video BIOS/ROM reentry rather than calling simulation
recursively from the test. Both previous TLS20 and candidate global20 execute
20 levels, exhaust the guest counter and unwind to depth zero in both profiles.
The permanent CPU-profile regression retains this distinguishing witness.
One scalar change, FRAMES=20, preserves capacity without checks or new state.
The first exploratory hook incorrectly redirected every BIOS operation and
was discarded after uncontrolled recursion; a second used AH=09h and did not
exercise the intended path. Neither is counted as evidence. Only the corrected
AH=0Ah fixture supplies the capacity result.

NTVDM64 genuinely selects NT thread contexts and need not adopt this host
selection. Its repository is unchanged. Original non-NT statements map to XP
lines 772, 4841, 4858 and 4884; both real compiler preprocessors select the
original arrays without NT TLS entries. Necessary line controls preserve
diagnostics. The restored original PROD endif contains upstream trailing space;
the ordinary diff whitespace warning is recorded, not fixed by altering XP text.

The separate MOV control restores XP's absence of WP invalidation. SPC386
passes, but SPC486's real warm-translation write-protect test fails: a supervisor
write bypasses the newly enabled protection. Current and unguarded invalidation
pass both profiles. This proves a functional issue, not yet the minimum shape
or the necessity of its SPC486 condition. No MOV source or disposition changes
are included; unnecessary SPC386 invalidation cost remains to investigate.

Full re-scan: 480 paths, 88 different, 892 U0, 613 U3, +3509/-3707 = 7216 lines.
Against P9 this is two net body points/18 lines removed (three old identities
restored, one capacity identity added). Six supplementary conditional points,
12 directive lines, are restored separately. Combined reduction is eight
points/30 lines; this does not change the inherited accounting method. Frozen
body identities now number 896: 23 necessary, 869 pending, four restored.
Conditional identities: eleven restored, two necessary, one pending. No point
is marked temporary-retention. Relative to S4 entry the body total falls two
points/35 lines. This is not a completed semantic scan of the remaining corpus.

Twelve tracked code/build/test paths change +98/-79, net +19 physical lines,
excluding records and EXE. Of these, two mirror paths change +34/-33; five
non-mirror production paths +16/-31 (net -15), CMake +1/-3 (net -2), four test
paths +47/-12 (net +35). Physical source size is not the mirror-diff benefit.
The existing fault initialization, checkpoint lifecycle and independent tests
remain; no replacement registration API or fallback path is retained.

Large-five qualification: full cached build and unchanged-source repeat,
expected stale-EXE rejection, 183/183 units, 15/15 integrations and 17/17 checks.
Both x86 CPU profiles pass; production remains SPC486. Both EXE publications
succeed and have SHA-256
`ecba016a5ae913c526bcc66d08603dbbd4bb5b417fb7a08c4975d0bf047b7d67`.
The runner's final INI equality assertion failed: the repository INI is
unchanged, while the external INI changed during the run. The publishing code
only handles the EXE and has no INI writer; no test/tool reference to that
external configuration was found. The external contents are preserved.
The old hash was not persisted, so no specific edit or editor is attributed,
and configuration equality is not claimed. This postcheck does not invalidate
the independently recorded successful build, tests and EXE digest verification.

Next: finish MOV's minimum invalidation review and resume the unresolved
snapshot-field/initialization candidates. S4 and T102 remain active.

## Round 11: effective CR0 write protection

One body point and one supplementary condition in mov.c were reviewed. The
production path is decoded MOV CR -> MOV_CR; the public c_setCR0 entry calls
that same function. c_tlb.c enables its original FAST_TLB, whose fast address
table caches access permissions without rereading WP on a hit. A supervisor
write warmed with WP clear therefore remains writable after WP is enabled
unless that cached permission is invalidated. The normal slow lookup already
consults access_check[GET_WP()]. The original MOV lacks the invalidation.

The original/current/no-guard controls were rebuilt against the actual current
archives and CPU-profile test in both configurations. XP restoration passes
SPC386 but fails SPC486's warmed read-only page write check. Removing only the
guard passes SPC486 but unnecessarily flushes SPC386 whenever the input has
reserved bit 16 set: CR0_VALID_BITS discards that bit. A new permanent test
warms a translation, edits its page-table address without invalidating, then
writes unchanged CR0 on SPC486 or the ignored WP bit on SPC386. The current
implementation preserves its cached address; the unguarded SPC386 candidate
exposes the new address. This tests preservation of the existing fast-cache
optimization, not a claim that every physical processor must retain that entry.

A separate SPC386 throughput control performs three million CR0 writes plus
translations without editing the page table. Three runs with the current
condition take 0.025, 0.026 and 0.029 seconds; unguarded runs take 0.135, 0.150
and 0.135 seconds, with identical result sums. These are a local focused cost
measurement, not a guest-wide performance claim. They distinguish an actual
extra cache sweep/refill from a theoretical concern or a test-only invariant.

The separate preprocessor guard is nevertheless unnecessary. The selected
implementation tests `(GET_CR(CR_STAT) ^ op2) & CR0_VALID_BITS & BIT16_MASK`
and retains the original flush_tlb call. CR0_VALID_BITS is the original mask
already used to store CR0, not a new alias, hidden patch or alternate path.
Its bit 16 is zero for SPC386 and one for SPC486. Both real compiler outputs
are byte-identical to their previous guarded implementation, and both isolated
CPU-profile candidates pass. Assembly SHA-256: SPC386
`e87c8b97d8790ba38e6280bd68268ace8a27c56d4be6ca1636d779e5ae01e73b`;
SPC486 `de4cfb7a3346aea3c3a894895ba38b5941716187ec1bce1c519fead430c79e08`.
The existing line control still anchors the following original statement at 127.

Moving invalidation only into Compat's setter would miss the real guest MOV
dispatch. Removing FAST_TLB would discard the existing fast implementation;
checking WP at each hit or maintaining another permission state adds hot-path
work/state rather than removing this two-line update-boundary repair. The
source sweep covers MOV_CR, c_setCR0, SET_WP, flush_tlb and both fast/slow TLB
consumers. The raw c_setWP accessor has no production caller; it does not justify
another synchronization path. Snapshot installation restores its complete CPU
and TLB state separately; its field minimum remains a later audit group.

Read-only NTVDM64 has the same repair with the separate guard and an explanatory
inline comment. It can adopt this effective-mask expression without algorithm
changes; its actual supported configurations must be verified independently.
No peer files were changed. The body repair is now necessary; its conditional
record is restored. A failed simplistic restoration was followed through to a
smaller successful candidate, not used to end the review.

This round removes zero body points/lines and one supplementary conditional
point/two directive lines. One mirror production path changes +1/-3 (net -2),
one test path +6/-0; Compat and other non-mirror production remain unchanged.
No statistical exclusions or template changes are introduced. Body identities
are 24 necessary, 868 pending and four restored; supplementary conditions are
twelve restored, two necessary and none pending. Temporary retention is zero.
This does not establish necessity of the remaining body inventory.

Full re-scan remains 480 paths, 88 different, 892 U0, 613 U3,
+3509/-3707 = 7216 lines. Small five passed after the final production edit:
full cached build/repeat, stale EXE rejection, 183 units, 17 checks and both
publications. Earlier pre-candidate qualification is not substituted for this
final run. The existing P10 all-15 integration result remains applicable;
this iteration adds no integration run or claim. Both INI hashes are unchanged.
Published EXE SHA-256:
`a6d25eda2a2369ff37acfdcb66e5e45a4ec43f7e51245a1caed7f209ee0fbfba`.
The next group is CPU/TLB snapshot fields and their capture/serialization/install
consumers. No complete no-reduction semantic scan is claimed; S4 remains active.
The owned scratch was removed after all jobs terminated. The global cleanup
check reports a newly present, unowned winme-setup-investigation directory;
it is preserved. No global build-residue pass or S/T closure is claimed.

## Round 12: derived breakpoint tables

P12 completes two old snapshot points in c_debug.c and adds one explicitly
counted necessary synchronization point in c_tsksw.c. TLB capture/restore and
other CPU state were inspected as consumers but remain pending, not marked
proven from this narrower result. Historical tests had required preserving a
stale breakpoint table after local DR7 enables were cleared. That was not
sufficient evidence to retain duplicate state: the production cause was traced.

MOV_DR already rebuilds tables after address/control updates. Reset uses that
entry. Task switching alone clears LOCAL_BRK_ENABLE directly, without rebuilding.
The instruction/data checks consume the cached active table. Thus task switching
can leave an old task's local breakpoint active in the new task. A private fixture
uses MOV_DR to establish a local breakpoint at the new TSS entry and executes
actual CALL/JMP task switches over 16/32-bit TSS, T-bit and sticky-status cases.
Both current CPU profiles fail 12 of the existing 22 cases; adding only the
original setup_breakpoints call after local-enable clearing passes all 22.
Separate global-enable controls pass with and without the call: global breakpoints
remain active. The exploratory global fixture initially conflated ordinary #DB
with the T-bit's DR6.BT status; correcting that assertion gives the reported
results. It is not a production workaround. Fixture compilation is selected by
actual target identity, since these shared test sources have no SPC486 macro;
each run links the corresponding real CPU archive.

The permanent TSS regression now has 46 cases: original, local-enabled and
global-enabled task switches plus the independent existing breakpoint cases.
Global cases omit simultaneous T-bit delivery to keep their assertion independent.
The fake direct-DR7-clear checkpoint assertion is removed; actual task switching
now proves the relevant contract. The other pending-exception, delayed-NPX and
register assertions remain. The permanent full-image test verifies reconstructed
instruction breakpoints actually set DR6 after restoration.

The minimum joint solution uses that same original rebuild function after
snapshot execution-register installation. Complete archive controls cover 192
combinations per profile: each of four registers, local/global/both enable,
four access kinds and four length encodings. Capturing actual state, replacing
it, then restoring the archive preserves active table entries/counts, DR6, DR7
and both pending-exception values. Inactive table slots are not semantic state.
The private capture helper supplies a before/after oracle only for this experiment;
it is removed from production, not retained as a second implementation.

Two snapshot functions and their include disappear from c_debug.c (41 lines).
Compat's copied breakpoint structures, member and stream encoding disappear too.
No raw host-layout copy, new cached state, alternate restore path or hidden macro
replaces them. c_tsksw.c gains one actual rebuild call; its line control preserves
the following XP location. The existing debug pending flag and DR6 repairs remain
unchanged. NTVDM64's current task-switch source has the same missing rebuild;
it may adopt the one-call repair after independently checking its production
profiles. It has no identical snapshot-table removal requirement. Its files were
read only and remain unchanged.

SCPB replaces SCPA with no runtime compatibility branch. Offline conversion
removes the 104-byte duplicate table section and decreases the core section length
by 104, changing the format tag. Register, TLB, RAM, device and media bytes are
preserved. Both discovered existing images have zero breakpoint counts and DR6/7.
Private new-format controls and then the final production archives/VM objects
read each converted image and write it back byte-for-byte, in both CPU profiles.
Original identities are checked again immediately before replacing the images.
Only after qualification and EXE publication were the two images replaced.

| Existing image | Before SHA-256 | Migrated SHA-256 |
| --- | --- | --- |
| Repository package snapshot | cfb4e19a6470b6c6f4a8e1f6a379201ac353867c7f5b73bc1962eb13dacdb38b | 60eec63039f0c00b2b7882e225b5e9019b54ee7aefbad6b4929e3dd0d721cd7a |
| External Win95 snapshot | 15cdd5f930bbcee5e9df3a0bae1a996ce0d21f8303049147e19ee52a1a1ae7f7 | 4fd85f74c6f5a576ded6d8698c7fc447a66f2526f983ec4bf1cd7195f9c46485 |

This is format/read-write and generated-state restore evidence, not a claim of
visually booting those existing guest sessions. User INIs and disk images are
unchanged. Conversion candidates and backups belong only to the owned scratch.

Full mirror projection: 480 paths, 88 different, 891 U0, 612 U3,
+3469/-3707 = 7176 lines. Two restored points/41 lines minus one new necessary
point/one line gives one net point/40 lines removed. Frozen body identities now
number 897: 25 necessary, 866 pending, six restored; no temporary retention.
Conditions remain twelve restored/two necessary. S4 cumulative body reduction
is three points/75 lines. The projection rules and template corpus are unchanged.
Nine code/test paths change +25/-123, net -98: mirror +2/-41 (including one
necessary line control), five non-mirror production paths +3/-65 (net -62), and
two test paths +20/-17 (net +3). This physical size is separate from XP savings.

Large five: full cached build and unchanged repeat, stale EXE rejection,
183/183 units, 15/15 integrations, 17/17 checks, both publications. The new
SPC386/SPC486 task-switch tests pass in the full suite. Published EXE SHA-256:
`cd6718f1e588a652c0044748f053da303239ce7ae0c3ab75d9fc0965e5b81dd6`.
Final line-control review uses fixed XP physical locations, not the stripped
projection's line numbers: the following task-switch comment is at 502 and
the restored debug definitions at 79. A temporary projection-based line-control
candidate was corrected before final delivery. Final cached rebuild/repeat and
stale rejection pass; both CPU task-switch objects remain byte-identical across
that diagnostic-only verification (SHA-256
`556dbe605ae49f0b37852802046932a7360febb63638ac2412dfdb4cfeab01d9`).
Next: TLB fast-cache minimum and remaining CPU snapshot fields. The TLB next_set
range check is not duplicated by the current decoder and is not removed under
that false premise. Test-register writes make fast-cache reconstruction require
its own proof. Neither these pending questions nor two complete final semantic
scans are declared finished. S4 and T102 remain active.
Owned scratch and migration backups were removed after all jobs terminated.
The global cleanup check still reports the unowned winme-setup-investigation
directory, which is preserved; no global residue pass or task closure is claimed.

## Round 13: TLB copied-slot layout

One existing c_tlb.c snapshot body point is partially reduced. The original
TLB_ENTRY consists of linear address, physical address, valid, dirty and mode,
in that order. Compat's copied slot placed mode before valid/dirty, requiring
two nested field-by-field copy loops. The supported x86 ABI represents all five
fields as four-byte scalars; the entry is 20 bytes with the same array stride.
The incompatibility is in our copied structure, not an XP machine algorithm.

The candidate reorders the Compat fields to the original slot layout and uses
memcpy for capture and installation. It does not move the loops elsewhere,
add another structure, copy host pointers or change the original TLB layout.
The disk writer/reader remain unchanged and continue encoding named fields
explicitly in their previous order. SCPB and both existing snapshot files
remain unchanged; this internal C ABI adjustment requires no format migration.

Independent current/candidate archives in both CPU profiles use real MOV_TR
operations to fill all 32 slots. Linear and physical pages are unique; valid,
dirty and permission fields vary independently. Capture is checked against
those independently calculated values, then the original TLB is flushed and
restored. Original test-register lookups confirm each physical page and set.
The subsequent copied slots, replacement cursor, fast addresses and page index
equal the captured state. The strengthened permanent CPU-profile regression
performs these same operations. The full-image codec regression now compares
all copied TLB entries rather than one address field.

A private wrapper exposes only the existing static production TLB writer to
the experiment. It is not a production entry or replacement serializer. For
both current/candidate and both profiles, the actual writer emits identical
1184-byte canonical data, SHA-256
`bc6da9ba2f77abe6aae4cb2c00efcc60132eee25d5bbf803a39e851cff68b56d`.
The initial exploratory data correlated valid and dirty; it was strengthened
before acceptance so a swapped pair could not pass unnoticed. An initial
candidate script selected the inner loop boundary incorrectly and did not
compile; the bounded source edit was corrected before the reported controls.
Neither exploratory result supplies the final equivalence claim.

The copied structure documents its original-slot ABI. No additional runtime
validation, temporary conversion buffer or alternative implementation is added.
This proof applies to the actual SPC386/SPC486 x86 builds, not an unspecified
future host ABI. NTVDM64 has no corresponding SoftPC snapshot adapter to align;
its original TLB layout remains the same read-only reference shape.

Fast-cache field deletion is not inferred from successful copying. The original
test-register write path can clear a fast index without creating a new one, and
slow entries can survive guest page-table edits. Rebuilding or dropping that
state therefore needs an independent behavioral/minimum review. The next_set
range check is likewise retained; there is no duplicate decoder check proven
by this round. The frozen point remains pending with a partial-reduction note.

Full projection: 480 paths, 88 different, 891 U0, 612 U3,
+3447/-3707 = 7154 lines. One point was investigated; zero net points and 22
lines removed. The remaining 33-line body is not declared irreducible.
Body identities remain 25 necessary, 866 pending, six restored; conditional
identities remain twelve restored/two necessary. Temporary retention is zero.
S4 cumulative body reduction is three points/97 lines with unchanged accounting.
Four code/test paths change +50/-29 (net +21): mirror +4/-26, Compat header
+2/-1 (net +1, including its ABI comment), two test paths +44/-2 (net +42).
Physical test/source size is not substituted for the XP difference result.

Large five passed: full cached build/repeat, stale EXE rejection, 183 units,
15 integrations, 17 checks and both publications. Published EXE SHA-256:
`ba0a585297e71494d293e1ac63796622238f9b82f942b74bb5a88e835158156c`.
Both INIs and both existing SCPB images keep their pre-run hashes. A later
unrelated platform.c clock edit appeared after EXE generation; it is preserved
and excluded from this commit. The current source tree therefore includes work
not covered by this delivery, and no claim of whole-worktree qualification is
made. The next group continues fast-cache and remaining snapshot field proofs.
Owned scratch was removed. The global residue check still names the unowned
winme-setup-investigation directory; it is preserved, not claimed as cleaned.

## Round 15: redundant CPU and SAS snapshot fields

The reviewed identities are c_tlb.c#2, c_main.c#6 and ccpusas4.c#2, across
three mirror files. P14 is the independently delivered elapsed-heartbeat repair.
All three body identities remain pending because these are partial reductions;
their other fields are not declared irreducible.

The fast-cache control uses real MOV_TR and lin2phy operations in SPC386 and
SPC486. It installs a read translation, changes the guest PTE without flushing,
then writes through a new dirty translation. Rewriting the second original
TLB slot through MOV_TR with identical values clears its fast index. The two
captures have byte-identical original entries, replacement cursors and fast
addresses, but the page's fast index is A0 versus 00. Restoring the two states
returns physical addresses 201100 versus 200100 for the same linear read.
Both profiles pass. Thus slow entries alone do not reconstruct the current
implementation's observable cache state. This deliberately unusual sequence
does not establish an architectural guarantee for duplicate hardware TLB
entries, nor prove that every saved cache field is independently necessary.
Compact encodings and the minimum retained adapter still require review.

The saved start_trap has a different result. All actual reads occur after
the legal resume entrance: HALT installs entry.trap, while RESUME_FETCH reaches
the original start_trap = GET_TF() before executing an instruction. The full
execution-state copy therefore appears redundant with the existing entry
contract, not a reason to remove that contract or to recompute a HALT trap
from the possibly edited flags register.

Private checkpoint tests cover both CPU profiles with current code, deletion
of only the snapshot restore assignment, and a negative control deleting only
the HALT entry assignment. They alternate saved HALT trap 0/1 against the
opposite live TF, poison the copied execution trap with the opposite value,
and repeat resume. The ordinary-fetch/IRQ-shadow case also receives a poisoned
saved trap. Current and candidate complete the checkpoint suite in both
profiles. Both negative controls terminate at the expected reentered_halt
trap equality assertion. Compilation and linkage succeed in all six cases;
no timeout is reported as a test result.

The delivery removes both mirror copy assignments, the copied field and its
sole codec fields. The actual CPU variable and original TF semantics remain
intact. The permanent checkpoint test alternates saved HALT trap 0/1 against
opposite current TF. Only the snapshot duplication is removed, not the resume
entry or the original variable. Original XP has neither archive adapter; the
new adapter had unnecessarily copied state already owned by that entry.

The same review finds three unconnected SAS snapshot fields: selectors_set,
code_sel and data_sel. The original registration function has only the BIOS
access fixture as a caller. Full source searches cover its original name,
sas_init_pm_selectors, the SasVector member, SasSetPointers, cSasPtrs and
native dynamic symbol lookup. cSasPtrs installs the address into Sas, but no
production code calls that member or hands the vector to an external module.
The original static zero initialization therefore remains the actual product
state. Both existing snapshots contain zero for all three fields. This is not
inferred merely from missing direct calls or their presence in current tests.

Current and six-copy-deletion candidate pass both CPU profiles' BIOS-access
and checkpoint suites. A separate negative control changes the original
registration to leave selectors_set false: both profiles fail six of twelve
original-ROM fallback cases. Thus that original function and its independent
fixture remain intact; the synthetic fixture does not justify extending the
product snapshot format. No replacement setter, reset state or hidden macro is
added. Original declarations and functions are not removed or newly excluded.
NTVDM64 has no corresponding SoftPC archive fields to align; no reference edit
is necessary. The remaining SAS copy/validation logic stays pending.

SCPC is the single new format, with four 32-bit fields removed; there is no old
runtime decoder. Offline migration removes those sixteen bytes and adjusts
only the magic/core length. Device/media sections and the saved entry remain
byte-identical. Both candidate images pass complete production reader/writer
round trips in both CPU profiles, with byte-identical output. This proves the
encoding migration, not a visual guest desktop boot. The final combined SPC386
checkpoint suite also passes, supplementing the formal SPC486 test.

Full projection: 480 paths, 88 different, 891 U0, 612 U3,
+3439/-3707 = 7146 lines. Three points/three mirror files reviewed; two files
lose eight added lines with zero net point change. No accounting exclusion is
added. Body identities remain 25 necessary, 866 pending and six restored;
conditional identities remain twelve restored/two necessary. Temporary
retention is zero. S4 cumulative reduction is three points/105 body lines.
Six source/test paths change +12/-22 (net -10): mirror -8, non-mirror
production -4, test net +2. Snapshot bytes are separate from source counts.

The first full unit pass rejected the fixture's old SCPB magic assertion.
It was corrected to assert SCPC and reject SCPB; this was not a functional
counterexample to field deletion. Subsequent full qualification is recorded
below. The initial private controls ran while independent heartbeat delivery
was active; production edits began only after its P14 commit bad661f4.

Large-five delivery passes: full cached build and unchanged-source repeat,
old timestamp rejection, 184 units, all 15 integrations and all 17 checks.
The first mirror gate ran before its updated manifest was available; the
completed manifest passes the direct check and the repeated full gate suite.
No production code changed after the successful final unit/integration run.
Published EXE SHA-256 is
`faffebd95ed0d6006765d06596e364edaef0df8b967faa6e1ee42cb478311023`
at both destinations. User INIs retain their recorded pre-run hashes.

Both existing snapshots were migrated after verifying their input hashes had
not changed during testing. Package image: 18667057 -> 18667041 bytes,
`60eec63039f0c00b2b7882e225b5e9019b54ee7aefbad6b4929e3dd0d721cd7a`
-> `140912d8ec0b6103a423e57fc863ab218f0d068c88eaa745d3320e11d7ad0f7c`.
External image: 18979244 -> 18979228 bytes,
`4fd85f74c6f5a576ded6d8698c7fc447a66f2526f983ec4bf1cd7195f9c46485`
-> `c5580182ef88d3ae304af29369bed12f8c6e9727281580be8d73bfa21f11f79f`.
Only these explicitly migrated snapshot bytes change; guest disk media are
untouched. Next are the remaining SAS/CPU snapshot and validation contracts;
fast-cache minimum remains pending rather than being declared necessary from
a single adversarial translation sequence.

All owned jobs are terminal; the owned scratch was removed after evidence
promotion. The global build residue check passes. No unrelated change is staged.

## Round 16: SAS restore length contract

One body identity, ccpusas4.c#2, is reviewed further. This is another partial
reduction, not a declaration that its whole adapter is minimal. XP has no
snapshot adapter; the added restore check duplicated the configuration and
length contract already established by its sole product caller.

The actual chain is vm_driver_write_state -> softpc_snapshot_image_read ->
softpc_ccpu_archive_read_core -> snapshot_read_sas. The driver supplies
softpc_machine_memory_bytes. Machine memory_bytes is assigned once at creation;
there is no production setter. The decoder compares both image memory length
and page-type length against that configuration before allocating buffers.
vm_driver_run resets the same machine before calling image/archive restore;
sas_init uses that unchanged memory size. The other source of a valid archive
is capture from those same live SAS globals. A search of all src/test users
finds only archive_restore calling the mirror restore helper. Media changes
do not change the machine's memory size.

Private current/candidate archives in SPC386 and SPC486 delete only the three
mirror comparison/failure lines and run the full checkpoint fixture. Both pass.
The fixture now corrupts memory length and page-type length independently,
checks rejection, and checks that no decoded buffers were allocated. A separate
negative control removes the decoder's memory-length comparison while linked
against the final mirror candidate. Both profiles fail the expected unallocated-buffer
assertion. Thus the test observes the upstream contract, not an eventual read
failure elsewhere. No malformed-input handling is moved to a new location.
The real cross-process integration also attempts to load into a differently
sized machine and verifies rejection while that machine remains stopped.

Production removes the duplicate restore check, duplicate length calculation
and constant-success return; the private ABI is void. The existing validated
page-type length drives the copy. All original SAS memory, wrap and virtual
selector behavior is unchanged. No new state, macro, fallback or alternative
restore path is added. The format remains SCPC and existing image bytes remain
unchanged. NTVDM64 has no corresponding standalone archive helper to adjust.
The broader capture/restore adapter remains pending for minimum review.

The final combined SPC386 checkpoint suite passes; formal tests exercise
SPC486 and the existing both-profile units. Large five passes: full cached
build/repeat, rejection of an older timestamp, 184 units, all 15 integrations,
17 checks, and both publications. EXE SHA-256 at both destinations:
`224af2761aff814f4ab6015e9dd42e02032d65bf432da5c3fc53f2796675eca6`.
Both INIs and both current SCPC snapshots retain their pre-run hashes.

Projection: 480 paths, 88 different, 891 U0, 612 U3,
+3432/-3707 = 7139 lines. One mirror point/file reviewed and reduced by seven
added lines; zero whole points removed. Four source/test paths change +14/-20,
net -6: mirror +2/-9, non-mirror production +4/-4, tests +8/-7. The projection
uses the unchanged baseline and exclusions. Body identities stay 25 necessary,
866 pending, six restored; temporary retention remains zero. Supplemental
conditions stay twelve restored/two necessary. S4 cumulative body reduction
is three points/112 lines. Next: remaining CPU/SAS adapter minimum and the
other still-pending execution-state differences, not extra snapshot checking.

Owned jobs are terminal and scratch was removed after evidence promotion.
The global build residue check passes; no unrelated changes are included.

## Round 17: BIOS access production scope

Ten ccpu386/ccpusas4.c body identities (#4 through #13) receive individual
controls. Six change CPL != 3 to CPL == 3 in byte/word/double reads and writes;
two preserve V86 word/double return width; two preserve width in the separate
protected-mode virtual-selector branch. Fixed XP blob expressions, not nearby
line numbers, are the restoration reference.

The real calls are SAS BIOS memory access: sas_hw_at_no_check,
sas_w_at_no_check and sas_dw_at_no_check expand to c_sas_* accessors, which
invoke these original BIOS readers. The video BIOS uses these macros for BDA
fields; corresponding store accessors use the writers. The original request
bit PG_U belongs to CPL3 access, not supervisor access. Changing the common
mapper would break its other correct callers. Each affected caller therefore
needs the single equality-token repair. No extra state or intermediate
conversion is needed. For V86 fallback, biosDoInst returns the real ROM's EAX;
casting it to IU8 destroys high bits before the typed word/double return.
Correcting that existing cast is the minimum local repair and matches the
reference project's effective expression. A later Compat conversion cannot
recover bits already discarded at this point.

Both CPU profiles run the independently expected 120 permission combinations
(CPL0/1/2/3/V86, four page permission combinations, read/write and three widths)
and six V86 original-ROM width cases. Each of the six CPL expressions is
restored alone in a private candidate: every such variant has exactly 20
permission failures per profile. Each V86 width cast is restored alone: each
has exactly two width failures per profile. Current code and the final two-PM-
restoration candidate pass all retained cases in both profiles. All variants
compile and link; no compile error or timeout substitutes for behavior evidence.

The PM selector path has a different product contract. As established in P15,
selectors_set begins false and only c_SasRegisterVirtualSelectors sets it true.
All src/test searches cover the original name, sas_init_pm_selectors, the
SasVector member, cSasPtrs and SasSetPointers. The only caller was the width
fixture. Product code copies the original table but never invokes that member;
no external host module receives it. P15 already removed its unused snapshot
state, and no product route now restores that state either. Thus neither PM
cast correction has a production consumer. The exact two XP IU8 expressions
are restored, without excluding any additional branch or deleting original
registration/BIOS code. This deliberately does not claim the original dormant
PM expressions are correct if that host facility were admitted in the future.
Such admission would need its own functional review.

The unchanged legacy fixture is also run against this candidate before changing
the test. It has exactly four failures per profile, all PM word/double reads
of the two patterns; the V86 cases pass. The failure comes from its artificial
selector registration, not the guest's normal protected-mode support. The
permanent fixture removes that unsupported-host setup and its six PM width
cases, while retaining all 120 permission cases, all six real-ROM V86 width
cases and register-preservation assertions. No production path is rewritten to
satisfy a test, and no necessary V86 repair is dropped to make XP text match.

Read-only NTVDM64 source retains all ten repairs; the observed file SHA-256 is
`f035121df5083f6c7424d1aa73cf86ead1f7ea0bfa9a79d13bcf8f3966afcd4a`.
Its source tree also contains the generated accessfn selector dispatcher that
SoftPC does not include. Its actual host reachability must be audited there;
this SoftPC-only absence proof is not a request to reverse its PM repair.
The eight shared production fixes retain matching effective expressions.

Projection: 480 paths, 88 different, 889 U0, 612 U3,
+3430/-3705 = 7135 lines. Ten points in one mirror file audited: two restored,
eight necessary. XP diff decreases two points/four lines; unchanged physical
mirror line count is not the benefit. Two source/test paths change +27/-39,
net -12: mirror +2/-2, tests +25/-37. Non-mirror production is unchanged.
Frozen identities now total 33 necessary, 856 pending, eight restored and zero
temporary retention. Supplemental conditions remain twelve restored/two
necessary. S4 cumulative body reduction is five points/116 lines, with no
accounting change. The remaining declaration, SAS boundary and snapshot
adapter identities are the next related review group.

The initial full integration run passed fourteen cases but failed compact
Console stage 16. Its captured monitor contained `;pause` followed by
`Unknown command`, not the requested `pause`. The fixture's failure cleanup
terminates and joins its child; no user instance was closed. An unchanged
fixture was privately rebuilt with two package locations and identical generated
configuration: P16 published baseline and P17 candidate each pass two compact
runs. No Console production or fixture timing/expectation was changed. This
bounds the observation but does not establish why the extra character appeared;
it is not reported as a diagnosed Console repair. The full unchanged integration
suite is repeated, retaining the original failure in this evidence.

Final large five passes: full cached build/repeat, stale EXE rejection, 184
units, all 15 integrations on the recorded repeat, all 17 checks, and both
publications. Final EXE SHA-256 at both destinations:
`a095a6b31729547dee522fb25e3202a28f499cb775c6ec9a1a7479025a401e25`.
No production change occurred between the initial integration failure and the
passing controls/repeat. Existing SCPC images and user INIs keep their hashes.

Owned jobs and fixture children are terminal; scratch was removed after
evidence promotion. The global build residue check passes. No unrelated
production change or reference-repository edit is included.

## Round 18: physical RAM tail reads

Body identity ccpusas4.c#3 is necessary, based on a fresh fixed-XP/current/
alternative control rather than its historical label. The original condition
`(addr + typeSize + 1) >= Length_of_M_area` rejects legitimate final RAM bytes.
The retained condition checks the starting address and remaining size without
addition overflow. Its real product chain includes
softpc_machine_read_physical -> softpc_platform_read_physical -> c_sas_PRS ->
phy_r8 -> phyR, as well as original BIOS scalar reads. An earlier outer-range
check cannot correct a later false rejection of a valid byte. Changing Compat
would require bypassing the original SAS bus path and its video/memory-type
semantics, which is not a legitimate substitute for this one-line repair.

The fixture writes an independent sixteen-byte pattern through the public
Machine physical-write entry, then reads it through the public read entry.
It also calculates little-endian BYTE/WORD/DWORD expectations independently
for every fully contained start in those sixteen bytes: 44 scalar cases.
The original phy_r32 implementation performs two word reads; that structure
is retained. Six default outside-memory reads cover the first unavailable
address and FFFFFFFC, in the three widths. Including the public readback,
there are 51 checks per CPU profile. No writes outside guest RAM are made.

Private SPC386/SPC486 archives compare current code, the exact fixed XP
expression, and `addr > Length_of_M_area - typeSize`. Current and alternative
pass both profiles. XP fails eight checks in each: the public byte-buffer
readback, six valid tail scalar reads, and the high-address DWORD result.
The valid-read failures alone establish a functional issue, independent of
any interest in making invalid access fail more gracefully. All variants
compile and link, and complete with the expected normal test exit codes.
The valid-size alternative passes but does not remove an XP point or line;
no performance benefit is established. Current and NTVDM64 already use the
same one-line correction. Keep that minimum point/line representation rather
than introduce a new difference just to change the expression's spelling.

The permanent CPU-profile test retains the public and scalar-read controls.
Original/current/alternative experiments are private evidence, not additional
production paths. No production source, interface, snapshot format or user
configuration changes. The mirror remains 480 paths, 88 differing, 889 U0,
612 U3, +3430/-3705 = 7135 lines. This round audits one point/file and removes
zero points/lines. Non-mirror production net is zero; the one test file adds
36 lines. Frozen dispositions become 34 necessary, 855 pending, eight
restored and zero temporary-retention; supplementary conditions stay twelve
restored/two necessary. Cumulative S4 reductions remain five points/116 lines.
Next: remaining SAS declaration and snapshot-adapter points, then the other
CPU differences, with the full pending universe still open.
Small-five verification passes: full cached build and unchanged-source repeat,
stale EXE rejection, all 184 units and all 17 checks. Integrations are not rerun
for this test/evidence-only round; P17 records the last full qualification.
Both published EXEs have SHA-256
`4cb321f2819c71b1bd87ec2b549b04cd7846a16e92bbbc1600ad12f884afa18c`.
The external publication first placed and verified the EXE, then could not delete
the mapped old-image backup while the user's instance remained running. After
that instance exited independently, the official RECOVER entry completed the
committed transaction cleanup. No user process was terminated. Both existing
SCPC images and user INIs retain their pre-round hashes.

Owned control and delivery jobs are terminal. After evidence promotion the
round's scratch is removed and the global residue check passes.
No production or reference-repository edit is included in this round.

## Round 19: SAS capture length intermediate

The audited implementation identity is ccpusas4.c#2 (one point in one file),
partially reduced in rounds 15/16. Fixed XP blob content SHA-256 remains
`1673d63843341ed4861a1cada87e9c62bcc8d020587e68638fb97a663fceaab5`;
it has no standalone archive capture/restore functions. A complete adapter
restoration therefore requires an alternative real state path, not merely
removal of its definitions. That larger minimum question remains pending.
The adjacent host allocation declarations were traced to Compat memory.c;
this round does not claim their necessity fully proved or restore them.

The capture function calculated the page-type byte length into a local,
assigned it to state->page_type_bytes, and retained the local across the RAM
copy solely for the page-type copy. The candidate assigns that field directly
and uses it for the copy. It removes the local, its separate assignment and
associated blank line: three added mirror lines, no removed XP code. No code
is relocated, no interface or saved field changes, and no new path is introduced.

The real caller softpc_ccpu_archive_capture first queries sizes with null
buffers, allocates separate RAM/page-type blocks, then captures into the archive's
embedded SAS state plus those blocks. The sizing query's stack state and the
second call's embedded state cannot overlap the separately allocated buffers.
All writes occur on the existing executor capture path. Reading the assigned
field after the RAM copy therefore gives exactly the former local value.
The null-buffer query remains needed by the current allocation protocol;
this is not a defensive check removed on speculation.

Both actual SPC386 and SPC486 compiler commands compile private current and
candidate sources. Full object equality was attempted and did NOT pass: the
candidate reloads the stored length after memcpy and saves one fewer register.
The capture function's aligned span remains 112 bytes. This is not reported as
identical machine code or a measured performance improvement. The change is
outside instruction dispatch and introduces no additional allocation or copy.
Private current/candidate archives then run the unchanged real checkpoint smoke
in both profiles: all four complete with exit zero. The fixture covers RAM and
page-type byte comparisons through the canonical encoder/decoder, plus image
restore and CPU/device continuation. Existing independent tests are reused;
no test expectation is weakened and no implementation-mirroring test is added.

A source sweep for required_*bytes and the null snapshot-memory query finds this
local-copy pattern only here. NTVDM64's corresponding file has no standalone SAS
snapshot adapter (file SHA-256
`f035121df5083f6c7424d1aa73cf86ead1f7ea0bfa9a79d13bcf8f3966afcd4a`).
There is no shared functional repair to synchronize for this local deletion.
The snapshot format stays SCPC, including memory/page lengths and wrap mask.

Full projection: 480 paths, 88 differing, 889 U0, 612 U3,
+3427/-3705 = 7132 lines. Reduction: zero whole points, three lines.
Non-mirror production and tests are unchanged. Frozen dispositions stay
34 necessary, 855 pending, eight restored, zero temporary-retention;
conditions remain twelve restored/two necessary. The containing identity stays
pending rather than being declared necessary because its regression passes.
Cumulative S4 reductions are five body points and 119 lines, with no new exclusion.
Next: other CPU call/interrupt differences and the remaining SAS/CPU state minima.

Medium-five verification passes: full cached build/repeat, old timestamp rejection,
all 184 units, snapshot_transaction_smoke and snapshot_cross_process integrations,
and all 17 checks. Other thirteen integrations are not rerun for this bounded
change. Both publications succeed with identical SHA-256:
`72c07ee0e37c76cd0753cfb18e553a621e9feddbe32f4ab53cd9c85630a4c1a3`.
Existing SCPC images and user INIs retain their pre-round hashes. No user process
was stopped and no reference repository changed. All owned jobs are terminal;
round scratch is removed after this evidence is promoted.

## Round 20: privilege-transition stack pointer loads

Two complete identities in two files are reviewed: call.c#1 and c_intr.c#1.
The fixed XP CALL path chooses SET_SP or SET_ESP using gate operand width;
the fixed XP interrupt path uses set_current_SP, which selects the write width
from the destination SS descriptor. Both current sites load the entire new ESP
with SET_ESP(new_sp). They are necessary functional repairs, not graceful-failure
checks, host adaptations, or performance claims.

The independent architectural references are Intel's
[CALL operation](https://github.com/intel/SDM/blob/main/data/sdm/CALL.docbook)
and the [INT operation reference](https://www.felixcloutier.com/x86/intn%3Ainto%3Aint3%3Aint1).
For legacy inter-privilege transfers the TSS supplies NewESP and that value is
installed in ESP before the return frame is pushed. Gate width determines frame
item width; SS.B determines subsequent stack addressing. Neither selects a
partial write of the initial TSS-supplied pointer. The original
get_stack_selector_from_TSS already reads a dword from a 386 TSS or zero-extends
a word from a 286 TSS, so the data acquisition does not need another repair.

Actual production entries are CPU dispatch of far CALL and software/hardware
interrupts through CALLF/do_intrupt, then original descriptor validation and TSS
lookup, the two stack loads, and original spush operations. The test executes
real far CALL and INT opcodes over all sixteen combinations of transfer kind,
TSS width, gate width and destination stack width. Distinct caller and callee
ESP high halves reveal partial loads. Expected frame addresses and contents
are calculated independently from TSS input and widths. The fixture now also
executes MOV EAX,ESP in the destination guest code and checks EAX/EIP, so the
high-half mismatch is not just a host-side introspection requirement.

Fresh private archives restore each exact fixed-XP expression independently,
and both together, for SPC386 and SPC486. All compile/link steps succeed.
Current passes both profiles. XP CALL alone fails twenty checks per profile:
four ESP comparisons, twelve return-frame words, and four guest MOV results.
XP interrupt alone fails eight: four ESP comparisons and four guest MOV results.
Joint XP restoration fails twenty-eight. Each negative ends normally with the
expected exit 1; no timeout or process crash is treated as a counterexample.
The prior fixture without guest MOV had 16/4/20 failures respectively; it is
superseded by the final stronger controls. Existing expectations are retained.

Coordinated restoration was examined rather than dismissing a failed revert.
Changing SET_SP globally would break its original word-register contract.
Making set_current_SP always write ESP would also change original LEAVE and IRET
consumers; those use stack-address width for a different operation. Altering
GET_OPERAND_SIZE to force the CALL branch changes parameter/frame item width.
Writing ESP inside the TSS lookup would mutate guest state before subsequent
stack/descriptor/IP validation has succeeded. Compat is not on this instruction
path and cannot correct its semantics without a second execution path. These
are not valid ways to restore the original sites. The retained one-statement
repairs are the minimum direct fixes at their respective commit points.

Read-only NTVDM64 already has the same SET_ESP(new_sp) statements in both places.
There is no implementation divergence to repair here. Fixed XP and reference
file identities are:

| File | Fixed XP SHA-256 | NTVDM64 file SHA-256 |
| --- | --- | --- |
| call.c | 5aaed65e8ebd53fe17197cbafe38b517ff3d5d5ead509eb8de337a4d0b7247f6 | c0b5ade15e32f1a13e7c421fc45441c0ed109096dcae9d5100375e1afa0bd4e0 |
| c_intr.c | f8304c89a2de979778274b2e824431aaceded682c1588c6dcbac81d5d5e97674 | 6a0ecb7f686fa37c2c9e6f28026fc21654505368ad1e0747c19c9920140e1163 |

Similar-issue sweep follows get_stack_selector_from_TSS, set_current_SP,
SET_SP and SET_ESP consumers in the original CCPU. The shared setter remains
unchanged; neither LEAVE nor IRET is silently turned into a new mirror patch.
All other pending CPU identities remain separately open.

Mirror totals remain 480 paths, 88 differing, 889 U0, 612 U3,
+3427/-3705 = 7132 lines. This round removes zero points/lines. Non-mirror
production net is zero; the existing CPU-profile fixture adds four lines.
Frozen body dispositions become 36 necessary, 853 pending, eight restored,
zero temporary-retention; supplementary conditions stay twelve restored/two
necessary. Cumulative S4 reductions remain five body points/119 lines.
Next: remaining c_main execution and interrupt-boundary differences, while
SAS/CPU snapshot minima stay open in their existing identities.

Small-five verification passes: full cached build and unchanged-source repeat,
stale EXE rejection, all 184 units and all 17 checks. Integrations are not rerun
for this test/evidence-only round. Both published EXEs match SHA-256
`06091e1bae8610b50226e146669086a76384e9d7fa023f0ea5e5b021c829aec9`.
Existing SCPC images and INIs retain their pre-round hashes. No user process
was stopped; no production or reference-repository source was changed.
All owned jobs are terminal; scratch is removed after evidence promotion.

## Round 21: XADD register-alias writeback

Six frozen identities c_main.c#16 through #21 are three logical statement-order
repairs (byte, word and dword), represented as a deletion/addition pair for each
width. One file is audited. Fixed XP c_main.c SHA-256 is
`68a2e734e6761f7df3d30866fb849e65fb872b544105645f3a947e890e2284e0`.
The initially suspected repeated c_page/c_intr/c_debug/c_oprnd includes are
already in that fixed original and are NOT removed or counted as local savings.
The other c_main adapters remain pending in their existing identities.

XP writes E (destination) and then G (source) after XADD computes copied operand
results. Current writes G before E. Real CPU dispatch reaches these three blocks
for opcodes 0F C0 /r and 0F C1 /r with the appropriate operand size; the product
selects SPC486. F_E/F_G put initial operand values in distinct ops[] slots even
when both decoded operands name the same architectural register. Original XADD
correctly leaves the sum in ops[0] and old destination in ops[1]. The last
writeback determines the visible value when both target the same register.
Thus XP's destination-first sequence overwrites the sum with the old value.
No allocator, host interface, exceptional failure or snapshot assumption is
involved in this functional defect.

The [instruction operation](https://www.felixcloutier.com/x86/xadd) specifies
exchange followed by the sum becoming the destination. A separate native x86
probe executes XADDB/XADDW/XADDL with identical source/destination registers,
initial value 12345678. Actual host results are 123456F0, 1234ACF0 and 2468ACF0;
all match the independent fixture expectations and current SoftPC behavior.
This corroborates the alias case without relying only on a historical test.

Private variants restore each exact fixed-XP statement pair independently and
all three together. Both actual CPU build commands compile/link all variants.
Current SPC486 passes. Its byte-only, word-only and dword-only restorations each
fail exactly the corresponding same-register result; joint restoration fails
three. Distinct-register and memory-destination cases continue to pass. SPC386
passes every variant through its original invalid-instruction behavior: XADD
is not implemented in that profile. All negatives exit normally with status 1;
there is no timeout or crash used as failure evidence. The existing CPU-profile
fixture already covers all three operand forms and widths, so no redundant
permanent test is added and no assertion is weakened.

Coordinated restoration was considered. The original XADD worker receives
pointers to copied operand slots, not the decoded architectural register IDs;
pointer equality there cannot identify this case. Swapping its outputs would
break distinct-register and memory forms. Adding decode-aware alias handling
or another writeback path would introduce a branch/state/dependency where the
current simple order change suffices. Changing the shared E/G macros would
affect unrelated instructions. Compat is absent from this arithmetic path and
cannot fix the final register value without duplicating instruction execution.
The retained repair changes order only: no new statement, state, allocation,
conversion or runtime conditional, and no performance claim.

The production-call sweep finds exactly these three XADD calls. Read-only
NTVDM64 uses the same source-before-destination order at all three sites;
its c_main.c SHA-256 is
`06c124258f31f7ae4dcb9455e2e43e327c9f058f0d049f5b5766d0482f2a09df`.
No cross-project change is needed for these common fixes.

This round restores zero points/lines and changes no production or test source.
Mirror projection remains 480 paths, 88 differing, 889 U0, 612 U3,
+3427/-3705 = 7132 lines. Non-mirror production net is zero. Frozen dispositions
become 42 necessary, 847 pending, eight restored, zero temporary-retention;
supplementary conditions stay twelve restored/two necessary. Cumulative S4
reductions remain five body points/119 lines. Next: remaining c_main instruction
boundary and conditional-jump adaptations, then independent snapshot minima.

Small-five verification passes: full cached build/repeat, stale EXE rejection,
all 184 units, all 17 checks and both publications. No integrations are rerun
for this evidence-only round; no production or test source changes. Both EXEs
have SHA-256
`a1531392c7bb941e7279722176d969161ae68c1e96e4b7dff145f470142cce73`.
Existing SCPC images and user INIs retain their hashes. No user process was
stopped. Owned jobs are terminal; scratch is removed after evidence promotion.

## Round 22: conditional transfer minimum

Four frozen identities in one file: c_main.c#9 (shared helper), #15 (near Jcc),
#22 (short Jcc), #25 (JCXZ/LOOP family). The pinned XP c_main.c identity is
unchanged from round 21. Real CPU dispatch consumes all three call sites;
this is normal instruction execution, not exceptional teardown or snapshot-only
behavior. The common helper must distinguish sequential IP advancement from
operand-sized taken targets. XP pre-truncates EIP using operand size even when
the branch is not taken. A CS32 operand16 untaken branch above 64 KiB therefore
loses the high EIP bits. Replacing that pre-update with normal CS-sized update
alone instead loses carry before an operand32 taken branch across 64 KiB in CS16.
The original c_xfer.c worker already applies taken-target operand width and marks
took_relative_jump; untaken workers do not modify EIP. LOOP workers additionally
update the address-sized count. No Compat callback can correct this dispatch
arithmetic without acquiring another CPU execution path.

The [Jcc operation](https://www.felixcloutier.com/x86/jcc) and
[LOOP operation](https://www.felixcloutier.com/x86/loop%3Aloopcc) independently
support distinct taken-target width and LOOP counter width. The inherited XP
sequential helper also preserves a previously high EIP in a 16-bit code segment;
this round preserves that existing baseline policy rather than claiming a new
hardware correction. The shared helper's CCPU_save_EIP condition matches it.
Existing private operands, callback behavior and took_relative_jump ownership
are unchanged. No extra state, conversion, allocation or protective branch is added.

Private builds use each real SPC386/SPC486 compile command and replace only
c_main.c.obj in separate archives. The independent expected-value matrix executes
768 cases per profile: both code/operand/address widths, six instruction forms,
taken/untaken, four starts and forward/backward displacement. Starts cover below,
at/crossing 64 KiB and already-high EIP; the permanent checkpoint regression
adds the latter CS16 case (576 to 768 cases). The original policy guard is applied
to the independent fallthrough expectation. All original assertions remain;
only the disposable diagnostic fixture counts mismatches to visit every case.

| Variant | SPC386 mismatches | SPC486 mismatches |
| --- | ---: | ---: |
| Pre-round production | 0 | 0 |
| XP operand-sized pre-update and original dispatch | 124 | 124 |
| Coordinated original dispatch with normal CS-sized pre-update | 54 | 54 |
| Remove redundant helper local only | 0 | 0 |
| Final combined candidate | 0 | 0 |

The XP failures split into short Jcc 20, near Jcc 24 and 20 for each of JCXZ,
LOOP, LOOPE and LOOPNE. CS-sized-pre-update failures split 8,14,8,8,8,8.
Negative controls finish normally with status 1, never a timeout. Original-loop
shape alone also passes both profiles' initial 576-case matrix. Thus coordinated
restoration was tested, not dismissed after a single failed textual reversal.

The adopted minimum removes nextEIP: compute directly into EIP, then read EIP
on the untaken path where all six actual workers leave it unchanged. It also
restores XP's address-size if/else structure around the two LOOP-family calls,
replacing the ternary selection. The three call sites still share one helper.
The remaining original pre-update cannot be restored for the counterexamples
above; the worker algorithms themselves remain original. Similar-call sweep
covers near/short Jcc and all four LOOP-family dispatch forms. Unrelated snapshot
and interrupt-boundary adaptations retain pending dispositions.

Object bytes differ, so no identical-machine-code claim is made. Disposable
actual-CPU hot loops measure short JNZ, near JNZ and LOOP in CS16/CS32 in both
profiles, one million iterations with seven alternating baseline/candidate pairs.
Final elapsed-time median ratios range 0.9624 to 1.0281; the mixed changes do not
establish a speed improvement or consistent degradation. An earlier helper-only
run's two slower SPC386 near-Jcc samples were repeated at five million iterations,
eleven pairs: ratios 0.9997 and 0.9964, not reproducing the slowdown. An initial
benchmark setup lacked valid machine media/modes and failed creation; fixing
only its disposable overlay fixture enabled the measurements. That setup failure
is not a candidate failure or a performance sample. Published code has no benchmark
switches, and no performance optimization is claimed.

Read-only NTVDM64 already has the same semantic correction under the differently
named CONDITIONAL_TRANSFER helper, and preserves the original LOOP if/else.
SoftPC now matches that dispatch shape. The peer still has branch_next local;
independent equivalent-local elimination is a possible peer follow-up, not a
requested edit here. Helper spelling/argument conventions remain different;
these are not evidence of a guest behavior difference or grounds to copy a file.

Two logical locations are simplified, seven XP-relative lines removed: one
helper line and six LOOP-shape difference lines. No complete functional identity
is deleted. The latter original structure separates one old U0 block into three;
under the owner's approved split-hunk rule totals become 480 paths, 88 differing,
891 U0, 612 U3, +3426/-3699 = 7125 lines. This is +2 U0 and -7 lines versus P21,
not two new functional adaptations. Physical source +10/-5 is not the benefit.
Non-mirror production net is zero; one test file is +3/-3. No exclusions or
statistical rules change. Frozen dispositions are 46 necessary, 843 pending,
eight restored, zero temporary-retention; the four identities retain their frozen
payloads, with #25 now mapping to three current U0 fragments. Supplemental
conditions remain twelve restored/two necessary. S4 totals versus entry are
three fewer U0 and 126 fewer lines. Next: remaining c_main observer/interrupt
boundaries and independently redundant CPU/SAS snapshot fields.

Large-five validation: full cached build/repeat and stale-EXE rejection pass;
184 units and 17 checks pass. First integration run passes 14/15: compact Console
receives `?pause` instead of `pause` and reports unknown command (stage 16).
The entire 15-test suite passes unchanged on repeat. The same compact fixture
then passes twice against the previous published P21 EXE and twice against the
candidate. The unexpected prefix's root cause remains unproven; these results
are not claimed to fix it or prove it impossible. No test assertion, input route
or Console production code is changed, and the initial failure is retained here.
Both publications succeed with matching SHA-256
`fa48384e2cfc5aaa6c82e54a6756607d04990e89ce9f814a01be4e9acd638f07`.
Repository INI and both existing SCPC images retain their start hashes. The
external user INI changed during the round outside these edits; publication
preserves its immediate pre-publication bytes. No user process was stopped.

All owned jobs are terminal and this round's scratch was removed. The global
cleanup check still reports another session's bios-large-disk directory; it is
preserved, not claimed clean or removed without ownership evidence. This P
is delivered while S4 remains active, not an S/T closure or final goal acceptance.

## Round 23: rejected IRQ dispatch shape

One frozen identity, c_main.c#35, one mirror file. The original PIC itself returns
ICA_INTACK_REJECT (-1) when ica_accept finds no deliverable line, including a
previously registered CPU request whose device request was cleared. The original
comments and executed ica_accept/ica_intack paths establish the contract, not an
invented caller input range. The CPU hardware event bit is consumed before the
rejection test. Original CCPU unconditionally narrows the acknowledgement to IU16
and dispatches it, including 65535 after rejection. Valid interrupt vectors remain
0 through 255. The test exercises host_set_hw_int through the real CPU loop;
its real-PIC counterpart masks controllers, gets rejection, and verifies no CS,
EIP, ESP, flags or stack-memory change from the stale request.

The retained check is functional adaptation to the existing PIC rejection contract,
not graceful handling of a fatal error. Altering Compat cannot guarantee that a
core PIC request remains deliverable at later acknowledgement. Inventing a valid
vector, suppressing CPU dispatch elsewhere or changing PIC rejection semantics
would change behavior or duplicate ownership rather than restore XP safely.
The CPU acknowledgement boundary is the single decision point. No new helper,
state, cast, macro, fallback path or interrupt-controller change is introduced.

Current code wraps four original lines in a new if block and reindents them.
The candidate rejects with a two-line jump to the existing NEXT_INST label and
restores those four lines byte-for-byte to pinned XP. The original closing brace
and intervening excluded SFELLOW/PIG arms contain no supported executable work.
NEXT_INST still dispatches pending events and then performs the same lifecycle
checkpoint and instruction-fetch setup. The existing #line 4487 remains untouched;
no exclusion or source-location rule is changed. This is removal of unnecessary
code-shape differences, not moving functionality to another file.

Private archives are built from actual SPC386/SPC486 compiler commands, replacing
only c_main.c.obj. Current and candidate pass both CPU-profile and real-PIC IRQ
fixtures on both profiles (eight successful runs). Exact XP restoration fails
both CPU-profile runs normally with two checks each: rejection wrongly invokes
the dispatch endpoint and reports vector 65535. Zero and 255 remain valid.
The full profile fixture also covers the independent NPX acknowledgement route.
No timeout/crash is used as negative evidence. Existing permanent regressions
already check event consumption and real architectural state, so no duplicate
regression or weaker assertion is added.

The isolated current/candidate .text bytes and complete relocation records match
exactly in both profiles (.text sizes 65648 and 68672 bytes). Thus this change
retains compiled instruction work; no benchmark speedup is claimed. Source
inspection plus the real-PIC tests cover the control-flow assumption rather than
relying solely on equal code bytes. Similar-call search finds one other real
acknowledgement consumer in zfrsrvd.c TakeNpxExceptionInt; it already uses the
minimal two-line early return. Its independent full necessity audit remains
pending, and it is not modified or counted as reviewed here.

Read-only NTVDM64 also rejects -1, but uses a signed acknowledgement temporary,
a CPU event-consumption helper and a host_hwint_hook before actual dispatch.
Those host-specific responsibilities are not copied. It can independently check
whether its own valid-acknowledgement block can use its existing NEXT_INST exit;
SoftPC's proof alone does not authorize that change. Neither reference is edited.

One logical location is simplified; no complete functional identity is removed.
Relative XP changes go from +7/-4 to +2/-0: nine fewer mirror lines, unchanged
U0 count. Physical source +6/-7 is not the metric benefit. Non-mirror production
and test net changes are zero. The frozen identity becomes necessary with this
reduced implementation; the remaining corpus stays explicitly pending.

Full projection: 480 paths, 88 differing, 891 U0, 613 U3, +3421/-3695 = 7116
lines. U3 increases by one when restored original context separates nearby
changes; U0 is unchanged and nine lines are removed. The owner's split-hunk
accounting applies; no new functional difference or exclusion is claimed.
Frozen dispositions: 47 necessary, 842 pending, eight restored, zero temporary.
Supplemental conditions remain twelve restored/two necessary. Relative S4 entry:
three fewer U0 and 135 fewer lines. Next: c_main debug/observer event boundaries
and remaining CPU/SAS snapshot state minima.

Small-five delivery passes: full cached build and unchanged-source repeat,
stale timestamp rejection, 184 unit tests, 17 checks and both publications.
Integrations are not rerun: P22 is the latest full-suite repeat, with its first
Console failure retained in that round's evidence. Both published EXEs have
SHA-256 `a968bf521b341236f7b67a7f9ea2777878f6e97ffa27026b556ca5b486aa3a9d`.
Both existing snapshots and both user INIs retain their starting hashes; no user
process is stopped. Production change is one mirror file +6/-7; non-mirror
production and test changes zero. Other-session hard-disk investigation records
and scratch are excluded from this P and preserved. All owned jobs are terminal;
owned scratch is removed after promotion. This is not S4 or goal closure.

## Round 24: instruction retirement boundaries

Six c_main.c identities examined. Fixed XP has two empty lines after DO_INST
and one between the IP update and each SS fast exit. Restore those three missing
lines at #13, #14 and #23. Both supported CPU builds produce identical .text
bytes and relocation records before and after. The product needs the four
special retirement calls at #14 POP SS, #23 MOV SS, #24 IRET and #30 STI.
Each completes the instruction and goes directly to NEXT_INST, bypassing the
ordinary completion block at #31. The debugger execution plan uses the retired
count to stop before executing the next instruction. The callback also ends
operand observation before interrupt work. The ordinary call is necessary too,
but #31 includes a separate executor event decision still pending. The #13
entry and refetch minimum remains pending after the whitespace restoration.

The new CPU-profile regression executes TRACE 1 at 7000 with a following INC AX.
POP SS consumes a prepared zero selector, MOV SS uses AX=0, and IRET returns
to 0000:7001 from the prepared stack. STI and NOP complete the cases. The
expected EIP is 7002 for MOV SS and 7001 otherwise, with EAX still zero.
Both profiles pass before and after. Removing each notification independently
restores the original lack of observation on that route. Each of ten controls
fails the corresponding stop check. SPC486 reports EIP 7002/7003/7002/7002/7003
and EAX 1 respectively. The initial SPC386 ordinary-call removal timed out in
the broader fixture and is inconclusive. Running the five cases alone with
a trailing STI gives a bounded stop at 7003 with EAX 1 there too. All decisive
negative runs return 1 normally. The other four SPC386 negatives each fail
one stop check in the full fixture. The added 21 test lines retain all existing
assertions and run through the actual Machine debug plan and instruction loop.

The goto NEXT_INST sweep also finds initial entry, debug stop/refetch, reset
and rejected IRQ. Counting at that label would include non-retirement entries
and double-count ordinary slow completions. Delaying the callback until the
next begin would include intervening memory operations and exception restarts.
The original check_I stub is empty with do_condition_checks false and sits
before decode. It cannot establish successful completion. A new shared exit
label would replace four XP gotos and add another dispatch label and call.
The current one call per bypass retains original flow with no new flag or
counter in the mirror. Compat lacks completion information. NTVDM64 preserves
these XP exits without SoftPC's Machine trace interface and has separate
debug-context handling. There is no shared instruction defect to transfer.

Full projection across 480 paths, 88 different, 891 U0 and 613 U3 gives
+3421/-3692 = 7113 lines. Three locations regain original whitespace, three
fewer differences in lines and zero whole points removed. One mirror file +3/-0,
one test +21/-0, zero non-mirror production change. 51 necessary, 838 pending,
eight restored and zero temporary. S4 is down three U0 and 138 lines from entry.
Small five passed with full cached build/repeat, stale rejection, 184 units,
17 checks and matching publications at SHA-256
`eb0efe3a8cb91ee9ec9ea45f3c6d0424e6e727a33a5f23519e9b367fd6ed1f84`.
Both INIs and snapshots retain their hashes. Integrations were not rerun.
Next review covers the remaining debug entry and executor event decisions.

## Round 25: executor wake ordering

Three frozen c_main.c records cover different decisions. Round 24 proved the
retirement part of #31. Its remaining fast-path test must see a queued wake
even when no guest interrupt or debug status is present. #32 dispatches before
the CPU accepts an IRQ. #36 dispatches at NEXT_INST, including initial entry
and exits that skip ordinary completion. This round reviews only that dispatch
within #36. Resume-fetch and lifecycle checkpoint work remains pending.

The production VM driver requests a Machine wake. Machine and the PCM callback
can set the Compat wake flag. The host clock has a separate pending flag.
The query in platform.c only loads these atomics. It cannot change the CPU's
private quick_mode or invoke callbacks. The executor exchanges pending flags
when dispatching, runs host timer work and calls the VM executor callback.
This separation keeps device and CPU mutation on the executor. Sending a
fabricated CPU interrupt or mutating CPU state on the producer would break
that ownership. The other dispatch inside HLT serves a sleeping CPU and does
not cover executing code. The keyboard idle query precedes a wait. Neither
can replace the instruction-boundary query.

The old code cleared quick_mode on a pending event and immediately tested
quick_mode again. All supported paths falling through the fast jump already
clear it before any further work. Merge the conditions, preserving evaluation
order of quick_mode, the atomic query and DR6. If quick mode is off, neither
form calls the query. If a wake is pending, both enter the slow path. Otherwise
both use the original DR6 decision. There is no intervening supported callback
or other reader before the original slow-path assignment. In the private builds
both profiles retain one call site for the query. SPC486 disassembly removes a
reload, comparison and branch following it. Code bytes differ and no elapsed
time improvement is claimed. The peer retains XP's fast test with its own CPU
event mechanism. SoftPC's separate producer flags require a local test and
there is no common peer correction here.

The CPU-profile regression wraps the existing retirement call only in the two
test executables, calls the real observer, then requests a real Machine wake
at 7001 after NOP. INC AX and STI distinguish later delivery. A second case
also requests a hardware interrupt and records how many acknowledgements
precede the executor stop. The third queues the wake before entry. The
permanent fixture stops the host timer and drains earlier events before
binding its callback, then restarts the timer. Existing tests remain enabled.

Isolated SPC386 and SPC486 variants use the actual compiler and test link
commands. Current and merged builds both stop at 7001, 7001 and 7000 with AX
zero and no prior acknowledgement. Each independent reversal returns 1 on
both CPU profiles. Restoring XP's fast test lets INC and STI run through 7003
with AX one. Dropping #32 while keeping NEXT_INST dispatch acknowledges the
IRQ first, consuming a request before the queued stop. Dropping NEXT_INST
dispatch while keeping #32 executes NOP before the initial wake, reaching
7001 instead of 7000. These observations distinguish the two consumers of
the same host function. Merging them at either existing location changes
observable ordering. The test does not assert a host timing threshold.

Large-five verification includes full cached build and repeat, rejection of
the earlier timestamp and 184 passing units. The initial integration run passed
14/15. The ordinary package fixture failed at stage 16 with two unexpected
characters before pause, displayed as `??pause`. Its source sends only pause
and carriage return there. The same test then passed three alternating pairs
against P24 and the candidate with identical fixture logic. The prefix remains
unexplained, as with the related P22 observation. No Console code or package
assertion changed. The isolated CPU controls above remain independent of
desktop command delivery.

The complete unchanged repeat passed 15 integrations and all 17 checks passed.
Both publications match SHA-256
`69afab7264203072d3220b4b341bad69700c39af30c03b3000c4785b3975c379`.
Both INIs and snapshots retain their hashes across the repeat and publication.
One mirror file +1/-4, CPU test +46/-0 and test-only link configuration +1/-1.
No non-mirror production change. Across 480 paths and 88 differing files,
+3419/-3693 gives 7112 lines, 892 U0, 613 U3. The old four-line addition
now maps to one retirement insertion and one fast-test replacement separated
by original whitespace. One logical simplification saves one difference line.
U0 increases by one under the approved split rule. No whole identity vanishes.
There are 53 necessary, 836 pending, eight restored and zero temporary records.
S4 is down two U0 and 139 lines from entry. Next examine resumed execution
at #13 and #36 and the checkpoint fields controlling first fetch.

## Round 26: snapshot entry handoff

Five c_main.c identities. The pinned XP initial jump to NEXT_INST is retained
for ordinary runs. XP has no staged standalone resume. The driver installs
media and CPU state, binds its observer and enters the CPU with the saved phase.
Its first observation allows the executor to park before guest work resumes.
The peer also has the ordinary NEXT_INST entry without this Machine snapshot
contract. No common instruction correction or peer edit is needed.

- #10 receives one value on the CPU stack. The consuming call clears the
  saved pointer before any observer, nested BIOS simulation or exception
  restart. Keeping a borrowed Machine object in the CPU or reading pending
  state twice would extend ownership or duplicate the decision. The local
  carries both the saved phase and the HLT entry trap.
- #12 now exits directly to RESUME_FETCH for a non-halted entry. This removes
  two nesting lines. For a halted entry the recorded trap and equal null
  instruction pointers are needed. The ordinary completion check advances
  IP when p differs from p_start. Both are process globals that may refer to
  a previous decode. The saved HLT IP is already advanced. Re-reading TF
  after a paused flag edit loses the trap that belonged to the halted instruction.
- #26 names the wait loop after the original HLT IP update. Replaying HLT
  or entering the next instruction would change the saved execution phase.
  #27 reports that phase inside the loop so a halted machine can rendezvous
  before interrupt or timer work even without another instruction.
- #36 retains initial pending-event delivery proven in round 25. The resume
  label bypasses it once, allowing the fetch checkpoint to park first.
  A common dispatch before the checkpoint reverses this ordering. Moving
  observation outside CCPU misses nested depth and the in-loop halt state.

The Machine restore output copied image.entry to a driver local. Search of
src and test found only vm_driver_run and the archive fixture. The staged
image remains owned through synchronous resume and is disposed afterwards.
Pass its entry to the same consuming API directly. The archive regression
still checks the phase after restore and independently compares decoded fields.
Compat previously cleared resume_entry again after c_cpu_simulate. At admitted
depth zero its initial setjmp enters ccpu, which consumes the entry before any
return, longjmp or callback can intervene. There is no other production writer.
Keep the consumption clear and remove the post-return clear. No snapshot
bytes, product interfaces outside this private path or guest media changed.

Private checkpoint runs on both SPC386 and SPC486 passed for the original
SoftPC implementation, flattened branch plus single clear, and complete
candidate including driver and archive changes. Restoring XP entry or using
live TF instead of saved trap each triggered the halted-entry assertion on both
profiles. Routing resumed fetch through NEXT_INST instead triggered the new
queued-wake assertion before the first checkpoint on both. These diagnostics
come from assertions in the test process. The added regression queues an
actual Machine wake after the saved STI and requires it to arrive after the
first restored observation. It retains the guest IRQ handler check for AX
after INC and the halted reentry checks with deliberately different live TF.

A separate disposable observer probe initially failed compilation due to
fixture variable scope. After correcting the probe, both unchanged controls
passed. Without #36's checkpoint the probe reported first decode at 0500
before capture (exit 41). Without #27 it reached event service at 0505 after
HLT before capture (exit 42). Both results repeated on both profiles.
No timeout or incidental process failure serves as a negative result.

Full scan of 480 paths, 88 differing, gives 892 U0, 613 U3 and +3417/-3693
or 7110 lines. One mirror location simplified, two lines removed, zero entire
identities removed. S4 is down two U0 and 141 lines. Frozen ledger totals are
58 necessary, 831 pending, eight restored, zero temporary. Mirror source +5/-7.
Compat -1 and Machine -5 net, total non-mirror production +5/-11. Checkpoint
test +16/-5. Full cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed on first delivery run. Both publications
match SHA-256
`8337fba5bd164c9391e97035a94ca014edfb302303130b29cb35af4c41464915`.
Both INIs and existing snapshots retain their hashes. Next review covers
debugger refetch and the remaining saved CPU fields.

## Round 27: debugger refetch

One identity in one file, c_main.c #13. A linear stop in DO_INST can return
from softpc_host_debug_begin through the executor callback on the same stack.
Machine debug register writes change EIP and TF while p still points to the
old instruction. NEXT_INST rebuilds p and samples TF but only sets quick_mode
when eligible. It does not clear a previous true value. Compat cannot update
the local fetch pointer. The XP check_I stub does not request a refetch.

Link private c_main objects before the Machine archive with each profile's
TSS debug test. Stop at 7000 (exit), set EIP to 7100 (INC AX then exit),
set flags to 102 hex and trace one instruction. Both CPUs give these results.

| Variant | AX | Traps | Final IP (hex) |
| --- | ---: | ---: | --- |
| XP without observer | 0 | 0 | 7003 |
| Notify only | 0 | 0 | 7103 |
| Refetch without reset | 1 | 0 | 7101 |
| Delivered or shared reset | 1 | 1 at 7101 | 7400 |

Jumping to a new label before the initial reset saves two lines but adds a
second site and repeats the unrelated lifecycle_take_entry TLS lookup on
debug resume. Resetting at NEXT_INST also affects normal slow paths. Keep
the direct reset and jump. NTVDM64 clears quick_mode when applying its own
debug context and has no equivalent Machine observer to share.

Zero sites or lines removed. Full scan 480 paths, 88 differing, 892 U0,
613 U3, +3417/-3693 (7110 lines). Compat and other production unchanged.
TSS test +57/-1, 47 cases per CPU. Cached build and repeat, stale rejection,
184 units and 17 checks passed. Both published EXEs match SHA-256
`e34894bff2349d956d33b39f5e49852568280881e38eb6e2b058de8e0baff82f`.
INI and snapshot hashes unchanged.
59 necessary, 830 pending, eight restored and zero temporary identities.
Next review covers pending debug events and sticky status.

## Round 28: debug event lifetime

DR6 is guest-visible history. The same set bit can mean either a previous
delivery or a new hit on the same address. Clearing DR6 changes guest state,
and comparing old and new bits misses the repeated hit. The CPU must decide
before Compat sees the next instruction. One shared Boolean carries the event
across memory access, task switch and retirement. The snapshot copies of this
flag in c_main.c #6 require a separate reachability check.

Use private objects in each TSS test link. Each row removes only the named
change. The fixed XP tests of DR6 were extracted at the trap and fault checks.
SPC386 and SPC486 each pass 49 cases today. Failures per profile follow.

| Site | Counterfactual | Failures |
| --- | --- | ---: |
| c_main.c #33 | XP BT or B0..3 as new trap | 35 |
| c_main.c #34 | XP any DR6 as instruction hit | 11 |
| Both | XP pair together | 35 |
| c_main.c #39 | Leave hit across reset | 1 |
| c_main.c #41 | Leave hit on CPU continuation | 23 |
| c_debug.c #4 | Drop data hit | 2 |
| c_debug.c #5 | Drop instruction hit | 11 |
| c_tsksw.c #2 | Drop T-bit event | 8 |

A prior BS bit causes the XP instruction check to deliver at 7001 instead
of the configured 7004. A watched store writes 41 hex at 300 before the
keyboard BIOS reboot request wins retirement priority. Without #39 the hit
survives to F000:FFF0. Skipping #41 repeats delivery in the handler and also
leaves a data event from an instruction that faulted. These are CPU events,
not assumptions from directly setting the pending variable in checkpoint tests.

Removing c_debug.h #1 or c_tsksw.c #1 leaves the production CPU or task
consumer without the declaration. Dropping c_debug.c #2 from a private archive
with the original object removed leaves unresolved production references.
The zero initializer already fits on the definition line. Moving storage to
Compat retains both the state and its consumers. NTVDM64 uses the same event
producers, checks and resets. No shared algorithm difference to reconcile.

Full scan 480 paths, 88 differing, 892 U0, 613 U3, +3417/-3693 (7110 lines).
No sites or lines removed. Compat and other production unchanged. TSS test
+31/-1. Cached build/repeat, stale rejection, 184 units and 17 checks passed.
Both EXEs match SHA-256
`218ced8c7703b469a6efb2dda7a4a48a81a322078e53117676d1c7ae8705c2e7`.
Both INIs and snapshots retain their hashes.
69 necessary, 820 pending, eight restored and zero temporary identities.
Next review covers reachability of saved pending events at checkpoints.

## Round 29: execution archive

Five identities in c_main.c. Restore #6 completely and remove snapshot.h
from #3. XP has no archive routines here. The only two callers already own
register capture and restore. c_reg.h exposes CCPU_DR and CCPU_TR, c_debug.h
exposes the pending event, and lifecycle.h already supplies the address of
the private interrupt map for the keyboard and lifecycle consumers. No new
accessor, state or format. The archive copies its existing fixed arrays with
lib_memory_copy, then restores the breakpoint tables in the original order.
Two functions, their declarations and calls disappear. No replacement wrappers.

At MOV SS,[0300] the memory read hits a data breakpoint. SS loading passes
directly to NEXT_INST without dispatching it. The driver's depth-one capture
can therefore see an outstanding hit at 7004. Capture there through the real
lifecycle observer, run INC AX, then reset and restore the captured archive.
The delivered and reduced implementations each report AX=1 and one exception
at 7005 before and after restore on SPC386 and SPC486. Omitting pending on
both sides preserves AX but loses the resumed event on both. All 50 TSS
cases pass per CPU with the reduced implementation. The disk schema and
existing snapshots are unchanged.

Remove each declaration independently under both profile commands with
implicit declarations promoted to errors. Compare only new diagnostics.
XP's EDL_fast_bop call already lacks a visible declaration under this extra
check. The normal delivery build accepts it. Additional errors identify:

- #1 c_addr.h supplies d_mem and address_add in operand decoding, lifecycle.h
  supplies the checkpoint entry type and observer.
- #2 c_seg.h supplies load_pseudo_descr at hardware reset.
- #3 ica.h supplies ica_intack on IRQ delivery, timer.h supplies host_timer_event,
  host_callbacks.h supplies the debugger and executor contracts.
- #4 force_yoda and TakeNpxExceptionInt supply the SAD and deferred NPX call
  prototypes. The former links to a stub. Whether a shared declaration can
  serve other translation units remains open, so keep #4 pending.

NTVDM64 uses the same address, segment, PIC, timer and two function
declarations. SoftPC lifecycle and executor interfaces are project-specific.
Moving those declarations into unrelated shared headers would hide coupling.

Mirror -25, Compat +15/-5, other production unchanged, production net -15.
TSS test +40/-1. 480 paths, 88 different, +3392/-3693 in 891 U0 and 612 U3 give 7085 lines. One U0 and 25 lines removed this round.
Full cached build/repeat, stale rejection, 184 units, 15 integrations and
17 checks passed. The sandbox denied symlink creation in the cleanup
self-test on the first run. All checks passed on retry outside the sandbox
with temporary storage under the task build directory. Both publications match SHA-256
`050fc53fd387d1f32211679a710f4d594cd583a721fe0370cf7397baea2ba556`.
INIs and snapshots unchanged.
72 necessary, 816 pending, 9 restored and zero temporary identities.
Next review covers the SAS snapshot sizing and two-pass capture.

## Round 30: SAS archive

Two ccpusas4.c sites. The original exports Start_of_M_area, Length_of_M_area,
SasWrapMask and the memory_type pointer. The first three already have
declarations in sas.h and ccpusas4.h. The archive declares the last with its
actual IU8 pointer type. These are snapshot block copies only. Guest memory
access continues through the original SAS routines.

Restore #2 to XP and drop the snapshot include from #1. The archive was the
sole caller. It used a null destination to request lengths, allocated or
reused buffers, then queried all three fields again. A single sample now
drives allocation and the two copies. Assignment follows allocation so reuse
still compares the old lengths. A positive live size from the SAS allocator
includes the XP NOWRAP_PROTECTION allowance for the map, so the derived map
length cannot be zero. Decode retains its overflow and shape checks against
the machine configuration before reading any buffers. It shares the sizing
function and XP constant instead of two copies of 0x10020. Restore still
copies RAM and page types, then sets the wrap mask. No format change.

Both CPU test links were run with the P29 objects and private reduced objects.
Capture the same archive twice, reusing buffers with different bytes and both
A20 settings. Change a page from ROM to RAM, overwrite the byte and invert
wrapping before restore. Current and candidate pass. Removing each restore
copy or the wrap assignment separately fails the corresponding byte, type
or wrapping assertion on both profiles. Checkpoint smoke now retains this case.

#1 retains the two allocator declarations. Under both profile commands
promoting implicit declarations to errors, removing either adds a diagnostic
for that pointer-returning function, independent of existing LIM write
diagnostics. The original callers cast the init result and compare the term
result against NULL. Compat memory.c returns UTINY pointers. An implicit int
is not the interface even on x86. NTVDM64 has no matching standalone archive
or visible pair of declarations in its corresponding source. No duplicate
declarations in SoftPC headers were found.

Mirror -31, Compat +22/-16, other production unchanged, production net -25.
Checkpoint test +25. 480 paths, 88 different, +3361/-3693 in 890 U0 and 611 U3 give 7054 lines.
One U0 and 31 lines removed. Cached build/repeat, stale timestamp rejection,
184 units, 15 integrations and 17 checks passed. Both EXEs match SHA-256
`a998fcacdb6260933f016f0b02dab2c4b91cec50f42eb93d705188df8195a5ec`.
Existing INIs and snapshots unchanged.
73 necessary, 814 pending, 10 restored and zero temporary identities.
Next review covers TLB replacement cursor decoding and restore.

## Round 31: TLB cursor decoding

Two sites in c_tlb.c. XP has no image reader. Its next_set is private,
initialized to zero and advanced modulo four at both allocation sites.
Normal captures therefore have valid cursors. The other production source is
softpc_snapshot_image_read via softpc_ccpu_archive_read_core. It marks the
decoded CPU valid only after successful decoding. No third producer supplies
arbitrary states for restore. The CPU profile test uses a real capture.

P30 accepted out-of-range cursors during decoding. Its restore checked them
only after writing RAM, CPU registers and TLB entries. Read each cursor with
the same u32 reader used by the old array routine and validate it in that
loop alongside the entry checks. This removes a second pass and the fallible
restore interface. The snapshot layout, valid cursor values and byte order
are unchanged. No capture-side check or second validation path was added.

In private checkpoint links using each Machine archive, write a core with
the last cursor equal to the set count. P30 and an otherwise reduced variant
that skips the last cursor both fail the new rejection assertion. Both
candidates checking all eight positions pass, including a valid round trip.
The CPU profile test still reads back all 32 slots and compares the entire
saved state and fast page index after restore. Only its obsolete success
return assertion was removed.

Dropping #1 separately fails both compiles at the private state type.
XP's four arrays are LOCAL. Compat has no direct view like SAS, and replacing
these copies with public mutable pointers would expand the interface.
NTVDM64 has no matching SoftPC archive decoder. #2 remains pending for a
separate cursor replay control and the minimum size of the retained copies.

Mirror +1/-8, Compat +7/-7, other production unchanged, tests +15/-1.
One site simplified, zero U0 removed, seven lines removed. 480 paths, 88 different, +3354/-3693 in 890 U0 and 611 U3 give 7047 lines.
Cached build/repeat, stale rejection, 184 units, 15 integrations and
17 checks passed. Both publications match SHA-256
`5f3318b21555434e806992d5c36727966e6306e892490a3743dbf6ab56c48db7`.
Both INIs and existing snapshots retained their hashes.
74 necessary, 813 pending, 10 restored and zero temporary identities.
Next review covers TLB replacement replay and delayed NPX state.

## Round 32: delayed NPX and TLB replay

Three identities in two files. zfrsrvd.c #1 now changes only the linkage
of the existing IU32 NpxExceptionEIP next to NpxIntrNeeded. Only the CPU
archive imports it, in the same declaration as NpxFIP and its peers.
This expands internal symbol visibility. No public Machine API, storage,
copy of CPU state or new accessor is added. The former getter and setter,
their declarations and line compensation disappear. The CPU test now calls
the XP DoNpxException producer. The pinned XP LOCAL alone has no read path
for capture. TakeNpxExceptionInt has interrupt side effects and consumes the
event. NTVDM64 does not use this archive and can keep LOCAL.

Private profile runs execute FLDCW (037B), FLD1, FDIV m32real with zero.
At the stop after FDIV the fault IP is 7006. A CPU reset runs InitNpx,
leaving a pending event with current FIP zero. This is observed behavior,
not a new requirement for reset semantics. Capture, replace the fault via
DoNpxException at 1234, restore and deliver with IF off. P31 and the shared
variable both recover 7006 on both profiles. Substituting current FIP at
capture gives zero and omitting saved IP restore gives 1234. Neither is
equivalent. Keep both fields without relying on the old synthetic test.

zfrsrvd.c #2 handles the real masked PIC returning no vector. With both
masks FF and IF set, the XP reversal dispatches despite rejection. The
existing synthetic rejection also fails and a valid 75 hex still works.
SPC386 and SPC486 agree. The check precedes EXT and dispatch, as in
NTVDM64. A downstream check cannot undo the upstream state change.

c_tlb.c #2 now has a separate replay control. Capture before an automatic
TR7/TR6 allocation and query the selected set through TR7. Repeat from
the capture for four consecutive allocations. Omitting cursor restore
changes all four selections and saving zero changes three, on both CPUs.
The 32-slot test separately verifies all slow entries. In private runs,
align the cursor, warm a read at 200100, edit the PTE and write through
201100. Capture, flush and fill all ways with 202100, then restore.
Reading linear 400100 returns 201100. Omitting fast addresses gives 202100,
omitting the A0 page index gives 200100. Both CPUs agree. Together with
P13/P15 this rules out rebuilding from slow entries. Four separately owned
LOCAL arrays require four copies in each direction. The two direct routines
avoid exporting arrays, adding a second layout or a direction branch.

Mirror source +1/-19 including line control. Selected XP distance replaces
17 additions with +1/-1, saving 15 lines at one site, zero net U0.
Compat +4/-6, other production unchanged, tests +31/-3. 480 paths, 88 different, +3338/-3694 in 890 U0 and 611 U3 give 7032 lines.
Full cached build/repeat, stale rejection, 184 units, 15 integrations and
17 checks passed. Both EXEs match SHA-256
`6d6b743507170e8248945057404f3fdaeb50a54469055a25339d97e3e4964742`.
Existing INIs and snapshots unchanged.
77 necessary, 810 pending, 10 restored and zero temporary identities.
Next review covers remaining include and declaration differences across the mirror.

## Round 33: shared SB declarations

Thirty original identities across 24 paths, including six previous decisions
(c_main #1-3, c_tlb #1, c_tsksw #1, ppi #1). Extract all added includes
from the selected XP projection. For each CPU compare the actual command in
syntax-only mode with one include removed, promoting implicit declarations to
errors. Compare additional diagnostics only. All 37 directives in C sources
produce new diagnostics. Removing sb_device.h from a private nt_sb.h also
breaks each of five production SB objects and platform.c. Examples include
MIDI capacity, lib_status, DspCloseOutput, SbApplyMixer and SbGetStatus.

All five SB sources already include nt_sb.h. Replace their five separate
snapshot includes with one adjacent to sb_device.h. This also exposes the
guarded device declarations to platform.c and the tests. It adds no forced
include, macro, implicit declaration or runtime dependency. Recompile each
consumer at the same private path before and after the change, including
both profiles and separately compiled fixtures. All 21 COFF object pairs
match byte for byte without any normalization. Two entire points disappear.
The FM point still deletes XP softpc.h. Mixed replacement points remain
pending where a missing XP include must be assessed independently.

The TSV names the production data or operation witnessed for each new
decision. Device archive capture and restore in compat/devices/archive.c
consume the typed ports. Private device state cannot be copied from Compat
by dropping the declarations. A common include across unrelated devices
would couple the entire mirror to the archive. These decisions cover each
include, not every field carried by its consumers. Revisit if the last
consumer is removed. CPU memory observation, CMOS disk configuration,
speaker output, PIC end-of-interrupt and event scheduling have distinct
owners. Replacing their headers with local declarations would duplicate
the ABI. Video panning uses the plane size and extension state, unavailable
without the EGA and VGA headers. NTVDM64 shares the DSP PCM, SAS and quick
event includes but has different host callbacks and no matching standalone
archive. No peer source changed.

Mirror +1/-5. Compat and other production unchanged. 480 paths, 88 different, +3334/-3694 in 888 U0 and 609 U3 give 7028 lines.
Two U0 and four lines removed. Full cached build/repeat, stale rejection,
184 units, 15 integrations and 17 checks passed. Both publications match
SHA-256 `06d8c4f0f0cb01c23e3c33bfd1b93ef08de77c373af2ba8528d6090537486c62`.
Both INIs and snapshots unchanged.
95 necessary, 790 pending, 12 restored and zero temporary identities.
Next review covers SB FM, mixer and the remaining mixed include sites.

## Round 34: mixer gain composition

Eleven identities across four files. For nt_sbmxr.c #3-6, XP setters write
one volume to native handles. Those handles do not provide the standalone
PCM or MIDI gain. SbApplyMixer dispatches to opened outputs on a write,
and the PCM and MIDI opens separately ask for their own current gain.
The archive also reapplies the combination after recreation. Intercepting
the native calls would miss writes when the corresponding handle is null.

Exercise both production objects with the mixer fixture, comparing all
256 master bytes against all 256 channel bytes for voice and FM separately.
Independent level tables represent decoded zero explicitly. Verify reserved
bit readback, master-only mute and reapplication. P33 and P34 both pass.
With reset callback-count assertions disabled in a private control, dropping
each of the three notifications separately fails the immediate gain checks.
A first probe only rewrote an unchanged master and missed that case. Writing
zero before reapplying the master exposed it. Omitting master composition
also fails. The permanent suite retains reset and snapshot checks.

The normalized product and master decode now have one implementation.
The unsigned factors preserve P33 arithmetic even at zero, as the exhaustive
table verifies. Both profile object sizes remain 5014 bytes, instruction
scheduling differs. No speed claim. NTVDM64 shares the PCM scale but has an
explicit zero guard and no corresponding combined MIDI getter. Its numeric
voice result agrees. Sharing a MIDI-specific host interface is unnecessary.

Individually restore 15 XP includes in the SB, DSP and FM translation units.
All 30 production-profile syntax controls fail on missing headers. The NT
private SDK trio and VDD interface belong to the NTVDM64 environment.
Supplying individual fixed XP blobs in isolation shows softpc.h still needs
v86def.h, and nt_eoi.h requires VDMVIRTUALICA. nt_reset.h and sim32.h can
compile with their original blobs but would import unused WOW session and
VDM mapping interfaces. Their inclusion has no consumer and would add
unselected NT host files solely to shift the metric. Keep the standalone
PCM progress, lifecycle and SAS headers verified in P33. NTVDM64 uses real
NT headers and also includes PCM and SAS. No empty headers or aliases.

Mirror +5/-9. Compat and all other production unchanged. Test +19/-25.
480 paths, 88 different, +3330/-3694 in 888 U0 and 609 U3 give 7024 lines. Zero net U0 removed, four lines removed.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both EXEs match SHA-256
`f10d13317fad584997837450afad122b85169541de5199ffac833dfbb8d8f2a8`.
INIs and snapshots unchanged.
106 necessary, 779 pending, 12 restored and zero temporary identities.
Next review covers FM and mixer snapshot access and the original FM host functions.

## Round 35: whole host functions

Six pure deletions in five host files, twelve complete functions. Match
each deleted projection to its frozen ledger SHA-256 using LF-terminated
Latin-1 lines. All six match with zero inserted lines. DSP and beep omit
already inactive XP lines. Do not subtract any active replacement or a
partial signature such as nt_sbdsp.c #82.

Search all src and test references including callback addresses and
resolver names. Only declarations remain. Check nm -a for definitions
and references including locals in both x86 Machine archives and package
EXE. None of the twelve names occur there or as narrow or UTF-16 strings.
The WinMM resolver list imports multimedia APIs only. Restore each deletion
separately into a private copy using both production device compile commands.

- nt_keycd.c #4, 168 lines. BiosKeyToInputRecord converts BIOS keys to
  console records. The input path consumes scan codes through the normal
  and extended key tables. Both CPU profile smoke links pass normally,
  both fail with the restored object on NT_SUCCESS. No reverse consumer.
- nt_sb.c #13, 209 lines. InitDevices, SbCloseDevices, ConnectPorts and
  InstallIoHook require VDM_PM_CLI_DATA. SbInitialize attaches SbPorts
  to io_connect_port and opens MIDI. SbTerminate owns shutdown.
- nt_sb.c #24, 100 lines. SbReinitialize expects VDMForWOW. No WOW
  session transition exists in standalone initialization or reset.
- nt_sbdsp.c #86, 349 lines. StartDspDmaThread, StopDspDmaThread and
  DspThreadEntry expect DspProcessBlock(mode). DspServiceTransfer drives
  DspProcessBlock(void) from the running transfer without an NT worker.
- nt_sbfm.c #4, 100 lines. OpenFMDevice and CloseFMDevice need the VDM
  Adlib driver interface. VsbByteIn and VsbByteOut use FMStatusRead,
  FMRegisterSelect and FMDataWrite after ResetFM.
- nt_sound.c #6, 41 lines. OpenBeepDevice uses NT object attributes
  and NtOpenFile. LazyBeep uses softpc_standalone_audio_set_tone.

NTVDM64 retains host counterparts in all five files. Adding SDK or Compat
stubs would create no standalone caller. Revisit if a consumer appears.
Raw 480 paths, 88 different, +3330/-3694 in 888 U0 and 609 U3 give 7024 lines. Effective 882 U0, +3330/-2727 or 6057 lines.
The 967 deleted lines are an accounting exclusion only. Zero sites and
zero lines restored. Mirror, Compat, other production and tests unchanged.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`1cc63582a32c8265cc957c012d75603850a293a4c449c7e78660e8aa1f7cb507`. INIs and snapshots unchanged.
106 necessary, 773 pending, 12 restored, 6 excluded and zero temporary identities.
Next review covers FM and mixer snapshot access through the SB composite.

## Round 36: FM and mixer archive

Three sites in three files. nt_sbfm.c #3 restored, nt_sbmxr.c #2 necessary.
The FM part of nt_sb.c #4 is verified below, its other responsibilities
remain pending. No wire change, new storage or extra access path.

XP exposes AdlibRegister and Status as BYTE objects. The device archive
reads and writes both through sb_fm_fields. FMStatusRead only exposes
Status. Selecting an index cannot recover the previous selection. The
SoftPC composite now directly copies both values in the same order as
before, removing two calls, definitions and Compat declarations. Neither
a host handle nor a timer worker supplies these values. NTVDM64 has the
same globals without this standalone snapshot contract.

Relink the exhaustive FM test with the real Machine and existing audio
fixtures, removing local WinMM placeholders. The first private control
skipped ResetMidiParser from ResetAll. XP starts LastCommandLength at 1,
but idle parser restore expects zero. Both old and new controls failed
before FM checks. Initialize the parser as production does. Both x86
profiles pass 524288 combinations each on P35 and candidate with complete
SB capture/restore and assertions on both saved bytes. Omitting selection
fails the next data write, omitting status fails immediate readback.
Removing both fails as well. Keep the full matrix in the permanent test.

MixerSettings and MixerState instead use XP anonymous aggregate and enum
types. A second declaration would duplicate their private layouts. Mapping
raw bytes would couple a wire field to neighboring fields and padding.
The four bytes are independently readable including reserved bits, and
the selected register determines the next write. The archive names all
five fields. Omitting each restore assignment separately fails readback
in both production profiles. Replaying the setters instead emits gain
updates before DSP and MIDI restore, confirmed by the fixture callback
counter. The actual SbApplyMixer reaches MidiApplyMixer and active PCM.
Reading by address would change the selection and reset reads invoke
ResetMixer. Keep the five typed transfers each way in their defining
unit. NTVDM64 has the same anonymous types without these archive hooks.

Mirror +5/-14, Compat -2, other production unchanged. Build list +3/-4,
test +5/-7. 480 paths, 88 different, +3321/-3694 in 887 U0 and 608 U3 give 7015 lines. Effective 881 U0, +3321/-2727 or 6048 lines. One U0 and nine lines removed.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`6f7244ede6e637051105504a60246a142e17d92da3affbe1ced0a8039334e848`. Existing INIs and snapshots unchanged.
107 necessary, 771 pending, 13 restored, 6 excluded and zero temporary identities.
Next review covers duplicate PCM progress and DSP completion state.

## Round 37: DSP progress

One file, eight frozen points, each still contains other statements or
guards to review. #20 now spans two U0 hunks, split at a blank XP line.
XP GenerateHdrs and InitWave allocate WinMM wave headers and thread
events. CleanUpWave shuts them down. Reinstating those fragments leaves
the executor without a PCM block deadline or partial consumption result.
P35's thread restoration also proved the old processor signature differs.

DspProcessBlock is the sole writer to the private SB PCM stream. When
armed, DspServiceTransfer will not enqueue again. A new transfer cancels
the old deadline before preparing output. AutoInitEoiHook requires zero
transfer size. Output rate changes at prepare, close or archive recreation,
all outside the live deadline. Reuse DspOutputRate. Retries reset on arm
and the saved epoch is read only while an event exists. Archive recreation
sets the event to zero and the next arm supplies both values.

The PCM contract gives consumed <= submitted <= accepted in a stream
epoch. For this transfer's submitted prefix q excluding prior playback,
the old origin is accepted minus q. Clamping playback relative to that
origin is equivalent to subtracting min(q, accepted minus consumed) from
the queued cursor. Compute pending once in 64-bit arithmetic before
narrowing. Completion uses pending directly. Pause and capture skip the
query with no queued frames, while the timer still samples progress on a
fully consumed block. The event remains set through this query for epoch
validation. No new state, wire changes or host calls. NTVDM64 also caches
origin and rate. Verify its own producer and worker lifetime before reuse.

Relink sb-commands, sb-dma and sb-archive against SPC386 and SPC486,
with separate working directories because the fixture owns a fixed image
name. P36 and candidate pass all twelve runs. Extend the permanent test
with an earlier PCM prefix beyond 32 bits. With thirteen new frames queued,
seven old frames outstanding means zero new consumption, then three new
frames must be captured. Omitting the cap, counting older frames as new,
or ignoring partial playback fails in both profiles. Removing epoch
checking signals an interrupt in the fixture's forced epoch change.
That injection alone does not prove a production epoch change is possible.

Mirror +28/-39. Compat and other production unchanged. Test +15/-3.
480 paths, 88 different, +3309/-3693 in 888 U0 and 608 U3 give 7002 lines. Effective 882 U0, +3309/-2726 or 6035 lines. One U0 split, thirteen fewer lines.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`undefined`. Existing INIs and snapshots unchanged.
107 necessary, 771 pending, 13 restored, 6 excluded and zero temporary identities.
Next review covers actual PCM clear consumers and quick-event handle bounds.

## Round 38: PCM counter lifetime

Four frozen sites, one file. #20 includes both descendants of P37's
split. XP wave headers do not provide an executor-owned consumed cursor.
DspPendingSamples limits stream backlog to this block and DspPlayedSamples
skips querying an empty prefix during pause or save. P37 proves both
cursor arithmetic and the need for the cap. The device owns the DMA
cursor, so Compat does not need another block counter.

Trace every epoch writer in Lib PCM stream.c. Only clear increments it
and resets all three counts. Worker reports update submitted and consumed,
never accepted or epoch. The private stream in compat/sb_pcm.c has one
producer. Stop cancels first. A transfer replacement cancels before clear.
EOI cannot prepare a new stream with a live transfer. Pause samples before
set_active(false), then cancels the event and rebases queued to consumed
on the same executor. Failure stops service. Archive restore has no live
event or queued prefix when it deactivates output. Close also quiesces
the transfer. Each positive enqueue advances accepted by precisely the
accepted prefix. Thus accepted cannot fall below that prefix in production.

The old fixture incremented epoch in isolation, kept nonzero counts and
dispatched the old deadline. Replace that combination with DspSetRunning
and verify an actual clear, no deadline, IRQ or DMA advance. P37 and P38
pass sb-commands, sb-dma and sb-archive on both profiles. Omitting event
cancellation fails the deadline check. Keep both real stream failure
observations. The worker can fail after enqueue, before the scheduled
event. Removing the initial status read misses that error. Bypassing
completion progress fails the delayed IRQ test. Both negative controls
fail on both profiles. No change to Lib or Compat error propagation.

For #31, add_q_event_t forwards positive microseconds unchanged in
CPU_40_STYLE. add_event returns zero only for immediate dispatch, skips
zero and 0xffff for allocated handles and returns 0xffff on malloc failure.
The 65536-byte bound (round 4) limits the first product to 65537000,
including a retry. Small automatic blocks grow only below 1024 samples.
At 3921 Hz or above, delay is 1000 to 16715000 microseconds. Use IU32.
An x86 harness compiled both scheduler bodies with the same recording
event endpoint. All 15616918 comparisons matched: sizes 0 through 65536
for divisors 256 minus 1 through 234, plus seven boundaries at every
integer rate 3921 to 44100. Handle 1 succeeds and 65535 clears the
stored event and reports failure. NTVDM64 checks 1 and retains its
epoch. Check its own event provider and stream reset ownership before
adopting either change. Do not share a platform-specific sentinel.

Mirror +5/-14. Compat and other production unchanged. Test +18/-5.
480 paths, 88 different, +3300/-3693 in 888 U0 and 608 U3 give 6993 lines. Effective 882 U0, +3300/-2726 or 6026 lines. Zero net U0 removed, nine fewer lines.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`1a862c86ab580c295e5dcf9146d80567641d90ddaf66654ee4707ef220d689fd`. Existing INIs and snapshots unchanged.
109 necessary, 769 pending, 13 restored, 6 excluded and zero temporary identities.
Next review covers XP AutoInitEoiHook and the DmaDataToDsp return contract.

## Round 39: DMA block entry

Ten frozen sites in one file. Compare XP AutoInitEoiHook, DmaDataToDsp
and their standalone callers as one chain. The boolean result had only
two consumers, both immediately submitting a ready block. Call service
once at the end of successful capture. Failed capture returns before it.
Restore the XP declaration, definition, return contract, reset guard and
byte mask. SbDmaChannel is 1 on the product path. Start assigns DspMode
before calling and the EOI callback admits only Auto. Therefore XP's
DspMode test sees the same value as Mode. Preserve checking eligibility
before recording starting coordinates so rejected requests leave state
untouched. No host check or duplicate service path added.

Return the callback to its XP position with the original interface and
use the forward declaration also found in NTVDM64. Standalone registration
precedes its definition. Keep the live status, active block and reset
conditions for separate review. XP's WaveOut reopen and worker wake
cannot provide the partial PCM submission. NTVDM64 still uses an IBOOL
result and has a separate worker caller. Check that caller's behavior
before adopting a common VOID contract there.

P38, restored interface, final candidate and instrumented final candidate
pass both profile sb-commands, sb-dma and sb-archive links. In private
copies assert before every accepted block that mode agrees, transfer
size and both cursors are zero, the previous burst is inactive and
transfer status is OK. Start cancels first. EOI requires zero size and
successful output preparation. Completion and cancellation clear both
cursors and burst readiness. A restored zero size forces consumed and
queued to zero, and restore clears readiness. No other production writer
makes a nonempty cursor at zero size. Remove four repeated initializations.

The permanent fixture now tries zero and 0xffff after unmasking. Omitting
either comparison, the mask, immediate submission or the auto-init call
fails on both CPUs. Existing checks cover 32, 700 and 65536 bytes, both
directions, 16-bit wrapping, partial delivery and source mutation.

Mirror +64/-22 against P38. Compat and other production unchanged. Test +6.
480 paths, 88 different, +3289/-3640 in 886 U0 and 609 U3 give 6929 lines. Effective 880 U0, +3289/-2673 or 5962 lines. Two U0 and 64 lines removed relative to XP.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`df6c800fa7499fab401105bf306c27255a87a384547724ff1208a720d7bd60dd`. Existing INIs and snapshots unchanged.
109 necessary, 766 pending, 16 restored, 6 excluded and zero temporary identities.
Next review covers XP DspProcessBlock and per-block virtual DMA increments.

## Round 40: XP block processing

Eleven frozen sites in one file, plus a fresh reachability check of
excluded #86. The prior code reimplemented XP's once-per-block math in
DmaDataToDsp and called the partial queue pump DspProcessBlock. Restore
the actual XP function and calculation from the pinned blob. Input is
the captured transfer length, in 1..65536, representable by XP LONG.
Keep the mode for this block. Service handles a partial enqueue exactly
once per attempt and arms only after the full prefix has been accepted.
The former result and burst-ready check after successful pumping was
redundant. No helper, alternative queue, new state or wire change.

The original WaveBlockSizes index requires a populated header ring.
XP's ReleaseSemaphore and Sleep(0) hand off to another thread. There
is no such consumer here. The executor starts block processing directly.
A blocking wait for another burst would prevent its own continuation.
Compat provides ordered PCM acceptance and lacks guest DMA mode and
query history. No host conversion can recover decrement and 16-bit
wrapping from a linear span. Private contiguous SAS and increment-only
controls both fail PCM byte comparison on both profiles. Changing the
source after capture also verifies the lifetime of the copied block.

Both x86 profiles pass sb-commands, sb-dma and sb-archive with P39 and
the restored calculation. Eight sizes/query pairs in both directions
include zero queries, the 1024/1025 boundary, both limits, truncation to
zero and the full 65536 bytes. Skipping query reset or changing the
threshold fails. The first partial-write check missed a later retry
that recomputed the increment. Check again at full acceptance. Both
profiles now reject that control. Retaining XP's four unused locals
produces identical 30525-byte objects to omitting them on each profile.

Revisit P35 after restoring the signature. Reintroducing #86 now
compiles, but both private links fail on GenerateHdrs. Restoring it too
attempts pointer assignment to the fixed array. The snapshot copies the
full array independently of native resources. No worker caller appeared.
The exclusion still matches the frozen payload. NTVDM64 retains the XP
worker-side calculation and separately computes increments for its PCM
path. Reuse the XP calculation once per accepted block there only after
confirming worker selection. Do not import either worker or a second pump.

Mirror +98/-37. Compat and other production unchanged. Test +22/-14.
480 paths, 88 different, +3277/-3567 in 881 U0 and 610 U3 give 6844 lines. Effective 875 U0, +3277/-2600 or 5877 lines. Five U0 and 85 lines removed relative to XP.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`45e9685402083a43850efb89d984f3b4c214ecf16b3c63b09593372833bc09a9`. Existing INIs and snapshots unchanged.
112 necessary, 760 pending, 19 restored, 6 excluded and zero temporary identities.
Next review covers the remaining DMA data layout, mode and readiness obligations.

## Round 41: DMA direction

Eighteen frozen sites in one file. XP uses forward addresses in short
commands, table accesses and position queries. Direction comes from
the DMA mode read by QueryDMA. An unsigned displacement negated when
bit 5 is set, narrowed to 16 bits, is its own inverse for converting
a register distance back to sample count. Pass the full logical block
length before narrowing. Absolute frame counts stay independent. The
controller page must not change on a low-word wrap. Applying direction
inside SetDMACountAddr would also reinterpret absolute register writes
and would miss source fetches, positions and the saved internal cursor.

The VDD_DMA_INFO definition matches the Windows SDK nt_vdd.h field
layout exactly. Both production command lines fail without it and
cannot include that SDK header. Keep a single declaration here with
the local operation. Neither profile emits a separate DmaDelta symbol.
NTVDM64 uses the same nine operations inline. Its native SDK imports
differ but the direction operation can be shared in source.

Relink both machine profiles against the actual device fixture. P40
and P41 pass sb-commands, sb-dma and sb-archive. Retain only forward
movement at each of the nine sites in turn. All eighteen controls fail:
final address, short single and auto commands, first and second table
increments, block data, relative distance, small address and large
address. DMA channels 1 and 3 feed SbGetDMAPosition on low register
reads in at_dma.c. There is no XP reader thread to take DspLock, no
initialization for that critical section and no matching lock for either
UnlockDsp. Checking HWaveOut instead of actual readiness misses all
queries. Restoring the XP small offset or omitting 16-bit reduction
fails. The large XP expression reached the same limit after 100 reads.
With a submitted 1025-byte block and two queries from 0xfff0 or 0x0010,
expect addresses 0x20070 or 0x2ff90 and count 0xf80. The isolated XP
expression fails on both CPUs. Add this early observation permanently
with the readiness fixture review.

XP packs page << 28 in a DWORD then calls Sim32pGetVDMPointer.
Both profiles leave that symbol unresolved. Even interpreting the
packed segment and offset locally cannot recover lost high page bits.
The silence test at 0x221000 fails this control. Omitting any of the
three SAS writes independently fails silence or table byte checks.
Add both wrap directions on page 0x22 to the permanent table test.
Keep the shared dma_system_address calculation also used by NTVDM64.

Mirror +14/-21. Compat and other production unchanged. Test +11/-5.
480 paths, 88 different, +3270/-3567 in 881 U0 and 610 U3 give 6837 lines. Effective 875 U0, +3270/-2600 or 5870 lines. Zero net U0 removed, seven fewer lines.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`88daf18d5374897b5ecd8416ee2d62f3ac55b22b2c489870cecc2de0650af7f3`. Existing INIs and snapshots unchanged.
125 necessary, 747 pending, 19 restored, 6 excluded and zero temporary identities.
Next review covers single-byte SAS primitives and actual DMA readiness.

## Round 42: DMA byte access

Six sites in nt_sbdsp.c. P41 demonstrated the lost high DMA page with
the XP pointer. ccpusas4.c dispatches one phy_w8 or phy_r8 per byte in
the two physical string operations. For length one, call the corresponding
SAS byte primitive directly at all four sites. Both CPU objects replace
the string dependencies with those same byte targets. No speed claim.

XP checks HWaveOut and coordinates a worker. Neither owns progress here.
Only DspServiceTransfer on an active transfer sets bWriteBurstStarted,
after complete submission. Cancellation clears readiness before stopping,
as do pause, completion and restore. Reset stops the transfer. There is
no concurrent wave worker. Remove the redundant activity predicate.
The old fixture forced a stopped but ready combination. Program DMA and
use the actual start, service and stop calls instead. Check both directions
and modes, channels 1 and 3, 256 versus 257 bytes, seven bytes submitted
and a full submission, including the early 1025-byte observation from
P41. In isolated links on both CPUs, old and new pass sb-commands,
sb-dma and sb-archive. Removing either remaining predicate advances
the address too early. NTVDM64 retains string operations and an activity
check. Its service and cancellation ownership need independent review.

Mirror +5/-6. Compat and other production unchanged. Tests +29/-26.
480 paths, 88 different, +3269/-3567 in 881 U0 and 610 U3 give 6836 lines. Effective 875 U0, +3269/-2600 or 5869 lines. Zero net U0 removed, one fewer line.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`9cf09bf7f1687e35b190277f5fc909fbf02cbc3077a54b82841f264d6fdcdfb3`. Existing INIs and snapshots unchanged.
130 necessary, 742 pending, 19 restored, 6 excluded and zero temporary identities.
Next review covers the XP wave initialization entry and its DMA bindings.

## Round 43: Wave initialization

Five frozen DSP sites across the initialization boundary and one
production caller in nt_sb.c. XP and NTVDM64 declare and call
PrepareWaveInitialization. Use that existing nt_sb.h ABI in place of
SbInitializeDMA, including all seven fixture calls. Remove the private
Compat declaration. No forwarding function. The three XP assignments
remain unchanged. SbInitialize sets the configured channel first.
dmaGetAdaptor returns the address of static storage. This operation
cannot fail. Do not add a failure branch or bring in another host API.

Full XP body links fail on both profiles at GenerateHdrs. Restoring that
allocator too would allocate a WaveOut header ring and create handles
without a reader or cleanup in the direct PCM service. There is no
VirtualAlloc page requirement or thread sharing the DSP lock. A private
one-time page latch also fails sb-dma on both CPUs after the fixture
changes channel. Production fixes channel 1, so this fixture difference
alone does not justify extra production paths. Both original SoftPC and
the restored entry pass sb-dma, sb-commands and sb-archive in isolated
links for both CPUs. NTVDM64 has additional wave resources. Compare
the common signature and three assignments independently of their lifetime.

Mirror +23/-2. Compat -1. Other production unchanged. Tests +7/-7.
480 paths, 88 different, +3269/-3546 in 879 U0 and 611 U3 give 6815 lines. Effective 873 U0, +3269/-2579 or 5848 lines. Two fewer U0, 21 fewer lines.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`e2a5afe1d816529183a0dbc52dee1176f7428f712a04de3900dfd0a4b45d0edf`. Existing INIs and snapshots unchanged.
132 necessary, 738 pending, 21 restored, 6 excluded and zero temporary identities.
Next review covers DMA capture coordinates, reset and rejected requests.

## Round 44: DMA capture and reset

Seven frozen sites in nt_sbdsp.c. Reconsider P39. QueryDMA already
records the sampled registers even on rejection. The two starting fields
can likewise record that sample. Their inactive archive bytes can change.
Start cancels old work and auto EOI excludes in-flight blocks. No completion
or position query can use these coordinates until the next accepted
capture overwrites them. Restore XP order, comments and transfer trace.
Keep the P41 physical byte cursor. Counter 65536 must fit, address wraps
within the page. Restoring LockDsp and UnlockDsp fails both links on
the Rtl pair. Linking more libraries would still leave an uninitialized
critical section and no parallel reader (P43).

Early XP position enable is observable. Mask channel 1, request 1025
auto bytes, set the next block to 256, unmask and issue DSP_GENERATE_INT.
After actual PIC acknowledgement and EOI a query must leave address
0x21234 and count 0x1000 intact. XP latches the earlier large size and
fails both profiles. Moving the XP conditional after admission passes
but costs two extra additions compared with the single assignment and
relies on previous cleanup. P43 and final pass sb-dma, sb-commands and
sb-archive on both CPUs. NTVDM64 also samples only on admission. Review
the order there independently, retaining size eligibility on admission.

XP ResetDSP fails both links on StopDspDmaThread. Its worker completion,
semaphore and startup events have neither allocation nor consumer here.
Omit StopDspTransfer and the ordinary reset after high-speed exit leaves
PCM open on both CPUs. NTVDM64 shares that stop operation. Remove only
ResetState initialization and port 22e reports a second reply after
reattach. NIDDB_System_Reboot calls SbTerminate and host_reset calls
SbInitialize in the same process. A pulse begun before reboot cannot
finish in the next device lifetime. Keep one reset at the parser owner.

Mirror +9/-2. Compat and other production unchanged. Tests +20/-0.
480 paths, 88 different, +3267/-3537 in 879 U0 and 611 U3 give 6804 lines. Effective 873 U0, +3267/-2570 or 5837 lines. Zero net U0 removed, eleven fewer lines.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`7d58b4284595793df2d6f4026cc523559db28332db4e8a5d4f4e9a3dafb53867`. Existing INIs and snapshots unchanged.
139 necessary, 731 pending, 21 restored, 6 excluded and zero temporary identities.
Next review covers DSP MIDI framing and partial-command snapshot state.

## Round 45: DSP parser state

Seven sites in nt_sbdsp.c. P4 proves all three writers of blockSize
and restored values fit a byte. Use BYTE with the existing table byte,
keeping XP expressions and the archive format. A low byte in progress
cannot overwrite SBBlockSize while the previous block still serves
position queries. In private links restore the XP function-local storage
in turn. Changing the length between capture and restore breaks the
completed block size. Restoring table locals loses the guest byte 0xe2
after a saved first byte. DMA memory is writable and cannot recreate
that value or parser phase. Keep the sole copy accessible to the codec.

P39-P42 exercise frozen data during partial submission including a
65536-byte block. XP PUCHAR DspBuffer belongs to GenerateHdrs, absent
after P43. A pointer alone has neither storage nor the extent required
by capture, restore and size validation (four bytes on these profiles).
Adding a dynamic lifetime duplicates the fixed upper bound. NTVDM64
keeps a separate transfer array beside its WaveOut resources.

WriteCommandByte receives opcodes, DspWrite selects a state from a
different domain. The XP MIDI cases in the latter switch cannot consume
the command. Remove the poll or UART dispatch and a payload equal to
DSP_GET_VERSION incorrectly produces data at 22e after 38h or 34h.
Check through ports before any state assertions, retaining coverage for
35h through 37h and all 256 payload values. Returning to command after
one byte cannot implement UART framing until reset. These rules match
NTVDM64. Its BufferMidi call would break SoftPC's MPU-only contract.
With the broad DSP sweep omitted in a private control, restoring the
call after 38h submits an MPU note early: 90h, 60 on 330h then 38h,
34 on 22ch, before velocity 127 on 330h. A check inside BufferMidi
cannot distinguish the source. Omit only that call. Both CPUs reproduce
these controls and pass sb-dma, sb-commands and sb-archive before and
after narrowing.

Mirror +1/-2. Compat and other production unchanged. Tests +8/-1.
480 paths, 88 different, +3266/-3537 in 879 U0 and 611 U3 give 6803 lines. Effective 873 U0, +3266/-2570 or 5836 lines. Zero net U0 removed, one fewer line.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`eeabd49316a9f618422132edc7128d579fb2f405cd796a1f9c30dc4ef5dd9e49`. Existing INIs and snapshots unchanged.
145 necessary, 725 pending, 21 restored, 6 excluded and zero temporary identities.
Next review covers DSP auto-mode ownership and completion state.

## Round 46: DSP mode and snapshot

Ten sites in nt_sbdsp.c. XP and SoftPC assign Auto only after attaching
the hook and switch to None on exit. Starting Single removes it. Reset,
stop and snapshot preparation also exit before starting again. No other
production source registers it. A pending transfer is Single only in
Single mode. None with a block still in flight is the last auto block
after STOP_AUTO. Use the auto timing rule there, without reinstalling
the hook. No active block survives a stop or new start. Remove both
parallel flags. NTVDM64 still has its own thread entry and mode writes.
Verify its additional transitions before sharing this simplification.

On both CPUs, unconditional registration loses a repeated auto start.
Missing registration loses block two. Omitting restore registration also
loses block two, while treating None as Auto on restore occupies the IRQ
after the last block. Exercise stopping during partial submission and
restoring before completion. Omitting mode or activation breaks first
submission. Omitting pause release initially passed. Allow auto restart
after a paused EOI without a CONTINUE command and it stalls at 64 bytes
instead of 96 on both profiles, matching XP's explicit pause release.
Dropping the startup error loses the actual unsupported PCM open result.
Registration conflicts need separate review because only the fixture
installs a competing callback.

The executor cannot capture inside synchronous ResetAll. The partial
pulse is ResetState, retained. bExitDMAThread and bDspReset are clear
at observation. DMA page and mask are read only after QueryDMA before
capture, never to play the frozen block. Keep dma_status, used in
SetDMAStatus, and actual mode and cursors. Re-arm clears PreviousWaveOutPos
before any query or completion. Derive position eligibility from transfer
size, independent of subsequent guest block commands. Omitting it passed
the small archive tests but fails actual DMA readback after partial
capture and restore at 257 and 1025 bytes. Include this case permanently.
TimeConstant fits a byte or 0xffff. The programmed size is two bytes
and the pending low byte is one. Wire widths enforce both bounds,
replacing an impossible malformed low-byte test. Transfer size still
allows 65536. The SCPC reader is not retained.

First full unit run failed FM-only restore: the fixture initialized
MIDI alone and serialized an uninitialized DSP (zero means Auto).
ResetDSP requires the PIC dispatch and a master controller. Binding only
dispatch recurses through SWPIC_clear_int without ica0_init. Initialize
both before resetting DSP. Preserve all FM transition and restore checks.
The production path already initializes the PIC and calls ResetAll.

Both existing SCPC and migrated SCPD files round trip byte-exactly via
their respective complete production image codecs in both profiles.
Only magic, device length and DSP fields change. Each loses 19 bytes.
Repository snapshot SHA-256
`dbace70cc7206ad9ccbf58c57e718ff07251300e0b7aa44b66cbe262ddce3041`.
Win95 snapshot.95 SHA-256
`f17ef931acd41367d65f4391ea38f7fccb9a8edf8a143ddb72cb18321fe8d346`.
This verifies encoding, not visual guest boot. Existing INIs unchanged.

Mirror +9/-35. Compat +8/-18. Other production +1/-1. Tests +27/-13.
480 paths, 88 different, +3241/-3538 in 877 U0 and 610 U3 give 6779 lines. Effective 871 U0, +3241/-2571 or 5812 lines. Two fewer U0 and 24 fewer lines.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`ea49f484a218f1adb28f0aade7feb00b0a633f3cf840f4e9c0c8c2a5f4185816`.
147 necessary, 722 pending, 22 restored, 6 excluded and zero temporary identities.
Next review covers PCM startup and the XP auto-mode registration sequence.

## Round 47: DSP startup

Ten DSP sites. Only startup and restore register AutoInitEoiHook.
SbInterrupt is fixed to 5. No other production caller registers any
hook. P46 established the lifetime: stop, reset, entering Single and
restore preparation all withdraw the matching callback. On successful
entry to Auto use XP direct registration. NTVDM64 also has a separate
thread route. Its additional ownership needs independent verification.

Remove only the injected competing owner from the DSP failure fixture.
Retain the dedicated conflict tests for Compat, PCM open and enqueue
failures. Replace that scenario with STOP_AUTO while inactive, auto start,
pause and another explicit auto start without CONTINUE, followed by
single-cycle transfer and an observation of the released slot. Skipping
the idle exit-flag reset or pause release loses the second 32 frames.
Omitting ExitAutoMode does not discard the preceding auto samples.
Since it sets None, a subsequent Single test in the clear predicate
is redundant. Clearing every time also fails repeated auto playback.
Repeated registration without the transition test happens to pass now
because Compat rejects a duplicate. Avoid that redundant call.

DspCancelTransfer has two callers: successful entry has OK already and
stop publishes the PCM result itself. The intermediate status is never
observed. SoftPC and test PCM writers both set the accepted count before
any return. The real writer enforces 512 frames, forwards partial
acceptance and explicitly zeros the output on errors before enqueue.
SbGetStatus uses DspGetStatus without enqueue or event side effects
during capture, attach and platform checks. XP WaveOut has no such
executor service. Both profiles pass commands, DMA and archive before
and after. Calling XP StartDspDmaThread directly fails both links.
DisplaySbMode also requires the excluded REPORT_SB_MODE profile.
Keep the four call sites open for paired assessment. Removing the prior
status check passed the initial suite, requiring a consecutive-command
control before any conclusion.

Mirror +5/-9. Compat and other production unchanged. Tests +9/-4.
480 paths, 88 different, +3237/-3538 in 877 U0 and 610 U3 give 6775 lines. Effective 871 U0, +3237/-2571 or 5808 lines. Zero net U0 removed, four fewer lines.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`9d66d87b59fbf1476be1b71e8542d2f06f112608d89d497c8a02a6a5b84670f1`. Existing INIs and snapshots unchanged.
148 necessary, 721 pending, 22 restored, 6 excluded and zero temporary identities.
Next review covers service eligibility, consecutive commands and EOI dispatch.

## Round 48: DSP service and EOI

Five frozen DSP sites. Start sets active before a successful capture.
Stop and reset cancel the block before clearing active. A valid restored
block preserves that relation. P46-P47 established that only auto mode
registers the callback. Exit removes it before clearing the PIC. Reset
does not yield the executor inside the synchronous transition and the
XP capture path itself checks reset. Remove three redundant conditions.
Return the existing transfer status on every ineligible service call.

Private links on both CPUs pass commands, DMA and archive before and
after. Remove the first-failure gate in StartDspTransfer: the original
suite passes. A second command before the next platform service instead
reopens PCM after an unsupported open. Preserve the first failure.
Omitting guest pause advances seven accepted bytes when capacity returns.
Omitting output suspension consumes data on a parked executor event.
The platform invokes the executor callback before SbService, including
the stop observation path. Omitting the empty-block check reaches a
zero-rate deadline without audio. Omitting the pending-event check arms
duplicate deadlines. P40-P42 and P47 show why partial writes must keep
the queued count and retry only on the next service opportunity.
Neither XP's header queue nor Compat owns this guest command state.

ica_clear_int issues a negative notification distinct from normal EOI.
Removing that check captures block two early. Removing pause or block
eligibility originally passed. Invoke SbService after continue and a
paused EOI now spuriously plays another block. Overwrite byte eight after
seven accepted frames and issue DSP_GENERATE_INT followed by real PIC
acknowledgement. Without the in-flight check, the remaining frozen data
changes in both directions. Finally fail speaker gain between completion
and EOI. Omitting the callback status test loses the error and restarts
playback. Retain all four predicates. NTVDM64 still has an independent
worker path. Check its mode and reset ownership before removing gates.

Mirror +3/-5. Compat and other production unchanged. Tests +17/-1.
480 paths, 88 different, +3235/-3538 in 877 U0 and 610 U3 give 6773 lines. Effective 871 U0, +3235/-2571 or 5806 lines. Zero net U0 removed, two fewer lines.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`836023f48df080df31c9d565809b52d6cddfda5379939abd373a039efb37a662`. Existing INIs and snapshots unchanged.
152 necessary, 717 pending, 22 restored, 6 excluded and zero temporary identities.
Next review covers completion retries and the PCM reset flag.

## Round 49: DSP completion retries

Nine DSP sites. XP DspThreadEntry waits only if the guest has polled
large-block position. XP sets the single threshold to four samples and
sets NextWaveOutPos to zero on the tenth unsuccessful observation.
The original WaveOut restart protocol does not describe the PCM queue.

DspArmCompletion resets PreviousWaveOutPos. Only SbGetDMAPosition
increments it, only in Single mode. Auto never reaches the 0x20 retry
threshold. Starting another block cancels the old completion, and restore
rearms from zero. Thus only a watched Single can exhaust the checks.
No auto hook is then registered. The next explicit start from Single or
None already clears PCM in StartDspTransfer. Stop closes or clears it.
Remove DspResetOutput and its duplicate operation, including the dead
restore and stop assignments. Keep XP's 0xffff sampling sentinel. The
high-speed flag clears at single arm as in XP, before reset decides
between leaving high speed and full teardown. NTVDM64 retains the flag
and separately updates PreviousWaveOutPos on its worker path. Check those
writers before applying this simplification there.

For both CPU links test a polled timeout with programmed increment and
decrement, reprogram DMA and enter either single or auto playback.
The real submission fixture records two stream clears in P48 and one
now, with the same 1025 accepted bytes. No wall-clock speed claim.
Keep zero and exactly four samples outstanding in separate cases.
Using >= 4, nine checks, eleven checks or retrying without polling
fails DMA address or IRQ timing on both CPUs. Commands, DMA and archive
pass with both expected clear counts. Removing cancellation of the event,
clearing its handle, discarding transfer counters or retiring readiness
individually fails deadline or partial playback checks. Omitting final
DMA commit, terminal count, IRQ, counter retirement or readiness release
fails address, status, PIC or subsequent playback checks. Omitting
terminal count passed commands alone but failed sb-dma status reads.

Mirror +4/-14. Compat and other production unchanged. Tests +9/-1.
480 paths, 88 different, +3226/-3539 in 876 U0 and 610 U3 give 6765 lines. Effective 870 U0, +3226/-2572 or 5798 lines. One fewer U0 and eight fewer lines.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`3f68585a1abb0fb843d1b9df539b6523233436b160b34c04290b0a04762da3e8`. Existing INIs and snapshots unchanged.
154 necessary, 715 pending, 22 restored, 6 excluded and zero temporary identities.
Next review covers shared DMA retirement and the PCM output lifecycle.

## Round 50: DMA retirement

Ten sites in nt_sbdsp.c. P49 proved both counter and readiness resets.
Replace the two copies with one end operation. Cancellation passes the
pending handle. Completion has already consumed the event and passes
zero. The first no-argument candidate also passed but both compilers'
profile objects grew a delete_q_event reference in DspCompleteBlock
after the interrupt. Passing the actual pending handle avoids it. Both
objects retain four delete references, none in normal completion.
No callback order or new transfer state. XP's worker cleanup cannot
cancel a quick event. NTVDM64 has similar retirement code but its
additional thread entry must be checked before unifying.

GetSamplingRate clamps non-sentinel input to a positive supported rate.
The sentinel selects the existing rate. A closed stream with no rate
is not a valid active auto block. A new start then calls PCM clear
outside Auto. Removing the zero-rate check failed only because the
fixture asserted a stream existed. Compat sb_pcm.c returns INVALID_STATE
without touching a null stream. Its dedicated test checks that contract.
Match it in the fixture. The old invalid-state assertion after closing
the stream still passes. Omitting the sentinel itself instead fails
that direct close case even without tests of the internal flag. Keep the
paired command and snapshot question open.

Stop has different semantics from a new start. A high-speed open failure
followed by a guest reset must leave high speed without clearing a
nonexistent stream. Omitting the output test in stop initially passed,
then failed that sequence on both CPUs. Removing PIC clear leaves IRQ5
pending. Dropping delay withdrawal passed after dispatch, because the
timer had already expired. Observe DelayIrqLine before dispatch and both
profiles fail. An uncleared delay would mask the next request. Removing
reset deactivation leaves stale activity. Dropping close failure or rate
reset permits reopening an owned stream or using a closed one. Dropping
suspension reset stalls the next transfer. Omitting speaker reset
initially passed. Mute, reset, restart and write mixer volume in a
private control: gain remains zero on both profiles. P49 and final
pass commands, DMA and archive. Recheck the mute case in mixer review.

Mirror +11/-14. Compat and other production unchanged. Tests +6/-1.
480 paths, 88 different, +3223/-3539 in 876 U0 and 610 U3 give 6762 lines. Effective 870 U0, +3223/-2572 or 5795 lines. Zero net U0 removed, three fewer lines.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`8cfaa78614f095ce0b261abfed4ce9dbfd2a0c4ec1ece17d7561bf1b70a1628c`. Existing INIs and snapshots unchanged.
159 necessary, 710 pending, 22 restored, 6 excluded and zero temporary identities.
Next review covers XP CleanUpWave and standalone sound termination.

## Round 51: Wave cleanup

Seven frozen sites across nt_sbdsp.c and nt_sb.c. XP SbTerminate uses
SbCloseDevices to reach CleanUpWave behind a second devices-active
flag. Here machine destroy, reset and platform shutdown call SbTerminate
on the executor. Use the existing attachment test and XP header
declaration. Restore CleanUpWave through ResetDSP. The full reset now
uses P50 retirement with close, clears the partial reset pulse and
resets the DSP command machines before port disconnect. New attachment
initializes these again before port use. No extra device flag or worker.

Isolated SPC386 and SPC486 links ran commands, DMA and archive on
the previous and restored paths. Skipping bExitDMAThread leaves activity
after failed destruction and retry in verify_sb_ports. The existing
test covers retained RAM, second detach, reattachment and an unfinished
pulse. Full XP cleanup fails at DspBuffer = NULL on both targets. The
array supplies DMA capture and archive storage. It has no VirtualAlloc
owner. No allocated WaveHdrs, WaveBlockSizes or six worker events exist.
Restoring those resources in Compat solely to release them creates
a second lifetime. NTVDM64 actually allocates the wave storage and
retains that tail. The standalone queue needs the callback address in
compat/devices/archive.c for SB_COMPLETION, unlike XP's worker.

The separate close after detach is unchanged. A failed destruction
can leave a stream for a later detached retry. This does not prove
that two close calls within one termination are required. Track that
question with the MIDI result and disconnection sites.

Mirror +32/-1. Compat, other production and tests unchanged.
480 paths, 88 different, +3229/-3514 in 872 U0 and 611 U3 give 6743 lines. Effective 866 U0, +3229/-2547 or 5776 lines. Four fewer U0 and 19 fewer lines.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`21bf443d5e21b132b6891bd3c8f917b3d7671351b624f4ae39605f380f99611d`. Existing INIs and snapshots unchanged.
161 necessary, 706 pending, 24 restored, 6 excluded and zero temporary identities.
Next review covers PCM park and resume, speaker gain and mixer updates.

## Round 52: PCM transitions

Six sites in nt_sbdsp.c. XP PauseDMA and ContinueDMA are guest commands.
They do not park the host stream. platform.c changes executor clock
state through SbSetRunning independently. Lib stream.c clears the queue
on deactivation. Compat has neither the guest DMA prefix nor the event
handle. Measure the consumed prefix first, share one active call and
commit suspension only on success. Resume services the remaining bytes.
Pausing retires the deadline and readiness. SbGetDMAPosition reads
readiness before updating the guest address. XP PauseDMA also yields
based on wave position, a separate question.

Both CPU profiles passed commands, DMA and archive before and after.
Removing the host operation or active call fails the cleared queue check.
Skipping resume service leaves no burst. Omitting rewind loses the
unplayed suffix. Leaving readiness set misreports the parked burst.
Omitting the post-call check initially passed because the failure test
ran after completion. With a 1025-byte transfer in flight, failed park
leaves Lib active. Only the unchecked variant cancels its live deadline.
Check retention and no IRQ or guest address advance on failed dispatch.

XP SetSpeaker depends on HWaveOut. This product opens a Lib stream.
Dropping the speaker assignment fails mute and dropping its reset leaves
gain at zero on a mixer write after restart. Add the latter sequence.
NTVDM64 uses the same SetSpeaker body but retains the wave worker and
does not have this executor suspension entry. P34 covers channel writes.
Check the second gain update during restore separately.

Mirror +8/-11. Compat and other production unchanged. Tests +14/-2.
480 paths, 88 different, +3226/-3514 in 872 U0 and 611 U3 give 6740 lines. Effective 866 U0, +3226/-2547 or 5773 lines. Zero net U0 removed, three fewer lines.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`05fff5a9ec4206728a1e80de690886540b819e444c6cb198961626fa8a1c471b`. Existing INIs and snapshots unchanged.
164 necessary, 703 pending, 24 restored, 6 excluded and zero temporary identities.
Next review covers duplicate DSP state and gain updates during archive restore.

## Round 53: Archive park

Four sites across nt_sb.c and nt_sbdsp.c. XP and NTVDM64 have no
corresponding standalone archive boundary. archive.c first requires
successful prepare_sb. StopDspTransfer(TRUE) retires the current
completion and burst and closes PCM, setting suspension false and
status OK. Restoring the event queue installs the saved event in the
queue, not in the DSP variable. No DSP execution intervenes. Remove
four repeated writes. With queued equal to consumed, P52 park does
not query native progress. It suspends the opened stream and leaves
the saved prefix intact. The open failure status still prevents park
and aborts restore. No archive format or guest media change.

The mixer registers are restored before opening the stream. Compat
sets voice gain at open and the Win32 platform clear resets playback
and submitted frames but never platform->gains. Avoid a second worker
control request for that same gain. MIDI still has a separate target.
No extra Compat state. Initial fixture assumed ResetAll unmuted every
stream. It calls ResetDSP without always requesting full close. Both
old and new failed that assumption. Explicitly issue speaker on or off
through the guest command and verify the corresponding restored gain.

SPC386 and SPC486 passed commands, DMA and archive on old and new.
Unconditional voice gain fails muted restore. Skipping park leaves the
stream active. Omitting the queued prefix loses the consumed count.
Leaving the restored completion in the queue advances DMA incorrectly.
Keep that cancellation separate from retiring the pre-load transfer.
No claim on remaining archive validation or field minimality.

Mirror +2/-7. Compat and other production unchanged. Tests +2.
480 paths, 88 different, +3221/-3514 in 872 U0 and 611 U3 give 6735 lines. Effective 866 U0, +3221/-2547 or 5768 lines. Zero net U0 removed, five fewer lines.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`56ec152b4a3a4232fe0f4add8e55c6416d8113cacf8714cc96e9d5e9d947574f`. Existing INIs and snapshots unchanged.
165 necessary, 702 pending, 24 restored, 6 excluded and zero temporary identities.
Next review covers CHAIN2 text geometry and dirty-line stride.

## Round 54: CHAIN2 text

27 frozen sites in gfx_updt.c, #19 through #45. vga_mode.c registers
normal, split, wrap and wrap-split handlers. vga_prts.c updates the
start on CRTC 0C/0D writes and checks for crossing into wrap. Moving
back below the boundary need not reselect the handler immediately.
Preserve both crossing and noncrossing paths. Plane selection can
start at EGA_planes or EGA_planes+2. nt_text copies a cell every eight
bytes and steps rows by four times logical pitch. XP assumes four
bytes per cell. Correcting only the final painter cannot repair a
missed change, a stale shadow or a redundant repaint. Compacting
storage in Compat would duplicate the shadow or conflict with actual
CHAIN2 writes and plane selection. NTVDM64 uses the earlier explicit
forward and reverse scaling and could adopt this representation after
checking its own plane and text consumers.

For #19-21 retain three adaptations but reduce ten lines to six.
The comparison now names a cell as four USHORTs at the declaration
and row pointer. The existing accessor reads word zero. No wider or
unaligned load, hidden offset arithmetic or new macro. The XP loop,
postincrement, backstep and tail scan are verbatim. The three live
differences are accessor, type and row start. Restoring all XP scan
lines, halving the row displacement alone or halving the cell stride
alone repaints unchanged rows on both profiles.

For #22-23, #25-40 and #42-44 restore each XP site independently.
The original uniform plane fill and a first attempt repeating every
256 cells masked some wrong page choices. Encode both halves of the
cell number. Now every individual reversal fails. Full copies mismatch
the character or attribute. Incremental scans miss the first changed
character or last attribute, or repaint unchanged cells. For #39 a
complete repaint happened to repair the shadow. Count painted rows
to distinguish it from the one changed row. For #28 the initial
pointer already has the correct page. Nothing advances it on the
noncrossing path. Delete the reassignment and retain the next XP line
number 880. Both CPU profiles pass the combined full and incremental
tests for both plane pairs. No speed claim.

For #24 a runtime pass with an unprototyped callback is inconclusive.
With the real nt_text five-integer signature visible at the call, XP
fails compilation on both targets. Height controls clipping and row
iteration. The single-cell erase needs height one. In contrast #45
passes an attribute to nt_paint_cursor. platform.c installs only
nt_video_funcs. Preprocessing both targets removes the sole trace use.
The cursor sink only moves the cursor. Restore XP despite its different
attribute address. This does not change text painting. NTVDM64 should
check its own cursor sink and diagnostics before matching.

For #41 CRTC 13 accepts zero, making the row divisor zero. A 256-row
pitch of 512 and start one reaches byte 131074 despite the last
visible word fitting. Conversely 512 rows at pitch 256 and 160 columns
fit the 131072-byte shadow but the last visible row exceeds the plane.
769 rows at pitch 160 fit both byte limits but exceed dirty[768].
Keep all four conditions. The register fixture adds the zero and
full-copy-only cases. A host clip would run after the reads.

Mirror +9/-9 including line control. Compat and other production
unchanged. Tests +67/-3. File 105/376 to 104/369.
480 paths, 88 different, +3217/-3511 in 871 U0 and 610 U3 give 6728 lines. Effective 865 U0, +3217/-2544 or 5761 lines. One fewer U0 and seven fewer lines.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`d2930a513546cccad76062154f1881952a774a4d755d436a1bfd42b1aee82c37`. Existing INIs and snapshots unchanged.
191 necessary, 675 pending, 25 restored, 6 excluded and zero temporary identities.
Next review covers CHAIN2 CGA graphics full and partial bank traversal.

## Round 55: CGA banks

Eleven sites in gfx_updt.c, #46-56. BIOS mode 4 on VGA uses
cga_med_graph_update and its CHAIN2 path. nt_cga.c advances byte
addresses by one then seven. The dirty shadow stores two consecutive
bytes for every eight in the source. The XP four-byte spacing cannot
be repaired in a painter that never receives missed rectangles.
Changing global storage would also break text, the paired planes
and the write rules. NTVDM64's function is identical after CRLF
normalization. Using pointers to two-word arrays instead changes
the declarations, casts, comparisons and copies for the same 104
U0 and 369 lines. Four-word arrays give 108 and 383. Neither offers
the text loop's benefit. Retain the existing single-line corrections.

Current and full XP group tested on both CPUs. XP fails full shadow
comparison. Restore each site separately on SPC486. A full 8192-pair
pattern, sparse updates in both banks starting at row three and an
unchanged follow-up distinguish nine reversals. The two reverse
searches initially pass because they copy the right bytes and make
the same number of calls. Measure actual bounds for changes at byte
4 and byte 73. Both current rectangles start at x=32 with width 70
at y=12 and 14. XP #48 produces width 76 at y=12, XP #53 width 76
at y=14. The exact bounds check rejects each on both CPUs. Keep the
corrections for six fewer source bytes converted per affected row
in this case. No general timing claim.

Mirror, Compat and other production unchanged. Tests +46.
480 paths, 88 different, +3217/-3511 in 871 U0 and 610 U3 give 6728 lines. Effective 865 U0, +3217/-2544 or 5761 lines. Zero U0 and zero lines removed.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`762f186dedb57905d1e563e89cda1d63ab8c6c49d7643c2bb2c84f89750439ef`. Existing INIs and snapshots unchanged.
202 necessary, 664 pending, 25 restored, 6 excluded and zero temporary identities.
Next review covers EGA and VGA dirty record alignment and painter arguments.

## Round 56: Dirty alignment

Thirty frozen sites in gfx_updt.c. The ordinary search used to split
a byte origin into quotient and remainder only to recombine them.
The row record held a relative correction. Callers then had to
supply a matching alignment again to both painters and both clears.
Pass the byte address to the three-argument search. Store row & 3 in
the existing v7frig member alongside row >> 2. V7 supplies the same
remainder. The 16-byte aligned search already writes zero. Both XP
paint expressions and signatures now work. Clear from floor of the
first covered byte through ceiling of the exclusive end. Coalescing
uses the first row while clearing still uses each individual record.
No Compat callback can infer discarded row bits or fix a cleared mark.

Paired controls restore XP searches, painter bodies and group-address
inputs together. At stride 80 and origin 1 XP gives first pixel 1
instead of 7. Zeroing the ordinary remainder reproduces it. Zeroing
the V7 remainder loses a sparse change at address 81, pitch 82. XP
paint and clear alone leave a mark at byte 1 for EGA. A separate VGA
restore leaves the same mark on route 4. Extra noncrossing wrap and
wrap-split runs pass with byte starts. Rounding either start down
breaks pixel zero on route 2 or 3. The main old and new comparisons
passed both CPUs, including an added interior byte at column 13
alongside first and last columns, six routes, both scales, bank
sizes, panning settings and all four origin residues.

Restoring only painter interfaces gives 95 U0 and 339 lines. Also
converting both ordinary and V7 search inputs to bytes gives 96 and
334. Keep XP V7 group callers for now. Ordinary byte input with an
extra local gives 94 and 331. Use the parameter itself for 94/330
versus 104/369 before. NTVDM64 has XP arities and quarter-group
clear semantics. Verify nonaligned origins there before considering
shared changes. The separate V7 scan still needs review.

Mirror +38/-39. Compat and other production unchanged. Tests +4/-3.
480 paths, 88 different, +3197/-3492 in 861 U0 and 606 U3 give 6689 lines. Effective 855 U0, +3197/-2525 or 5722 lines. Ten fewer U0 and 39 fewer lines.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`dfd6464574d6f4c6f837b7b60e140dc87d185203ec360b629835970e41f24c11`. Existing INIs and snapshots unchanged.
207 necessary, 649 pending, 35 restored, 6 excluded and zero temporary identities.
Next review compares V7 paired-row scanning with the ordinary byte search.

## Round 57: Paired scan

Seventeen frozen identities in gfx_updt.c. XP V7 with its group
callers loses pixel 3200 at stride 82, origin residue 0, route 0
(165 versus 12) on both CPUs. The VGA alignment predicate restored
alone gives pixel zero 37 versus 255 at pitch 80 residue 1, route 4.
These addresses and group boundaries are lost before Compat paints.
The NTVDM64 XP-style V7 path needs equivalent local verification.

Clip a pair of rows to the remaining height for pitches not divisible
by four. Intersect the dirty span separately with each visible row.
Omitting the final row bound failed route 1 at pitch 90 pixel 3200
(165 versus 9). Add odd split coverage to EGA and VGA, retaining
even cuts, both scales, both banks, panning and all origin residues.
Both old and new pass both profiles. The static V7 function is now
identical to XP including its four whitespace warnings. Neither CPU
object emits it. The aligned fast path remains unchanged.

The single-row alternative passes but loses batching. Windows clock
milliseconds, SPC486 Release, five alternating trials, pitch 90,
origin 1, 200 rows, no pan, every 23rd group dirty. For 400 normal
updates EGA/VGA medians went from 36/10 to 70/56 with single rows.
Paired retest old vs new gave 32/10 vs 33/11. For 300 updates split
at 100 rows, 109/108 became 25/9. These are fixture-specific results.
Two separately adapted scans cost 94 U0 and 330 lines before this
round. Single rows cost 86/267, unified batching costs 85/276.

Mirror +69/-40. Compat and other production unchanged. Tests +5/-4.
480 paths, 88 different, +3184/-3451 in 852 U0 and 605 U3 give 6635 lines. Effective 846 U0, +3184/-2484 or 5668 lines. Nine fewer U0 and 54 fewer lines.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`f83b33c1f9c743c9c9cdfd36e1a7320f62705a4e0149afca0c2a34bbbd055eda`. Existing INIs and snapshots unchanged.
217 necessary, 632 pending, 42 restored, 6 excluded and zero temporary identities.
Next review covers split and wrapped graphics updates.

## Round 58: Split pitch

Twelve identities in gfx_updt.c. ega_mode and vga_mode dispatch to
wrapped EGA, EGA and VGA split updates. XP truncates pitch in groups
before multiplying by height. Restoring the declaration, assignment
and both consumers leaves address 160 marked at origin 1 and pitch
80 on EGA and VGA. Noncrossing wrapped EGA leaves 65456 marked.
The top clear can mask a broken bottom clear if the panes alias.
Give the bottom three rows at pitch 82. Restoring only the bottom
calculation now leaves address 240 marked on all three routes, both
CPUs. An SPC486 probe followed a full update with just an offscreen
mark at index 3000. Each XP lower variant repainted visible pixels.
The candidate did not. No dependency on a test-only clearing policy.

Read byte pitch directly at both clears. The gvi.h accessor reads
PCDisplay.offset_per_line. The DIB begin hook, nt_start_update and
painters do not program CRTC pitch. Compat cannot correct an already
rounded dirty map. Keep only deletion of the three XP declarations
and assignments. NTVDM64 still truncates per row, so check its
offscreen repaint behavior separately. Current and candidate pass
both profiles with cuts 1, 2 and 3. Preserve the VGA closing line.

Mirror +7/-12 including one line directive. Compat and other production
unchanged. Tests +2/-1. 480 paths, 88 different, +3178/-3451 in 852 U0 and 605 U3 give 6629 lines. Effective 846 U0, +3178/-2484 or 5662 lines.
Same U0, six fewer lines. Cached build/repeat, stale timestamp rejection,
184 units, 15 integrations and 17 checks passed. Both publications match
SHA-256 `2638e4a45227dbf83e859fb1dc02f8851ded1056a5ea47be3462e5fefdb0dc9b`. Existing INIs and snapshots unchanged.
229 necessary, 620 pending, 42 restored, 6 excluded and zero temporary identities.
Next review covers wrapped split painting and panning marks.

## Round 59: Split clamp

Eleven identities in gfx_updt.c. Take the minimum in raw scanlines
before dividing once. The division replaces the earlier
quarter-pitch assignment site (#61). No pitch copy returns. For positive pixel height this equals the
minimum of the two quotients. vga_prts selects 1 or 2. Exercise the
interior of a doubled scanline on odd wrapped origins. Both variants
pass both CPUs. XP raw split and height together fail the independent
row oracle at pitch 80 residue zero on both. Raw split or raw lower
full height alone fail there too. Raw lower search paints pixel 3200
outside the four logical rows (165 versus 3).

XP and the peer ignore the crossing in the full branch. nt_ega clips
to memory, so it cannot reconstruct a second segment. Removing the
crossing painter fails the full oracle. Even with a byte address the
XP linear top search on the 64 KiB bank paints pixel 824 incorrectly
(2 versus 3, both CPUs). Search the lower pane before clearing the
top. Moving the wrapped paint into the first condition loses pixel
1600 on both CPUs. Clearing inside the row loop loses sparse byte 1
at origin 1. The second condition needs no sentinel or new state.

nt_munge uses bits from the following byte when panned. Removing
each mark propagation call separately breaks sparse versus full at
pitch 80 on routes 3, 1, 0 and 2 at addresses 0, 80, 80 and 65456.
Capture mark zero before ascending propagation to avoid cascading.
Clamp to the bank selected by the CRTC. Only the ordinary scan uses
dirty line bounds but all four painters need preceding marks. A host
callback cannot reconstruct a missing paint. Check these cases on
NTVDM64 before proposing a common change.

Mirror +4/-3. Compat and other production unchanged. Tests +1/-1.
480 paths, 88 different, +3176/-3448 in 851 U0 and 606 U3 give 6624 lines. Effective 845 U0, +3176/-2481 or 5657 lines. One fewer U0 and five fewer lines.
Cached build/repeat, stale timestamp rejection, 184 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
`30e8ea2c374ca12d5e5dba6325bcae07ff2c14875ae5f882cfe672610713665e`. Existing INIs and snapshots unchanged.
239 necessary, 609 pending, 43 restored, 6 excluded and zero temporary identities.
Next review covers ordinary dirty bounds and wrapped middle rows.

## Round 60: Wrap bounds

Eleven identities in gfx_updt.c. In VGA CRTC start writes (0C/0D)
vga_prts only reselects on crossing and requests a refresh. A former
wrap callback can run on a linear address. Add route 6 to the oracle.
Separate XP restorations on that route miss mark 320 at residue 1
and overpaint on double scan in both full and dirty cases (dirty
pixel 3200). The same floor clear fails at 320 on EGA and VGA.

evidgen.h exposes unsigned IU32 mark indices. With origin 1 the
first group starts before the screen. XP unsigned subtraction misses
pixel zero on both ordinary paths. A mark spans four bytes. Even
retaining signed subtraction, dropping +3 loses the sparse update
at byte 81 on both. A group wholly before the screen needs signed
high subtraction too, otherwise the upper limit wraps and scans a
whole screen. The painters cannot recover a skipped record.

Wrapped XP full clears miss 65532 and 160 respectively. For distance
d to a four-byte-aligned bank end, the starting residue is (-d) mod 4.
Ceiling of d/4 therefore suffices. Checked all distances through
65536 and 131072 inclusive and both CPU fixtures. The pitch-84
padding branch needs screen start at residue 1. Raw full height
fails pitch 80. Starting the lower scan on the middle row corrupts
pixel 1600, raw end height paints pixel 3200. The middle row always
paints but still needs clearing. With pan 1, pitch 80, start 65380,
mark byte 65460, then groups 1250 and 16383. Omitting the clear
repaints the previous row at pixel 608 on both CPUs. Current leaves
that row alone. NTVDM64 retains XP-style bounds and lower start.
Verify with these address cases before unifying.

Mirror +1/-1, only the repeated origin term removed. Compat and
other production unchanged. Tests +5/-4. 480 paths, 88 different, +3176/-3448 in 851 U0 and 606 U3 give 6624 lines. Effective 845 U0, +3176/-2481 or 5657 lines.
No U0 or line reduction. Cached build/repeat, stale timestamp rejection,
184 units, 15 integrations and 17 checks passed. Both publications match
SHA-256 `3babdc15d5341d40d48bea82f31461d9050d791a48d0c77921ce71ff5601eef8`. Existing INIs and snapshots unchanged.
250 necessary, 598 pending, 43 restored, 6 excluded and zero temporary identities.
Next review covers CHAIN2 graphics marker selection and its production writers.

## Round 61: CHAIN2 marker

Nine identities across gfx_updt.c and sevid016.c.in, five still open.
Mode 03h to V7 63h selects EGA graphics marking under CHAIN2.
set_gfx_update_routines and ega_write_routines_update both install
markers. XP only asserts in the CHAIN2 case. After the mode change,
a SAS store at A0100h increments total but retains low INT_MAX,
high -1 and bitmap zero. Selecting set 2 yields group 64. A Compat
change cannot distinguish the active marking type downstream.
NTVDM64 has the same selector and identical sevid016 template.

With plane mask 3 and bit mask 0Fh, setWritePointers selects mode 0.
Two SAS bytes at A0100h and A0101h give 45h and 4Bh at physical
1024 and 1025 on both profiles. Restore only XP inline accounting
and the bytes remain but bounds become 256..257 with no bitmap.
Restore odd or even shift alone and the corresponding byte moves to
513 or 512 respectively. Paired XP marker and all eight template
restores fail both mapping and bitmap. Existing scalar comparisons
reuse the writer and missed both shifts. New odd SAS word at A0101h
checks independent locations 401h and 408h and bitmap group 40h
before any test table assignment. All four individual restorations
fail the new test on both CPUs. Both current runs pass.

Single-point vector controls also show #3 fails a nested operation
but passes an ordinary SAS word. Each of #5 and #6 and the pair
fail the fill comparison. #7 and #8 pass individually and together.
Separate those from the confirmed production results pending review.

Production unchanged, tests +15/-0. 480 paths, 88 different, +3176/-3448 in 851 U0 and 606 U3 give 6624 lines. Effective 845 U0, +3176/-2481 or 5657 lines.
No U0 or line reduction. Cached build/repeat, stale timestamp rejection,
184 units, 15 integrations and 17 checks passed. Both publications match
SHA-256 `32bb2d5fa6fa505a082ae13810c90fa70c44a89345da73d4d13fa0c4f2519b57`. Existing INIs and snapshots unchanged.
254 necessary, 594 pending, 43 restored, 6 excluded and zero temporary identities.
Next review covers the five remaining sevid016 compound and continuation sites.

## Round 62: Forward byte

Five identities in sevid016.c.in. S_2628 calls S_2629 and only writes
a GDP trace value and leaves. No parent local is read after L21_9if_d.
Restore the two XP lines including trailing tabs. In contrast, restoring
L21_1if_d loses the local pointer of S_2629 as soon as an odd byte
returns into a live loop. The fresh crules activation starts with a
null saved pointer. Both CPUs fail by the second count in the move
matrix. XP fill steps individually and together fail the whole-plane
comparison against consecutive byte writes. The correct plane stride
is already implemented by S_2625. Changing the caller to compensate
would require another guest-to-plane conversion.

S_2629 already calls S_2625 for each byte in both source arms. Remove
the six-line extra range marker. XP inline accounting at 4185 bypasses
the chosen marker and reports, for example, 256..257 rather than 64.
Retain its deletion. Compare the old, tail-only, marker-only removal,
combined and XP accounting cases, with 768 RAM-source samples per CPU
per variant. Three marker families, two bank configurations, eight
start positions and lengths 1..16. The combined candidate has identical
plane and bitmap checksums to current. Total now counts each byte
once. CGA upper bounds change in 28 cases per CPU. All new bounds
match the actual byte targets folded with 0xdfff. For a single byte
at 256 the prior string call included unwritten byte 257. The new
test checks four writes and dirty coverage for changed plane bytes.

SPC486 medians in ms over nine rotated trials of 400000 direct calls
at lengths 1,2,4,8 were 31/43/70/120 initially, 32/45/71/122 for XP
tail alone, 23/36/60/105 removing just the duplicate mark, and
25/37/63/113 combined. SPC386 gave 30/44/68/118, 34/44/74/120,
24/35/60/101 and 26/39/63/116 respectively. The return has a cost,
but all combined medians beat entry. No guest speedup claimed.

Keep four identities temporary pending the vector-wide decision.
ega_writ registers bulk callbacks via gmi_define_mem. The CCPU SAS
bulk paths use scalar operations. No read of the registered bulk
pointers was found. A direct vector failure is real but does not
prove guest dispatch. Next compare same-file caller graphs and all
bindings before classifying direct-only entries. The peer can adopt
the paired change after checking its own vector. Original and renderer
match, peer new differs by two U0 +2/-7. Refresh S15 comparison and
generated hash, including the peer's already converged sevid017 row.

Mirror +2/-7. Compat and other production unchanged. Tests +11/-1,
source check +3/-3. 480 paths, 88 different, +3169/-3446 in 850 U0 and 605 U3 give 6615 lines. Effective 844 U0, +3169/-2479 or 5648 lines. One fewer U0 and nine
fewer lines. Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both publications match SHA-256
`0c52aa737b186e156c19b190b910612d1f3d0713b50951bb56600eb0967508ca`. Existing INIs and snapshots unchanged.
254 necessary, 589 pending, 44 restored, 6 excluded and 4 temporary identities.
Next review covers forward byte and word markers and returns in sevid017 and sevid018.

## Round 63: Forward moves

Fourteen identities in sevid017 and sevid018. S_2635, S_2647, S_2653,
S_2665, S_2671, S_2683 and S_2689 have eleven direct calls including
DWORD delegation. All proceed to trace and leave without another
local read. The seven re-entries end with a leave. Restore their
XP lines including the fourteen trailing whitespace warnings.
Each RAM and video arm delegates stores to the selected scalar
writers. Repeating inline XP CGA accounting before these calls
changes bounds and totals. Keep just the deletion of that code.

Per CPU, 1344 RAM-source samples per variant across the seven rules,
three marker families, two banks, four origins and counts 1..8.
Compare current, XP spans, tail only, no range mark and both changes.
All plane checksums match. Tail only changes no counters or maps.
XP spans change 672 low bounds and 676 high bounds. The candidate
counts actual byte writes once, changes 96 high bounds and removes
eight spurious bitmap marks. Intercepting the active byte callback
and forwarding to it confirms exact coverage and bounds in every
candidate case. The permanent test checks totals and actual changed
plane coverage across the eight forward byte and word ModeX slots.

Separate observation for vector review. An odd RAM word move from
destination 259 with count one targets 259 and 258 in S_2635.
The previous range marker included group 65 for byte 260, which is
not written. The odd prologue decrements destination then adds four
times remaining count. No destination or source order change here.
Verify direct-only semantics and consumer reachability separately.

Six rotated direct-vector samples of 80000 calls per length 1/2/4/8
gave aggregate median ms 644.5 to 624.5 on SPC486 and 598.5 to
563.5 on SPC386. Individual results varied. Longer WORD-only retests
(300000 calls per length, five trials) gave 1567 to 1454 and 1580
to 1485. There is no demonstrated guest speedup. Keep the seven
remaining deletion identities temporary for the same vector-boundary
review as round 62. NTVDM64 original and renderer match. Its new
tree now differs by 16 U0 +16/-56. Verify its own marker and return
behavior before adopting these changes.

Mirror +14/-49. Compat and other production unchanged. Tests +12/-11,
source check +4/-4. 480 paths, 88 different, +3120/-3432 in 843 U0 and 598 U3 give 6552 lines. Effective 837 U0, +3120/-2465 or 5585 lines. Seven fewer U0 and
63 fewer lines. Cached build/repeat, stale timestamp rejection, 184
units, 15 integrations and 17 checks passed. Both publications match
SHA-256 `3b986ed37e428bf87016cbe106e1eaab87b786aad506e81b5eb5380824b02095`. Existing INIs and snapshots unchanged.
254 necessary, 575 pending, 51 restored, 6 excluded and 11 temporary identities.
Next review covers backward ModeX byte and word markers in sevid019 and sevid020.

## Round 64: Backward moves

Eight identities in sevid019 and sevid020, across the four ModeX
byte and word backward pairs. Each source arm ultimately delegates
to scalar writers. Register the selected marker once there. XP
inline counters bypass the selected marker. No Compat endpoint sees
the individual addresses. Keep only the deletion of each XP range
calculation, pending review of direct-only vector coverage. No
change to the Copy paths, which store data directly.

On each CPU compare 1536 RAM-source cases per variant with three
marker types, two bank settings, four start residues and counts 1..8.
Restoring XP accounting changes 788 low and 1080 high bounds. Omitting
the duplicate range call changes 20 low and 296 high bounds and
counts every byte just once. Both comparisons preserve the plane and
bitmap checksums. Trace the scalar marker arguments, forward them to
the real callbacks and compare every resulting bound and every
marked and unmarked group. The candidate passes on both profiles.
Median elapsed ms across six alternating aggregate runs for lengths
1,2,4,8 with 80000 calls each were 832 to 773 on SPC486 and 747.5
to 661.5 on SPC386. Some individual samples were slower. No guest
speed claim or proven dispatch of these backward vectors.

The first expanded test failed even on the untouched library. S_0417
loads the dirty total into r2. The test added in rounds 62 and 63
reset it after loading the destination. This made its forward address
coverage unreliable and gave the first backward case a zero origin.
The independent measurements set registers last. Correct the permanent
test to match, check the initial group explicitly and cover both
directions. Both previous and XP accounting now fail the count check,
both candidate profiles pass. NTVDM64 can independently check the same
duplicate marks. Its original and renderer match, new differs in
24 U0 +16/-112.

Mirror +0/-56. Compat and other production unchanged. Tests +8/-7,
source check +2/-2. 480 paths, 88 different, +3064/-3432 in 843 U0 and 598 U3 give 6496 lines. Effective 837 U0, +3064/-2465 or 5529 lines. Same U0 and 56 fewer
lines. Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both publications match SHA-256
`6444d61c8d1509d440567dbb2d3d7d334ea3c4554d16695c10faf17374acf45e`. Existing INIs and snapshots unchanged.
254 necessary, 567 pending, 51 restored, 6 excluded and 19 temporary identities.
Next review covers CHAIN2 vector dispatch, width and fill dependencies.

## Round 65: Live arguments

Screen all 88 pending identities in sevid017/018 individually on both
CPUs. On each profile 65 assertion failures, six lost continuations
and 17 passes in the direct rule fixture. These outcomes alone do
not establish need. Resolve 30 identities here. Revisit the other 58,
including the successful terminal continuation sevid017 #45.

S_2630/32/36/38, S_2666/68/72/74 and S_2684/86/90/92 save and reload
a byte before calling a wide write or fill. Restoring both statements
per wrapper fails all twelve direct comparisons per CPU. An isolated
narrow save can appear to pass when untouched stack bytes happen to
match. No intervening call or assignment changes r3. Each callee
defines r20 before reading it. Restore both XP statements exactly,
including their trailing tabs. Delete just the assignment back to r3.
No caller can recover upper bits from the truncated byte. The paired
candidate passes both profiles, with no new adapter or storage.
Nine wide entries remain conditional on the direct vector contract.

Independently switch from BIOS text to V7 63h, select planes 0/1,
mask 0Fh and use SAS word stores at A0101h. XP wrapper pairs in modes
0, 2 and 3 lose the second byte. Modes 1 through 3 also test odd
401h and even 408h physical slots and adjacent sentinels. Each of
the six XP stride reversions passes the shared scalar oracle yet
fails the physical check on both profiles. The offset is eight
bytes per pair, not four. Changing SAS would alter dirty addresses
and other writers. Existing and candidate physical tests both pass.
Peer original and renderer match. Suggest the same twelve deletions
after independent validation. New template comparison is 48 U0
+40/-148, up 24 U0 and 60 lines.

Mirror +24/-36. Compat and other production unchanged, tests +13.
480 paths, 88 different, +3040/-3420 in 831 U0 and 598 U3 give 6460 lines. Effective 825 U0, +3040/-2453 or 5493 lines. Down 12 U0 and 36 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both publications match SHA-256
`ae3e947aa92e8188539334f73357a15a641025f87ae11313e3070c4828a069b8`. Existing INIs and snapshots unchanged.
263 necessary, 537 pending, 63 restored, 6 excluded and 28 temporary identities.
Next review covers terminal CHAIN2 re-entry and its same-unit callers.

## Round 66: Odd DWORD fills

Ten identities across sevid017/018. S_2661 odd mode 2 writes return
through L21_69if_d. Its same-unit wrapper S_2660 does not read the
discarded locals after the call. The compound callers use other units.
XP re-entry and the current goto both pass rule and physical VGA tests.
Retain the branch on performance evidence alone. Twelve alternating
pairs timed three million direct mode 2 writes per parity, using even
addresses as controls. XP minus current odd cost adjusted for the even
difference was positive in 11/12 pairs on each CPU, median 8.5 ms on
SPC486 and 8 ms on SPC386. BIOS 63h exercises the writer, without a
claim about application speed. NTVDM64 also uses this local branch.

S_2639, S_2675 and S_2693 consume the first odd byte and decrement the
loop count. The tail displacement from start minus one must use the
original count times four. XP uses eight times the remaining count,
accidentally right at count two. Correct the product only. XP word
assembly also rotates two fragments independently. Place the original
low to high bytes A B C D in D A B C order at the aligned origin by
rotating once where the halves would have been merged. GCC release
emits one 32-bit ROL per site. No external adapter can alter the odd
tail separately without duplicating rule logic. Retain the direct
vector question. Recommend both changes for independent peer checks.
Original and renderer match. New comparison 60 U0 +58/-166.

Per CPU and variant, compare scalar bytes and all surrounding bytes
in the first 1536 plane bytes for 257 patterns, eight start residues,
counts 1..9 and four modes. Of 74016 cases, returning only to XP
displacement fails 8192/8224/8192 odd cases in modes 0/2/3. Returning
only to XP assembly fails 9252/6840/9216. Even starts and latch mode
pass. Current and combined candidate pass all. Extend the permanent
DWORD test to count nine. Twelve trailing tabs restore exact XP lines.

Mirror +18/-18. Compat and other production unchanged, test +1/-1.
480 paths, 88 different, +3031/-3411 in 828 U0 and 592 U3 give 6442 lines. Effective 822 U0, +3031/-2444 or 5475 lines. Down 3 U0 and 18 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both publications match SHA-256
`87e393e8f955d650fc75a8ec34df5c67a26ed3f7bf2a59e54ccbcc5fafa8fab9`. Existing INIs and snapshots unchanged.
264 necessary, 527 pending, 66 restored, 6 excluded and 34 temporary identities.
Next review covers the other CHAIN2 continuations and byte dispatch.

## Round 67: Fill tails

Resolve the 48 outstanding identities in sevid017 and sevid018
from round 65. Every one failed individual XP reversal on both CPUs.
Nine have production evidence. Enter V7 63h via BIOS from text, write
a masked odd word through SAS and check physical lanes and selected
dirty group 40h. XP second-byte +3 instead of +1 fails in all four
modes. The three inline CGA reversions fail bitmap or bounds. Only
the selected callback knows the active marking scheme. Restoring
S_2643 or S_2679 re-entry loses the same-unit parent word frame
and stops both profiles. S_2661 differs as explained in round 66.
Four other local branches fail on the first direct odd DWORD write
in the corresponding mode, whose second word needs the parent frame.
Do not generalize those four results to CPU DWORD stores.

S_2633/51/69/87 and S_2657 now use original count times element
size at the product, restoring the preceding XP statement including
its tab. Check 148032 cases per profile and variant using the round
66 matrix across both widths. XP displacement alone fails 8192,
8224, 8224 and 8192 odd WORD cases by mode and 8224 odd latch
DWORD cases. Current and candidate match all scalar bytes. Extend
the permanent WORD test to nine and check actual dirty bounds in
all modes. Other strides use the guest byte width, including the
peeled first element and aligned loop. A paired XP caller would
need to translate individual interior addresses. The byte writer
already maps each guest pair to eight plane bytes, so changing its
scale would also break ordinary SAS accesses. Each stride is one
literal change. All 39 direct-only points remain provisional.
Peer original and renderer match, new comparison 65 U0 +68/-176.
Suggest the same five products alongside the round 66 edits.

Mirror +10/-10. Compat and other production unchanged, tests +4/-1.
480 paths, 88 different, +3026/-3406 in 828 U0 and 592 U3 give 6432 lines. Effective 822 U0, +3026/-2439 or 5465 lines. Same U0 and ten fewer lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both publications match SHA-256
`98c5ac59f330385412fa12fcf8384b96651684e1bf03093e038a72b42792455b`. Existing INIs and snapshots unchanged.
273 necessary, 479 pending, 66 restored, 6 excluded and 73 temporary identities.
Next review covers CHAIN2 Copy fills and their direct vector consumers.

## Round 68: Copy words

Nine identities in sevid019/020. Five Copy vectors store directly.
A zero-length range must not enter a marker. Sending empty byte
operations through the marker passes the old plane-only check and
fails the new dirty check on both CPUs. Use one branch to the
existing local exit before marking, including the backward source
adjustment of the destination. This also replaces the second zero
check before the odd WORD and DWORD stores. Nonempty ranges still
mark exactly once. The generated loop uses saved count and source.
A caller workaround would bypass the contract of these vectors.

For S_2703 odd starts, peel A of A B C D. Two adjacent pairs of
active planes then need B C and D A. Keep the final single-byte
store. Restore XP intermediate operations, replacing only the two
assignments of the words to emit. No extra scratch or dispatch.
The isolated zero and assembly changes and their combination pass
both profiles. Per CPU compare all plane bytes for six starts,
128 patterns and counts 0..7. XP assembly passes 1669 of 6144,
current and combined pass all. Verify seven empty operations across
both parities and all three markers, including video and RAM moves.
Keep direct-only reach open. Peer original and renderer match, new
comparison 80 U0 +80/-200. Recommend the same two word expressions
and early exits after local checks.

Mirror +12/-24. Compat and other production unchanged, tests +21/-9.
Four trailing whitespace warnings match XP. Two original identities
retire, an adjacent stride shares the second replacement hunk.
480 paths, 88 different, +3011/-3403 in 825 U0 and 593 U3 give 6414 lines. Effective 819 U0, +3011/-2436 or 5447 lines. Down 3 U0 and 18 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both publications match SHA-256
`ac2bcb6134a8361ee7af4f521b53ed193e82c09199440cdb50c4e3a85ee4fe44`. Existing INIs and snapshots unchanged.
273 necessary, 470 pending, 68 restored, 6 excluded and 80 temporary identities.
Next review covers Copy move continuations and paired stride restores.

## Round 69: Copy dispatch

Screen 50 identities in sevid019/020 separately on both CPUs.
43 XP reversions fail existing checks. For the other seven, BIOS
63h with full mask selects Copy mode 4. SAS byte and word writes
at A0101h expose #1 and #21 via dirty group 40h. The independent
RAM oracle exposes #9-12 via distinct source bytes. #13 passes.
Of the other controls, #2 and #23 break the BIOS scroll check,
#24 misses the odd word high byte. For #22 and #32 use the corrected
dirty bounds and timing controls in round 74.

Copy consumes consecutive guest addresses. Plane offsets for n are
4*(n & ~1) + (n & 1). Odd to next even costs seven, even to next
odd one. Reverse the sequence for backward moves. The source RAM
pointer runs opposite the guest destination. XP compact addressing
cannot be repaired by changing a starting pointer, and setting
a different global stride would break scalar text cells. Keep the
S9 count correction for video sources. #31/32 fail together as
well as separately. Neither the direct-only DWORD nor the move
results establish CPU use. Keep those provisional.

S_2698 callers S_2701/2704 no longer read locals before leaving.
Restoring only XP calls at #10,13,16,18 separately and together
passes both profiles with corrected strides. Nine alternating
medians for 2.2 million eight-byte calls in ms, video even/odd then
RAM even/odd: SPC486 198/192/183/190 to 188/212/189/204,
SPC386 199/195/171/185 to 194/213/189/201. Odd cases slow on both.
Isolating #13 also raises both RAM medians per CPU. Retain all four
provisionally pending the direct contract review. Peer uses the same
four local branches. No guest performance claim.

Mirror unchanged, Compat and other production unchanged. Tests +18/-6.
480 paths, 88 different, +3011/-3403 in 825 U0 and 593 U3 give 6414 lines. Effective 819 U0, +3011/-2436 or 5447 lines. No reduction.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both publications match SHA-256
`5755f8631778338b46b5fcde18f93a0d8663f72a62aabfa256607cef0cdd54dc`. Existing INIs and snapshots unchanged.
279 necessary, 420 pending, 68 restored, 6 excluded and 124 temporary identities.
Next review covers production dispatch of the direct-only CHAIN2 vectors.

## Round 70: SAS reach

Five templates, 124 frozen provisional identities, 123 current
hunks because two adjacent edits share a hunk. Starting from
the new templates, preserve the 28 proven scalar hunks and
reverse all remaining U0 hunks in sevid016 through sevid020.
This would remove +120/-737. Render privately and link those
objects ahead of the production archive in both profiles.

Physical DWORD stores split in ccpusas4.c phy_w32 into two
phy_w16 calls. Cross-page c_sas_storedw also dispatches two words.
String fills and forward moves loop through scalar SAS operations.
gmi_define_mem populates move and fill slots but no active reader
uses the bulk tables. ev_glue.c installs the full vector. Instrument
all twelve glue dispatches privately and run BIOS 63h, modes 0..3
and Copy. One ordinary and one page-crossing DWORD, then four
each of byte, word and DWORD fills and forward copies from RAM,
yield eight byte, 28 word and zero other dispatches per mode.
Identical on both profiles with and without the 123 reversions.

Both VGA tests pass, including a new independent physical check for
an odd SAS DWORD fill followed by a video-to-video DWORD copy.
Both reverted direct tests fail at the first Copy byte fill cell.
That mismatch concerns real registered interface behavior even if
not reached from CCPU. T101 S7 retained that contract. Scope is
disputed and pending owner decision. Do not discard direct tests,
alter dispatch or count the hypothetical reduction. Continue reads.

Mirror unchanged, Compat and other production unchanged, tests +12.
480 paths, 88 different, +3011/-3403 in 825 U0 and 593 U3 give 6414 lines. Effective 819 U0, +3011/-2436 or 5447 lines. No reduction.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both publications match SHA-256
`581e795015af5b5f52eb3bccc267603ab69a3a14bd1aed3b7fb58a2b03155929`. Existing INIs and snapshots unchanged.
279 necessary, 420 pending, 68 restored, 6 excluded and 124 temporary identities.
Next review covers partial local writes in the seven C-VID read entries.

## Round 71: Read accumulators

Eight frozen identities across two templates. The bounded frame
can bind directly for all 1062 entries. At the seven DWORD readers,
a byte or word first defines part of a local subsequently accessed
as a DWORD. S_2089, S_2097 and S_2101 start slot 2 with a WORD.
S_2093, S_2105 and S_2117 start slot 1 with a byte and S_2109
starts slot 3 with a byte. Assign that same unsigned source to a
full DWORD. No larger memory read, changed latch order, bulk clear,
new state, renderer change or caller work. Clearing all local slots
for other rules would be unnecessary. Direct DWORD dispatch remains
subject to the same contract question as round 70.

Ordinary results pass with the old clears, XP entries alone, and
the full first stores. Prefill private automatic storage with A5h
and observe the upper half immediately after the first assignment.
All seven XP-entry-only controls retain the seed on both profiles.
No seed remains with previous or candidate initialization. Check
simple reads with distinct bytes in addition to the six chain and
mode combinations. Seven independent narrowed first writes all
fail the new source check. Peer original and renderer match. New
comparison 95 U0 +94/-216. Recommend the seven stores and removal
of clear.tpl to the peer after validating its own IUH layout.

Mirror +14/-16. Compat and other production unchanged, test +10,
source check +13/-9. Removing the only project-only clear template
drops one path and one difference. Seven entry edits become seven
first-store edits. 479 paths, 87 different, +3009/-3403 in 824 U0 and 589 U3 give 6412 lines. Effective 818 U0, +3009/-2436 or 5445 lines. Down 1 U0 and two lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both publications match SHA-256
`b96163b31ee82f0adb5070e6ac88a2576e88ef022c78bcdfc138faa93d903ae4`. Existing INIs and snapshots unchanged.
279 necessary, 412 pending, 69 restored, 6 excluded and 131 temporary identities.
Next review covers read continuations, lane addressing and mask production.

## Round 72: Mask addresses

Screen all 92 remaining sevid000/001 identities on both profiles.
53 direct assertions, two failed nested returns and 37 passes per
CPU after round 74 corrections. Resolve 35 identities here. The uniform mask fixture alone
even passes the joint XP mask reversal. Instead drive BIOS modes
and GC registers. CHAIN2 compare and care use four independent
bytes from ega_read.c. Broadcasting would merge distinct planes.
The XP last-byte offsets fail 16592 of 22528 CHAIN2 checks per
profile. Read the selected GDP byte instead of shifting a DWORD.

For each of the 36 selections, independently force plane 3 over
16 compare values by 16 care values by eight offsets, with direct
DWORD and both destination orders enabled. In each profile 32
individual reversions fail 256 to 3712 checks each. Selections
7, 8, 19 and 20 pass. S_2100 reads plane pairs 1/3 then 0/2 at
odd starts and 0/2 then 1/3 at even starts. Use constants for
all sixteen accesses, restoring the four plane 3 sites verbatim.
S_2099 and both strings use the low two address bits. At six early
loads the address register is not assigned yet, so take its saved
source. XP byte load, XOR and OR lines are unchanged. Current,
dynamic and final fixed variants pass 24576 CHAIN2 checks on
both profiles. Direct string reach remains provisional. Peer
original and renderer match. New comparison 130 U0 +162/-284.
Recommend the same address calculation and parity gate to the peer.

Mirror +68/-68. Compat and other production unchanged. Tests +3/-5,
source check +6. Forty trailing tabs are exact XP restores. Four
identities retire and the byte rule splits one hunk. 479 paths, 87 different, +2969/-3363 in 821 U0 and 595 U3 give 6332 lines.
Effective 815 U0, +2969/-2396 or 5365 lines. Down 3 U0 and 80 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both publications match SHA-256
`a1fae2cee7439063266e30bc73c5aa6af7f9a1d4debd2f61d26cbd4b1e7ffab7`. Existing INIs and snapshots unchanged.
294 necessary, 377 pending, 73 restored, 6 excluded and 147 temporary identities.
Next review covers read latches, strides and nested returns.

## Round 73: Read latches

42 identities in sevid000 and sevid001. Compute the physical
starting offset once where S_2090, S_2102 and S_2122 bind slot 5,
using the parity-preserving mapping already used in S_2119.
The previous intermediate scale adjustment is no longer needed.
Returning to XP for both changes fails the scalar byte comparison.
The selected plane offset still applies independently.

In both modes inspect the full latch after each word against the
physical pair containing its last byte. Both previously passing XP
half-stride reversions fail this check. Extend strings to forward
and backward entry, both buffer orders, odd and even starts and
check the last latch. The old XOR two or four-byte latch alignment
fails data or latch checks. Neither changing the SAS address nor
the read plane can fix a stride that changes with parity. Both
nested WORD exits still need the same activation in direct DWORD
reads. Restoring four string continuations alone or jointly passes
with correct steps. For 900000 eight-byte forward calls, six
alternating medians in ms for mode 0 even/odd then mode 1 even/odd:
SPC486 current 46/45.5/88/89.5, XP returns 58.5/57.5/99.5/102.5,
candidate 46.5/44.5/89.5/88.5. SPC386 current 44.5/45/93/90.5,
XP returns 57/56.5/102/106.5, candidate 42.5/42.5/91/90.
Keep direct read scope open. Peer original and renderer match,
new comparison 136 U0 +168/-290. Suggest matching three starts.

Audit correction pending: the private single-hunk tool used the
line before the insertion boundary on zero-length new ranges.
Disregard P69 sevid019 #14/22/32 and sevid020 #7 isolated and
paired evidence, including the GDP timings, and P72 sevid000
#67 and sevid001 #22 screening pending corrected controls.
No production changes were generated from these six insertions.

Mirror +6/-6. Compat and other production unchanged. Tests +14/-6.
Three trailing tabs match XP. 479 paths, 87 different, +2966/-3360 in 818 U0 and 595 U3 give 6326 lines. Effective 812 U0, +2966/-2393 or 5359 lines.
Down 3 U0 and six lines. Cached build/repeat, stale timestamp rejection,
184 units, 15 integrations and 17 checks passed. Both publications
match SHA-256 `536e4200d72fba41bc68839fa16ed12d6defd579b25fa97620cfbd137c681395`. Existing INIs and snapshots unchanged.
303 necessary, 335 pending, 76 restored, 6 excluded and 177 temporary identities.
Next review corrects the six zero-length template controls.

## Round 74: Insertion controls

Four templates, six deletions. For a Git +j,0 range insert after
line j. Check each XP slice SHA-256 and both adjacent lines before
rendering. The peer omits the same six ranges. This supersedes
the controls flagged in round 73.

On SPC386 and SPC486 the two sevid000/001 restorations fail both
the independent string fixture and BIOS mode 12h GC4 selection.
Mode 1 compares a complete four-plane group. Adding the Mode 0
plane offset shifts that group into the next cell. Resetting GC4
would lose the guest selection. Exercise all 256 compare/care pairs
and four maps in both directions. Restoring only r22 = 1372 passes
but adds an unused global store (movl $0x55c in optimized code).
No speed claim. Keep direct entry reach provisional.

Both odd Copy count reversions fail the physical byte comparison.
For word #22 alone and #21/22 together the selected SAS write
fails the dirty group 40h check. For DWORD #32 alone the direct
write misses the 41h upper bound and #31/32 together miss required
group coverage. The selected marker owns these bounds. Reinstating
only GDP 16294/16295 before 16296/16297 passes but adds overwritten
stores. Eight alternating medians for 2.5 million word calls, ms
even/odd, current to partial XP: 486 90.5/85 to 95/92.5, 386 97/86
to 96.5/90. No consistent penalty for even addresses.

Mirror and non-mirror production unchanged. Tests +10. 479 paths, 87 different, +2966/-3360 in 818 U0 and 595 U3 give 6326 lines.
Effective 812 U0, +2966/-2393 or 5359 lines. Cached build/repeat, stale timestamp rejection,
184 units, 15 integrations and 17 checks passed. Publications
match SHA-256 `25740773baeb0ed954d93d2f5f10368611c3d4054fbec0b7bc6d4a9c556dc381`. Existing INIs and snapshots unchanged.
303 necessary, 333 pending, 76 restored, 6 excluded and 179 temporary identities.
Next review covers DWORD packing and unchained comparison.

## Round 75: Upper bytes

Thirteen identities in sevid000/001. S_2097 cannot stride eight
guest addresses between consecutive words. S_2105's XP shift by
23 overwrites bit 23 and loses bit 31 (1024 CHAIN4 mismatches per
profile). Keep the original 23+9 range check, insert the final byte
directly at 24 in the zero-extended accumulator. The preceding
nine-bit field at 16 has a byte source and sets bit 24 to zero.
S_2109 also initializes its full accumulator. Drop the redundant
low-word conversion and use the same byte insertion at 16 as at
24. The two original scratch assignments never change the result.
Both fail separately and together in the direct fixture. Neither
failed the former unchained VGA test. Now both fail independently
against four distinct cells and all GC compare/care combinations.
Both old and simplified implementations pass on SPC386 and SPC486.

In each direction jointly restoring the two XP string loop bodies
fails the six-cell fixture. The last byte alone cannot represent
four independent plane masks. Starting a DWORD at the last byte
mixes two GDP fields. The port tests and both destination orders
require all four lanes. Changing the caller's map cannot synthesize
missing bits. S_2134 is selected via setMarkPointers(2). XP passes
the direct Copy smoke but fails the last group for an exact end
boundary. Removing only the empty range exit changes low/high on
count zero in both CPU fixtures. A different caller count would
corrupt dirty_total. Keep direct-only reach open for these vectors.
The peer uses the previous two insertions. Recommend the same
change with full-width initialization. New comparison 139 U0
+172/-294. The two trailing tabs are original XP bytes.

Mirror +4/-4, test +11/-5, other production unchanged. 479 paths, 87 different, +2965/-3359 in 818 U0 and 595 U3 give 6324 lines.
Effective 812 U0, +2965/-2392 or 5357 lines. Two identities simplified, zero net U0 and
two fewer lines. Cached build/repeat, stale timestamp rejection,
184 units, 15 integrations and 17 checks passed. Publications
match SHA-256 `e96f532ad5894cae837be599784f97333c9f1ff9cd2c1163a72f303049b161b4`. Existing INIs and snapshots unchanged.
303 necessary, 320 pending, 76 restored, 6 excluded and 192 temporary identities.
Next review covers generic rotate and CHAIN4 Mode 2 lanes.

## Round 76: Rotate and lanes

Three templates, fifteen independent XP reversions on each CPU.
GC3 in vga_prts.c and ega_prts.c sets a count from 0 to 7.
sinit013 stores the DWORD at 1404 and checks it for dispatch.
sinit012 returns the whole value. Broadcasting to byte 1407
would change that API. Test BIOS 12h, disable set/reset before
sampling the writer, rotate 93h and 6da7h by one through seven
via c_sas_store and c_sas_storew. Verify all planes and the
return to the original writer. All three XP offsets fail. The
initial private fixture compared two different GC1 settings.
Matching them removes that unrelated pointer failure.

S_2877 through S_2880 and S_2893 through S_2896 expand CPU bits
to separate plane bytes. Latches and mask operations can make
each byte distinct. The word high byte selects its own plane,
including wrap from 3 to 0. No single broadcast or caller offset
can fix the XP low byte. All twelve individual reversions fail
the BIOS 13h plane oracle on both CPUs. Also check byte writes
through SAS in place of the direct glue call. Both CPUs reject
the first reverted byte write in this configuration. The word
and DWORD checks already use SAS. Testing direct byte indexing
instead of shifts passes in each unit but saves no XP points or
lines and introduces twelve peer differences. Keep the shared
single-expression fixes. All three units match the peer.

Mirror and other production unchanged, tests +17/-2. 479 paths, 87 different, +2965/-3359 in 818 U0 and 595 U3 give 6324 lines.
Effective 812 U0, +2965/-2392 or 5357 lines. Cached build/repeat, stale timestamp rejection,
184 units, 15 integrations and 17 checks passed. Publications
match SHA-256 `298bc178c6e43fe7215ca9a7103400c80af2969365ac33a1ac20cbebb7f99003`. Existing INIs and snapshots unchanged.
318 necessary, 305 pending, 76 restored, 6 excluded and 192 temporary identities.
Next review covers the three storage fragments together.

## Round 77: Invocation storage

Keep all device logic fixed and render all 34 units with each
of four policies. Compile and link all 272 objects across two CPU
profiles. All eight runs pass the VGA fixture. After BIOS mode
selection measure 400000 SAS calls per group at sequential offsets
modulo 8192. Medians of five runs in milliseconds per operation group
(byte read, word read, byte write, word write). Reverse policy order
on SPC386. These are local loop results, not guest-wide speedups.

| CPU | Policy | 12h | 13h |
| --- | --- | --- | --- |
| 486 | Current | 10/16/33/47 | 11/16/23/28 |
| 486 | XP heap | 67/75/164/160 | 68/74/558/201 |
| 486 | Compound literal | 12/18/33/52 | 10/13/24/28 |
| 486 | Dynamic stack | 12/19/30/54 | 8/14/25/22 |
| 386 | Current | 10/16/29/47 | 9/14/19/24 |
| 386 | XP heap | 67/59/135/154 | 63/58/538/187 |
| 386 | Compound literal | 9/14/26/42 | 9/12/18/25 |
| 386 | Dynamic stack | 11/18/29/54 | 11/16/27/31 |

XP works with its allocator and matching release together but
loses on all sixteen comparisons. Entry-local compound literals
or compiler stack allocation save the frame declaration. GCC
-fstack-usage for crules reports maximum static sizes of 104
bytes current, 56 plus heap for XP, 1060 for compound literals,
and a dynamic estimate of 1456 for the compiler builtin on both
profiles. The latter figure is not a runtime high-water mark.
The alternatives add blanket clearing or dynamic stack allocation
and neither consistently improves timings. Caller scratch would
require separate nested ownership for SAVED and CopyLocalIUH.
Compat allocator interception cannot grant caller stack lifetime.

Each of the 34 capacities equals both the largest XP entry size
in x86 slots and the highest referenced slot plus one. Verify
all 1062 lexical entry ranges separately. A slot 3 access inside
the first three-slot entry fits the nine-slot unit but now fails
the negative control. Peer fragments are identical.

No mirror or production changes. Verification +15/-5. 479 paths, 87 different, +2965/-3359 in 818 U0 and 595 U3 give 6324 lines.
Effective 812 U0, +2965/-2392 or 5357 lines. Cached build/repeat, stale timestamp rejection,
184 units, 15 integrations and 17 checks passed. Publications
match SHA-256 `c1ac990ea83721a4d7475442f9afe1f8cfe364dc1d6422492590e0c1cd60401b`. Existing INIs and snapshots unchanged.
321 necessary, 302 pending, 76 restored, 6 excluded and 192 temporary identities.
Next review returns to BIOS and CPU declarations and their consumers.

## Round 78: BIOS and linkage

Four files, seven identities. Both profiles fail to link the
original reset pair. mouse_init already handles the bus adapter.
The peer has mouse_io.c, including instance allocation and INT 33h
services, outside this hardware profile. Replacing them with empty
Compat calls would duplicate no useful behavior. D11_int is bound
at 73h in device_bop.c. XP writes 20h to A1h after updating the
mask. Both the direct and table calls yield slave ISR 08h and mask
20h instead of 00h and FFh. A1h must remain the real data port.
The peer agrees on A0h.

Reinstate each ntstubs definition alone in both CPU links.
The duplicate owners are ev_glue.c, rom.c and fpu.c. The last
two supply empty functions in this configuration too. The conflict
is symbol ownership, not different computation. The unit also
provides Cpu, Video and SAS functions. The peer does not build
this same stub unit. A per-file -fcommon trial passes EOI but nm
shows seven common symbols including Cpu and Video. Keep the one
extern and three static qualifiers instead of broadening linkage
or removing entire functions to obtain a statistical exclusion.

Removing both c_main declarations passes the GNU90 link but adds
implicit int calls to two void definitions in stubs.c and zfrsrvd.c.
Compare diagnostics with -Werror=implicit-function-declaration:
both controls already report EDL_fast_bop. Only XP adds force_yoda
and TakeNpxExceptionInt. The former is a production no-op, yet SAD
still compiles a call. yoda.h would suppress that call and other
checks, with no line saving. The latter changes deferred NPX state.
No shared prototype exists. Moving both to host callbacks would
misclassify CPU internals. The peer has both declarations.

Mirror and non-mirror production unchanged. Tests +2/-2. 479 paths, 87 different, +2965/-3359 in 818 U0 and 595 U3 give 6324 lines.
Effective 812 U0, +2965/-2392 or 5357 lines. Cached build/repeat, stale timestamp rejection,
184 units, 15 integrations and 17 checks passed. Publications
match SHA-256 `cf05cab1a6ae9e488734162c07564d6658f23b0c794a339d75f4fa87a4bad31e`. Existing INIs and snapshots unchanged.
328 necessary, 295 pending, 76 restored, 6 excluded and 192 temporary identities.
Next review checks interrupt map ownership and calibration counters.

## Round 79: CPU event state

Four frozen identities in c_main.c. Keyba sets the reset bit.
The execution archive reads and restores pending events. Cold
restart clears them. The old API returned the address of the
same static object unconditionally. Declare the original 32-bit
map through the internal lifecycle contract and change its linkage
once. Remove the address getter, dereferences, CPU4 alias and
unreachable null test. No second owner, host thread or serialized
field. The peer uses interlocked updates on a volatile map, a
different threading contract.

The next quick event delay counts down only when armed. It cannot
measure elapsed CPU activity. QUICK_EVENT_TICK increments a separate
sample even with no deadline. quick_tick_rebaseline discards a
sample and quick_ev consumes the next one for rate calculation.
Implement the original cpu4gen.h host_get_q_calib_val contract
directly beside the private counter. Drop the extra CPU symbol and
Compat forwarding function. Keep the same read/reset semantics.
The peer also groups the readout with its counter but uses a
separate host provider. Do not reuse PigSynchCount.

Compile all affected consumers together. XP without the additions
cannot link archive, lifecycle and platform consumers, independently
of the tests. Remove the increment alone and CPU profile instructions
return zero. Existing and final coordinated versions pass both
profile and IRQ fixtures on each CPU. Recheck the final and XP
links with the original c_main, keyba, lifecycle and platform
objects removed from private archives. No stale definition can
supply the two endpoints. GCC preprocessing on both profiles maps
cpu_interrupt_map, took_relative_jump, PigSynchCount and the
heartbeat setter to XP lines 229, 233, 468 and 4591 respectively.

Mirror +8/-12 including line control. Compat +5/-20. Tests +4/-4.
479 paths, 87 different, +2961/-3360 in 817 U0 and 594 U3 give 6321 lines. Effective 811 U0, +2961/-2393 or 5354 lines. Down one U0 and three lines. Cached build/repeat, stale
timestamp rejection, 184 units, 15 integrations and 17 checks
passed after refreshing the local manifest hash and rerunning all checks. Both publications match SHA-256 `f424d55946f8ec3acb1420c55c183729d70f36cf26edf7e14c42478411c46b51`. Existing INIs
and snapshots unchanged.
331 necessary, 291 pending, 77 restored, 6 excluded and 192 temporary identities.
Next review checks HLT dispatch, waiting and hardware interrupt release.

## Round 80: Halt and withdrawal

Three frozen c_main identities. In a private checkpoint fixture
resume the same halted CPU with IF clear. Request one Machine
wake, record calls to the actual executor callback, count attempted
waits with a link wrapper that immediately returns, stop on the
second halted checkpoint. Cases in order: idle, quick count five,
hardware bit set. Both CPUs, current and candidate: wakes 1/1/1,
waits 1/0/0, quick count becomes four. Restoring XP at #28 gives
zero callbacks in every case. Restoring #29 produces no idle wait.
Unconditional wait blocks progress in both nonidle cases. The
external timer and input paths signal the executor, so dispatch
cannot depend on whether the CPU can wait. Inside this unit
c_cpu_q_ev_get_count just returns cpu_heartbeat. Check it directly.

Mask pending master IRQ5 through OCW1. Both CPU profiles leave
the hardware bit asserted with a no-op host clear like the peer's
selected CCPU body. Rejecting a stale acknowledgement later cannot
help HLT with IF clear. Implement the existing host_clear_hw_int
contract in c_main using its own CPU_HW_INT_MASK. All callers
in reset and ica already use this contract. Only the removed
Compat wrapper called c_cpu_clearHwInt. cpu4gen.h retains its
original declaration but no selected consumer references that
symbol. No duplicate mask or change to the assertion path.
Recommend checking withdrawal independently in the peer.
The final reset definition maps to XP line 4732 on both profiles.

Mirror +3/-3 including line control. Compat -5. Tests +6.
479 paths, 87 different, +2960/-3360 in 817 U0 and 594 U3 give 6320 lines. Effective 811 U0, +2960/-2393 or 5353 lines. Down zero U0 and one line. Cached build/repeat,
stale timestamp rejection, 184 units, 15 integrations and
17 checks passed. Publications match SHA-256 `cc23ea16b446a0f0de4f8031134e3d52659211a525f88fdf41f47b5072fd3bce`. Existing
INIs and snapshots unchanged.
334 necessary, 288 pending, 77 restored, 6 excluded and 192 temporary identities.
Next review examines x87 operand widths and repeated page checks.

## Round 81: Operand widths

Nine c_oprnd.h differences. Recompile zfrsrvd for the x87
decoders and c_main for memory bit operations. Test both CPUs.
XP #1 through #7 together fail 48 of 84 page cases and four of
eight span cases per profile. Separately #2/3/4/7 fail 8/8/16/16
page cases. #5 accepts a short 32-bit range, #6 rejects an exact
16-bit range, two failures each. Restore neither incorrect size.

Keep the first word check before the final byte. usr_chk_word
already translates the second byte when the first word straddles
the boundary. It cannot validate the remaining pages of a longer
operand. This belongs at decode, before transfer. Bind both steps
once in the existing D_NPX_PAGES macro and drop four duplicate
translations at call sites and their redundant line controls.
No runtime checks added. Extend the fixture with the final byte
of a page as the first address and a nonadjacent second page.
All 84 page cases and eight span cases pass. The old and new
zfrsrvd objects match byte for byte within each CPU profile.

Individually #8/9 fail 56/80 of 288 bit cases. An index of -1
requires the preceding element and address_add handles the
selected address width. A signed cast of the aligned index
followed by exact division by eight passes too but relies on
out-of-range signed conversion and saves no mirror lines.
Keep the peer expressions. Suggest the same x87 macro change
to the peer, with the full-width checks intact.

Mirror +1/-8 including four line directives. Other production
unchanged. Test +4/-4. 479 paths, 87 different, +2957/-3360 in 817 U0 and 594 U3 give 6317 lines. Effective 811 U0, +2957/-2393 or 5350 lines. Down zero U0 and three lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Publications match
SHA-256 `9f48f9bdcdfe0ac467792690dc195db0fdbaafbe511f9968575926f22a878470`. Existing INIs and snapshots unchanged.
343 necessary, 279 pending, 77 restored, 6 excluded and 192 temporary identities.
Next review checks memory observations and reverse x87 buffers.

## Round 82: Operand observations

Thirteen c_page.c identities. On each CPU compare the current
code, eleven independent XP reversions (#2/3 and #10/11 grouped
with their consumers), and two candidates. Each XP control loses
a real machine observation. Word read and write first time out on
the monitor watches. Skip that earlier fixture in isolation to
check single steps. PUSH detects the missing write. POP alone does
not detect #8. An explicit MOV from 0xa00 does. Read each scalar
width at zero to exercise the supervisor path. Split program
installation at the protocol's 32-byte request boundary.

XP and the peer lack this standalone trace contract. Physical
memory cannot reconstruct a guest linear address or distinguish
one reverse x87 operand from independent bytes. Recording before
a store would also report incomplete writes. Keep one observation
at completion. Both loops advance the buffer once per byte.
The slow loop also changes the linear address. Keep both starts.
The npxbuff calls transfer 8/10/14/28/94/108 bytes within one
array. Subtract its start from the final pointer instead of saving
a third variable. Saving length and reconstructing the pointer
also passes but does not improve the delta.

Mirror +2/-4. Other production unchanged. Integration +8/-3.
479 paths, 87 different, +2955/-3360 in 817 U0 and 594 U3 give 6315 lines. Effective 811 U0, +2955/-2393 or 5348 lines. Down zero U0 and two lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Publications match
SHA-256 `be96c0dfb403d37126259cb26b6072beb006c0dd468f1822bcba792e4773107e`. Existing INIs and snapshots unchanged.
356 necessary, 266 pending, 77 restored, 6 excluded and 192 temporary identities.
Next review checks x87 number representation and integer conversion.

## Round 83: Floating point views

Two files, 17 identities. Recompile fpu.c separately on each CPU.
Restoring #1-4 under the old optimization policy loses the exact
0x123400001234 integer in FILD/FISTP. The same XP code with
-fno-strict-aliasing passes, as does the previous copy with either
setting. Other original operations also access double storage
through aggregate views. Limit the option to this translation
unit in both targets, keeping -O3. No runtime adapter. Restoring
#5 alone or together with #1-4 (even with that flag) instead fails
nearest-even 3.5 to qword, low byte 00 versus 04. Keep npx_rint
before integer extraction. Peer shares the casts and rounding.

Restore each of six type layouts separately and together against
the candidate. All layouts together, FP64HI alone and FP64 alone
lose the exact qword. Existing format roundtrips pass with each
of the other four original layouts. In particular an unevaluated
BCD value can be copied without consulting the nibble tables.
Add FLD single -1.5, FLD extended 2.5, FADDP, FBSTP and FNSTSW
after FNINIT. Both CPUs with XP single fields set exception bits.
Either extended field reversal loses packed one. XP FPU_I64
also loses it because BCDLowNibble and BCDHighNibble initialize
the low half first. The integer store alone uses named fields
and misses this. Current and candidate pass. Keep the peer's x86
field order. Swapping inputs cannot correct both native float
interpretation and field access or fix positional constants.

Mirror +4/-6. CMake +3, Compat unchanged, integration +21.
479 paths, 87 different, +2949/-3356 in 813 U0 and 592 U3 give 6305 lines. Effective 807 U0, +2949/-2389 or 5338 lines. Down four U0 and ten lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Publications match
SHA-256 `3e81efd54659d355596500f842921b2f6f50fa439c7e1e4115c41254405bc5ae`. Existing INIs and snapshots unchanged.
369 necessary, 249 pending, 81 restored, 6 excluded and 192 temporary identities.
Next review checks DOS end markers and word I/O layout.

## Round 84: Base CPU interface

Ten body identities across seven paths plus ica.h@87. The joint
change touches nine mirror files. It supersedes the conclusions
about the old ABI in rounds 1, 6 and 7. Three independent XP
terminal SUB controls fail GCC on both profiles in floppy.c
(tape_io.h), ica.c (ica.h) and unexp_nt.c. A source filter would
introduce another build representation. Retain those one-byte
omissions. NTVDM alone or combined with CPU_30_STYLE selects the
excluded NT PIC and SAS interfaces. XP ica.c exports VDMVIRTUALICA
and depends on VDD services. Keep the standalone controller.

Restoring only the old high-first reg order in vga_prts.c fails
the plane oracle on both CPUs. AX supplies AL as index and AH as
data. Defining CPU_30_STYLE alone also fails because the earlier
subset excluded its host_cpu.h and xt.h branches. Reopen those
XP branches together. The LITTLEND union now provides both bytes
directly. Generic word I/O, CGA and floppy consumers use only X
and the byte members. No consumer persists reg padding. Keep
CPU_40_STYLE, CCPU, the existing SPC386 and SPC486 selection,
the same SAS backend and the original interrupt callbacks.

Both XP BIOS return sites now skip the -2 offset, allowing the
original host constant. The XP 8042 pulse calls cpu_interrupt
with CPU_HW_RESET. c_cpu_interrupt sets the same bit 14 as the
former overlay. Remove the overlay, its include option and the
empty notification. The XP ica.h condition also works unchanged.
The two tests now check the actual c_main.c INTR bit 0 rather
than a macro from a different PIC configuration.

INT 15h calls read_descriptor directly. Compat maps the three
members from the single CPU decoder into XP DESCR without casting
between distinct struct types. Verify both attribute bytes, base,
full limit and real block copies with A20 enabled and disabled.
The old pointer canary applied to a removed output parameter.
The read-only peer uses a manually corrected byte order on the
other arm. It can investigate the same base interface only with
its own NT interrupt, SAS, reset and descriptor consumers.

The first partial relink passed IRQ, CPU profile, BIOS access,
ROM, descriptor and VGA on both CPUs. It still linked the earlier
ccpusas4 object. The full rebuild caught a VGA count failure and
two stalled BIOS fixtures. XP's selected host_cpu.h no longer
defines the host_simulate macro. ccpusas4 now calls the existing
function directly. Include XP host.h at its host declarations
to avoid a new implicit function call, confirmed on both CPUs.
Delete the unused Compat slot. Wrap the real function at test
link time only during the simulated guest cases. Keep all real
ROM width checks. Rerun the three failures before full delivery.

Validate XP source locations including tape_io lines 108,
111 and 258, keyba 2847, host_def 149 and both reset returns.
Only the selected XP branches count. The ABI choice removes
two register-order sites and the old limit declaration through
branch selection. Two host definitions return literally to XP.
The independent condition is outside U0.

Mirror +77/-373. Compat +6/-27, CMake +4/-5, tests +24/-27.
479 paths, 85 different, +2947/-3352 in 808 U0 and 589 U3 give 6299 lines. Effective 802 U0, +2947/-2385 or 5332 lines. Down five U0 and six lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Publications match
SHA-256 `574511e814974ae8f892c1c78e5969e3d3972b39dd77c33a8d90adf0d22eb952`. Existing INIs and snapshots unchanged.
371 necessary, 242 pending, 86 restored, 6 excluded and 192 temporary identities.
Next review checks BIOS disk counts, floppy status and ROM addresses.

## Round 85: BIOS and drive status

Three sites in three files. Link each XP control separately on
both CPUs. INT 13h AH=15h gets the count from the guest table.
XP divides at 256 and truncates both halves. At 65536 it reports
zero sectors. Shift and cast pass too, at equal diff cost. Keep
the peer's two 16-bit halves. Changing setCX/setDX cannot restore
bits already discarded by the caller.

The XP ROM control timed out. Write the same six-byte guest CS
report and far return at the truncated address in the fixture.
XP then returns but fails the C000 check on each CPU. A USHORT
cast works but does not reduce the diff. Retain the peer's
expression. No host policy change can repair a lost segment.

The empty backend initializes failure. XP and the peer break
before reporting success. The controller never signals a result.
Success alone and each single-field control do produce results
but return the wrong ST3. The active image backend has additional
drive and media flags, so it cannot replace this empty backend.
Write the only status byte from the original drive and head
accessors in one assignment. A raw mask of command byte 1 passes
but bypasses both named field getters at equal cost. Test all
64 combinations for each of three absent units through the FDC,
including both heads and all unused upper bits. Original SoftPC
and both candidates pass on each CPU. Recommend the peer verify
whether its empty backend is reachable before aligning.

Mirror +1/-2. Other production unchanged. Tests +5/-4.
479 paths, 85 different, +2946/-3352 in 808 U0 and 589 U3 give 6298 lines. Effective 802 U0, +2946/-2385 or 5331 lines. Down zero U0 and one line.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Publications match
SHA-256 `5264c4401aeb9be3ea9add0ae8f99a9dce6eb180a858fe80d856114bc3bddb2e`. Existing INIs and snapshots unchanged.
374 necessary, 239 pending, 86 restored, 6 excluded and 192 temporary identities.
Next review checks which zero-delay device callbacks can enter the archive.

## Round 86: Synchronous events

Three sites in three files. The only producers use add_q_event_i.
The four platform delays are zero throughout operation. Instruction
events pass that delay through unchanged. add_event invokes each
function and returns zero before allocating a node. XP and peer
do not export these bindings for standalone snapshots.

Observe the prior callbacks by wrapping add_q_event_i on both CPUs
during checkpoint boot and a two-sector read on a 17-sector image.
The floppy IRQ, ATA pause and IRQ, and keyboard IRQ each report
delay and handle zero. The ATA queue remains empty after sector one.
Separate builds without these exports pass the same probes and
checkpoint and FDC tests. Preserve the remaining wire IDs and reject
the vacant slots. No change to the event producer is needed.

The previous keyboard assertion observed an empty queue. Command
byte 25h left the keyboard disabled. Write 05h, inject the key,
verify zero nodes, then read port 60h. This schedules one delayed
refill. Restore and dispatch must clear its nonzero handle. Removing
the refill binding fails restore on SPC386 and leaves the handle
set on SPC486. Retain that binding.

Mirror -6. Compat +3/-15. Tests +13/-3.
479 paths, 85 different, +2940/-3352 in 807 U0 and 588 U3 give 6292 lines. Effective 801 U0, +2940/-2385 or 5325 lines. Down one U0 and six lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Publications match
SHA-256 `6ab37e96466b8dfb111195f118b52e6104d50b79421741333d3b15f062197b15`. Existing INIs and snapshots unchanged.
374 necessary, 238 pending, 87 restored, 6 excluded and 192 temporary identities.
Next review checks hard disk command and geometry state.

## Round 87: Hard disk geometry

One composite site in fdisk.c. XP and the peer have no standalone
archive. XP fdisk_physattach assigns driveid from the slot before
checking configuration. No guest command changes it. maxsect is
consumed during fdisk_ioattach after fresh physical attachment in
hda_init. No code consumes curoffset. Keep XP's declarations.
Both attachment and SET PARAMETERS derive byte strides from 512,
sectors per track and head count. Restore those products locally.
Replaying attachment would change the BIOS table and discard the
guest geometry. SET PARAMETERS also changes controller status.

On each CPU set four heads and five sectors through 91h, capture,
change to one head and nine sectors, restore and read CHS 1/2/3
through 20h. Both old and reduced versions return sector 32.
Zeroing head limit, cylinder limit or sectors gives 5Bh. Clearing
the connection gives 0Bh. Without track or cylinder stride the
read reports success but returns sector 2 or 12 respectively.
The permanent test checks all 256 words. Both checkpoint profiles
pass independently with the old and new layout.

Offline conversion from SCPD to SCPE changes only the format,
device length and two drive records. Verify old slot IDs, unused
offsets, physical sector limits and both products before conversion.
Both existing files shrink by 40 bytes. Each old and new file
round trips byte-for-byte with the corresponding full codecs on
both CPUs. This verifies encoding, not a desktop boot.
Repository snapshot SHA-256
`424c1facf000a082fcfff89b7109935483ef482c16bf5039742bdfed09f362d1`.
Win95 snapshot.95 SHA-256
`e745229bc13646df994db8524fd7ba67160fbe622fe89834c5d630191f30ce86`.

Independent issue reproduced before and after on both CPUs.
Save a single-sector read after ten words, finish it, issue a
two-sector read, restore and finish the saved sector. Status D2h
differs from uninterrupted 50h. The function-local rsector phase
survives the intervening command. Keep this separate from geometry.

Mirror +2/-10. Compat +2/-10. Image version +1/-1. Tests +32/-3.
479 paths, 85 different, +2932/-3352 in 807 U0 and 588 U3 give 6284 lines. Effective 801 U0, +2932/-2385 or 5317 lines. Down zero U0 and eight lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `9facec9f583f3f7d760894b1c00d8194c58511bd0dfeda64977deef0b85e07f5`. Existing INIs unchanged.
374 necessary, 238 pending, 87 restored, 6 excluded and 192 temporary identities.
Next review checks the 8042 input port and IRQ acknowledgement.

## Round 88: Keyboard port and IRQ

Two sites in keyba.c. Exercise XP restorations singly, together and
against the current controller in the booted IRQ fixture on both CPUs.

C0h sets code_to_send_valid in XP without assigning the local output.
The output register receives 00h rather than BFh for colour video in
these builds. Its value is not defined by XP. Initializing the local
at entry also passes but replaces a declaration instead of inserting
one assignment. The present case matches the peer's actual assignment
and keeps the strap selection at the device. A host default cannot
supply an omitted local read.

Reading port 60h after a polled F2h response consumes FAh. Explicitly
mask IRQ1, read, then unmask only IRQ1. XP leaves IRR=02h and returns
vector 9. With the clear, IRR=00h and acknowledgement returns -1.
XP only clears here under JOKER, which also bypasses the standalone
reset and A20 paths. A PIC change cannot infer consumption of a byte
by the controller. The peer has a distinct NT keyboard read path.
Keep the single call at the consuming port. Cover early and late EOI
with the existing separate tests.

No production or mirror change. Tests +14/-1.
479 paths, 85 different, +2932/-3352 in 807 U0 and 588 U3 give 6284 lines. Effective 801 U0, +2932/-2385 or 5317 lines. Down zero U0 and zero lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `d7098ea68c0a15c67c1e9bf9797acd5fdd34513bd2c1eedb4c3fa84f6d8fa171`. Existing INIs and snapshots unchanged.
376 necessary, 236 pending, 87 restored, 6 excluded and 192 temporary identities.
Next review checks calibration state, reset and periodic sampling.

## Round 89: Calibration window

Five sites in quick_ev.c. CCPU increments cpu_calibration_count on
QUICK_EVENT_TICK. Its sole reader returns and clears the accumulated
count. Platform resume, queue initialization and restore restart
firstfew. All paths to a measurement pass the first host timestamp.
Discarding at restart as well is redundant. Dropping the timestamp
discard instead includes instructions with no corresponding time.
No caller change or second timer required. The peer does not ship
this C file.

The controlled queue fixture includes the production implementation.
Test both CPU configurations. XP forcing calibration off keeps a
1 ms delay at 100 instructions after measuring 10 instructions/us.
Removing the restart misses the first calibrated count after reset.
Removing only the uncalibrated sentinel retains the previous speed.
Removing only the window reset or the first discard fails the
9999..10000 interval. Verify a resume with old accumulated work,
a partial first tick and a fresh interval, before another fine
adjustment can mask an error. The pending 1 ms remains 20000 at
20 instructions/us.

Only firstfew needs file scope. Restore the periodic timestamp to
its original declaration and keep both period counters local. In
a controlled 91-tick window at 50 million instructions per 200 ms
the 90 accumulated samples exceed 32 bits. With XP's narrow sum
the stride is 88 instead of 4 and a 1 us delay gets 242 rather
than 250 instructions on both CPUs. This tests arithmetic range,
not a speed measurement. Preserve the wide sum. Restoring the
timestamp separates two remaining edits in the U0 projection.

Mirror +3/-4. Other production unchanged. Tests +10/-1.
479 paths, 85 different, +2930/-3351 in 808 U0 and 588 U3 give 6281 lines. Effective 802 U0, +2930/-2384 or 5314 lines. One additional U0 split, three fewer lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `1f5bbfaa6a73ac32c06f8cce7a288615b5e379974fc95a7d9addbf5b8d1ec1c1`. Existing INIs and snapshots unchanged.
380 necessary, 232 pending, 87 restored, 6 excluded and 192 temporary identities.
Next review traces conversion bounds through queue consumers.

## Round 90: Queue conversions

Eight sites in quick_ev.c. Restore each XP edit independently and
compare against the current and whitespace-only candidates on both
CPUs. Use controlled rates with real queue operations. The peer
has no equivalent non-NT queue body.

At 500000 instructions per 50000 us following fine calibration,
the 7000 us keyboard delay requires 70000 instructions. XP's narrow
fine product yields 1280. Inverse scaling of 67400 instructions
must save 6740 us but the XP product saves 727. For the last nine
instructions XP reports nine us. Only one us remains at the queue's
minimum resolution. A drop to 100 instructions per 50000 us then
rounds the positive countdown to zero without the forward minimum.
The CCPU heartbeat only dispatches on decrement from a nonzero value.

A single DSP block can request 16 seconds through DspScheduleCompletion
(62735 samples at 3921 Hz). Exercise that delay with controlled
250 and 300 instructions/us. The original first product produces
778774528 instead of 4000000000. Truncating the inverse intermediate
before rescaling gives 934529400 instead of the counter maximum.
Removing saturation yields 505032704. The products must widen before
the multiply. The public 32-bit queue and CCPU counters need no change.

Separate caller issue. Schedule 1 and 7 ms, cancel the first after
0.5 ms. XP delete_event applies the time-to-instruction function to
a count and its inverse to a delay. At the initial rate this leaves
60050 instead of 650 instructions. At ten instructions/us it leaves
5000 instead of 65000. Reversing the two calls in isolation gives
both expected values. Successively cancelling two 1 ms heads before
a 7 second delay also reaches the initial saturation path. Restoring
the direct XP inverse wraps to 2704032804. The corrected caller gives
700000. Revisit both fallback expressions and inverse saturation with
this caller. Do not use arbitrary direct test inputs alone as proof.

Mirror -2. Other production unchanged. Tests +30.
479 paths, 85 different, +2928/-3351 in 808 U0 and 588 U3 give 6279 lines. Effective 802 U0, +2928/-2384 or 5312 lines. Down zero U0 and two lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `8a242667a969650187aa6f7db7fb50d3affa72a374f4d704c367b6b3adee7a15`. Existing INIs and snapshots unchanged.
385 necessary, 227 pending, 87 restored, 6 excluded and 192 temporary identities.
Next review checks queue archive initialization and ownership.

## Round 91: Staged queue ownership

One composite site in quick_ev.c. XP has no archive. In the
production device archive, measure counts for allocation, then
capture every count, next handle, delay, rate and hash head.
Capture needs no whole-state memset. Keep measure initialization.
Moving zero writes solely to the ends of the hash chains passed
for normal queues but left stale data on recapture of a list node
absent from a restored bucket. Keep per-entry initialization.

Only q_event_snapshot_restore calls snapshot_restore_list. It already
destroys both staged lists via XP q_event_init_structs on failure.
Link the first node to the private head as soon as it is initialized.
Each following node is linked before any next allocation or check.
XP traverses next independently of the hash, so the temporary index
array needs neither NULL filling nor a second scan to release nodes.
The live queues change only after both staged lists succeed.

Both CPUs pass separate queue and checkpoint builds before and after.
In an isolated allocator-counting fixture fail each of six allocation
positions across two two-node queues, then fail a late callback and
a cyclic bucket. Allocation counts return to baseline with the same
live heads and timers, then zero after teardown. Omitting early head
ownership leaks a node. Removing bucket initialization fails restore.
Permanent coverage now reuses nonzero state and rejects the second
tick callback after successful quick staging, then replays both ticks.
No wire change or peer queue implementation.

Mirror +2/-7. Other production unchanged. Tests +9/-4.
479 paths, 85 different, +2923/-3351 in 808 U0 and 588 U3 give 6274 lines. Effective 802 U0, +2923/-2384 or 5307 lines. Down zero U0 and five lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `8461b3e8d6019a3128ae7dadc36430daa51a9da5dadf62441626ae3997e5dd74`. Existing INIs and snapshots unchanged.
385 necessary, 227 pending, 87 restored, 6 excluded and 192 temporary identities.
Next review checks periodic calibration and long host gaps.

## Round 92: Period boundaries

Seven original sites in quick_ev.c. Both CPU profiles, controlled
clock and real conversion and queue code. No equivalent peer body.
Host timer dispatch can drain elapsed work at successive instruction
boundaries. Keep the device's boot and period state in its own
calibrator. The executor only supplies elapsed time and CPU progress.

The XP order updates the 91st period before rejecting a 2050 ms
gap. A 10000 countdown becomes 6896 even when also resetting the
window afterwards. Without discarding old work the next count is
30000 instead of 20000. Without resetting the long window the next
stride is 146 instead of 100. Preserve the early guard. Use its
sample directly to restart both clocks after a gap.

A second host read inside the valid periodic branch can itself
cross a stop. Inject five seconds between reads. The prior result
is 98, or 662 with only XP idealrate restored, against 9999 with
one sample. One validated interval now bounds the final product
by 274725 * 1000, below UINT32_MAX. host_get_jump_restart supplies
1000 on the first tick before any period, including after restore.
The long period still crosses 32 bits. XP's narrow period product
gives a stride of 2 instead of 50 on the next full window.
The new deletion and the restored expression belong to this same
calculation. Preserve the original timestamp difference after the
period code because it reuses tdiff for the longer interval.

With no initial work, dropping the retry divides by zero. Keeping
the old timestamp on retry gives the wrong first speed. Sixteen
hundred million instructions over 6.4 s gives stride 4, or 1 with
the narrow product. Omitting the ratio reset carries the old fine
factor into the next baseline. At controlled 500000/100 us first
samples or 6000000/5000 us period samples the quotient can truncate
to zero. Without the minimum both profiles divide by zero. These are
arithmetic range controls, not measured machine throughput.

Without the wrapper a speed change leaves 10000 rather than 20000.
Without the change check a rejected 100 us sample rounds 9987 to
9980. The wrapper covers the first baseline, periodic and fine updates
without separate rescaling at every exit.

Mirror +2/-4. Other production unchanged. Tests +23/-1.
479 paths, 85 different, +2921/-3351 in 809 U0 and 587 U3 give 6272 lines. Effective 803 U0, +2921/-2384 or 5305 lines. Up one U0 for the removed second sample, down two lines and one U3.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `dc9f60d1ec2126c13f9e08a00e6556c20042597438cf2700605ef12847d0fb17`. Existing INIs and snapshots unchanged.
392 necessary, 220 pending, 87 restored, 6 excluded and 192 temporary identities.
Next review checks timer wrap and interrupt delay consumers.

## Round 93: PIT interpolation

Six sites in timer.c. The XP counter initializer and throwaway both
set guessesSoFar to 2. The only estimating branch calls guess which
increments it on every call. Successful restore reinstates this
counter. Real intervals still advance the timer. No separate flag or
change to host clocks is needed.

Both CPU profiles run the PIT fixture with each isolated change.
The original three-site read block alone issues an IRQ during port
polling. An explicit local flag passes. Using microtick fails after
180000 reads of counter 0 in terminal mode at divisor one. The next
read has guessesPerHostTick 90502, guessesSoFar 3, microtick zero
and lastTicks 65524. It emits a false interrupt and moves lastTicks
to 65523. The existing guess counter keeps 65524 and no interrupt
on both CPUs. Exercise the zero increment in the permanent fixture.

With the 54925 us constant the original division can yield zero
on either the first burst or while timer_multiple_ints is active.
Restore each clamp separately and both together. Each control exits
with stack overflow on both CPUs. add_event invokes zero-delay
callbacks synchronously by contract, including genuine synchronous
device notifications. Do not change the shared queue semantics or
cap the number of hardware interrupts.

PPI initialization clears bit zero and records a low gate. XP
timer_post drives it high. Writing only speaker data, then programming
mode 3 divisor 2712, starts a repeating waveform with moving latched
counts on both CPUs under XP. The corrected gate stays low and
silent. PPI only handles transitions so the first low write cannot
repair a wrong initial level. The peer has the original high gate
and a distinct NT audio path. Verify its own post and speaker policy
before aligning. No change to the peer.

Mirror +3/-6. Other production unchanged. Tests +19/-1.
479 paths, 85 different, +2917/-3350 in 807 U0 and 585 U3 give 6267 lines. Effective 801 U0, +2917/-2383 or 5300 lines. Down two U0 and five lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `e2d02bd10bc999b3a771a45dd62a8899f18f4a776577a5e85f60d7c012075bc7`. Existing INIs and snapshots unchanged.
396 necessary, 214 pending, 89 restored, 6 excluded and 192 temporary identities.
Next review traces PIT archive fields and callback identities.

## Round 94: PIT snapshot state

One composite site in timer.c. XP has no standalone snapshot. The peer
uses the NT timer lifecycle. vm_driver_run resets the machine before
restoring the image. timer_init calls Timer_init, which binds channel
zero to getIdealTime and the other channels to getHostSysTime.
The snapshot does not replace the timer objects. Every public access
selects its channel. checktimelock drains synchronous work before the
execution boundary. No production caller of axe_ticks, no activation
of hack_active and hence no timer_no_longer_too_soon event. Retire
callback ID 1 without renumbering event 2. Calibration defaults are
not live execution state. Per-channel clk and output period have no
reader. runCount consumes delay during setup and outputWaveForm clears
it. host_timer2_waveform takes pitch from the low and high counts.

SPC386 and SPC486 checkpoint and PIT pass before and after reduction.
An isolated build clears pcu and checks all three initialized clock
bindings during restore. Both suites still pass. The PIT test selects
channel two and restores a live backlog before actual event dispatch.
Losing active_int_event fails this test on both CPUs. Two SCPE files
have 11 and 64 outstanding interrupts with delays 4577 and 845.
Both source and converted images round-trip byte exactly through
their respective codecs on both CPU profiles. Migrate both in place,
70 bytes smaller each. No alternate reader. SCPF hashes in order
(repository, Win95) are
102bc9a12f685f7c8738ac030e0010ef8eaa12d210db075577de45363ad2c497
and 4ce6ae033c40802f07d7a18f239aa2ef69842f754c4f8d0ad14ee1a2f47beca4.

Mirror +2/-33. Compat +8/-23. Machine +1/-1. Tests +13/-3.
479 paths, 85 different, +2886/-3350 in 807 U0 and 585 U3 give 6236 lines. Effective 801 U0, +2886/-2383 or 5269 lines. Down zero U0 and 31 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `9d220286a08f55eadaa88617321d099eaa0fed831b6a8af536cb2e3367380092`. Existing INIs unchanged.
396 necessary, 214 pending, 89 restored, 6 excluded and 192 temporary identities.
Next review checks DMA channel decoding, wrap and transfer width.

## Round 95: DMA controller contracts

Thirteen sites in at_dma.c and dma.h. XP guards the adapter accessor
under NTVDM. Removing its object definition from a private machine
archive leaves nt_sbdsp and archive unresolved on both CPUs. The
selected accessor keeps the XP body. Direct global exposure changes
the original DSP call and bypasses the API. Enabling NTVDM would
select an unrelated environment. No second controller in Compat.

For an active burst the low address read samples the DSP and updates
the DMA registers. XP compares port 2 to channel 1 and misses that
sample. Independently restoring the count comparison passes with
VSB_DMA_CHANNEL 1 (port 3) but fails on channel 3 (port 7, XP
expects 5). A shared caller cannot remap these ports without
misdirecting the actual controller read. Retain the paired decoding
pending the scope decision on non-default devices.

On both CPUs the real GFI writes sector two from a forward list
then formats sector one from offsets 2, 1, 0, ffff on page four.
XP split omits zero, command dispatch succeeds but ST0 reports
failure. Independently restoring the XP read group increments the
wrong side and decrements the output pointer. Even when ST0 passes,
readback lacks the expected filler. Check both sectors. A paired
byte-only candidate with d++ and s-- passes FDC but fails the word
read matrix. XP write alone fails word memory comparison. A word
must preserve lane order while stepping down two bytes. The two
prototypes, two calls, two definitions and two loop bodies propagate
the unit from do_transfer without shared state. Only the floppy
uses dma_request in this product. Do not silently drop the secondary
controller contract or count it as proven product usage. NTVDM64
uses the same decode, split and unit-aware copies.

Mirror and other production unchanged. Tests +20/-3.
479 paths, 85 different, +2886/-3350 in 807 U0 and 585 U3 give 6236 lines. Effective 801 U0, +2886/-2383 or 5269 lines. No U0 or line reduction.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `2e7c91fa21663ceb1cb1a59b5e06ab80bc5609ab10171ebe2dafa6c15d6e6124`. Existing INIs and snapshots unchanged.
400 necessary, 201 pending, 89 restored, 6 excluded and 201 temporary identities.
Next review traces PIC hook state, ICW sequence and delayed IRQs.

## Round 96: PIC snapshot state

Five pending identities in ica.c and a repeat of the P3 capability
control. Both profiles pass checkpoint, IRQ, delayed IRQ and EOI
with the old and reduced representations. Restoring XP hook support
stops repeated guest IRQ0 delivery. CCPU never retires hook frames.
The gate blocks depth increments, the non-BOP path never sets a
hook bit, and no product device uses add_q_ev_int_action or calls
action_interrupt directly. Reset invokes ica0_init and ica1_init,
fixing adapter identities and clearing callbacks. Remove the unused
hook mask, depth, progress, decay, callback parameter and role from
the archive. No remaining PIC decode failure, so restore is void.

XP has no checkpoint. Its function-local ICW phase is not available
to capture. Omitting restoration fails the programmed vector base
on both CPUs even with the phase assertion removed. The same IMR
data port may expect ICW2, ICW3, ICW4 or OCW1. Replaying commands
would clear live requests. The scan consumes IRR, IMR, ISR, priority
and mode. Acknowledgement uses the vector base, cascade selection and
per-line multiplicity. The asserted line and CPU latch determine
whether an IMR write drops INTR. A single bit cannot represent
multiple requests or distinguish a delayed line. NTVDM64 also masks
DelayIrqLine during scan. XP without it exposes a pending request
before the timed release. Deferring the entire raise would lose the
guest-visible pending IRR and cancellation count.

The older IRQ test masks the line before cancellation and passes
without master withdrawal. StopDspTransfer and disk devices can
clear it directly. The new test withdraws an unmasked IRQ during
HLT with IF set. With XP on either CPU the next checkpoint leaves
HLT. Rejecting a stale acknowledgement is too late. The master
scan must retain other deliverable requests, which a blind host
clear cannot decide.

Both SCPF files have initialized roles and zero discarded tracking.
Offline migration removes 586 bytes each. Source and SCPG each
round-trip byte exactly with their own codecs on both CPU profiles.
Repository and Win95 SCPG SHA-256 respectively
5d41cae8c9044ad12a3327211730c5c84a3a0b2481046d0932b3da86985f6d25
and ffb1df712ffb1286b9abf952eaa0d8c3aa9e025d185dc896cf909a7a6a76f637.

Mirror +5/-36. Compat +4/-23. Machine +1/-1. Tests +28/-5.
479 paths, 85 different, +2855/-3350 in 807 U0 and 585 U3 give 6205 lines. Effective 801 U0, +2855/-2383 or 5238 lines. Down zero U0 and 31 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `e498dbe6e9faa36c0c25cb197b03e39d7d38e9a4e909593e159bc7cb5a928970`. Existing INIs unchanged.
405 necessary, 196 pending, 89 restored, 6 excluded and 201 temporary identities.
Next review checks CMOS clock conversion and PPI gate state.

## Round 97: RTC and speaker state

Four sites across cmos.c and ppi.c. SPC386 and SPC486 pass original
product and reduced checkpoint, CMOS, floppy and sound runs.
The XP constant reports a hard disk to a floppy-only machine. POST
needs both configured slots from Compat. Removing REG_B_INIT breaks
the 15:00 BCD readback. XP sets the conversion functions but leaves
the byte zero at cold boot or stale at reset. A guest reading and
rewriting it can switch the hour format. No NTVDM64 equivalent CMOS
file in the selected tree. Its PPI uses the NT speaker backend.

After copying the register bank, writing B back to itself through
cmos_outb selects the original conversions. The value compares equal
so no periodic event is scheduled or cancelled. Restore the selected
address directly without changing NMI. Skipping replay fails guest
hour reads after changing modes. Exercise all four combinations.
Keep the selected index bound for the pointer and the phase bound
for the next modulo-18 increment. The IRQ enable is set by cmos_init
and never cleared. rtc_init synchronizes and dereferences ht before
any snapshot. Only seven consecutive int fields from the selected
XP host_tm are visible. Copy these to the typed 32-bit field array,
keeping field-wise wire encoding. Both individual assignments and
the array copy pass. A six-field control fails. Check all seven via
independent port reads and recapture. Neither yday nor isdst feeds
the RTC. XP adds to user_time but has no consumer of the result.
Keep the alarm reset, tick phase, live period and event handle. POST
writes A without necessarily computing a period. The sync, alarm and
periodic callbacks must survive the queue codec.

PPI initialization sets both low histories. Writes update bits zero
and one with their edge latches, reads toggle only bits four and
five. Restore derives both latches without sending a gate transition
to the just-restored PIT. Omitting gate restoration loses the next
falling edge in mode three on both profiles. Check the actual PIT
gate and speaker behavior instead of a redundant archived boolean.

SCPG and SCPH round-trip byte exactly on both CPUs. Each existing
image shrinks by 33 bytes. Repository and Win95 hashes respectively
72b4a2be19201b545d64a2fdfe019770042ff5298115b63fc43fd5d5c2d672e0
and 06d4da4bd35b0e22d13f083f1f6ffede686b57fda9359bc0a2f35badb20eed90.
Mirror +6/-38. Compat +3/-13. Machine +1/-1. Tests +36/-9.
479 paths, 85 different, +2823/-3350 in 807 U0 and 585 U3 give 6173 lines. Effective 801 U0, +2823/-2383 or 5206 lines. Down zero U0 and 32 lines.
The initial check flagged a raw int32_t in the added fixture. Use lib_i32 and repeat all suites.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `ecf5674676676f5e16ddb91cf2d13e4b4d1e6d3b3dfc92c5f926db6597901894`. Existing INIs unchanged.
409 necessary, 192 pending, 89 restored, 6 excluded and 201 temporary identities.
Next review checks queue restart scale and hash identity.

## Round 98: Queue units and order

Three pending sites in quick_ev.c. The selected peer has no equivalent
quick_ev.c. On both CPUs the scale from host_get_jump_restart is
always 1000. Read it at rebaseline before converting a restored
deadline. Restoring with the cold sentinel still installed loses the
1000 us to 10000 instruction conversion. Both existing files contain
1000. The XP jumpRestart declaration can return to its original scope.
Putting usecPerIJC there also fails in capture, restore and init_q_ratio.
Even moving the entire archive past its first use would not fix
initialization. A new forward alias or reset wrapper buys no reduction.

Under CPU_40_STYLE insertion already uses the same unit for time
and instruction requests. Both dispatch and cancellation apply the
same conversions. Only the separate tick list counts ticks directly.
Derive one kind per list. Deliberately selecting quick units on the
tick list escaped the one-tick test because of the minimum delay.
With two ticks between callbacks it fires early on both CPUs. The
build found a DSP test tied to the removed tag. Check the actual
completion callback and its 93000 us deadline instead.

XP appends handles in allocation order but links events by deadline.
Reusing handle 1 after ffff with the later insertion due first
proves why the archive must preserve both orders. Rebuilding by
deadline cancels the wrong event. Keep bucket membership, next
handles, original and relative times, parameters, callback IDs,
remaining countdowns and measured ratios. One bounded traversal
now wires each bucket through successive slots. P91 partial
allocation, late callback and cycle controls still pass. Old and
new queue and checkpoint variants pass on both CPU profiles.

SCPH and SCPI codecs independently round-trip both images byte
exactly on both CPUs. Each has one quick and two tick entries,
saving 16 bytes including the host scale. Repository and Win95
hashes respectively
3d97215edacbf2a2e3ba1f68a940aeb5b3a6e5294f31671a431d9cad48e024cc
and 4392fa9006d4e216e2b30649632f890ee20065d69a6cc34c14d5f931dc8c5319.
Mirror +15/-21. Compat +5/-6. Machine +1/-1. Tests +36/-8.
479 paths, 85 different, +2815/-3348 in 807 U0 and 585 U3 give 6163 lines. Effective 801 U0, +2815/-2381 or 5196 lines. Down zero U0 and 10 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `5d982d0b0bd5d76943c87635fac8bb095a13a95eaeae2f20693d76b1cbbe93ac`. Existing INIs unchanged.
412 necessary, 189 pending, 89 restored, 6 excluded and 201 temporary identities.
Next review checks floppy result phases and pending drive status.

## Round 99: Floppy sense slots

One composite site in fla.c. XP has no standalone archive. The four
slots are each three bytes (full, ST0, cylinder). Use the same copy
as the adjacent FDC command and result arrays. The wire format stays
unchanged. Reset by toggling the DOR, consume all slots with
command 08h, restore, and read C0 through C3 again. Without restore
drive zero returns 80. With just three slots drive three returns 80.
SPC386 and SPC486 pass both the original assignments and array copy.

The earlier test ignored RQM between SPECIFY bytes. A data write
clears RQM. Poll status between writes, save after byte two, change
controller state, restore, complete the command with ND set. Removing
either command ID or command count fails to enable ND even with the
corresponding internal assertions removed. Sense commands can bypass
the normal command buffer. The current command cannot generally be
derived from its first byte. Keep interrupt line distinct from gated
PIC delivery. A motor-off DOR write need not change drive_selected.
Early I/O returns may leave fla_busy observed by time_day.c.

Independent finding in a private floppy image. SPECIFY with ND set
then WRITE DATA accumulates 16 bytes and resumes with count 16,
sector size 512. Guest bytes are 77, channel two memory is 33.
With the old archive or a deliberately different AA buffer after
restore, readback of sector two yields 33 at bytes 0, 15 and 511
on both CPUs. Neither XP non-DMA buffer transfer helper runs.
The current GFI image backend always uses dma_request. Record this
separate functionality question and preserve the 8192-byte payload
pending a decision. No hardware behavior or GFI change here.

Mirror +2/-14. Other production unchanged. Tests +24/-2.
479 paths, 85 different, +2803/-3348 in 807 U0 and 585 U3 give 6151 lines. Effective 801 U0, +2803/-2381 or 5184 lines. Down zero U0 and 12 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `11bc96d184dc1779f23c8b9ac0437962163618c881789628d27f941783b261da`. Existing INIs and snapshots unchanged.
412 necessary, 188 pending, 89 restored, 6 excluded and 202 temporary identities.
Next review checks InPort mouse latches, reads and reset.

## Round 100: InPort button history

Three sites in mouse.c. Machine mouse ingress normalizes both
buttons. On the HOLD edge XP writes left into bit two and right
into bit zero. Movement and edge flags occupy other bits. Subsequent
motion and buttons accumulate independently until the next edge.
Device reset leaves the latched status and previous buttons intact.
Cold initialization clears both. Use those status bits for the two
previous values. Keep the pending buttons, signed deltas, held data,
status, mode, selector, interrupt burst counter and ID phase. The
wire widths enforce the signed movement range. Invalid button or ID
values would break bit positions or alternating chip identity.

Both CPUs pass original and reduced mouse and checkpoint fixtures.
All four held button combinations with opposite pending input and
deltas -128 and 127 preserve changes and return 80 and 7f. Replacing
history by current input loses the edge bits. Removing all cold
initialization or only the XP reset call also fails. CCPU IN8
dispatches directly to the device with an uninitialized temporary.
Restoring XP leaves a seeded A5 unchanged for unimplemented registers
3 through 6. Use IO_EMPTY_PORT_BYTE_VALUE as in ios.c. A Compat port
wrapper would miss direct dispatch. The peer keeps XP reads and init.
Check its input dispatch and session lifetime before sharing changes.

SCPI and SCPJ round-trip exactly on both CPU profiles. Compare decoded
values explicitly after both migrations. Repository data1/status are
255/64 and Win95 0/32. Both use mode 9, selector 7 and burst count 5.
Each image shrinks by 27 bytes. Repository and Win95 hashes respectively
112113d8c17cbe31fb0cac37123acd4a275d1ada860d287acf20568e3fba0376
and ca3a1a37051a08bcc7652fe7ae0fd0dfaf43257d60bc65c03ec2f4acae2e2d62.
Mirror +4/-10. Compat +16/-20. Machine +1/-1. Tests +34/-3.
479 paths, 85 different, +2797/-3348 in 807 U0 and 585 U3 give 6145 lines. Effective 801 U0, +2797/-2381 or 5178 lines. Down zero U0 and six lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `111e61b9268f4741065016ff313330852d34d2c79db08accce001f1668239ce1`. Existing INIs unchanged.
415 necessary, 185 pending, 89 restored, 6 excluded and 202 temporary identities.
Next review checks serial controller state and callback ownership.

## Round 101: Serial control state

Two sites in com.c including the P33 header rationale. XP has no
archive for its private port state. The peer also uses local state.
The driver runs machine reset before image restore. BIOS reset calls
com_init on all four ports, setting priorities 4/3/4/3. com_reset
initializes the shared LCR mask to 59. Neither changes after setup.
TX data goes to the host or RX synchronously within the port write.
The next transmission overwrites it before use. Drop those copies.

set_break, set_loopback, set_dtr, set_rts, set_out1 and set_out2
update the edge history after the corresponding registers. Their
ON/OFF values match the six bits for all 256 LCR by 32 MCR writes
on each CPU. Restore those bits directly. Replaying guest writes
would flush input and notify the host. COM1 loopback returns A5
after destructive non-loopback traffic in both original and reduced
checkpoint tests. Omitting loopback restoration fails both CPUs.

Keep the RX byte, divisor and control/status registers, scratch and
pending interrupt sources. Reading through ports consumes input or
acknowledges interrupts. Only valid divisors update the delay index.
The first read drains host input. Store the bounded index and flag
as bytes. Retain the index upper limit for TX_delay and RX_delay.
com_critical spans receive events and pacing depends on the launch
environment. Both event callbacks are private to the XP module.

Both CPUs round-trip both images byte exactly in SCPJ and SCPK.
The old reader located COM at 80743 bytes from the device section
end. All eight ports match reset constants and derived controls.
Each image loses 146 bytes. Repository and Win95 hashes respectively
9df8d7fba4117c0025ffb3981dd2bae9a97be738d61242df8255842b39a6d021
and a116a0c75a661755877fc379ce6d39d2cd5bfaa92c09866cc3633ee6bda4ff52.
Mirror +7/-20. Compat +4/-16. Machine +1/-1. Tests +17/-3.
479 paths, 85 different, +2784/-3348 in 807 U0 and 585 U3 give 6132 lines. Effective 801 U0, +2784/-2381 or 5165 lines. Down zero U0 and thirteen lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `9593f2aa7bffcd184f3f41a533ace34965f7f1b067204d0ad8f61d3e8d3b6136`. Existing INIs unchanged.
416 necessary, 184 pending, 89 restored, 6 excluded and 202 temporary identities.
Next review checks parallel register widths and delayed event ownership.

## Round 102: Parallel register arrays

One composite site in printer.c. XP and the peer have static register
arrays, a shared retry counter and per-port timer handles. Compat owns
the host buffer, not the pending STROBE, status or ACK phase.
Reads advance state, writes can print twice. Replaying I/O cannot
reconstruct private state. Keep both callback bindings and handles.
The first OUT event starts ACK and the second ends it. Polls cancel
the corresponding queued callback. A failed host_print_byte, including
a failed open of the virtual buffer, sets two status retries. The
status bit alone cannot encode whether a retry has been consumed.

Both builds use three ports, byte half_word and IU8, signed 64-bit
q_ev_handle. Match these in the archive and copy each array directly.
No new representation for Compat to translate. The original and
reduced checkpoint fixtures pass on both CPUs. Dispatch first gives
ACK low then high. Polling before dispatch gives high then low and
leaves no queued callbacks. Replacing the restored phase with READY
passes the first case because dispatch sets OUTA, but loses the low
pulse on early polling on both CPUs.

The SCPK reader places parallel state 79209 bytes before the device
section end. Both SCPK and SCPL round-trip byte exactly on both CPUs.
All four arrays fit bytes. The two images each lose 18 bytes.
Repository and Win95 SHA-256 respectively
2d8b5629fee27e61a19d48967c40d28473c633e446702b2bc88c03f84ea22ea4
and c0df1c6fa43bb532cb1eeb03025e0ac033e6615d4a687df8386bd1659df41404.
Mirror +12/-19. Compat +8/-8. Machine +1/-1. Tests +17/-5.
479 paths, 85 different, +2777/-3348 in 807 U0 and 585 U3 give 6125 lines. Effective 801 U0, +2777/-2381 or 5158 lines. Down zero U0 and seven lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `854fd1f5ab375d7eb03e352af315c793bcd2ef7a4ad29c70c5c56595941bf0e4`. Existing INIs unchanged.
417 necessary, 183 pending, 89 restored, 6 excluded and 202 temporary identities.
Next review checks keyboard modifier flags, FIFO and held key arrays.

## Round 103: Keyboard pending bytes

One composite site in keyba.c. The peer uses the same extra break
tables but does not implement this archive. Two independent production
sequences fail with the old archive on both CPUs.

* With Num Lock, press key 83, drain four make bytes, then send F0 01.
  The virtual keyboard still owes Set 2 E0 F0 12. XP switches tables
  without changing the pending pointer. The old capture records -1 for
  the slot and restore fails. Preserve the actual zero to three bytes.
  Only the active flag distinguishes an empty Set 3 sequence. The key
  identifies release. Controller-owned storage survives disposal of
  the image. With the source cleared, the next key yields translated
  E0 AA. Left and right Shift also preserve E0 12 and E0 59.
* Send 50 EE commands before reading. One byte reaches the output
  latch. The old 48-byte limit rejects 49 queued replies. XP uses a
  64-entry ring with one reserved slot. Immediate replies and overrun
  bypass the ordinary key threshold. Copy logical bytes, accept 49
  and 63, reject 64 and reuse calc_buff_6805_left to clamp free space.
  Masked occupancy always fits. Capture no longer needs a failure API.

Both CPUs pass 256 command bytes, AD/AE, output port writes with
reset inactive, and 64 modifier combinations. Derive translation
and interface disable from the command byte and the A20 latch from
output bit one. IRQ enable has an independent D1 writer. Command
responses can set status without filling the scan latch. Keep both.
AT_kbd_init receives fixed VGA from config_inquire, giving BF.
Modifier flags are the union of left and right. Waiting for a
keyboard parameter also suspends scanning until held events replay.
A held key 30 across F3 and 0B yields 3A. Clearing suspension loses
the make. XP key 30 is Caps Lock, not the Set 1 code 1E.

Retain scan set, programmable key types, down counts, Num Lock,
overrun and split translation state, scanning enable, both protocol
sequences, command destination and refill handle. They select break
generation, suppress repeated makes, control queued responses and
cancel delayed refill. The scratch pair is written before consumption.
Only do_key_repeats observes repeat timing. Both machine archives
define that function and its pointer in keyba alone with no consumer
of either. Omit timing and repeat-key payload. Keep XP code intact.

SCPM uses byte arrays for FIFO, key types and controller bytes.
SCPL and SCPM round-trip both images exactly on both CPUs. The old
reader places keyboard data 606893 bytes before device section end.
Both images have no active pending break and match derived flags.
Each loses 230 bytes. Repository and Win95 hashes respectively
3c2cf8146921157e46124d4242eb8621ace1c5d0f6920e6d3a13d074f0769910
and e86dfe2da15951044d912cc36680848fa33261c5d0e7e1e31616e7e719cd8dca.
Mirror +35/-49. Compat +24/-42. Machine +1/-1. Tests +59/-29.
479 paths, 85 different, +2763/-3348 in 807 U0 and 585 U3 give 6111 lines. Effective 801 U0, +2763/-2381 or 5144 lines. Down zero U0 and fourteen lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `27bcbdb1e108d9240637e969393484003f8677a7eaf3fb85e9505fbfcce09bc6`. Existing INIs unchanged.
418 necessary, 182 pending, 89 restored, 6 excluded and 202 temporary identities.
Next review checks BIOS text addressing and scroll dispatch.

## Round 104: BIOS video apertures

Sixteen sites in video.c. The T99 S33 windowed DOS trace records
VM=1, BDA mode 3, physical base A0000 and AH0A writes to the wrong
page. Reproduce the split using unchained SAS and B8000 with the
cached graphics range. XP mode setup also uses those globals for
graphics. Changing the cache at dispatch would leak a text address
to graphics. Saving and restoring around dispatch could overwrite a
mode set by the guest INT 10h reentry in vd_write_teletype. Compat
does not choose these SAS addresses. The peer uses the same single
vd_text_mode expression. It avoids eleven copies of the mode lookup.

Restore sites 2 to 11, 15 and 16 individually on both CPUs. Each
loses its corresponding row, cell or attribute in the ledger.
For 6, source below get_screen_base skips assignment. Forcing TRUE
matches the XP down-scroll failure. FALSE preserves the SAS path.
The original one-row fixture missed 4 and 5. With 4 alone the first
clear expands to the page end and wipes a sentinel on row three.
At page offset 7FFC only two words fit. An isolated fill probe
observes a different count with 5 restored and AFFFF cached. The
permanent fixture uses a synthetic shorter limit BFFFD to check
the last word without issuing a large fill in a negative control.

For 12 and 13, compare INT 10h AH0C writes with AH0D reads across
three rows and twenty columns. XP halves the plane stride from
eight to four per guest pair. Restoring XOR alone loses 3 XOR 1
and restoring replacement alone loses 3 on both CPUs. Moving the
conversion to the caller would change the dirty mark or CGA path.
The peer still has both XP shifts. Verify its active dispatcher
and plane layout before adopting the two SoftPC corrections.

For 14, both isolated XP builds lack four stream names at 2751
through 2754. XP defines them only under NTVDM. The peer selects
that environment. Restoring declarations alone leaves the buffer
and update backend missing. The earlier disabled Compat substitutes
had no enable producer. Keep the one removal and real BIOS output.

Mirror, Compat and machine unchanged. VGA tests +52/-0.
479 paths, 85 different, +2763/-3348 in 807 U0 and 585 U3 give 6111 lines. Effective 801 U0, +2763/-2381 or 5144 lines. Down zero U0 and zero lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `ffab18e18ab1d6fa3d2598c867a263cd005c224ca54f4103bf5ad13c8f1b5171`. Existing INIs unchanged.
434 necessary, 166 pending, 89 restored, 6 excluded and 202 temporary identities.
Next review checks CHAIN2 C fallback writers and their active dispatch.

## Round 105: BIOS CHAIN2 writers

Fifteen sites in two files. ega_write_routines_update selects BIOS
callbacks independently of the generated SAS vector. Enter mode 3,
set page one cursor to zero and select writes with sequencer 2,
GC5 and GC8. AH09 uses the word callback and AH0A the byte callback.
VID_LEN at 044C is guest writable. Its usual 1000h and a deliberate
1001h reach both parities without injecting a handler. This verifies
the guest interface, not frequency of odd page lengths in applications.

On both CPUs check 32 combinations, comparing all twelve bytes
including untouched lanes. A pair occupies eight bytes. An odd
word crosses to the next even pair, while the high byte selects
planes independently. All 30 one-site XP controls fail. The first
two copy sites already fail text plane handoff. The other thirteen
fail the new oracle, including Mode 2 plane 2 enabled alone.
All fifteen corrections match the peer. They change only the
wrong operand at each XP access. Pre-scaling the argument would
also change the guest dirty address and leave the odd step wrong.

Restore both files together and select SetBiosWrites using the
current chain2_evid mode rather than its hardcoded copy index.
Both CPUs lose the independent plane latches. For example 44332211
with full plane enable and Mode 1 even byte must produce 11 and
33 on planes 0 and 2. The candidate leaves 55 on plane 0 and
writes 11 to plane 2. PLANES_ENABLED chooses one wplane pair for
the generated path. Masked Mode 0 also yields 1F instead of 2F
on an odd byte. Do not substitute this pair-specific interface.
Copy alone already uses the selected pair, but swapping it to
the other ABI would leave the XP handler table inconsistent and
require new callback declarations and width adaptations.

Mirror, Compat and machine unchanged. VGA tests +40/-0.
479 paths, 85 different, +2763/-3348 in 807 U0 and 585 U3 give 6111 lines. Effective 801 U0, +2763/-2381 or 5144 lines. Down zero U0 and zero lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `cdc5f5907ba2b4b1c645f5e76c995b7c1cc26bdfecb46ba8f98d9620f34ce440`. Existing INIs unchanged.
449 necessary, 151 pending, 89 restored, 6 excluded and 202 temporary identities.
Next review checks rotation reset, read masks and VGA writer selection.

## Round 106: VGA display mask and writer selection

Eight sites in four files. VGA SR0 reads always return 3. Its
write enters ega_seq_reset which overwrites the private byte
before consuming it. Reading the separate VGA shadow instead
fails VGA frame on both CPUs. Reset followed by clock blank
then enable leaves the display enabled, but replay of private
reset 0 disables it again on both CPUs. Save the resulting
mask after the last reset, clock or attribute write and apply
it after register replay. Check all four SR0 values and both
write orders. No second state or Compat access to private data.
SCPN replaces one byte. Both SCPM samples had reset 3, clock
bit 5 clear and attribute display enabled. Migrate to zero.
Both images round trip identically with their respective old
and new codecs on both CPUs. No claim for arbitrary SCPM input.

C_GFX_ADAPTER selects VGA. vga_init takes over GC8 before
guest use. vga_term restores the EGA table at disconnection.
An abort probe at ega_mask_register_changed never fires in
VGA and checkpoint tests. Revisit before enabling standalone
EGA. Peer retains both GC8 changes. For VGA, CPU40 Glue is
empty and the XP table argument is obsolete. Redirecting
Glue also affects unrelated dispatch. Keep SetWritePointers
at the real change. Single-site XP controls on each CPU fail
510/8193 writer checks. Independent register reads without
mask shape assertions fail 22664/24576 for XP CHAIN2 and
18432/24576 for XP CHAIN4. Only their producer can cover
all readers without duplicating the lane correction.

XP rotation loses one writer selection check, not bytes.
Six alternating samples per variant of 500000 c_sas_store
writes after a nonzero shift returned to zero, checking all
planes, give median selected vs stale generic milliseconds
31.5 vs 49.5 on SPC386 and 35.5 vs 51 on SPC486.
Remove only the guard. PROD erases always_trace3. Peer can
use this smaller form if its trace requirements agree.

Compat +6/-3, machine +1/-1, tests +28/-13.
479 paths, 84 different, +2754/-3346 in 803 U0 and 582 U3 give 6100 lines. Effective 797 U0, +2754/-2379 or 5133 lines. Down four U0 and eleven lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `6f9d9fa19b6773b280b65dbdade658b1acb3ec9c9c9654a1d5da659586b2baaa`. Existing INIs unchanged.
453 necessary, 143 pending, 93 restored, 6 excluded and 202 temporary identities.
Next review checks VGA cursor, panning and register side effects.

## Round 107: VGA cursor and panning

Nine sites in two files. Both CPUs fail each single XP reversal.
CRA disable and reversed ranges must hide on every recalculation.
CRA readback also requires storing the whole byte when only bit 5
changes. The XP assignment to visibility is overwritten on every
path in do_new_cursor before host notification. Keep the original
write block and compare its existing eight-bit temporary, including
bit 5. Peer final visibility check alone fails the CRA round trip.
Restore the XP zero-end branch. Only start zero reaches it, so set
height to one. Retain inclusive height for nonzero intervals.
Both window and console consume these spans over four font heights.
Fixing in Compat would miss register readback and duplicate the
shape policy. CR14 alone needs a refresh to publish the underline.

No substitute for the shared declaration in egaports. Both the
dirty update and the three EGA painters need the AC shift with
line compare applied. A zero shift stub fails the one-pel pixel
oracle. Without checking the dirty count, individual XP controls
lose the shifted top row on AC13 or leave the lower split shifted
on AC10. Preserve change detection to avoid repainting identical
values. The peer still stores AC13 without this repaint mechanism.
It should verify its own host path before adopting these changes.

Compat and other production outside the mirror unchanged. Tests +18.
479 paths, 84 different, +2755/-3328 in 803 U0 and 583 U3 give 6083 lines. Effective 797 U0, +2755/-2361 or 5116 lines. Down zero U0 and seventeen lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `ab51607470daa8621b5c19d6c15015c1e0f0214a123d54513316c42c4f394c45`. Existing INIs unchanged.
462 necessary, 134 pending, 93 restored, 6 excluded and 202 temporary identities.
Next review checks VGA snapshot register capture and replay.

## Round 108: VGA register replay

One composite site in one file. XP lacks the device archive used
on pause, reload and same-process resume. The VGA unit owns the
private DAC phase and register handlers. Moving its controller
state to Compat would split the same transaction. No peer snapshot
contract to align. Drop the duplicate GC and AC field maps and
read directly into the four byte arrays via XP port readers.
Restore each selector immediately, including the AC data phase.
All fields are assigned. Compare zero-initialized test objects
so padding is not a reason to clear the entire production record.

V7 A5, F3, F9 and FE expose 89h, 03h, 01h and 0Eh respectively.
The other bits are unused per vgaports.h. Pointer switching uses
bit 7, banking uses bit 0 and the write path uses bit 3 of FE.
Its whole-byte cache comparison only triggers reselection.
Exercise discarded bits and active fields on both CPUs.
V7 83h aliases the AC index exactly. Drop its extra byte and
the status port read that reset the phase after duplicate replay.
The cleared address starts in index phase. Verify a data write
immediately after reload. SCPO migration checked that the device
payload only loses byte 60 of the controller in both samples.
All eight old/new image codec round trips were byte exact.

With CRA 5 and V7 EB 38h both old CPU builds lose CRA on reload.
Program CRTC in ascending order while unlocked. CR11 protects only
earlier indices. Apply V7 afterward so EB cannot suppress replay.
Both CPUs now recover 5 and ignore the subsequent protected 6.
Keep C-VID foreground latches independent. The V7 BIOS also uses
foreground_latch_1 as mode identity and can clear it directly.

Compat and machine each +1/-1. Tests +29/-5.
479 paths, 84 different, +2731/-3328 in 803 U0 and 583 U3 give 6059 lines. Effective 797 U0, +2731/-2361 or 5092 lines. Down zero U0 and 24 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `d801283df91241672fd7d7f3b43317da17778e38c34edb8689478ae846a00319`. Existing INIs unchanged.
462 necessary, 133 pending, 93 restored, 6 excluded and 203 temporary identities.
Next review checks remaining VGA reset and DAC requirements.

## Round 109: VGA reset

One composite site in one file. XP has no controller restore.
Reuse vga_term before vga_init. All disconnected ports are rebound,
nt_free_font is inert, read and write dispatch are initialized
after termination and CR14 unconditionally sets doubleword mode.
The XP teardown clears CHAIN4, shift and packed display state.
Use its EB handler to clear the three V7 protection flags before
CRTC replay. CR11 protects earlier indices separately. Omit the
final dirty count store. The sole production caller rebuilds via
choose_display_mode then host_mark_screen_refresh, which calls
screen_refresh_required before flushing, with no intervening frame.

Replace direct test flag writes with GC5, SR1 and SR4 changes.
Both CPUs fail when simply removing the three resets or omitting
the independent double pixel width reset. A clock bit of zero
cannot trigger a transition from a cleared register. This same
old vs new comparison governs CR9 height (zero means one row,
vga_init presets eight), GC0/1 set/reset, GC3 function, GC5 mode,
and miscellaneous RAM enable. Clear register images, matching
cached CPU state and the odd/even display bit before replay.
Odd/even voting only clears on a transition from two votes to one.
Clearing EGA_CPU wholesale would also erase bound pointers.
Attribute index phase and V7 banking must be clean before init.
The register and mode caches have distinct consumers. The peer
does not implement this standalone archive.

Without the phase check, restoring DAC component 3 leaves two
successive 3C9 reads at their different input sentinels 4D and
B2. Both CPUs stay in phase 3. The production read switch has
no transition there. Reject before teardown. This is the only
check between decoding that byte and exposing the guest ports.

Compat and other production outside the mirror unchanged. Tests +14/-5.
479 paths, 84 different, +2727/-3328 in 803 U0 and 583 U3 give 6055 lines. Effective 797 U0, +2727/-2361 or 5088 lines. Down zero U0 and four lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `eae66a0a5ec45ad1b11e5440df18f9b5b9f133c32ca22238f9e0c18da3babe36`. Existing INIs and snapshots unchanged.
463 necessary, 133 pending, 93 restored, 6 excluded and 202 temporary identities.
Next review checks the BIOS default DAC width and V86 scan lines.

## Round 110: BIOS DAC width

Two identities in two files. The only production calls to
init_vga_dac are the three branches of low_set_mode. The VGA path
has already unlocked the extensions for all three tables. Set
only C1 bit 0 to zero there via do_outb. The original sequence
performs index selection and locking. This drops the entire
nested unlock, save and restore and preserves the ordinary guest
port route. The peer has the same old block and should test this
at its VGA caller with GISP_SVGA excluded. The frozen vga_vide
identity tracks the replacement at XP ega_vide.c line 523.

Use BIOS modes 03h, V7 63h and 13h with extensions enabled and
disabled on entry. Instrumented builds confirm tables 0, 1 and 2.
All six palettes (4608 bytes) match between the prior and smaller
repair on both CPUs, SHA-256
`5dc42f4694cc3b8afc192778c682e341dc8ffbe99631794beff326a5ec2c80e0`.
XP leaves width 8, mask FF and C1 A5 throughout. Both repairs
produce 6, 3F and A4. Thus DAC7 2A is scaled to A8 instead of
displayed as 2A. XP final SR index 6 and extensions disabled
remain unchanged. Check explicit eight-bit reentry. This is
the BIOS regression behind the earlier Win3.1 observation,
not a new desktop run. Directly calling the loader with an
arbitrary unlock state bypasses the production mode transition.

In recalc_text, XP get_screen_height reads the physical display.
Restoring XP alone fails BDA row count on both CPUs. The trapped
mono or color CRTC can differ in both extent and multiplier.
The late CR7 read follows row calculation and uses the fixed
color port. Keep the three indexed reads, index restoration and
existing XP rounding shared with the peer. Check 36 combinations
per CPU with controlled virtual register responses.

Compat and other production outside the mirror unchanged. Tests +9/-4.
479 paths, 83 different, +2715/-3328 in 803 U0 and 583 U3 give 6043 lines. Effective 797 U0, +2715/-2361 or 5076 lines. Down zero U0 and twelve lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `fa90f5431c30c844952d3fb3d4ca3f3a3ac000567a32f8496b8f6f6ca62dc32d`. Existing INIs and snapshots unchanged.
465 necessary, 131 pending, 93 restored, 6 excluded and 202 temporary identities.
Next review checks V7 CPU addressing, display stride, pointers and preserved modes.

## Round 111: VGA scanout

Five sites in three files. Reverse separately on both CPUs.
V7 mode E7 leaves the previous mode selected. Masking at the
caller would discard the no-clear request. The pointer control
misses pixel (8,6) and the pitch control fails when SR4 changes
in V7 modes 66 through 69. Preserve sequential scanout independent
of CPU addresses. Compat receives already scaled coordinates.

The previous stride fixture injected the display bit. Program
mode 13h, SR4 02, GC5 50 and CR13 40 through the actual ports.
At start 49536 the XP stride control gives 160 and 32000 instead
of 80 and 16000. At 49537 the XP wrap control misses the crossing.
The previous two local corrections got those numbers right but
still indexed choose_mode at 40h and 41h, selecting text on both
CPUs. The plane pointer and painter need the same interpretation.

Derive the existing display bit from CPU chain and shift mode at
selection. Leave CPU memory access unchanged. The selected indices
become 0 and 1. Check the first two scan rows and last pixel of
the real 640 by 400 surface on both sides of the wrap. Leaving
256 colors without changing odd/even restores stride 160. The
separate synthetic matrix now supplies CPU chain, not a derived
output. NTVDM64 has the earlier local predicates. Recommend the
same port and graphics selection checks there. One new expression
adjoins the existing sequential pitch fix. Two separate predicates
are restored, a net reduction of one logical decision and two U0.

Compat and other production outside the mirror unchanged. Tests +33/-1.
479 paths, 83 different, +2714/-3326 in 801 U0 and 582 U3 give 6040 lines. Effective 795 U0, +2714/-2359 or 5073 lines. Down two U0 and three lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `1a2d2d73cdf875280ac16c9f3673b0240e2abd0553edf4a9b51666d9b48b160c`. Existing INIs and snapshots unchanged.
468 necessary, 126 pending, 95 restored, 6 excluded and 202 temporary identities.
Next review checks the CGA build boundary and text addressing.

## Round 112: CGA and text

Nine sites in two files. Reversing the undef alone encounters six
BIGWIN exclusions. Restore their exact XP bodies together, as in
NTVDM64. Check all six original line ranges, remove obsolete line
resets and retain the BIGEND rejection (negative compile on both
CPUs). The additional seven tables initialize once for CGA color.
Compat supplies scale 2. Modes 04 and 05 use the standard painter.
The large painters have no runtime selection at that scale.

CRTC start 8 and cursor 7 give a visible cursor at -1,0. Hiding it
repaints the old location at plane offset 28. Negative rows already
hide the cursor, and host scrolling returns false. Other text updates
start at nonnegative rows. At four scan lines per character a mode 3
change needs 80 by 100. Instrumentation on both CPUs shows 80 by 50
after resizeWindow clips. Keep preparation at paint time. Two timer
events did not suffice for this transition, so sample after ten.
The standalone geometry fixture alone did not prove this need.

XP raw addressing alone and the paired XP text copy both fail the
cell comparison including padded rows. XP medium CGA start and step
each fail the incremental comparison. Fixing the generic pointer
would rescale physical offsets in other modes. The peer also uses
the dedicated pair conversion. Keep the trace call arity local.

Compat and other production outside the mirror unchanged. Tests +28.
479 paths, 83 different, +2712/-3326 in 800 U0 and 581 U3 give 6038 lines. Effective 794 U0, +2712/-2359 or 5071 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `316f3558e44cd4a34e189c70027708c2ddb8914cd28b30b9e3573dd6a5928827`. Existing INIs and snapshots unchanged.
476 necessary, 117 pending, 96 restored, 6 excluded and 202 temporary identities.
Next review checks EGA painter bounds and panning.

## Round 113: EGA clipping

Six sites in one file. In modes 0D, 0E and 12 unlock CR11, then
set CR1 to 41, 83 and 95 respectively. The selected update receives
42, 84 and 96 groups while the surface remains 640 pixels wide.
With all six XP sections restored, both edges retain A5 in all
three modes on both CPUs. Current and candidate write zero with
cleared planes. A single timer event can leave the update pending
in all versions. Allow mode selection and call the selected update
as in the other refresh tests. Fixed limits also reject V7 65h.
NTVDM64 retains those limits. Replay the port cases there first.

Separate full refresh probes set CR9 low bits to 15, CR13 to FF
and start to 8000h. The actual painter inputs on both CPUs are
40 by 200, 80 by 200 and 80 by 480 with pitch 510. Only 193 rows
fit the 128 KiB plane. gvi.c computes length using character height
while gfx_updt uses scan doubling. A pitch of zero also occurs at
CR13 zero. The wrap routine may submit zero width or height at
an exact bank boundary. Compat sees rectangles after painting.
A global pitch or width change would alter dirty or wrap decisions.

For nonnegative producer coordinates, clipping to the remaining
DIB and plane first subsumes the three separate origin checks.
Test for empty extents and zero pitch once before dividing. Restore
XP closing braces and map following code to XP 612, 1054, 1288.
Compat and other production outside the mirror unchanged. Tests +27.
479 paths, 83 different, +2703/-3323 in 800 U0 and 581 U3 give 6026 lines. Effective 794 U0, +2703/-2356 or 5059 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `2054feafaeb0cb277d638c4b97c79e613972c18e05bfc1d99d4d5ee5911072a3`. Existing INIs and snapshots unchanged.
482 necessary, 111 pending, 96 restored, 6 excluded and 202 temporary identities.
Next review checks the remaining EGA panning and plane-mask paths.

## Round 114: EGA plane panning

Nine sites in three files. Restore the XP low read, both caller
signatures, header, converter and loops together under the existing
Compat mutex overlay. On both CPUs mode 12h mask 1 pan 1 pixel 2
is 0 instead of 1. Revert each loop separately. Mask 15 pan 1
pixel 0 is 8 instead of 4 for the full loop. The partial loop
reproduces the mask 1 failure. Independently remove the low read
adaptation or zero just the medium or high argument. All three fail
their respective pixel comparisons. NTVDM64 lacks the shared shift.
Recommend checking its AC path with these cases.

The new test programs all 16 masks and eight shifts, computing
16 pixels from plane bits across three groups. Existing tests
cover split, doubling and both bank boundaries. Compat receives
converted indices after edge bits have already been discarded.
Do not change guest plane storage or cache per-screen shift.
Narrow the word lifetime at the two existing assignments. XP
loop structure and one shared algorithm remain. The 3936 bytes
of object .text compare equal before and after for each CPU.

Compat and other production outside the mirror unchanged. Tests +29.
479 paths, 83 different, +2702/-3323 in 799 U0 and 580 U3 give 6025 lines. Effective 793 U0, +2702/-2356 or 5058 lines. Down one U0 and one line.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `3f09aeb0756e7b6c195f6a8f252fa671c58dec69737f21f069086b95062fe778`. Existing INIs and snapshots unchanged.
490 necessary, 102 pending, 97 restored, 6 excluded and 202 temporary identities.
Next review checks packed and planar VGA painter dimensions.

## Round 115: VGA clipping

Seven sites in one file. On both CPUs the XP V7 pair rejects
640 by 480. Forcing the selected update before consuming damage
leaves the final pixel zero instead of 57h. Both current and
candidate paint it. Do the regression after the separate dirty
rectangle test so it does not consume its first update. NTVDM64
should check its original size limits with the same BIOS modes.

Program V7 69h with CR13=96 and start F800h. The selected painter
gets 800 by 600, stride 768 and length 460800. Row 598 takes 4Bh
and row 599 keeps 57h. Only 768 source bytes remain there. The
DIB cannot infer this from damage records. Combine the X, Y and
offset checks with existing clips. For packed VGA a zero BPL
supplies zero width in full updates and caps dirty record end
at zero. No separate test is needed.

Planar 13h, SR4=2, GC5=50h, CR13=40, CR12=142 and origin 49617
select wrap with a 399-line DIB on both CPUs. Observe the final
request at y199 height 200. XP doubles to 398 then clips to one
line. Its local_height becomes zero before the do loop. Keep
whole-pair clipping and express the height limit with min.
The standalone INT_MAX fixture is not evidence of production
plane ranges. Continue checking those limits independently.

Correct five proposal links to their actual section headings.
Compat and other production outside the mirror unchanged. Tests +8.
479 paths, 83 different, +2699/-3323 in 799 U0 and 580 U3 give 6022 lines. Effective 793 U0, +2699/-2356 or 5055 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `44defbe84bf8699712ae9efec4825a2394915d43a90638184a6fce1cb87757a2`. Existing INIs and snapshots unchanged.
494 necessary, 95 pending, 97 restored, 6 excluded and 205 temporary identities.
Next review checks VGA source limits against actual producers.

## Round 116: VGA sources

Three provisional sites in one file. Mode 13h with line compare
zero gives split 1. Both CPUs send 320 by 0 then 320 by 200 to
the packed painter. CR1 zero gives 0 by 200. XP starts its do loop
even with zero height. Keep the empty check and exercise the first
split with real ports. The peer XP loop needs the same review.

For this packed path full updates use a 16-bit origin or pieces
bounded by the 128 KiB display bank, with BPL at most 2048.
Incremental records originate in 128 KiB of video_copy with
four packed bytes per mark. Both searches use the final marked
group as the right limit. Merging earlier rows with later ones
can only move that right edge to an earlier or equal source row.
Clipping the first row to 512 KiB again is redundant. The direct
fixture used an unrepresentable offset and a two-byte request at
the final byte. Keep the real last byte and DIB edge probes and
retain the other painters' independent cases.

With SR4=2, GC5=50h, CR9=40h, start 65535 and pitch 400 the high
planar painter receives 320 by 0, a one-group tail, then wrapped
data including a 399-row request starting at offset 399. At the
80-group DIB width only 327 full rows fit. Zero pitch separately
reaches the same painter with height 400. Keep plane clipping
before the host update, which has no source information.

Compat and other production outside the mirror unchanged. Tests +27/-4.
479 paths, 83 different, +2698/-3323 in 799 U0 and 580 U3 give 6021 lines. Effective 793 U0, +2698/-2356 or 5054 lines. Down one line with U0 unchanged.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `ed7af8e01b2acda460b119129993f118a8dfd443bfb08ea70059998e79f5b60d`. Existing INIs and snapshots unchanged.
497 necessary, 95 pending, 97 restored, 6 excluded and 202 temporary identities.
Next review checks host palette mapping, mode selection and stream IO.

## Round 117: Host graphics

Seven sites in one file. On both CPUs removing the DAC import alone
leaves DAC_data_bits undeclared. Include the existing XP vgaports.h
after egaports.h instead of maintaining a separate declaration.
Return to XP line 46. The peer still declares the variable locally.

Reverse the two palette loops individually and together with the
scale and declaration. All three controls lose the 129 red value.
V7 C1 changes both DAC_data_bits and the input mask. Reading port
3C9 after presentation still returns the raw RGB bytes at both
widths. Pre-scaling storage would break readback. Once the BYTE
cast has discarded the high bits, Compat cannot recover them.
The peer repeats the same conditional for each channel. Prefer
one decision per palette as here.

XP sequential selection alone fails the CPU addressing transition
matrix. XP width alone or both together lose the 640 by 400 mode
66h geometry. Generic character doubling does not apply to V7
packed bytes. The DIB consumer lacks register and mode context.
XP stream restoration fails to link stream_io_update. Its body
in gfx_updt.c is NTVDM-only and consumes a stream BIOS buffer
and count. No producer selects that console state. Adding a dummy
endpoint or enabling NTVDM solely to retain the call is unwarranted.

Compat and other production outside the mirror unchanged. Tests +5.
479 paths, 83 different, +2698/-3323 in 799 U0 and 580 U3 give 6021 lines. Effective 793 U0, +2698/-2356 or 5054 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `62876f18b6431a7f4731a7887aa70ff76e67296a756fe4feb95758b87df9f225`. Existing INIs and snapshots unchanged.
504 necessary, 88 pending, 97 restored, 6 excluded and 202 temporary identities.
Next review checks original C-VID declarations and ANSI configuration.

## Round 118: C-VID declarations

Two frozen identities and one replacement site in three files.
Machine initialization still calls setup_vga_globals. The snapshot
precondition once cited as a reader no longer exists. No current
source or template reads the field or copies its parent wholesale.
Each machine archive has 194 external EGA_CPU relocations. Including
the defining object's BSS references, the only reference to bytes
0 through 3 is the ev_glue store at text relocation D9D. Restoring
the XP field alone passes VGA tests but produces an incompatible
pointer assignment between VGA_GLOBALS and VGAGLOBALSETTINGS.
The paired candidate removes that store, adds no cast or new
state and preserves the ring initialization at XP 766. Check live
bounds and cursor after real execution. Both CPU profiles pass
original, current and paired controls. The peer retains the XP
assignment. Confirm its own readers before changing it.

The original vglfunc.c fails at setter declaration 46. Try the
peer ANSI configuration by restoring the pinned ANSI branches
in base_def.h and insignia.h in isolation. Both CPU objects have
identical code, data and relocations, but diagnostics rise from
39 to 78. The ANSI table specifies typed setters including bytes
and pointers against the generated IHPE externs. Other consumers
including the facade copying C_Video use the non-ANSI declaration.
Widening ANSI to evidfunc raises warnings from 16 to 122, while
ev_glue changes code and raises warnings from 11 to 13. Retain
the two local directives for setter declaration syntax. Existing
getter warnings remain. Do not mask diagnostics or change the
shared rule ABI for this textual reduction.

One new deletion identity is registered alongside the restored
header site. Compat and other production outside the mirror
unchanged. Tests +7. 479 paths, 83 different, +2697/-3323 in 799 U0 and 580 U3 give 6020 lines. Effective 793 U0, +2697/-2356 or 5053 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `8d65e49e22495853d1c3d8d8b49dfee1c0d5a5f1c30f9ee3c15d2878f7b3f5dd`. Existing INIs and snapshots unchanged.
506 necessary, 86 pending, 98 restored, 6 excluded and 202 temporary identities.
Next review checks Scan-1 table contracts and host includes.

## Round 119: Scan-1 input

Three sites in one file. Restore the XP imports together and
one at a time. Both CPU compiles lack nt.h, ntrtl.h and nturtl.h.
The selected mapping already uses windows.h. No empty headers or
new NT SDK dependency. The peer builds with NT-specific headers.

Run the original comparisons on defined table entries under
both profiles. The fingerprints, modifiers, make/break and Pause
versus NumLock checks agree with the current mapper. Compare the
endpoints by the declared table counts. An index equal to the
count cannot designate an entry. The peer uses the same inclusive
rejection. No alternate table or length knowledge belongs in
Compat. The legacy byte entry masks to seven bits. The public path
also receives Win32 window and console scans. base_keyboard_platform_transition
and vm_keyboard_inject_machine_event preserve eight bits, with an
independent extended flag and virtual key. The new checks exercise
that adapter for both unmapped endpoints before a valid Break
press and release. No claim about their physical frequency.

Compat and other production outside the mirror unchanged. Tests +6/-2.
479 paths, 83 different, +2697/-3323 in 799 U0 and 580 U3 give 6020 lines. Effective 793 U0, +2697/-2356 or 5053 lines. No U0 or line reduction.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `5cff3e739d5d9d2c7103aa0fa794665576d953251df1fc634104e0f975c1ca29`. Existing INIs and snapshots unchanged.
509 necessary, 83 pending, 98 restored, 6 excluded and 202 temporary identities.
Next review checks the speaker controller and Win32 sound imports.

## Round 120: PC speaker

Nine sites in one file. Compare on both CPUs. The whole original
source lacks nt.h. Reversing just the local undef imports a WinMM
PlaySoundA declaration incompatible with the XP one-argument
function. WIN32_LEAN_AND_MEAN selects the SDK subset still
providing MessageBeep and the controller types. The fixture
includes windows.h before the source so both translation units
use the same explicit CMake setting. No replacement declaration
or renamed call. Both profiles have identical disassembly,
contents and relocations in isolation. Check exactly three
compile commands including the fixture. Leave SB WinMM users alone.

The two XP session blocks fail separately at NtCurrentPeb.
InitSound has no production caller. Its compiled definition still
requires valid types, and deleting that entire XP function would
increase raw divergence. The production timer calls
host_timer2_waveform and the heartbeat calls PlayContinuousTone.
XP LazyBeep requires IO_STATUS_BLOCK and BEEP_SET_PARAMETERS,
an NT session test and native device handle. The standalone
worker consumes a nonblocking frequency and duration request.
The INFINITE start must return to process the gate-off request.
Check both requests at the PPI boundary. The NT peer has the
session and device path, so no cross-port change is appropriate.

Compat and other production outside the mirror unchanged.
Build +3, tests +2. 479 paths, 83 different, +2696/-3323 in 798 U0 and 580 U3 give 6019 lines. Effective 792 U0, +2696/-2356 or 5052 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `012321ffa316e6b53dc754f0060049033c0de2331c579bdcc3607408841d86f1`. Existing INIs and snapshots unchanged.
517 necessary, 74 pending, 99 restored, 6 excluded and 202 temporary identities.
Next review checks all sound mode reporting sites together.

## Round 121: Sound mode reporting

Nine frozen sites in four files including the formerly excluded
definitions in nt_sbmid.c. Restoring the switch together with
the declarations, storage and routine resolves the earlier
missing-symbol control. The peer agrees on the report definitions
and eight calls. XP tests a function designator in DisplaySbMode.
The actual debugger check happens in DbgOut. Ordinary execution
updates only the mode filter, and an attached debugger can now
receive mode diagnostics. Repeated reports of one mode are suppressed.
No guest or archive state added.

On SPC386 and SPC486 both baseline and candidate pass sb-commands,
sb-dma and sb-archive. Check the mixer, MPU, AdLib and high speed
DSP port transitions. Restoring the four XP start calls as well
fails linking StartDspDmaThread on both. Its XP worker waits on
events, while the live path captures DMA and arms completion on
the executor. A thread-named wrapper or fabricated BOOL would not
supply the worker contract. Retain StartDspTransfer at the same
four sites as NTVDM64. The two independent parser fixtures link
without nt_sb.c, so supply test sinks to count changes and reject
unexpected reports during direct parser input respectively.

Compat and other non-mirror production unchanged. Tests +15.
479 paths, 83 different, +2696/-3314 in 793 U0 and 576 U3 give 6010 lines. Effective 787 U0, +2696/-2347 or 5043 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `e48ec3a48ff04a9c1480b0666c1eda381202aa30eb30c19bcb12aac0705d684a`. Existing INIs and snapshots unchanged.
521 necessary, 65 pending, 104 restored, 6 excluded and 202 temporary identities.
Next review checks port ownership and teardown against XP DeInstallIoHook.

## Round 122: Sound port release

Five frozen sites across two files. Production softpc_machine_destroy
and the platform reboot callback both consume the result. The XP
block alone cannot link SbCloseDevices. The full XP implementation
needs the NT VDM control, device activity flag and dynamic WinMM
lifetime. The peer still uses that host contract. Its DeInstallIoHook
is also present here. The exact ten mandatory ports are 224-226,
228-22A, 22C, 22E and 388-389 hex, and MpuBasePort is set only
after acquiring the optional pair. Test both directions on foreign
330 ownership after release. Reuse the XP macro and function with
no new Compat port machinery.

CleanUpWave sets bExitDMAThread then ResetDSP calls StopDspTransfer
and saves DspCloseOutput's result. Compat can destroy the stream
and still return a prior notification or clear failure. Calling
close again on a null stream returns success. Both isolated CPUs
showed two calls and destroy=0 on first-call-only failure before,
one call and IO_ERROR (2) afterwards. With persistent failure,
keep RAM for retry, still release MIDI and ports, then allow
detached close and fresh device attachment. Both profiles pass
commands, DMA and archive. Count close calls in the existing test.
The frozen local declarations disappear. Restoring the XP call
splits site 11 around it and the first-error result is taken before
clearing attachment. Net U0 +1, U3 unchanged, ten fewer lines.

Compat and other non-mirror production unchanged. Tests +6.
479 paths, 83 different, +2687/-3313 in 794 U0 and 576 U3 give 6000 lines. Effective 788 U0, +2687/-2346 or 5033 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `5aeada5173e115b12f8553786d131ec19085392c0f1855f426a809d5feb987f9`. Existing INIs and snapshots unchanged.
525 necessary, 60 pending, 105 restored, 6 excluded and 202 temporary identities.
Next review checks XP port initialization and optional MIDI ownership.

## Round 123: Sound address initialization

Four sites in nt_sb.c. The XP body stops at VDMForWOW on
both profiles. The peer has NT port hooks and a WinMM loader.
Standalone ios.c has void connection semantics and overwrites
the owner, so XP ConnectPorts cannot roll back a collision.
The preflight runs before any registration, and a repeated
attach reports existing health without resetting the mixer.

The XP address helper supplies the correct base, IRQ and DMA
channel for PrepareWaveInitialization. Its provisional MPU
address makes ResetMixer call MidiApplyMixer before open,
reproduced on both CPUs. The actual Compat gain call returns
INVALID_STATE without an output. Clear the optional address
before reset and only publish it after open. Restoring a
nonzero address for an occupied pair would also let the XP
disconnect macro clear someone else's ports. DspEndTransfer
has cleared transfer size at reset, so query DspGetStatus
instead of servicing an empty queue. Record attachment once,
including on hard open failure so teardown can release ports.
Return the existing status. Missing backend remains optional.

Previous and paired versions pass commands, DMA and archive
on SPC386 and SPC486. Check gain only on open MIDI, failed
open and repeat, teardown after failure, occupied MPU, each
mandatory collision, unavailable output and normal attachment.
Compat and other non-mirror production unchanged. Tests +11/-1.
479 paths, 83 different, +2685/-3305 in 793 U0 and 577 U3 give 5990 lines. Effective 787 U0, +2685/-2338 or 5023 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `510dd2b88e65047ec471f02109ef0d72f35e882e5712799855404181bbdbd2ad`. Existing INIs and snapshots unchanged.
529 necessary, 56 pending, 105 restored, 6 excluded and 202 temporary identities.
Next review checks MIDI status dispatch, SysEx and message completion.

## Round 124: MIDI status dispatch

Seven sites in nt_sbmid.c. VsbByteOut passes UART bytes to
BufferMidi and propagates non-optional failures. The peer
uses the XP CMDHDR and chunk path. Compat accepts raw complete
messages, so adding a ring and stripping the header again
would duplicate storage and change timing. In particular a
running-status command needs one synthesized status byte before
the incoming data. Keep XP length selection and the original
diagnostics at their status labels.

SPC386 and SPC486 each ran ten prefixes crossed with all
65,536 byte pairs followed by 01 02 F7. Emitted bytes and
lengths, send count, cursor, remaining length, running status
and remembered length give f8585cb00e98b945 before and after.
XP 128-byte length accounting instead leaves the short SysEx
incomplete when F7 arrives. XP default submission also sends
reserved F4/F5 and orphan F7. Verify interruption of a pending
note with each F4 through F7, only F6 emits one byte. The
fixture checks all channel statuses and propagation of rejected
writes with retry. Review the outer status gate separately.

Restored anchors split surrounding U0 hunks. U0 rises by two,
U3 drops one and the difference falls by 24 lines.
Compat and other non-mirror production unchanged. Tests +6.
479 paths, 83 different, +2680/-3286 in 795 U0 and 576 U3 give 5966 lines. Effective 789 U0, +2680/-2319 or 4999 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `bbe8c90526773ec76e65b0c748561423c6de337027a26ffb134775ee73c3a095`. Existing INIs and snapshots unchanged.
535 necessary, 49 pending, 106 restored, 6 excluded and 202 temporary identities.
Next review checks the outer MIDI gate and interrupted SysEx state.

## Round 125: MIDI SysEx state

Ten sites in nt_sbmid.c. VsbByteOut accepts one byte at a time.
An F0 buffer of 4095 bytes can accept F7. A full active F0 cannot.
A complete 4096-byte frame waiting on output has already cleared F0.
Use the natural cursor limit and drop the separate flag. An incoming
channel status already resets both counts and replaces the status.
Restore the XP outer command boundary. Without interruption handling
the next note is incorrect. With only the flag clear deleted, an
interrupted oversize frame suppresses the next valid SysEx.

The XP realtime branch corrupts partial note delivery on both CPUs.
A stop can interrupt Compat submission with INVALID_STATE even after
the guest has emitted a realtime byte. The executor resumes pending
delivery after restoring held notes. Keep the byte independent of the
incomplete message. The peer ring and XP header limit cannot provide
the standalone complete 4096-byte payload. On both CPUs the P124 sweep
again gives f8585cb00e98b945. Check each channel status at both an
unfinished prefix and the completed running-status boundary. Restore
maximum and overflowing partial SysEx and distinguish their results.

Both existing images have empty cursors, no overflow, status 8D or
9E and derived length 3. Remove the flag and length offline, adjust
the section length and SCPO to SCPP. Two images by two CPU profiles
by two formats gave eight byte-exact codec round trips. This checks
encoding, not a guest desktop boot. No runtime compatibility branch.
The parser countdown remains a separate reduction candidate.

Compat +2/-4, machine +1/-1, tests +34/-8.
479 paths, 83 different, +2665/-3274 in 794 U0 and 577 U3 give 5939 lines. Effective 788 U0, +2665/-2307 or 4972 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `f962f33524975c5397df2780f63d31c37f7c7668c04dc2ca55e938e97082a31f`. INIs unchanged. Migrated snapshot hashes
`21b3f2e6cd9caba20668302397e7a3ca50713575a5a0b97e0207632e71c3203b`
and `08c9a7f902dff495c3c81d0f7f23a7035b637a88348982369d795717aed8e720`.
542 necessary, 42 pending, 106 restored, 6 excluded and 202 temporary identities.
Next review checks the remaining MIDI countdown and DSP archive dependencies.

## Round 126: Sound snapshot counts

Five sites in two files. XP and the peer do not supply the
standalone paused executor archive. The MIDI cursor with its
status byte distinguishes a partial command, a completed blocked
message and an idle running status. F0 is delimited by F7 and
has no short-message countdown. Decode the length from the first
byte when present, otherwise the channel running status. Starting
at zero remaining bytes regardless of cursor fails on both CPUs.
Check F1 through F3 prefixes plus channel, running, SysEx and
cancellation cases. Retain cursor and command consistency before
copying because they drive subsequent byte placement and output.

QueryDMA copies starting address and count together. Every update
moves the address forward or backward by the consumed count modulo
65536. DmaDelta is its own inverse on this ring. Two samples
give 4095 minus 2048 = 2047 and 1375 minus 1376 = 65535.
In the sub-400h path, interrupt a sequence after two position
queries and perturb the live state. Starting count alone fails
the final 0F50 check. Reconstructing with direction passes both
wraps in single and auto modes on each CPU. Large blocks recompute
from absolute progress and reset PreviousWaveOutPos on rearm.
Inserting a rearm in that uninterrupted 100-query test breaks
its assumption on both baseline and candidate. Preserve that
separate test and exercise mid-query restore on incremental counts.

Both real snapshots had zero cursor and zero remaining MIDI bytes.
The offline conversion removes four bytes there and two from DMA.
Eight old/new codec round trips across both profiles and images
were byte exact. No guest desktop boot inferred.
Compat +2/-4, machine +1/-1, tests +24/-4.
479 paths, 83 different, +2659/-3273 in 795 U0 and 577 U3 give 5932 lines. Effective 789 U0, +2659/-2306 or 4965 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `0a425caff647d73e582cd93d2d8b4afb55e85ac5450eaa66339c3af3cf696f23`. Existing INIs unchanged. Migrated image hashes
`6323dbfca5e0ef02279b5fa52895ab35379bbec0a15a012099c898b6d3e57c38`
and `b901075706f3284da1f70009d37cd8ab97455c051d018677e9fbf385493513ec`.
545 necessary, 39 pending, 106 restored, 6 excluded and 202 temporary identities.
Next review checks DSP rate ownership, transfer preparation and XP wave format.

## Round 127: DSP rate ownership

Nine frozen sites in nt_sbdsp.c. XP initializes and resets
WaveFormat.wf.nSamplesPerSec. Use that storage directly, with
the existing archive field. The requested time constant can
change before a transfer ends. Capture after D3 shows the
pending D3 alongside the active 11025. Keep the XP FFFF
sentinel when no new request exists. A failed ordinary rate
change retains the old stream and status. Full reset clears
the XP format even on teardown failure, which stops execution.
Detached retry closes the stream regardless of the rate field.

On both CPUs the original SetWaveFormat path enters
TestWaveFormat via the unbound OpenProc and fails. The Lib
output owner handles actual device negotiation. The peer also
has an executor rate variable, but its separate WinMM path
writes WaveFormat. Verify that ownership before sharing this
change. Group scheduling and preparation before first use.
The scheduling callback references its scheduler, so its
prototype is still needed. Moving the XP process function
and hook definitions would instead disturb unrelated XP text.

Both CPUs pass commands, DMA and archive before and after.
The initial fixture experiment changed the rate just before
a repeated same-rate request and broke that test on both.
Observe the existing rate-change request instead. At the
real auto-init EOI, updating before capture changes 11025 to
22050. Removing preparation fails the new check on both
CPUs. The paired version covers both transfer directions. The wire format stays SCPQ.

Compat and other non-mirror production unchanged. Tests +8.
479 paths, 83 different, +2655/-3272 in 796 U0 and 577 U3 give 5927 lines. Effective 790 U0, +2655/-2305 or 4960 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `eeb028d7d9219526578213b926e4842c4cc534a98ae669b7fc14c7458fdb5c9a`. Existing INIs and snapshots unchanged.
550 necessary, 34 pending, 106 restored, 6 excluded and 202 temporary identities.
Next review checks guest DMA pause and residual return statements.

## Round 128: Paused DMA reads

Three sites in nt_sbdsp.c. Whole-corpus check of replaced
terminal return statements found two equivalent void endings
in the speaker and block processor. Both restored, with
identical objdump -drs sections, instructions and relocations
in each CPU profile. Remaining MIDI sites return lib_status.

On both CPUs the original conditional in PauseDMA is reachable
during single-cycle playback. An isolated probe stopped at an
unset GetPositionProc, loaded only by LoadWinmm. The unmodified
call also fails in both profiles. Its result only controls Sleep(0)
for the former WaveOut worker. A Compat wrapper would need to
invent a handle, wave origin and burst threshold without such a
worker. Guest DMA position instead follows at_dma.c and the
controller flip-flop. Suppressing queries while paused failed
the first-byte check on both CPUs. Exercise paused and running
address and count reads in both directions on channels 1 and 3.
The peer retains separate WaveOut support.

Compat and other non-mirror production unchanged. Tests +7/-1.
479 paths, 83 different, +2655/-3270 in 796 U0 and 577 U3 give 5925 lines. Effective 790 U0, +2655/-2303 or 4958 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `be9b8f261ce73327ffac08ba74f9cfada9c9754116fd2d43725fc2c966205daa`. Existing INIs and snapshots unchanged.
551 necessary, 33 pending, 106 restored, 6 excluded and 202 temporary identities.
Next review checks DSP completion timing and the pre-deadline progress query.

## Round 129: Final auto deadline

One site in nt_sbdsp.c. XP DspThreadEntry uses a one eighth
extension for short auto blocks and subtracts a burst above
1800h. The executor schedules remaining frames with the same
rounding. At 11025 Hz a 512-byte final auto block has delay
53 ms, versus 47 ms for single. Issue STOP_AUTO and complete
the preceding block by real PIC acknowledgement. ExitAutoMode
removes the hook after scheduling and leaves None. Treating
only Auto as auto on restore loses the 53 ms event on both
CPUs. Check it before and after rearm.

The unused progress payload suggested dropping the status
read. Lib enqueue checks failure under lock then releases the
lock and wakes the platform worker. The worker can fail after
acceptance. In an isolated Lib stream fixture, enqueue succeeded,
the blocked native worker resumed with IO_ERROR and the real
progress API returned IO_ERROR too. Compat wake only requests
executor service. Once an event is armed the service skips
the stream until completion. Removing the status read leaves
the DSP reporting OK and schedules a deadline in that window.
Both profiles fail the error check. Verify all 1025 frames
were accepted before the injected failure and no event was
armed. The peer checks progress and additionally tracks a
native epoch. No epoch copy is needed here.

Compat and all other production unchanged. Tests +30/-10.
479 paths, 83 different, +2655/-3270 in 796 U0 and 577 U3 give 5925 lines. Effective 790 U0, +2655/-2303 or 4958 lines.
The package supervisor returned User interrupt on the first run
(14 of 15). The full integration repeat used the same binaries.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `252d14489a70d03e6f49576ef11ad693a857188f2c93f0e5c38b9816ed28f3ad`. Existing INIs and snapshots unchanged.
552 necessary, 32 pending, 106 restored, 6 excluded and 202 temporary identities.
Next review checks duplicate DSP and delayed interrupt event handles.

## Round 130: Queue ownership

Two sites in nt_sbdsp.c. XP WaveOut and the peer have no
standalone archive contract. Machine service can observe guest
state before stopping the heartbeat. DspScheduleCompletion adds
one quick callback with argument zero. host_DelayHwInterrupt
queues one release per line. Both are already in the captured
event stream. Reject duplicate owners, invalid arguments, tick
entries and invalid handles before changing live state. Recover
the delay mask and handles from those same records. After the
old devices stop and the saved queue is installed, cancel its
completion once. Playback rearms from samples actually consumed.

Old and candidate both passed sb-archive, sb-commands and sb-dma
on SPC386 and SPC486. Keeping the stale completion left an extra
event before resume. Skipping IRQ reconstruction lost the pending
line. Both negative controls failed on both profiles. Corrupt a
real delay parameter to 16 and verify rejection preserves old
output. Inspect the actual quick queue across reset and restore.

Each real image held one quick and two tick entries. No sound
events were outstanding and all removed fields matched the queue.
Eight old/new codec checks across both images and profiles were
byte exact. Active cases use the device tests. No desktop boot
inferred. Compat +28/-57, machine +1/-1, tests +29/-20.
479 paths, 83 different, +2651/-3270 in 796 U0 and 577 U3 give 5921 lines. Effective 790 U0, +2651/-2303 or 4954 lines.
The first Types check identified a direct scalar spelling in eoi.c.
Use lib_u32 there and rerun the complete delivery.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `e84b2b3c8667f0614aad081faca777cbb79a1c4d7c1d1f8470a9fd800d7aa9bf`. Existing INIs unchanged. Migrated image hashes
`1c3462a21c7edacc837d8b161bab756fa10457a980e1f6e8658399a9279dfec1`
and `5fd6c6fcbbaf9bbc7ec776512cc0431b2d12c16c5ffee549b7ad7400122b70cb`.
552 necessary, 32 pending, 106 restored, 6 excluded and 202 temporary identities.
Next review checks active output ownership and DSP scalar consumers.

## Round 131: DSP activity

Four sites in nt_sbdsp.c. XP and the peer retain bDspActive
at runtime. XP worker start clears a stale stop only at first
activation. Preserve that distinction across a save. Successful
StartDspTransfer prepares a positive rate before setting active.
A full reset clears both, a high-speed exit keeps both, and a
rate change is synchronous. The EOI callback requires an already
registered auto stream. Close and reopen failures are rejected
by SbGetStatus before capture. Teardown does not resume a guest.

Mask DMA, start high speed, issue the reset pulse, read AA and
request STOP_AUTO with no current block. After restore, starting
auto must still see the stop. Using transfer length drops it on
both CPUs. Current and rate-derived versions pass sb-commands,
sb-dma and sb-archive on both. Preserve the rate independently
of the next time constant. Capture played frames into the archive
with the same lib_u32 contract as the parked cursor. Initialize
both live cursors from the consumed prefix together.

The pending low command byte precedes the second write and can
differ from the installed size. TableMunger retains both phase
and first result across commands. P46 and parser archive tests
cover reset, reads and partial writes. Guest RAM can be changed
after submission. P37 and P38 distinguish the frozen block,
queued and played prefixes, retry bound and status. P126 covers
directional virtual progress. The next virtual increment depends
on the previous query count, and slows to two near the end.
SetDMAStatus merges the latched status with terminal and request
bits. EOI, pause, speaker and high-speed state change independently
of block size. P129 and P130 cover rearm and event ownership.

Both existing images matched the rate invariant. Eight codec
round trips were byte exact. No desktop boot inferred.
Compat +1/-2, machine +1/-1, tests +15/-4.
479 paths, 83 different, +2646/-3270 in 796 U0 and 577 U3 give 5916 lines. Effective 790 U0, +2646/-2303 or 4949 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `086c294fadbad3a87d3dab61ff66ac68f7d85e3360f0623bc6d2566ebfcd668a`. Existing INIs unchanged. Migrated image hashes
`8dd97d89fac722d8042e7e4c6ec72e26b33ba25e22265f1b1883105c2292b206` and `67b2206ceab1ea6bf617f49d32a9e6256b4068a8a143bf9cedc19042393f46da`.
555 necessary, 29 pending, 106 restored, 6 excluded and 202 temporary identities.
Next review checks SB attachment, MPU ownership and snapshot identity.

## Round 132: Sound attachment

One site in nt_sb.c. Cold start and restore both require
softpc_machine_reset and softpc_platform_executor_ready.
host_reset calls SbInitialize and latches failure. Reboot
terminates SB before queue replacement, then calls host_reset
in the same BIOS operation. The two early returns in reset
precede detach. The executor cannot capture a detached card
in a successful guest run. XP and the peer do not implement
this standalone checkpoint. The FM unit fixture works without
a machine and needs only the FM registers.

An occupied port or unsupported MIDI output can leave MPU absent.
Compare both directions before stopping the old stream. With that
check removed, capture after writing passthrough to 331h, attach
with unsupported output and restore. The call succeeds but a read
of 330h returns FF instead of FE on both CPUs. Omitting the input
latch also loses FE with the same device. Omitting mode loses the
pending note 90 3C 64. The unsigned mode has only 0 and 1.
A single upper bound preserves rejection of unknown dispatch
states. Keep this format check distinct from port availability.

Old and candidate pass commands, archive and DMA on both CPUs.
Both real images had attached 1, present 1, UART 1 and FF input.
Eight old and new codec round trips were byte exact on the two
profiles. No desktop boot inferred. Compat +1/-2, machine +1/-1,
tests +13/-3.
479 paths, 83 different, +2643/-3270 in 796 U0 and 577 U3 give 5913 lines. Effective 790 U0, +2643/-2303 or 4946 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `84892c48fee09eaaf4d9a9993e4971796a0cb68652124028dd9b075ffedcf77a`. Existing INIs unchanged. Migrated image hashes
`786506ef41ad06bbec95adf4ebf41dec3a33fa30cd97b1199d8d4f2dfd8e8a77`
and `94109e7e5917cf941992224f2a11a884d51acf6b6a174af006a8de4625a66b7f`.
555 necessary, 29 pending, 106 restored, 6 excluded and 202 temporary identities.
Next review checks MPU dispatch, executor service and reset ownership.

## Round 133: MIDI dispatch

Seven sites in nt_sb.c. XP read/write activation fails to
link InitDevices on both CPUs. Restoring its implementation
would require NT CLI control, FindWaveDevice, a second WinMM
MIDI owner and FM activation. A no-op provider or permanent
active bit would create a dead path. The peer has those NT
contracts. SoftPC decides optional port admission at reset.

The XP data guard drops the first note. Restoring UART open,
data and reset together reaches an unbound MidiOpenProc in the
isolated probe, stopped before the call. XP close alone leaves
a partial note which completes after re-entering UART. Restoring
XP ResetAll leaves a prior I/O failure on reattach. Independently
omitting reply or mode reset breaks status or emits intelligent
mode data. Preserve both. Lib reset stops notes without retiring
the port. Keep status handling for oversized SysEx, host errors
and cancellation.

BufferMidi sends complete messages immediately. Compat retries
backpressure synchronously. A terminal failure prevents service
and an exit skips it in softpc_platform_executor_event. Loading
a pending message sets MidiRunning false until SbSetRunning.
Injecting exit outside CPU simulation failed on old and candidate
because lifecycle checks simulation depth. Exercise the parser
directly with an interrupted final byte instead. Save and restore,
service paused, resume and service again. Both profiles send
32 controller resets and exactly one note. Removing the resume
send loses that note. Remove only the per-wake retry and keep
DSP fault precedence. No snapshot format or Compat change.

Tests +26/-0. Other non-mirror production unchanged.
479 paths, 83 different, +2641/-3270 in 796 U0 and 577 U3 give 5911 lines. Effective 790 U0, +2641/-2303 or 4944 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `267e0191596d03a8790ef27c5ebfa9b5edb75ca64c970704606d1c48edb3f0cb`. Existing INIs and snapshots unchanged.
562 necessary, 22 pending, 106 restored, 6 excluded and 202 temporary identities.
Next review checks the missing DSP opcode name and contiguous framing range.

## Round 134: DSP command range

Two sites in two files. T100 R0449 correctly rejected deleting
the 36h case alone. That experiment and the original XP command
switch both expose a subsequent GET_VERSION as a command on
SPC386 and SPC486. XP debug cases in DspWrite inspect parser
state rather than the incoming command. Recognition belongs
at command admission. The closed interval starts at 34h and
ends at 38h. Only the high endpoint consumes one byte, so a
single test with the XP names removes both the added constant
and the duplicated case list. No Compat mapping or literal.

Old and candidate pass the real command port tests including all
256 subsequent values for each command, DMA, IRQ, parser reset
and snapshot replay. 33h and 39h must still allow GET_VERSION.
Extending the high endpoint to 39h fails on both profiles.
The peer has the same five explicit cases and could adopt this
paired change after checking its header users.
Compat and other non-mirror production unchanged. Tests +3/-0.
479 paths, 83 different, +2633/-3270 in 795 U0 and 576 U3 give 5903 lines. Effective 789 U0, +2633/-2303 or 4936 lines.
The first integration pass had two package failures (13/15).
Stage 17 stopped at the debug help prompt. Compact stage 16
reported ?pause as unknown. The first script sends ? for help.
The compact prefix remains unexplained. Repeated all integrations
with unchanged binaries and conditions.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `2a1c3bed453fab12a3f861bcf4dc19e1255ecadefddce33bb2f54c30e6ab8228`. Existing INIs and snapshots unchanged.
562 necessary, 21 pending, 107 restored, 6 excluded and 202 temporary identities.
Next review checks per-note release and MIDI replay ordering.

## Round 135: MIDI key release

Nine frozen sites in nt_sbmid.c. XP and the peer use native
headers and have no saved pedal replay for the standalone executor.
The port sends complete messages, and only successful writes change
the note table. One key release cannot change the ownership of any
other key. Recheck only that key. A controller transition already
visits the channel, so check each note there without another pass.
Share the stack message across replay call sites. The heartbeat entry
supplies boolean running values. Stop admission during reset
and only enable after a successful replay.

For each CPU, compare 8192 sequences of 16 messages over all
channels with seeded note on/off, sustain, sostenuto, sound off,
reset, all notes off and mode changes. Captured notes, pedals,
message counts and bytes match across old and candidate. Each
51451026-byte stream hashes to
`5c8d0191de9013d5ef99b3315c7ae5dcba60f6c8d36c9093a6a7daac6d0465a1`.
Skipping the individual release replays key zero on channel 15.
Skipping controller pruning keeps a released sostenuto key.
Reversing pedal order changes bytes and omitting replay loses
held notes. Existing tests include failure during replay and retry.

Restoring XP InitializeMidi fails on both CPUs at both assignments
to the fixed buffer. Switching back to pointers also needs the
CMDHDR ring, WinMM table and cleanup. XP CloseMidiDevice is on
that failed initialization path. Compare a typed forwarding
function calling the current Compat open from the real attachment
site. Both CPUs pass commands and archive. Raw unfiltered file
comparisons of nt_sb.c, nt_sbmid.c and nt_sb.h give 57 U0 and
1064 lines for the candidate. The forwarding version with corrected
purpose gives 60 and 1050, and the compact version 60 and 1064.
The apparent saving comes from reviving the prologue. Reject this
extra forwarding layer. These experiments are separate from the
official projection below.

The one fewer U0 hunk reflects alignment within XP initialization.
No complete historical point was restored in this round.
Compat and other non-mirror production unchanged. Tests +7/-0.
479 paths, 83 different, +2621/-3271 in 794 U0 and 576 U3 give 5892 lines. Effective 788 U0, +2621/-2304 or 4925 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `c1cfc640eea5b88dba817face237b12212119af3563d156c1f04fe16c0d99e74`. Existing INIs and snapshots unchanged.
571 necessary, 12 pending, 107 restored, 6 excluded and 202 temporary identities.
Next review checks parser return contracts, cancellation and message submission.

## Round 136: Private MIDI output

Ten frozen sites in three files. XP and the peer use a header
ring, native callbacks and a distinct WinMM output lifetime.
P125 and P135 cover allocation, parser cursor, replay and native
activation. P133 proves a saved complete message requires a drain
on resume. Make the sender private with the XP declaration shape.
Reusing that declaration splits one U0 hunk. Eliminate the extra
Compat prototype and the second host call. Preserve the result
of a failed transition. Paused service cannot reach the sender.
BufferMidi still guards the port itself. machine/debug.c can
dispatch an output byte while execution is parked.

Exercise repeated activation, pending messages and paused instances
through the public transition. Dropping resume submission loses
the interrupted final note in the device test. Omitting realtime
or note tracking breaks emitted messages. A realtime system reset
after a held note and both pedals must leave only 32 controller
resets at resume. Removing the clear fails on both profiles.
The parser test forces blocked SysEx. Compat normally retries
capacity synchronously. The equivalent pending prefix can survive
an exit cancellation, so retain retry before accepting more bytes.
XP VOID also loses the distinction between an oversize report and
a terminal host write error. Old and new MIDI, command and archive
tests pass on both CPU profiles.
Compat +0/-1. Other non-mirror production unchanged. Tests +14/-8.
479 paths, 83 different, +2619/-3268 in 795 U0 and 576 U3 give 5887 lines. Effective 789 U0, +2619/-2301 or 4920 lines.
First integration pass 14/15. Compact stage 16 reported an
unknown joined command startpause. The cause is unresolved.
Repeat all integrations with identical binaries and conditions.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `eec05c4973884d263c1d02ef04c364db15ac63455739c82ddd447699eacdb809`. Existing INIs and snapshots unchanged.
578 necessary, 5 pending, 107 restored, 6 excluded and 202 temporary identities.
Next review checks PIT action identities, mode-derived trigger and waveform fields.

## Round 137: PIT trigger

One frozen site in timer.c. XP and the peer lack this machine
archive. Control writes normalize 6 and 7 before setTriggerCond
selects edge for 1 and 5 and level otherwise. Select the counter
as the original decoder does. The next public access selects its
own counter. No extra cursor state is required. host_timer2_waveform
uses the two clock counts for FreqT2. latchStatusValue still reads
the starting level. Test silent output with low zero and high -1.
The null action pair already encodes zero. WtComplete and gate
enable consume different functions. Accepting a wait-only ID as
a gate breaks checkpoint on both CPUs.

Save halfway through a two-byte write for all eight mode codes,
switch to the opposite trigger, restore and finish the write.
Omitting trigger reconstruction changes the resulting initial count
on both profiles. Old and new PIT, checkpoint and sound tests pass.
Both codecs round-trip both files on both CPUs. Remove 24 bytes
per image. SCPU snapshot SHA-256 in repository and Win95 order
`2bd81cb871d7b80c1c5bd12d910a422ca22306f57624f79da778bfb28be27987`
and `578253ea0c7a8c6a91c865c57d1abe783bb86ad82fca025bcaafb6141b836b8f`.
Compat +3/-4. Machine +1/-1. Tests +28/-4.
479 paths, 83 different, +2610/-3268 in 795 U0 and 576 U3 give 5878 lines. Effective 789 U0, +2610/-2301 or 4911 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `d0121d1eeb1c886c2b1b2f2022e5849b55a8d67990353deb87260a27091cce11`. Existing INIs unchanged.
578 necessary, 5 pending, 107 restored, 6 excluded and 202 temporary identities.
Next review checks prior write state and gate continuation.

## Round 138: BIOS CHS

Owner-approved capability in diskbios.c, three supplemental sites relative
to fbb002f5. The XP blob 05e7caacf50b37a28fda01affebef3708b2b7865
already has a separate AH=15h split correction in SoftPC. Keep that fix.
The physical controller and the INT 41h table use 16 heads and 63 sectors.
Compat receives linear offsets and cannot recover bits lost inside INT 13h.
No transfer path, ROM resource, configuration or archive changes.

In getdpb, 1025 cylinders include one diagnostic cylinder. Each step
stores floor((cyls - 1) / 2) + 1 and doubles the heads. Stop before
overflowing the byte read from a guest-owned table. The original request
mask aliases head 128 to zero. The original maximum mask rejects head
127 and miscalculates cylinder stride. The prior implementation fails
the sector-count assertion and each mask restored separately fails seek
on both SPC386 and SPC486. The preprocessed maxhead line remains 1764.
Permanent tests cover the old split, both sides of the translation
threshold, 1 and 2 GiB, reported limits and valid/invalid heads.

On each CPU, a disposable 2 GiB image with guest tables for 504, 512,
1024 and 2048 MiB passed two-sector reads across cylinder boundaries.
At 2 GiB AH=08h returns 520 usable cylinders, 128 heads and 63 sectors,
giving 4193280 sectors. BIOS 519/127/63 and physical 4159/15/63 both
select offset 2146958848. Read a seeded sector, write via BIOS, read
through controller ports, write through ports and read via BIOS.
The first controller attempt omitted high-head enable and failed as XP
specifies. Set bit 3 at 3F6h in the probe. Both directions pass with
adjacent sectors intact. This qualifies traditional BIOS access only.
No automatic repartitioning, WinME driver takeover or fresh-process
snapshot recovery was tested.

Source +8/-2 including one line directive. Effective +7/-2. Tests +23/-5.
No other production source edits. Frozen identities unchanged.
479 paths, 83 different, +2617/-3270 in 798 U0 and 579 U3 give 5887 lines. Effective 792 U0, +2617/-2303 or 4920 lines.
Cached build/repeat, stale timestamp rejection, 184 units and 17 checks
passed. Cleanup selftest required link permission on rerun. Both EXEs match
SHA-256 `3437fba4ab0ff9d6cb327e9b34d0b48a48005b41c2583db1e54e5721d9e2b27c`. Existing INIs and snapshots unchanged.
578 necessary, 5 pending, 107 restored, 6 excluded and 202 temporary identities.
Supplemental conditions total thirteen restored and four necessary.
Next review checks prior write state and gate continuation.

## Round 139: PIT continuation

One frozen timer.c site. XP has six assignments to statePriorWt
but no read. WtComplete dispatches the saved action instead.
Only startCounting consumes stateOnGate without first setting it.
CounterBufferLoaded reaches that action on low gate for EDGE only.
LEVEL waits in WtComplete until the gate rises. Counting1 can also
select startCounting for a retrigger. Restore the target only for
that action. Other actions set their own target or bypass runCount.

The first experiment lowered the gate while Counting1 ignored
the falling edge. Program the other mode before lowering it.
Save mode 1 or 5 with gate low, raise it, then load the opposite
mode and restore. Removing target reconstruction now resumes
the wrong state on both CPUs. Old and new PIT, sound and checkpoint
tests pass on both. The peer has no matching standalone archive.

Keep phase and write bytes for split programming, count and status
latches for subsequent reads, trigger input, terminal and frozen
count for resumeCounting, pending reload and tick adjustment for
runCount. updateCounter, interpolation and rollback use lastTicks,
microtick, timeFrig, saveCount and both guess counters. Scale age
against the channel clock at restore. Fold both single-use time
helpers into their callers. Retain subsecond borrowing, 64-bit
difference and the clamp for host time reversal. XP setLastWrap
instead converts ticks with rounding and changes lastTicks.
P94 and P137 cover IRQ backlog and speaker waveform consumers.

Both codecs round-trip both snapshots on both CPUs. SCPV saves
24 bytes per file. Repository and Win95 SHA-256 respectively
`3914b3a11596df74b9c6612d20fcef15ce4311417ab80533935c063a7f9aa5dd`
and `cb79d2a7cfb495980f8f03dec182f8d060e9f0b56c94842a9de15d32daff636e`.
Compat +1/-2. Machine +1/-1. Tests +19/-3.
479 paths, 83 different, +2595/-3270 in 798 U0 and 579 U3 give 5865 lines. Effective 792 U0, +2595/-2303 or 4898 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `2b34c4b3ee09e113f0915656e0db94703aaa4b88b6a0a91ef6a06bdd63b87148`. Existing INIs unchanged.
579 necessary, 4 pending, 107 restored, 6 excluded and 202 temporary identities.
Next review checks decrementing DMA and channel decoding.

## Round 140: Floppy change

Owner assigned the pending floppy exchange work for integration.
No mirror edits. Review one pathway in fla.c through gfi_change,
the physical A drive and the media transaction. The prior GFI
implementation reported stable for any inserted image. The XP
DIR read takes bit seven directly from the host change result.
Preserve initial boot, same attachment and empty drive behavior.
Hot insertion latches change until a seek or recalibration moves
the head. A failed open does not commit the candidate.

The incoming patch packed change with cylinder in a present
medium's record. Empty slots lack that record. An intervening seek
could leak into the next insertion after an empty-slot restore.
Keep both bytes in the existing physical drive archive after
the drive types. Remove the unused four-byte field from each
present media slot, including HDD. Machine restores media before
devices. No mirror branch or compatibility decoder.

Both CPU profiles reject unconditional stable, clearing on
same-track seek and losing head position during replacement.
Check DIR through 3F7h, actual DMA bytes 5A then A5, same-path
requests, write protection and paused command handling. Restore
cylinder 37 across processes with an empty or mounted drive
and verify the change line when mounted. Move the cylinder
assertion from the storage fixture to the drive owner.
Both original files have one HDD, no mounted floppy and no
recorded head position. Initialize the empty drive at zero.
Both codecs round-trip both files on both CPU profiles. SCPW
saves two bytes per file. Repository and Win95 SHA-256
`378afba3d00674489dc69802672aa40e135c6b3d388395e49663f3cc04f3c5c1`
and `a81e71fd2941509a5237ef4849cda54556fc62c4fbe52e5d4da1a68fb87d03ab`.
Compat +23/-27. Machine +1/-1. Tests +74/-35.
Initial units 183/184. The media fixture still expected the
old 17662 bytes. Independently rebuild its two overlays, verify
the previous digest and omit the two four-byte cylinder words.
The 17654-byte result hashes to
`60157e095cda6845b85e977a48642a4e0ee30a4fcb3f928f127c77bcdded34be`.
All five focused tests passed. The type check flagged a native
uint8_t cast in the GFI adapter. Use lib_u8 and rerun all stages.
479 paths, 83 different, +2595/-3270 in 798 U0 and 579 U3 give 5865 lines. Effective 792 U0, +2595/-2303 or 4898 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `2157b6feca30c9469ad021b5bdab8a68bf22a6ced1ed72841922bbd8b02d12d2`. Existing INIs unchanged.
579 necessary, 4 pending, 107 restored, 6 excluded and 202 temporary identities.
Next review checks decrementing DMA and channel decoding.

## Round 141: DMA stride

Nine provisional sites and three established controls in at_dma.c.
Source review during XP sound integration found the two defects.
T93 S5 a34f858f transferred actual data with canaries. S6 065ac9ed
covered ports on channels 1 and 3. These are device contracts.
SoftPC fixes sound at channel 1 and GFI uses byte DMA. Owner
confirmed coverage of correct device operations even without
a current guest caller. P95 covers the actual GFI transfer.

Repeat the XP read and write groups, split, address and count
substitutions separately. Each fails the data or position oracle
on both profiles. The header and call must agree with the unit
passed by do_transfer. Length alone cannot distinguish two byte
transfers from one word. A fixed step or a per-byte reversal
cannot preserve both. Keep the peer's signature, unit copies
and port calculation. Use a single loop increment per direction
for the count and the two pointers, with one SAS operation as
the body. Recommend the same iteration form to the peer.
Both profiles pass DMA and SB DMA on current and candidate.
objdump -dr matches instructions and relocations for both.
The complete suite includes the P138 hard disk geometry checks.
Mirror +2/-12. Compat, other production and tests unchanged.
479 paths, 83 different, +2585/-3270 in 798 U0 and 579 U3 give 5855 lines. Effective 792 U0, +2585/-2303 or 4888 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `d618718c2a9c2648d6363c7bc6ee9c31fac73d1c1baf1b8452805c1253ea1bae`. Existing INIs and snapshots unchanged.
588 necessary, 4 pending, 107 restored, 6 excluded and 193 temporary identities.
Next review checks HDD in-flight commands and sector completion.

## Round 142: HDD continuation

One frozen composite site in fdisk.c and the XP command bodies.
P87 reproduced D2h instead of 50h after ten data words, an intervening
two-sector command and restore. Reproduce again on both profiles.
The XP controller has one activecmd, one sector buffer and one
index. Each of three commands hid a function-static phase. Only
START can select a new command. Share the XP phase variable at
controller scope. The register path invokes activecmd on BRDY
and CONTINUE. A Compat replay would reissue disk writes and IRQs.

A register-based reconstruction passed the basic data cases,
but could not distinguish write phases 1 and 4 or the failed
and successful completions 10 and 11. Reset can change registers
without starting a new command. Extend the existing command table
to identify valid command and phase pairs. This avoids another
serialized field or an independent validation table. Existing
SCPW images hold IDs 0 and 9, unchanged and phase independent.
Only active transfers need the newly assigned IDs.

XP also requests fdisk_pause before setting phase 32. Compat
uses zero delay and add_event invokes it immediately. Phase 30
ignores CONTINUE, then fdisk_inb returns BUSY without polling
the state machine. Put phase 32 first. The peer uses the XP order.
Verify its backend delay before adopting this change.

On SPC386 and SPC486, omitting phase restore loses the status
after an interrupted read. Late phase assignment stalls even
an uninterrupted two-sector read. Check the distinct A5 byte in
sector two and the old and new halves of an interrupted write.
The old write retains busy status. Complete a format after restore.
The test uses a disposable overlay and also checks all table IDs.
Mirror source +18/-20. Compat and other production unchanged.
Tests +49/-2.
479 paths, 83 different, +2587/-3274 in 804 U0 and 584 U3 give 5861 lines. Effective 798 U0, +2587/-2307 or 4894 lines.
Initial integration 14/15. Compact console stage 16 received
ipause and reported an unknown command. Second pass 14/15,
standard console received nlpause. Origin of added input unresolved.
Repeat the entire integration group without changing the build.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `c93dee3ba8ecaf2edbf20d2a5857c52a4a1c924443727f5237cddad1bcc4a252`. Existing INIs and snapshots unchanged.
589 necessary, 3 pending, 107 restored, 6 excluded and 193 temporary identities.
Next review checks cancellation and conversion bounds on the event queue.

## Round 143: Queue cancellation

Three frozen sites and the delete_event caller in quick_ev.c.
At a half millisecond into a 1 ms event, removing it must leave
6.5 ms until the 7 ms event. XP treats the instruction countdown
as time then converts the next delay back the wrong way. This
leaves 60050 instead of 650 instructions before calibration and
5000 instead of 65000 at ten instructions per microsecond.
The tick queue uses identity functions in both directions.

Switching the two calls alone still fails on both CPUs. At 100
instructions per 50000 us a 122 us RTC delay becomes one instruction
representing 500 us. No time has passed. Negative elapsed time
would dispatch the next event immediately. Treat it as zero and
retain all 14 instructions of a 7000 us second event. At boot
cancel the middle of three near-coincident events after dispatch
of the first. XP returns zero, stopping the heartbeat. The one
instruction minimum is still required independently of calibration.

At initialization the queue clears the countdown. Add, dispatch,
restore and cancellation now set it from a 32-bit time. The CCPU
only decrements. At the initial rate a real maximum is UINT32_MAX
divided by ten. Replace the artificial full counter assertion with
the actual largest round trip. P90's successive cancellations now
give 700000 even with the original initial inverse. Under calibration
the forward conversion rounds down twice or saturates, so applying
the inverse with the same ratio cannot exceed the input. The one
instruction minimum at slow rates maps to at most one calibration
interval or one coarse step. Recalibration converts the remainder
before updating the ratio. No other production counter writer.
Keep 64-bit products for the real keyboard and DSP cases in P90.
The peer has no equivalent active non-NT queue path.
Mirror +5/-6. Tests +40/-1. Compat and other production unchanged.
479 paths, 83 different, +2588/-3276 in 805 U0 and 586 U3 give 5864 lines. Effective 799 U0, +2588/-2309 or 4897 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `0501e53c13696c9c926134449f7d9618307178143d1580703424af807af183ee`. Existing INIs and snapshots unchanged.
591 necessary, 0 pending, 108 restored, 6 excluded and 193 temporary identities.
Next review checks WinME media changes before non-DMA transfer.

## Round 144: WinME floppy change after reset

One command boundary in base/disks/fla.c, +1 mirror line. No Compat,
snapshot or other production changes. The 22 added test lines drive
the PIC and FDC ports. The P140 tests exercised GFI operations and DIR
but missed the transition from a reset interrupt to a second IRQ6.

Booted the 1 GiB WinME installation with 48 MiB and hard disk overlay,
no initial floppy. Paused, inserted MPU401.IMG read-only, resumed and
opened A: through guest input. The original controller raises IRQ6 on
DOR 18h then 1Ch. WinME acknowledges the PIC without sending FDC
Sense Interrupt Status. The controller still considers its line high.
Recalibrate 07h cannot raise the next interrupt. The guest repeats
07h at cylinder zero and DIR remains high with media present.
Clearing the change flag on recalibration alone only moves the loop to
READ ID 4Ah. That trial was discarded, including its test and binary.

Reuse fla_clear_int once the complete command has arrived, before
execution. This handles the old line and PIC request together. The
separate Sense Interrupt Status and result read paths remain intact.
On both SPC386 and SPC486 the old controller fails the second PIC
acknowledgement and the new one returns vector 14 for both.
With the original GFI, WinME now issues 08h, seeks 0 to 1 to 0, clears
DIR by actual movement, reads IDs and sectors and displays MPU401.INF,
MSMPU401.DRV, MSMPU401.VXD and README.TXT. No drive-specific workaround.
A separate harness linked the uninstrumented release machine library.
Opening A: while empty first displayed the Chinese insert prompt.
Pause, insert read-only and resume dismissed it without another key
and displayed all four files. Both runs used the machine API.
The peer uses the NTVDM completion path and shares the line guard.
Reproduce the reset sequence there before adopting the change.
479 paths, 83 different, +2589/-3276 in 806 U0 and 587 U3 give 5865 lines. Effective 800 U0, +2589/-2309 or 4898 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `b40ad42be63dbce6ba8eefd6868bc7276c655f9e13d091f1997674d0306101e6`. Existing INIs and snapshots unchanged.
591 necessary, 0 pending, 108 restored, 6 excluded and 193 temporary identities.
Next review checks floppy non-DMA transfer and continuation.

## Round 145: Floppy programmed IO

Revisited fla.c#2 and the command, port, IRQ and GFI consumers.
Fixed XP blobs 955fc3c916ac2732c4f825b1d9b540de5b2f453a and
11e0898c86422467e5e2f08f108eb31118c080c3. P99 found a write of 77h
using the channel 2 contents (33h) at sector two instead of one.
The original controller advances on preflight, submits on byte 513,
and reads result bytes without ever serving the read payload.
Switching GFI alone still changes sector on the first byte. Changing
only the controller still lets the preflight and transfer consume DMA.
SPC386 and SPC486 failed both partial candidates and the baseline.

The same sector loop now calls the XP buffer accessors for one sector
per programmed request. Read refill uses the existing atomic command,
interrupt, result and timeout path. Both directions advance from the
GFI result CHRN. That removes a second computation of EOT, MT and head
changes. A change of cylinder ends execution. A controller timeout
returns to idle, a media error enters result phase. Invalid size code
7 cannot index the seven-entry size table in either direction. GFI still
owns rejection of non-512-byte sectors. XP's independent unimplemented
read-track and format cases are outside the admitted read/write transfer.

Both profiles verify each byte and IRQ6, two sectors with differing
patterns and a separate 9Bh second head confirmed by DMA. Reverting
the next-sector assignment to XP fails that head read. Omitting write
IRQ acknowledgement loses the next vector. The PIO read leaves the
DMA destination and pending channel unchanged. Snapshot at write byte
117 and read byte 123, advance into sector two, restore and compare
every byte. Omitting the buffer restore fails on both profiles. The
8192-byte field remains in its original layout. Empty media, absent
drive timeout and invalid N exercise phase transitions. NTVDM64 has
the early increment and recursive next-byte flush, but its NT command
path needs independent host validation. No peer edits.

Mirror +38/-14 in two files, Compat +9/-6, test +126.
479 paths, 84 different, +2627/-3290 in 819 U0 and 599 U3 give 5917 lines. Effective 813 U0, +2627/-2323 or 4950 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `939aa02858c630db8c855273ac9d7fc72f8753af00ce7c32d485f9ecbe3f3fa0`. INIs and snapshots unchanged.
592 necessary, 0 pending, 108 restored, 6 excluded and 192 temporary identities.
Next review compares the remaining C-VID registered interface adaptations.

## Round 146: Registered reads

The owner explicitly retained registered operations with reproducible
wrong results, including direct calls not selected by current scalar
guest dispatch. Resolve 68 frozen identities in P71-P75. The scope
includes the unchained group marker. The frozen predecessor coordinates
remain intact. Each row now also records the corresponding XP line of
the current edit. Rechecked the other 25 active differences in these
two units. No source, test, Compat or template changes.

For each of the 93 exact U0 ranges, restore just that original slice
between its unchanged neighbors, respecting zero-length insertion
boundaries. Render with the production CMake tool, compile with the
release commands, link that one object before the matching machine
archive and run chain2-rule on both CPU profiles. Run vga-frame on
survivors. Per CPU: 69 rule mismatches, 14 additional VGA failures,
two lost nested frames and eight passing controls. Current code and the four XP exit
reversions together pass both fixtures. XP restores at 822 and 1658
return through a new activation without the caller's saved local
pointer. P73 established that the second WORD must resume the parent.
A wrapper or Compat change cannot replace a saved automatic frame.

XP's partial first stores at 869, 1110, 1368, 1739, 2029 and 2987
pass ordinary output checks but P71 identified the intervening DWORD
loads of incompletely written slots with a deterministic A5h seed.
Line 2421 now fails physical VGA DWORD comparison directly. Tried
restoring all seven stores while initializing only slots 1, 2 and 3
at the common sevid000 entry, a six-site saving. This passes both
functional fixtures on both profiles. Timed matched object pairs
under distinct symbol names in a single process with thread cycles,
two link orders, one warmup then 32 alternating ABBA/BAAB batches,
150000 calls per sample. Median paired penalties per call for the
common clear, normal/reversed order, SPC486 then SPC386:
CHAIN4 byte 2.13/2.02 and 1.80/2.27 cycles. Simple byte 1.80/1.92
and 1.55/2.10. CHAIN2 DWORD 5.28/7.04 and 7.86/7.88. Keep targeted
first stores. Do not add common work to scalar reads.

The independent full four-plane register matrix of P72 rules out
broadcasting CHAIN2 values. P73 exercises both destination orders,
physical spacing and last latches. P74 covers GC4 readback, which
cannot be zeroed to compensate mode 1. The P75 end-group marker
contract includes zero count. These are device table requirements,
without a claim about guest use of every element.

Peer original and renderer are byte-identical. All new differences
are four local exits versus eight XP lines in three files. Isolated
XP reconstruction at the four labels matched the peer bytes.
At 968 and 1858 the local forward exits avoid a new rule call.
With eight bytes and mixed parity, 96000 calls in each leg of 32
paired batches, XP minus current medians in thread cycles per call:
mode 0 15.18/15.09 and 16.40/15.00, mode 1 14.07/12.51 and 6.89/1.02.
Both signs hold across the four builds on the same test machine.
Keep the two local exits for measured cost. No whole-guest speed claim.
The remaining two peer exits need the write controls.

479 paths, 84 different, +2627/-3290 in 819 U0 and 599 U3 give 5917 lines. Effective 813 U0, +2627/-2323 or 4950 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `b7dc4b5e5eb7172be52f37736de20f969a79afe9a3f454fe3b6b282eef3e76e6`. INIs and snapshots unchanged.
660 necessary, 0 pending, 108 restored, 6 excluded and 124 temporary identities.
Next review covers the registered C-VID fill, move and Copy rules.

## Round 147: Registered writes

All 151 U0 sites in sevid016 through sevid020 were individually
reverted to original template bytes, rendered and linked with each
release CPU profile. The registered callbacks are supported interfaces,
including bulk operations even where the present guest uses scalar SAS.
This closes 124 provisional identities on 123 sites and rechecks 28
others. No source, Compat, test or snapshot layout change.

131 rule mismatches, 11 additional VGA failures, seven lost frames
and two functional passes per profile. Of the 123, respectively 117,
zero, five and one. At S_2703 the single block at XP 2144 spans two
identities. Reverting just the DA value or just the next stride failed
whole-plane comparisons for odd DWORD fill on both profiles.
Rounds 62 through 75 detail paired alternatives, including the already
restored reloads and the conflict between inline bounds and scalar
marking. A host wrapper cannot repair wrong stores or a lost parent
frame inside a rule. No guest workload frequency is assumed.

Separated local exits from adjacent stride changes. Restoring only
the calls at L21_143if_d, L21_147if_d and L21_149if_d passes.
Two-byte Copy tests with opposite link orders on both CPUs measured
positive median XP overhead for RAM to odd destination and both
mixed-parity video directions (32 paired batches, 96000 calls per leg).
For sevid019 L1540 alone, 200 alternating paired batches of 32000
calls, RAM one-byte tail less the video control, XP adds median
4.204/2.523 and 1.544/3.973 thread cycles per call on SPC486 and
SPC386 respectively. Raw costs also favor the local exit.

For sevid017 L3194 renamed-symbol comparisons actually favored XP in
raw time. Repeated through the native chain2_evid[2] byte callback
without renamed symbols, alternating eight process pairs with 32
even/odd batches each, 180000 calls per leg. On SPC486 XP costs
4.68 more odd cycles, 3.54 after even control subtraction. SPC386
adjusted results changed from +4.12 to -1.75 between runs. Retain
the live local exit for the observed SPC486 benefit consistent with
round 66, without claiming a consistent SPC386 or desktop gain.
These performance exits are candidates for peer measurement, not
mandatory functional corrections.

479 paths, 84 different, +2627/-3290 in 819 U0 and 599 U3 give 5917 lines. Effective 813 U0, +2627/-2323 or 4950 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `37db0da0e746e636279b2c338e1a2d6d5a8eb6ff22db931d14c6262c163fc008`. Both INIs and all three snapshots unchanged.
784 necessary, 0 pending, 108 restored, 6 excluded and 0 temporary identities.
Next review reconciles live sites with frozen identities before the final scans.

## Round 148: Live site reconciliation

Recomputed all 479 paths from fixed XP blobs and exact template bytes.
84 differing files, zero restored sites or lines this round. No code changes.
The original 894 point rows and the later 29 rows with #S4-P identifiers
form one ledger. Previous summaries included the first four additions
in the frozen count and combined 25 later body additions with the
14 supplemental guards. Count those guards separately. Only ios.h@23
remains necessary there. No change to the effective projection.

For this revision match each raw U0 by path, projected XP start and
length plus both SHA-256 payloads (Latin-1 bytes with a final LF per
line). 485 match exactly, including the six excluded deletions of
967 lines. For the 334 remaining sites take only unpaired necessary
rows. Resolve the following groups first. Left numbers are one-based
current file U0 ordinals, right numbers are historical point suffixes.
Ranges are inclusive, plus joins sets. The groups link related behavior,
including reordered functions, not equivalent individual statements.

```text
c_main.c 24-26=25 32-33=31
ica.c 3=6
quick_ev.c 18-19=17 22-23=20
ega_vide.c 1=vga_vide.c:1
gfx_updt.c 3=4-5 8-10=19-21 66=82-83
nt_sb.c 5-6=5-7 9-11=11
nt_sbdsp.c 9-11=10-11 13-14=31 15-16=32-34 17=13+84-85 18=23-24+62 19=15-16 20=17 23-24=20 25=21-22 26=25+27 28-29=30 33=40-41 54=14 56-58=66-68 71-72=84-85
nt_sbmid.c 2-3=3 10-11=10-11 12=12-13 19=20-21 20-21=22 26-27=28 28-30=29
sevid000.c.in 21-22=22
sevid019.c.in 40=42-43
```

61 sites resolve to 57 distinct predecessors this way. Pair the remaining
273 within each file in source order after removing both sides of these
groups. The shifted XP coordinates include projected guard changes,
width reductions and restored pieces of larger edits. Checked against
the actual operations, including XADD write order, CPU retirements,
dirty row traversal, PCM dispatch and generated byte lanes. The C1 write
belongs to mode selection in ega_vide.c after restoring the original
table loader in vga_vide.c. The DSP setup and quick-event sampling
blocks changed order. Local PCM submission now accounts for the former
worker tail. Each retained identity references a recorded round. This
reconciles coverage only and does not turn ledger text into new evidence.

| Effective directory | Files | U0 | Added | Deleted |
| --- | ---: | ---: | ---: | ---: |
| base/bios | 2 | 2 | 1 | 3 |
| base/ccpu386 | 16 | 107 | 179 | 64 |
| base/comms | 2 | 4 | 112 | 0 |
| base/cvidc | 2 | 2 | 2 | 1 |
| base/disks | 4 | 28 | 169 | 22 |
| base/inc | 8 | 8 | 7 | 4 |
| base/keymouse | 3 | 10 | 143 | 0 |
| base/system | 7 | 59 | 583 | 71 |
| base/video | 11 | 136 | 353 | 163 |
| host/inc | 4 | 16 | 13 | 11 |
| host/src | 12 | 179 | 796 | 937 |
| templates/cvidc | 13 | 262 | 269 | 1047 |

479 paths, 84 different, +2627/-3290 in 819 U0 and 599 U3 give 5917 lines. Effective 813 U0, +2627/-2323 or 4950 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `3f392812029b2b9aa36f9d9a671843150ebb0b63c9e63d97f5165bd18a12141c`. Both INIs and all three snapshots unchanged.
894 frozen identities (781 necessary, 107 restored, 6 excluded) and 29 later identities (28 necessary, 1 restored). No pending or temporary identities.
Next review checks for residual dispensable edits inside retained blocks.

## Round 149: Planar row pairs

Screened the 813 effective sites across 84 files for whitespace-only
edges, comments, and statements shared inside replacements. In call.c,
gfx_updt.c and nt_sbmid.c matching the old indentation would imply
nesting under a removed branch. The DSP function end would acquire
the indentation of an inner loop. The MIDI empty-ring comment describes
a removed LastData cursor and would be false. PIC and queue comments
still belong to the relocated original logic.

Two nt_vga.c points partially restored, no full identity removed.
The medium planar painter now limits the requested height to whole
available pairs before scaling. An empty result includes an origin
on the final unmatched physical row. This replaces the separate Y
rejection. Restore both XP shifts and their comments at the original
location. Keep the X limit in groups, avoiding a shift of an outside
coordinate. Only after X clipping is the source width known. Scale
the remaining plane rows by two to compare physical heights. For
positive stride, taking twice the lesser row count equals taking the
lesser of the doubled counts. The plane holds at most 65536 groups.
The host DIB sees neither the source pitch nor its remaining rows.

Round 115 supplies the actual mode 13h wrap path. Added two tests at
399 physical rows. Row 198 paints 396 and 397 only. Row 199 paints
nothing. The isolated XP pair fails on SPC386 and SPC486 even with
only these medium painter cases. Removing just destination clipping
fails the pixel comparison. Both prior and revised implementations
pass both complete VGA suites, including last-plane and empty cases.
Preprocessing locates the two shifts at XP 440 and 441 and local_height
at 462 on both profiles. NTVDM64 retains the XP partial pair logic.
Verify odd DIB extents there before adopting this repair.

The split restores five consecutive original lines. The two blocks
(+9/-8) become three (+7/-3). Net seven fewer difference lines and
one more U0, unchanged U3. In the round 148 reconciliation add
`nt_vga.c 2-3=2`. 484 exact, 63 grouped, 273 ordered. No other
production changes. Tests +7. 479 paths, 84 different, +2625/-3285 in 820 U0 and 599 U3 give 5910 lines. Effective 814 U0, +2625/-2318 or 4943 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `8337b1d928425855ec498aa79ca69fd193f40fb14011dde891e56ce11c6e0402`. Both INIs and all three snapshots unchanged.
894 frozen identities (781 necessary, 107 restored, 6 excluded) and 29 later identities (28 necessary, 1 restored). No pending or temporary identities.
Next review examines remaining state, initialization and dispatch candidates.

## Round 150: MIDI transition

Screened all 814 sites for initializers, resets and clears. 156 matching
lines in 71 sites across 21 files include loop initializers. Focused
on the four nt_sbmid.c sites that use MidiRunning. The current U0 16
spans both the transition and parser reset. Read frozen 16 and 17
together here. The P148 identity accounting remains unchanged.

The machine executor calls the heartbeat transition before publishing
paused or running state. Platform calls SbSetRunning then MidiSetRunning.
The completion mechanism is a Win32 event. Reset waits on transport
completion or cancellation. Neither it nor RestoreMidiNotes dispatches
guest ports. Cancellation from another thread does not read this bit.
The only intermediate write therefore had no reader. Keep one assignment
from the requested state and the reset/replay result. BufferMidi can
observe the final value between transitions. The XP and peer WinMM
ring has no equivalent parked parser. Moving the state into Compat would
introduce a second owner.

Linked the release device translation units to the MIDI fixture for
both CPU profiles. Original SoftPC and the reduction pass. Omitting
both writes loses the pause error. Setting the requested state without
the result loses the resume failure. Omitting the independent archive
write skips replay after parser reset. Added a failed pause and checked
that a subsequent realtime byte is rejected even after transport recovery.

Independent queue finding while checking hash initialization. With
a long-lived first event, add and remove handles 2 through 65534,
then enqueue a second handle 1 with an earlier deadline. Dispatch the
newer event. XP removes the older hash member by handle. Quick and tick
lists each retain one entry but capture head index 2. Restore fails on
both profiles. Matching the dispatched object in isolation yields index
1 and both remaining events can be cancelled after restore. This is a
new XP issue outside the cancellation timing repair. No queue change
in this commit. Keep its admission separate.

One site reduced by one line, zero full sites removed. Compat and other
production outside the mirror unchanged. Tests +4.
479 paths, 84 different, +2624/-3285 in 820 U0 and 599 U3 give 5909 lines. Effective 814 U0, +2624/-2318 or 4942 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `3e82c549aad95aaa06b6d8dac821a2471a76863c937637ff9ad7fb415245047e`. Both INIs and all three snapshots unchanged.
894 frozen identities (781 necessary, 107 restored, 6 excluded) and 29 later identities (28 necessary, 1 restored). No pending or temporary identities.
Next review checks queue and device serialization against real producers.

## Round 151: Wrapped event dispatch

Owner-approved separate repair. One new site in base/system/quick_ev.c,
+1/-1 against XP. Neither a restoration nor an exclusion. No Compat,
other production or archive layout changes. Regression +14 lines.
The fixed XP blob has the same comparison by handle. The peer does
not carry this selected queue implementation.

Handles cycle from 65534 to 1. XP appends to a bucket in insertion
order but dispatches by deadline. A newer event with an earlier
deadline can share a handle with a live event. Comparing the handle
removes the wrong bucket member. Dispatch already holds the selected
node. Compare that pointer. No allocator, counter, cancellation,
serialization or callback changes. The only other matching search is
explicit deletion by caller handle, which still selects the first
registered event. Changing cancellation would violate round 98.

Before and after controls on both CPU profiles exercise both queues.
Allocate the first event, add and cancel 2 through 65534, then insert
a shorter delay. XP dispatch leaves a one-entry list with archive
bucket head 2. Restore fails. The corrected head is 1. The permanent
test reuses the existing wrap fixture and restores it a second time
to contrast cancellation with dispatch. Original code fails the
post-dispatch round trip. Both corrected queues restore and cancel.

Separate machine control through actual ports with controlled time.
A read of 60h schedules 8042 refill at 7000 us. Toggle RTC periodic
interrupts with register A set to 2Fh, then select 23h and enable the
122 us period at wrap. Both handles are 1. Dispatch RTC first, which
schedules handle 2. With the released pre-fix machine libraries both
profiles fail device archive restore. Changing just the comparison
passes. Rebuilt production libraries also restore after disabling the
rearmed RTC. This demonstrates device impact under forced scheduling,
not spontaneous occurrence during a desktop session.

The additional exact point is quick_ev.c ordinal 4. In the round 148
mapping the remaining quick_ev.c groups become 19-20=17 and 23-24=20.
485 exact, 63 grouped, 273 ordered. 479 paths, 84 different, +2625/-3286 in 821 U0 and 600 U3 give 5911 lines. Effective 815 U0, +2625/-2319 or 4944 lines.
Cached build/repeat, stale timestamp rejection, 184 units,
15 integrations and 17 checks passed. Both EXEs match
SHA-256 `c411b42b2e4f578d9909ad7f54f8cd7fb000f5b56637e78cf569e79602d5b103`. Both INIs and all three snapshots unchanged.
894 frozen identities (781 necessary, 107 restored, 6 excluded) and 30 later identities (29 necessary, 1 restored). No pending or temporary identities.
Next review checks the unsigned device archive limits.

## Round 152: Archive bounds

Three private restore sites across three files, four ranges. These are
SoftPC-only device state consumers, with no XP archive equivalent. Moving
the checks to the decoder would leave direct in-memory restoration without
the device limits. For each signed 32-bit value the negative half maps
above INT32_MAX in unsigned arithmetic. Nonnegative inputs keep their
value. Preserve inclusive FDC and keyboard capacities and exclusive CMOS
size. Take both FDC limits from its byte array. No layout or format change.

An isolated checkpoint fixture tried INT32_MIN, -1, 0, 1, maximum,
maximum plus one and INT32_MAX for each field. All 28 decisions agree
with the independent expected ranges on both SPC386 and SPC486 before
and after. No performance claim. Same three XP insertion sites, two
fewer added lines, no non-mirror production changes.
479 paths, 84 different, +2623/-3286 in 821 U0 and 600 U3 give 5909 lines. Effective 815 U0, +2623/-2319 or 4942 lines. Cached build and repeat, stale timestamp
rejection, 184 units, 15 integrations and 17 checks passed. Both
EXEs match SHA-256 `24f33bdd6468aa94495fb06866a80953ef6376351d0c79cc3f64608830720928`. Both INIs and all three snapshots unchanged.
894 frozen identities (781 necessary, 107 restored, 6 excluded) and 30 later identities (29 necessary, 1 restored). No pending or temporary identities.
Next review checks queue serialization and repeats the full projection.

## Round 153: EGA painter clipping

Six sites in one file. The three standard painters differ only in their
horizontal and vertical scales (2/2, 1/2, 1/1). The first row must fit
both the surface and plane before the last whole row can be derived.
Pitch is an int field. Sample it once. Preserve zero pitch and empty
extent rejection ahead of division. The host presentation layer only
receives the finished rectangle. No caller or Compat change.

Reinstating XP limits in all three painters fails the full VGA fixture
on both profiles. Round 113 isolates the off-screen and plane cases.
Old and shared clipping pass both profiles. Release objects have no
out-of-line clip symbol and .text measures 7344 versus 7408 bytes on
both CPUs. No timing claim. NTVDM64 still has XP fixed limits. Recheck
its DIB and pitch inputs before adopting this implementation there.

Return to XP 572 before the low mode heading. Keep 612, 1054 and 1288.
In the P148 map nt_ega.c uses 1=2+5+8 2=1 4=4 6=7. 485 exact, 67 grouped
and 267 ordered. Six changed locations become four. Three fewer added
lines. U3 increases by one. No outside production or test changes.
479 paths, 84 different, +2620/-3286 in 819 U0 and 601 U3 give 5906 lines. Effective 813 U0, +2620/-2319 or 4939 lines. Cached build and repeat, stale timestamp
rejection, 184 units, 15 integrations and 17 checks passed. Both EXEs
match SHA-256 `4d935bba02e8248d7ab378a0c84f34df55bf82941bd09cd0493b6dad32c61728`. Both INIs and all three snapshots unchanged.
894 frozen identities (781 necessary, 107 restored, 6 excluded) and 30 later identities (29 necessary, 1 restored). No pending or temporary identities.
Next confirm the two full scans and final delivery.

## Round 154: Final convergence

Review of the main tree through 92524f3e against c360b92f. All
changes to the last three production deliveries were reviewed again.
P151 dispatch identifies the due event. Explicit cancellation keeps
the lookup order. P152 only coalesces checks on the same signed fields.
P153 centralizes clipping before pointer formation. All three retain
the previous archive format. No change to XP or NTVDM64.

Each pass recomputed fixed-blob bodies and original/new template
differences independently in a fresh directory. Both scans agree with the two delivery projections. The final JSON SHA-256 is
`e6dbf6e6f1f133ad2d7c656ba590b393aed8f4c2bc84b56efc535c8fd35898a4`. Apply the round 148 map with the
following complete group list, then pair residual rows in file order.

```text
c_main.c 24-26=25 32-33=31
ica.c 3=6
quick_ev.c 19-20=17 23-24=20
ega_vide.c 1=vga_vide.c:1
gfx_updt.c 3=4-5 8-10=19-21 66=82-83
nt_ega.c 1=2+5+8 2=1 4=4 6=7
nt_sb.c 5-6=5-7 9-11=11
nt_sbdsp.c 9-11=10-11 13-14=31 15-16=32-34 17=13+84-85 18=23-24+62 19=15-16 20=17 23-24=20 25=21-22 26=25+27 28-29=30 33=40-41 54=14 56-58=66-68 71-72=84-85
nt_sbmid.c 2-3=3 10-11=10-11 12=12-13 19=20-21 20-21=22 26-27=28 28-30=29
sevid000.c.in 21-22=22
sevid019.c.in 40=42-43
nt_vga.c 2-3=2
```

485 exact including six exclusions, 67 grouped and 267 ordered.
The 813 effective sites resolve to all 810 necessary identities.
All retained and excluded entries reference evidence in 118 rounds.
The original 480 paths include clear.tpl removed in P71.

| Directory | Files | U0 | Added | Deleted |
| --- | ---: | ---: | ---: | ---: |
| base/bios | 2 | 2 | 1 | 3 |
| base/ccpu386 | 16 | 107 | 179 | 64 |
| base/comms | 2 | 4 | 112 | 0 |
| base/cvidc | 2 | 2 | 2 | 1 |
| base/disks | 4 | 28 | 168 | 22 |
| base/inc | 8 | 8 | 7 | 4 |
| base/keymouse | 3 | 10 | 143 | 0 |
| base/system | 7 | 60 | 583 | 72 |
| base/video | 11 | 136 | 353 | 163 |
| host/inc | 4 | 16 | 13 | 11 |
| host/src | 12 | 178 | 790 | 932 |
| templates/cvidc | 13 | 262 | 269 | 1047 |

Pass one examined all old and new payloads, including nested matching
lines and boundaries. 110 pure deletions (732 lines), 528 replacements
(2672 lines) and 175 insertions (1535 lines). Zero sites or lines
restored. Rechecked the P149 indentation matches in call.c, gfx_updt.c,
nt_sbmid.c and the DSP closing brace. They belong to changed nesting.
The isolated MIDI delimiter belongs to removed ring documentation.
PIC and calibration comments travel with upstream logic. No independent
new comment or declaration to drop.

Pass two again covered all 84 files and 813 sites, matching both
sides across files, following the ledger to the production controls,
and screening the added text for control flow (344 matching lines),
initializers (155), declarations/includes (100) and repeated sequences.
Counts are overlapping search hits. For queue recapture a restored list
entry can still be absent from a bucket (P91). P151 fixes creation
during dispatch but does not make an existing list complete. Keep
per-entry clearing. Zero additional sites or lines restored.

Four repeated runs of three added lines over 48 normalized characters
occur in distinct hunks. DAC expansion follows two different index
paths (P117), planar panning feeds full and masked plane loops (P114),
and MIDI device initialization clears parser state while FF clears only
notes and pedals after successful output. Extracting each pair adds a
function plus calls for only six lines. C-VID forward/backward compare
needs all four lanes. An isolated common three-line fragment rendered
34 identical files but expanded the XP template count from 262 U0/1316
lines to 263/1311 and the peer difference from 4/12 to 9/31. It moves
rule arithmetic away from the two common bodies, leaving all four
edits in place. Keep the shared shape. Original templates and renderer still match the peer.
The four remaining peer differences are continuation calls in sevid000,
sevid017 and sevid019. No renderer or source change.

479 paths, 84 different, +2620/-3286 in 819 U0 and 601 U3 give 5906 lines. Effective 813 U0, +2620/-2319 or 4939 lines. Entry on the same exclusion basis was
888 U0 and 6284 lines. Net reduction 75 U0 and 1345 lines. Six full
deletions (967 lines) are excluded at both ends. No accounting credit.
The 14 conditional guards retain only ios.h@23.

Tracked lines by git diff --numstat c360b92f 92524f3e. These are
worktree changes, distinct from the XP comparison above.

| Area | Files | Added | Removed | Net |
| --- | ---: | ---: | ---: | ---: |
| Mirror and templates | 63 | 1671 | 2038 | -367 |
| Compat | 19 | 298 | 522 | -224 |
| Machine | 5 | 7 | 34 | -27 |
| Tests | 27 | 2691 | 471 | +2220 |
| Tools excluding README | 5 | 206 | 23 | +183 |
| CMakeLists.txt | 1 | 37 | 17 | +20 |

Devices keep private state. Compat owns archive encoding, media and
host endpoints. Machine owns lifecycle. The old CPU thread wrappers
and extra template clearing path are absent. The independent S3
mode 13h pitch investigation remains with the display maintainer
in TODO. It is not a restoration of a retained adaptation.

The final package was rebuilt after the P153 push.
Final cached x86 build and repeat after P153, stale timestamp negative
control, 184/184 units, 15/15 integrations and 17/17 checks passed.
Both EXEs match SHA-256 `ade2e6575aa76be94728816d0ab6602b6dfc6dfe9f282337c3f9e61c1ef9d0ee`. Both INIs and the three current
snapshots unchanged in this final delivery. No production or test
changes in this verification round.
894 frozen identities (781 necessary, 107 restored, 6 excluded) and 30 later identities (29 necessary, 1 restored). No pending or temporary identities.
S4 delivery is ready for acceptance. T102 stays open.

## Round 155: Mode 13h pitch

Owner admitted this correction in S4 after the P154 convergence review.
The [S3 comparison](../../../history/M9-T102-S3-mirror-reductions-proposal.md#vga-redraw-comparison)
identified two distinct unit mismatches. XP advances the packed painter
by visible width. Its dirty search uses offset_per_line. Use that same
CRTC pitch to advance the source. Width still clips the visible row.
The other bytes_per_line assignment in nt_vga.c belongs to BIGWIN,
outside the selected build. Medium and high painters already use pitch.

Normal VGA updates pass the horizontal offset unchanged. Wrapped
updates use shared EGA code. Apply the same VGA convention at each
shared X conversion (dirty record, full seam, partial seam and split
seam). EGA still expands each group to eight pixels. One private
conversion with one mode decision, no new state, no additional branch
in any caller. Restore XP line 481 after the helper. Compat cannot
recover source positions from an already painted rectangle. The peer
retains width stepping and EGA shifts. Verify its actual routes there.

SPC386 and SPC486 each ran 60 isolated combinations of chain 4 and
planar, CR13 40/41/42, starts 16/17/8192/54000/56000, with and without
a split at 200. Unlike the S3 row-start probe, write eight bytes from
column eight in three rows. Compare the complete incremental and full
640 by 400 surfaces. Both profiles go from 22 mismatches to zero.
Independently compare the doubled packed colours to 31h/32h/33h at
their expected positions on both paints. Both go from 1184 wrong
samples to zero. All existing EGA frame checks still pass.

The permanent test uses one real mode and two different colour sets.
With start D600h and pitch 328, byte zero appears at row 32 column
256. Check the two consecutive rows at x8 and that seam after both
dirty and full delivery. Baseline and X-only controls fail the row
check. Pitch alone fails the seam. Combined passes on both CPUs.
Separately force wrapped split at scanline 200. Reverting only the
split X conversion loses that same seam on both profiles.

Six edited regions in two files. Five new identities and one change
inside gfx_updt.c#57. Relative to XP +5 U0 and +9/-4 additional
lines. Git production +11/-5, test +24/-0, Compat and Machine
unchanged. In the P154 map use gfx_updt.c 3=4-5 10-12=19-21
68=82-83 and nt_vga.c 3-4=2. 489 exact, 67 grouped, 268 ordered.
479 paths, 84 different, +2629/-3290 in 824 U0 and 603 U3 give 5919 lines. Effective 818 U0, +2629/-2323 or 4952 lines.
Full cached x86 build and repeat, stale timestamp negative control,
184/184 units and 17/17 checks passed. Integration suite outside
the requested small five. Both EXEs match SHA-256
`59e5ebb0811d6fd059690f404dac0a227c2f4c95038d3ed541b3c009c910498b`. Both INIs and all three snapshots unchanged.
894 frozen identities (781 necessary, 107 restored, 6 excluded) and 35 later identities (34 necessary, 1 restored). No pending or temporary identities.
S4 delivery is ready for acceptance. T102 stays open.
