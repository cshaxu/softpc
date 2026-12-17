# Desktop Startup Hang Investigation

Owner admits T100 S19 after accepting S18. Reproduce the supplied START-to-desktop
hang before identifying its cause. Baseline is 7d02b783; the supplied EXE matches
the released x64 SHA-256. The actual current configuration selects the installed
Win98 medium and Console display. A directory name is not guest OS evidence.

Finite investigation ledger:
1. Verify executable/configuration/process and medium ownership.
2. Reproduce with disposable overlay; record guest progress, native thread state,
   input responsiveness and display separately. No Computer Use.
3. Compare S18 against its prior released executable on identical starting media
   if a hang reproduces; do not presume a regression or dismiss a real stall.
4. Identify a concrete failing path and propose the smallest justified repair.

Preserve original media/configuration/snapshots and the independent Win98
investigation. No guest binary patches, PIT redesign or unapproved mirror diff growth.
Native probes may read process memory and inject monitor commands. All owned
processes must exit before scratch cleanup; do not leave disk owners behind.

## Floppy-driver isolation experiment

Owner additionally asks whether disabling the guest floppy driver permits
installation to continue. This authorizes configuration changes on a disposable
disk copy, not modifications to the original medium or a production workaround.
The sibling comparison is no longer an investigation prerequisite.

The captured OUT 3F2h handler matches HSFLOP.PDR at file offset 19370:
its instruction sequence matches the loaded handler after address relocation
and VxD service-call resolution. It deliberately rewrites saved client SS:SP.
This establishes driver identity, not that the rewrite violates its contract.
The first 100,000 recorded instructions do not return through the ROM helper's
return BOP. Repetition includes ordinary path/DBCS processing; this limited
trace alone does not prove an infinite loop or the root cause.

A fresh disk copy differs initially only in the three directory-entry extension
bytes HSFLOP.PDR -> HSFLOP.OFF. No driver binary, registry or other configuration
was patched. With the released EXE, this experiment reached a guest 0D exception
at 0028:C00015E1, called from 0028:C006C211, rather than completing installation.
An Enter attempt did not visibly clear the exception. A native stack inspection
at this point found no biosDoInst frame. Thus preventing this driver's loading
changes the execution path but has not supplied a working installation bypass.
Renaming a driver file is not equivalent to disabling its device in the hardware
profile; the latter remains untested. Do not conflate the new exception with the
original personal-settings stall or claim either root cause is established.

The diagnostic image's source SHA-256 was
022ae0c0cc6df9dee8b68a79309379ed49937794fb4d6bf1ec9d98c4d0f421df;
the initial renamed copy was
c1e18b25caeeb800f2d6f270d97420fe3d2eb9bb4a9330de05c9d35669dd9ec7.
HSFLOP.PDR SHA-256 was
19eb2a5fab46533eaa5031c2a07abe62499b4b2f21bcc924644aa1edcce79b02.

Subsequent replay of a fresh identically renamed copy with a conditional GP
diagnostic reached the desktop after completing IE4, multimedia and accessory
personal settings. The owner observed the progress. The C00015E1 probe count
was zero. Welcome then displayed an application error, and the owner later
captured a different 0D at VMM C00014AD, called from VTDAPI C0058FDE. Both VMM
addresses decode as IRET, but identical opcodes do not prove identical causes.
The desktop result supersedes any inference that disabling HSFLOP invariably
fails before desktop. It does not establish a stable workaround.

The later blue-screen RAM was captured. A subsequent timed GDB attachment
terminated its debuggee when its timeout killed GDB; that process exit is a
diagnostic-tool side effect, not a spontaneous product crash. Further replay
uses a task-local GP logger without an attached debugger. It captures the first
IRET legality failure's internal fault code, CPU state and RAM after the failure
has occurred, without changing guest state or the released executable.

Owner confirms the VTDAPI blue screen appeared without any input. A later
run captured a first IRET failure before the displayed blue screen: VMM
C0001525, internal code 122 (FAULT_IRET_SELECTOR), selector zero. At ESP
C2783F94 the return frame begins EIP=0000003B, CS=00000000, EFLAGS=00000286.
Rejecting this null code selector is correct; weakening IRET checks is not a
repair. The preceding recorded exception was a kernel page fault at CS=0028,
EIP=00000009. Its control-flow origin remains under investigation. The earlier
inference about a V86 high-EIP return from post-blue-screen RAM was tentative
and is not the explanation of this captured first IRET fault.

