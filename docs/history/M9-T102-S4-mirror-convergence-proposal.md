# XP mirror minimal necessary differences

## Owner admission

T102 S4 continues from accepted S3 at c360b92f. Append independently verified
P deliveries without per-round approval. T102 remains open. The fixed original
is XP SP1 a2f6d7c93aa4f11efc51147566d5961c59a8ef89; NTVDM64 is read-only
cross-reference, never a build, test or runtime dependency.

> 长期目标：XP 镜像最小必要差异持续收敛
>
> 在 T102 S4 下持续追加 P 提交，自主、迭代地审计和精简全部镜像差异，直到每一处剩余差异都有充分的必要性证据。
>
> 审计范围：src/app-softpc/softpc.new；src/mvdm-templates/new 对比 original。
> 保持当前统计口径，排除 #error 分支、必要的 #line 补偿、未接入的完整函数及独立数据、Git 忽略的生成代码。
> 以固定 XP SP1 Git blob 为唯一原版基准。隔壁 NTVDM64 作为只读交叉参考。
>
> 每个差异点必须回答：
> 1. XP 原版为什么不能直接使用？
> 2. 当前实际生产路径是否需要这个修改？
> 3. 产生差异的根本原因是什么？
> 4. 能否通过修正 Compat、构建配置或调用者来恢复 XP？
> 5. 能否消除重复适配、过度防御、额外状态或中间转换？
> 6. 如果必须保留，当前实现是否已经达到最小必要规模？
> 7. 如果 NTVDM64 也存在相同问题，双方能否统一实现？
> 历史批准、已有测试通过和已有登记说明，均不能单独作为必要性证明。
>
> 每轮自主选择一组相关点位，核实原版、当前实现、生产消费者和历史证据；
> 设计最小恢复或精简候选；在隔离环境进行原版、现版和候选对照。
> 如果恢复后测试失败，继续调查失败原因和测试自身假设，验证配套恢复的可能性。
> 实施已经证明正确的精简方案，补充或修正单元测试，执行小五件套，必要时升级。
> 更新逐点登记、统计结果、提交并推送，自动进入下一轮，无须等待用户逐轮确认。
> 允许跨组件联合精简。禁止通过简单搬迁代码、隐藏宏、重复实现或改变统计方法制造虚假收益。
>
> 优先级：非功能性差异、注释、空白及冗余声明；防御性检查、额外初始化和异常处理；
> 未被生产消费者使用的适配；重复状态、中间缓存及转换；可以通过 Compat 正确适配而恢复的 XP 原始代码；
> 与 NTVDM64 重叠但实现不同的共同修复；缺乏性能证据的优化；剩余全部点位的逐项必要性复核。
> 每轮完成后重新扫描，前一轮精简可能使其他适配失去存在必要。
>
> 每轮报告审计点位数、文件数；恢复和精简点位数、行数；Compat 及其他非镜像代码净变化；
> 剩余总点位和总行数；已证明必要、仍待验证、暂时保留数量；编译、测试、发布和提交结果；下一轮自动目标。
>
> 仅在全部有效点位完成必要性审计、所有可安全恢复差异已恢复、所有可验证候选已处理、
> 剩余适配有可追溯生产必要性证据、连续两轮完整扫描无新精简且最终大五件套通过时结束。
> 独立争议项记录并暂时跳过，继续其他点位，不得因此停止整个任务。

## Coverage and proof contract

Freeze the starting tracked mirror/template union and each source identity.
The accepted S3 reference has 480 paths, 89 differing paths, 894 U0 sites and
+3528/-3723 (7251 lines). Reproduce that projection before changing code.
Resolve any discrepancy explicitly; an accounting correction is not a source
reduction. Keep ordinary line-ending handling and byte-exact template comparison.
Necessary line controls and rejected arms are not candidate source savings.
Exclude a whole unconnected function/data item only with recorded identity and
reachability evidence; absence of a direct textual call alone is insufficient.

Each point receives a stable identity, path, frozen source range, original and
local payload identity, seven answers, actual production chain, candidate/control
result, reference comparison and disposition. Historical records are leads.
Initial disposition is pending; do not copy old approval into proven necessity.
Allowed dispositions: pending, necessary, temporary-retention, restored, reduced,
excluded. Temporary retention names the unresolved decision and available next
control. Exclusions are separate from restoration totals. Splits and merges
preserve predecessor identities so coverage cannot disappear in Git alignment.

