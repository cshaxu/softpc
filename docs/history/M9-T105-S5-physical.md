# T105 S5 accepted at 1fb51c6c

## M9 T105 S5 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved all six steps and continuous execution. |
| Objective | Audit ordinary mirror U0 sites in directory order in groups of ten and restore unselected paths. |
| Non-goals | No alternate paths, peer writes, unsupported build changes or guest media edits. |
| Reference Baseline | 5645507f, XP SP1 a2f6d7c93 and peer f031dc7d47. |
| Candidate Proposal | [Production mirror](M9-T105-production-mirror-proposal.md) |
| Files And ABI Surface | Physical source mirror, relevant checks, test coverage and reviewed identities. |
| Applicable Rules | Execution, coding, architecture, documentation, source layout and UI. |
| Verification | Check linked consumers and byte DMA, compare against pinned XP and peer. Full cached x86 build twice, stale control, units, checks, integrations and both publications. |
| Expected Markers | Stable production behavior on SPC386 and SPC486, traceable U0 counts. |
| Asset Needs | Executor owns build/t105-s5 logs, exit status and probes, 2 GiB, one hour per job, 15 minutes idle. |
| Reporting Requirements | XP sites and lines, peer differences, non-mirror size, complexity and test results. |
| Stop Conditions | Investigate any regression on a supported path or ABI. |
| Exit Criteria | Review actual diff, verify large delivery, commit and push. |
| Original Owner Request | 没有生产接入的代码统一恢复xp原样。 好 就按你的建议来 自行设定目标持续执行 |
| Similar-Issue Sweep | Check both profiles, indirect consumers, test-only assumptions and analogous registrations. |

Previous step [review](../history/M9-T105-S4-text.md).

## Delivery

S5 P1. [Eight batches](../etc/evidence/softpc/m9-t105-physical.md)
reviewed 558 ordinary points in 71 files. Eight restored, one narrowed.
Effective 622 / 3901 (-8 / -26). No ABI change outside private DMA
helpers. Both CPU links passed focused controls. Repeated cached x86 build,
stale control, 185 units, 17 checks and 15 integrations passed.
Both publications match SHA-256
c7a53a7a6ea436cd32c2bafc4ec0f2c922516d068a9061059b33cedb4b20bb32.
