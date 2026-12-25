# Independent public features

P1 inventory. Monitor uses CRT symbols only and Linear needs memcmp. Hotkey previously caused the full Emulator Session, Control and display backends to build. Linear disappeared when the debugger was disabled.

P2–P4 measure Base, Storage and KVM Base in isolation. P5–P7 separate Monitor and Linear, then wire PC consumers. P8 verify dependency and source ownership. P9 audit the full candidate and publish.

## S21 evidence and decisions

P1 used 1714b9d1 as the baseline. Measurements below are isolated Windows x86 GCC Release Ninja builds. Compare only within a row. Concurrent host load affects wall time.

| Trial | Observations | Decision |
| --- | --- | --- |
| P2 Base Text, uncached -j4, one sample per case | Text alone 11 to 2 compilations, 3628 to 1385 ms cold, clock edit 977 to 82 ms. Full Base still 11 compilations, one extra link, text edit 1006 to 1089 ms. Both text binaries 58220 bytes. All 12 runs passed. | Keep Base together. Production consumers still need the full library. |
| P3 Storage Mode and File, uncached -j8, three pairs | Cold medians in ms for Mode 3448 to 2662, File 3041 to 2771. Mixed 3338 (2877–3537) to 3329 (3054–3353), 17 compilations either way, 2 to 4 archives. Medium edit 1697 to 1345, Mode 1033 to 1037, File 1448 to 1372. All three consumers passed with unchanged sizes. | Keep Storage together. App and debugger consume combinations. The mixed saving is within noise. |
| P4 KVM Base Hotkey with Monitor isolated, -j2, three pairs | Policy alone 22 to 17 compilations, cold median 8273 to 6203 ms, mailbox edit 1107 to 117 ms. Same 96863-byte executable. Complete product fixture still 53 compilations, 14 to 15 archives, no relink reduction. 36 checks passed. | Retain symbol ownership in kvm-base. Splitting also conflicts with the NTVDM64 library boundary check. |

P5–P7. Monitor now owns its own archive. EMULATOR_BUILD_RUNTIME=OFF allows a minimal build with the shared header contracts. X86_DEBUG_BUILD_PRODUCT=OFF preserves both available leaves, including a Linear-only import. PC policy and command use Monitor directly. Entry retains composition. Ninja commands for each target counted separately, C compilations / static archives, before and after.

| Target | S20 | S21 |
| --- | --- | --- |
| PC Hotkey | 51 / 13 | 21 / 5 |
| PC Command | 58 / 16 | 22 / 7 |
| PC Entry | 61 / 18 | 61 / 19 |

P8. Isolated source sets, real consumers, target ownership, link maps and negative fixtures guard against unintended runtime or debugger dependencies. Initial configure rejected the new Monitor target name. Narrowed the naming change to this target and added positive and negative cases.

P9 eight-area review. Build savings apply to individual consumers, with one extra archive for full composition. No guest performance claim. Production and test C/H line counts and cyclomatic complexity are unchanged. No runtime file split, duplicated implementation or forwarding layer. Optional features have direct dependencies. Existing tests exercise matching production targets. One successful full pass after the configuration correction avoids duplicate suites. Naming, manifests and checks follow component ownership symmetrically.

Global Windows x86 run-26590-21466 passed 246/246, including both CPUs, 206 unit, 20 integration and 20 checks. Technical wall time 64.51 s, configure 2.701 s, build 3.460 s, rebuild 2.065 s, publication 1.329 s and tests 50.370 s. Both release hashes matched with INIs preserved.
