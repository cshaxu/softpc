# M9 T107 shared capabilities completion audit

Owner request for S1: 好，准入T107，按照修订后的方案将S1至S12写入proposal，app-utils和ibmpc-product互不依赖，介质模式解析归Lib Storage。先执行S1，采用多agent并行预研，严格落实八项质量规范，做好公共十二组件的架构、依赖和门禁治理。特批你在本T本S直接治理规范文档

Execution request: 请你自行完成所规划的所有S任务，最后严格按照8条代码质量规范审计整改迭代。每个S任务跑小五件套，最终收口T任务前跑大五件套。

## Coverage and accounting

Against b87e8198. Each step links to its technical evidence and verified revision. Git diff --numstat between adjacent steps counts only C, headers, CMakeLists and CMake files below src and test. Columns show path count, additions/deletions and net. Documentation, hashes, package binary, CI and repository-level tooling are outside these two counts. Changes to the same file in different steps count separately.

| Delivery | Source | Test | Receiver and disposition |
| --- | --- | --- | --- |
| [S1](M9-T107-S1-delivery.md) | 3 +46/-0 (+46) | 7 +76/-13 (+63) | Six owners, CI, root CMake, layering, qualification and include gates. |
| [S2](M9-T107-S2-delivery.md) | 4 +49/-29 (+20) | 1 +10/-0 (+10) | Base process paths, product filename stays local. |
| [S3](M9-T107-S3-delivery.md) | 3 +25/-16 (+9) | 1 +6/-0 (+6) | Base ASCII equality for commands only. |
| [S4](M9-T107-S4-delivery.md) | 5 +67/-3 (+64) | 2 +26/-0 (+26) | Storage file and mode APIs. Keep streaming for partial progress, snapshots and ports. |
| [S5](M9-T107-S5-delivery.md) | 7 +21/-37 (-16) | 4 +29/-48 (-19) | Product composition owns both mappings. Entry, extensions and drivers borrow descriptors. |
| [S6](M9-T107-S6-delivery.md) | 4 +69/-54 (+15) | 4 +73/-45 (+28) | App Utils INI, product schema, root targets and exact include permissions. |
| [S7](M9-T107-S7-delivery.md) | 2 +3/-18 (-15) | 1 +2/-0 (+2) | Product delegates mode names and keeps case policy. |
| [S8](M9-T107-S8-delivery.md) | 4 +66/-46 (+20) | 3 +73/-0 (+73) | App Utils snapshot streams. Product retains lifecycle checks and responses. |
| [S9](M9-T107-S9-delivery.md) | 6 +79/-54 (+25) | 5 +58/-4 (+54) | PC floppy submit, help, linkage and registration. Machine owns mounting. |
| [S10](M9-T107-S10-delivery.md) | 4 +21/-24 (-3) | 1 +16/-10 (+6) | Composition adapts owned path arrays to borrowed pointers and two parsed flags to nested UI options. |
| [S11](M9-T107-S11-delivery.md) | 2 +13/-3 (+10) | 0 +0/-0 (0) | Partial imports, CI and peer instructions. |
| S12 | 4 +15/-13 (+2) | 2 +10/-0 (+10) | Final path, mode and INI corrections and full qualification below. |

## Eight-area review

1. Performance. No second allocation or full copy for INI. Instrumented whole write and text read together allocate one payload. Configuration and command work stays outside guest execution. See guest samples below.
2. Complexity. On the union of changed C/H paths, count column-zero function bodies plus if, for, while, case, logical operators and ternaries excluding comments and literals. Production 57 to 64 functions, CC 270 to 292, peak 21 to 18 (config). Tests 92 to 97, CC 524 to 555, peak 24 (PC Entry fixture). New complete I/O operations and independent tests increase totals. Final review merged separator capacity checks and simplified INI whitespace traversal, reducing the production candidate by three decisions.
3. Boundaries. Storage handles names and bytes. Utilities have separate INI and snapshot targets. Hotkey and floppy leaves need no debugger. Verified actual build without either peer package. No OS calls in the new portable utilities.
4. Simplicity. Changed production C/H 1084 to 1182 lines, tests 2003 to 2184. SoftPC product removed 188 net lines. Shared extraction plus new APIs and probes cost code locally. No claim of savings in an unsynchronized peer. Removed duplicate parsers, state callback, descriptor copy and image wrapper.
5. Dependencies. The six-pair export requires no repository assembly. Both branches use public inner contracts. Only the outer app composes both. Preserved S79 config isolation and non-owning path lifetimes. The mode table now names enum indexes explicitly. No mirror or template changes.
6. Tests. S1-S11 evidence covers production receivers. Added tests for oversize adjacent names, quoted empty values, mixed line endings and trailing comments. Independent final retest 145/145 (140 unit, 5 integration) in 27.83 s. The original inventory remains required.
7. Efficiency. Narrow app changes selected only App plus checks. S5 added presentation shutdown. Global qualifications cover cross-cutting gates. Changes to the widely included mode header invalidated multiple clients. No validation was skipped to shorten that build.
8. Regularity. Paired source and test names, public interface suffixes, output names, explicit optional targets and dependency diagnostics. New code is platform independent. No extra platform providers. Peer synchronization remains an external adoption step, with no SoftPC scope transferred to Queue or TODO.

## Final candidate and guest checks

Run-16180-14783, GNU Release x86, CMake and CTest 4.4.1. The two timestamp builds took 32.096 and 1.915 s. Both releases rejected stale input, preserved INIs and matched Dec 24 2026 00:50:20 and SHA-256 b6c7e2c5031bfa3e2649f7702df3a54e488b21a020b6b1097b98c375bcf757ca. Publication took 1.204 s and tests 37.795 s. Full qualification included all small requirements. All 249 selected tests passed (20 checks, 209 units, 20 integrations including live desktop and audio), both SPC386 and SPC486. Full wall time 78.04 s before Git. Across T107, production C/H changed in 24 paths (+361/-263), test C/H in 13 (+283/-102). No XP or template delta.

A disposable package monitor probe ran the b87e8198 executable and the published candidate in baseline/candidate/candidate/baseline order per guest. It used a clean adjacent config with overlay mode, read-only sharing guards on both snapshots and images, and measured from sending load to the paused confirmation. Every trial then resumed to a responsive Running window, ran for 2.4 seconds, paused to a responsive Paused window, stopped and exited. Eight of eight completed. Milliseconds below include monitor processing.

| Guest | Baseline samples / median | Candidate samples / median |
| --- | --- | --- |
| Windows 95 | 1575, 1486 / 1530.5 | 1486, 1522 / 1504 |
| Windows Me | 2573, 2414 / 2493.5 | 2565, 2483 / 2524 |

Ranges overlap. Two samples per binary do not establish a performance change. These are restore and lifecycle checks, not a cold-boot or audio-quality benchmark. No guest writes to user snapshots or disks. Windows tested locally. Neither peer nor hosted CI was executed.

The first Git review caught a post-build wording edit under the test root. Restored the validated test index verbatim and retained updated scope in the root guide. Rechecked the complete build input hash before commit.

## Closure

Reviewed the [admitted plan and peer handoff](M9-T107-S12-shared-capabilities.md) and each implementation diff through 1a4a3aeacaac73bd83c3f6e5a221fbe3985474ab, independently verified at origin/main. Reviewed tree ebe90d66f52f3ec9f337991bc039d01e15a9f70f equals the committed tree. Both published digests were read back. Final successful Git review took 2.60 s, commit and verified push 8.11 s. The earlier failed review, guest probes, standalone tests and human review are separate from the technical timing. Close S12 and T107 under the delegated execution request. No later product changes.
