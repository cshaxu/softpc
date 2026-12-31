# Product UI

## Direct Launch

`nxvm32.exe` reads only the adjacent `nxvm.ini`. It does
not accept command-line arguments. Startup opens the monitor console and does
not automatically run the guest.

Use `;` at the start of a trimmed line for comments. Put comments on
separate lines. The host reads [common]. Only [softpc] configures this backend. Unquoted values
retain `#` and `;`. A value starting with a double quote must end with
one. Replace old `#` comments and trailing comments with separate
`;` lines. Malformed records cause configuration loading to fail.

Select backend=softpc32.dll in [common]. Set console_control=1 for the running monitor.
Use initial_full_screen=1 to start in fullscreen. Omission disables these two flags.
In [softpc], memory_kib accepts whole MiB multiples from 1024 to 4193280.
Use floppy_disk0 and fixed_disk0 with optional floppy_disk0_mode and fixed_disk0_mode.
Relative paths resolve beside nxvm.ini. The default mode is overlay.
Only host build time is shown. Snapshot hardware remains independent.

### Sound Blaster resources

The following optional INI settings show the defaults. Each can
change independently. Restart SoftPC to select a different profile.

```ini
sb_port=220
sb_irq=5
sb_dma=1
```

The base port is hexadecimal without a prefix (220 or 240). IRQ accepts
5 or 7 and byte DMA accepts 1 or 3. Set the guest driver to match.
For example, with 240, 7 and 3 use `SET BLASTER=A240 I7 D3 T3` in DOS.
The DOS variable tells applications where to find the card. Changing
it cannot move the virtual hardware. AdLib stays at 388h and the optional
MPU at 330h. Avoid IRQ7 when the guest enables LPT interrupt delivery
or assigns that line to a MIDI driver.

## Snapshot hardware

SoftPC reads the adjacent INI at launch. `start` uses its virtual hardware
settings. `load` selects the snapshot's RAM size, Sound Blaster resources,
device state, media and access modes. Keep the matching base images at
their saved paths. A saved `direct` attachment writes to its base image
even if the INI specifies `overlay`. Older snapshot formats may not load.

The local display, console controls and serial/printer output paths stay
with the host. Restoring a snapshot cannot undo bytes already sent to a
host file. After `load`, use `resume` to continue the saved guest. Use
`stop` followed by `start` to return to the startup hardware.

## Monitor

The monitor accepts these commands.

- `start`, `resume`, `pause`, `reset` and `stop` request lifecycle changes.
- `save <file>` and `load <file>` capture and restore a machine snapshot.
- `floppy insert <readonly|direct|overlay> <image>` and `floppy eject` change
  drive A media before start, while stopped or while paused.
- `help` and `exit` are local monitor commands.
- `debug` enters the debugger CLI without changing machine state.

Monitor splits all commands into arguments once, using space and Tab outside
whole double-quoted arguments. Repeated separators produce no empty arguments;
`""` produces one empty argument. Quoted bytes retain spaces, case, backslashes
and UTF-8; there is no escaping or expansion. Unclosed quotes, quotes embedded
in bare arguments and `"abc"def` concatenation reject the entire line before
any command callback. Unquoted spaces separate arguments, never a joined path.
`save`/`load` require one nonempty path; `floppy insert` requires mode and
nonempty path after the operation; `floppy eject` accepts no further arguments.
DEBUG keeps its independent single-token/quoted-string grammar. Its `N` command
preserves quoted filename case and spaces for subsequent `L`/`W` operations.
INI retains its separate configuration grammar.

Commands enqueue requests and receive a published result. They never directly
call a CPU, controller, BOP, or renderer function.

The table shows successful transitions and guidance for unavailable
commands. `init` is the monitor state before the first machine completion.
Rejected lifecycle commands list the available lifecycle actions and
return to the prompt without enqueuing a request.

| Command | init | stopped | paused | running |
| --- | --- | --- | --- | --- |
| `start` | cold start → running | cold start → running | use `resume` | already running |
| `pause` | not started | stopped | already paused | pause → paused |
| `resume` | not started | stopped | resume → running | already running |
| `reset` | cold reset → paused | cold reset → paused | cold reset → paused | cold reset → paused |
| `stop` | not started | already stopped | stop → stopped | stop → stopped |
| `save <file>` | start first | start first | save → paused | save → paused |
| `load <file>` | load → paused | load → paused | stop first | stop first |

