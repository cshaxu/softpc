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
