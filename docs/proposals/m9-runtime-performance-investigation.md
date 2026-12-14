# Runtime performance and architecture optimization

The owner expanded the queued investigation to include architecture as
an independent objective. [Current](../states/CURRENT.md) identifies the
one active step. Preserve the x86 release and both guest CPU profiles.

## S1 structure review

> 好。先说S1目标，不管性能。我要你看的是代码结构。非公共组件、非镜像代码的部分，请你按照dir文件顺序，审计每个文件的cyclomatic复杂度、防御性编程、特判，并一一消除。每个P提交批量处理10个文件；如果必要，允许跨文件修复；允许修改文件名和文件位置，允许合理合并/拆分组件。每一个P提交，要求跑通大五件套。
>
> 请你自行设定目标完整执行S1，做到每个范围内的文件都得到有效覆盖和修复。

> 纠正你的说法，我要的不是“极简修复”，而是“修复后极简”。新的P2去审计和继续深刻简化P1的成果。
>
> 要求实现文件结构和代码结构的简化，最好能减少代码行数，在正确的前提下让逻辑和代码极简、统一。能统一的路径统一（入口和出口统一，中间可以根据条件判断，等）。正确的封装和解耦合这些。

Review ownership, dependencies and the resulting structure across functions
and components. Prefer one path for one operation. Preserve distinct contracts.
P2 rechecks P1 in depth. P3 resumes at file 11 and P15 covers the last four.
Shared edits require separate approval. No new XP differences are allowed.
Document any independently verified removal of existing mirror differences.

[File dispositions](../etc/evidence/softpc/m9-t103-s1-files.tsv) follow
git ls-tree -r --name-only 6bee2520 for src/app-softpc, test/app-softpc
and test/integration/app-softpc, excluding only src/app-softpc/softpc.new.
The 134 paths include the owned tests of mirror behavior. Preserve the
original order after moves. Follow new paths to their receivers.
Use Lizard 1.26.1 analyze_source_code on complete unpreprocessed C and
headers as in T102. Triples are function count / sum CCN / maximum CCN.
Zero functions does not excuse review of macros and declarations. Inspect
resource and build inputs directly. Avoid moving decisions into macros or
splitting functions just to change a score. The final audit reconciles
all paths and every cross-batch change against the admission tree.

## S2 test and tool review

Freeze Git tree order at f876d165 under test and tools. Exclude the four
shared component test trees except integration cases. Inspect shared
integration tests and the common template renderer without changing them.
Include test registration, negative controls, mirror-unit fixtures and
documentation alongside executable cases. Review ten primary paths per
batch and nine in the last. Inspect any successor in its introducing batch.
Preserve independent expectations and meaningful failure distinctions.
Report function CCN separately from script decision counts and track
cross-file effects in the batch evidence.

## S3 three-way mirror review

> 收口S2、准入S3，审计本项目和NTVDM64的softpc.new 和 mvdm-templates 的重合部分的diff，找出双方修复是否值得统一、消除、恢复或引入。以本项目的dir文件顺序执行审计和整理；自行设定目标连续执行，每一轮（10个文件）给我一次对比汇报和处理结果；每一轮跑小五件套，每10轮跑大五件套）

Inventory every matching path including guest ROMs. Compare both products
with the fixed XP baseline, using original versus new for templates.
Review shared changes for convergence or removal and one-sided changes
for restoration or adoption. Distinguish host boundaries from common
device behavior. Record recommendations only, without changing either
implementation or making either external checkout a build dependency.

## S4 guest execution investigation

> 好，收口S3，保持T103开放。接下来S4，我要你开始做性能优化调查，看看怎样可以让我们虚拟机跑得更快。

Measure the released instruction path first. Use the same guest work and
CPU profile in each comparison. Keep mouse refresh in the presentation
investigation. Distinguish measured local effects from desktop hypotheses.

The owner approved the first measured change for large delivery. Skip
empty dispatch using the existing pending query. Keep the clock and wake
exchanges in order and preserve the HLT event and executor callbacks.

P3 checks the executor's existing debug binding at the CPU call sites.
Preserve active trace and watch events and verify wake ordering on both
CPU profiles. Compare equal guest work with no debugger attached.

P4 restores private binding ownership. Compare the P2 interface with
P3 and a narrow link-time optimization of the three translation units.
Verify instruction-boundary wake behavior independently of inlining.
Report source size, decision counts and equal-work throughput together.

P5 tests masked IRQ quick execution against normal throughput and
instruction fetch after map changes and IP wrap. Keep the original
dispatch when no candidate passes both correctness and performance.

P6 measures physical access, effective address calculation and TLB
hits and misses. Check both CPU profiles against fixed guest work and
verify cross-page reads and writes through distinct physical frames.

## Later performance questions and acceptance

Follow an operation from its producer to its final consumer. Identify who
may change state, which thread owns each buffer, what triggers work, and
where a value is converted or copied. Check both normal operation and
shutdown, cancellation or failure. Map each proposed simplification to
the call sites and tests that would replace or retain the current behavior.

A performance change needs a repeatable improvement against the same
workload, including the cost it moves to other threads. An architecture
change can stand on its own if it removes a demonstrated duplicate owner,
unnecessary handoff, representation or dependency and preserves behavior
without a reproducible slowdown. Show the old and new paths, measured
variance, and a before/after count appropriate to the change. Record a
no-change result when evidence is inconclusive. Moving code between
layers or reducing line count alone does not establish either benefit.

## Proposed sequence

| Step | Investigation | Evidence |
| --- | --- | --- |
| S1 | Audit owned code in directory order and remove redundant control flow. | Per-file reasoning, measured complexity and full regression per batch. |
| S2 | Review owned tests, all integration cases and tools in directory order. | Per-file reasoning, complexity and full qualification per batch. |
| S3 | Audit overlapping SoftPC and NTVDM64 mirrors against XP. | Ordered comparison and disposition, small delivery per ten changed files and large every tenth round. |
| S4 | Investigate guest execution throughput. | Repeat fixed workloads and isolate costs in private comparisons. |
| S5 | Follow mouse refresh, cursor composition, frame preparation, exchange, conversion and display. | Count bytes copied and frames produced, replaced and presented. Verify pixels, frame lifetime and shutdown. |
| S6 | Separate snapshot capture, media hashing, overlay reads, validation and restore. | Time stages and count bytes read. Preserve media identity checks, rollback and restored guest state. |
| S7 | Recheck selected changes together and review component boundaries. | Repeat the baseline, reconcile retained paths and regressions, and run full qualification. |

Establish a repeatable baseline for each later performance investigation. Preserve one machine
executor and the existing public component contracts during measurement.
Do not assume a process split, a new frame format or a snapshot migration.
Use the [architecture map](../design/ARCHITECTURE.md) and the
[T102 audit](../history/M9-T102-completion-audit.md) to distinguish a
genuine runtime cost from a necessary device or ownership boundary.

## Completed work

T100 already covered [frame conversion and executor reads](../etc/evidence/softpc/m9-t100-s16-runtime-simplification.md),
[snapshot observation](../history/M9-T100-S18-snapshot-observation.md)
and [Win95 256-colour C-VID storage](../history/M9-T100-S20-cvid-local-storage.md).
The [historical measurements](../history/M9-T100-runtime-performance-evidence.md#measured-stack-array-candidate)
apply to the sampled workload. The three sinit units followed in da2cf240.