Each round freezes its related sites, tests both supported CPU profiles where
affected, and writes all temporary candidates/logs/objects under build/t102-s4.
Production changes use the main worktree. Full cached x86 build, publication,
all units and required gates precede every implementation P commit and push;
add affected integrations as needed. Preserve INIs and guest media. Recompute
the full inventory after each round, then choose the next group automatically.
Re-review every remaining point before the final two no-reduction scans. A
passing test cannot substitute for a causal necessity argument.

The final predicate is universal coverage with no pending or temporary-retained
effective point, all executable candidates disposed, two complete consecutive
scans without implementable reductions, and a successful final large five.
Independent owner decisions do not block auditing other groups.

## Rounds

Round 1: [frozen ledger and declaration evidence](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-1).
The projection reproduces the baseline. Nineteen declaration points in seven
files have current production-contract evidence; 875 points remain pending.
No source reduction or new accounting exclusion is claimed in this round.
Small-five verification passed; next comes the defensive-adapter group.

Round 2: [five empty parameter-discard statements](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-2-partial-reductions)
removed after four byte-identical assembly controls. Small-five verification
passed for P2. A supplementary inventory adds 14 conditional guards
to proof coverage without changing the inherited body-diff statistics.

Round 3: [PIC capability control](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-3-pic-hook-capability)
restores the XP control body after actual repeated-IRQ A/B/C controls in both
CPU profiles. Large-five verification passed, including all integrations.
The next group is audio command/snapshot
invariants; S4 remains active with its full pending inventory.

Round 4: [DSP block-length invariant](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-4-dsp-block-length-invariant)
removes one redundant transfer check after fixing the saved low-byte bound.
The rest of both containing hunks remains pending. Next: added conditional
guards and remaining initialization/validation candidates.

Round 5: [redundant video conditions](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-5-redundant-video-conditions)
removes two added guards and one extra blank line with identical assembly in
both CPU profiles. Two supplementary conditional records are restored, while
12 remain pending. Next: CPU/PIC and BIOS conditions and remaining validation.

Round 6: [BIOS return offset](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-6-bios-return-offset)
restores two conditions through the existing host constant. Body totals increase
one point/two lines; condition differences decrease two points/four lines.
The explicit new body identity succeeds the two restored conditions. Next:
implement the verified common PIC conditional shape and continue remaining guards.

Round 7: [common PIC condition](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-7-common-pic-condition)
unifies the necessary shared exclusion, with no XP body or conditional diff
saving. Four conditions are restored, one necessary, nine pending. The partial
PPI negative control leads to a coordinated original-callback investigation,
not a conclusion that its current adaptation is irreducible.

Round 8: [original PPI callbacks](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-8-original-ppi-callbacks)
restores the non-NT device path with corrected Compat request/reset ownership.
One body point/eight lines and one supplemental condition/two directive lines
are removed. Snapshot type linkage is necessary; the remaining snapshot-field
minimum stays pending. Next comes ios.h and the remaining conditional contracts.

Round 9: [I/O map condition](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-9-io-map-condition)
proves the retained full map prevents actual high-port reads from consuming the
slave PIC poll state. Existing low-port regressions alone did not distinguish the
original mask. No mirror or non-mirror production change; the permanent regression
covers generic I/O and CCPU dispatch. Next: MOV and simulation-context conditions.

Round 10: [original simulation stack](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-10-original-simulation-stack)
restores six original conditions and the non-NT stack, removing obsolete TLS
registration and retaining the proven existing 20-entry capacity. Body totals
decrease two points/18 lines; conditional totals decrease six points/12 lines.
Large-five build, publication and complete regression passed. Next: complete
the MOV minimum review, then remaining snapshot and initialization candidates.

Round 11: [effective CR0 mask](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-11-effective-cr0-write-protection)
removes the last pending supplementary condition with identical compiled code
for both CPU profiles. The two-line functional repair remains necessary; the
smaller mask-based candidate passes after original/no-guard counterexamples.
Small-five verification passed. Next: the CPU/TLB snapshot-field minimum.

Round 12: [derived breakpoint tables](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-12-derived-breakpoint-tables)
removes redundant snapshot state after correcting the original task-switch
local-breakpoint update. Both-profile actual TSS and full-archive controls
precede implementation. Large-five verification and offline SCPB migration pass.
Net body reduction is one point/40 lines; non-mirror production decreases 62
lines. Next: remaining TLB and CPU snapshot field proofs.

