# M9 T106 S21 ordered debugger transfers

Baseline bcd7598a. The four admitted commands are XD, XC, XM and XF.
Shared edits are limited to x86-debug and its tests. The App adapter
owns physical effects. No changes to Emulator, x86-ibmpc, Lib, XP or
templates. The XP baseline remains 630 effective sites and 3994 lines.

## Contract and review

The baseline parser synchronously crossed the paused-executor boundary
for every byte, twice for each compare or move pair. Inspection of
command_read_linear and command_write_linear in the command parser,
the driver and Machine debug_memory showed why sending larger ordinary
reads and writes is incorrect. Ordinary requests translate the entire
block before the first bus operation. Transfer faults must preserve the
completed prefix. Comparing two buffers separately also changes the
order of reads from video memory.

The four appended operations share one bounded transfer implementation.
Sixteen addresses fit a dump row and a pair of interleaved responses in
the existing 32-byte payload. The request carries a second low address
for compare and move. No slot growth, new thread, fallback, allocation
or persistent state. Each bus operation uses the existing one-byte
translation and SAS path. XM visits high addresses first when the
destination is higher, including across chunks. XF indexes the complete
validated pattern relative to the command start. XD keeps partial rows,
the original separator, character mapping and terminal cursor. XC and XM
share argument parsing and chunk traversal.

The control thread acquires a paused lease per batch. Machine checks
generation before dispatch and at service. A started request can finish
up to 16 bytes (32 bus actions for pairs) before the next lease check.
This is a change from one crossing per access. Cancellation of an
execution plan remains distinct from resuming the VM. A failed request
returns no response and is never retried. No per-byte cancel polling.

The similar-call sweep used rg for command_read_linear,
command_write_linear and X86_DEBUG_*_LINEAR across src and test.
Interactive XE and its short list still use scalar entry semantics.
XS retains ordered windows. XU, assembler writes and ordinary block
operations retain their existing preflight. No real-mode command or
guest access policy changed. The copied protocol is in-process only.
Other consumers of the shared debugger must implement these operations
when updating. No other repository was modified or required.

## Verification

- linear_smoke checks both move directions, triple batches, pattern
  phase, comparisons, alignment, wrap rejection, short responses and
  simulated pause loss after one fill batch. No write reaches byte 17.
- machine_smoke verifies the entire 4096-byte XD output and next cursor
  using 256 driver requests through the actual Emulator worker.
- command_provider_smoke covers noncontiguous physical pages, overlapping
  reverse movement, alternating compare bytes, unmapped source and
  destination boundaries, preserved prefixes, unchanged failed response,
  invalid sizes and wrapping ranges. The ordinary block write still
  leaves no partial changes on preflight failure.
- A disposable linear fixture comparison checked the old and final
  parser against their respective test adapters. XD sampled 256 start
  positions at each end of the address space with lengths 0 through 33.
  XF, XM and XC sampled 33 offsets and lengths 0 through 65. All 23942
  commands yielded identical output, cursor or memory and bus counts.
  The 5450980-byte transcripts both hashed to
  `ee7f2b413aca406c5b872330eec9d202288175ebe44b7f72c324d2e20b6a093c`.
- A separate probe compiled the actual transfer function with an
  instrumented memory boundary. Across lengths 1 through 16, both move
  directions, dump, fill and compare, inject failure at every bus call
  and also run each to completion. All 1168 traces checked address,
  direction, stopping point and data order. This checks bus sequencing
  with a stand-in, not actual VGA latch output.

## Performance

A disposable command_provider_smoke variant wrapped execute_debug to
count requests on the real paused executor. Compare the baseline executable
built before edits with the probe linked to the final x86 Release objects.
Run BAAB in separate processes, four rotating rounds each, eight samples
per version per command. Time only the provider call using the host
performance counter. Use aligned 4096-byte ranges at 10000h and 20000h.
Verify the last XD row and pattern, equal XC output, and every XM and XF
byte against ABC after clearing the destination outside the timed call.
The isolated pre-build trial also reduced each command to 256 requests.

| Command | Requests before → after | Median ms before → after | Ratio |
| --- | ---: | ---: | ---: |
| XD | 4096 → 256 | 104.1535 → 8.0685 | 12.91× |
| XC | 8192 → 256 | 194.3115 → 7.5645 | 25.69× |
| XM | 8192 → 256 | 214.108 → 6.884 | 31.10× |
| XF | 4096 → 256 | 99.351 → 6.7505 | 14.72× |

These are debugger timings. No Windows startup or guest throughput
claim. Raw times in ms, A baseline and B final.

- XC A [183.176, 167.285, 221.909, 166.401, 228.484, 205.447, 178.515, 220.362]
- XC B [7.28, 9.545, 5.049, 5.378, 5.934, 7.849, 9.438, 10.082]
- XD A [120.709, 91.169, 106.081, 84.605, 102.226, 97.507, 116.582, 134.163]
- XD B [6.276, 8.635, 7.502, 6.65, 7.407, 8.854, 8.913, 11.198]
- XF A [99.851, 98.915, 121.409, 83.148, 95.788, 104.233, 88.431, 99.787]
- XF B [8.968, 6.657, 5.749, 5.606, 8.915, 6.844, 7.494, 6.436]
- XM A [238.649, 179.307, 206.596, 195.035, 228.181, 204.611, 244.915, 221.62]
- XM B [10.289, 10.611, 7.981, 5.195, 5.787, 5.687, 9.277, 4.91]

## Seven-area self-review

1. The paired measurements above show disjoint latency ranges and
   the expected call reductions for all four operations.
2. Same lexical estimate as S20, one per function plus if, while,
   for, case, ternary and logical operators after removing comments
   and strings in the changed files. Production 815 → 827. Parser
   722 → 714, peak 27 unchanged. Machine debug 93 → 113, peak 31 → 35
   from four explicit operation labels. The added loop handles both
   addresses, direction, legal lengths, wrapping and first failure.
   The shared traversal avoids four separate Machine implementations.
   Tests 278 → 308, peak 46 → 61 in the linear test including assertions.
3. No source file movement or new module. One shared parser for
   compare and move, one private Machine transfer implementation.
4. Three production C/header files +113/-126. Three test files
   +100/-6. The shared headers retain existing operation values.
5. No new include edges. The frontend knows no SoftPC types and
   Machine still receives pointer-free values. Shared hashes refreshed.
6. Each changed contract has frontend and adapter coverage as described
   above. Existing negative cases retained. No independent Linux run.
7. Three parallel assignments covered commands, adapter and profiling.
   The coordinator owned protocol review, alternate fixtures, targeted
   tests, full qualification and both publications. A single formal
   build also supplied the measured candidate.

## Delivery

Two full cached x86 Release builds refreshed the timestamp. The previous
EXE was rejected by the freshness check. All three focused tests passed.
The final inventory matched 188 unit, 19 checks and 16 integration names.
215 background cases passed in 314.41 s and eight serial desktop/audio
cases in 17.75 s, including compact_console. No retry. Both CPU fixtures
ran as registered.

Both assets/binary and O:/assets/softpc-win95 received softpc32.exe
with the Dec 17 2026 10:33:43 timestamp and identical SHA-256
`41b607dd2264c84742a8f14bbd16cfd3183736e0009af29259d78fcb291c587e`.
