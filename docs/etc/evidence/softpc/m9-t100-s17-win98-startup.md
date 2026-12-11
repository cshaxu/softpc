# T100 S17 Win98 startup investigation

The following investigation entries are chronological. Later causal evidence
and the implementation section supersede earlier hypotheses and pending states.

Latest owner input supersedes the earlier starting point with 98.9. It loads
successfully and quickly reproduces the same FFFF:0ADB DIV16 overflow with
`DX:AX=01CA:BB88`, divisor `00C8`, CR3 `006D2000`. The original snapshots remain
untouched. Subsequent investigation uses 98.9; older observations below retain
their explicitly named source rather than being relabelled as new evidence.

The existing product DEBUG breakpoint at FFFF:0ABA now directly confirms the
98.9 bad input before multiplication or division: `CX:DX=0053:84E1`, AX=0.
Earlier hits at the same boundary returned `000B:820E`. No guest instruction
was patched: existing execution-break/trace commands suspend at instruction
boundaries. The bounded helper stopped upon the first oversized return, leaving
the owned machine paused. This narrows the next inspection to the INT 1A
return/virtual-time path; it does not identify the faulty producer yet.

Owner supplies snapshot 98.8 as the preferred, nearer-to-failure starting point;
98.6 is superseded as the primary reproduction. Both load successfully with the
published S16 x64 EXE and report loaded/paused. Use the original installed base
medium with overlay mode in an isolated package; no guest, original snapshot,
media or product source changes have been made.

Finite investigation: (1) reproduce the supplied snapshot, (2) capture the first
actual exception and its operands, (3) identify the producing path and minimal
repair, (4) before/after regression plus actual setup completion. Historical
side-investigation page-fault captures are context, not this fault's root cause.

98.8 first divide-exception capture, before guest exception delivery:

- `CS:EIP=FFFF:0ADB`, instruction `F7 F1` (`DIV CX`).
- `DX:AX=01CA:4270`, `CX=00C8` (200). The quotient exceeds 16 bits;
  the divisor is not zero. The existing `DIV16` raises `Int0` on its overflow path.
- `CR0=E0000011`, `CR3=006D2000`. Guest code occupies the FFFF segment and
  performs the BIOS-tick to time conversion, including preceding division by
  59659 and subsequent division by 200.
- Guest text contains repeated divide-overflow reports followed by invalid
  COMMAND.COM and a command-interpreter prompt. The executor stack reaches
  `keyboard_io -> idetect -> host_release_timeslice`, consistent with waiting
  for input at that later point, rather than proving a host deadlock.

The earlier first time-conversion divide after reload executes in real mode
with sensible BIOS tick data. This is not yet proof that the later virtualized
time input or CPU arithmetic is correct. The oversized operand's origin remains
under investigation; do not patch DIV16, suppress the exception or claim a
snapshot-format defect from these observations. Native debugger attachment is
diagnostic and perturbs timing; no performance claim uses this run.

A subsequent 98.8 capture stops before the preceding DIV16 at FFFF:0ACE:
the input is `DX:AX=01A1:81A4`, divisor 59659. The guest's immediately preceding
sequence multiplies its BIOS time input by five; this corresponds to tick value
`00538054`, outside one day's range. At the same atomic capture, translated
linear BDA 046C maps to physical 046C and holds `000B7D8C`, within the normal
daily range. Thus the oversized value is already present before division; the
virtualized INT 1A return/guest time adjustment is the next investigation boundary.
This discrepancy alone does not prove which producer, CPU operation or virtual
time adjustment is defective. The conditional debugger run completed and detached.

Raw diagnostic snapshots and helper scripts are disposable S17 scratch. The
debugger detaches after bounded capture. No production repair or completion
claim is made in this investigation record.

## RTC mode mismatch: traced causal chain and bounded repair

Fresh 98.9 replay stops directly after INT 1A AH=0: three real-mode
returns have CX:DX=000B:820E; the first V86 return has 0053:84E1.
A 62-instruction trace shows the Win98 handler reading its tick variable
at C00527F4 and returning that value without calling the BIOS AH=0 path.
A write watch proves this variable initially receives 000B820E and increments
normally through 000B8214. INT 1A AH=1 then replaces it with 005384E1.
The saved caller is FFFF:0AA4, immediately after DOS's set-time call.

Tracing its producer shows INT 1A AH=2 returning CH=83, CL=30, DH=35.
DOS interprets CH as BCD 83 hours and correctly computes the oversized tick
value. A native entry breakpoint proves the actual AH=2 call reaches original
time_of_day through CCPU. The RTC is in BCD/12-hour mode: B=00,
twenty4_hour_clock=0, and its hour 83 represents 3 PM. No CPU divide repair
or BIOS-specific conversion workaround is justified by this evidence.

Independent cold-reset capture proves a preceding initialization defect:
B=00 advertises 12-hour mode, but twenty4_hour_clock=1 and the active hour
converter produce 24-hour values. Writing that same B=00 through existing
DEBUG port I/O flips twenty4_hour_clock to 0. The supplied snapshot already
contains the resulting consistent 12-hour state; restore is not shown to
invent it. This identifies a real cold-init inconsistency, but does not claim
to have recorded the historical write that first changed the owner's run.

The minimal repair adds cmos[CMOS_REG_B] = REG_B_INIT to rtc_init, beside
its existing BCD/24-hour initialization. One statement plus one blank line;
no new API, conversion, timer, guest patch or snapshot-format change. This is
a new selected-path XP mirror difference in base/system/cmos.c. The existing
CMOS device fixture adds 14 lines: fixed afternoon hour, read/write-back of
the real mode register, hour read and consistency assertions. The unchanged
production negative control fails on expected hour 15; repaired x64 and x86
CMOS cases each pass. These focused checks are not full qualification.

