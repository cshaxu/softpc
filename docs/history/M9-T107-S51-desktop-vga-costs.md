# Private desktop and VGA timings

## S51 P1 investigation

Baseline a18a9c42. Investigation only. The product, XP sources, public packages and registered tests are unchanged. Use the Release x86 Ninja commands and objects, feeding instrumented C translation units through standard input. Keep probes under build, one private desktop test at a time, at most two concurrent VGA workers beside it. Times include process launch unless marked as internal. No suite or publication in this study.

## Interactive lock holder

The [previous delivery](../history/M9-T107-S50-local-test-costs.md) recorded 5.417 s without phase data. The same display test reproduced long delays. Times below are minimum, median and maximum in milliseconds. Mixed runs start two real VGA loops alongside the desktop series. Other host activity was uncontrolled.

| Setup | Pass | Min | Median | Max |
| --- | ---: | ---: | ---: | ---: |
| Registered binaries | 20/20 | 827 | 944 | 1310 |
| Original with phase probes | 55/55 | 773 | 990 | 1825 |
| Original mixed | 35/35 | 748 | 836 | 5327 |
| New private console at launch | 15/15 | 416 | 432 | 583 |
| Same candidate mixed | 35/35 | 405 | 427 | 467 |
| Interleaved original | 10/10 | 824 | 1705.5 | 8686 |
| Interleaved candidate | 10/10 | 406 | 439.5 | 520 |

Use QueryPerformanceCounter markers around desktop setup, focus, CreateProcess, child entry, console setup, display checks and shutdown. The original mixed sample 31 spent 4504.4 ms in AllocConsole alone, versus a 370.2 ms median. Allocation explains 92% of the excess over the run median. Its correlation with elapsed time was 0.999 in this group and 0.985 in the 55-run group. In five ABBA blocks the very first original took 8686 ms with 8240 ms in the same call, without the VGA load. A fixed five-second wait cannot explain this. The recordings locate the delay at the Windows API boundary. They cannot identify an OS internal cause or prove the historical run hit the same call.

In test/lib/console/win32/display.c the fixture detaches then allocates before test/lib/console-broker/display.c creates the Broker. The five-second frame event belongs to a different test. CTest locks can propagate a slow holder to later jobs but acquisition precedes the measured process. Keep the focused control and message pump in tools/desktop.c.

Direct reuse under CREATE_NO_WINDOW failed the combined native HWND and sole-client precondition. An earlier instrumentation attempt hit the focus substitute instead of the native query and was discarded. The passing experiment used CREATE_NEW_CONSOLE with SW_HIDE on the private desktop and retained standard handle redirection. The child checked its own console before touching it and omitted FreeConsole and AllocConsole at setup. All original behavior checks and final close remained. Mixed median CreateProcess took 11 ms. The cost did not simply move into launch in this sample.

Recommend an explicit owned-console launch contract only for this test. Do not touch a caller's shared console, change every desktop launch, weaken locks or shorten timeouts. Verify direct invocation safety, redirected diagnostics, handle restoration and desktop shutdown before adoption. The paired median saved 1.266 s per execution. A small sample cannot establish a bound on rare stalls.

## VGA dirty alignment

In test/app-softpc/machine/vga_frame_smoke.c each CPU exercises 2 pans x 2 banks x 2 scales x (9 strides x 7 routes + 6 additional cuts) x 4 residues = 2208 cases. Each checks the reference, dense update and 12 sparse updates. The 800 x 600 byte surface costs 30912 comparisons, 28704 copies and 6624 fills. By argument length that is 14.838 GB compared, 29.676 GB for both operands, 27.556 GB for copy traffic and 3.180 GB for fills, 60.411 GB total per CPU plus 1.013 GB of dirty flags. These are logical memory bytes, not disk reads or measured DRAM bandwidth.

| Profile | Process s | Alignment s | Comparison s | Sparse comparison s | Copy s |
| --- | ---: | ---: | ---: | ---: | ---: |
| SPC486 | 7.055 | 6.291 | 5.544 | 4.748 | 0.512 |
| SPC386 | 6.815 | 6.050 | 5.347 | 4.584 | 0.493 |