Round 13: [TLB copied-slot layout](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-13-tlb-copied-slot-layout)
removes two field-copy loops after fixing Compat's internal field ordering.
Actual register controls and canonical-byte comparisons pass both profiles.
Large-five verification passes without changing SCPB or existing snapshots.
The point remains partially reviewed: 22 lines removed, remaining fast-cache
and field-minimum questions still pending. Next: those independent state proofs.

The owner additionally approved the bounded
[elapsed-heartbeat repair](../etc/evidence/softpc/m9-t102-s4-heartbeat.md)
in the main worktree, with small-five delivery and lower cyclomatic complexity.
This corrects Compat's native-callback/XP-period mismatch without changing
the mirror or replacing the ongoing convergence objective. Original/candidate
PIT calibration controls precede delivery; pause, reset, snapshot and both CPU
profiles are part of the verification boundary.

Round 15: [redundant CPU/SAS snapshot fields](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-15-redundant-cpu-and-sas-snapshot-fields)
removes eight mirror lines and four non-mirror production lines, with original
behavior retained. Both-profile candidate and negative controls, SCPC offline
migration and large-five delivery pass. Fast TLB reconstruction remains an open
minimum question; three partially reviewed body identities remain pending.
Next: remaining SAS/CPU snapshot fields and validation contracts.

Round 16: [SAS restore length contract](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-16-sas-restore-length-contract)
removes seven mirror lines after proving the existing decoder and immutable
machine configuration establish the copy sizes. Both-profile candidates and
upstream negative controls, cross-process mismatch rejection and large-five
delivery pass. No snapshot format or existing-image byte changes. The partial
identity remains pending; remaining adapter minimum is the next review group.

Round 17: [BIOS access production scope](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-17-bios-access-production-scope)
restores two unconnected PM width expressions and independently proves eight
CPL/V86 repairs necessary. Both CPU profiles receive individual original-expression
controls. Large-five delivery passes after the documented initial Console input
failure and unchanged baseline/candidate/full-repeat controls. Next: remaining
SAS declarations, mapping boundary and snapshot adapter minimum.

Round 18: [physical RAM tail reads](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-18-physical-ram-tail-reads)
proves the one-line boundary correction necessary with public Machine reads,
independent scalar expectations and both-profile original/current/alternative
controls. No source reduction is claimed. Small-five verification and both
publications pass after external transaction cleanup. Next: remaining SAS
declarations and snapshot-adapter minimum; the complete goal remains active.

Round 19: [SAS capture length intermediate](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-19-sas-capture-length-intermediate)
removes three mirror lines without moving code or changing any copied field.
Both-profile current/candidate checkpoint controls and medium-five delivery pass.
The partial adapter identity remains pending; no performance claim is made.
Next: other CPU call/interrupt differences and the remaining SAS/CPU state minima.

Round 20: [privilege-transition stack pointer loads](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-20-privilege-transition-stack-pointer-loads)
proves CALL and interrupt ESP repairs necessary through independent architecture
semantics, per-site and joint XP controls, and actual guest ESP observations.
No mirror or non-mirror production change; small-five delivery passes.
Next: remaining c_main execution/interrupt differences and SAS/CPU state minima.

Round 21: [XADD register-alias writeback](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-21-xadd-register-alias-writeback)
proves six frozen identities necessary using independent per-width original
restorations and actual native x86 results. No source reduction or new test is
claimed. Small-five delivery passes. Next: c_main instruction-boundary and
conditional-jump adaptations, with snapshot minima still pending.

Round 22: [conditional transfer minimum](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-22-conditional-transfer-minimum)
proves four frozen identities necessary and simplifies two locations: redundant
helper local removed, original LOOP dispatch shape restored. Seven mirror lines
are removed; U0 increases by two solely through block splitting. Both-profile
original/current/coordinated/candidate tests and measured hot loops precede
large-five delivery. Initial Console failure and unchanged repeat/control results
are recorded explicitly. Next: remaining CPU boundary and snapshot minima.

Round 23: [rejected IRQ dispatch shape](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-23-rejected-irq-dispatch-shape)
restores four original statements around the necessary no-acknowledgement guard,
using the existing NEXT_INST path. One point simplified, nine mirror lines removed;
both-profile current/candidate code and relocations are identical, while original
restoration wrongly dispatches rejection. Small-five delivery passes. No Compat
or test source change. Next: debug/observer boundaries and snapshot minima.