For diagnosis only, an isolated 98.9 replay uses existing DEBUG port I/O to
set B=02 before resume. It progresses past the divide-error route but then
shows fatal exception 06 at 001D:0000FE6E. This is not installation success,
and is not proof of the later exception's cause. The original snapshot and
medium are unchanged. The initialization repair does not silently rewrite
valid 12-hour states restored from snapshots. Further startup investigation
and full build/publication/regression remain open; no delivery is claimed.

## Subsequent invalid-opcode investigation

An atomic native watch and a separate guest instruction trace identify the
next immediate failure chain. A Win98 driver instruction at C187568B,
MOV WORD PTR [EAX+6A],001D, executes with EAX=0. It changes the INT 1A
vector from F000:FE6E to 001D:FE6E. The eventual invalid instruction is
66 0F 02 D8 (LAR EBX,AX) at that erroneous target in V86 context; changing
CPU instruction permissions is not a justified repair.

The guest trace proves that controller field +58 is zero on entry and the
conditional branch skips the allocation call entirely. Field +28 is also
zero and supplies the null pointer. Thus this capture does not establish
an allocation failure; the earlier provisional allocation interpretation is
withdrawn. A write watch from controller creation to the later initialization
routine observes no assignment to +58. Code signatures also match the loaded
HSFLOP image pages; nearby ESDI strings alone were not adequate module identity.
These are observations of the guest failure chain, not yet proof of which
SoftPC device behavior caused the controller state. Device initialization and
its actual I/O responses remain the next boundary. No second production patch
or guest modification has been made.

The following isolated replay reaches the same fatal path under bounded native
breakpoints. Actual FDC requests are three SPECIFY commands and SEEK/SENSE
DRIVE STATUS pairs for cylinders 0, 5 and 0. CMOS register 10 is 40, correctly
advertising a 1.44 MB A drive; an empty drive is not an absent drive. Neither
the diskette_io entry breakpoint nor the BIOS DOR virtualization breakpoint
fires before the fatal exception. The latter run completes and detaches normally.
This narrows the pending investigation to driver initialization/enumeration and
its expected BIOS probing, rather than proving a missing I/O virtualization
implementation: the selected ios.c already enables that original path under
SPC386. No change to floppy readiness, guest driver, CPU exception handling or
memory allocation is justified yet. All owned capture jobs have completed.

Further controlled replay inserts the existing 1.44 MB DOS floppy read-only
before continuing. The same INT 1A corruption still occurs; absence of media
alone is therefore insufficient to explain this failure. BDA equipment word
is C821, hard-disk count is one, and CMOS still advertises drive A.

A separate watch traces the preallocation flag to a normal guest startup
instruction at C037B379, conditional on a service returning BL=2. There is no
evidence to justify clearing that flag. Execution breaks also prove the
C1875FA7 device-configuration entry is called. Its observed C1876011 branch
skips configuration because the device type is not 1E. Enumeration before
that call is the next investigation boundary; neither an allocator repair nor
a guest-driver patch is justified by these observations.

Instruction tracing narrows the enumeration failure further: its initial
index test and device-record allocation succeed. The internal request 2D
returns AX=001B at C1875E4D; C1875E50 then branches to C1875F27 and reports
no enumerated device. A separate write watch catches the first 001B store to
that request's status at C1477CDE. The captured stack passes through the
driver's C1875731 timeout callback and its state dispatcher. This explains
why device configuration later skips its geometry/buffer initialization.
The underlying device response or missing response that causes this timeout
is still unproved. No guest patch, timeout extension or floppy workaround
has been applied. Replays rejected by the Monitor state checks are discarded,
not counted as successful reloads or device evidence.

## Absent-drive status response: causal comparison

A native FDC-port trace reaches the original fatal path. After successful A
seek/status probes, Win98 selects unit 1 and sends SENSE DRIVE STATUS 04 81.
The configured A-only machine leaves unit 1 on original gfi_empty_command.
Its SENSE case returns FAILURE, and fla_atomicxqt deliberately withholds the
result phase for a GFI protocol failure. Thus an absent drive becomes a
controller-protocol timeout, instead of a successful status query describing
an absent/not-ready drive. No DSR-reset write was observed in this trace.

A diagnostic-only native override changes just that unit-1 SENSE response:
zeroed status with the requested unit/head, SUCCESS return. No guest byte or
source is changed. GDB detaches normally on this single response (exit 0).
The identical guest request then returns AX=0000, compared with 001B before.
A subsequent execution break reaches C1876174 and writes controller +58=5;
an independent atomic RAM capture after that instruction confirms the five
pages and unchanged INT 1A vector F000:FE6E. This is causal device-path proof,
not a completed-installation or production-patch test. An earlier bounded
observation ended with debugger timeout and target termination; it is not
counted as installation success or guest failure.

Candidate minimal source repair is the original gfi_mpty.c SENSE case: retain
its existing zeroed status, set the requested unit and head fields, and return
SUCCESS. Three added statements, no extra drive, media, retry, timeout, guest
patch, or second backend. The other empty-backend commands are not changed by
this candidate. Extend the existing FDC fixture to distinguish an absent unit
from an installed drive without media and verify actual result-phase behavior.
This second source repair has not yet been applied or qualified. The owned
successful diagnostic instance is paused after buffer initialization; further
startup and full qualification remain open.

