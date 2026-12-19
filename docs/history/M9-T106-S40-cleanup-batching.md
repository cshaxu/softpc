# M9 T106 S40 cleanup batching

Freeze all Clean-Build.mjs entry modes and guards at 4344b877. Verify selection, preview, deletion and residue on isolated fixtures, with protected build and cache roots, user configuration, nested Git data, junctions, failed attribute reads and late failures in a multi-target batch. No selected child may be removed before the entire selection passes. Measure wall time and launches against the same generated tree before adoption. Retain the existing CLI and tool dependencies.

## Isolated results

Use Node 24.24 and Windows CMD on generated fixtures under build. Count actual child launches by wrapping spawnSync in the disposable harness. Two serial rounds per implementation, with separate baseline and candidate roots. Each round creates a target with 12 buckets of 12 populated subdirectories each. Time preview then apply, excluding setup. Discard the initial shared-root experiment because the two jobs overlapped.

| Operation | Original seconds | Final seconds | Launches per call | Mean reduction |
| --- | --- | --- | --- | --- |
| Preview | 17.7784, 14.2639 | 2.5460, 1.6943 | 159 to 7 | 86.8% |
| Apply | 15.9903, 13.6761 | 2.0945, 1.4564 | 159 to 7 | 88.0% |

A separate 2,549-directory target (49 buckets of 51 leaves plus their parents and root) took 7.496 s preview and 7.452 s apply, each with 44 launches including repository and build scans. This matches the previous directory count, not the original tree shape. Single-child chains still need parent-first verification.

## Safety and seven checks

1. Performance. Batch up to 64 checked sibling paths in each CMD invocation. No recursive shell listing. Empty directories need no process.
2. Complexity. Counting branches, loops, ternaries and short-circuit operators per JS function, the old directory reader was 8. Its Windows listing helper is 6 and the new reader is 3 excluding callbacks. Preflight changes from 4 to 5 for the batch loop. Keep distinct preflight and removal phases.
3. Boundary. Clean-Build.mjs retains sole ownership. Paths enter through delayed environment expansion, only numeric indices enter the command. Clear inherited DIRCMD and require a completion separator per listing. A missing positive attribute match prevents descent. Keep the same non-Windows lstat check.
4. Size. Against 4344b877, git diff --numstat for the tool is +44/-30 and its existing selftest +20/-4. Zero product or public component paths. No maintained benchmark, new dependency or second cleaner.
5. Dependencies. Search tools for cleanBuild calls, ComSpec launches and dir /a:-l. Only the existing CLI and in-process selftest consume this scanner. No build or runtime consumer changes.
6. Correspondence. The real fixture covers unsafe names and flags, caches, build root, nested and top-level junctions, mixed-case Git marker, special characters, a protected INI after an ordinary target, duplicate child names across a batch boundary, preview and successful deletion. Seven isolated failure controls (nonzero exit, launch failure, truncation, missing name, missing group, extra group and reordered distinct groups) each left the first target intact. A junction is a real reparse point. No separate non-link reparse tag was manufactured.
7. Efficiency. Parallel contract, platform and fixture reviews preceded the final serial benchmark. Preserve the quiescent caller requirement. No check is cached between preview and apply.

## P1 global delivery

From 4344b877, full cached configuration 3.287 s, build 5.416 s, rebuild 3.901 s, publication 6.450 s and testing 55.908 s. Total measured stages 74.962 s, excluding Git and subsequent cleanup. Both destinations verified SHA-256 7c7e723160c2699e631d0b1e281e907d2bd0b844ba2b1bb52c790dc5f30e86b0 with INIs preserved. All 225 passed including 189 units, 16 integrations and 20 gates. Desktop and native audio ran. Cleanup safety took 4.6624 s.

## Closure

Owner accepted S40 P1 d299a1a7. Review of the six changed paths confirmed the tool and fixture changes, published binary, S39 archive and status records. Local and remote revisions matched. Cleanup and the residue check passed. T106 remains open.

## Admission

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved parallel investigation and conditional implementation with full delivery. |
| Objective | Reduce per-directory Windows process launches in cleanup without losing safety checks. |
| Non-goals | No product, cache lifecycle, dependency or CLI changes. |
| Reference Baseline | 4344b877, S39 accepted. |
| Candidate Proposal | [Cleanup batching](#m9-t106-s40-cleanup-batching) |
| Files And ABI Surface | Clean-Build.mjs and its existing selftest, records and release. No ABI change. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [coding](../rules/CODING.md), [architecture](../rules/ARCHITECTURE.md), [documentation](../rules/DOCUMENT.md). |
| Verification | Isolated timing and safety controls before implementation, global full delivery. |
| Expected Markers | Fewer process launches, lower time, unchanged rejections and full pass. |
| Asset Needs | Coordinator owns build/t106-s40 and delivery runs. 1 GiB, 20 minutes per job, five minutes idle. Preserve user files and stable caches. |
| Reporting Requirements | Timings, coverage, process counts, seven quality checks and delivery evidence. |
| Stop Conditions | Safety regression, no benefit or failed qualification. |
| Exit Criteria | Verified full delivery and owner acceptance. |
| Original Owner Request | 好，验收通过，收口S39，准入T106 S40，采用多agent并行预研并优化清理工具逐目录启动进程的问题。先隔离实测，确认有收益且不降低任何安全检查要求后实施，保持架构统一、代码极简、圈复杂度最低，老规矩大五件套。 |
| Similar-Issue Sweep | Review preview, apply, listing, residue, root, cache, INI, Git, reparse and multi-target paths. |
