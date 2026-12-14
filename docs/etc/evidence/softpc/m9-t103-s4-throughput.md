# T103 S4 guest throughput investigation

## Candidate

At 79878b49 the x86 release CCPU in c_main.c can call
softpc_platform_dispatch_pending_events twice on a slow instruction,
including NEXT_INST. Even if both mailboxes are empty, Compat platform.c
executes two memory xchg instructions (verified in the linked baseline).
The quick path already polls both flags using acquire loads.

In a disposable copy only, start the existing dispatch function with

```c
if (!softpc_platform_has_pending_executor_event()) return;
```

Both flags have binary producers. Preserve the two original consuming
exchanges and their order when either flag is set. A concurrent wake
after a load must stay pending for the next boundary. Keep the signaled
event for HLT. Before shipping, stress concurrent wake, timer backlog,
stop during dispatch and pause/resume on real desktops. Do not modify
interrupt masking, virtual clock rate or XP code.

## Reproduction and limits

Use cached Release machine-smoke objects, firmware and test audio in
private links. Boot a disposable floppy into BIOS mode 13h. Set DS to
1000h and ES to A000h. Use STI or CLI after mode selection. Wrap OUT8
only for port E9h to bracket batches using QueryPerformanceCounter and
QueryThreadCycleTime on the executor. Delegate all other ports.
Check sequential AL markers 0 through 5 and stop via the machine API.
For each timed batch load DX with 8 and clear CX. Clear DI per outer
iteration. Repeat the selected body 65536 times per iteration via
DEC CX and JNZ. DEC DX and JNZ repeat the outer loop. INC AX then
OUT E9h,AL advances the marker. All three bodies increment AX first.

| Body after INC AX, before DEC CX | Work |
| --- | --- |
| XOR BX,AX then INC DI | Register arithmetic |
| MOV [DI],AX then ADD BX,[DI] then INC DI | Overlapping RAM words |
| MOV ES:[DI],AL then INC DI | Sequential VGA writes |

No instruction trace in timing runs. The markers establish completed
loops, without a framebuffer or RAM content oracle. Separate wrapped
dispatch counts for SPC486 register work were approximately 1.049 million
per batch with interrupts enabled and 5.243 million with CLI and an
outstanding hardware IRQ. CPU interrupt map bit 0 stayed set in the latter.
The first shortened instrumentation run still expected nine markers.
Correct that fixture to six and exclude the failed run.

## Results

Four alternating process pairs per case. Use the mean of the last two
batches with matching IRQ state per process and compare median times.
The first baseline used the archive object. The candidate was linked
explicitly, so repeat with matched object order below.

| Profile | IRQ state | Register ms | RAM ms | VGA ms |
| --- | --- | --- | --- | --- |
| 486 | STI | 72.90 → 64.16 | 112.96 → 104.74 | 107.24 → 98.93 |
| 386 | STI | 74.83 → 59.70 | 118.01 → 103.22 | 111.61 → 98.93 |
| 486 | CLI pending | 173.20 → 85.07 | 232.75 → 137.98 | 206.61 → 124.54 |
| 386 | CLI pending | 170.86 → 86.79 | 231.38 → 135.38 | 207.77 → 123.09 |

Repeat on production SPC486 with STI, explicitly linking platform.c in
the same position on both sides. Six pairs per case, reversing order
each pair. Report median paired baseline/candidate minus one. Separate
time medians need not produce the same ratio.

| Work | Median ms | Throughput | Range | Faster pairs | Median cycle ratio gain |
| --- | --- | --- | --- | --- | --- |
| Register | 78.07 → 65.29 | +20.1% | −7.5% to +23.2% | 5/6 | +21.5% |
| RAM | 123.78 → 111.64 | +10.1% | −11.3% to +13.7% | 5/6 | +10.6% |
| VGA | 118.68 → 105.95 | +12.6% | +9.4% to +17.3% | 6/6 | +13.4% |

An exploratory partial LTO link of c_main, c_page, debug and platform
showed no consistent advantage with CLI. Do not prioritize this option.
A five-HLT loop with STI completed five batches on both variants in
about 350 ms total each, under 2 million executor cycles each. This is
a wake smoke, not a wake latency guarantee. In a separate baseline probe,
eight sets of 512 direct nt_graphics_tick calls alternated no input
with a one-pixel horizontal InPort movement alternating direction per
tick. Idle after warmup cost 0.014–0.016 microseconds per tick, movement
49.8–53.6 microseconds including input and forced refresh. This excludes
the window, guest cursor driver and concurrent frame consumption.