Continuing that same single-response diagnostic instance reaches the actual
Win98 Windows-password dialog (username neko). Read-only extraction of the
already rendered Window DIB confirms the image; PrintWindow/desktop BitBlt
were not usable and their black/failed captures are not guest-failure evidence.
Sending Escape only to this task-owned guest window dismisses the dialog.
Win98 then displays creation of the driver-information database (16 percent
at the next observation). This proves further setup progress beyond the
original exception, not final installation completion. All writes remain in
the disposable in-memory overlay. The second source repair remains unapplied.

## Owner-approved implementation and qualification

Owner approves both repairs independently, including the exact three-statement
empty-drive patch. No external source was imported. The retained XP mirror
paths are base/system/cmos.c and base/disks/gfi_mpty.c; upstream identities
remain unchanged in xp-sp1-current-manifest.tsv, and local hashes are updated.

The finite repair ledger has two entries:

| Path | Repair and proof | Disposition |
| --- | --- | --- |
| RTC initialization | Initialize visible B to existing REG_B_INIT beside existing BCD/24-hour converters. Same-register write-back previously changed hour 15 to 83. | Repaired; old-source negative and dual-width positive device tests. |
| Empty GFI SENSE | Return requested unit/head in the existing cleared ST3 and SUCCESS. Previously the real controller withheld result phase. | Repaired; old-source negative and dual-width positive FDC tests. |

The FDC regression uses the original controller port interface, testing absent
units 1-3 with both head selections, exact status bytes and departure from
result phase. Existing installed-A, no-medium and read-transfer cases remain.
An initial test assertion incorrectly expected RQM immediately after data read:
the original controller clears RQM there and returns its prior value on the
next status read. That extra assertion was corrected to check BUSY/DIO clear;
the existing fdc_write polls RQM for the next command. No product timing was
changed. The negative control still fails earlier at the result-phase check.

Similar-issue sweep uses rg over rtc_init, REG_B_INIT, mode converter assignments
and FDC_SENSE_DRIVE_STATUS/put_r2_ST3 in the mirror and Compat. The one cold-init
owner now agrees with its mode byte. Register writes already update conversion
state; snapshot restore intentionally restores explicit saved mode and is not
a cold reset. The installed-drive GFI image backend already returns SUCCESS
with complete status and requested head/unit. Empty-backend recalibration
already returns an error status through a successful protocol result. Other
commands have distinct protocols; no blanket SUCCESS, new drive, retries or
alternate backend is introduced. No other confirmed in-scope defect remains.

Focused proof: unchanged RTC source fails device_contract_cmos at hour 15;
unchanged empty backend fails fdc_smoke at the missing result phase. Final
RTC/FDC tests pass 2/2 on x64 (3.78 s) and x86 (0.73 s). These are actual
controller/device tests, not copies of production logic or guest modifications.

Cached Ninja/ccache builds succeed for both architectures. Complete regression
passes 195 background plus 8 native cases per architecture: 406/406, no skip
or full-suite retry. Background times: x64 143.97 s, x86 122.96 s; native times:
x64 15.81 s, x86 16.93 s. Included are SPC386/SPC486 unit variants, SPC486
product integrations, audio/MIDI, Console/Window, package, mirror manifest,
source/dependency and documentation gates. Build warnings are confined to the
preserved mirror (90 x64, 89 x86); no standalone, public-component or test
warning was emitted. This is not a warning-free mirror claim.

Production changes: two files, +5/-0 (four statements and one blank line).
Tests: two existing files, +33/-0. Relative to XP, the two existing differing
mirror files gain the same five added lines; no original line is removed.
No public eight-tree, snapshot schema, user configuration or original media
change. Counts use git diff --numstat against S17 admission HEAD 710dfe11.

Transactional publication deploys the qualified candidates and verifies SHA-256:

- x86: 5ceb7f116d8776ee9e3ca7d12a68f46738600fe345380bf8d602deb9e097d254.
- x64: 520fc3b609cc03413ad505fffc25508d0579155cf854e6fc52af73aa7293bed1.
- Both embedded build timestamps: Dec 10 2026 17:16:24; independently checked
  against their freshly rebuilt composition objects and build stamps.
- Owner INI remains 403b1e1b8b728fb83f2bbf18ff08cbf5696f20a87f580d75caad482905ffd8aa.

Actual patched-product validation uses the supplied snapshot's disk overlay,
then the existing reset/resume commands and Normal startup. There is no native
response override or DEBUG RTC write in this run. It reaches the Windows login
prompt and continues building the driver database. Installation completion is
still pending at this entry; full automated regression does not replace it.

## Installation-completion boundary

The source-fixed cold-reset run passes driver-database creation and hardware
installation, then reaches personal settings. GRPCONV reports an invalid-page
fault in SHL31.DLL at 0157:7F00CAC3 with EAX=0. The displayed instruction bytes
8B1050FF521C match independently captured RAM. Disassembly shows a dereference
of the interface pointer loaded from the caller object's +8 field. This is a
new guest symptom, not proof of another CPU or device defect.

The diagnostic attempt to use a Console hotkey produced literal p in Monitor;
the resulting psave command was rejected. A subsequent stop also makes save
invalid by the documented Monitor contract; no failed save is counted as a
checkpoint. Read-only native RAM capture succeeded and detached normally.
Restarting that interrupted installation overlay warns of registry/configuration
error and runs Registry Checker. These interrupted-run observations cannot
establish the cause of the earlier GRPCONV fault.

A separate fixed-source instance therefore continues the original 98.9 state,
without cold reset, using only the existing DEBUG RTC port writes to select B=02.
This is explicitly a correction of previously saved RTC state, not automatic
snapshot repair and not a second production path. The FDC response now comes
from the real repaired source without a debugger override. A save attempted
at a later continuation boundary was rejected; it is not counted as a saved
checkpoint. Actual end-to-end completion remains under investigation.

