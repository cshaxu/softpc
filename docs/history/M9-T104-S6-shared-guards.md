# M9 T104 S6 Shared Lib coverage and guards

Owner accepted and closed S6 through P5 acdb5d87.

## Scope

| Field | Required record |
| --- | --- |
| Identifier Mode | Owner-Reopen |
| Admission And Approval | Owner explicitly reopens T104 for independent peer unit cases missing after S5. |
| Objective | P3 include and fixture ownership, P4 link boundaries, P5 size and external vocabulary across shared production and tests. |
| Non-goals | No synchronous freeze, mirror, App or sibling changes. |
| Reference Baseline | dae0d50a and read-only NTVDM64 75b18dc47. |
| Candidate Proposal | [Shared Lib regressions](M9-T104-shared-component-simplification-proposal.md#s6-shared-lib-unit-coverage) |
| Files And ABI Surface | Shared validators, fixture inputs, tests, manifests and x86 publications. No ABI change. |
| Applicable Rules | Execution, documentation, architecture and coding rules, system architecture and source layout. |
| Verification | Positive and negative probes, full cached x86 build, timestamp check, units, integrations, checks and matching publications. |
| Expected Markers | Reject demonstrated violations while preserving legitimate inward and same-owner dependencies. |
| Asset Needs | build/t104-s6 logs, exit status and publication staging, one hour maximum, 15 minutes without progress. |
| Reporting Requirements | Report coverage, changed lines and separate scalar policy findings. |
| Stop Conditions | Investigate any behavioral discrepancy before changing scope. |
| Exit Criteria | Check all eight trees and verify the x86 release. |
| Original Owner Request | 同意，请你正确引入我们单元测试。同步冻结这个待会再说。重开T104，准入新S。只允许 src/lib/types/scalar.h 使用固定标量。请你帮我实施！类似的门禁检查还有哪些缺口？所有这些高优先级门禁一起做好。中低的也要一起做了，加P。 |
| Similar-Issue Sweep | Check platform headers, fixtures, other components and test boundary exclusions. |

P1 extends three existing C tests (+13/-2) and refreshes the test manifest.
Windows x86 passed three repetitions per target, 185 units and 17 checks.
The cleanup selftest needed a rerun outside the sandbox for directory links.
The scalar audit found two direct uintptr_t casts in types_interface.h.
No production or package change.

P2 removed both redundant casts (+2/-2). A whole-token scan of the 148
shared production and 101 test C/H files found only the ten aliases in
scalar.h. All four source verifiers rejected raw uint32_t and accepted
lib_u32. The test verifier rejected raw least-width types in all four
trees, including a separate fixture probe. P3 through P5 address the remaining
boundary findings. Windows x86 passed the cached build, repeat build,
stale package rejection, 185 units, 15 integrations and 17 checks.
Both publications match SHA-256
`6045505c0561abaa1b7e528389ea877412aa4e438ea99efb24be3478a9e82020`.

P3 checked literal includes, private implementation ownership and fixture
boundaries. Four negative inputs became .in templates. Same-owner white-box
units and same-layer integration composition remain covered. Cached x86
build, repeat build, stale EXE rejection, 185 units, 15 integrations and
17 checks passed. Both publications matched SHA-256
828e7f3cf96b2c6621b417e612fcdf2c859bdfb3aa8544d9ee93989fc76f6759.

P4 checks direct and expanded test links with a common layer policy.
Mixed case, quoted targets, App links and indirect references have controls.
Cached x86 build, repeat build, stale EXE rejection, 185 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
1f7a200e60863d266e28aaefb2c82a64ee728768ade6444fad2269601fe483e0.

P5 adds size_t to scalar ownership and shares external vocabulary checks
between three portable layers and all four shared test trees.
Native tests can select a platform. MEM_COMMIT is rejected while assembler
addressing modes such as MEM_BX_SI remain valid. Across 148 production and
97 test C/H files only scalar.h declares the 11 raw aliases. All eight
manifest sets match. No product C or ABI changed in P3 through P5.
The first compact_console run showed ipause instead of pause. The unchanged
package passed three consecutive repeats and the full integration rerun.
The origin of the extra input is undetermined.
Cached x86 build, repeat build, stale EXE rejection, 185 units, 15 integrations
and 17 checks passed. Both publications match SHA-256
09845518a2a28382d5a3d9684e03ab3578ff8a10d9d1a36eb7f9854e08f68ed1.
