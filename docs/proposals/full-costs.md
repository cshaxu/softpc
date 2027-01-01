# Full verification costs

## T107 S52 P1 repeatability

Baseline ea7c42c0 after [S51](../history/M9-T107-S51-desktop-vga-costs.md). Read-only investigation for production, tests and build definitions. One coordinator ran the stock cached full path with all self-tests, four global slots and private desktops. In-memory module loading redirected both product destinations and the local test package to build/s52. No official deployment, guest configuration change or Git timing. The isolated destinations lack user configuration. Existing build and compiler caches stayed in place.

All five runs passed the same 240 names (19 checks, 128 public, 73 local, 20 integration). Seconds below are wall times. Other time includes preflight, input checks, packaging, two sandbox publications and orchestration. One observation shim lost the promisified configure output before testing (run-2095-2769). Discarded it and fixed the observer for the last two rows.

| Run | Local files emitted of 56 | Configure + build | Foundation | L0 | L1 + L2 | Total |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 1550-10025 | 56 | 4.117 | 5.407 | 4.157 | 25.475 | 42.323 |
| 1690-13455 | 1 | 4.058 | 5.303 | 4.180 | 19.863 | 36.508 |
| 1808-7182 | 1 | 4.453 | 5.400 | 4.177 | 20.163 | 37.181 |
| 2141-22175 | 1 | 3.851 | 5.338 | 4.094 | 19.509 | 35.939 |
| 2258-15902 | 1 | 4.134 | 5.219 | 4.076 | 19.667 | 36.195 |

Hot median 36.352 s, none under 30. Last run slot / wall seconds from configure plus unique Ninja command spans, inventory and preparation plus CTest durations, and first-start to last-result output arrival for each overlapping local level.

| Phase | Slot | Wall |
| --- | ---: | ---: |
| Configure and cached build | 5.641 | 4.134 |
| Foundation | 16.546 | 5.219 |
| L0 | 15.067 | 4.076 |
| L1 | 16.705 | 6.065 |
| L2 | 39.987 | 17.172 |

## P2 comment invalidation

S51 slow run 32365-5006 used 148 unique Ninja commands. Eleven objects consumed 12.174 slot seconds, Base archive 0.245 and 131 executable links 46.903. Ten objects declare process_interface.h via Ninja deps. Two entry objects are timestamp-driven, one overlaps. The earlier attempted rename was reverted before this run. There is no surviving per-compile cache hit log. To isolate the final comment, fed old (878ae6f7) and current guarded headers via stdin ahead of the same real implementation include with Release flags and GCC -S. Identical assembly within each pair for process, Win32 module and Win32 process (SHA-256 prefixes 23715b6f1f47c1e8, 8e4cc2e5abec1da8, 7c02a1ed819c021e). Header mtime invalidates objects regardless of assembly. Archiving replaces the library and every linking target sees a newer input. No evidence for a persistent audio slowdown. Do not mask dependencies or restore timestamps.

## P3 dependency granularity

Ninja graph, product maps and defined symbols show 130 test EXEs plus host consume the archive. Four tests extract process functions (Base directory, host config, App config and presentation shutdown), two platform white boxes directly compile process code and the host uses module and process. The remaining 124 have no other rebuilt object input, 44.383 slot seconds, equivalent to 11.10 s at perfect four-way utilization. This is work, not predicted elapsed savings. Retain the aggregate contract and evaluate isolating process and module from core consumers in CMake. Verify both native exports and white-box tests. No benefit for unchanged hot builds. Avoid changing a common header for cosmetic edits alone.

## P4 executable startup

LastTest.log from S51 versus the first repeat, matching L0 names (former durations rounded to 10 ms). Relinked 87 tests fell from 19.78 to 5.164 slot seconds, other 13 binaries from 1.25 to 0.595, 28 scripts from 12.91 to 9.587. The shared variation is real. In the first two S52 runs, L1 first uses of 39 executable paths fell from 23.604 to 12.349 slot seconds. Other 34 selectors went from 6.270 to 4.514. L0 was stable. Local queue wall fell 5.612 s.

Used existing Ninja link arguments and objects for three public tests, directing executable output into scratch and omitting unused import library output. Eight cycles each, serial, same path and working directory. Measured Popen creation separately from wait, each exit zero. Median milliseconds for first launch after linking, immediate repeat and existing warm executable.

| Test | Create 1 / 2 / warm | Wait 1 / 2 / warm |
| --- | --- | --- |
| SHA256 | 69.70 / 5.23 / 5.06 | 45.61 / 44.14 / 42.75 |
| Keyboard decode | 73.24 / 5.08 / 5.24 | 47.33 / 44.94 / 45.34 |
| Base text | 67.04 / 5.05 / 5.03 | 40.92 / 39.31 / 39.62 |

The measurable penalty is concentrated in process creation. No kernel trace identifies the responsible OS service. Historical host load cannot be reconstructed. No security exclusion or prewarming recommended.

## Decision

