# Shared package contracts

Follow [the timing review](../history/M9-T107-S52-full-costs.md). Correct XS and configuration diagnostics at their owners. Align the Monitor, Debug and PC test dependencies with selectable production targets. Check host links locally. Probe PCM shutdown and duplicate build work before changing either. Keep full coverage, in-place sources and the public ABI.

## P1 through P7

The initial SoftPC tree at 22475961 differed from NXVM 62369be6da in 31 files including manifests. Retain the SoftPC PCM reap contract, executable-directory documentation, INI, Storage and host boundary cases, and narrower Base build dependencies. Share the resulting packages as a unit. No downstream repository was changed.

XS now reports its own 32-byte limit before the short-range return. The existing Linear driver accepts 32 and rejects 33 with zero search reads in both long and short ranges. Machine preparation can still acquire a lease. Ordered search reads, assembler style and machine fault mapping stay intact.

The host config reader diagnoses the 513th section or key without echoing its value. Path, file size, embedded NUL, allocation and read failures retain their status. Main retains exit 2 and stops duplicating diagnostics. A first independent run missed literal output because Release lowered fprintf to fwrite. The existing fixture now intercepts both and the focused retry passed. The same configure-time injected x86-debug-product edge previously accepted on exe-nxvm-test-config now fails with Unexpected host unit link. Normal config and presentation dependencies pass.

Use the existing test directory as CMake source, Ninja Release, i686 GCC, four slots and the owning shared tests target. No source copies. Selected drivers determine partial boundary input. The complete mode checks all sources and requires the full products.

| Standalone option | Passed | Observed archives outside Lib |
| --- | ---: | --- |
| EMULATOR_BUILD_RUNTIME=OFF | 4 | Monitor |
| X86_DEBUG_BUILD_PRODUCT=OFF | 8 | Linear and Xasm32 |
| IBMPC_PRODUCT_BUILD_COMMAND=OFF | 6 | Hotkey, KVM Base, Machine and Monitor |
| Same with IBMPC_PRODUCT_BUILD_FLOPPY=ON | 7 | Same plus Floppy |

The Monitor subset omits the runtime corpus check that reads KVM actions. Full coverage keeps it. All subsets ran in place with sibling directories present. No claim of a separate checkout or Linux execution.

## P8 through P10 and eight-area review

1. Performance. PCM retirement no longer locks and signals a serialized producer or signals the idle wake after task cancellation. Base and native cancellation still cover separate waits. Release fixtures built from stdin passed normal and fatal cases and 12 alternating repetitions each. Median process wall was 34.34 ms before (29.91 to 46.47) and 33.00 after (29.29 to 38.58, rounded). Overlap precludes claiming playback speedup.
2. Complexity. Same lexical C decision estimate as the audit, excluding case labels and counting short circuits. Production 5913 to 5918, tests 4253 to 4262. Peaks remain parsearg_mem 176 and the Linear driver 71 to 74. Additional decisions distinguish host failures and verify limits. No added persistent runtime state.
3. Ownership. Command and config own diagnosis. Lib names native fixture objects. A first keyboard sharing attempt named the platform in KVM and failed both portability checks. The corrected KVM policy uses Lib-supplied target identifiers.
4. Simplicity. Production C +22/-9, tests +64/-11. Removed two PCM signals and the duplicate host error. No new service, protocol or cache.
5. Dependencies. One keyboard object feeds two processes. Both isolated objects were identical (13723 bytes each), and both executables passed when relinked against one. Keep distinct consumers and restrict fixture access. Hotkey map and header checks remain enabled.
6. Correspondence. PCM fault injection retains failed join retry, handle cleanup, native interruption, startup failures and asserts that an idle retirement issues no ordinary event. All 428 manifest entries matched. Valid, duplicate, descending, omitted, absent, wrong digest and CRLF fixtures gave expected results.
7. Efficiency. A 122-path in-memory CMake list probe over two 150-iteration batches per variant measured 8.40 to 8.48 ms for repeated membership versus 1.42 to 1.52 ms for strict order and list equality. This isolates list work only. Full independent L0 passed 128/128 in 4.04 s after fixes.
8. Consistency. No public ABI or XP change. Each package selects tests against its own leaf targets. Complete registrations remain 49 Lib, 29 KVM, 23 Emulator, 5 host, 11 Debug and 11 PC. Full Windows delivery used private desktops and four slots.

## Delivery results

Both runs used input prefix 0e404d079c and passed the same 240 names without omissions. The rebuild flagged 39 links after PCM and Debug archives changed. The hot run had three links and no alerts. Entries are slot seconds / elapsed seconds. Phase spans overlap.

| Stage | Rebuild | Hot |
| --- | --- | --- |
| Build | 27.235 / 8.725 | 3.453 / 1.837 |
| Foundation 19 | 17.575 / 12.461 | 15.877 / 11.180 |
| L0 128 | 16.127 / 5.414 | 15.632 / 5.598 |
| L1 73 | 25.041 / 8.914 | 17.033 / 6.189 |
| L2 20 | 40.837 / 17.702 | 39.806 / 17.450 |
| Publish wall | 0.928 | 0.996 |
| Total wall | 38.590 | 27.684 |