## Remaining display and protection faults

The owner correctly flags the visibly compressed picture. Multiple successive
captures show the IE4 personal-settings dialog compressed into the top part of
the screen, with the lower portion black. Do not dismiss this as screenshot
tearing. Continuing the original snapshot (with only RTC B=02 corrected through
existing DEBUG I/O) also reaches protection exception 0D at 0028:C0001FCE,
called from 0028:C0058FDE. Continuing once shows another 0D at C0002BB6,
called from C00502A8, with yellow/black vertical stripes.

A native atomic capture freezes all threads, then compares the held published
640x480, stride-640 graphics payload with the Window DIB: zero pixel differences.
A second atomic capture includes the SoftPC producer's 8-bit indexed DIB and
palette. Expanding its pixels yields zero differences from the same Window
surface. Painter stride is 640, depth 8, and update depth is zero. Thus the
striped image already exists upstream of the Machine/Session/Window transport;
no Lib scale or screenshot compensation is justified. This does not yet prove
which original video operation produced the earlier compressed picture.

Read-only RAM disassembly places both kernel faults at writes through FS to a
virtualized stack (word at C0001FCE, dword at C0002BB6). The exact segment/offset
that first failed has not yet been captured. Conditioned GP observers after the
blue screen did not reproduce the first exception; each was explicitly interrupted
with a native debugger break and detached normally, rather than counted as a
pass or left to kill the process at timeout.

A new isolated replay successfully saves a task-only RTC-corrected starting
snapshot through the existing product interface. Before login, the normal
640x480 image uses PCDisplay.offset_per_line=80 and nt_ega_hi_graph_std;
published and Window pixels agree. This establishes a same-instance baseline
for the next register/painter comparison. No additional production change has
been made. Original user snapshot, base medium and configuration remain intact.

The approved two-device repairs are independently proven and fully qualified;
S17's actual installation-completion criterion remains open. The remaining
faults stay in S17 investigation, not silently reclassified as passing tests.

## Paused compressed-frame evidence

A subsequent same-snapshot replay reaches login, driver database creation and
monitor installation with a normal image. At the owner-requested save point,
the IE4 personal-settings picture is compressed. The actual Monitor save
returns `Cannot save machine state`; no new snapshot is produced. The machine
is left paused, and the native observer is interrupted and detached normally.

Atomic read-only inspection of this paused instance finds actual plane stride
80, display-state CHAIN2 set, derived display stride 160, and the ordinary
`nt_ega_hi_graph_std` painter. Offline decoding of the captured four-plane
bytes at stride 160 exactly reproduces all 307200 Window pixels. Decoding the
same bytes at the CRTC-derived stride 80 restores readable, normally sized
text and the dialog. These are diagnostic reconstructions, not a production
fix or an installation pass. No process memory, guest bytes or live mode
registers were changed by this comparison.

The earlier native watch stops immediately after the CHAIN2 doubling branch
in `choose_vga_display_mode`, not the packed CHAIN4 branch. A later blue-screen
state has returned to stride 80; therefore the mode transition and later
protection exception must not be conflated. The minimal correction still
requires verifying planar scanout against CPU odd/even addressing and the
existing CGA/text consumers; forcing a universal stride of 80 is not justified.

The failed-save stack contains nested `c_cpu_simulate` / `biosDoInst` /
`c_IOVirtualised` calls beneath the snapshot checkpoint. The existing capture
contract waits up to one second for depth one. This supports a safety-point
explanation, but the exact returned capture status has not been separately
read; the generic message alone is not an error-code trace. Diagnostic RAM
and screen captures preserve evidence but are not loadable product snapshots.
No additional production change or publication is made.

## Controller reproduction and candidate boundary

A task-local extension of the existing VGA fixture calls the real BIOS mode
12h setup and the real port handlers. Sequencer register 4=02, graphics
register 5=10 and register 6=0F reproduce actual stride 80 / derived stride
160 without Win98, snapshot restore or a patched mode selector. The focused
expected-equality check fails (exit one). This establishes a standalone
controller reproduction, not a completed repair.

A read-only mode sweep shows why deleting all doubling is incorrect: BIOS
text modes and CGA 4/5 require doubled units. V7 63/64 also require them and
have sequential-chain enabled; the captured failing planar picture does not.
Other observed planar BIOS modes use undoubled units, while packed 256-color
modes retain quadrupled units. Unsupported/reserved BIOS mode numbers in the
probe are not claimed as additional supported modes.

All current get_memory_chained consumers are display-side mode, pointer and
wrap calculations in ega_mode/ega_prts/vga_mode/vga_prts. CPU decoding has
its own EGA_CPU.chain authority. A candidate is to derive display chaining
from the existing addressing and display flags and use that same result for
stride, wrap and mode-table selection, without changing the CPU state. The
mode-table key must be kept consistent; changing just the stride would leave
low-height planar graphics susceptible to text-mode selection. This remains
a proposed mirror change, not implemented or approved by the existing RTC
and absent-drive repair approval.

## Earlier replay checkpoints and nesting boundary

The earlier checkpoint strategy now succeeds through the existing Monitor:
first save returns saved-and-paused, reload returns loaded-and-paused, and a
second short advance also saves successfully. The second checkpoint was
independently reloaded before the following native observations. It shows
configuration-file updates completed and Windows loading, before the graphical
personal-settings stage. A later save after graphics initialization fails;
there is no claim that the failed attempts produced loadable snapshots.

