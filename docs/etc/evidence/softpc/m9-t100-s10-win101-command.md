# T100 S10: Windows 1.01 COMMAND input investigation

Owner accepts and closes both deliveries on 2026-12-06; see the
[closure record](../../../history/M9-T100-S10-win101-command.md).
The delivery-stage acceptance statements below are historical. T100 remains open.

## Boundary and reproduction

Investigation baseline: 8f6a95c1, with S9 product code at 18514f29.
The owner's x64 executable matches the publication SHA-256
737e1812513c9f66db40f3c783eb2d89f1cc0181d38be6b03b858cf58de1177c.
The original supplied disk SHA-256 is
13a84dc783658e82978bd5a7568722d92f98da78836cf79fb7fb6177d2ed0e49.

The bounded scratch probe links the existing x64 runtime fixture, VM, original
controllers/CCPU and frame producer. It boots a disposable disk copy, enters
Windows, opens File / Run using its actual keyboard menu, runs COMMAND.COM,
types VER and EXIT, and captures published frames. There is no replacement
keyboard/controller implementation or guest executable patch. Audio is mocked
by the existing fixture and native Window/Session input is bypassed; this
deliberately isolates the reported guest symptom from the host UI.

The initial menu script selected Run without activating it; that attempt is
not counted as COMMAND reproduction. The corrected script presses Enter.
COMMAND shows the DOS 6.22 banner and prompt; VER and EXIT do not echo and
the published frame stays unchanged. This reproduces the screenshot symptom
without requiring the native host window.

## Observations and rejected explanation

An optional link wrapper counts calls to the actual BIOS keyboard service and
to the actual VM keyboard-event adapter. It does not alter their arguments or
results. Ordinary guest input reaches the adapter successfully: the valid
diagnostic run records 40 events before COMMAND and 48 after VER/Enter, all
returning success. The PIC is not stuck in-service (ISR=0); keyboard FIFO and
output-full are zero. The BIOS keyboard buffer head and tail remain equal.
The guest continues BIOS keyboard polling and timer ticks advance. The
observations do not support a stopped CPU or a Machine FIFO delivery failure.

The DOS 6.22 polling path uses INT 16h/AH=11h: one bounded sample progresses
from 38,768 to 51,208 completed calls after VER, with no character consumed.
The read-only guest INT 16h handler implements legacy AH=00h/01h and delegates
low-segment callers to the original BIOS. This establishes an interface
difference, not by itself the full cause of the old application's failure.

Microsoft's archived [Q81740](https://jeffpar.github.io/kbarchive/kb/081/Q81740/)
documents SWITCHES=/K for making DOS use legacy keyboard services. A disposable
CONFIG.SYS-only control confirms the service changes, but a continuous run
without diagnostic pause still fails to echo VER. Do not recommend that switch
as a verified solution for this case.

One diagnostic attempt queued keys immediately after asynchronous resume and
therefore did not deliver them. Its post-resume negative is invalid. Subsequent
diagnostic runs wait for RUNNING, and the compatibility control also runs
without pause/debug observation. Neither the invalid attempt nor pause-induced
guest transitions are used as evidence of normal product input behavior.

## DOS-version control

The available DOS 3.30 OEM boot disk cannot interpret the
existing DOS 6.22-created filesystem correctly: DIR displays FAT words as
directory entries. That is not a Windows comparison. A disposable copy was
formatted by that DOS's own FORMAT, producing FAT12 with eight sectors per
cluster. The valid control copies the original Windows files byte-for-byte into
this disposable filesystem and boots the matching DOS. Read-back SHA-256 checks
confirm all 31 Windows-directory files match their original contents. No
original media is changed; no guest binary is patched or rebuilt.

The same fixture, VM, CCPU, controllers, keyboard adapter and frame renderer
then reach the Windows desktop. File / Run launches the matching floppy's
COMMAND.COM, showing version 3.30. VER is echoed and prints `MS-DOS Version
3.30`. EXIT is also echoed; the title changes to `(COMMAND)`. The probe exits
zero. Do not describe the latter capture as returning to MS-DOS Executive.

| Control | Result |
| --- | --- |
| DOS 6.22, original disk copy, no diagnostic pauses | COMMAND prompt, VER/EXIT not echoed; frame unchanged. |
| DOS 6.22, observed input delivery | VER/Enter's eight events successfully reach the original guest input path; BIOS continues polling empty keyboard buffer. |
| DOS 6.22 plus SWITCHES=/K, no diagnostic pauses | Still no VER echo; switching BIOS service family does not fix this case. |
| DOS 3.30 and its COMMAND, same 31 Windows files | VER echo and version output work; EXIT is echoed. |

## Conclusion and minimal recommendation