Machine ERROR is terminal, not stopped. The monitor retains its prompt and
rejects lifecycle, media and snapshot commands with an instruction to exit and
restart SoftPC. Local help, debugger selection and exit remain available;
ERROR does not authorize another machine request or terminate the monitor.

The monitor does not arm a second cooked line during an accepted lifecycle
transition. `reset` is one runtime command: the VM owns every internal
cold-reset stage and reports one reset-completed fact with its final paused
state. The next prompt appears only after that public completion.

Cooked commands are complete UTF-8 lines, limited to 1023 bytes excluding CR/LF.
An overlong line is drained through its terminator and reported once as
`Command is too long.` before rearming the prompt; no tail becomes a command.
Every nonempty monitor command result, including a rejected command, a local
media result, and a completed lifecycle result, ends with one blank line before
the next prompt. A pure empty line emits no result text and simply rearms the
prompt.

An asynchronous notification while editing cancels the native read and discards
the unfinished command. After the reader exits, the notification and fresh prompt
are printed and a new line is requested. A complete command already in the queue
is preserved and consumed before another read. This uses native line editing;
partial input is neither saved nor redrawn.

Raw text cells use VM's fixed PC-display byte-to-Unicode mapping, including
box/block glyphs. It is an approximation for the traditional character set,
not detection of a DOS code page or an uploaded font. Window retains the copied
bitmap font and therefore remains the exact custom-font renderer.

### Debugger

The user may enter and remain in debug CLI in init, stopped, running or paused
state. Its prompt is `-` (or a command-specific continuation prompt); `q`
returns to the monitor without pausing, resuming or stopping the machine.
Help, hexadecimal arithmetic and filename selection do not access the machine.
Synchronous machine access requires paused state and otherwise reports an
error while retaining the CLI. Opening the CLI does not read CS/IP or acquire
a lease; address defaults are initialized lazily by the first machine command.
Registered KVM hotkeys still reach the same session control path: CAP can
pause/resume while debug remains active. Normal guest input stays blocked when
paused. Cooked debugger input is never reinterpreted as a KVM hotkey.

At `-`, empty/whitespace-only Enter does not repeat the previous command.
Interactive A/XA retain the next assembly address and exit on empty input;
E/XE and R/XR consume one response without reprinting their already displayed
prefix. Their original address/value/colon suffix is the input prompt; no
`assemble>` or `enter>` label is added. V uses `:` and is machine-independent.
R's 16-bit edits preserve the high half of the corresponding 32-bit register.
Debugger output has no fixed text-capacity cutoff; Session emits the complete
result through the same monitor output path before the next prompt/request.

Extended linear byte ranges must fit through `FFFFFFFF` without wrapping;
overflowing ranges are rejected before memory access. `XM` protects overlapping
ranges by choosing copy direction. `XS` matches only complete patterns within
its byte count. `XU` accepts a full 32-bit instruction count and stops at the
address boundary or failed decode; `XA` ends its continuation at that boundary.
XU defaults and the X extension namespace are unchanged. Real C/D/F/M/S/U
ranges accept an inclusive end or L length, reject reversed/cross-segment
explicit ranges, and represent the full 64 KiB segment without counter wrap.
Omitted lengths clip to the segment end (D=128, U=32, other ranges=128).
L 0 denotes 64 KiB and is valid only at offset zero. U uses CS and 16-bit
decoding; whole instructions may cross the requested end and wrap the offset.
Memory access still belongs to the machine adapter, with no artificial 1 MiB
clamp. E/F/S and XE/XF/XS accept quoted case-preserving byte strings including
spaces and doubled quote escapes. They validate the whole list before memory
access; malformed tails cause no partial writes. Actual machine write failures
do not roll back earlier successful writes. S/XS include overlapping matches
and require the whole pattern inside the range. Interactive E stays line-based;
DOS process/file/EMS services and execution commands are not redesigned.