From the second checkpoint, a one-shot native breakpoint reaches the first
fl_disk_write at F000:EC49 with only the outer CPU invocation on the stack.
A separate replay catches a V86 DOR write of 1Ch through turn_on, rd_wr_vf,
fl_disk_write and c_IOVirtualised, again before a nested biosDoInst appears
on that captured stack. Later samples show two such BIOS continuations beneath
the running CPU. This narrows the investigation to the transition into and
return from virtualized BIOS I/O; it does not yet prove an I/O or CPU defect.
The long depth watch observed only depths three and four and was explicitly
detached normally. The original paused visual scene remains preserved.
No new production change or snapshot-format relaxation was made.

A subsequent entry/return probe checks the actual CCPU_IP separately from
CCPU_save_EIP. The first virtualized DOR operation saves EC4Ch, the BIOS
continuation after the BOP; the diagnostic last-instruction value 3051h is
not the value saved by biosDoInst. An initial return-address-only probe hit
a different nested CMOS operation and is not evidence of the outer return.
With the original native stack pointer also required, the outer DOR return
was not observed during the bounded run. The debugger was explicitly detached
and the replay instance paused. This observation does not prove that Windows
can never return that virtualized operation, nor establish the later protection
exception root cause. No return-address repair is justified by these samples.

## Owner-requested RTC snapshot conversion

The owner explicitly requests updating the original reproduction snapshot for
manual testing, without a backup. A separate product instance loads it, uses
DEBUG port writes to select BCD/24-hour mode and convert the saved 3 PM hour
from 83h to 15h, restores the original selected CMOS index and saves through
the normal snapshot writer. The result is reloaded successfully; independent
readback confirms register B=02h, hour=15h and both internal mode flags true.
Only after verification is the owner file replaced and its destination digest
checked. Final SHA-256 is
92293916dfd3ca174f60dee2afdf793fc16db07cdae272ee06f6d618ba20718c.
No backup was created. This is an explicitly authorized asset conversion, not
a snapshot compatibility path or proof that the remaining installation faults
are repaired. Earlier investigation checkpoints predate this conversion.

## Independent replay after complete RTC conversion

An independent instance loads a task copy of the fully converted owner
snapshot and passes login, driver-database creation, monitor installation,
IE4, power schemes, multimedia, sound schemes and games, reaching system
settings update. Observed frames remain normally proportioned in this run.
A later native breakpoint captures GP at C000150Bh: MOV DS,[ESP+3Ch],
ESP=C438DF70h, selector=04A9h, diagnostic 57 (selector outside GDT/LDT).
The captured CR3 is 006D6000h; full guest RAM and register state are preserved
atomically while stopped in GP. The derived display stride is 80 at capture.
After the debugger detaches, the guest displays fatal exception 0D at
0001:C001140Ch. The saved return frame contains that same EIP/CS pair.
This establishes a real protection-failure reproduction independently of
visible stride distortion. It does not yet establish the first corrupting
operation: the target-range breakpoint may have caught a secondary exception,
and the saved frame must be traced from earlier exceptions before proposing
a CPU repair. The independent instance is paused after the blue screen.

The next kernel-only exception trace records three earlier GP calls with
diagnostic 147 (RETN code-segment limit), at C0291C5Ch, C0293432h and
C00278ADh. These captures do not include the contemporaneous CS limit or
popped return address, so they do not establish an incorrect limit check or
a causal connection to the later invalid-selector failure. A broad trace
also perturbs execution through frequent expected V86 I/O exceptions; its
different early blue-screen result is not substituted for the original case.

The kernel-only debugger is detached normally. A short atomic capture during
IE4 settings shows execution at C000C293h; separate non-atomic samples span
multiple kernel addresses rather than one fixed instruction. Neither finding
proves useful setup progress. A subsequent probe targets only RETN's actual
failure branch, avoiding normal I/O interception. Before it observes a failure,
the graphical window closes and the Monitor reports paused. The cause of this
pause is not established; owner confirmation is requested and the scene is
preserved. The debugger is detached normally, without restarting the guest.
No CPU or display repair is inferred from this incomplete trace.

## Owner manual run after RTC conversion

The owner runs the published x64 binary and reports a brief compressed IE4
frame followed by normal proportions and continued installation. Read-only
surface captures independently show the accessories and additional-accessories
setup stages with normal proportions. This is evidence of transient display
distortion and subsequent progress, not a completed installation or proof that
the distortion causes a protection exception. A narrowly targeted probe on
the invalid-selector failure branch is attached to this run; it does not
intercept the normal virtualized-I/O path. No display or CPU source repair has
been made. The published binary and the earlier task investigation binary have
different full-file hashes; the owner's probe uses the actual published file's
symbols rather than assuming identical file identity.
Subsequent PE section comparison confirms identical executable code, data,
imports and other section contents. The only section-content difference is
three bytes in the build-time string (17:15:33 versus 17:16:24). Thus the
different full-file hashes do not establish different CPU/device code.

The owner run subsequently reaches the desktop and taskbar, but WELCOME.EXE
reports a divide error at 015F:004053CDh. This is distinct from the earlier
kernel invalid-selector exception, and that probe does not fire. The exact
instruction bytes are F7 F6 (DIV ESI), with ESI zero in the error report.
The earlier screen-only transcription of the address is superseded by this
instruction-byte match. The debugger is detached normally before capturing
the owner's paused error scene; no guest instruction is patched.

Retained RAM contains the matching calibration code and a stack consistent
with reported EBP=0067FCD4h, its caller return address 0040531Ah and argument
0002DE60h. The frequency is 001234DCh (1193180), the last start and end samples
are both 262141BBh, and the ten-iteration loop counter is zero. The function
keeps the minimum interval before converting it and dividing by the result.
This supports an actual zero measured interval, rather than only a nonzero
interval lost in conversion. The capture occurs after the exception dialog,
not at each counter call; active address-space mapping has changed, so this
retained-stack evidence does not replace a fresh call-by-call trace.