The 66.703 s run exceeded S51 P21 by 31.061 s. Configure/build explains 14.311, foundation 0.508, L0 6.136, local queue 9.316 and residual 0.790. Warm delivery has a different constraint. Restart begins at 2.38-2.40 s in the local queue, package after interactive predecessors at 5.86-5.90 s. They finish at 18.86-19.55 s. Preserve the DOS idle CPU measurement and desktop locks.

Holding non-test time and measured durations fixed, replacing the entire tests stage with summed case durations divided by four gives optimistic 29.816, 30.367, 29.245 and 29.460 s. Ignores precedence and startup costs. Scheduling alone cannot guarantee 30. Next isolate configure cost, shared work in the largest gates, and the two guest paths before considering a scheduling change. Preserve all checks, L1 admission order and one global four-slot ceiling. No new cache or implementation.

## S52 P5 through P11 delivery

Owner subsequently approved implementation, including execution and architecture rules.
Base revision 1e4d8abb. The initial four investigations above describe the previous path.

### P5 through P7 acceptance and accounting

Use the [performance acceptance rule](../rules/EXECUTION.md#performance-acceptance).
The delivery report uses the latest Ninja glob boundary and groups outputs from
one command. Excluded shared owner rebuilds fail, except the host stamp object.
The existing inward check still runs before a scoped build. Archive fan-out
above three links triggers review. Unchanged full comparisons require all
layers and checks, two object builds, three image links, no archive rebuild
and at most one test program replaced. The 30 s target and 20 percent alarms
are advisory. The fixed S52 comparison uses wall time for build and total,
slot time for overlapping classes. Daily runs omitting tool probes are
reported separately from this comparison. No added ccache tracing or assumed
hit rate. The two mandatory stamp compilations bypass caching.

### P8 through P10 decisions

1. Re-archived existing Base objects as eight core and three process/module
   objects. An initial isolated tool/path setup failed before the complete
   link sweep. All 130 test EXEs then linked in scratch using real objects,
   without writing the shared LTO cache. The 124 unaffected links previously
   consumed 44.383 slot seconds. Their isolated uncached LTO cost is not a
   comparable wall saving. The final graph keeps process code for the host
   and four tests, plus the two white boxes affected directly by their own
   includes. The lib-base CMake target exports lib-base-core transitively.
   A raw archive consumer must also link core. Import the build definitions,
   dependency rules and manifests together. The first assembled run after
   switching graphs took 49.716 s with 132 links, then 28.772 s warm.
2. Separate destinations under build and identical 240 names gave 42.587 s
   for initial packaging, 35.764 s warm serial reference and 29.057 and
   28.986 s for the isolated joint scheduling and graph reuse candidate.
   The same 128 public names, commands and CTest properties were compared
   against the configured inventory. Enter the original public CTest
   directories directly. Setup precedes one four-slot invocation. L1 starts
   precede L2, with real locks and timeouts. Independent gates and L0 can
   run while guests advance. A failing gate still rejects the run, though
   independent tests may already have started.
3. Compare existing package identity and graph freshness before omitting
   explicit configure. Changed source input, missing graph, changed Node
   binding or subsequent configuration selects the full configure path.
   Keep Ninja and its dependency checks, publication verification and hot
   Base signature fallback. No persistent state added. The proposed cleanup
   shortcut saved about 0.50 slot seconds but mishandled empty directories
   with special paths. Retained the original safety checks. An in-process
   publication hash that could bypass rollback on read error was rejected.

### P11 full evidence

In-place independent GNU Release build and four-way CTest passed 128/128 in
8.45 s of tests. Each official full run used the same input digest, all tool
self-tests, 19 gates, 128 public tests, 73 local units and 20 integrations.
All 240 names matched and passed on every run. Technical times exclude Git.

| Run | Test images replaced | Queue wall | Publication wall | Total wall |
| --- | ---: | ---: | ---: | ---: |
| 6569-15254 initial | 39 | 27.663 | 1.028 | 35.916 |
| 6687-8981 hot | 1 | 23.419 | 0.986 | 28.769 |
| 6781-25772 hot | 1 | 22.993 | 1.040 | 28.341 |
| 6876-9796 hot | 1 | 23.647 | 0.985 | 29.086 |

Median 28.769 s versus 36.352 s, down 20.9 percent. Each warm build used
eight commands including two stamp compilations and three links.
Each cell below gives slot seconds followed by elapsed seconds. Stage spans
use first observed start to last calculated end from JUnit duration, with
inventory and setup charged to foundation. Concurrent spans are not additive.

| Stage | Prior representative | Hot 1 | Hot 2 | Hot 3 |
| --- | ---: | ---: | ---: | ---: |
| Build | 5.641 / 4.134 | 3.392 / 1.815 | 3.259 / 1.808 | 3.440 / 1.890 |
| Foundation | 16.546 / 5.219 | 17.671 / 12.459 | 17.437 / 12.321 | 16.809 / 11.812 |
| L0 | 15.067 / 4.076 | 16.250 / 5.746 | 14.871 / 5.399 | 16.994 / 6.186 |
| L1 | 16.705 / 6.065 | 17.052 / 6.195 | 17.154 / 6.202 | 17.180 / 6.244 |
| L2 | 39.987 / 17.172 | 40.455 / 17.383 | 40.196 / 17.232 | 41.108 / 17.723 |

Both destinations verified host d6958ec83dcf3f43ceffa7f606474ab27609b640806bb171ef887ef7e87d56d3
and backend 330aee5f34a44209c818e098e1243d711fbf2c7fec421e28d3e1c9fe744aa67d.
Both INIs and the guest image passed the preservation checks.

### Eight-area review

1. Performance. Three consecutive full hot samples below budget on this host.
   Cold relinks and first launches remain costlier. No guest speed claim.
2. Complexity. No C changes. On affected runner modules a lexical proxy
   (named functions, branches, loops, catch, ternaries and short circuit
   operators) rose from 182 to 239. Peak main 24 to 25, recordPerformance 23.
   The latter classifies comparable runs and produces bounded alerts.
   Script probes 12 to 15. CMake decision tokens 312 to 316. These are
   comparative counts, not control flow graph measurements.
3. Ownership. Base owns both archives. Delivery owns reporting and selection.
4. Simplicity. Production and test C/H unchanged. Build files excluding
   manifests gained 27 lines, runner JS 147, self-test JS 53. No new scheduler,
   persistent cache, test executable or wrapper around product behavior.
5. Dependencies. Exact core target maps to Base in existing rules. Verified
   real consumer links and direct public imports. No XP or external edits.
6. Test correspondence. Extended the existing qualification self-test for
   multi-output accounting, missing boundaries, inward work, timing alerts,
   package invalidation, duplicate and missing starts and inverted levels.
7. Efficiency. Reused receipt, incremental graph, CTest output and JUnit.
   Phase wall increases reflect spreading concurrent work over idle slots.
   Four-slot work did not fall proportionally to elapsed time.
8. Consistency. Both platform providers follow the same ownership split.
   Shared and local results use one timing definition and separate owners.
   Linux native execution was outside the Windows verification.

## P12 through P15 review against 9f7a32bb

P12 decides hot eligibility from the build graph before compilation.
Extra objects, links, archives or copies now raise warnings without changing
the classification. The 30 s budget still applies with omitted gates.
Only comparable complete runs use the relative stage budgets.

P13 consumes the launch plan by name and aggregates verified JUnit results
once. P14 distinguishes missing or stale inputs from unreadable or malformed
graph metadata. Isolated access denial and malformed JSON now surface.
Missing graph files still allow setup. Retain bounded reverse log reads and
nonadjacent output grouping. Five log sections over 2,881 rows agreed with
the previous accounting. Adjacent grouping alone added eight spurious
steps and 10.345 slot seconds in a 1,718-row section.

### P15 consecutive full deliveries

Four slots, isolated desktops, same 240 names each time, no gates omitted,
no warnings. The configuration refresh took 30.917 s and was classified
separately. Values below are slot seconds / elapsed seconds. Overlapping
phase spans cannot be summed. Total includes orchestration and publication.

| Phase | 11493-3691 | 11582-31754 | 11676-15778 |
| --- | --- | --- | --- |
| Build | 3.187 / 1.702 | 3.352 / 1.810 | 3.355 / 1.748 |
| Foundation 19 | 16.035 / 11.388 | 16.440 / 11.548 | 18.201 / 12.378 |
| L0 128 | 16.078 / 5.707 | 16.280 / 5.633 | 15.781 / 5.266 |
| L1 73 | 16.900 / 6.158 | 17.034 / 6.122 | 16.867 / 6.069 |
| L2 20 | 39.842 / 17.180 | 39.593 / 16.901 | 40.414 / 17.448 |
| Publication wall | 0.911 | 0.998 | 0.997 |
| Total wall | 27.767 | 28.097 | 28.498 |

Final published SHA-256 values for both release directories

- nxvm32.exe 8d9c7925058ad9cf85d7dd2920834800a880dd580ee7e0b94d8d79aeaece3fcf
- softpc32.dll 8ac1117bfd6bbbed808203806709ebd494529ab774740dec8ad3a5e176597d35

### Eight review areas

1. Performance. In-memory replay of the refresh XML and actual launch
   order with fixed synthetic intervals returned identical stage metrics.
   Six alternating batches of 150 averaged runs gave median per-run costs
   of 1.195 and 0.722 ms. Whole-run gains cannot be attributed to this alone.
2. Complexity. Five orchestration scripts moved from 239 to 238 by a
   lexical decision estimate, peak 25 to 22. No additional persistent state.
3. Ownership. The graph determines reuse, the queue verifies starts and
   coverage reconciles results. Publication owns the copy count.
4. Size. Five scripts moved from 776 to 775 lines. Two checks grew from
   318 to 338 lines to cover failure paths and alert classification.
5. Dependencies. No new packages, cache, production or public tree edits.
6. Coverage. Existing self-tests check missing and duplicate results,
   unordered completion, launch order, partial checks and excess build work.
7. Efficiency. One plan replaces repeated sorting, maps and phase scans.
   The final restart test took 17.213 s and remains the longest case.
8. Consistency. All levels share one timing and validation path. Three
   consecutive hot observations meet the target under this host load.
