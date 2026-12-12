# M9 T101 completion audit

Owner objective from the [proposal](../proposals/m9-x86-xp-reduction.md)

> 收口本S和本T。准入一个新的T任务，目标是减小和XP之间的镜像diff。它的S1目标是停止x64编译；仅发布x86版本 "softpc32.exe"

The owner subsequently authorized the sequence through S16. The following
review covers the pushed tree at a4783b2b. The final product is i386 only,
with both guest CPU profiles. The template renderer and original templates
remain independent of the two reference checkouts.

| Step | Delivered work and evidence |
| --- | --- |
| [S1](M9-T101-S1-x86.md) | f94d0bbc removed x64 configuration and publication. |
| [S2](M9-T101-S2-x86.md) | 21ce93d7 and b0fabf53 restored native x86 access and corrected the enabled metric. |
| [S3](M9-T101-S3-reduction.md) | 5fb0e0fb closed four rounds of neutral restorations after qualification. |
| [S4](M9-T101-S4-reduction.md) | 96dbf7f5 reconciled the 476 physical input paths, 2991 points and 10351 lines. |
| [S5](M9-T101-S5-cvid-templates.md) | 7f6580ad closed the 34-unit template migration, with identical expansion. |
| [S6](M9-T101-S6-joint-review.md) | 66250fae closed the joint review of C-VID frames, addressing and widths. |
| [S7](M9-T101-S7-product-evidence.md) | 9e4870da closed annotation cleanup, SCP9 migration and plane comparisons. |
| [S8](M9-T101-S8-point-controls.md) | 01e07bd8 completed rule controls and CHAIN4 mask comparison. |
| [S9](M9-T101-S9-copy-count.md) | 6e7de3da preserved forward and backward odd video copy counts. |
| [S10](M9-T101-S10-point-review.md) | e19ec673 reviewed 260 display and hardware points, restored one. |
| [S11](M9-T101-S11-point-review.md) | a5723927 reviewed 160 CPU and ABI points, retained all. |
| [S12](M9-T101-S12-point-review.md) | e48f0199 reviewed 57 snapshot points and checked the guest DMA result. |
| [S13](M9-T101-S13-point-review.md) | e435dc2c reviewed 118 audio and timing points, restored two. |
| [S14](M9-T101-S14-point-review.md) | 3de10d65 rejected 16 unsupported XP subset reversions. |
| [S15](M9-T101-S15-point-review.md) | 12d866d8 reviewed 299 template points, restored four. |
| [S16](../proposals/m9-x86-xp-reduction.md#s16-three-way-qualification) | a4783b2b reconciled every frozen ID, the peer intersection and final release. |

## Accounting and boundaries

Use git diff --numstat 6e7de3da a4783b2b for the final sequence.
Three ordinary files (+4/-4) and one adapted template (+4/-4) change
source. The guest DMA assertion adds six lines and the template hash
gate changes one line (+1/-1). No duplicate backend, snapshot schema
or alternate build path was introduced in S10–S16. The full T uses
8cd05142 as parent. Git diff --shortstat over src reports 133 paths
+151322/-28998, including original and adapted template material.
The test tree has 11 paths +279/-141. These figures measure tracked
text, not mirror convergence.

From S1 to S4 the physical enabled metric fell from 16205 points and
48211 lines to 2991 and 10351. S5 changed representation, accounting
for 1921 points and 2728 lines without changing any expanded byte.
From S5 to S16 the template-based total went from 1070 and 7623 to
903 and 7286. The final sequence alone eliminated seven points and
16 lines. [Ordinary files](../etc/evidence/softpc/m9-t101-s16-controls.tsv)
and [templates](../etc/evidence/softpc/m9-t101-s15-templates.tsv) are
disjoint. Individual observations include static contracts and historical
controls as well as negative experiments. They do not prove every remaining
line independently indispensable.

## Release and disposition

Cached x86 build twice, stale stamp rejection and verified publication.
182 unit tests, 16 checks, seven background integrations and eight desktop
or native audio integrations passed on the first S16 run.
Published SHA-256
`74bfb0a64589c10fe00ec6311b1d356439669d55351afdc894e03161c8362ed7`.
The independently distributed Win95 executable matched. No INI changes.

The [Queue](../states/QUEUE.md) keeps the separate performance candidate
and Td S25 acceptance. The [TODO](../states/TODO.md) retains Console
startup and guest desktop investigations. Neither is a T101 admission.
The peer can independently verify the four latch-mode reversions. This
task did not modify or qualify the peer. No further T101 step is active.