The SoftPC adapter supports general/IP/flags/segment/CR0/CR2/CR3 reads and
writes through the original CPU setters, and effective CPU segment-cache
snapshots. These are the CPU's effective attributes, not a reread of raw
descriptor memory; LDTR exposes its cached selector/base/limit only.
Memory inspection/editing uses original external linear translation and SAS
physical bus access, including paging and A20. Invalid mappings and ROM writes
are rejected before bus access; inspection does not set page accessed/dirty
bits or inject a guest page fault. Real addresses mean segment*16+offset;
linear addresses are not protected-mode selector addresses.
I/O commands perform one byte access through the original device dispatcher;
reads may have device side effects and are not retried. Assembly/disassembly
uses emulator xasm32. Plain `g` requests normal resume; `t` counts successfully
completed original CPU instructions and addressed `g` stops before its target.
REP is one instruction, faults do not retire an instruction, and interrupts
and guest TF retain their original behavior (trace can enter their handlers).
HLT retains its original wait until an interrupt; host pause/stop remain usable
while waiting. Repeating a breakpoint at its just-hit address first permits
progress. Pause, stop/reset and leaving debug cancel unfinished execution plans.
`XW` registers one linear address for each read/write/execute watch. Read/write
matches any byte of a successfully completed CPU operand access (including
stack/string operations); execute stops before decoding that instruction.
Faulted instructions, debugger inspection, DMA, page-table/descriptor internals
are not operand hits. Continuing permits the just-hit instruction to progress.
`XT` reports copied accesses from the last completed instruction, up to 32;
overflow is explicitly marked without limiting watch matching. Data shows the
lowest-addressed eight bytes in little-endian order for wider operands.
Ordinary `G` preserves watches; external pause, stop/reset and leaving debug
cancel them. A watch hit cancels trace/break auto-continuation and reports via
the normal paused completion. Only architecturally unavailable CR1/CR4 remain
unsupported; no register, memory, port, plan or watch operation is a placeholder.

## Window And Input

The optional Win32 window displays immutable text or graphical frames published
by the runtime. It sends normalized keyboard and mouse records to the runtime
queue. It never decodes guest VRAM, locks a SoftPC device, waits for the
executor, or executes a guest instruction on the KVM worker thread.

Text frames carry producer-selected positive columns, rows and cell stride.
Leaf storage is allocated lazily at its actual extent; the monitor status page
stays 80x25. Invalid capacity/overflow and native backend extent limits fail
explicitly instead of silently clipping content.

For text frames, cursor position, shape, and enabled state are copied frame
data. The native VM Console/Terminal owns its own blink behavior. `kvm-window`
draws the corresponding guest cursor and owns a 250 ms Window-local blink
cadence while unfrozen; no SoftPC runtime or guest timer phase is invented.
Compat copies the original video's calculated start/height pairs directly,
without a cursor-percentage roundtrip. Window paints the clipped union of two
spans and the original attribute-enabled underline scanline. Console maps the
topmost span to native cursor size and uses host-positioned character underline;
these are documented approximations, not exact VGA scanline output. Unsupported
decoration precision does not stop the machine; real native I/O errors do fail.

The console and window are equivalent input producers. RDP is supported by
the same normalized key path; no frontend may depend on raw local-only key
state as its sole input source.

### Default Window Bounds

`kvm-window` selects the initial Win32 outer bounds from the monitor work area.
It retains the desired default bounds when they fit. If either dimension would
exceed the work area, it proportionally scales both dimensions down and centers
the resulting Window in that work area. The same work-area limit applies when
the first complete frame requests its natural client size. This is host-window
geometry only: it does not alter published frame dimensions or guest rendering.
SoftPC uses Scale (the default). In this policy the Window client
area remains at the current published-frame aspect ratio:
manual left/right resizing uses width, top/bottom uses height, and corners use
the dominant proposed scale. Native top/side snap fits both dimensions of its
assigned region. Top drag-off uses restored width; side drag-off uses restored
height, without a desktop cap. Side detection requires Windows 10 1903+;
older hosts retain width-led native restoration. Initial fitting and explicit
maximize consider both work-area dimensions. The copied image fills that client area with uniform
scaling and has no black bars. Title-bar double-click restores the natural
published-frame client size even beyond the work area. Manual resizing is not
limited to desktop dimensions; native coordinate/resource limits still apply.
Maximize selects the
largest ratio-preserving Window in that work area rather than the native
full-work-area rectangle.
After the first frame, frame type or dimensions alone never refit the Window
to the desktop. The last user-selected scale (manual resize, maximize or
natural-size restore) applies to subsequent frames, without cumulative
rounding drift. Capture uses the host's actual clipped rectangle when the
client extends beyond the desktop.

