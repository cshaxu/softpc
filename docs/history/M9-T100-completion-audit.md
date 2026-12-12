# M9 T100 completion audit

Owner direction on 2026-12-11

> 收口本S和本T。准入一个新的T任务，目标是减小和XP之间的镜像diff。它的S1目标是停止x64编译；仅发布x86版本 "softpc32.exe"

The [original request](../proposals/m9-xp-mirror-original-first-audit.md)
called for directory-order review against XP, restoration of nonsemantic
differences and evidence for necessary behavior. S1-S4 produced the
decision records. S5-S22 addressed the admitted runtime and tooling work.
S23 delivered further reductions with the entire path inventory at P58.
The owner closes the delivered scope and carries the remaining proof
obligations into T101. Historical open labels below describe earlier
checkpoints. S19 ends as investigation only. The S21 delivery is included
in this task closure without claiming a separate acceptance experiment.

| Step | Disposition and evidence |
| --- | --- |
| [S1](M9-T100-S1-original-first-audit.md) | Original-first file audit |
| [S2](M9-T100-S2-candidate-review.md) | Candidate adjudication |
| [S3](M9-T100-S3-mirror-review.md) | Mirror review |
| [S4](M9-T100-S4-ordered-mirror-audit.md) | Ordered XP audit |
| [S5](M9-T100-S5-compat-simplification.md) | Compat simplification |
| [S6](M9-T100-S6-monitor-arguments.md) | Monitor arguments |
| [S7](M9-T100-S7-shared-import.md) | Shared component import |
| [S8](M9-T100-S8-coupling-audit.md) | Coupling audit only |
| [S9](M9-T100-S9-video-dispatch-read-masks.md) | Video dispatch and read masks |
| [S10](M9-T100-S10-win101-command.md) | Windows 1 COMMAND investigation |
| [S11](M9-T100-S11-default-dac-width.md) | Default DAC width |
| [S12](M9-T100-S12-build-test-publication-tools.md) | Build and publication tools |
| [S13](M9-T100-S13-spc486.md) | SPC486 production profile |
| [S14](M9-T100-S14-test-layout.md) | Test ownership |
| [S15](M9-T100-S15-tss-stack-pointer.md) | TSS stack pointer |
| [S16](M9-T100-S16-runtime-simplification.md) | Runtime simplification |
| [S17](M9-T100-S17-win98-startup.md) | Win98 investigation, broader timing repair declined |
| [S18](M9-T100-S18-snapshot-observation.md) | Demand-bound snapshot observation |
| [S19](M9-T100-S19-desktop-startup-investigation.md) | Startup investigation ended with cause unresolved |
| [S20](M9-T100-S20-cvid-local-storage.md) | C-VID local storage including its later supplement |
| [S21](M9-T100-S21-xp-calibration.md) | XP calibration delivered, 408 cases passed |
| [S22](M9-T100-S22-threeway-mirror-audit.md) | Three-way audit and MIDI snapshot acceptance |
| [S23](M9-T100-S23-reduction.md) | XP reduction through P58, outstanding necessity proofs transferred |

At 9c90597b both cached builds, 364 units, 30 gates and 30 integrations
passed. Rebuild timestamp controls and published digests matched. The
P58 delta was seven production files, +16/-40 and no test changes. The
whole task interval ac9d8dc8..9c90597b covers 338 src/test files,
+12557/-11945, net +612 using git diff --shortstat. This is separate
from the [XP metric](M9-T100-S23-reduction.md). The existing Console
startup issue stays in TODO. The separate Td S25 is unaffected.
