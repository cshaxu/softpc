# M9 T100 S20 Retained Delivery

Owner accepts and closes S20 P1 at 27146290 on 2026-12-11:
"S20记得完成收口，因为验收通过。然后S21开始执行，请你自行设定合理目标来做". The [delivery evidence](../proposals/m9-runtime-performance-investigation.md#delivery)
remains authoritative for its results.

## Retained S20 admission (not active)

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner: "批准在主工作树中实施." Explicit approval of the measured 31-file mirror stack-array design. |
| Objective | Remove per-rule LocalIUH heap allocation through invocation-owned arrays while preserving original device and continuation semantics. |
| Non-goals | No allocator pool, new ABI, runtime branch, shared-package change, guest/INI mutation, Computer Use or unrelated S19 repair. |
| Reference Baseline | ca0f063e; production 7d02b783. |
| Candidate Proposal | [Measured candidate](../proposals/m9-runtime-performance-investigation.md#measured-stack-array-candidate). |
| Files And ABI Surface | 31 sevid files, mirror manifest, source regression gate and task documentation; no public ABI change. |
| Applicable Rules | Execution, architecture, coding, documentation and source/research policy; owner-admitted mirror performance boundary. |
| Verification | Source equivalence to measured candidate, static negative controls, dual focused/full background and isolated native/package regression, binary/hash publication checks. |
| Expected Markers | 981 heap lifetimes removed, original save/restore and exact calloc zeroing retained, bounded per-file arrays, unchanged device test results. |
| Asset Needs | Own build/t100-s20; two-hour budget, fifteen-minute no-progress review, 2 GiB; preserve other investigations and original assets. |
| Reporting Requirements | Actual production/test/mirror diff, focused/full results and limitations, both EXEs, commit and push. |
| Stop Conditions | No expansion into renderer/device algorithms or new allocator; no unrelated media/config changes. |
| Exit Criteria | Qualified dual publication and independent P commit/push; await owner acceptance, keep T100 open. |
| Original Owner Request | "批准在主工作树中实施." |
| Similar-Issue Sweep | All 31 generated sevid files and 981 LocalIUH lifetimes; enforce capacity, zeroing and removal of heap routes. |

S19 admission is retained in [its investigation record](../history/M9-T100-S19-desktop-startup-investigation.md); no closure is implied.


## Closure review

Owner acceptance follows the delivered dual publication, 408 distinct passing
cases and actual 31-file review recorded in the linked evidence. No new runtime
change is included in closure. S20 task scratch was retired by its executor;
S19 retained research inputs and S21 scratch are not S20 cleanup targets. T100
remains open, S21 is active research, and S19 is not implicitly closed.