Round 24 [instruction retirement boundaries](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-24-instruction-retirement-boundaries)
restores three XP blank lines and proves four bypass notifications necessary.
The shared retirement and entry identities remain partially open. Small five passed.

Round 25 [executor wake ordering](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-25-executor-wake-ordering)
combines the fast-path decision and validates both dispatch locations with
independent reversals. One difference line removed, one U0 split. Large five
passed on full integration repeat after the documented Console failure.

Round 26 [snapshot entry handoff](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-26-snapshot-entry-handoff)
flattens the resumed fetch decision and removes a driver copy and redundant
Compat clear. Both-profile entry controls and large five pass. Next examine
debugger refetch and remaining CPU state.

Round 27 [debugger refetch](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-27-debugger-refetch)
validates the debugger stop, refetch and fast-mode reset on both
profiles. No production change. Cached build/repeat, stale rejection, 184
units, 17 checks and both publications pass.

Round 28 [debug event lifetime](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-28-debug-event-lifetime)
checks ten sites in four files. Keep one pending flag independent
of DR6. Cached build/repeat, stale rejection, 184 units, 17 checks and both
publications pass. No production change.

Round 29 [execution archive](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-29-execution-archive)
removes two snapshot functions and their dedicated declarations.
The archive uses existing CPU interfaces. MOV SS demonstrates a deferred hit
across a checkpoint. Large five passed on both test profiles with x86 release.

Round 30 [SAS archive](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-30-sas-archive)
removes the two-pass SAS query and both snapshot adapters.
Capture and decoding now share XP page sizing. Both profiles verified with
RAM, mapping and A20 controls. Full cached build and all test suites passed.

Round 31 [TLB cursor decoding](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-31-tlb-cursor-decoding)
validates replacement cursors while reading the image, before
applying guest state. The TLB restore function now only copies private arrays.
Full cached build and all test suites passed.

Round 32 [delayed NPX and TLB replay](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-32-delayed-npx-and-tlb-replay)
eliminates two dedicated NPX accessors, retains the saved fault
address and verifies masked PIC rejection and automatic TLB replacement.
Full cached build and all test suites passed.

Round 33 [shared SB declarations](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-33-shared-sb-declarations)
checks 38 added includes across 24 paths, sharing one archive
include across five Sound Blaster units. All 21 object pairs match exactly.
Full cached build, unit, integration and check suites passed.

Round 34 [mixer gain composition](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-34-mixer-gain-composition)
shares master gain composition across PCM and MIDI. Both CPU
profiles pass all byte pairs. NT-only includes remain excluded. Full cached
build and all test suites passed.

Round 35 [whole host functions](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-35-whole-host-functions)
separates twelve unconnected XP functions from effective
differences. No source changes. Both CPU profiles and all suites passed.

Round 36 [FM and mixer archive](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-36-fm-and-mixer-archive)
restores the FM body and drops two private functions.
SB captures and restores both existing XP bytes directly. Full cached
build and all suites passed.

Round 37 [DSP progress](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-37-dsp-progress)
shares PCM progress between pause, capture and completion.
Two cached values removed. Both CPU profiles and all suites passed.

Round 38 [PCM counter lifetime](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-38-pcm-counter-lifetime)
removes redundant DSP epoch state and counter checks.
The pause test now uses real cancellation. Cached build and all suites passed.

Round 39 [DMA block entry](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-39-dma-block-entry)
restores XP's VOID DMA interface, EOI location, reset and
count checks. One successful capture starts delivery. Full cached build
and all suites passed.

Round 40 [XP block processing](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-40-xp-block-processing)
restores XP DspProcessBlock and its virtual DMA increment
algorithm. Only the PCM service retries partial submissions.
Full cached build and all suites passed.

Round 41 [DMA direction](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-41-dma-direction)
unifies nine directional address calculations and exercises
upper DMA pages. All suites passed on the cached build.

Round 42 [DMA byte access](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-42-dma-byte-access)
uses single physical bytes and gates position on block size and
completed submission. All suites passed.

Round 43 [Wave initialization](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-43-wave-initialization)
restores the XP PrepareWaveInitialization entry for DMA bindings
and removes the private declaration. All suites passed.

Round 44 [DMA capture and reset](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-44-dma-capture-and-reset)
restores XP starting coordinates before the DMA eligibility check.
A real PIC regression covers rejected blocks. All suites passed.