Private candidate platform-failure, cpu-profile and machine smoke tests
passed on SPC386 and SPC486 (six executions). Platform-failure compiled
the altered file directly, the other four used its linked object.
Coverage includes simultaneous wake and clock, wake retained on callback
exit and empty dispatch. No production build or publication changed.
These measured loop gains cannot predict Windows desktop speed. Next
measure protected-mode work and real guest display activity with matched
output, then qualify the single Compat change if admitted.

## P2 empty dispatch delivery

P1 above was the investigation. The first production optimization adds
one early return to Compat platform.c. Git numstat against e3bff6ed for
src and test is +1/-0 production, zero test changes. No mirror changes.
The packaged x86 disassembly checks the two flags and returns without
either xchg on the empty path. Event order and HLT signaling are unchanged.

Both CPU profiles passed existing clock backlog, stop during dispatch,
wake, pause and resume cases. A temporary extension of platform_failure_smoke
issued 50000 wakes from a producer thread per CPU profile, waiting for
each executor callback before sending another. Both completed with exact
counts and no pending flag. The first probe used a C99 loop declaration,
corrected for the GNU90 fixture before execution.

A private machine link booted the Windows 95 disk in overlay mode with
48 MiB. Suspending the heartbeat for 100 ms at 20 seconds and restarting
it yielded 837 callbacks through 45 seconds, 778 with paging enabled.
The machine stopped and was destroyed normally. This checks progress,
not desktop appearance, frame rate or end-to-end speed.

Full cached x86 build and repeat passed. The stale executable was rejected.
184 units, 15 integrations and 17 checks passed. Both published copies
match SHA-256 `1c2b78229233e5ff9e029912bd7932288c76edd6aba096d38a31409c8df6e362`. The two INIs,
three snapshots and Windows 95 base image retained their hashes.

## P3 inactive debug callbacks

At 8d4b12a8 even a normal run entered Machine functions to discover that
no debug plan or watch was bound. The private Compat header now tests
the same executor-owned pointer before calling Machine at instruction
start, retirement and operand access. CCPU sees only an opaque type.
Machine still binds and clears the pointer. Reads forward the value
already fetched. There is no second flag, polling interval or CPU loop.
The packaged x86 code tests the binding before the calls. The two
production files change by +38/-25. XP and shared components are unchanged.

The CPU profile fixture now wraps the active retirement handler. Bind a
two-instruction trace and inject wake after one NOP, with and without
a pending hardware interrupt. Check one retirement, EIP 7001h, unchanged
AX and no acknowledgement. A preexisting wake with no binding must stop
at 7000h before the NOP.

Repeat the three bodies above with STI, using matched private links of
c_main.c, c_page.c and debug.c with the cached release flags. Alternate
baseline and candidate order across five pairs, then six with the added
objects placed first. All 132 runs completed markers 0 through 5. Discard
the first batch and sum four batches (2097152 inner iterations per run).
The table gives the median of eleven paired baseline/candidate ratios
minus one for elapsed time and thread cycles. Times are separate medians
in ms. The range covers every paired elapsed throughput change.

| CPU | Body | Old ms | New ms | Throughput | Range | Work per cycle |
| --- | --- | ---: | ---: | ---: | ---: | ---: |
| SPC486 | Registers | 221.16 | 210.60 | +13.6% | -26.1 to +23.1% | +11.1% |
| SPC486 | RAM | 381.79 | 345.38 | +15.2% | +9.8 to +80.2% | +12.4% |
| SPC486 | VGA | 349.54 | 347.57 | +7.4% | -11.3 to +23.9% | +9.1% |
| SPC386 | Registers | 237.93 | 183.48 | +12.6% | -4.8 to +69.0% | +11.4% |
| SPC386 | RAM | 426.42 | 407.82 | +8.4% | -21.3 to +37.1% | +8.7% |
| SPC386 | VGA | 340.82 | 378.02 | +7.8% | -15.2 to +13.0% | +5.7% |

Both groups improved register and RAM medians on both profiles. SPC486
used fewer cycles in all 22 register and RAM pairs. VGA was variable.
SPC486 VGA group medians were +0.6% and +11.8%, and SPC386 VGA took
longer by unpaired median. Do not extrapolate to desktop performance.
A separate 48 MiB Windows 95 overlay link recorded 837 callbacks in 45 s,
781 with paging, and graphics after a 100 ms heartbeat interruption at
20 s. This checks progress only.

