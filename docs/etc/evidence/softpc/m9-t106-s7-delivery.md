# M9 T106 S7 P1 interrupt delivery and graphics blink

Scope is groups 15/17, 72, 78 and 79 from SoftPC cdfd43b8. Compare
NTVDM64 56c9e1b16 read-only and XP SP1 a2f6d7c93aa4f11efc51147566d5961c59a8ef89.
The peer working copy also had an unrelated c_main include placement edit.
All figures below use the named revisions. No external product is needed
to build, test or run SoftPC.

## 15 and 17 — CPU consumption and cascade

XP c_main.c 4413–4414 in the hook-enabled path previously executed

    cpu_hw_interrupt_number = ica_intack(&hook_address);
    cpu_interrupt_map &= ~CPU_HW_INT_MASK;

The selected implementation now executes

    cpu_interrupt_map &= ~CPU_HW_INT_MASK;
    cpu_hw_interrupt_number = ica_intack(&hook_address);

The IF gate, hook argument, -1 rejection and dispatch are unchanged.
During acknowledgement, ica_accept can issue automatic EOI. Then
ica_eoi, ica_scan_irr, ica_interrupt_cpu, host_set_hw_int and
c_cpu_interrupt post the next event before the call returns. The old
clear erased this new event. The peer consumes it first with an atomic
operation. SoftPC has one executor and keeps the existing bit access.

Both SPC386 and SPC486 ran the IRQ fixture from ROM POST into real-mode
guest handlers. With IF clear the counters stayed zero. With IF restored,
two IRQ5 requests in automatic mode produced one handler entry instead
of two on both original builds. The reordered version passed master cases
but delivered just one of two slave IRQ13 requests on both CPUs.

At XP ica.c 1487 the slave accept originally ran alone. The cascade
path at XP 730 temporarily decrements the existing lock count before
raising master IRQ2. Without an enclosing count it decremented zero.
SWPIC_hw_interrupt recorded the request but skipped scanning it as a
nested call. Use the same count discipline as the PIC poll path.

    ica_lock_set(1);
    line = ica_accept(ICA_SLAVE);
    ica_lock_set(0);
    #line 1488

The host critical section in the peer makes those macros no-ops there.
No new lock or stored state. GCC places the modified call at 1488 and
resumes the unchanged vector calculation at XP 1488. The diagnostic
directive is excluded from effective counts.

Final IRQ tests pass on both CPUs for the eight combinations of master
or cascaded slave, repeated or distinct lines 5/6, and automatic or
explicit EOI. They check IF deferral, per-vector counts through IRET,
no additional delivery after draining, empty cascade, stale rejection
and eight original BIOS timer callbacks. Bounded traces cover progress
in these cases. Checkpoint tests cover PIC initialization, pending IRQ
and CPU event map replay. No new IRET hooks or snapshot fields.

## 72 — graphics palette

XP nt_graph.c 2146 used this test in set_the_vlt.

    if ((sc.ModeType == GRAPHICS) && (bg_col_mask == 0x70))

Use the existing attribute register directly.

    if ((sc.ModeType == GRAPHICS) && attribute_controller.mode_control.as_bfld.background_intensity_or_blink)

The BIOS palette service writes bit 3 from BL bit 0, then sets the text
mask from the entire BL. VGA AC port writes set the mask too. The CGA
and EGA sources have separate mask writers. The graphics palette uses
the controller, leaving text mask consumers unchanged. Packed 256-colour
output bypasses the 16-colour test. GCC still reports line 2146.

The peer uses get_intensity(). Both SoftPC CPUs failed a separate
build with that expression. Restore clears attribute_controller before
replaying the registers. vga_ac_outb updates EGA_GRAPH.intensity only
on a transition. Replaying zero after an enabled state left a cached
one despite AC10=01h. The direct bit also covers initialization and
requires no extra synchronization or redraw. The cache remains unused
by the production decision.

A disposable boot sector in the IRQ fixture ran guest INT 10h calls
for mode 03h, AX=1003h BL=1, mode 13h, mode 12h and AX=1003h with
BL=0, 1 or 2. The probe sampled the DIB after timer processing and
palette publication. BL=2 is a boundary input outside the usual 0/1
pair. This is a mode-switch reproducer, with no claim of running EDIT.COM.

| Guest BL | AC10 / text mask | RGB 0 / RGB 8 on both final CPUs |
| --- | --- | --- |
| 0 | 01h / F0h | black / grey |
| 1 | 09h / 70h | grey / grey |
| 2 | 01h / 70h | black / grey |

Black means (0,0,0), grey (84,84,84). Both unmodified CPUs gave grey
for both entries with BL=2. VGA tests cover the full mask/bit matrix,
including a deliberately decoupled mask, the opposite-state snapshot
replay, text BIOS controls and both DAC widths. The 386 run linked
the same VGA fixture with the SPC386 archive. Actual timed text blink
animation and a physical monitor were outside this test.