### Borderless fullscreen

Ctrl+Alt+F is a host action on F release. Session dispatches the copied
identifier to KVM Session, which accepts only the current Window instance identity.
Console and retired sources cannot change the Window. Direct Alt+Enter
remains ordinary guest input. The selection controlled by Ctrl+Alt+I is
independent of fullscreen. KVM Session remembers the requested fullscreen state
after successful enqueue. Returning to Console, pressing Ctrl+Alt+F there
and switching back leaves that preference intact. A new Window receives
the saved preference. Each instance owns only its own placement.

KVM Window applies window.full_screen while hidden. After first show and focus handling,
it reports the settled adaptive viewport and applies the capture policy. A frozen
Window defers both until thaw. Later fullscreen requests use its FIFO. The Win32 owner saves the native
placement and replaces the decorated frame with a borderless popup covering
the nearest monitor, including its taskbar area. It uses no permanent
topmost style and changes no desktop display mode. KVM Window requests capture once
through the click path on entering the combined fullscreen and unfrozen
state. This includes entering fullscreen while active and unfreezing a
fullscreen Window after either console resume or Ctrl+Alt+P. Ctrl+Alt+M
releases capture until another click or a new transition into that state.
Exit alone leaves capture unchanged. Fullscreen overrides
the effective policy to Adaptive. Exit restores placement and reuses the
original policy. If frame dimensions changed, Scale reapplies its existing
ratio. Destroying the Window also ends that instance's fullscreen state.

### Adaptive content

The App chooses Scale (zero) or Adaptive once in the Window creation
options. No INI setting, guest frame or runtime command changes this choice.
Adaptive uses native maximize, restore and title-bar double-click. The
owner may respond to a viewport by publishing a frame of a different size.
A frame never resizes the Adaptive Window.

While resizing, anchor the native image at its initial screen position.
Clip the edge being dragged inward and clear newly exposed space to black.
Moving the whole Window moves the image with it. On release and outside
interactive sizing, center each axis with spare room independently.
Align other axes to the left or top and clip only the right or bottom.
Painting, cursor, damage and mouse motion share this destination rectangle.

On entry, unfreeze, settled resize or DPI change, the Window reports the
latest client bounds and coordinate DPI. Defer during interactive sizing,
minimize and freeze. An unchanged size and DPI produce no further report.
Virtualized coordinates already account for scaling. DPI zero means the
host query is unavailable. No content, mode or login heuristics apply.

## KVM Component And Console Product Policy

KVM Session copies display and fullscreen preferences independently.
Zero-initialized options select Console and windowed mode.
SoftPC maps `initial_full_screen=1` to Window plus fullscreen at creation.
Zero or omission keeps the defaults. Only single digits 0 and 1 are valid.
The Monitor stays available before the first run. Presentation creation
receives startup values once and retains no separate display preference. Ctrl+Alt+I in either KVM
component toggles its selection on release of I. The KVM matcher consumes
repeats before Session processes the queued identifier. Session asks KVM to
toggle and follows KVM Session routing through Broker and component
completions. Neither the guest nor its snapshot owns that selection. Start,
stop, reset, pause, resume and load leave it intact. The retired display key is rejected.

The selected interface is independent of the active component set
`{window_enabled, console_enabled}`, and the one Current Console Object bound
by the broker. Control owns the cooked Monitor. Session chooses between
that Console and the raw KVM object. A monitor never implements SoftPC
hotkeys; it accepts normal line
commands only.

| Running condition | Active component set | Current Console Object |
| --- | --- | --- |
| Console, text frame | `{false,true}` | KVM raw VM object |
| Console, graphic frame, `console_control=0` | `{true,true}` | KVM raw VM object |
| Console, graphic frame, `console_control=1` | `{true,false}` | SoftPC cooked monitor |
| Window, text or graphic frame | `{true,false}` | SoftPC cooked monitor |