Round 45 [DSP parser state](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-45-dsp-parser-state)
narrows the DSP low byte and tests port-level separation of
MPU notes and unsupported DSP payloads. All suites passed.

Round 46 [DSP mode and snapshot](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-46-dsp-mode-and-snapshot)
uses DSP mode for EOI ownership and completion, removes eight saved
fields and narrows three. Both existing images converted to SCPD.

Round 47 [DSP startup](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-47-dsp-startup)
restores direct XP registration on entry to auto mode,
simplifies stop status and exercises restart. All suites passed.

Round 48 [DSP service and EOI](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-48-dsp-service-and-eoi)
removes redundant active, mode and reset tests. Exercise
interleaved interrupts and consecutive guest requests. All suites passed.

Round 49 [DSP completion retries](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-49-dsp-completion-retries)
removes the second PCM clear after a watched transfer times out.
All suites passed.

Round 50 [DMA retirement](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-50-dma-retirement)
unifies completion and cancellation cleanup and removes duplicate
closed-stream rejection. All suites passed.

Round 51 [Wave cleanup](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-51-wave-cleanup)
restores the XP CleanUpWave entry and reset sequence at sound teardown.
All suites passed.

Round 52 [PCM transitions](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-52-pcm-transitions)
shares PCM pause and resume state changes and checks speaker reset
and failed park during DMA. All suites passed.

Round 53 [Archive park](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-53-archive-park)
reuses PCM park on snapshot restore and avoids applying restored
voice gain twice. All suites passed.

Round 54 [CHAIN2 text](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-54-chain2-text)
restores XP dirty-cell traversal and cursor attribute fetch and
removes a duplicate page assignment. All suites passed.

Round 55 [CGA banks](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-55-cga-banks)
verifies both CHAIN2 graphics banks against independent cell and
rectangle expectations. All suites passed.

Round 56 [Dirty alignment](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-56-dirty-alignment)
restores the XP search and paint signatures, retaining one
byte remainder in each dirty record. All suites passed.

Round 57 [Paired scan](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-57-paired-scan)
uses one byte-addressed scan for unaligned EGA and VGA,
including fractional strides. All suites passed.

Round 58 [Split pitch](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-58-split-pitch)
removes three local pitch copies and verifies both
panes independently on all split graphics routes. All suites passed.

Round 59 [Split clamp](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-59-split-clamp)
restores the XP split clamp before converting
the bounded coordinate to display rows. All suites passed.

Round 60 [Wrap bounds](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-60-wrap-bounds)
simplifies the bank-end clear and covers the wrap callback
after a return to linear display. All suites passed.

Round 61 [CHAIN2 marker](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-61-chain2-marker)
verifies the production marker and both ModeX lanes
through BIOS, VGA ports and SAS. All suites passed.

Round 62 [Forward byte](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-62-forward-byte)
removes duplicate forward byte marking and restores
the XP terminal transfer. All suites passed.

Round 63 [Forward moves](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-63-forward-moves)
removes seven more redundant marks and restores XP
terminal calls in CHAIN2 forward moves. All suites passed.

Round 64 [Backward moves](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-64-backward-moves)
removes eight duplicate backward range marks and
corrects the test argument order. All suites passed.

Round 65 [Live arguments](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-65-live-arguments)
restores 24 XP statements and omits twelve
truncated writebacks. Both CPU profiles and all suites passed.

Round 66 [Odd DWORD fills](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-66-odd-dword-fills)
uses one byte displacement and one rotation per
odd DWORD fill. Both profiles and all suites passed.

Round 67 [Fill tails](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-67-fill-tails)
reduces five CHAIN2 tail calculations to one
changed line each. Both CPU profiles and all suites passed.

Round 68 [Copy words](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-68-copy-words)
simplifies empty Copy operations and odd DWORD
assembly. Both CPU profiles and all suites passed.

Round 69 [Copy dispatch](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-69-copy-dispatch)
adds CPU Copy marker and directional RAM
checks. Both profiles and all suites passed.

Round 70 [SAS reach](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-70-sas-reach)
checks the 124 provisional CHAIN2 identities
with isolated reversal and SAS dispatch probes. All suites passed.

Round 71 [Read accumulators](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-71-read-accumulators)
restores seven XP entries and removes frame
clearing. Both CPU profiles and all suites passed.

Round 72 [Mask addresses](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-72-mask-addresses)
restores XP byte loads and four fixed plane
offsets. Both profiles and all suites passed.