## 78 and 79 — DSP disposition

XP nt_sbdsp.c 1017 described StopDspDmaThread(TRUE) at 1020.
SoftPC calls StopDspTransfer before the reset branch. The obsolete
wait comment remains under the no-growth constraint. Removing its
five-line block changed the file from 73 +330/-741 to 73 +330/-746.
Removing just the text would also add an XP deletion. XP 2345 already
had only DSP_MODE Mode despite the descriptions at 2358–2362. These
parameter comments predate the port. Both comments remain in the peer.

XP 46–47 refer to disconnected handles. XP 66, 80–85, 493 and 985
still use thread terms around the active flag and reset. The live flag
tracks the transfer, including restore from DspOutputRate. XP 1250 is
the interrupt description. XP 1631 and 1767 belong to disconnected
OpenWaveDevice and CloseWaveDevice. XP 2453 introduces the replaced
submission loop. These texts all match XP. Further deletions would
change retained XP lines without changing a production receiver.

XP 1468 ends the transfer preparation region. XP 2450 resets the query
count before WaveOut queueing. SoftPC has one live DspProcessBlock caller.
The tested candidate placed DspServiceTransfer after DspProcessBlock(Mode)
in DmaDataToDsp. Current code keeps it inside DspProcessBlock after
DspNumberDmaQueries = 0. No early return splits calculation from service.
Masked or empty DMA returns before both. Service retains failure in
DspTransferStatus for the nt_sb.c status consumer. Backpressure keeps
the accepted count for continuation. A pending completion prevents
double scheduling. Other resume and service callers remain independent.

The candidate passed device_contract_sb_dma, sb_commands and sb_archive
including single/auto DMA, partial writes, backpressure, failure,
pause/continue, cancellation/reset, completion, query increments and
archive replay. XP totals were identical. Peer U0 went from 75 +286/-822
to 78 +283/-819. The caller would acquire an extra ordering dependency
and the original function would end in a queue comment with no service.
Retain the existing call and single block contract. No DSP edits shipped.

## Accounting and review

Audit-MirrorDiff selected XP comparison over 479 paths and 82 differences.
Effective figures apply the [same six exclusions](m9-t105-final.md)
for 967 deleted lines. The peer column uses full LF-normalized Git U0
with NTVDM64 on the left, including inactive code and line directives.

| File | Effective XP before → after | Peer before → after |
| --- | --- | --- |
| c_main.c | 41 +74/-17 → 42 +75/-18 | 117 +112/-145 → unchanged |
| ica.c | 7 +68/-8 → 9 +70/-8 | 96 +645/-174 → 98 +648/-174 |
| nt_graph.c | 7 +15/-19 → 8 +16/-20 | 49 +33/-165 → unchanged |
| nt_sbdsp.c | 72 +330/-392 → unchanged | 75 +286/-822 → unchanged |

Raw 633 +2477/-2478 → 637 +2481/-2480, U3 447 → 449.
Effective 627 +2477/-1511 → 631 +2481/-1513, 3988 → 3994 lines.
The movement of the CPU call touches an existing difference.
The four peer files total 337 → 339 U0 with three extra lines including
one diagnostic directive. This is semantic alignment with two local
correctness constraints.

- Architecture retains CCPU event ownership, PIC cascade and VGA AC state.
- Cyclomatic complexity change is zero in each edited production function.
- No new guard, compatibility route, persistent field or helper.
- File organization retains three mirror bodies and two existing fixtures.
- Git numstat against cdfd43b8 gives production +5/-2 and tests +103/-0.
- Ten alternating process runs per build and CPU timed the boot probe
  through DIB sampling in milliseconds. The medians are 73.35 → 74.145
  on SPC386 and 74.81 → 72.63 on SPC486. The ranges overlap. No speedup
  claim or isolated IRQ throughput measurement.

| CPU | Build | Samples in ms |
| --- | --- | --- |
| 386 | old | 83.13 71.06 80.14 74.89 74.60 70.69 69.95 72.10 68.02 75.98 |
| 386 | new | 85.25 73.58 85.46 77.13 70.40 68.02 75.54 66.22 74.71 65.63 |
| 486 | old | 101.76 68.13 66.86 69.59 74.21 77.99 77.18 75.41 80.47 70.37 |
| 486 | new | 73.02 69.02 69.91 63.11 59.98 72.80 77.65 77.93 73.08 72.46 |

## Release

Both full cached x86 builds passed. The timestamp check rejected the
earlier EXE. All 217 passing names matched the CTest inventory across
185 units, 17 checks and 15 integrations. The candidate and both
softpc32.exe copies in assets/binary and O:/assets/softpc-win95 matched
the new timestamp and SHA-256
ed2fb22f7fd70becc41119afd94cea62da96af563cc1b574ae7ef76edf8ae21b.
