# Remaining XP Mirror Diff Reduction

## Request and boundary

Owner: “好，请你准入S23来撤回这些镜像diff。”
Owner explicitly includes DSP function order: “一起啊！只要是减少镜像diff点位和行数的，都一起做！”
Owner approves correcting the invalid-vector IRQ test: “没错，去做！”

The active contract is in [CURRENT](../states/CURRENT.md). T100 remains open.
Baseline: SoftPC 6eced730; XP SP1 a2f6d7c93aa4f11efc51147566d5961c59a8ef89.
Metric: native Git diff against LF-normalized pinned XP blobs, not mirror source size.
No imports, new notices or licensing claims; existing provenance remains unchanged.

## Finite ledger

Universe: the four guard groups and two definition relocations admitted from the
preceding read-only audit. Coverage unit is one group/definition; completion
requires implementation, XP-relative accounting and focused/full unit proof.

| Item | Proof and retained owner | Status |
| --- | --- | --- |
| Interrupt sentinel | c_main and zfrsrvd filter rejected PIC acknowledgements; INT imm8 and architectural exceptions supply valid vectors. Test actual instruction-loop rejection. | Implemented and verified |
| SAS restore | archive_restore checks buffers; redundant length arguments removed from the private definition/declaration/sole caller; retain current-machine dimension comparison. Capture permits a null-buffer size query and remains unchanged. | Implemented and verified |
| Timer action | Null matches no action and already returns zero, the NONE enum value. | Implemented and verified |
| DSP delay | Transfer size at most 65536, minimum completion rate 3921; conservative delay at most 16715000 microseconds. Keep actual size/rate/event/output validation. | Implemented and verified |
| DmaDataToDsp order | Move unchanged definition after GenerateInterrupt, matching original ordering relative to retained definitions. | Implemented and verified |
| DspProcessBlock order | Move unchanged definition before PrepareHeaders, matching XP. | Implemented and verified |

## XP-relative accounting

Count pinned XP blobs under Source/XPSP1/NT/base/mvdm/softpc.new with CRLF
normalized to LF, using git diff --no-index --numstat and --unified=3 (native
Git default algorithm). Before is 6eced730; after is the S23 source change.
Only the four modified mirror paths are counted; unchanged paths contribute
zero to the reduction. Hunks are a reproducible metric, not semantic bug counts.

| Mirror path | Before + / - / hunks | After + / - / hunks |
| --- | --- | --- |
| base/ccpu386/c_intr.c | 25 / 43 / 10 | 23 / 43 / 9 |
| base/ccpu386/ccpusas4.c | 89 / 60 / 19 | 84 / 60 / 19 |
| base/system/timer.c | 615 / 762 / 64 | 614 / 762 / 64 |
| host/src/nt_sbdsp.c | 543 / 1060 / 33 | 540 / 1058 / 33 |
| Total | 1272 / 1925 / 126 | 1261 / 1923 / 125 |

Result: 11 fewer XP-relative added lines, 2 fewer deleted lines, one fewer
context-3 hunk. Two additional added-line reductions versus the initial guard
estimate come from removing the now-unused SAS restore length parameters.
The two DSP definitions are LF-byte-identical, 43 and 16 lines respectively;
relocation contributes 2 fewer additions and 2 fewer deletions against XP.
Source length is not the acceptance metric.

Changed-path accounting (git diff --numstat 6eced730 -- src test): six production
paths +66/-77, net -11; one test path +4/-10, net -6. Within production, the four
mirror paths are +64/-73 and the two Compat paths +2/-4. Documentation, manifests
and published artifacts are excluded. These implementation statistics do not
replace XP-relative accounting.

## Similar-issue sweep and retained contracts

- rg do_intrupt across src/app-softpc/softpc.new enumerates c_main, zfrsrvd,
  c_xcptn, intx and into. c_main filters -1 before dispatch; zfrsrvd filters the
  same NPX PIC result. INT3/imm8, INTO and architectural exception numbers do
  not supply that sentinel. Keep both production PIC checks. Existing CPU
  profile tests cover -1, 0 and 255 as well as NPX accepted/rejected interrupts
  in both SPC486/SPC386 variants. No second interrupt entry was introduced.