About 88% of the alignment time is equality testing. The optimized original already calls the CRT comparison once per successful pair of diagnostic and assertion. A four-word variant evaluating equality twice took 7.676 and 7.783 s, or 7.109 and 7.093 s with reduced copying. Reject it.

A separate SPC486 probe flipped byte 3200 after the first sparse update at stride 82, route and residue zero. Copying the entire actual surface into the reference preserved the unexpected byte through the next redraw. Actual and expected both became 164. With independent 0xa5 padding the reference stayed 165 and caught the fault. This is injected damage, not evidence of a current renderer failure. The [historical pixel failure](../history/M9-T60-S3-dirty-address.md) makes testing outside four rows important.

Recommend independent sentinel initialization of both buffers, refresh and copy just the four active rows, and still compare all 480000 bytes. Evaluate equality once using unaligned-safe fixed-size copies into lib_u32 values and a byte tail. Retain mismatch location and mark checks. This avoids about 30.53 GB of logical traffic per CPU. No sampling, hash, architecture-specific instructions or change to the case matrix.

Serial order ABBABA per CPU. A is the registered executable and B the isolated combined candidate including the alignment timer. Each run reported zero failures in mask groups of 8192, 14336 and 14336.

| CPU | A seconds | B seconds | Median change |
| --- | --- | --- | --- |
| SPC486 | 6.4147, 6.2787, 6.2427 | 2.8905, 2.8045, 2.6646 | -55.3% |
| SPC386 | 6.3066, 6.6217, 6.4666 | 2.9772, 2.9456, 2.8819 | -54.5% |

The combined change saves 6.995 slot seconds across the two tests. No independent speedup is assigned to each subchange. Prioritize the reference fix and VGA work for unit cost, then private console ownership for full-run variance. Measure both queues again before changing priority. Parallel overlap and interactive serialization prevent summing these numbers into a suite prediction.

## Review boundary

Keep setup in the test harness, comparisons in the VGA test and existing production ownership intact. No new runtime state, ABI, dependencies, permanent code or complexity. Both CPU variants follow the same path. Preserve the negative injection as adoption evidence and exercise the actual test assertion on a failing candidate before merging. Recheck both suite sizes and handle cleanup after any approved implementation.

## P2 through P5 delivery

The owner approved both changes after P1. Baseline 7a3771cd. Production and XP remain frozen. Public scope was limited to the Broker test fixture and its manifest, now frozen again.

1. Performance. The P2 test preserves full equality using independent padding. P3 moves private console creation to the isolated launcher for the Lib display case only. In P4 the registered binaries in separate working directories took 3.583 and 3.554 s for SPC486 and SPC386 alongside 20/20 Lib display passes at 424/444/522 ms minimum/median/maximum. No guest performance change is claimed.
2. Complexity. Same lexical count as S50 on four C files, one per function plus branches, ternaries and logical operators. 55 to 56 functions, 469 to 480 decisions including bases, peak 38 to 37. The first-difference search adds five, replacing a diagnostic loop. Launcher adds two and the native driver five to require explicit mode and an exclusive native console before any writes.
3. Ownership. Desktop supervisor owns creation, job cleanup and the message pump. The native integration driver verifies ownership. The Broker fixture retains display, input, handle, failure and restoration checks. KVM still allocates for its own monitor fixture. One focused KVM run took 7.812 s and full took 1.431 s. Investigate that remaining path separately before changing its startup.
4. Simplicity. Zero production edits. Test C +55/-25 including the driver relocation, launcher +8/-1. One comparison result per site, no persistent state. No new executable, timeout, wait or polling. The fixture no longer allocates a second console for the Lib test.
5. Dependencies. Only the Win32 driver needs native process ownership APIs. The build and include gates name that driver explicitly and reject a misplaced KVM driver. Other desktop commands, locks and time limits stay intact.
6. Correspondence. Injecting a one-bit change at byte 3200 via compiler stdin failed both CPU variants at the sparse assertion with pixel 3200. The first manual simultaneous run mistakenly shared one directory and the same softpc-original-dib-smoke.img. SPC386 failed at reset before the matrix. Correcting the probe to match registered per-test directories passed both. Direct invocation with no flag, flag without an eligible console, and launcher without flag each returned 125 before use. KVM monitor restoration passed.
7. Execution. Global scope, forced repository checks, four single-slot workers, private desktops. S50 timing method, deduplicated Ninja intervals plus configure, serial inventory and preparation plus check times, JUnit slots and streamed CTest local spans. Both tiers use one final Git handoff. No disabled or skipped cases.
8. Symmetry. Both CPU profiles share the same test and fault check. Lib and KVM retain the shared fixture object. Only the authorized Lib driver requests a private console at process creation.