The post-hang checkpoint is only forensic evidence, not a useful pre-fault
replay baseline. A new checkpoint was saved before personal settings while
the display was normal, together with its matching disk after releasing the
exclusive media handle. It successfully reloaded in the same diagnostic build.
A different diagnostic build later rejected that snapshot; this is an observed
limitation, not permission to change snapshot formats or bypass validation.

A same-build clean-start replay with bounded instruction history remained in
personal settings for over eight minutes without re-triggering the low-EIP
page fault. The recorder was verified live (over three billion instructions,
17,843 exceptions at one sample, capture flag zero). This is a non-reproduction,
not a pass. The run was explicitly stopped rather than left occupying media.
The owner confirms the earlier VTDAPI blue screen required no user input.
Next discrimination should include released x86 versus x64 on the same clean
driver-disabled starting image, keeping diagnostic timing and saved-state
compatibility separate from actual guest failure evidence.

Released x86 and x64 were subsequently run sequentially on separate fresh,
identically driver-disabled disk copies. Both reached personal settings and
showed the compressed upper-half display with a black lower half. Both were
explicitly exited. This excludes an exclusively x64 or diagnostic-build origin
for that display symptom, not for every exception. The initial scripted START
arrived before readiness and was sent again only after checking the prompt;
capture labels measure launcher time, not equal guest execution durations.

An expanded exception recorder includes divide, invalid-opcode and the common
exception dispatch paths in addition to GP/PF. Its own normal-boot snapshot
was saved successfully, the process exited, and the matching disk copied before
reloading that snapshot successfully in the same executable. An unattended
replay captured an IRET failure within fifteen seconds of resume, then displayed
a fatal 06 at 0147:00004B91. This is not claimed as the owner's identical 0D.
The captured sequence ends with a kernel PF at C0299E28, a segment-load GP
at C0001517 (selector 04A9, internal code 57), then IRET at C0001525 with
internal code 120. The return frame contains EIP=C1875420 and flags=C2920074,
which request V86 return with an out-of-range IP. The CPU rejection is justified;
the origin of the invalid return frame is not established. No production patch
is justified yet. The bounded recorder exited its owned VM and controller
normally; original media and published executables remain unchanged.

Two further bounded replays restored the same paired disk before loading the
same snapshot: a kernel instruction ring and a narrower VMM-return stack ring.
Neither captured the targeted exception during its three-minute run. A live
read verified the latter recorder was active (86,272,402 selected instruction
records, 10,484 GP/PF records, capture flag zero). Its sampled return frame at
C0001503 was coherent (EIP 0204, CS 003B, flags 0246), unlike the earlier failing
frame. These are non-reproductions, not a stable repair or proof of timing as
root cause. The first automatic exit command during the narrower run did not
close the process; after checking that Monitor was ready, another exit command
closed it and released the disk. No idle diagnostic VM remains from these runs.
Source inspection of the host clock callback confirms that it increments an
atomic pending counter and wakes the executor; device advancement occurs in
the executor dispatch path. This local inspection does not prove every device
path race-free or establish the cause of the guest stack failure.

Further unattended controls and write-origin investigation:

- A cached SPC386-only diagnostic build, run on a fresh identically renamed
  disk copy, also reached the personal-settings/compressed-display symptom.
  Its sampled executor had simulate_level zero and no biosDoInst frame. This
  excludes an exclusively SPC486 origin for that symptom, not for every 0D.
- A BIOS virtual-I/O entry/return recorder observed 20,330 records with no
  saved-versus-returned SS, low SP or VM mismatch. This is bounded negative
  evidence, not proof that every virtualized I/O returns correctly.
- Comparing one earlier first-fault RAM image with a healthy replay found
  identical page mappings for a guest interrupt trampoline, but different
  contents: the healthy CD30 instruction sequence had been overwritten by
  repeated stack-like records in the failing image. Repeated kernel return
  addresses suggest nested interrupt/exception activity; neither the first
  writer nor the causal interrupt is established. Another first-fault image
  retains the healthy word, so this cannot yet explain every captured failure.
- A 150-second hardware write watch on the affected physical word did not
  fire. Its budget interrupted and detached GDB normally. This is a
  non-reproduction; it is not evidence that the historical overwrite was safe.
- A separate diagnostic launch coincided with a Windows Terminal host crash
  recorded in the host event log. Subsequent runs use explicit Console Host
  without changing system defaults. That host incident is not counted as a
  guest regression or the explanation for the owner's unattended blue screen.