- irq_smoke now asserts register/stack preservation through the actual stale
  CPU request loop. It no longer invokes the dispatcher with an invalid vector.
- rg softpc_ccpu_snapshot_restore_sas across src/test finds one caller,
  archive_restore, and the private declaration/definition. That caller still
  validates archive/buffers; restore still validates both current-machine
  dimensions. Capture's null-buffer query is used at archive.c and retained.
- snapshot_timer_action_id compares concrete function addresses, then returns
  zero; SNAPSHOT_TIMER_ACTION_NONE is zero. No callback mapping changed.
- DspScheduleCompletion has only DspArmCompletion and DspCompleteBlock callers.
  DMA length is bounded by the 65536-byte buffer, restore validates size and
  consumed count, and active rate is 3921..44100. The small Auto adjustment
  does not approach the 32-bit bound. Keep 64-bit intermediate arithmetic,
  event allocation checks, host-progress failures and guest-size validation.
- The finite scope contains no unresolved additional hit. The broader mirror
  audit did not prove all other differences unnecessary; no general assertion
  that all remaining differences are essential is made. Runtime tests cover
  the owner boundary; a brittle static test asserting the text of deletions
  would merely mirror this implementation and is not added.

## Verification and delivery

Both complete Ninja/ccache Release builds passed with the persistent x64 and
x86 trees. Per architecture: 182/182 unit tests and 15/15 repository gates
passed (394 total executions), including IRQ, CPU-profile SPC486/SPC386,
checkpoint, timer queue archive and SB device contracts. No failures or unrun
unit/gate cases. No new integration-suite or manual guest acceptance is claimed.

Commands: cmake --preset ninja-ccache-gcc-<arch>-release; cmake --build --preset
ninja-ccache-tests-<arch>; ctest --test-dir build/.ninja/gcc-<arch>-release -L unit
--output-on-failure -j 8; the same CTest invocation with -R ^checks/ for gates.
Unit suite times: x64 109.92 s, x86 49.76 s; gate suite times: 8.43 s and 7.16 s.

An unchanged-source full cached rebuild refreshed the timestamp-bearing object
on both architectures. The timestamp verifier rejected each old published EXE
as an expected negative control, then accepted both new package EXEs. Compiler
literals: x64 Dec 11 2026 13:48:04; x86 Dec 11 2026 13:48:07. These are literal
artifact metadata, not a separate event timestamp. Publish.cmake deployed the
dual package transactionally and verified SHA-256. Only the EXEs were published;
user INI, snapshots and guest media were preserved. The owner's separate Win95
package received the identical x64 EXE through its existing designated path.

| Artifact | SHA-256 |
| --- | --- |
| softpc32.exe | fa172810c7d8552fc2d8bc97594fade3f2a1b70a1eaa3abc7a7dfe4b79fdf930 |
| softpc64.exe | 70cafdc4873f37871cb666f181b0ca3eb0bc4e9f6093801b5e8aca05b9c2a159 |

Actual-diff self-review confirms the four mirror changes, one private SAS
signature/caller adjustment and IRQ test correction match the admitted scope.
The 476-file mirror hash gate passed. Both moved DSP definitions were compared
byte-for-byte after LF normalization. No shared package or sibling repository
was modified. Task delivery is S23 P1; S23 awaits owner acceptance and T100
remains open. Cleanup retires only this task's joined scratch; independently
owned S19/S21/three-way/Win98 scratch is preserved, so a globally empty disposable
build tree is not claimed.

Implementation preparation encountered a UTF-8 write failure that truncated
CURRENT.md. Read-only comparison established that the worktree was clean before
this session's write and S22 closure was already committed in 6eced730. The file
was restored only after asserting it was still empty and HEAD unchanged, then
the admitted packet was written with UTF-8. No other session's change was lost.
