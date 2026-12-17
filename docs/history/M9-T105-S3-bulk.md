# T105 S3 accepted at fb407d8e

## M9 T105 S3 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved all six steps and continuous execution. |
| Objective | Restore XP outside production C-VID dispatch and verify through SAS. |
| Non-goals | No alternate paths, peer writes, unsupported build changes or guest media edits. |
| Reference Baseline | 85482e6e, XP SP1 a2f6d7c93 and peer f031dc7d47. |
| Candidate Proposal | [Production mirror](M9-T105-production-mirror-proposal.md) |
| Files And ABI Surface | Seven adaptation templates, unit tests, source gates and hashes. |
| Applicable Rules | Execution, coding, architecture, documentation, source layout and UI. |
| Verification | Reconcile all S1 candidates, test read, move, fill and dirty behavior. Full cached x86 build twice, stale control, units, checks, integrations and both publications. |
| Expected Markers | Stable production behavior on SPC386 and SPC486, traceable U0 counts. |
| Asset Needs | Executor owns build/t105-s3 logs, exit status and probes, 2 GiB, one hour per job, 15 minutes idle. |
| Reporting Requirements | XP sites and lines, peer differences, non-mirror size, complexity and test results. |
| Stop Conditions | Investigate any scalar loss or unexpected peer divergence. |
| Exit Criteria | Review actual diff, verify large delivery, commit and push. |
| Original Owner Request | 没有生产接入的代码统一恢复xp原样。 好 就按你的建议来 自行设定目标持续执行 |
| Similar-Issue Sweep | Check both profiles, indirect consumers, test-only assumptions and analogous registrations. |

Previous step [review](../history/M9-T105-S2-scalar.md).

## Delivery

S3 P1 [bulk evidence](../etc/evidence/softpc/m9-t105-bulk.md).
Restored 186 XP intervals without formatting the original bytes.
Effective 628 sites / 3923 lines. No new supported path.
Cached x86 build, repeat, stale control, dual profile VGA and CHAIN2,
185 units, 17 checks and 15 integrations passed.
Both publications match SHA-256
0f2a8866c541fdb506882f07ace257ccc30a01272a85bbf964bd4ba296b23d5d.
