# T106 S28 P1 Windows 95 navigation fault

## Inputs and scope

05ced949, S27 release 2a6668a6. Installed softpc32.exe matched the
release (SHA-256 07841143F1238E5FF0940F6FB7274E83AAF34E9B235420941F0E4B9DE5F98378).
Snapshot.95 SHA-256 A81E71FD2941509A5237EF4849CDA54556FC62C4FBE52E5D4DA1A68FB87D03AB.
Owner fault.95 SHA-256 99FC302415095BC5EABA7B706F65C6E496741A34E1B9902F599D88EAB3CFEC74.

Private x86 Release runner using the snapshot transaction fixture,
the VM driver and the saved overlay with a read-only sharing guard
on the 504 MiB base image. The snapshot restores 16 MiB. The initial
instant audio fixtures reached the top-level warning. Subsequent
measurements linked production PCM and MIDI instead. Input went to
the emulator queue. No desktop automation or original media updates.

Resume into MIDI playback. After 1200 ms plus the trial delay, move
(-62,-35), wait 200 ms, double-click Recycle Bin, wait 1600 ms,
move (122,14), wait 250 ms and click Up. Hold and release intervals
were 65 ms. Compare guest frames against the normal highest-level
dialog and record kernel faults. Backspace also reached the dialog.
With original timing logic and page-fault logging, extra delays of
500 and 4550 ms produced VMM 0D at C000143C and C000143F. The four
other runs (1850, 3200, 5900 and 7250 ms) reached the dialog.
The register pops there restore FS and DS.

## Causal trace

- The dialog coincides with another 22050 Hz Sound Blaster PCM open.
  DspPrepareOutput calls softpc_sb_pcm_open on the executor. In a
  failing run lib_audio_pcm_stream_create took 172 ms. This is separate
  from opening audio during load. No MIDI decoder failure was observed.
- The heartbeat calls quick_tick_recalibrate. In quick_ev.c the long
  sample rejection threshold is 5 times 54945 us. The 174401 us
  interval was accepted with real 6994 versus ideal 2683092.
  The measured rate includes the host stall. A PIT0 reload of 1024
  generated 203 elapsed periods. issueIREQ0 and timer_multiple_ints
  used the depressed quick-event conversion to deliver the backlog.
  PIC IRQ0 (vector 50h) reached 150 pending. Successive requests
  arrived only 10 retired kernel instructions apart in the trace.
- In a second 0E run (191 periods), 209 vector 50h dispatches appeared
  in the retained trace. At C0003A13 STI followed by MOV EDX,imm32
  lets the next interrupt in at C0003A19 before CLI. Repeated handler
  entries were 90 or 94 kernel instructions apart and consumed 104
  stack bytes each. The return at C002B86A went to C0FCF320 instead
  of C0001430. Execution faulted at C0FCF323 writing FFFFFFEA.
  Other runs faulted at C0FCF573 and C0FCF417.
- The owner saw 0028:C0FCF513. Walking the saved guest page tables
  (CR3 002FA000) across C0000000 through C10FFFFF found 535 occurrences
  of the little-endian return pair C0003A19 and selector 0028 in
  fault.95, zero in snapshot.95. The independent 0D replay had 546.
  These are residual signatures, not a live recursion depth. The
  owner's later save cannot reconstruct the exact first bad return.
  The mechanism matches, the exact fault address varied.

## Isolated controls and recommendation

Skipping the rate update for samples over 90000 us in a diagnostic
probe yielded six normal dialogs with 182, 203, 214, 189, 190 and
190 elapsed periods. A separate candidate reused the existing long
sample reset in recalibrate_q_ratio, changing only the threshold
from tdiff > 5*54945 to tdiff >= 2*54945. No PIC coalescing, new
timer, guest check or audio changes in the comparison.

| Extra ms | Original sample us / periods / result | Candidate discarded us / periods / result |
| --- | --- | --- |
| 500 | 212824 / 211 / dialog | 237298 / 219 / dialog |
| 510 | 183148 / 210 / 0E C0FCF417 | 181347 / 193 / dialog |
| 520 | 177419 / 182 / dialog | 198035 / 207 / dialog |

In the failing pair, requests were 89 kernel instructions apart.
The passing original 500 ms run accumulated 566233 calibration
units versus 63225 for the failing 510 ms run despite similar PCM
latency. A large elapsed count alone does not predict failure.

Prioritize rejecting unrepresentative multi-heartbeat calibration
samples at the existing reset point. Keep elapsed PIT time and test
interrupt spacing separately. The candidate changes one mirror line
(+1/-1 against current source). It is a prototype, not a proven
bound on recursion. Before adoption verify shorter stalls near the
threshold, sustained slow hosts, both CPUs, timer and audio timing,
Win95 cold boot and Me throughput. No full regression, release or
production change in this investigation.
