# Project Status

## Current Work

M9 T106 S3 implements the [measured linear RAM transfer](../history/M9-T106-S2-measurement.md).

## M9 T106 S3 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved the S2 large-copy recommendation. |
| Objective | Batch linear SAS RAM transfers within each mapped page and retain XP byte semantics. |
| Non-goals | No physical block, controller, rendering, host service, guest image or peer changes. |
| Reference Baseline | d8aff7da, XP SP1 a2f6d7c93. |
| Candidate Proposal | [Peer mirror review](../proposals/m9-peer-mirror-review.md) |
| Files And ABI Surface | ccpusas4.c, BIOS access tests, reviewed digest, evidence and x86 publications. No public ABI change. |
| Applicable Rules | Execution, documentation, architecture and coding. |
| Verification | Both CPU profiles, BIOS fallback, pages, alias and devices. Repeat Me overlays. Full cached x86 builds, stale control, units, checks and integrations. |
| Expected Markers | One translation per failed byte, correct memory, repeatable large-copy gain. |
| Asset Needs | Executor owns build/t106-s3, 4 GiB, one hour per job, ten minutes without progress, named logs and exit files. Use disposable copies and fresh overlays only. |
| Reporting Requirements | Report XP intervals, code and test changes, paired timings and release proofs. |
| Stop Conditions | No publication on regression or inconclusive large-copy results. |
| Exit Criteria | Validate, publish, commit and push. Keep task open for owner review. |
| Original Owner Request | 批准此项 |
| Similar-Issue Sweep | Audit load, store, no-check aliases, A20, mapping failures, overlap and non-RAM dispatch. |

## Delivery

S3 P1 delivered for owner review. Two full cached x86 builds, stale
timestamp rejection, 185 units, 17 checks, 15 integrations and both
publications passed. T106 and S3 remain open.

## Current Technical Baseline

T105 closed through S6 P1 at 73415699. T106 S3 P1 adds five sites
and 76 lines to that effective XP baseline, reaching 627 sites and
3977 lines. See [S3 measurements and verification](../etc/evidence/softpc/m9-t106-s3-sas.md).

## Recent M9 Closures

| Task | Closure |
| --- | --- |
| T105 | [Completion audit](../history/M9-T105-completion-audit.md) |
| T104 | [Completion audit](../history/M9-T104-completion-audit.md) |
| T103 | [Completion audit](../history/M9-T103-completion-audit.md) through S4 P7 at 39dd22cd. |
| T102 | [Completion audit](../history/M9-T102-completion-audit.md) through S4 P155 at d4a32426. |
| T101 | [Completion audit](../history/M9-T101-completion-audit.md) through S16 at a4783b2b. |
| T100 | [Completion audit](../history/M9-T100-completion-audit.md) through P58 at 9c90597b. |

## Recent Governance

- [Td S28](../history/M9-Td-S28-production.md) accepted and closed.

- [Td S26 records review](../history/M9-Td-S26-record-reconciliation.md) is closed.
- [Td S25 maintenance script migration](../history/M9-Td-S25-maintenance-script-migration.md) is accepted and closed.
- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.
- [Td S23 timestamp governance](../history/M9-Td-S23-build-timestamp.md) is closed.