Production code, released executables and original guest media are unchanged.
The next discrimination is a write watch armed before resuming the paired
pre-personal-settings snapshot, rather than after a long running interval.

The pre-armed replay also completed its 150-second watch budget without a
write hit. Native capture showed a teal background and hourglass, not the
targeted blue screen. GDB detached normally before requesting Monitor exit.
No first-write causal proof or production fix follows from these two watches.

## IRQ recursion and quick-event unit experiment

The owner confirms the reported VTDAPI-to-VMM failure occurred unattended.
A task-local recorder at the actual CCPU external-interrupt delivery site
establishes IRQ0 recursion: ordinary baseline samples contain runs of 53-54
successive 116-byte stack descents at the VMM timer window. The PIC ISR is
zero before these deliveries; these records do not establish an ISR masking
bug. They do establish repeated timer entry before previous handlers unwind.

A controlled two-second suspension of only the executor, leaving the host
clock producer running, produced 2,250 consecutive stack descents (261,000
bytes), peak pending IRQ0 count 737, then an invalid-selector IRET at C00015E1.
Suspension ownership and the matching resume were checked. Freezing the entire
process for the same interval did not reproduce this result. This is a causal
scheduling-delay experiment, not a claim that the owner's natural run suffered
that exact two-second delay. CPU rejection of the damaged return frame is
correct. No IRET relaxation is proposed.

A diagnostic change coalescing host pending clock notifications into a flag
was insufficient: another replay still captured 108 consecutive descents
(12,528 bytes) and the same IRET site. That candidate is not recommended.

The active CPU40/CCPU quick-event fallback divides delays by ten and multiplies
remaining instruction counts by ten. Runtime inspection confirms CCPU disables
recalibration and leaves this fallback active. The CCPU heartbeat decrements
once per guest instruction; its preserved original time-to-instruction helper
returns its input. A focused fixture using the real quick-event queue requests
1,000 instruction units and observes only 100 heartbeat counts in the current
implementation. Its time-event request likewise produces 100 versus the CCPU
helper's 1,000. The current fixture exits 1. Changing only the two fallback
returns to identity in a task-local copy produces 1,000 for both and exits 0.
This proves the measured unit disagreement, not microsecond wall-clock accuracy.

The two-line candidate retains the original host notification counter and all
PIT, PIC and queue algorithms. On the same paired pre-personal-settings
checkpoint, including the executor-only two-second delay, its bounded
three-minute replay did not capture the targeted IRET fault. Immediately after
the delay the longest recorded descent was ten frames; the final 8,192-event
window had no consecutive 116-byte descent and peak pending IRQ0 count one.
The final counter was 42,092. The controller completed and the diagnostic VM
exited; no task VM remains holding media. This is bounded x64 evidence, not a
full Win98 installation or dual-architecture qualification.

Potential production scope is two replaced return statements in quick_ev.c
(+2/-2), with focused queue tests and required regression after approval.
Before recommending it as a complete repair, distinguish the independent
instruction-count contract from the chosen time-event rate, and check the
original driver-enabled BIOS stall. The driver-disabled experiment alone does
not prove that the earlier HSFLOP virtual-I/O escape problem is resolved.
No production source, release, original guest media or snapshot format changed.
The earlier cross-directory snapshot rejection was traced to its saved absolute
disk path and disk identity; it is not evidence of a format incompatibility.

The candidate was also cold-booted from a fresh, unmodified disposable disk
copy with HSFLOP.PDR still enabled. A sample around 30 seconds observed the
known biosDoInst/virtual-OUT/floppy-turn_on chain. Around 90 seconds the display
advanced to Windows multimedia personal settings; at the 120-second pause,
simulate_level was zero, the first-fault flag was zero and 28,683 external
interrupts had been recorded. The sampled floppy nesting therefore returned
in this run. This is one positive bounded control, not proof that every
historical HSFLOP stall or Win98 instability is repaired. A hard-coded GDB
thread number selected a different host thread in the second attachment;
that backtrace is not evidence of executor location. The global depth read
and later state/progress observations remain valid.

A Monitor save request at the resulting paused state returned Cannot save
machine state. No near-stage snapshot was created, and no successful checkpoint
claim is made. The VM and controller subsequently exited and released media.
The successful earlier paired checkpoint remains the replay baseline. The
save failure is an unresolved observation requiring diagnosis, not justification
for bypassing snapshot readiness or changing its format.