Full cached x86 build and repeat passed. The stale EXE was rejected.
All 184 units, 15 integrations and 17 checks passed. Both publications
match SHA-256 `f10d2a028c7181278980eed09f79e4703dfed7528a04ea7f5fc048cba594fbc8`.
Both INIs, three snapshots and the Windows 95 base image kept their hashes.

## P4 private debug binding

P3 exposed the executor binding to Compat so three inline wrappers could
check it. Restore the P2 declarations and keep the sole pointer static in
Machine. Compile only debug.c and its c_main.c and c_page.c callers with
GCC link-time optimization. Both archives use CMake IPO for plugin-aware
indexing of their object libraries. Plain ar and ranlib failed to index
the CPU symbols. One link partition keeps the pointer local and avoids
serial partition warnings. This adds link work for each machine consumer.

The initial private link retained register throughput, but a one-partition
archive link lost 9.5% against P3 on SPC486 register work. Plain inline
still left three calls per CPU binary. Require inlining only for retirement.
The released program and both CPU profile tests have no direct calls to
the four debug callbacks in objdump. No XP or shared file changed.

Use the same S1 source count for the two production files. Count one per
function and one per if, loop, case, conditional operator and short-circuit
operator. Exclude comments, preprocessor definitions and compiler attributes.

| Revision | Lines | Functions | Total CCN | Peak CCN |
| --- | ---: | ---: | ---: | ---: |
| P2 8d4b12a8 | 300 | 10 | 86 | 30 |
| P3 8357a831 | 313 | 13 | 89 | 30 |
| P4 | 299 | 10 | 86 | 30 |

Production +24/-38, CMake +9/-1 and CPU profile test +7/-8 against P3.
The three fewer entries explain the CCN reduction. Decision count stays
at 76. The callback subset alone goes from 36 to 33 with peak 13 to 14.
The test stays at 116 CCN. Inject wake through OUT E9h,AL during the
first instruction instead of intercepting the retirement function. Check
one retirement and IP 7002h before INC or IRQ acknowledgement. The
preexisting wake case keeps IP 7000h with no binding. Separate NOP and
special retirement controls remain.

Repeat the P3 STI workloads on one logical processor after qualification.
Use private machine links for P2 and P3 with their corresponding debug
and CPU objects and the P4 build's Machine archive and VM objects for P4.
Run all six orders twice per CPU and body. All 216 runs passed the marker
checks. Times below are separate medians for four measured batches after
one warm-up. Percentages are medians of twelve paired throughput changes
for equal work. The range and work per thread cycle refer to P3 as baseline.

| CPU | Body | P2 ms | P3 ms | P4 ms | vs P2 | vs P3 | Range vs P3 | Work per cycle vs P3 |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| SPC486 | Registers | 254.31 | 216.76 | 206.79 | +13.0% | +6.3% | -14.7 to +36.5% | +3.0% |
| SPC486 | RAM | 385.31 | 343.27 | 336.47 | +10.8% | +1.8% | -18.6 to +11.7% | +0.8% |
| SPC486 | VGA | 314.91 | 279.96 | 262.38 | +7.9% | +0.6% | -17.7 to +40.1% | -1.3% |
| SPC386 | Registers | 196.88 | 208.22 | 183.27 | +18.9% | +11.3% | -29.0 to +24.7% | +10.1% |
| SPC386 | RAM | 362.82 | 315.42 | 294.94 | +10.9% | +5.8% | -15.9 to +51.1% | +4.1% |
| SPC386 | VGA | 312.72 | 329.11 | 305.44 | +5.8% | +6.2% | -7.2 to +19.2% | +5.5% |

Retain P3's gains over P2. Individual comparisons vary in both directions.
An earlier six-order private trial showed -4.2% on SPC386 RAM versus P3.
SPC486 VGA cycles disagree with wall time. No stable incremental VGA
gain or whole-desktop speedup is claimed.

Full cached build and repeat passed (39.2 s and 8.2 s with warm caches).
The older timestamp was rejected. All 184 units, 15 integrations and
17 checks passed. Both published EXEs match SHA-256
`4e3f1c2cf548c613ad9f8cac0f817fbf5b18bbb013165167e4953f3bd721efee`.
Both INIs, three snapshots and the Windows 95 base retained their hashes.

