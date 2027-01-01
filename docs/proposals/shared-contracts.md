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