Both final destinations matched these SHA-256 values.

- nxvm32.exe 4cc11c398eb9594d4431d5d0fd70939def5c167dde9dbbf464a00b084ae19583
- softpc32.dll 9b975697edd1244e01fd303dc99d0692e1877b77befa4abf2829a808cb14d1a8

## P11 through P16 qualification ownership

At 188c4255 account for every checks registration once. Move registration into inventory planning, share App reads for convergence and source checks, and keep distinct repository obligations. Check build reuse and package overlap before removing any assertion. Select tool regressions by owner. Finish setup before running cases. Separate its cost from repository checks in L1. Require all selected tests and gates, including all tool probes for final delivery, with four slots and private desktops. Keep production and public packages frozen.

### Ownership and eight-area review

- Registration runs before dispatch on the existing inventory. CMake supplies the 52 expected target paths independently. Standalone inspection calls the same planner. Qualification exercises missing anchors and executables, duplicate commands, wrong selectors and desktop isolation. No inventory JSON round trip.
- App Types and Base convergence runs with the source boundary. Seven in-memory probes exercise direct use and exceptions. The two scans saved 82 logical reads of 895656 bytes by path accounting. Separate process medians summed to 1.924 s versus 1.629 s combined. Keep the configure proof for Base and run it directly when absent.
- The repository inward pass now supplies the frontend contracts and owns their negative probes. Reuse 20 source reads across Lib, KVM and Emulator without adding state to any package. Package checks do not prove the importer-specific combination of presentation, controller exclusion, teardown and ABI ownership. Keep the two different host and DLL service targets. The relative-root probe previously read zero files and now covers the same 439 as an absolute path. Initial inward prefilter measurements reduced tokenization calls from 46 to 4, with overlapping wall samples.
- Keep actual C-VID storage, mirror identity, DLL service, inward and source checks on L1 selection. Only Markdown changes select links and governance. Ten tool probes follow their owners or explicit audit, including mirror projection, templates, delivery, cleanup, ownership, x86, inward, convergence, documentation and mirror failures. No new cache. Registration moved before execution and convergence merged, accounting for 19 to 17. Public units and product integrations are unchanged.
- Production and shared directory delta zero. Repository CMake and tools +469/-395 including tests and the relocated frontend policy. A branch proxy across changed tools counts function or macro entry, JS if/for/while/catch and spaced ternaries, and CMake if/elseif/foreach/while. Total 297 to 305, largest script block 50 to 34. Inventory classification rises from 13 to 20 as it absorbs registration. Keep this single traversal instead of reloading the inventory. No change to runtime dependencies, product ABI or resource locks.

### P16 results

Four slots, private desktops, both CPU profiles, native audio and all tool checks. Each successful candidate ran 128 L0, 73 L1 units, 17 repository checks and 20 L2 cases. Timings are slot seconds / wall seconds. L1 includes checks in the combined row only. Spans overlap.

| Stage | Hot 1 | Hot 2 | Hot 3 |
| --- | --- | --- | --- |
| Build | 3.294 / 1.792 | 3.434 / 1.863 | 3.418 / 1.853 |
| Setup | 0.401 / 0.401 | 0.404 / 0.404 | 0.391 / 0.391 |
| L0 | 15.797 / 5.285 | 16.688 / 5.926 | 15.719 / 5.150 |
| L1 units | 17.252 / 6.233 | 17.405 / 6.352 | 17.210 / 6.268 |
| Repository | 17.058 / 12.041 | 17.399 / 12.085 | 16.668 / 11.715 |
| L1 combined | 34.310 / 18.253 | 34.804 / 18.322 | 33.878 / 17.896 |
| L2 | 39.726 / 17.314 | 42.697 / 19.742 | 39.622 / 17.349 |
| Total wall | 28.083 | 29.319 | 27.970 |

The previous foundation included gate spans. Its setup alone cannot be recovered. New setup includes inventory, selection, media precheck and queue preparation. No overall speedup established versus 27.684 s. Each hot build refreshed two objects, three links and one test copy. Initial candidate 32.459 s, final reconfigure 34.177 s. An earlier hot pass took 31.649 s with 20.989 check slot seconds. Qualification, documentation links and cleanup together used 10.13 s versus 7.72 s on the last pass. Neither setup nor validation scope was relaxed.

Two earlier hot attempts each failed only package_smoke at stage 1, AttachConsole error 6 with the child still running after five seconds. Three isolated retries passed in 12.32, 12.94 and 12.41 s. The cause remains unresolved. No timeout, driver or failure filtering change. The final consecutive series ran without concurrent audit commands. Both destinations matched and retained their individual INIs. Final host SHA-256 5dcdd3c88d2cf199ec5413c65a5fb6e345fbf01badbd12f90926bf115579fc87 and backend 067e9c8d9cb6ef5f6cbefcab47e134c59b980864a8362e25a68ba42b3addbf6f.
