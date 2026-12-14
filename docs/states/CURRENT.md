# Project Status

## Current Work

M9 T104 S7 P2 asynchronous Window acknowledgement is verified.

## M9 T104 S7 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner closed S6, admitted S7 and approved P2 after the P1 audit. |
| Objective | Add one asynchronous FIFO acknowledgement with no payload or new runtime state. Merge unfreeze handling, use terminal sink failure and isolate ACK tests. |
| Non-goals | No synchronous wait in Lib, new sink, per-frame event, application, mirror or peer changes. |
| Reference Baseline | acdb5d87 Windows x86, P2 against 26c6c68d. |
| Candidate Proposal | [Window acknowledgement](../proposals/m9-shared-component-simplification.md#s7-asynchronous-window-acknowledgement) |
| Files And ABI Surface | Append a KVM event, one Window function and a private control. Extend Lib tests and manifests. |
| Applicable Rules | Execution, documentation, architecture and coding rules, system architecture, source layout and UI. |
| Verification | FIFO, frozen delivery, frame consumption, failure, STOP, native modal loops, cached builds, stale package, units, integrations and checks. |
| Expected Markers | Exactly one event at a successful request boundary. No unsolicited ACK. |
| Asset Needs | P2 owns build/t104-s7 logs and publication staging for one hour, stop after 15 minutes without progress. |
| Reporting Requirements | Report source size, complexity, test results and both x86 publications. |
| Stop Conditions | Investigate out-of-order, lost or spurious delivery before publication. |
| Exit Criteria | Full Windows x86 regression, verified publications, clean build, commit and push. |
| Original Owner Request | 好，收口S6，准入T104 S7，按照这个方案实施公共Lib的纯异步ACK，保持架构统一、代码极简、圈复杂度最低。NTVDM64先不动，老规矩softpc大五件套。好，批准S7追加P2，实施这两处生产代码精简和ACK测试解耦，保持架构统一、代码极简，老规矩大五件套。 |
| Similar-Issue Sweep | Check control admission, frame failure, reentry, hotkey delivery and retirement. Only Window owns ACK, no current product callers. |

P1 uses the existing Window FIFO, frame consumer and normalized sink.
No new storage or peer change. Git numstat against acdb5d87 for C/H files
gives five production paths +21/-3 (net +18), three tests +50/-8 (net +42).
Changed-file CCN is 385 to 388 (peak 76 unchanged). The new entry scores 1,
consume_mailboxes 26 to 28. Tests score 433 to 442 (peak 123 to 129).
Both input callbacks gain one decision, surface damage gains one and
capture main gains six from compound assertions.
Capacity, capture and native modal tests each passed three repeats.
Isolated reentrant ACK delivery passed. Early and omitted delivery
failed the pixel and event-count controls respectively.
Cached x86 build, repeat build, stale EXE rejection, 185 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
c28c8c6e0f20f69d42d30285815046d4eac2bad9e72e4a3eb71c51045c54318f.

P2 combines focus and blink restoration on unfreeze. Terminal sink
failure already stops the FIFO. ACK tests now observe each fixture through
its own input context and exercise reentry and sink rejection. No ABI or
dependency changes. Git numstat against 26c6c68d gives component.c +5/-7
(net -2), capture contract +125/-74 (net +51), with both manifests updated.
CCN for consume_mailboxes fell from 28 to 25, file 358 to 355, peak 76.
Capture main fell from 129 to 113, surface damage 45 to 44. Freeze, setup
and dispatch checks score 8, 1 and 1. Test file 389 to 382, peak 129 to 113.
The S7 production set totals 385, equal to the S6 baseline.
Three ACK tests passed three repeats each. Moving dispatch earlier in an
isolated build passed. Early, missing and duplicate ACK variants failed
their expected assertions.
Cached x86 build, repeat build, stale EXE rejection, 185 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
adf7ce16c66971b970f6b07223c85f3a573d8d9a7ab374ac08f078102aa92e17.

## Current Technical Baseline

T104 remains open after the [S1 to S5 audit](../history/M9-T104-completion-audit.md)
and [S6 acceptance](../history/M9-T104-S6-shared-guards.md) at acdb5d87.
The [XP ledger](../etc/evidence/softpc/m9-t102-s4-rounds.md#round-155-mode-13h-pitch)
remains at 818 effective sites and 4952 lines in 84 paths.

## Recent M9 Closures

| Task | Closure |
| --- | --- |
| T103 | [Completion audit](../history/M9-T103-completion-audit.md) through S4 P7 at 39dd22cd. |
| T102 | [Completion audit](../history/M9-T102-completion-audit.md) through S4 P155 at d4a32426. |
| T101 | [Completion audit](../history/M9-T101-completion-audit.md) through S16 at a4783b2b. |
| T100 | [Completion audit](../history/M9-T100-completion-audit.md) through P58 at 9c90597b. |

## Recent Governance

- [Td S26 records review](../history/M9-Td-S26-record-reconciliation.md) is closed.
- [Td S25 maintenance script migration](../history/M9-Td-S25-maintenance-script-migration.md) is accepted and closed.
- [Td S24 README refresh](../history/M9-Td-S24-readme-refresh.md) is closed.
- [Td S23 timestamp governance](../history/M9-Td-S23-build-timestamp.md) is closed.