Read-only comparison with NTVDM64 commit 6b0a13a52 identifies its TMRCMP98
VTD-service clock addon, which expressly leaves original PIT/IRQ0 unchanged.
It is comparison evidence only, not a SoftPC repair candidate by itself.
SoftPC timer zero uses original ideal time plus the original polling-estimate
logic; the latter means coarse ideal time alone cannot establish the exact
failure path without tracing the actual guest requests.

The owner later uses the desktop file manager and supplies a newer saved
desktop state through normal product use. A task-local byte-identical copy
is successfully loaded and paused in the separate investigation instance.
Its SHA-256 is a79f2cf406cb27779a2e83234db4a620a596b19cf1720c4b2ebe1120226671dc.
This permits focused WELCOME reproduction without replaying installation.
The owner's live instance, original snapshot and guest binaries are unchanged.

After the owner permanently prohibits Computer Use, no UI automation is
continued. A read-only process-memory probe finds counter zero in mode 2 with
initial count 1193 in the independent desktop replay. A task-only fixture linked
against the real production PIT repeats latch/low/high reads without advancing
the host heartbeat. With divisor 1193, it observes downcounter increases across
estimated wraps; divisor 65536 has no such increase over the same first twenty
reads. No assertion equates a modulo-counter wrap alone with a hardware defect.
The relevant concern is that original interpolation uses the host interval
while estimated wraps do not issue IRQ0; the actual VTD handling of those reads
must still be traced. Existing PIT units verify that reads do not manufacture
interrupts, but do not validate the guest high-resolution counter's monotonicity.

A bounded PIT-read trace on the idle desktop does not observe a counter-zero
read before explicit normal detachment. A combined PIT/divide probe is prepared
for a manual WELCOME launch, capturing at most ten PIT reads before disabling
that breakpoint and retaining the one-shot divide breakpoint. No repair is
justified solely by this fixture; the manual replay and guest-clock call-chain
proof remain outstanding. No production source change is made.

## Focused WELCOME counter evidence

A read-only FAT16 extraction using the desktop snapshot overlay yields the
original 282624-byte WELCOME executable, SHA-256
6978242ee4468d238cbacb81ccd856b48cac6b0bb75a979ef0265199febd344e.
It is neither executed on the host nor patched. Its import table identifies
41540Ch as QueryPerformanceFrequency and 415410h as QueryPerformanceCounter.
The calibration takes ten intervals around 4000 BSF iterations and retains
the minimum. KERNEL32 returns the fixed frequency 1193180 and routes the
counter request through VxD service 002A0044h.

The retained Win98 VTD service table maps 00050007h to C005293Ch. Its helper
latches PIT zero and reads port 40h twice. At C0052959h it compares the result
with the previous downcounter; a larger reading is replaced by zero, stored
as the new previous value, and subtracted from the current interrupt-period
endpoint. Subsequent positive readings remain clamped until the state is
updated. This is observed guest code, not an invented guest API model.

A task-only fixture exercises the actual production PIT. Applying precisely
that observed comparison to twenty latch reads without heartbeat advancement
yields 19 adjacent equal counter results at divisor 5965 and 15 at divisor
1193; divisor 65536 yields none. The PIT reads are real; the VTD arithmetic
in this fixture is a transcription, not execution of the guest VTD. This
proves the interaction can create a plateau, not that every wrap is defective.

The owner then clarifies that simulated input and probes are allowed; only
Computer Use is prohibited. The separate instance reloads the byte-identical
desktop snapshot and resumes. WELCOME starts automatically. The one-shot
Int0 breakpoint catches EIP 004053CDh with ESI zero and CR3 006D7000h, saves
RAM, and detaches normally. At the actual exception, the calibration stack
contains frequency 1193180 and equal last start/end values 0134EDA9h. VTD
base is 0134E900h, period 1193, and previous downcounter zero: base plus
period is exactly 0134EDA9h. PIT zero is mode 2 with initial count 1193 and
count 1192. Thus the exception-time counter plateau is directly confirmed,
not merely inferred from a later error dialog. A second bounded read trace
is underway to identify the transition into that plateau. No production
repair or guest modification is made.

A fresh process then repeats the desktop snapshot with only the divide
breakpoint, without stopping at PIT reads. It again reaches WELCOME DIV ESI
at 004053CDh with ESI zero. Both calibration samples are 0158F011h; VTD
base is 0158EB68h, period 1193, and prior downcounter zero. The same endpoint
identity holds. This reproduces the owner symptom without frequent I/O
breakpoints. A separate attempt with a high-frequency conditional read
breakpoint instead reaches the guest safe-shutdown screen; its changed
execution is not accepted as a normal-timing result or an additional repaired
defect. All attached debuggers detach normally.

The task Monitor helper also has an old-output hazard on repeated identical
commands: it may recognize an earlier completion still in the Console tail.
Fresh-process reproduction avoids that ambiguity, with an explicit observed
load completion before resume. This is an investigation-tool limitation, not
a finding against the production load contract. The desktop snapshot digest
remains unchanged. Current evidence establishes the exact counter plateau
and divide failure; selecting and validating a coherent PIT/interrupt timing
repair remains open. No forced-positive counter result, guest patch or clock
addon has been introduced.

## PIT clock-domain follow-up