`console_control` applies only to Console graphics; it is `0|1` and defaults
to `1`. Window display ignores it. Paused uses the monitor object with
`console_enabled=false`; an existing Window remains only when product intent
retains it. Stopped has no KVM component. Session sends the resume request
to Machine first. When Machine reports running, Session reconciles the
component set and Current Console Object through component and broker
completions.
When a running guest returns Current Console from
raw VM input to the monitor, SoftPC publishes and arms a fresh `> `
prompt; retaining the prior guest text alone is not a monitor handoff.
While that graphical route retains the raw VM Console (`console_control=0`),
its Console status surface keeps the running-in-Window first line, then one
blank line, the same raw-Console hotkey help section printed by monitor
`help`, and one trailing blank line.

Returning from raw to cooked restores the native monitor screen, cursor and
scrollback rather than printing over the last raw frame. Status and prompt
still follow the existing completion path; no command clears individual lines
to compensate for raw output. A cooked-to-cooked binding leaves the display
untouched. The raw frame does not force the host window to shrink to 80x25.

Window X is a SoftPC close request: running first reaches paused, the broker switches
to monitor, then SoftPC destroys the Window component. Until native Window
destruction, normal Window input remains valid.

Window owns its native focus. Binding a raw or cooked reader never requests
focus. Presentation asks Lib Console for focus once on successful handoff
to the interactive Monitor outside running state, or when guest text becomes
the sole displayed surface. Text published during Window retirement waits
for the completion before requesting focus. Status pages and subsequent
text refreshes never request focus. Host focus is best effort. The Broker
transaction completes input takeover independently of desktop focus.
While that Window exists, Session filters raw VM-Console mouse events at FIFO admission.
A handoff releases the previous source’s held buttons once.
Both mouse sources preserve a host double click on the second press.
The event retains the complete button mask. Motion, wheel and synthetic
release never inherit the flag. SoftPC consumes ordinary button states.
Window is the sole guest-mouse surface. Raw Console keyboard and hotkey
events continue normally, and raw Console mouse resumes when Window is gone.

## KVM Components And Registered Hotkeys

Shared KVM has five owners. `kvm/session/` owns interface selection and leaf lifetime.
`kvm/types/` holds value and callback contracts.
`kvm/base/` owns frame publication, input processing and worker mailboxes.
`kvm/window/` owns one Window lifecycle and `kvm/console/` owns one VM
Console lifecycle. Lib Window owns native message dispatch and surfaces. Lib Console
owns the native Console backend. Both KVM leaves are portable. Neither component owns the product monitor Console, native
Console handles/modes, or the product decision to exist.

Registration and help list Ctrl+Alt chords in three groups, in order:
emulator controls (I interface, F fullscreen, M mouse release), machine
control (P pause/resume), and system keys (D Ctrl+Alt+Del, T Alt+Tab).

SoftPC creates either component with a copied table of registered host-hotkey
chords and identifier strings. `kvm-base` provides only generic source-local
matching. A matched chord is discarded as normal input and produces one copied
`KVM_TYPES_EVENT_HOTKEY(identifier)` event at SoftPC's queue entry; KVM Base does not interpret
the identifier. Unmatched input is emitted as ordinary copied key/mouse
events in keyboard order; mouse/close events do not wait behind keyboard prefixes. Matcher state is per component instance: keys
are not merged across Window and VM Console. A record's modifier snapshot may
still satisfy a chord without preceding modifier makes in that same instance;
this accepted behavior preserves the existing input path.

The matcher withholds only a possible registered-chord prefix until it can
decide match versus mismatch. Thus Ctrl+Alt+P registered as `pause-toggle`
emits only that identifier, never partial Ctrl/Alt/P guest input. Ctrl+Alt+X
when not registered flushes Ctrl, Alt, and X as normal input in order. KVM Session
handles interface selection, fullscreen and mouse release. The product maps other
identifiers to machine control or
synthetic guest input such as Ctrl+Alt+Del. Physical Alt+Enter follows the ordinary key path. Ctrl+Alt+T sends one
Alt+Tab make/break sequence to the running guest from either KVM surface;
it is consumed without guest input while paused or inactive. The cooked monitor
does not use a KVM component or hotkey registry and accepts only monitor lines.

On the actual frozen-to-unfrozen transition, the Window requests activation
once; repeated unfreeze calls do not refocus it, restart blink timing or capture
the mouse.

