# System Architecture

See [Architecture Rules](../rules/ARCHITECTURE.md) for dependency constraints.

## Target Ownership

The local x86 nxvm32.exe owns the process, adjacent nxvm.ini, product identity
and Class A services. The backend softpc32.dll exports nxvm_backend_query,
borrows one synchronous launch request and links Class B and the XP machine.
Firmware resources 101 through 103 are read from the backend image.
The pinned host, ABI headers, service binding and host tests are synchronized
inside the public exe-nxvm pair. No peer checkout is required.
The host remains loaded for the lifetime of the process. It owns the
common display settings, presentation, startup prompt and Product run.
The backend supplies the machine and synchronous policy callbacks.
Replace the host and backend together when the launch ABI changes.

Lib, KVM and Emulator form Class A. The Class B PC packages add x86-debug
and ibmpc-product for debugging, commands, hotkeys and assembly.

Lib INI iterates records in caller-owned text and needs only Types. Lib
Storage owns the shared media mode vocabulary. Emulator Snapshot adapts
Machine streams to Storage files. Applications choose these targets
independently. SoftPC owns its schema, snapshot format and command policy.

```text
app-softpc/product/main             entry/config validation -> ibmpc-product
app-softpc/product/composed_machine private machine/driver composition
app-softpc/product/config, extensions  schema and chosen extensions
ibmpc-product                        debugger and X86 CLI/hotkey policy
emulator/product                   neutral monitor, assembly and session lifetime

emulator/session -> emulator/control  cooked Monitor interaction
emulator/session -> kvm/session      host surfaces and input
emulator/session -> emulator/machine  sole generic executor and copied facts
x86-debug/product + x86-debug/xasm32      shared debugger/assembly contracts
                         |
                 injected existing driver callbacks
                         v
src/app-softpc/machine               SoftPC input/frame/debug/backend adaptation
                         |
src/app-softpc/compat                original host callbacks and ABI support
                         |
src/app-softpc/softpc.new            original CPU, controllers, renderer and firmware

Lib supplies shared platform mechanics to the owning consumers.
Target dependencies: only composition -> VM, no App -> Compat or mirror, no reverse edge.
```

`app-softpc/softpc.new` is the repository-owned selected recovered-machine layout.
The [C-VID template layout](CODING.md) represents 34 rule units of that
same core. All remaining bodies retain original relative paths and names. T92 upgrades the routine baseline
to the necessary subset of XP SP1 revision
`a2f6d7c93aa4f11efc51147566d5961c59a8ef89`; OpenNT comparisons remain frozen
migration lineage. The [current mirror manifest](../etc/evidence/softpc/xp-sp1-current-manifest.tsv)
separates upstream, selected-subset and local identity. Unneeded machine/host
branches may be excluded within files, with reviewed ranges; real local repairs
remain visible patches. No external checkout is a build or test dependency.
Narrow compiler, declaration, calling-ABI
and pointer-representation corrections may be direct, source-visible diffs at
the affected point when they remain mechanical and introduce no machine policy.
`app-softpc/compat/` owns original host callbacks, host resources and port ABI adaptations,
but no x86 machine lifecycle/configuration or guest-visible device state.
`emulator/session` is the sole owner of the product-neutral control queue,
completion tracking, prompt scheduling and dispatch order. It receives
the SoftPC CLI and machine adapter as injected callbacks; it does not parse
configuration or interpret machine internals. Session coordinates the sole
Broker and chooses the active logical Console. `emulator/control` owns the
cooked Monitor. `kvm/session` selects surfaces, orders transitions and owns both leaves.
Both deliver through one caller-supplied sink pair with explicit source metadata.
`app-softpc/product/` owns SoftPC configuration parsing, private machine
composition, resources, snapshot policy and floppy registration. Shared
The [PC product](../../src/ibmpc-product/README.md) assembles independent
Command and Hotkey targets in Entry. Only Command needs the debugger.
Hotkey owns the registry, help rows, dispatch and guest sequences.
It uses Emulator Monitor for lifecycle requests. The PC product delegates
neutral monitor, entity assembly, session execution and teardown to
`emulator/product`. App passes an already composed
private machine/driver lifetime and UI configuration. Shared X86 supplies
one configuration callback, embedding the KVM Session options in Session's
presentation settings. It does not parse configuration or see media, memory
or model fields. Emulator Product supplies the bound Machine, initial state
and publisher. Its single table translates both initial and completed Machine
states to Session states without App callbacks or driver side effects. Session queues this state before starting Presentation and
owns it until teardown. Presentation binds the input sinks for both leaves.
At exit Product stops the machine worker while callback targets are live.
Session destroys Presentation before disposing its queue. Product then
unbinds and releases the machine and its publisher. PC command storage
remains alive until the shared product returns.
Machine shutdown and destroy share one stop/join path; shutdown retains storage
so referenced objects can be released safely before the machine itself.
Presentation teardown stops the Broker and unbinds output before joining KVM
producers. Cleanup errors are reported after callbacks have quiesced.
Only app-softpc/product/composed_machine.c consumes machine/vm_interface.h; no shared X86 source consumes Compat or
the original mirror. `app-softpc/machine/` owns the concrete machine backend, initialization/reset/teardown
sequence, driver, frame/input conversion and debugger request preflight.
Its implementation calls Compat and the original machine while its
public interface exposes only copied options and Emulator/Lib contracts.
The admitted machine's executor alone binds, accesses and clears its borrowed
debug state; this pointer follows the original core's process-wide ownership.
The executor binds its TLS snapshot observer only during an admitted save or
the first restored-CPU rendezvous. Completion clears it before parking, so a
subsequent paused save can rebind it; ordinary execution has no snapshot observer.
Compat never calls app or Emulator. `emulator/machine` owns the
single generic executor, request/input queues, run generation and bounded-frame
publication; its injected VM driver calls the SoftPC machine boundary.