The existing estimated-wrap suppression is not an arbitrary guard. Delivery
5d6fe18ba demonstrated thousands of false IRQ requests caused by reads alone;
T100 R0504 retained that evidence. Removing it would reintroduce a separately
proven defect. The current mismatch is that guess still permits the visible
downcounter to wrap, while that estimated passage cannot advance the actual
IRQ/activation phase. Its budget is the 54925-us host ideal interval even when
the guest programs a 1193-count (approximately 1-ms) period.

A task-local recording-only timer build preserves the arithmetic and captures
VTD port reads without repeated debugger stops. This run reaches the guest
safe-shutdown screen rather than the WELCOME exception; it is not accepted as
a successful WELCOME replay. Its retained ring nevertheless directly observes
a real VTD-read pair with count 1 then 1192, unchanged ideal timestamp and IRQ
request serial, and guessed elapsed counts 54705 then 54707 at divisor 1193.
Other retained pairs show the same class. The known successful original-binary
exception captures remain the evidence for WELCOME itself. Probe source and
EXE exist only in task scratch; published EXE hash remains unchanged.

Source review also rules out blaming the constant calibration callbacks without
checking their gate: original init_q_ratio explicitly disables quick-event
recalibration for CCPU. Time quick events retain the crude conversion of one
instruction per ten microseconds before calibration. This is a separate
instruction-clock mechanism from the PIT read estimator and host heartbeat;
its mere presence does not prove a new defect or authorize a multiplier tweak.
A repair must keep counter phase and IRQ progress coherent, preserve pause and
snapshot rebase semantics, and not substitute fabricated nonzero QPC samples,
WELCOME-specific handling, or restoration of read-generated IRQ storms.

## Running-clock experiment and limits

A task-only prototype gives PIT count updates and heartbeat updates the same
monotonic running-time source, seeded from the existing UTC origin. Time does
not advance while the existing clock lifecycle is stopped. Reads with no
elapsed time retain the count rather than advancing it through guess. It adds
no timer thread, guest patch, forced-positive QPC result or program-name branch.
This is an experiment, not an approved or published mirror repair.

Replaying the unchanged owner-supplied 98.10 snapshot with this prototype
reaches the normal Windows 98 Welcome page. The retained framebuffer contains
the registration, Internet, exploration and maintenance links and Start button,
instead of the original divide exception. This proves that single replay;
it does not qualify all installation paths or the complete desktop experience.

A focused fixture links the actual PIT implementation and substitutes only the
monotonic clock leaf. Fifty explicit 100-us advances produce 5965 PIT counts
and five IRQ requests with divisor 1193. Advancing the host clock five seconds
while paused changes neither count nor IRQ requests; resume excludes that gap.
Capturing PIT state, advancing time and restoring it preserves the saved count
by rebasing the original phase. These assertions pass without fixed sleeps.

An earlier zero-origin variant reached a guest invalid-opcode exception rather
than Welcome and is not a passing candidate. No assertion is made that epoch
selection alone explains every difference between those two runs. The working
prototype also temporarily replaces generic host_gettimeofday, which has BIOS
time-of-day callers outside PIT. Production design must preserve those callers
and narrow the running-clock port to PIT, check full-width sampling on x86,
and reuse the existing clock-failure path. Those refinements and dual-width full
qualification remain outstanding. Formal production sources, published EXEs
and the supplied snapshot remain unchanged by these experiments.

The next task-only prototype restores generic host_gettimeofday byte-for-byte
and routes only PIT sampling through the running-time port. Its monotonic
microsecond sample and accumulator are both 64-bit; the existing quick-event
timestamp still explicitly narrows to its original IUH representation. A fresh
98.10 replay with this narrower x64 executable again displays the normal
Welcome page. Thus changing BIOS time-of-day callers is not required for this
successful reproduction. Both x86 and x64 builds pass the focused real-PIT
fixture, including a 5000-second paused interval spanning a 32-bit microsecond
wrap and snapshot phase restoration. These are focused experimental results,
not full-suite qualification or x86 desktop-replay evidence. Clock-source
failure handling, permanent fixture integration and the final reviewed mirror
patch remain to be completed before production delivery.

Failure injection is now checked on both widths as well: the clock sampling
helper returns status separately from its full-width value; PIT freezes the
last sampled time, marks the existing clock failure flag and requests the
existing CCPU lifecycle exit. The fixture verifies executor readiness becomes
false rather than accepting a zero clock sample as elapsed time. It does not
yet prove the entire asynchronous product fault-notification sequence. Both
focused test processes exit zero. The current experimental source delta is
timer.c +6/-10 and Compat platform.c +39/-4 against the current source with
line endings normalized for counting. This is a candidate diff, not the final
production patch or its fixed-XP diff total. The temporary local declaration
must become the existing Compat header's owned contract on formal adoption.
Full qualification, mirror registration, publication and owner approval of
the new mirror behavior change are still required.

The pre-adoption lifecycle review confirms that the native timer callback only
increments pending ticks and wakes the executor; it never samples or mutates
the proposed running-clock accumulator. PIT sampling and clock start/stop stay
on the existing machine execution/lifecycle path. PIT snapshots already store
activation age, not the absolute host epoch, and restore all three counters
by rebasing through their time provider. No additional persisted clock field
is required by this design. Machine run checks executor readiness both before
and after CCPU simulation and reports IO_ERROR when the clock failure flag is
set. These are source conclusions, not additional end-to-end failure tests.
The existing PIT unit's manually invoked heartbeats assume a fixed increment;
formal adoption must advance a controlled clock in that fixture rather than
weaken the no-manufactured-time assertion or rely on host scheduling speed.

## Owner-requested complete estimator removal audit

Owner requests investigation and a complete cleanup plan, including unused
functions, state and archive fields; old snapshot compatibility is not needed.
No production edits or publication are made by this planning step. Searches
cover timer.c and all src/test/tools references to the estimator symbols and
their wire-field names. A text-only scratch draft supplies the estimate below;
it has not been compiled or replayed and is not the previously tested prototype.

