# Windows Me startup audio

Compare cold boots on the installed overlay configuration. Correlate guest DMA blocks,
completion timing, queued audio and native endpoint padding before proposing any change.
Keep all probes and captures disposable. Check ordinary playback and repeatability.

## Cold boot evidence

Reused the S44 release object graph and flags. Relinked disposable probes with
copies of nt_sbdsp.c and the Win32 PCM worker, leaving product files untouched.
Used the installed 48 MiB console configuration, Windows Me 1 GB disk via
overlay, and the package fixture's console input method to issue start.
A redirected stdin attempt produced no playback and was excluded. Counted
frames and sampled the performance counter at native submissions, including
the padding queried before the write. Excluded initial empty padding. In the
two detailed repeats also recorded the PCM input to the renderer, completion
arming, callback entry after the progress query and auto-init EOI service.

| Run | Completion request | Completed blocks | Empty refills | Longest estimated gap | Last native write after final callback |
| --- | --- | --- | --- | --- | --- |
| Initial | Normal | 89 | 4 | 42.7 ms | 79.1 ms |
| Repeat 1 | 63 ms | 89 | 20 | 44.9 ms | 37.5 ms |
| Repeat 2 | 63 ms | 89 | 25 | 33.0 ms | 33.7 ms |
| Diagnostic only | 31.5 ms | 91 | 0 | None observed | 187.6 ms |

Normal runs submitted 122464 mono frames at 22050 Hz. Both detailed repeats
had identical pre-gain PCM and non-silent opening blocks. For a refill with
zero padding, subtract the preceding write's padding and accepted frames
divided by the sample rate from the elapsed time between writes. These are
estimates subject to endpoint update granularity and probe overhead. No analog
or loopback recording was taken. Empty padding alone need not be audible.

All 45 detailed empty refills followed exact 1376-frame boundaries and
were within 0.26 ms of auto-init EOI service. The first five scheduled
completions took 86.94, 99.44, 97.93, 97.07, 75.57 ms and 71.71, 90.31,
85.36, 82.69, 70.01 ms respectively. The callback to EOI medians were
0.051 and 0.049 ms, maxima under 0.45 ms. Empty refills ended at 2.68
and 3.00 seconds. Later blocks continued without empty refills.

## Interpretation and next experiment

DspArmCompletion schedules a whole block after enqueue. DspScheduleCompletion
rounds 62.40 ms to 63 ms. The quick event queue converts time to calibrated
CPU work. Real playback drains independently. DspCompleteBlock raises the
IRQ, then AutoInitEoiHook invokes DmaDataToDsp for the next block. With no
lead, late dispatch leaves the renderer dry. Exact causes of individual
dispatch delays within the CPU and host workloads remain unpartitioned.

Halving the delay only in the disposable probe eliminated empty refills but
changed the PCM from zero-based frame 2753 and produced 126177 frames.
Estimated drain after the last completion rose from about 54-55 ms to
208 ms including final padding. Reject this timing shortcut.

Evaluate pacing auto-init completion on the executor with existing accepted
and consumed frame counters and wake notifications. Bound lead in frames,
respect DMA ownership and never raise guest interrupts from the audio worker.
Verify wake frequency, progress accounting across blocks, lack of duplicate
completion and excessive buffering before selecting a design. Keep single
DMA, pause, reset, snapshot and IRQ ordering under regression, including
Windows 95 and both CPU profiles. No implementation or full regression in
this investigation.
