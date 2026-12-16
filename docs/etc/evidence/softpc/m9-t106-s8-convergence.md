# M9 T106 S8 three-way review

SoftPC 21e2c775, NTVDM64 6b52b4d02 and XP SP1
a2f6d7c93aa4f11efc51147566d5961c59a8ef89. Independent peer work in
progress was excluded from counts. No peer sources enter any target.

## Coordinate accounting

[Before and after ledger](m9-t106-s8-coordinates.tsv) uses XP start,
local start, removed and added counts. Compare each side against the
fixed blob with selectedBodies and Git U0. Intersect projected original
lines, retaining shared insertions at arm boundaries verified against
the T103 common-arm ledger. Skip ntthread, NTVDM-only keyba 1072,
#error arms, diagnostic compensation and the six disconnected SoftPC
deletions. Group overlapping physical XP intervals transitively and
place insertions halfway after their anchor. Equality compares XP span
and changed text including comments, independent of local line numbers.
This reused compile-arm evidence with source checks, not a new NT build.
431 paired text paths plus three ROM pairs. All 37 original templates,
37 adapted templates and render.cmake match peer Git bytes. The 70
template edits count once per project and are all shared.

| Group | Before | After |
| --- | ---: | ---: |
| Same | 267 | 268 |
| Both with different text | 20 | 20 |
| Peer only | 73 | 72 |
| SoftPC only | 299 | 298 |

Audit-MirrorDiff over 479 paths gives 82 changed, 637 U0 +2481/-2480
to 637 +2481/-2482 (U3 449 to 450). Removing six whole disconnected
deletions totaling 967 lines gives 631 effective sites, 3994 to 3996
lines. The CPU declaration merge offsets the corrected DSP comment site.
Deleting the obsolete speaker return also changes the XP comparison.

| File | Effective XP U0 +added/-removed | Peer to SoftPC U0, LF |
| --- | --- | --- |
| c_main.c | 42 +75/-18 to 41 +75/-18 | 116 +111/-144 to 114 +110/-140 |
| nt_sbdsp.c | 72 +330/-392 to 73 +329/-394 | 75 +286/-822 to 70 +284/-823 |
| nt_sbmxr.c | 5 +36/-0 to 5 +37/-0 | 7 +31/-7 to 8 +32/-7 |

## Speaker and mixer (P1, P2, P6)

At XP 1493 the WaveOut handle check became a rate check in SoftPC.
D1/D3 now set DspSpeakerEnabled and call SbApplyMixer exactly as on
the peer. Previously the closed D3 assertion failed on capture. A direct
two-line transplant failed the MIDI call counter because SbApplyMixer
also called MidiApplyMixer. Route master to both, voice and speaker to
PCM, FM to MIDI. The sole PCM gate checks rate and transfer status.
A closed D3 survives an archive round trip without host gain writes.
On first open or rate change DspPrepareOutput closes first. Successful
DspCloseOutput resets the speaker to enabled. A new stream starts at
voice gain, consistent with the peer sound_dma_physical_fixture restart
expectation. Active mute survives volume changes. Reset, failed close,
sticky gain/open errors and explicit reinitialization retain their owners.
No archive layout change. XP 1294 now names CallCount correctly and
documents negative cancellation. Peer baseline still spells it CallCout.

At XP 329 both use zero for either zero operand, otherwise the product
of the decremented levels divided by 65535. MixerGain owns the formula
once for PCM and MIDI. The peer uses WinMM for MIDI. Moving this to
Compat or MIDI would export private levels or duplicate the formula.
The mixer test crosses 8 master, 4 voice and 8 MIDI levels in addition
to the raw register sweeps. Device tests observe gain calls and values.

## Calibration and headers (P3, P7)

At c_main 467 keep host_get_q_calib_val. XP cpu4gen.h declares it,
quick_ev.c reads and resets the count through that interface. The peer
qevnt.c reaches accessfn.c and Cpu.GetJumpCalibrateVal, bound through
ev_glue.c and the generated CVIDC binding to c_cpu_q_ev_get_calibration.
The counter bodies agree. Renaming the peer target to the access
function would collide. No forwarding function is needed here.

At 37/51 group CPU headers first and lifecycle with host_callbacks,
then force_yoda and TakeNpxExceptionInt. Restore diagnostic anchors 38,
40 and 53. At 225–229 and 4010 retain single executor event storage and
heartbeat/wait versus peer atomics and event scheduling. ccpusas4 63
needs host_sas_init/term from Compat memory. nt_graph 1007–1009 and
2146 retain independent presentation and AC10 selection. nt_cga 424
and the following span (peer anchor 467) retain dynamic columns and
buffers, independent of any peer rollout.

## DMA alternatives (P4)

At 25 group SAS after nt_sb and use the original EOI include slot.
Use unsigned 0u - count with IU16 wrap. Keep DmaDelta before its first
completion consumer by the local DMA type. Moving it to the later hook
region split another XP site. At 138/522 match the live 65536-byte
DspTransferBuffer and distinguish it from the peer legacy WaveOut
DspBuffer. Snapshot data still copies the same bytes. At 1367/1387
retain local acquisition and peer locking. Both copy SBBlockSize + 1
bytes with i, address, sas_PR8, dma_system_address and DmaDelta.
At 1468 and 2149 preserve accepted/consumed sample progress, suspended
state and queued event ownership versus peer host scheduling.

Static counterfactuals on **pre-S8** DSP files only, selected XP U0
including whole removals. A substitutes the SoftPC block and prototype
for peer inline accounting and the legacy block. B substitutes peer
inline accounting through service and restores the XP block byte for
byte, dropping the prototype. C uses A's XP-shaped calculation with
service at the end of DmaDataToDsp via existing PCM endpoints. No
thread port or replacement of native services was simulated.