## P5 masked interrupt decision

Keep P4 production code. A pending hardware IRQ with IF clear suppresses
CCPU quick mode. It also makes the CPU fetch the next instruction from
the current mapping. Removing that work is observable.

Use P4 (3ff98873) cached x86 objects and private CCPU links. Both
profiles reproduce late acknowledgement when simply extending XP's
condition. STI goes directly to NEXT_INST and can leave quick_mode set.
Recomputing the boolean at fetch fixes that case. Check NOP, STI followed
by NOP, POPF and IRET with the existing PIC wrapper at the expected IP.
The NOP case also covers -1, 0 and 255 acknowledgements.

Even with the boolean recomputed, a sequential fetch executed INC BX
instead of DEC BX after switching CR3, invalidating the code translation
with INVLPG (486), or wrapping 16-bit IP in a non-page-aligned segment.
The isolated probes map 7000h to 8000h for the next instruction and
distinguish physical 10100h from 100h for IP wrap. P4 returned FFFFh
and the relaxed version returned 1. The retained regression starts at
0710:FFFF with IF clear and INTR asserted. Wrapped fetch finds STI and
NOP, sequential fetch finds CLI and NOP. Require one acknowledgement
at IP 2 and a cleared pending bit. Both profiles pass P4 and reject both
unsafe variants. The fixture grows from 503 to 522 lines and 116 to
119 total CCN, peak 24 unchanged. No production CCN or size change.

For the controlled comparisons use P3's equal-work protocol with a fixed
logical processor and all six orders per group. Assert INTR through
host_set_hw_int at marker zero for CLI. Compare only matched marker
intervals with the requested IRQ state on both ends. All 24 measured
intervals per cell qualified. Discard a preliminary mismatched baseline
link that ran an overlay probe instead of the timed floppy. Require five
completed batches before accepting a timing run.

Both corrected variants pass the isolated CPU controls. Fetch goes
through RESUME_FETCH when the masked IRQ is present. Clear forces slow
execution at MOV CR, INVLPG and IP wrap. Two other experiments leave
XP unchanged and add platform.c alone or with lifecycle.c to P4 LTO.
Each group of two candidates and its own control ran 216 times across
both CPUs, three bodies and two interrupt states. Median paired throughput
changes in percent follow, in register / RAM / VGA order.

| Candidate | CPU | CLI with IRQ | STI |
| --- | --- | --- | --- |
| Fetch | 486 | +1.9 / +6.9 / +7.9 | -1.4 / -0.6 / -7.3 |
| Clear | 486 | +35.3 / +33.2 / +33.5 | -9.4 / -4.5 / -5.0 |
| Fetch | 386 | +7.8 / +12.4 / +0.3 | -10.5 / -2.3 / +6.7 |
| Clear | 386 | +36.8 / +37.0 / +27.2 | +5.6 / -8.4 / -4.5 |
| Platform | 486 | -9.8 / -0.5 / +5.4 | -7.8 / +2.9 / +10.0 |
| Both | 486 | +3.9 / +3.9 / -0.2 | -2.6 / -1.8 / +14.6 |
| Platform | 386 | -6.5 / -4.1 / +2.0 | -0.8 / -1.3 / -0.9 |
| Both | 386 | +6.2 / -0.3 / -3.3 | +2.1 / -1.0 / -3.8 |

Clear lost 10.9% register work per thread cycle with STI on SPC486.
A 45 s P4 Windows 95 overlay sample with 48 MiB counted 1509179 of
555646481 instruction starts with only masked INTR (0.27%). A relaxed
instrumented trial dropped out of paging and graphics twice across three
starts, once stopping at CS base 6DF0h and IP 72Ch. Subsequent short
runs including uninstrumented controls also progressed normally. No
specific cause established for the intermittent guest symptom. The
isolated correctness failures and common-path costs independently rule
out deployment. Keep the XP ledger at 818 effective sites and 4952 lines.

Full cached x86 build and unchanged rebuild passed. The older timestamp
was rejected. All 184 unit tests, 15 integrations and 17 checks passed.
Both publications match SHA-256
`cdcfed233a0e164d347c948fd3f2ef3edc8160840a3ed19531e7e3fec532173c`.
Both INIs, the three snapshots and the Windows 95 base kept their hashes.

## P6 memory and translation decision