Round 73 [Read latches](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-73-read-latches)
restores three XP shifts and checks word and string
latches. Both profiles and all suites passed.

Round 74 [Insertion controls](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-74-insertion-controls)
corrects six isolated restoration controls and verifies Mode 1
strings across all four map selections. No mirror changes.

Round 75 [Upper bytes](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-75-upper-bytes)
simplifies two DWORD insertions and checks unchained GC results
against four physical cells. Both CPU profiles and all suites passed.

Round 76 [Rotate and lanes](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-76-rotate-and-lanes)
verifies three rotate counts and twelve CHAIN4 stores using
guest memory writes. All fifteen adaptations retained.

Round 77 [Invocation storage](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-77-invocation-storage)
compares four storage policies and verifies the slot limit of
each generated entry. The three shared fragments remain unchanged.

Round 78 [BIOS and linkage](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-78-bios-and-linkage)
checks seven BIOS and CPU differences independently and dispatches
the IRQ11 fixture through the production BIOS table.

Round 79 [CPU event state](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-79-cpu-event-state)
shares the original CCPU event map with its executor clients
and removes the calibration forwarding call. Both profiles and
all suites passed.

Round 80 [Halt and withdrawal](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-80-halt-and-withdrawal)
removes the hardware clear forwarding call and reads the local
heartbeat at HLT. IRQ5 withdrawal checked on both profiles.

Round 81 [Operand widths](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-81-operand-widths)
shares first-word translation across four x87 operand decoders.
Both generated zfrsrvd objects match the prior implementation.

Round 82 [Operand observations](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-82-operand-observations)
derives x87 transfer lengths from buffer positions.
Adds explicit monitor coverage of address zero and a mapped word.

Round 83 [Floating point views](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-83-floating-point-views)
restores four XP floating-point reads under a file-local GCC
alias policy. A mixed-format calculation verifies the retained layouts.

Round 84 [Base CPU interface](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-84-base-cpu-interface)
restores the XP base CPU interface and removes the keyboard
override. CPU_40_STYLE still selects the CCPU executor on both profiles.

Round 85 [BIOS and drive status](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-85-bios-and-drive-status)
forms the empty-drive ST3 result once and verifies every
selection byte for absent units. Bound the ROM segment regression.

Round 86 [Synchronous events](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-86-synchronous-events)
removes four synchronous event bindings and verifies
that the delayed keyboard refill survives restore.

Round 87 [Hard disk geometry](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-87-hard-disk-geometry)
removes five archive fields per drive and reconstructs byte
strides from the restored geometry. Both existing snapshots use SCPE.

Round 88 [Keyboard port and IRQ](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-88-keyboard-port-and-irq)
checks the 8042 input strap and acknowledges the PIC after
polling a masked keyboard response. Keep both one-line changes.

Round 89 [Calibration window](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-89-calibration-window)
keeps period state local to the calibrator and discards
old CPU work once at the first timestamp.

Round 90 [Queue conversions](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-90-queue-conversions)
removes two added separators and verifies conversion widths
with queued delays, capture and pending rate changes.

Round 91 [Staged queue ownership](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-91-staged-queue-ownership)
lets XP release partial restore lists and removes the
already overwritten event-state clear.

Round 92 [Period boundaries](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-92-period-boundaries)
uses the validated sample for periodic calibration and
restores the XP ideal-rate product at its proven bound.

Round 93 [PIT interpolation](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-93-pit-interpolation)
restores the XP read condition and uses the existing guess
counter to suppress interpolated wraps.

Round 94 [PIT snapshot state](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-94-pit-snapshot-state)
reuses initialized PIT clocks and drops transient or unused
state from both SCPF snapshots while retaining the live IRQ backlog.

Round 95 [DMA controller contracts](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-95-dma-controller-contracts)
tests channel two through real format and readback and
distinguishes fixed production channels from wider controller contracts.

Round 96 [PIC snapshot state](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-96-pic-snapshot-state)
drops inactive PIC tracking from SCPG and verifies that
withdrawing the final IRQ keeps the processor halted.

Round 97 [RTC and speaker state](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-97-rtc-and-speaker-state)
reuses XP register B conversions and derives PPI gate
history from the saved port. Both existing snapshots now use SCPH.

Round 98 [Queue units and order](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-98-queue-units-and-order)
restores the XP jump scale declaration, derives queue units
on load and retains insertion order across handle wrap.