| Item | Current consumers and proposed disposition |
| --- | --- |
| guess / throwaway | Only updateCount calls them. Remove both definitions, declarations and estimator-specific explanatory text. |
| microtick, timeFrig, saveCount, guessesPerHostTick, guessesSoFar | Only estimator, initialization and snapshot capture/restore use them. Remove all five per-counter fields and their initialization and archive plumbing. |
| lastTicks | Used by the estimator, channel-2 synthetic advancement, initialization, setLastWrap assignment and snapshots. Once those synthetic paths are removed, no independent hardware calculation needs it. Remove this sixth field and every remaining write. |
| Channel-2 PMINFO workaround | Forces ticks=2 when sampled progress equals lastTicks. It is another synthetic time source, so remove it with the estimator rather than preserving a channel-specific escape. Its old benchmark comment is removed with its code. |
| estimated and wrap suppression | Exist to suppress interrupts caused by guessed passage. Remove the variable, branch and suppression after all guessed passage is removed; do not merely unsuppress the existing guessed wraps. |
| idealtime, idealInterval, ticksPerIdealInterval | Own the fixed-heartbeat/estimator time domain. Remove the three statics and initialization. |
| getIdealTime, updateIdealTime, IdealTimeInit, getHostSysTime | Remove the three ideal-time functions and the remaining wall-time/ideal-time clamp wrapper. Sample the one Compat running-time port directly at timestamp, elapsed-count and snapshot-rebase/capture sites. |
| COUNTER_UNIT.getTime | Only selects between the two old time sources. Remove the function pointer, assignments, snapshot rebind and null check once all counters use the single port. Remove the now-unused index parameter from the private snapshot restore helper. |
| HOST_IDEAL_ALARM | Repository search finds one definition and the removed IdealTimeInit use. Remove this unused macro from host/inc/host_def.h. Do not remove SYSTEM_TICK_INTV, which still schedules real IRQ backlog. |

Preserve the original selected/excluded conditional framework and line-control
requirements; deleting selected runtime logic does not authorize flattening
the surrounding original conditions or counting existing excluded bodies as
new cleanup. Historical source revision notes are provenance, not live calls.

Preserve activationTime, Count, initialCount, tickadjust, mode/gate/latch and
hardware state-machine functions, setLastWrap, BCD conversion, IRQ backlog and
its quick-event schedule. They represent real device behavior, not the removed
read-frequency estimator. Likewise preserve the native heartbeat for executor
wakeup and other devices, BIOS calendar time, and CCPU quick-event instruction
calibration; this proposal does not merge every repository timer into PIT.

The six removed snapshot fields have packed wire widths 4+4+4+2+4+4 bytes.
The three PIT channels therefore remove exactly 66 wire bytes, irrespective of
C structure padding. Remove their snapshot.h members, archive.c descriptors
and mirror capture/restore assignments. Retain activation_age_microseconds and
all hardware state. Advance the single SCP5 format identifier to SCP6; read
only the current format, without an old-format decoder, fallback or migration
branch. Existing saved assets require an explicit one-time regeneration or
offline fixture conversion before the new executable can load them; do not
silently overwrite external user snapshots during implementation. Reproduction
must retain a same-state fixture, not substitute an unrelated cold boot.

Text-only planning draft, compared against current normalized source:

- timer.c: +7/-225 (includes removal of the single-source getTime indirection;
  excludes final local explanation/line-control adjustments).
- host/inc/host_def.h: approximately +0/-1.
- Compat platform.c and platform.h: approximately +42 to +50 / -4 to -8,
  based on the proven running-clock prototype, owned declaration and final
  lifecycle/error review.
- Compat devices/snapshot.h and archive.c: approximately +2/-9.
- Machine snapshot_image.c: approximately +2/-2 for current format and comment.
- Production overall: approximately +55 to +65 / -240 to -250; net about
  175 to 195 fewer lines. These are current-source edit estimates, not a claim
  that the fixed-XP mirror diff decreases. Removing original estimator code
  increases original-source deletions and requires an explicitly registered
  mirror behavior change.
- Existing PIT and archive tests: provisionally +80 to +120 / -20 to -40;
  root test link configuration adds only the controlled clock substitution.
  Test line estimates are not a prepared/tested implementation.

Validation must distinguish the new full removal from the earlier incremental
prototype: deterministic unchanged-time reads on all three channels, real time
advance in modes 0/2/3 (including divisor 1 and 1193), IRQ count/order, latch and
BCD semantics, pause/resume across a 32-bit microsecond wrap, all-counter phase
restore, archive size/roundtrip and x86/x64 interchange, source failure and
reset/recreate. Repeat actual 98.10 startup with the same-state current-format
fixture, then DOS/Win3.1/Win98 and the prescribed full qualification. In
particular, removing the old channel-2 workaround needs fresh evidence; the
previous successful Welcome replay alone does not qualify that removal.

## Owner closure disposition

On 2026-12-10 the owner declines the broader PIT change as disproportionate to
the demonstrated WELCOME application failure and orders this record committed
and S17 closed. The complete-cleanup proposal above is therefore withdrawn,
not pending implementation. No timer prototype, estimator deletion or SCP6
format change is imported into production. The RTC/SENSE delivery remains
the published baseline. Installation reached the desktop, but WELCOME's
calibration failure remains a documented limitation; its sole use for animation
has not been proven. Task-owned probes and diagnostic instances are retired.
See the [closure record](../../../history/M9-T100-S17-win98-startup.md).