Retain the P5 production build at 405e8e57. The repeatable improvement
was concentrated in a word crossing two pages. Ordinary accesses did
not establish a consistent gain across SPC486 and SPC386.

### Controlled trials

Link private machine probes against the cached x86 release with the
selected replacement objects before the archive. Stop the host clock,
drain pending work, clear IF and pin each comparison to one logical
processor. Run actual 16-bit guest loops. Time five batches of 262144
iterations between OUT markers using QPC and thread cycles, discarding
the first. Check accumulator markers, BX and the last physical word for
memory loops. Each pair compares 1048576 iterations per executable.
The register control increments AX and XORs BX with AX. Memory loops
increment AX, store it and add the word back to BX. Advance DI by two
for streams. Separate consecutive physical frames by 8 KiB under paging.
Hold DI at 4095 for crossing. For conflict use EDI with a 32 KiB stride
masked to 38000h, cycling eight pages with identical bits 14 through 12
in a four-way TLB. Compare only like workloads.

- Four balanced orders per CPU and workload tested extra LTO for
  c_tlb.c, ccpusas4.c or both. TLB alone gained 6.9% in the paged
  SPC486 stream but lost 17.7% unpaged. Physical access alone was flat
  on that paged stream. Both lost 3.1% there and 6.3% on SPC386.
- Four more orders tested partial inlining, a RAM/ROM byte-copy
  replacement and factoring out the TLB search. None improved both
  paged streams. GCC merged the factored helper back into lin2phy.
- Six permutations tested keeping the search out of line with cold or
  noinline. Disassembly of usr_chk_word showed direct page_index and
  page_address probes. Missing translations and unavailable access
  modes used the original search and walk. Crossing gained 14.6% and
  12.3% respectively on SPC486 and 16.3% and 15.3% on SPC386.
- Six permutations tested adding c_addr.c alone and with c_tlb.c to
  the P4 LTO scope. Combined SPC486 unpaged throughput rose 15.0%,
  paged throughput fell 0.1% and register throughput fell 17.8%.
  Address decoding alone lost 2.9% and 1.8% on the two paged streams.

### Confirmation against the unchanged archive

Ten alternating pairs per row for the cold helper. Percentages are
paired baseline time or cycles divided by candidate minus one. Positive
means more work per unit. The range is for elapsed-time throughput.
The register spread shows why a small positive median is inconclusive.

| CPU | Work | Median % | Range % | Wins | Work per cycle % |
| --- | --- | ---: | ---: | ---: | ---: |
| 486 | Register | +0.3 | -18.8 to +19.6 | 5 | +0.9 |
| 486 | Unpaged | -2.5 | -18.9 to +21.6 | 5 | -3.7 |
| 486 | Paged | +3.4 | -9.3 to +74.6 | 7 | +3.3 |
| 486 | Crossing | +16.2 | -7.2 to +24.2 | 9 | +14.8 |
| 486 | Conflict | +2.9 | -6.3 to +8.7 | 7 | +1.1 |
| 386 | Register | -6.3 | -21.3 to +2.2 | 3 | -5.1 |
| 386 | Unpaged | -0.9 | -8.5 to +11.9 | 4 | -2.7 |
| 386 | Paged | 0.0 | -11.1 to +77.5 | 5 | -3.0 |
| 386 | Crossing | +9.5 | -1.5 to +18.0 | 9 | +10.0 |
| 386 | Conflict | -1.8 | -13.6 to +29.8 | 4 | -0.6 |

A crossing word requires checking both pages before access and then
translating the split bytes. That amplifies hit cost. These trials
do not measure how often a desktop crosses pages or predict its speed.
No compiler change, XP edit, new dispatch path or runtime state ships.
The ledger stays at 818 effective sites and 4952 lines.

The CPU profile regression executes MOV, XCHG and MOV at a data page
boundary. Verify both accessed bits before writing, both dirty bits
after writing and a guard byte in the adjacent physical frame. The
test file grows from 522 to 557 lines and 20 to 21 functions. Total
source CCN rises from 119 to 120 with peak 24 unchanged. Production
lines and CCN are unchanged.

All 880 timed probe processes completed their result checks. Full
cached x86 build, repeat and stale timestamp rejection passed. All
184 units, 15 integrations and 17 checks passed. Both releases match
SHA-256 `ec45fab82613aa28f58cdeeed9ab72ce9d3bb6a350ca400721ae295a486df143`.
Both INIs, three snapshots and the Windows 95 base retained their hashes.