| Stage | Small count | Slot s | Wall s | Full count | Slot s | Wall s |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Configure and build | 8 | 4.872 | 3.550 | 8 | 6.419 | 4.895 |
| Inventory, prepare and checks | 19 | 17.206 | 5.859 | 19 | 17.305 | 5.540 |
| L0 | 142 | 22.153 | 5.951 | 142 | 19.370 | 5.152 |
| L1 | 73 | 15.716 | 4.362 | 73 | 15.874 | 5.673 |
| L2 | 0 | 0 | 0 | 20 | 39.565 | 16.874 |

Small run-1802-8431 passed 234/234 in 22.762 s. Full run-1907-24700 passed 254/254 in 38.113 s including six desktop and two native audio cases. Local L1 and L2 overlap, with 19.326 s for the combined supervisor. Technical wall includes preflight, packaging, dual publication (0.869 and 0.902 s) and recheck before Git. Full VGA cases took 3.468 and 3.429 s. Lib display took 0.573 s. Compare with the [S50 measurements](../history/M9-T107-S50-local-test-costs.md#p14-review) as individual samples.

Input SHA-256 f93a0709f20e1ad8ebc23e5c71e20b8269b82f060c251b2c72e71bd575dd96cb matched across runs. First full host fabd2e88193f7009d73a117629953aa10c3332fb8fdfc245bdc2a831837ec7ac and DLL 2d1d31758bb56de45972684fe0c4c37b7dee324eb86f8c189ba068dd73f94e90 verified at both destinations with fresh timestamps. Both INIs and the guest image were preserved.

## Final staged qualification

The first review rejected the changed input list after staging the driver relocation. Recomputing the original digest with just the deleted path and missing-file marker restored reproduced the first digest exactly. Repeated both scopes with the final indexed paths. No test source changed between measurements.

| Stage | Small slot s | Small wall s | Full slot s | Full wall s |
| --- | ---: | ---: | ---: | ---: |
| Configure and build | 5.255 | 3.929 | 4.881 | 3.596 |
| Inventory, prepare and checks | 16.087 | 5.142 | 15.729 | 5.011 |
| L0 | 18.925 | 5.050 | 18.164 | 4.825 |
| L1 | 15.270 | 3.922 | 14.081 | 4.925 |
| L2 | 0 | 0 | 38.665 | 16.523 |

Small run-2201-9017 passed 234/234 in 20.879 s. Full run-2269-5357 passed 254/254 in 35.278 s. Publication took 0.871 and 0.935 s. Full local supervisor took 18.837 s. Lib Broker took 0.437 s and KVM Broker 1.431 s. VGA SPC486 and SPC386 took 2.866 and 2.833 s. Both scopes used 737e869380ec2286143bcc8824c2e257edfca29b90ff6d93de47871aac6d1a06. Both destinations verified host ba87f0b89290c9b5a0d3ae91c327658b395d08cd6e011814ec9cef5ea2b25be1 and DLL d38d8283f4815036f52581bab96e863a931ff20461426be593bbdad2aed69c38 stamped Dec 31 2026 15:36:36 with configuration and media preserved.

## P6 through P11 shared import

SoftPC b955b968 to the public trees from NXVM 70fbdb6bd7c745eba8939e8bf1d1ac211b80b065, last shared changes 8c2f70f342 and 6753d40ef4. No cross-repository build dependency.

1. Performance. Three private desktop drivers each passed ten launches. Minimum, median and maximum milliseconds were 381/391/410 for Lib Broker, 174/188/211 for KVM Broker and 205/219/223 for KVM frontend. Full delivery measured 628, 313 and 371 ms. No product runtime change. No guarantee against rare host delays.
2. Complexity. Across changed test C translation units, count one per function plus if, for, while, case, ternary and logical operators after excluding literals, directives and comments. Functions 86 to 84, complexity 236 to 239, peak 17 to 18 in frontend main. Each driver must reject an unsafe launch. The common native check covers the flag, desktop, visibility and exclusive process ownership. Production unchanged.
3. Ownership. Six packages supply their own naming, symbol and test policies. SoftPC selects the full set. Lib supplies generic traversal. The importing repository owns its own failure probes. The three drivers use one private console object. Job shutdown, locks, timeouts, frame checks and handle accounting remain.
4. Simplicity. Public diff with rename detection +375/-2302. Integration +45/-21, tools, root and CI +167/-147. No extra backend, executable, cache or thread. Retired duplicate console allocation and removed stale scanner exemptions.
5. Dependencies. Compared SHA-256 for all 440 working files and Git blob IDs for the staged trees. All twelve directories match. Production C/H and exports unchanged. Both direct native linkage to gdi32 and a Machine source claim on Lib input failed with their intended diagnostics. The initial source probe omitted its required root and source, then ran with both supplied. Local gates check authorized links and reject foreign console consumers. Nine bad launches returned 125 before touching console state.
6. Correspondence. Old and new registered name sets differ only by 14 checker exercises. Lib removed three manufactured DAG cases and four layout, registration and boundary self-tests. KVM removed two self-tests, Emulator one, Debug and PC Product two negative cases each. Real layout, includes, links, registration, owner, manifest and corpus checks remain. These artificial invalid inputs no longer run daily. No functional registration removed. Standalone in-place MinGW x86 Release built the GNU closure and passed 128/128 in 7.82 s. Both embedded inventories matched it by exact name. Lib 49, KVM 29, Emulator 23, host 5, Debug 11, PC Product 11.
7. Execution. The initial three-driver and gate run passed 21/22. Two links to retired scripts now target their historical revision. Final runs include all 19 checks, four slots, private desktops, six desktop and two native audio cases in full. Stage measurement follows P5. Hosted CI was not executed locally.
8. Symmetry. Both brokers and frontend share one explicit launch and ownership contract. The remaining desktop drivers use the existing path. CI builds in place, retaining the five MSVC packages and selecting all six under GNU for the host link options. The independent package selector is explicit. No change to Linux implementations or XP.

| Stage | Small count | Slot s | Wall s | Full count | Slot s | Wall s |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Configure and build | 11 | 8.490 | 4.327 | 8 | 4.534 | 3.308 |
| Inventory, prepare and checks | 19 | 16.816 | 5.364 | 19 | 15.256 | 4.797 |
| L0 | 128 | 15.887 | 4.398 | 128 | 13.024 | 3.522 |
| L1 | 73 | 15.465 | 4.022 | 73 | 14.441 | 5.131 |
| L2 | 0 | 0 | 0 | 20 | 40.826 | 18.036 |

Small run-20080-5214 passed 220/220 in 21.466 s including two modal test compilations and one additional link. Full run-20152-12303 passed 240/240 in 35.036 s. The combined local supervisor took 20.301 s with overlapping L1 and L2. Restart took 18.03 s and package 13.13 s. Two-destination publication took 1.066 and 0.881 s. Times exclude the shared Git handoff. These are single samples.

Input digest 850c4403392bfe280bad69c3aeba7f64c185b9ff9d499172b7cd9cdb19a0027e matched. Final host e318af29588a9b3b52a1da82b77f4c08868554dda1231a8bff6ed0fa97b2afff and DLL e563b1f4a8f177802d58dfdde391a05a6ca424d1ede98b5ad11389472efef8b9 verified at both destinations with fresh timestamps and both INIs and guest media preserved.

## S51 P12 outer adapters

Same P11 package trees and production code. Both runs used four slots, private desktops and all repository self-tests. The 19 checks, 128 shared tests and 93 local tests in the full run matched the previous names exactly. Small omitted only the 20 integration cases.

| Stage | Small slots (s) | Small wall (s) | Full slots (s) | Full wall (s) |
| --- | ---: | ---: | ---: | ---: |
| Configure and build | 5.618 | 4.008 | 5.369 | 3.792 |
| Inventory, prepare and checks | 16.733 | 5.342 | 16.803 | 5.251 |
| L0 | 14.051 | 3.798 | 15.747 | 4.218 |
| L1 | 17.024 | 4.412 | 17.025 | 6.137 |
| L2 | 0 | 0 | 40.371 | 17.319 |

Small run-23643-781 passed 220/220 in 20.859 s. Full run-23711-29890 passed 240/240 in 36.519 s. L1 and L2 overlapped within 19.871 s. Publication took 0.943 and 0.952 s. Full host ad1838e7d887b2b0c91fe8608b69bda34c9de5efa9489de6226307969e698b0a and DLL 34b6cc67e341b7d866b7989a0be50198391cf6994f0e474208bd0188fd2dab63 passed both publication checks.

Review covered eight areas. The three boundary checks used 1.899 slot seconds versus 1.957 before, with no demonstrated end-to-end speedup. Script branch and loop tokens including logical operators fell from 473 to 457 across changed CMake and JS files, a structural proxy only. CI and scripts removed 109 net lines. The outer scanner skips the last layer with no possible outward edge and reads Lib and KVM vocabulary in its existing pass. The compile database resolver owns App permissions, Storage access and teardown, with four extra negatives. Dependency examples exercise the same rule in memory for source and test. CI keeps standalone Lib configuration and runs its manifest and tests inside the shared suites, eliminating the extra MSVC build and test pass. The hosted workflow was reviewed locally only.

## S51 P13 through P21 review and test changes

P13 traced two shutdown paths to the same cancellation event. PCM and the speaker each request cancellation, interrupt a separate wait, then destroy requests cancellation again. Reap after the first request would need to distinguish retained INTERNAL_ERROR from consumed IO_ERROR. No reproduced playback failure. P14 found adjacent writes a path whereas resolve updates an input path. The former has six production callers across three repositories. Preserve argument order and ABI. The CRT aliases already expand to the same functions. Neither production proposal is part of this test delivery.

P15 measured the unset palette diagnostic switch in an isolated 32-bit release probe. Four direct samples were 6596 to 6767 ns per lookup versus 1.57 to 1.86 ns per stored flag. The call is per palette update. Even 60 updates per second would account for about 0.4 ms per second. Keep dynamic behavior without demonstrated guest benefit.

P16 compared 12 interleaved runs per candidate after warmup. The App config test fell from 163.09 / 182.48 / 201.90 ms to 15.71 / 17.16 / 19.18 ms (min / median / max). Pass parsed pairs directly to the DLL contract, eliminating 51 write/read/remove cycles. Storage owns length and embedded or trailing NUL rejection, INI owns malformed syntax, and the host owns the 64 KiB limit and UTF-8 adjacent paths. Removed the App test's INI link and directory replacement. P17 retained linear memory overlap and failure recovery, SB bidirectional completion, window recreation, repeated frame suppression and Win3.1 first-character versus command completion assertions. Similar observations follow distinct state transitions.

P18 selects unit owners from the actual requested layers and checks the host loader and integration namespace. Dropping each of six owners in turn or the host loader from the 240 registered names previously passed planning. All seven probes now fail for the expected missing owner or loader. Actual registration replaces two source spelling checks. P19 keeps literals for include resolution and strips them once for code checks. A diagnostic string containing fopen( now passes while a real call and unauthorized imports fail. In-memory alternating checks on 590 commands gave medians of 299 and 256 ms, five samples each. P20 derives forbidden directions from layers.txt and retains detailed header rules. Reuse of Session and Platform inputs removes two logical reads (43,758 bytes). Combined boundary script wall samples were 1617/1551/1751 and 1956/1566/1651 ms. No aggregate speedup claimed.

### P21 verification

| Stage | Small slot s | Small wall s | Full slot s | Full wall s |
| --- | ---: | ---: | ---: | ---: |
| Configure and build | 10.534 | 5.214 | 5.486 | 4.023 |
| Inventory, preparation and 19 checks | 17.598 | 5.782 | 16.619 | 5.167 |
| L0 (128) | 17.055 | 4.707 | 14.875 | 4.018 |
| L1 (73) | 17.937 | 4.684 | 16.996 | 6.199 |
| L2 (20) | — | — | 39.121 | 16.721 |

Small run-30311-27235 passed 220/220 in 23.646 s with 16 build steps. Full run-30389-23053 passed 240/240 in 35.642 s with eight steps. Four slots, isolated desktop, all self-tests, overlapping L1/L2 wall 19.246 s, dual publication 0.944 / 0.947 s. Same input digest ced4b8e083b7329e88ddf2704b0729fe302a06c5adb819b19c57c6f9a26166f8, fresh product pair and unchanged INIs and media. Timings exclude Git. Independent in-place six-package verification passed the identical 128 tests in 8.34 s.

Eight-area review covered measured test performance, lexical C complexity (79 to 73, peak 16 unchanged), package responsibilities, simplicity (four test sources 602 to 533 lines), narrower links, preserved behavior coverage, execution costs and symmetric owner checks. Script branch and logical tokens stayed at 462. Production sources and XP unchanged.

## S51 P13 and P14 final verification after P21

Owner approved both changes on 878ae6f7. P15 stays unchanged. PCM and Speaker now cancel once per shutdown attempt, wake their own waiters and reap with blocking join. INTERNAL_ERROR retains the worker and resources for retry and maps to IO_ERROR. A handle close failure after retirement consumes the task as before. Startup cleanup still uses destroy where no earlier cancellation occurred.

Both extended fixtures rejected the old shutdown paths in isolation. PCM missed the injected join failure and the Speaker probe caught destroy after cancellation. The new tests exercise retained ownership followed by consumed ownership on retry. The existing lifetime test remains. Product diagnostics use Lib Types CRT names. The first full attempt rejected out_path before input name in lib.types-layout. Preserved the existing parameter name and ABI order and documented the output buffer. All four focused checks then passed.

Four slots, isolated desktops, full run-32365-5006 passed 240/240 in 66.703 s including packaging and dual publication. Independent in-place six-package CTest passed the same 128 names in 8.11 s.

| Phase | Count | Slot seconds | Wall seconds |
| --- | ---: | ---: | ---: |
| Configure and cached build | 148 steps | 63.211 | 18.334 |
| Setup, inventory and checks | 19 | 17.694 | 5.675 |
| L0 | 128 | 33.961 | 10.154 |
| L1 | 73 | 37.733 | 13.587 |
| L2 | 20 | 43.249 | 19.727 |

Ninja command durations plus configure, CTest durations plus serial preparation and observed first-start to last-finish spans. L1 and L2 overlap in a 28.562 s queue. Public header rebuild included. No runtime speedup claimed.

Eight checks covered resource ownership on both outcomes, unchanged audio work and no extra cancellation, unchanged production lexical complexity (231, peak 16), four production files at 868 lines before and after, existing fixtures extended by 27 lines (CC 246 to 253, peak 21), single Base synchronization dependency, unchanged ABI and XP sources, and symmetric shutdown and diagnostic conventions. Public packages refrozen pending owner acceptance.