| Model | SoftPC sites +lines/-lines | Peer sites +lines/-lines | Live functions / depth | Complexity SoftPC / peer |
| --- | --- | --- | --- | --- |
| A | 73 +330/-741 | 34 +246/-211 | 3 / 3 | 7+6+13 / 7+6+12 |
| B | 75 +340/-676 | 35 +256/-146 | 2 / 2 | 12+13 / 12+12 |
| C | 73 +330/-741 | 34 +246/-211 | 3 / 2 | 7+6+13 / 7+6+12 |

Scope is DMA reader, live block processor where applicable and transfer
service. Count 1 per function plus if/for/while/case/?:/&&/|| outside
comments and literals. B also retains the legacy block (complexity 14),
duplicating the formula in source. All three compute once per live block,
add no state or defensive paths and have three definitions in this slice.
A would save one peer site but cost 55 lines and replace a legacy
WaveOut body with different callers. B would add two SoftPC sites and
leave a body referencing retired services. Neither transplant is a
validated build. C adds caller ordering obligations with no XP savings
over A. [S7](m9-t106-s7-delivery.md) exercised that split locally.
Keep A here and B there pending peer retirement of WaveOut.

## EOI (P5, XP 1303)

AutoStart and auto restore register the hook by IRQ. ExitAutoMode
removes it. Compat dispatches the indexed line synchronously. Checking
line and mode again would duplicate ownership. DmaDataToDsp already
checks reset for auto. Retain negative CallCount (ica_clear_int),
pause, transfer failure and outstanding data checks. A partial transfer
cannot be replaced by the next block. PIC ICW1 clears pending state
locally without a callback. The only local consumer ignores negative
notifications. Peer reset also retires keyboard history via negative
EOI. Keep peer guards pending tests for callbacks racing unregistration
or reuse. Local EOI, interrupt, transfer and archive tests cover
cancellation, reset, rearming and replay.

## Disposition of the 73 baseline peer-only groups

The ledger identifies every anchor. A peer-only coordinate can have a
receiver elsewhere in SoftPC.

| File and count | Consumer and disposition |
| --- | --- |
| c_bsic 1 | Descriptor fields exported for NT debugging. No standalone consumer. |
| c_main 24 | Event insertion, take, wake, IRQ hooks, saved debug context, exception unwind and retirement labels. Keep single-executor dispatch and local simulation stack. |
| ccpusas4 4 | NT mapping and guest range services. Word/dword protected selector casts fix real truncation there. SoftPC publishes the selector registration vector but has no caller setting selectors_set. Revisit on activation. |
| zfrsrvd 2 | Hook include and NPX interrupt interception belong to NT dispatch. |
| ev_glue 2 | Generated private vector and declarations follow the CVIDC binding above. |
| mouse_io.h 2 | Saved cursor location and kind for NT mouse restoration. Standalone uses InPort. |
| sas.h 1 | NT UMB reservation uses C8000h. No local nt_umb owner. |
| timeval.h 1 | NT host_time ABI. No local long adapter required. |
| keyba 8 | Device, held, response and prefix provenance consumed by NT keyboard history. No raw history to return here. |
| ica 3 | ICW1 cancellation, lock and public interrupt bridge serve NT clients. See P5. |
| v7_video 1 | NT mouse video transition, same dependency as mouse_io. |
| video 1 | vd_text_mode already reads the mode table here at a different anchor. |
| host_def 2 | HOST_BOP_IP_FUDGE has no local consumer. Retain actual local CPU style binding. |
| nt_graph 14 | NT console activation, text publication, blocked state, frame bracketing, geometry and palette refresh. Standalone window and text paths have their own owner. |
| nt_sbdsp 4 | PCM include, CallCount, saved virtual step and address progression. See P2/P4. |
| nt_sbfm 1 | NT service activation follows service success. Keep local FM lifetime. |
| nt_sbmid 1 | LastCommand alignment and wrap apply to the WinMM ring. Standalone submits messages directly. |
| nt_sbmxr 1 | Local SbApplyMixer declaration already comes through the device contract. |

## Handoff

Consume HW_INT before ica_intack on both sides. Keep peer atomic take
and real critical section. Do not copy the local cascade lock marker.
For AC10 select attribute_controller.mode_control.as_bfld.background_intensity_or_blink
directly. Clear and replay of an enabled register to 01h may miss the
transition updating get_intensity. Test mode 03h, AX=1003h BL=1,
13h then 12h, repeat AX=1003h with BL=0/1/2, distinguish DAC 0 and 8
after publication and check the packed path. Only SoftPC reproduced
the restore failure. Peer working edits already include the direct bit
and corrected CallCount. No peer validation is claimed.

## Delivery

One production patch covers the seven review items. Three existing
production files +17/-16 and two tests +39/-3. No new helper, state,
fallback or Compat changes. SetSpeaker complexity 2 to 1, other
production decisions unchanged. Seven process samples in ms including
startup for sb-commands were 185.97 150.09 146.52 188.71 171.90 163.15
153.12 (median 163.15), mixer 56.42 41.25 49.27 49.58 59.76 46.52
48.46 (median 49.27). No throughput or speedup claim.

Two full cached x86 builds passed. The stale EXE failed the timestamp
control. Seven focused tests passed and 217 passing names matched the
complete inventory (185 unit, 17 checks, 15 integration). The package
and both published softpc32.exe files in assets/binary and
O:/assets/softpc-win95 matched timestamp and SHA-256
d54eb5d67371646f51da6fa9eaeab9c61266ddcd0e6e4b819258f070a646009c.