Round 99 [Floppy sense slots](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-99-floppy-sense-slots)
copies four original FDC sense slots as one byte array and
checks continuation of an incomplete guest SPECIFY command.

Round 100 [InPort button history](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-100-inport-button-history)
derives last latched buttons from status and stores the
InPort registers and saturated movement in their byte widths.

Round 101 [Serial control state](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-101-serial-control-state)
restores serial control flags from the saved line and modem
registers and relies on reset for IRQ routing and flush policy.

Round 102 [Parallel register arrays](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-102-parallel-register-arrays)
copies XP parallel register and phase arrays at byte width and
checks both timed and polled ACK transitions.

Round 103 [Keyboard pending bytes](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-103-keyboard-pending-bytes)
preserves pending keyboard bytes across scan-set changes and
the full ring while removing redundant controller state.

Round 104 [BIOS video apertures](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-104-bios-video-apertures)
verifies the BIOS text-page origins and limits, scroll fallback,
CGA pixel stride and standalone teletype path.

Round 105 [BIOS CHAIN2 writers](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-105-bios-chain2-writers)
checks the CHAIN2 BIOS writers through INT 10h, including
odd page strides, individual plane enables and protected writes.

Round 106 [VGA display mask and writer selection](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-106-vga-display-mask-and-writer-selection)
restores EGA-only GC8 dispatch, saves effective VGA display state
and removes the relocated rotation guard.

Round 107 [VGA cursor and panning](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-107-vga-cursor-and-panning)
restores the XP cursor branches with a one-row height and
whole-register comparison. Tests verify actual split pixels.

Round 108 [VGA register replay](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-108-vga-register-replay)
uses XP register readers, removes duplicate AC storage and
replays the CRTC before restoring V7 write protection.

Round 109 [VGA reset](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-109-vga-reset)
reuses the XP VGA lifecycle and EB protection handler and
removes the duplicate refresh before presentation rebuild.

Round 110 [BIOS DAC width](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-110-bios-dac-width)
resets V7 DAC width during existing BIOS mode setup and restores
the XP default table loader. V86 text height still requires guest reads.

Round 111 [VGA scanout](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-111-vga-scanout)
derives the display chain bit once and restores XP stride and
wrap predicates. Exercise packed mode and CPU odd/even together.

Round 112 [CGA and text](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-112-cga-and-text)
restores XP BIGWIN selection and removes the redundant negative
row test. Preserve cursor and surface handling demonstrated by CRTC writes.

Round 113 [EGA clipping](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-113-ega-clipping)
combines coordinate checks with clipping in all three standard
EGA painters. Keep the source pitch limit and verify both DIB edges.

Round 114 [EGA plane panning](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-114-ega-plane-panning)
scopes the shifted word to one group and tests plane enable
and panning through the attribute controller against a bit oracle.

Round 115 [VGA clipping](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-115-vga-clipping)
removes redundant VGA origin checks and exercises a complete
V7 67h redraw. Recheck remaining source limits separately.

Round 116 [VGA sources](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-116-vga-sources)
removes packed first-row clipping and tests a split before
the first doubled line. Keep the planar source limits.

Round 117 [Host graphics](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-117-host-graphics)
uses the existing VGA port declaration and verifies raw DAC
readback after both palette paths. No change to effective XP totals.

Round 118 [C-VID declarations](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-118-c-vid-declarations)
restores the XP EGA member and removes the unread GDP pointer
assignment. Verify live ring bounds alongside all 39 accessors.

Round 119 [Scan-1 input](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-119-scan-1-input)
checks the private NT imports and both Scan-1 ranges through
the machine event adapter. No mirror change.

Round 120 [PC speaker](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-120-pc-speaker)
restores the XP speaker name without a local macro adjustment.
Select only the required Windows headers for this source and its fixture.

Round 121 [Sound mode reporting](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-121-sound-mode-reporting)
restores XP mode reporting and all eight call sites.
The DSP uses the same executor entry as the peer.

Round 122 [Sound port release](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-122-sound-port-release)
reuses XP DeInstallIoHook and preserves the first close error.
Retry PCM cleanup only on a later termination.

Round 123 [Sound address initialization](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-123-sound-address-initialization)
restores XP InitializeIoAddresses and attachment placement.
Optional MPU ports stay unpublished until MIDI open succeeds.

Round 124 [MIDI status dispatch](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-124-midi-status-dispatch)
restores the XP running status branch and completion check.
The direct sink continues to receive complete MIDI messages.