Captured Win32 Window motion comes only from native raw records, without pointer
warping: relative deltas are scaled directly; absolute positions are differenced
after desktop-unit conversion. First absolute samples establish a baseline.
Legacy buttons remain separate, but legacy motion never duplicates raw motion.
Capture requires unoccupied process-wide raw mouse registration and releases
only its own binding. Native relative input bypasses pointer acceleration;
absolute input retains the device's coordinate-range limitation. Public copied
integer delta events and product hotkey policy do not change.

Fullscreen keeps an existing mouse capture on focus loss, regardless of
the windowed setting. It still honors native capture loss and explicit release.
In windowed mode SoftPC defaults to automatic release on focus loss. An App can set
`keep_mouse_capture_on_unfocus` in its IBM PC product, KVM Session or Window
creation options. That choice persists across Window recreation. It
does not request background input or reacquire a capture taken by the host.

Freezing a Window is a guest-input boundary, not a registered-hotkey boundary.
On the actual unfrozen-to-frozen transition it first releases content mouse
state and emits a source input reset, then begins filtering ordinary
key/mouse output. The Session releases only guest keys it previously
recorded from that source; withheld or consumed hotkey prefixes never become
synthetic guest breaks. New frozen key transitions still pass through the
source-local matcher, so a matched `KVM_TYPES_EVENT_HOTKEY` reaches SoftPC, while ordinary
output is silently discarded and never buffered for resume.
While paused, SoftPC
accepts current-run hotkeys and monitor lines as product control input, but it
must consume guest-input-producing hotkeys before they can enter the VM input
queue. Thus pause-toggle may request resume, while CAD/CAT cannot inject guest
keys into a paused VM.

Both KVM components deliver copied `kvm_types_input_event` values for keys,
mouse input and registered hotkeys. The origin identifies the source class
and a nonzero component instance. Session uses the class to select the
mouse source and the identity to track held keys. Product-generated input
uses the synthetic class and identity zero. A cooked monitor line carries
a `lib_console_line` in a separate Session event. The control thread consumes
both event kinds from the same FIFO.

A `lib_key_event` carries the normalized key, scan code, `LIB_KEY_FLAG_EXTENDED`,
Ctrl/Alt/Shift modifiers and make/break state. Raw Console input also preserves
the original virtual key, scan code, UTF-16 unit, repeat count and full
control-state word, including left/right Ctrl and Alt and lock bits. Lib
Window requests character translation only for unmapped key presses.
Session expands repeats and maps completed character-only input to key
sequences. A physical key never generates a second text event. SoftPC's
Machine maps the normalized scan code, extended flag and Pause identity
to its guest keyboard.

## Windows 3.1 MIDI Playback

Use the bundled Roland MPU-401 driver for the existing host-MIDI output path.
Configure its port as 330h and its interrupt as IRQ7. Do not select IRQ2/9:
SoftPC's InPort mouse owns IRQ9, and the MPU driver's IRQ9 configuration can
mask mouse interrupts after Windows restarts. Leave Sound Blaster at its
separate 220h/IRQ5 configuration. These are guest resource settings, not a
host MIDI-device or Windows audio-endpoint selection.

Installing the driver does not redirect MIDI Mapper. In Control Panel's MIDI
Mapper, choose/edit the playback setup and set all sixteen channel ports to
Roland MPU-401, retaining the channel numbers and enabled mappings. A setup
named General MIDI is not sufficient if its ports still name Sound Blaster.
Confirm saving the edited setup, then use the outer Mapper Close button to
commit the selection; Escape can discard that outer transaction. Restart
Windows and select Media Player's MIDI Sequencer to open the MIDI file.

This route is MIDI playback through the host's available MIDI output. It does
not add FM synthesis, Sound Blaster MIDI parsing or MPU MIDI-input interrupt
support. An initial unconfigured-driver dialog was observed during installation;
a recurring error after selecting and saving the resource settings requires
investigation rather than being treated as a successful installation.

## Responsiveness

The frontend remains responsive while the guest runs. Frame presentation is
coalesced, not tied to input delivery, and idle execution must wait rather
than busy-spin. Guest timing remains owned by the original host-timer contract,
not by a KVM frame rate or an instruction-count throttle.