Machine retains the startup profile separately from mounted hardware.
Load checks SCPW RAM dimensions and media fingerprints before applying
the saved profile. The archive retains each verified medium until
installation or disposal. When a live or requested direct attachment
requires exclusive access to the same path, preparation checks the
live backing bytes and restore rechecks the newly opened medium
after detach. Cold initialization clears CPU paging before SAS loads
ROM into resized RAM. Load installs the archived media once before POST,
then restores CPU and devices. A subsequent start remounts configured
media. Repeated starts retain their live overlays. COM/LPT paths and
handles stay local, while controller state and buffered bytes travel with
the guest.

The GFI host adapter distinguishes the physical drive from its inserted image.
First hardware initialization installs A: (default 1.44 MB when empty, or the
existing initial-image profile); B: remains absent. Insert/eject changes media,
not physical identity; reset preserves both and teardown removes the drive.
The Core device archive carries physical A/B types, the A drive cylinder
and its disk-change latch independently of media presence. Initial boot
media starts stable. Insertion asserts DIR bit 7 until a seek or
recalibration actually moves the head. An empty drive reports change.
Original FDC/BIOS logic consumes these host capabilities. No frontend
or guest-version-specific identity correction is involved.

### Include ownership

The [direct include rule](../rules/CODING.md#direct-project-includes)
uses the following owners. A package, build target or common parent
directory does not grant access to every internal component.

| Area | Owner |
| --- | --- |
| Lib | Each service below Lib, with separate audio/pcm, audio/midi and audio/fm owners. Types owns scalar and native vocabulary. |
| KVM | Types, Base, Console, Window and Session separately. |
| Emulator | Machine, Snapshot, Control, Session and Product separately. |
| x86-debug and ibmpc-product | Each product and the xasm32 engine separately. |
| SoftPC | Compat including its device adapters, Machine and Product separately. The root Sound Blaster values are a shared input contract with no implementation. |
| Platforms | A native backend belongs to its service. Types platform declarations serve matching platform consumers only. |
| Tests | The corresponding unit directory tests its provider. Integration and shared fixture roots are external consumers. Each reusable fixture has a test-only provider. |

The [original private imports](../etc/evidence/softpc/m9-td-s30-headers.md)
are reconciled in the [S15 migration](../etc/evidence/softpc/m9-t106-s15-header-migration.md).
White-box probes stay with their implementation owners. External test
drivers use test-only contracts to observe the corresponding behavior.

### x86 Build And ABI Boundaries

Core is only a source grouping of Machine, Compat and softpc.new, not a new
runtime layer. The relocation preserves the original mirror byte-for-byte.
Product and Compat share only the resource values in
`app-softpc/sb_config_interface.h` for Sound Blaster configuration. Machine selects
the startup or saved byte and calls the private Compat operation.
Compat owns native keyboard records, XP key lookup and DIB interpretation.
Machine consumes key numbers and indexed pixels without native headers.
Only the composition object imports the private VM creation contract.
Extensions consume the optional floppy and snapshot services independently.
The launcher and Product unit tests use the `src` include root. Machine
and VM keep `src/app-softpc` private. The x86 check also resolves short
includes used by device fixtures and checks Product tests and root headers.
The preserved-corpus spelling in Coding Rules and historical evidence refers
to this same corpus at its current app-softpc/softpc.new location.

These are ownership boundaries, not six mandatory forwarding layers. Device
I/O follows original MVDM host callbacks into Compat and then Lib storage;
Emulator machine schedules execution, not individual disk reads/writes. Original
CPU debug observations call the VM observer symbols without importing Emulator
or App implementation. Such callbacks do not transfer CPU state ownership.

For HDD images through 2 GiB, the INT 13h BOP in diskbios.c translates
the guest parameter block into logical CHS. Reserve one diagnostic cylinder,
then halve usable cylinders and double heads until the ten-bit cylinder
field fits. AH=08h, AH=15h and transfers share this geometry. The controller
keeps physical CHS. Both access the same linear medium. The ROM files,
partition metadata and the signed host offset limit are unchanged.

All VM C sources belong to one `app-softpc-machine` OBJECT target. App and x86
integration tests link it; the exe's own sources are App and resources only.
The recovered `app-softpc-runtime` archive retains its CCPU/device/Compat OBJECT
composition. VM objects are explicit because the original CPU calls debug
observers; no pair of mutually extracting static archives is introduced.

The production CCPU selects the original XP SPC486 extensions. SPC386 remains
defined for shared 32-bit I/O and virtualization wiring; it is not a mutually
exclusive CPU switch. CPU, BIOS-access and machine units additionally link a
test-only archive of the same sources without SPC486. Both archives share
profile-independent objects. GCC rejects SPC486 references in those sources
and their includes. Only profile-dependent sources compile twice. Both profiles are tested
in x86 builds. Integration tests and the published DLL use SPC486 only.
There is no runtime CPU-profile selector or second implementation.

`app_softpc_machine_vm_create` owns the process-single-machine resource admission, before machine
or audio acquisition. A second live/concurrent creation fails without touching
the first; failure releases admission and destruction releases it after cleanup.
This restriction reflects original global CPU/device state, not a new machine
lifecycle state. Internal non-owning driver wrappers serve serialized low-level
tests, not an alternative application creation API.

CCPU uses the original non-NT simulation and exception stacks, accessed only
by that executor. The stack retains the previously supported 20-entry capacity.
Compat observes the original recursion counter and requests outer unwind through
the original unsimulate entry; it owns no duplicate CPU stack or depth state.
The checkpoint observer binding remains executor-local and separate from CPU state.

CPU snapshots retain the debug registers and pending exception, but not the
derived breakpoint tables. Register installation and task-switch local-enable
clearing rebuild those tables through the original setup_breakpoints entry.
The current SCPW snapshot encoding omits duplicate tables, redundant saved
trap and unconnected host virtual-selector fields. The DSP restores its
EOI hook from auto mode, activity from the open output rate and
position eligibility from the captured block length. It stores command
bytes and words at guest width. The quick queue supplies delayed IRQ
handles and the DSP completion handle. A successful machine reset
attaches the sound card. Product passes the [selected resources](UI.md#sound-blaster-resources)
through the VM and machine options for cold start. Loading a snapshot
selects the archived resources before reset. The original SB initialization
decodes that configuration on every reset. DSP, mixer and FM aliases
use the selected base. The controller samples the DSP on the low byte
of the selected channel's address or count. Restore checks the saved
resource byte before stopping audio. Bit zero records MPU presence as
before. Bits 1, 2 and 3 select 240h, IRQ7 and DMA3 respectively.
Default snapshots keep their original layout and values.
Restore rebuilds the IRQ mask and cancels the saved completion before
playback rearms from consumed samples. HDD restore
derives both byte strides from guest heads and sectors per track.
The HDD command ID identifies the active command and transfer phase.
Reads, writes and formats share the controller's single sector buffer
and one phase. Read completion enters the next-sector phase before
the zero-delay callback can run.
DSP restore derives the DMA count from the starting count and signed
address progress modulo 65536. MIDI restore derives channel message
length and remaining bytes from status and cursor.
A full buffer with active F0 has no room for F7 and is discarded at
termination. A complete pending SysEx has cleared F0 and retains its F7.
VGA snapshots preserve the effective display mask after reset, clock and
attribute writes. SR0 reads always return 3. V7 register 83h aliases
the attribute index. Restore CRTC before applying V7 write protection.
Drive identity comes from the slot at attachment. PIT restore reuses
the time sources bound by timer initialization and selects the trigger
from the programmed mode. The edge-triggered start action resumes
the one-shot or strobe counter according to that mode. No action
consults the state before a write. The speaker uses the low and high clock
counts. The timer carries the live IRQ backlog across execution
boundaries. PIC restore keeps the ICW
sequence and live registers. Adapter roles are fixed at reset and
the CCPU has no active IRET hook stack. The RTC rebuilds time
conversions from register B, and the PPI derives both input levels
from its saved port. Queue membership selects countdown units.
The host supplies its fixed jump scale on resume. Hash chains keep
insertion order when event handles wrap. InPort status contains the
last latched buttons, separate from pending input. Serial restore
derives break and modem controls from the saved registers. Reset sets
the IRQ routing and flush mask before restore. Parallel registers and
phases use byte arrays alongside the two 64-bit event handles per port.
The keyboard stores up to 63 pending bytes in logical order. XP limits
ordinary key traffic to 48 but allows immediate replies beyond that.
Pending modifier break bytes retain their original scan set across
guest commands. The restored controller owns those bytes.
Old images are
converted offline, without a second runtime decoder. TLB cache state remains
serialized independently because it can differ from the guest's current page tables.

Compat's narrow CCPU ABI and host support declarations are internal contracts.
Existing original declarations are reused where applicable; the narrow CPU
contract avoids leaking original CPU macros into the VM adapter. Declaration
consolidation does not add forwarding functions, duplicate state or change the
original device ABI. Lib and Emulator remain ISA-independent; none may
import App, VM, Compat or MVDM.

`lib/` is the canonical checked-in shared-library corpus, not a runtime or
build dependency on NXVM or NTVDM64. NXVM adopts this corpus exactly. Lib owns native Console and Window operations,
host-input normalization, clock, synchronization, storage and bounded PCM playback.
KVM owns copied controls and input, immutable frame references, mailboxes,
registered-chord matching, scaling and mouse capture policy. Emulator machine owns its executor queue; VM converts
copied input to the original machine protocol; app supplies product command
and hotkey policy to Emulator session. SoftPC publishes each admitted shared-library change as the
canonical corpus for NXVM to adopt exactly; the projects do not maintain
parallel variants.

`x86-debug/xasm32` is an imported x86 copied byte/text assembly capability and
`x86-debug/product` is an imported x86 debug command capability. SoftPC exposes
it through its injected app command binding, not through a second input loop.
`x86-debug/product` depends on `emulator/machine`'s optional paused-state adapter and
on `x86-debug/xasm32`; neither component may create an executor, own a Console,
or add a product command path. Import hashes remain provenance evidence; the
S9 integration changes to these components form the updated downstream corpus.
The control thread serializes lifecycle, media and synchronous debug requests.
Debug requests are copied into the machine's existing command rendezvous and
executed by the parked executor, never by the calling frontend. The machine
checks paused state and the lease again there; callbacks must not synchronously
reenter this control-thread API. `ibmpc-product/command` owns debugger selection
and copied prompts; machine state changes do not select or exit the CLI.
Machine copies opaque, pointer-free debug requests/results through one fixed slot
(128-byte request, 1536-byte response), with explicit sizes and no per-request
allocation. It knows no register, address or operation schema. The independent
`x86-debug/product/protocol_interface.h` owns x86 vocabulary; frontend and VM adapt at
their existing boundaries using aligned local values. Driver validation owns
protocol sizes. Each operation owner checks its own limits. Failure returns zero response length and
does not change caller output bytes; a failed wait requires shutdown before
reusing the slot. Plan cancellation remains distinct from request completion.

XD, XC, XM and XF submit ordered transfers of at most 16 bytes per
address through this slot. The debugger owns row formatting, range
checks, fill pattern position and chunk order. Its x86-debug-product-linear
executor orders search windows and paired transfers, stopping on the first
error. Machine bounds the linear span and supplies translation scratch space.
Compat preflights the entire span through the XP CPU and performs physical access.
Each batch uses the existing paused lease. Ordinary block reads and
writes retain whole-request preflight.

Debug owns growable command output; its public result borrows that text until
the next producing call/open/destroy. The X86 command binding forwards it as Session's
borrowed additional text, valid until the next provider invocation. Session
consumes it synchronously through its existing output/reader transaction with
chunked LF normalization. No second output owner or input loop is introduced.

T56's owner-approved debug port adds observation calls at original CCPU
instruction entry and successful completion, including interrupt-shadow
bypasses. The x86 driver owns the plan/result and binds it only during
its executor run. A hit parks that same executor through its existing callback;
the existing copied PAUSED fact reaches session, whose debug provider reads
the result through the paused rendezvous. No per-instruction frontend events,
second executor or guest TF/DR ownership are introduced. CCPU refetches after
the pause so edited CS:EIP/code/translation are observed. Cancellation uses the
existing command wake; pause, stop/reset and debugger close clear the plan.
CPU operand notifications in `c_page.c` copy successful accesses into the same
driver-owned instruction record. Retirement commits watch hits; the next
instruction boundary parks the executor. Three independent watch addresses and
bounded copied observations use the existing result query, not a second event
queue or instruction sink. Fault candidates are discarded before the next
instruction; internal translation/device/debugger reads are outside this boundary.

Normalized KVM key events are copied `lib_key`, physical scan, neutral injection
flags, generic Ctrl/Alt/Shift state, and make/break values. Platform adapters
translate native records before the event reaches the shared contract; only
the VM guest binding may translate that neutral value to an architecture's
guest-input protocol.

The emulator-machine executor alone invokes state-access/execution driver hooks
and compatibility work. Control callers may also invoke the driver's thread-safe
stop/wake signals. Input producers enqueue records and signal it. The
executor publishes complete text or graphic frame snapshots; frontends consume
only those snapshots.

## Shared Console And KVM Composition

### Approved frame-transport migration

T96 uses bounded ownership circulation: both leaves use Base's fixed four
producing/pending/processing/displayed roles. Displayed remains immutable until
processing succeeds. Session and KVM route without an
additional historical payload owner. Unconsumed replacement and completed
retirement return storage for reuse; controls/input remain copied values.
Existing native surface remains separate. The source change is under qualification;
runtime delivery and acceptance are recorded in CURRENT, not inferred here.

### Current implementation

Emulator is platform-independent source: it has no platform subdirectories,
native API/types or OS-selected implementation branches. It owns its queues
and state machines through public Lib Base mutex/event/task/wait contracts and
Types atomics. Its complete manifest and source/build dependency gate travel
with the corpus and run independently of the importing x86.
Six source/test pairs form twelve shared directories. Class A includes lib, kvm, emulator
and exe-nxvm. Class B adds x86-debug and ibmpc-product. Each package owns its build and
manifest. Each suite owns its tests and fixtures. A shared fixture exposes
only its test interface to authorized outer consumers. KVM uses Lib lifetime
fault injection and the Broker display fixture. The registration and
verification tools in `test/lib/support` assemble L0 without the backend,
firmware or media. On Windows with the MinGW toolchain, configure with
`cmake -S test/lib/support -B build/shared -G Ninja "-DLIB_TEST_PACKAGES=lib,kvm,emulator,exe-nxvm,x86-debug,ibmpc-product"`, build with
`cmake --build build/shared --parallel 4` and run `ctest --test-dir build/shared -j4`.
The standalone runner defaults to Lib. For full L0 the repository selects all six packages in dependency order and collects their naming and symbol policies.
Both source and test directories are required for each selected package.
Package targets declare their dependencies. The importing repository owns
required package lists, layer selection and full coverage. To test the host alone,
configure `test/exe-nxvm` in a separate build directory, build the
`shared-exe-nxvm-tests` target and run CTest there. Use the original source tree
with separate binary directories and inspect the actual build dependencies.

The six packages synchronize verbatim between SoftPC and NXVM. Each repository builds its own local copy. The independent [Windows test launcher](../../tools/test-launcher/README.md) owns private desktops and process jobs outside the six packages. The KVM frontend uses a windowless console. Only native geometry probes use a console window hidden from creation.

`lib/types` defines copied scalar, status and input values and external
declarations. `lib/base` provides synchronization, clocks and native input
decoding. Console, storage and audio are peer services. Console owns the
logical input/output object. Console Broker binds a single current Console
to native handles, modes and its I/O worker. Binding replacement is transactional.

KVM Types defines frame, event and output contracts on Lib Types. KVM Base
owns frame publication, event construction, mailbox mechanics and generic
hotkey matching. Window and Console consume Base and Types independently.
Only the latter creates a logical VM Console. KVM Session owns frontend
selection, fullscreen intent and leaf lifetime. Neither leaf owns native
Console registration. Emulator Control supplies the cooked Console.
Emulator Session coordinates Machine, Control and KVM Session and requests
Broker handoff between cooked and raw Console objects. Machine consumes
only KVM Types within KVM.

The direct dependency maps for [Lib](../../src/lib/component_dependencies.cmake),
[KVM](../../src/kvm/component_dependencies.cmake) and
[Emulator](../../src/emulator/component_dependencies.cmake) govern source and
target dependencies. An interface suffix does not authorize additional
consumers. Worker, mailbox and input support contracts remain leaf-only.

`audio/pcm` owns a bounded copied-PCM FIFO and one stream worker that drains it
through the native output adapter. The Windows adapter owns one shared WASAPI
endpoint and waits on its event or cancellation; it adds no second worker.
Bounded pause waits until the unconsumed suffix fits the caller's recovery
window and returns its length after native stop, including unsubmitted frames.
Flush still guarantees submission only. The SB DSP owns the current DMA block
and Compat binds playback to virtual clock transitions. Machine excludes the
old device from restore startup. BIOS timer setup precedes SB initialization.
Lib owns neither synthesis, emulator clock nor guest-device protocol. Compat's
speaker worker supplies synthesized PCM and owns tone timing; an output failure
ends that worker with one diagnostic, while shutdown cancellation stays silent.
There is no automatic retry or restart. A native-output failure is observable
to the consumer; no platform silently discards samples as successful playback.

`audio/midi` accepts complete short and bounded copied SysEx messages. Its
Windows owner submits stable headers directly to WinMM and waits on completion
or cancellation events, without an additional worker or timed polling. It
does not own guest byte parsing, synthesis or instrument banks. MIDI volume
is an optional host-device capability, unlike stream-local PCM gain.
Neither audio leaf depends on the other audio leaves.

SoftPC's supported guest MIDI output is the original MPU-401 route. Its
unsupported SB-MIDI DSP route consumes the byte following 38h, or UART data
after 34h..37h until the existing DSP reset, without interpreting it as PCM
commands or submitting native MIDI. These are states in the existing DSP
parser. The snapshot write-state byte stores UART as 34h. Restore maps
legacy decimal 13 to 34h and accepts the other states 1 through 12 unchanged.
DSP write readiness is not a playback ACK. A DSP reset preserves the
independent MPU mode, pending reply, parser and MIDI output. Device attachment
initializes the MPU. An explicit MPU reset still cancels partial messages.

Neutral service contracts live at the owning component root.
Native implementations stay with their service. Types owns the external
vocabulary needed by matching platforms. Its platform contracts have
that narrower audience under the same direct include rule. Native input decoding is
declared by Base's adapter support interface and implemented only by Base;
callers never reach its platform headers. KVM owns neutral event delivery. Emulator Session owns
guest character synthesis. Lib Window decodes window messages and queries key state. Emulator consumes neutral KVM events, not native records. The
Base adapter support interface is not an application input API.

Emulator session control is the sole product-state writer. VM, broker, and KVM
workers only enqueue copied events/completions to its emulator-owned queue. The control thread
derives runtime commands independently from the required component instances,
using config, frame route, and completed actual state; a derived action is
control-private and is never a shared VM/presenter intent. Runtime owns the
internal sequence of every accepted command, including reset, and reports its
one completed public fact. VM `run_generation` is SoftPC-only. Component
readiness is returned by each component's own creation/start contract; shared
KVM carries no global configuration generation.

Machine's input queue mutex orders admission against the executor's pause
cutoff. Pause/debug stop freeze ordinary input delivery without draining or
discarding pending events. Genuine resume preserves FIFO order at the normal
one-event-per-safe-callback cadence. Internal paused state-read continuation
does not reopen input. Driver snapshots contain machine/device state, not
pending host FIFO events; cold start/reset and successful state replacement
clear the previous run's queue. State refusal is distinct from queue overflow.
Pause does not promise to preserve ordinary host input transitions or reconcile
host and guest key state on resume. Session retains local keyboard-release and
source-lifetime bookkeeping, not a second guest-input delivery path. Mouse
input has no Session ledger and remains running-only.

SoftPC passes copied `{chord, identifier}` registrations to each KVM component.
The components may generically recognize and suppress a registered chord, but
only enqueue `KVM_TYPES_EVENT_HOTKEY` with its identifier. They never execute an x86 callback or
interpret pause, reset, guest CAD, or another identifier. Their ordinary input
and matched-hotkey events are `kvm_types_input_event` variants, constructed through the
one `kvm-base` utility path and carrying their source component handle for
lifetime tracing only. The cooked monitor instead produces handle-free
`monitor_input_event` values. Both families enter SoftPC's one input FIFO as
distinct payloads in arrival order; the control thread is their sole consumer.
The generic matcher keeps pending only possible chord prefixes inside its own
component instance, preserving guest-input order on mismatch. Window and VM
Console maintain separate ledgers. Matching accepts each record's modifier
snapshot even when a modifier make was not observed in that instance; no
additional source-local modifier-participation restriction is imposed.

Every `kvm-window` and `kvm-console` instance owns a private control mailbox
and its own native worker(s), and borrows a producer-owned frame exchange.
Their transport mechanics live in `kvm-base`; control mailbox instances remain
private, while the opaque frame exchange carries immutable held references. SoftPC invokes the specific
component API it has chosen; components communicate back only through the
copied input-queue entry supplied at creation.

The emulator control FIFO transports a consumer-owned nonzero kind and bounded
opaque payload. Base owns the common ACK command. Closing admission
needs no queue record. Window owns its title, freeze and release operations.
Native leaf APIs remain typed;
there is no application-facing raw control mailbox.

Product owns one KVM Base publisher. Window and Console take independent
processing and displayed pins on a six-slot primary exchange. A graphics
publication can supply a separate Console status page with four slots.
Standalone leaf exchanges retain four slots. Only slot metadata exists
at creation. A writer prepares cells with an optional bitmap font and maps,
or an RGB image. Equal specifications reuse their allocation. The exchange
retires incompatible unheld payloads. The executor requests capture through
KVM Types. One driver fill and one text validation precede atomic publication.
Session reads publication metadata. KVM borrows both readers across view changes.
Product binds the Session status builder before starting the executor and
joins the executor before destroying presentation. Readers retire before the publisher.
Base moves pointers,
with no frame update callback or per-publication allocation/copy. Window derives
damage on consumption by comparing resolved colours with its existing RGB
surface; it updates changed pixels and invalidates their enclosing rectangle.
Machine publishers resolve graphics into numeric 0x00RRGGBB words before crossing
the Window ABI; source palettes stay machine-private. Text decodes its own palette
and graphics reads direct RGB. A valid Window surface can reuse the last
held text image when cells, geometry, palette, underline and font match. First
frames and recreated surfaces invalidate fully; same-size mode changes compare
actual pixels. Cursor overlays invalidate their old/new rectangles separately.
Native invalidations accumulate until paint. No previous-frame cache is added.
A shared four-byte cell stores a scalar or banked bitmap reference, width,
foreground/background indices and underline. Only the VM decodes device
attributes. Window renders bitmap references directly and requests clipped
host masks for scalars. Console projects references through the supplied
maps and scalars through Lib Console. A wide lead owns a continuation on
the same row. Host-specific output remains in the platform providers.
Emulator machine publishes every complete driver-produced frame, preserving
no-frame readiness but performing no content comparison. Dirty/readiness belongs
to the driver; a driver without dirty tracking may always produce. Machine
and Window use the same pending authority: an older notice may select the latest
complete frame without losing damage. VM alone supplies SoftPC character
meaning; original producer dirty does not cross the KVM frame ABI.
Take pins processing while releasing the pending slot. Both leaves retain old
displayed input until successful finish, then retain its replacement through
idle time. Console compares mapped cells against that old input; the broker
keeps only geometry/palette/tail metadata, not duplicate cell arrays. Native
recovery overrides cell reuse. Failure requeues only an unsuperseded input; it never
replaces newer pending content. The broker reports logical
Console activation through its neutral event sink after binding succeeds;
kvm-console only wakes its existing worker to draw pending content. Empty means
no output. Unbound Console output succeeds without native drawing and retains
that input. Activation requeues held input if no newer frame is pending, through
the existing worker/output path, without another producer publication.
Before native activation, the existing broker binding helper synchronously sends
INPUT_RESET through the logical Console after old-reader quiescence. kvm-console
clears its held keys, incomplete text and mouse baseline, retaining registrations
and pending frames. No new input can precede that reset. Rollback uses the same
helper; RESET is not activation success or permanent KVM source retirement.
Cooked rollback restores only an unfinished line request observed after reader
join; ordinary cooked activation remains explicitly armed by the caller.
Emulator session alone holds pending_line through consumption of the copied line
event. Provider prompt readiness is level-triggered; notifications and explicit
requests are handled even while that line is pending. Frame events drive display,
not input admission. Notification output cancels and joins an unfinished cooked
read through the broker's existing retirement path; completed queued commands survive.
Emulator Control forwards this operation without new state. Confirmed broker handoff
also clears pending_line, never a desired-state change alone.
Win32 broker isolates raw frame output from the original cooked screen buffer.
The broker selects and restores native display metadata inside its existing
output transaction, before reader startup; same-mode replacements do not switch
screens. Frame output does not shrink the native window to its fixed cell grid.
The original cooked text/cursor/scrollback remain native-owned, not copied or
reconstructed by Session. Broker disposal restores that original buffer.
Window displacement retains integer remainders
internally without changing the copied input ABI. Post-start worker exits share
one failure/retirement cleanup path; startup failure remains distinct. Unexpected
Console borrows I/O failure events through callback return.
Asynchronous consumers copy the data they enqueue. Broker replacement
includes old-binding cleanup before the next transaction can enter. Types owns
external declarations; actual component consumers own OS linkage requirements.

## BOP And Firmware Boundary

Original BOP instruction decoding and `BOP FE` control flow remain in the
original CCPU. The compatibility host implements only the finite hardware and
firmware BOP services actually reached by the selected ROM. DOS, WOW, NTVDM,
and x86-service selectors remain unavailable.

## Timing Boundary

The original host timer remains the only source advancing original SoftPC
timer/device work. Runtime scheduling may wait or yield host CPU time but may
not manufacture guest ticks, map nominal MHz to instruction counts, or add a
second guest clock.

Compat treats native timer callbacks as coalesced executor notifications.
The executor earns each original `HOST_IDEAL_ALARM` heartbeat from elapsed
Lib monotonic time, delivering at most one per instruction boundary. A joined
pause retains elapsed credit but excludes paused host time; reset and snapshot
restore discard bootstrap credit. Native callback frequency does not advance
the guest clock directly.

PIT0 uses that same timeline including the elapsed fraction of the
current heartbeat. Sampling a counter and servicing a wake settle the
same phase. Neither path invents clocks between samples. The executor
schedules the earlier of the next heartbeat and the PIT deadline.
Only the heartbeat advances other devices. Quick Event spreads overdue
IRQ0 requests. While its callback is queued, each PIT service may deliver
one request from subsequent wraps and debit that supplement. The callback
still owns its original batch. A completed reload cancels the old PIC request and
the queued callback by handle and owner, including after handle wrap.
SCPW keeps its active flag and the queue supplies the handle on restore.

## KVM Input And Shutdown Admission

Window has one final event filter after shared matching. Frozen ordinary
key/mouse is consumed there; local capture/blink guards remain independent.
The existing pending make stores a leaf-supplied ordinary replay permission.
Window denies it for makes received while frozen; later unfreeze/repeats do
not upgrade that cached make. This does not alter chord matching or releases,
and kvm-base has no frozen state. Only keyboard events determine prefix replay; mouse and close do not flush it.
Keyboard order is preserved without buffering key/mouse interleaving. A partial
sink failure is terminal, never retried; the detecting thread reports the first
failure independently of wake success. Worker quiescence precedes retirement,
not fault notification. Closing admission excludes both new frames and new
controls. Normal shutdown drains accepted controls before retirement.
Frame and
control have independent locks; only terminal admission takes both, frame first.
Ordinary control does not wait for rendering or frame observation.
A Console or Window ACK marks a FIFO position. The worker processes prior
controls and consumes the pending latest frame before emitting one ACK
through the existing input sink. Skipped presentation is distinct from success. It does not wait for native paint. Frame
coalescing still applies. Callers own request ordering and waiting policy.

Logical Console uses atomic binding generations and reference counts.
Logical Console event/output gates, KVM frame/control and broker
output/transaction locks use Base blocking mutexes. Each consumer owns its lock
instances, scope and order; Base owns the primitive implementation, not handoff
policy. No callback may synchronously reenter binding/destruction. Storage
owns each CRT stream directly; medium and writer embed file state, while
owned-byte reads use a stack file. Close consumes the stream, not its container.

Pure Window geometry, cursor rectangles, frame pixel conversion and relative
motion scaling belong to kvm-window root helpers. Native files marshal SDK
values and own actual drawing/messages/capture. Worker context borrows processing/displayed frames from the producer exchange;
native cleanup runs on the worker, context storage release follows join.
Base event is one opaque platform allocation, not a pointer-only outer wrapper.
KVM destruction requests terminal stop, uses a dedicated terminal wake distinct
from ordinary mailbox notification, waits for the worker to exit, then releases
its context and callback dependencies. A KVM native stop/join failure that leaves
worker exit unconfirmed terminates the process without application callbacks.
Every normal KVM destroy return consumes the object; post-join cleanup errors
are reported while independent resources are still released. A KVM notification failure after copied work has been
accepted reports once through the existing failure
sink; it is not a second request rejection and is never replayed. Window blinking uses
one native timer message path, including native modal loops, not outer-loop
timeout scheduling.
Task owns cancellation and entry/context, embedded in one platform allocation.
The native thread directly invokes that entry; root task destroy joins before
releasing cancellation and disposing the allocation. Cancellation/join/destroy
return status. Destroy fails only while ownership remains. Explicit reap distinguishes
retained ownership (INTERNAL_ERROR) from a consumed task with native close
failure (IO_ERROR). Linux nonblocking reap requires a prior successful join. Emulator machine propagates shutdown
failure so its owner cannot release live callback targets or the driver.

Synchronous request rejection returns `lib_status`, with normal wait outcomes
separated into output values. Ordinary synchronization and local cleanup stay
inside their owning component. A failed public create leaves its output null;
failed file close consumes the stream and cannot be retried. Expected local
outcomes remain local; Base task ownership failures still return status to their
owner. Broker native-reader exit failures cannot return unsafe ownership.
Broker and presentation destruction consume on normal return while preserving cleanup errors;
PCM failed creation cannot strand an inaccessible worker. Accepted KVM requests report
asynchronous failure through the existing control-queue sink. No alternate
event path exists.

Broker keeps the original Console fields intact and isolates replacement
readers. Both KVM leaves own source-local Base decoder state. One unmatched
Console record yields one KEY carrying its control state, virtual key,
native scan, UTF-16 unit, repeat count and edge alongside decoded identity.
Window requests character translation only for unmapped transitions.
A source-local matcher replays pending records in order and consumes hotkeys
before delivery. A delivered make cannot become a consumed chord later.

Base decodes complete scalars and recovers from malformed prefixes.
KVM leaves stamp origin.source and origin.identity before hotkey matching.
Session preserves both across guest repeats, generated keys and releases.
Direct product injection uses zero origin. Frame publication carries sequence,
graphics and the raw Console grant together. Window visibility does not
imply graphics.

Emulator Session expands guest repeats. For a character-only make it queries
the Base layout and uses the existing guest held-key ledger to avoid
releasing real keys. An unmapped scalar stays on KEY with key zero.
Direct KVM consumers can use the original fields without synthesis. Physical
identity is PC set-1, with zero indicating unavailable, not a native OS scan
contract. Console raw events and KVM events share the Lib Types key vocabulary.