Round 125 [MIDI SysEx state](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-125-midi-sysex-state)
derives SysEx overflow and saved channel length from existing state.
SCPP removes five bytes from each snapshot.

Round 126 [Sound snapshot counts](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-126-sound-snapshot-counts)
reconstructs MIDI and DMA counts from saved positions.
SCPQ omits six more bytes per image.

Round 127 [DSP rate ownership](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-127-dsp-rate-ownership)
reuses XP WaveFormat for the active sample rate and removes
two private forward declarations.

Round 128 [Paused DMA reads](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-128-paused-dma-reads)
restores both XP void returns and verifies paused DMA
address and count reads.

Round 129 [Final auto deadline](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-129-final-auto-deadline)
checks final auto timing across rearm and verifies
PCM failure after successful enqueue.

Round 130 [Queue ownership](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-130-queue-ownership)
removes duplicate completion and delayed IRQ fields.
SCPR saves 72 bytes per image.

Round 131 [DSP activity](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-131-dsp-activity)
derives DSP activity from the open PCM rate and writes
the consumed cursor directly into the SCPS snapshot.

Round 132 [Sound attachment](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-132-sound-attachment)
omits the mandatory SB attachment byte from SCPT.
Retain the optional MPU identity and pending reply.

Round 133 [MIDI dispatch](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-133-midi-dispatch)
removes duplicate MIDI submission from executor wakes.
Keep the resume path and separate guest reset actions.

Round 134 [DSP command range](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-134-dsp-command-range)
restores the XP header at 36h and uses the original
named endpoints for all five DSP MIDI commands.

Round 135 [MIDI key release](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-135-midi-key-release)
checks note ownership at release and shares the
three-byte replay writer across keys and pedals.

Round 136 [Private MIDI output](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-136-private-midi-output)
returns pending submission to the MIDI module.
Only the running transition and guest parser enter the sender.

Round 137 [PIT trigger](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-137-pit-trigger)
reuses the XP mode decoder and omits unused waveform repetition.

Round 138 [BIOS CHS](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-138-bios-chs)
adds the separately approved large-disk feature. Count all three new sites.

Round 139 [PIT continuation](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-139-pit-continuation)
rebuilds the gate target for a pending one-shot or strobe and drops unused history.

Round 140 [Floppy change](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-140-floppy-change)
preserves the drive change line and head position through media exchange and snapshots.

Round 141 [DMA stride](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-141-dma-stride)
keeps word DMA lane order and the channel-three count port with two shorter loops.

Round 142 [HDD continuation](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-142-hdd-continuation)
restores the active disk transfer and advances to the next sector before an inline callback.

Round 143 [Queue cancellation](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-143-queue-cancellation)
uses the correct units when cancelling the head and restores the XP initial inverse.

Round 144 [WinME floppy change after reset](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-144-winme-floppy-change-after-reset)
releases the previous FDC interrupt on acceptance of a complete command.

Round 145 [Floppy programmed IO](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-145-floppy-programmed-io)
connects non-DMA sector transfers to the existing FDC buffer.

Round 146 [Registered reads](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-146-registered-reads)
verifies the registered read and marker contracts in sevid000 and sevid001.

Round 147 [Registered writes](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-147-registered-writes)
verifies the remaining registered C-VID store and Copy differences.

Round 148 [Live site reconciliation](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-148-live-site-reconciliation)
maps every current U0 site to the S4 ledger and separates guard counts.

Round 149 [Planar row pairs](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-149-planar-row-pairs)
restores the XP planar doubling sequence with whole-row clipping.

Round 150 [MIDI transition](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-150-midi-transition)
removes an unobserved intermediate MIDI state write.

Round 151 [Wrapped event dispatch](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-151-wrapped-event-dispatch)
unlinks the dispatched event by identity after handle wrap.

Round 152 [Archive bounds](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-152-archive-bounds)
Check four signed archive fields once each using the existing unsigned device idiom.

Round 153 [EGA painter clipping](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-153-ega-painter-clipping)
shares one clipping calculation among the low, medium and high resolution EGA painters.

Round 154 [Final convergence](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-154-final-convergence)
records two full scans with no further implementable reduction and the final large five.

Round 155 [Mode 13h pitch](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-155-mode-13h-pitch)
fixes Mode 13h pitch and wrapped paint coordinates. The S3 display TODO is resolved.
