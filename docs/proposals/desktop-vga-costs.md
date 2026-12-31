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
