# Project Status

## Current Work

M9 T102 S1 is verified and awaits owner review.

## M9 T102 S1 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | New |
| Admission And Approval | Owner authorized the symbolic call after preprocessing confirms its value. |
| Objective | Use the CCPU hardware interrupt enum and exercise host delivery on both guest profiles. |
| Non-goals | No mirror, ABI, build definition, configuration or media edits. |
| Reference Baseline | 692f23d0, i386 Release. |
| Candidate Proposal | [Hardware acknowledgement](../proposals/m9-hardware-acknowledgement.md) |
| Files And ABI Surface | Compat platform.c and cpu_profile_smoke.c, existing host_set_hw_int interface. |
| Applicable Rules | Execution, architecture, coding and documentation. |
| Verification | Preprocess every host implementation, run both CPU profile tests and IRQ, cached x86 build twice, stale timestamp rejection, publication, unit and checks. |
| Expected Markers | Enum 2, one acknowledgement, no dispatch for -1, exact dispatch for 0 and 255, request consumed. |
| Asset Needs | S1 owns build/t102-s1 and publish-transaction. Logged jobs with exit codes, one hour, 15 minutes idle, 1 GiB. |
| Reporting Requirements | Macro scope, test results, release identity and source diff. |
| Stop Conditions | Conflicting active enum, unexpected dispatch or unrelated edits to owned paths. |
| Exit Criteria | Verified small five and owner review. |
| Original Owner Request | 若所有支持配置的预处理结果均确认 CPU_HW_INT 正确解析为 cpuint_c.h 的枚举值 2，请直接恢复符号引用。 |
| Similar-Issue Sweep | Inspect numeric CPU_INT_TYPE casts and interrupt calls in production and tests. |

## Current Technical Baseline

T102 S1 x86 release, both SPC386 and SPC486 guest profiles.
The four focused tests, 182 units and 16 checks passed. See the
[ordinary comparison](../etc/evidence/softpc/m9-t101-s16-controls.tsv) and
[template union](../etc/evidence/softpc/m9-t101-s15-templates.tsv).
Count enabled ordinary bodies and all template bytes once, excluding expanded C.
480 paths, 89 different, +3547/-3739 in 903 U0 and 615 U3.

## Recent M9 Closures

| Task | Closure |
| --- | --- |
| T101 | [Completion audit](../history/M9-T101-completion-audit.md) through S16 at a4783b2b. |
| T100 | [Completion audit](../history/M9-T100-completion-audit.md) through P58 at 9c90597b. |
| T99 | [Completion audit](../history/M9-T99-completion-audit.md). |

## Recent Governance

- [Td S26 records review](../history/M9-Td-S26-record-reconciliation.md) is closed.
- [Td S25 maintenance script migration](../history/M9-Td-S25-maintenance-script-migration.md) is accepted and closed.
- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.
- [Td S23 timestamp governance](../history/M9-Td-S23-build-timestamp.md) is closed.