Owner corrects the investigation sequence: protected-mode floppy must remain
disabled in disposable replay media to obtain a useful near-fault checkpoint.
Do not repeat driver-enabled controls in this phase. The save-probe controller
ended with a missing-capture-file error and requested VM exit; that run is
inconclusive, not a save-failure reproduction. A further explicit exit was
requested during cleanup. Continue from the verified driver-disabled paired
checkpoint; keep the original floppy nesting as an unresolved separate issue.

## Driver-disabled near-stage checkpoint verified

Following the owner's correction, the next run verified the disposable paired
disk's HSFLOP short-name extension was OFF before launch. It restored the
previously verified pre-personal-settings snapshot using the identity-conversion
candidate plus save-status logging. The owner directly observed this run pass
the former IE4 failure stage, including a transient display disturbance that
cleared. This is explicit owner observation of that stage, not acceptance of
all Win98 behavior or permission to re-enable the floppy driver.

After the bounded one-minute replay paused, Monitor save succeeded. The capture
logger recorded status zero at depth one, and the resulting snapshot contains
18,449,437 bytes. The VM exited before copying its matching disk. A new process
then loaded that new snapshot and explicitly reported Machine loaded and
paused. Thus there is now a verified near-stage paired checkpoint, unlike the
previous failed save on driver-enabled media. That earlier failure's exact
cause remains unproved and is not substituted for this successful result.

Snapshot SHA-256:
1a0fe1fd5917b08cf2f2cd171c6051c9bb97dd4b39f991fb5d73750c845faae6

Paired disk SHA-256:
2a3e4a4561bb38c5254d944ae9011711954bc03357e395bffd9755a08c937d8f

The reload process was explicitly exited. Original media and published EXEs
remain unchanged. The two-line candidate still awaits production approval and
normal dual-architecture qualification; bounded success is not a guarantee
against all possible interrupt bursts or other Win98 faults.

## Dual-width focused result and proposed approval boundary

The same real-queue fixture was independently compiled and linked against the
existing x86 production archive, with only the candidate quick_ev object
overridden in the candidate executable. x86 reproduces x64 exactly: the
current implementation sets 100 heartbeat counts for a request of 1,000,
whereas the candidate sets 1,000 and agrees with the preserved CCPU helper.
Both original fixtures exit 1 and both candidate fixtures exit 0. This is a
focused count-contract test, not dual-width full regression. Compilation emits
existing mirrored header macro-redefinition warnings; no warning-free full
build claim is made.

Recommended next production candidate is limited to the two uninitialized
conversion fallbacks in quick_ev.c: return time rather than time/10, and return
inst rather than inst*10. CCPU disables recalibration, making these the live
conversion path in this build. This unifies the existing CCPU one-to-one
heuristic; it does not establish a physically accurate microsecond clock.
The instruction-event API gives independent justification beyond a single
Win98 non-reproduction. Existing event clients include keyboard, floppy, disk,
timer and delayed EOI, so qualification must cover those paths rather than only
Win98. No extra host clock coalescing, interrupt dropping, retry, guest change,
callback or lifecycle state is proposed. Mirror scope is +2/-2 at two sites;
focused regression additions should extend the existing device contract test.
Production implementation remains subject to the packet's explicit approval
condition. Existing snapshot layout is not changed by this candidate.

The focused fixture was extended before production approval to exercise mixed
instruction/time events on both widths. After 400 of 1,000 counts elapsed,
deleting a later event retained 600 counts; inserting a 350-count earlier event
scheduled it first and left 250 counts for the original event. Dispatch order
was verified from callback values. Deleting the active head after partial
progress left 1,100 counts for the event originally scheduled at 1,500, and
removing the final event cleared the counter. Both candidate fixtures passed
all these assertions; both current-code controls still failed the initial
1,000-versus-100 count assertion. No production or permanent test source changed.

## S21 interpretation correction

The historical identity-conversion experiments above remain bounded observations,
not proof that add_q_event_i promises exact retired instruction counts. XP
routes both event APIs through its time estimate. S21 supersedes the proposed
fixed conversion with the original calibration algorithm and independently
qualified counter, arithmetic and lifecycle adaptations. See the
[calibration record](M9-T100-S21-xp-quick-event-calibration-proposal.md). No S19 closure or complete
Win98 stability claim follows from that delivery.