The reproducible failing combination is Windows 1.01's DOS-application path
on DOS 6.22, not a missing host-to-guest key delivery or a stopped CCPU. The
matching older DOS environment resolves the reported input failure without
any emulator source change. Recommend a separate DOS 3.30 Windows 1.01 disk;
do not overwrite the owner's existing disk or introduce a Windows-version
special case into SoftPC.

This locates the compatibility boundary dynamically. It does not claim a
complete instruction-by-instruction diagnosis of the incompatible DOS/Windows
internal contract, nor that every DOS 6.22 application or every DOS 3.x build
has the same result. No specific emulator defect has been established.

## Scope and limits

Production, public components, mirror registrations, tests and publications
are unchanged. This investigation does not claim x86, desktop Session input,
audio, DOS-wide compatibility or full regression qualification. No emulator
repair is proposed. Original media hash remains unchanged. The owner's separate
package INI change from Console to Window display is preserved without agent
editing and accompanies this documentation delivery under the configuration
ownership rule. No new EXEs or guest image are published.

Self-review: source/test/ABI/mirror delta is zero. The invalid menu attempt,
invalid immediate-resume injection and invalid DOS 3 filesystem attempt are
explicitly excluded; the final continuous controls establish the visible
failure/success independently of diagnostic pause. Documentation governance and
whitespace checks pass. Disposable probes, logs and media are removed after
these bounded results are promoted; S10 remains open for owner disposition.

## Owner-requested local media delivery

Owner subsequently requests the DOS 3.30 + Windows 1.01 image in the same
external media directory for manual testing. This is a local artifact delivery,
not a repository guest import or another production implementation task; S11's
pending acceptance and CURRENT packet remain untouched.

Reconstructed `dos330-win101-10m.img`, 10,321,920 bytes, using the existing
DOS 3.30 disk's FORMAT /S on an isolated copy. Unlike the earlier floppy-booted
control, the delivered image boots directly from its own hard disk, with no
floppy attached. IO.SYS, MSDOS.SYS and COMMAND.COM match the supplied DOS disk
byte-for-byte. All 31 Windows files match the original Windows directory after
read-back. A simple AUTOEXEC/CONFIG and the original WIN.BAT provide a DOS
prompt and `win` launch without SETVER or another DOS installation.

The actual x64 runtime at 3c0737cb boots the final image with runtime overlay,
launches Windows through `win`, runs C:\\COMMAND.COM and types VER. The captured
frame shows the echoed command, `MS-DOS Version 3.30`, and a new prompt. Probe
exit=0. This is a real guest/runtime check, not native Window/Session or an x86
qualification. No emulator source, production test or EXE change was needed.

Delivered image SHA-256:
d32b00074ad57d8085c10bda04642ba1cb6f0f4f9bb83c389de2bb863f49b769.
The destination hash matches the verified source. The original DOS 6.22 disk
retains its recorded hash, and no existing INI or image is overwritten. Local
scratch build/t100-s10-media is removed after delivery; the user-owned new image
is retained outside the repository. Documentation governance and whitespace
checks pass. Manual acceptance is left to the owner.

## Retained S10 admission packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner requests investigation of COMMAND.COM becoming unresponsive in Windows 1.01. |
| Objective | Reproduce on an isolated copy and distinguish guest execution, keyboard delivery and rendering failure; establish root cause and minimal proposal. |
| Non-goals | No guest binary modification, production repair, unrelated cleanup or external repository changes. |
| Reference Baseline | 8f6a95c1; S9 publications from 18514f29. |
| Candidate Proposal | [Investigation and control results](m9-t100-s10-win101-command.md); no queued candidate consumed. |
| Files And ABI Surface | Temporary actual-runtime probe under build/t100-s10; no production ABI change. |
| Applicable Rules | Documentation guide reading set, execution, architecture, coding, source/research and asset-preservation rules. |
| Verification | Isolated guest boot, Windows COMMAND launch, keyboard injection and execution/frame observations; compare DOS input and Windows application input. No full regression claimed by investigation. |
| Expected Markers | Identify first divergent input/execution state, or explicitly retain an unproven boundary. |
| Asset Needs | Disposable disk/CONFIG.SYS and DOS-formatted filesystem controls only; original Windows binaries copied unchanged; original configuration and media preserved. |
| Reporting Requirements | Separate source inference, dynamic reproduction and unverified cases; report minimal repair and affected paths before implementation. |
| Stop Conditions | No modification of original guest/media; no speculative repair; background jobs bounded to two hours with fifteen-minute no-progress review. |
| Exit Criteria | Compatibility boundary proven by DOS-version control; recommend DOS 3.30 environment without emulator changes; await owner disposition. |
| Original Owner Request | Investigate COMMAND.COM keyboard nonresponse after launching from Windows 1.01 Run. |
| Similar-Issue Sweep | Compare DOS and Windows input, guest keyboard IRQ/BIOS buffer, and frame publication; avoid assuming a full guest hang from missing echo. |
