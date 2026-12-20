# Machine-linked unit tests

## Coverage ledger

Freeze the unit registrations on S43 Machine archive consumers at
11e69d17. One CTest name is one row, including CPU variants and command
selectors. Disjoint reviews cover the two Machine suites (21), device
selectors and display/audio tests (17), and remaining targets (13).
Reconcile each name with its actual executable, assertions, providers
and proposed receiver. Keep, decouple, split or migrate. No deletion.
Finish when no row is duplicated or missing, all 22 unit binaries are
accounted for and costs are separated from predictions.

## Findings

K keeps the case with its current owner, including conditional holds.
D proposes a narrower binary. S separates distinct assertions at their
owner, preferably within an existing binary. M moves a whole workflow
to integration. Link scope is the minimum supported by inspection at the
existing object boundaries, not a successful alternative link. P1 was read only. The owner subsequently approved P2 through P5.

Treat the component's observable contract as the unit. A reset or
guest instruction can be stimulus for a specific CPU or device check.
A workflow whose result depends on independently observed guest and host
outcomes belongs in integration. Preserve every assertion, both profiles,
fixtures, launches, locks and timeouts. Do not drop a small-tier observation
silently. Any migration requires an explicit coverage decision before
implementation. Keep targeted selectors in the regression plan.

### Case inventory

Names omit only the app-softpc/ prefix. EXEs omit softpc- and .exe.
Source anchors are under test/app-softpc in the case's directory unless
qualified. CPU variants share the source. A K or S row retains the
profile archive and current VM driver for the remaining Machine scope
unless a narrower binding is proved. Relevant ownership and registration
are in CMakeLists.txt lines 72-85, 359-367, 438-555 and 800-899.

| Case | EXE | Action | Evidence | Assertion, dependency and receiver |
| --- | --- | --- | --- | --- |
| `machine/platform_failure_smoke_spc386` | `platform-failure-spc386-smoke` | K | platform_failure_smoke:22 + compat/platform_failure_smoke:107 | Create/reset/run with failing platform initialization, freeze, resume and stop. Keep profile-specific Machine drivers and strong Compat replacements isolated. |
| `machine/machine_smoke` | `machine-tests` | S | machine_smoke:442,491 | Keep actual boot, BIOS, A20, ports and display. Give local watch combinations to Machine debug in the same suite; debug still binds the executor. |
| `machine/partition_image_smoke` | `machine-tests` | M | partition_image_smoke:78 | Guest BIOS partition boot and reads through Storage, verify RAM and untouched base MBR, EBR and sectors after overlay writes. Integration receiver with real image and debug stop. Reuse existing process selector. |
| `machine/lifecycle_smoke` | `machine-tests` | S | lifecycle_smoke:23,72 | Separate thread-local observer replacement and isolation into Compat CCPU lifecycle checks. Keep executor depth, heartbeat and stop on Machine. |
| `machine/checkpoint_smoke` | `machine-tests` | S | checkpoint_smoke:239,407,719,1168,1232 | Separate local queue encoding and ordering under queue archive tests after matching preconditions. Keep reentry, HLT, BIOS, PIC, PIT, SAS and mounted-media restoration together. |
| `machine/dual_media_smoke` | `machine-tests` | K | dual_media_smoke:28 | Mount failure preserves media, CMOS and reset select boot source. Machine, BIOS, Storage and drives. |
| `machine/irq_smoke` | `machine-tests` | S | irq_smoke:26,147,232,389 | Separate 8042 sets, translation and pending break into keyboard checks in the same profile suite. Keep keyboard IRQ release, EOI ordering, PIC acceptance and CPU dispatch together. |
| `machine/pit_smoke` | `machine-tests` | K | pit_smoke:45,171,262 | Latch, phase, partial programming, real IRQ0 delivery and event state. PIT, clock, queue, PIC and CPU. |
| `machine/fdc_smoke` | `machine-tests` | K | fdc_smoke:24,214,437 | Media change, CHRN, missing media, DMA and non-DMA transfers, format. FDC, GFI, DMA and Storage. |
| `machine/printer_smoke` | `machine-tests` | S | printer_smoke:16,45 | Give invalid parallel host snapshot states to Compat. Keep LPT ACK, buffered output and file restoration in Machine. |
| `machine/serial_smoke` | `machine-tests` | K | serial_smoke:39 | COM status, archived host output and file order across reset. UART and host stream in Machine. |
| `machine/mouse_smoke` | `machine-tests` | K | mouse_smoke:41,98 | InPort and COM routing, motion, buttons and guest IRQ result. Real guest handlers and port bindings. |
| `machine/bop_smoke` | `machine-tests` | K | bop_smoke:59,208 | BIOS vector installation, absent extensions and serial/parallel calls. Keep real reset and callback tables. |
| `machine/x87_span_spc486` | `machine-tests` | K | x87_span_smoke:13 | Segment limits, save/restore, exception stack and untouched memory. Real x87, SAS and CPU stop. |
| `machine/x87_page_spc486` | `machine-tests` | K | x87_page_smoke:13 | Mapped and crossing x87 accesses and fault state versus baseline. FPU, paging, physical RAM and stop. |
| `machine/bit_index_spc486` | `machine-tests` | K | bit_index_smoke:11 | Index, width, flags, stack and memory outcomes. CCPU instruction execution and SAS. |
| `machine/vga_frame_spc386` | `vga-frame-spc386-smoke` | K | vga_frame_smoke:1269,2545,2772 | Actual graphics initialization, ports, DAC, mode/BIOS transitions, snapshots and painted pixels. Keep display pipeline and host_simulate wrap. Internal grouping only. |
| `machine/tss_debug_spc386` | `tss-debug-spc386-smoke` | K | tss_debug_smoke:23,246 | Task switch, DR6, delayed exceptions and refetch. CPU with Int1_t and Int1_f wraps. |
| `softpc.new/base/ccpu386/bios_access_spc386` | `bios-access-spc386-smoke` | K | bios_access_smoke:23,87,126 | Permissions, crossing linear pages, A20 and v86 fallback. Machine mirror driver with xtrn2phy and host_simulate wraps. |
| `machine/machine_spc386` | `machine-spc386-tests` | S | machine_smoke:442,491 | Keep actual boot, BIOS, A20, ports and display. Give local watch combinations to Machine debug in the same suite; debug still binds the executor. |
| `machine/x87_span_spc386` | `machine-spc386-tests` | K | x87_span_smoke:13 | Segment limits, save/restore, exception stack and untouched memory. Real x87, SAS and CPU stop. |
| `machine/x87_page_spc386` | `machine-spc386-tests` | K | x87_page_smoke:13 | Mapped and crossing x87 accesses and fault state versus baseline. FPU, paging, physical RAM and stop. |
| `machine/bit_index_spc386` | `machine-spc386-tests` | K | bit_index_smoke:11 | Index, width, flags, stack and memory outcomes. CCPU instruction execution and SAS. |
| `machine/irq_spc386` | `machine-spc386-tests` | S | irq_smoke:26,147,232,389 | Separate 8042 sets, translation and pending break into keyboard checks in the same profile suite. Keep keyboard IRQ release, EOI ordering, PIC acceptance and CPU dispatch together. |
| `machine/pit_spc386` | `machine-spc386-tests` | K | pit_smoke:45,171,262 | Latch, phase, partial programming, real IRQ0 delivery and event state. PIT, clock, queue, PIC and CPU. |
| `machine/cpu_profile_spc386` | `cpu-profile-spc386-smoke` | K | cpu_profile_smoke:45,377,709 | Instruction profile, paging, NPX, IRQ, video reentry and stack. Preserve profile-specific expectations and PF, ica_intack, do_intrupt, OUT8 wraps. |
| `machine/sound_smoke` | `sound-smoke` | S | sound_smoke:156,194 | Keep PIT/PPI snapshot matrix and reset checks as units. Move guest DOS playback through Compat and actual PCM worker with final sink probe to integration. Preserve SB blocks, shutdown and cold reset. |
| `softpc.new/host/src/keycode_smoke` | `keycode-smoke` | D | keycode_smoke:8,67 | Scan tables, modifiers, Num Lock and Pause. Share production nt_keycd object and Types with original includes. Drop VM, sound fixtures and Machine archive edge. |
| `machine/vga_frame_smoke` | `vga-frame-smoke` | K | vga_frame_smoke:1269,2545,2772 | Actual graphics initialization, ports, DAC, mode/BIOS transitions, snapshots and painted pixels. Keep display pipeline and host_simulate wrap. Internal grouping only. |
| `softpc.new/base/ccpu386/bios_access_smoke` | `bios-access-smoke` | K | bios_access_smoke:23,87,126 | Permissions, crossing linear pages, A20 and v86 fallback. Machine mirror driver with xtrn2phy and host_simulate wraps. |
| `softpc.new/base/cvidc/chain2_rule_smoke` | `chain2-rule-smoke` | K | chain2_rule_smoke:35 + machine/mirror_driver:4 | Rule writes, latch, SAS and dirty tracking. Keep real reset, GDP and device registration, not generated rules alone. |
| `machine/text_console_compat_smoke` | `text-console-compat-smoke` | K | text_console_compat_smoke:6 + compat/text_console_compat_smoke:28 | Machine is the harness for monochrome, DIB and text publication. Console and DIB reference sc, video callbacks and live surfaces. |
| `machine/cpu_profile_spc486` | `cpu-profile-smoke` | K | cpu_profile_smoke:45,377,709 | Instruction profile, paging, NPX, IRQ, video reentry and stack. Preserve profile-specific expectations and PF, ica_intack, do_intrupt, OUT8 wraps. |
| `softpc.new/host/src/sb_fm_smoke` | `sb-fm-smoke` | K | sb_fm_smoke:14 | FM flag transitions and real SB snapshot. Requires PIC, DSP, parser and mixer even without Machine creation. Removing direct VM input alone leaves display dependencies. |
| `machine/platform_failure_smoke` | `platform-failure-smoke` | K | platform_failure_smoke:22 + compat/platform_failure_smoke:107 | Create/reset/run with failing platform initialization, freeze, resume and stop. Keep profile-specific Machine drivers and strong Compat replacements isolated. |
| `machine/device_contract_dma` | `device-contract-smoke` | K | device_contract_smoke:1720,1822 | DMA ports, transfer, address and count. DMA controller, SAS and real RAM. |
| `machine/device_contract_memory` | `device-contract-smoke` | K | device_contract_smoke:2214 | Physical access, A20, paging and width boundaries. Machine memory, CCPU and SAS. |
| `machine/device_contract_disk` | `device-contract-smoke` | K | device_contract_smoke:1881 | INT 41h table, BIOS_DISK_IO geometry and seek results in registers. BIOS, CPU and guest memory. No real HDD required. |
| `machine/device_contract_rom` | `device-contract-smoke` | K | device_contract_smoke:1944,1971 | ROM search, mapping and reset registers. SAS, actual firmware and CPU reset. |
| `machine/device_contract_descriptor` | `device-contract-smoke` | K | device_contract_smoke:224 | Descriptor and cassette block movement. Descriptor access, memory and A20. |
| `machine/device_contract_cmos` | `device-contract-smoke` | K | device_contract_smoke:276 | Time format, CMOS ports, POST memory and snapshot state. CMOS, ports and Machine setup. |
| `machine/device_contract_eoi` | `device-contract-smoke` | K | device_contract_smoke:63,108,186,2358 | PIC EOI, reinitialization, unused IRQ and I/O isolation. Keep high-port alias observation in current selector pending a matching port owner. |
| `machine/device_contract_irq` | `device-contract-smoke` | K | device_contract_smoke:139 | Delayed interrupt via host queue to PIC. Preserve scheduler and PIC, no guest handler claim. |
| `machine/device_contract_sb_dma` | `device-contract-smoke` | K | device_contract_smoke:1530,1664,2433 | DSP progress, DMA resources, port registration and snapshot consistency across resets. Actual controller and SB state. |
| `machine/device_contract_sb_commands` | `device-contract-smoke` | S | device_contract_smoke:1046,1097,2415 | Keep command, backpressure, MIDI, completion and paged DMA checks as units. Give executor and pause scenarios an integration selector with the same setup and stubs. |
| `machine/device_contract_sb_archive` | `device-contract-smoke` | K | device_contract_smoke:1998,2410 | Local device archive and parser state. Keep independent sb-save and sb-load consumers for cross-process verification. |
| `compat/quick_time_smoke` | `quick-time-smoke` | K | quick_time_smoke:9 | Elapsed microseconds over a real sleep. Needs Base and production monotonic clock. Keep current binding until clock and lifecycle handling can be reused independently. |
| `machine/tss_debug_spc486` | `tss-debug-smoke` | K | tss_debug_smoke:23,246 | Task switch, DR6, delayed exceptions and refetch. CPU with Int1_t and Int1_f wraps. |
| `compat/gfi_image_failure_smoke` | `gfi-image-failure-smoke` | K | gfi_image_failure_smoke:3 | Storage replacement ownership, geometry rejection and eject. Command registration binds FLA, DMA, GFI and empty-drive callbacks. Avoid fake device stack. |
| `compat/hdd_media_failure_smoke` | `hdd-media-failure-smoke` | D | hdd_media_failure_smoke:18,104 | White-box replacement, close failures and capacity. Storage with existing fixture and observed fdisk_iodetach boundary. Preserve actual controller detach elsewhere. |
| `compat/audio_failure_smoke` | `audio-failure-smoke` | D | audio_failure_smoke:235,301,367 | PCM and synchronization failures, backpressure, reset and real timer-2 waveform. Base, existing fixture, real nt_sound and narrowly checked sound configuration input. |

### Reconciliation and scope

The 51 names map to 38 K, 3 D, 9 S and 1 M. Six duplicated CPU cases
in the two Machine suites are separate registrations, as are the two
profiles of the five standalone families. Preserve the actual 386 and
486 compile definitions. The remaining 11 device selectors share a
single executable with local PCM and MIDI replacements. The two Machine
suites keep 15 and 6 cases in separate processes. Dispatch by exact
name. A label change saves no link.

The full S43 Ninja graph has 28 Machine archive EXE edges. Besides the
22 unit EXEs, five EXEs directly serve seven integrations (audio lifecycle,
snapshot transaction, three runtime selectors, command provider and
presentation shutdown). Keep those and the product. Two more CMake
drivers run snapshot transaction and device contract indirectly. Preserve
snapshot_cross_process and sb_archive_cross_process including sb-save
and sb-load. Do not infer coverage from the direct unit labels alone.

All 22 unit EXEs contain nt_graphics_tick. Each explicitly receives
seven softpc-vm objects and firmware. The archives hold 253 members
each. The common graphics object is compiled once. CMake deliberately
injects VM objects to resolve CPU debug observers. Do not reverse that
global ownership to solve a leaf test. Machine tests generally need
the real board. Isolate differing GNU wraps and replacement symbols,
especially the platform failure and BIOS drivers. No additional merger
is justified by matching library names alone.

### Dependency checks and proposed order

Inspect the active test object paths from build.ninja and COFF global
definitions and undefined references with the toolchain nm and LTO
plugin. The following are object dependencies. They need not be calls
executed in the tested scenario.

1. Keycode has one Machine import, KeyMsgToKeyCode. nt_keycd.c.obj has
   no undefined symbols. Share the same production object, retain Types
   and original include/profile checks. Eliminate direct VM objects,
   Machine archive dependency and unused PCM/MIDI fixtures together.
   The archive alone still invalidates on graphics edits. Check existing
   ownership gates before moving the object. No new production API.
2. Audio failure imports HostPpiState and host_timer2_waveform. Keep
   nt_sound, Win32 services and the test's actual Compat audio body.
   It already provides the timing and tone endpoints. host_runtime_inquire
   pulls platform.c and nt_video_funcs. platform.c:284 accepts C_SOUND_ON.
   Test the exact request at the existing fixture boundary and preserve
   the real waveform and queue assertions. Reject a no-op tone backend.
3. HDD failure has one Machine import, fdisk_iodetach. It pulls fdisk,
   host configuration and platform. Keep the actual detach call at
   hdd_media.c:62 and observe count/order in the test. Require a separate
   assertion for real controller unbinding through Machine teardown
   (machine.c:417) before substituting the receiver. A call site alone
   proves no coverage. Retain the existing link if that check fails.
4. Keep quick_time for now. The two clock imports pull platform.c and
   nt_video_funcs. Extracting the production clock just for this probe
   would involve lifecycle and timer state. Revisit at a natural boundary.
   GFI has seven imports from DMA, FLA and GFI providers. Registration
   reaches real callbacks even though the assertions target media.
   FM pulls PIC, DSP and the complete SB archive. Avoid broad test doubles.
5. Treat splits as responsibility work, not a speed claim. Reuse existing
   binary selectors and preserve startup order. For partition_image use
   an integration driver only if private header access is resolved legally.
   In sound keep real PCM and the terminal probe. For sb_commands retain
   all preconditions and prove the executor scenarios also pass alone.
   Do not move private tests wholesale into an external fixture or link
   another full VM just to classify a case.

### Incremental cost

Read S43 P1 .ninja_log, not an unchanged second build. The first build
took 30.830 s. Both VGA test objects changed as well as nt_graph and
the timestamp entry. The two archives finished at 11.804 and 11.994 s.
The 28 links consumed 137.469 task-seconds and ended at 30.407 s.
Hold each link duration and observed start order fixed, dispatch onto
the earliest free of eight slots after its profile archive completes.
Use the replay baseline for deltas. Delete only the named link jobs
for a subsequent unrelated graphics edit.

| Excluded jobs, cumulative | Links | Task-seconds avoided | Replay finish s | Saving s |
| --- | ---: | ---: | ---: | ---: |
| None | 28 | 0 | 30.383 | 0 |
| Keycode | 27 | 5.044 | 30.140 | 0.243 |
| Also audio failure | 26 | 7.816 | 29.624 | 0.759 |
| Also HDD failure | 25 | 10.550 | 29.247 | 1.136 |
| Also quick time, hypothetical only | 24 | 15.817 | 27.635 | 2.748 |

The model omits scheduling feedback, process startup variation, cache
changes and one-time migration costs. Removing the three jobs saves
7.7% of link work in this sample, not 10.55 seconds of elapsed time.
There is no evidence of a 15-20 s first build or a stable sub-minute
delivery from these changes. A new build graph must prove the exclusions
by comparing changed inputs, exact CTest selectors, both profiles and
actual outcomes, including the two indirect integrations. Compare repeated
interleaved warm runs for graphics, each isolated owner and unchanged
inputs. Keep all observations and one process per case. No alternate
graph was built or run in this audit.

## P2 leaf links

Use the original device objects directly for keyboard and speaker tests
and Storage for the HDD fixture. Keep original compile definitions,
production archive order and real timer-2 calls. Reject unexpected sound
queries. Check one controller detach before media release and verify
both real HDA adapter table entries become empty after Machine destruction.
No new production state or change to the product. The leaf links omit
the VM, firmware and audio fixtures. Ninja retains an order-only edge
to the existing device target for the two reused objects, so a cold
standalone build can still compile other devices.

Four focused cases passed. A separate object-library trial passed all
225 but changed the product code layout. Discarded that variant. The
final full rerun passed 189 unit, 16 integration and 20 checks. Both
destinations matched with unchanged INIs. Product .text again matches
5c1a93fb. Baseline incremental trials used three invalidations of the
generated nt_graph object with a warm eight-slot build. Each recompiled
the graphics object and timestamp entry, archived twice and linked 28
executables in 24.455, 18.757 and 20.241 seconds.

## P3 suite responsibilities

Separate debug watch combinations and 8042 translation under both
profiles and queue ordering under the default Machine suite. The queue
uses real CPU counters and clock control, so the isolated archive test
with substitute counters cannot receive it. Reuse the processor driver
for boot and cleanup. Keep release and EOI ordering under IRQ. Move the
observer probe into Compat behind its test interface, preserving the
call before the Machine thread. Exercise invalid LPT archive states
in the existing Compat parallel test before its output failure cases.

Five new independent launches, zero new executable links. The pre-split
706 assertions remain, including both queue resets on the supplied
machine. The keyboard test independently executes POST to 7C00h.
The focused run passed 25 cases and final full delivery passed 194
unit, 16 integration and 20 checks in 53.168 s through verification.
Both releases matched with their INIs intact.

## P4 integration receivers

Move partition_image_smoke to the existing runtime suite through the
public Machine interface. The sound executable now runs the PPI matrix
as a unit and the DOS playback and PCM/SB worker assertions as
integration/app-softpc/sound_delivery_smoke. Device contract keeps
commands, backpressure and paged DMA under sb-commands. The new
integration/app-softpc/sb_executor_smoke selects sb-executor with
its reset, execution and pause checks. The commands have distinct work
directories. Preserve the existing save/load drivers.

Across the three source bodies the same 787 assert expressions remain
including multiplicity. Both executables rejected missing, unknown and
extra arguments for the new selectors. All 11 focused checks passed,
including independent launches and cross-process SB archive. Global
delivery passed 193 unit, 19 integration and 20 checks in 45.781 s
before Git. Both releases verified with unchanged INIs.

## P5 final verification

The approved 38 keeps, three leaf links, nine split registrations
and one migration are accounted for. The root CTest file and the full
inventory agree. From 225 to 232, partition moved, five suite launches
were added and two new integrations received sound and executor work.
Of the 224 names retained, only sound_smoke changed its command, gaining
the ppi argument. Common labels, locks, timeouts, costs and slots held.
The two indirect cross-process consumers passed. The final registration
check rejects duplicate App invocations under distinct names. Both
isolated selector pairs passed and both deliberate duplicate pairs failed.
Nine invalid launches (missing, unknown or extra arguments across sound,
executor and DMA probes) failed as required. Only SB save/load accepts
a file argument. Assertions remain enabled on test programs.

### Incremental timings in seconds

Eight-job Ninja, warm x86 Release. Update only the timestamp of the
build-tree nt_graph object before each graphics run. Ninja actually
recompiled nt_graph and the timestamp entry, rebuilt both archives and
linked 28 or 25 programs. This models a warm invalidation, not an edit
to display logic or a cold build. No VGA fixture edit was included.

- Complete preset before P2: 24.455, 18.757, 20.241. After P4:
  18.807, 19.341, 18.482. Median 20.241 to 18.807 (7.1%).
  All three isolated programs kept their hashes and modification times.
- To control for order, keep the P4 graph common. Use a temporary Ninja
  entry including the same graph. A also executes the three displaced
  links from the saved P1 graph with the original fixture objects rebuilt
  from 5c1a93fb and private outputs. Each legacy fixture ran successfully.
  B leaves them out. Both use the same eight slots and warm caches. This
  measures the marginal cost of those three links, not two full deliveries.

| Order | A 28 links | B 25 links |
| --- | ---: | ---: |
| AB | 19.703 | 19.518 |
| BA | 21.437 | 18.713 |
| BA | 20.480 | 18.020 |
| AB | 19.057 | 16.419 |

Medians 20.092 and 18.367, four positive pairs. The range of paired
savings was 0.185 to 2.724. Forced individual link-only runs (ABBA,
no source compile) used the original or final object sets:

| Link | A samples | B samples |
| --- | --- | --- |
| Keyboard | 1.988, 1.495 | 0.951, 0.737 |
| HDD | 1.480, 1.540 | 0.721, 0.755 |
| Audio | 1.835, 1.485 | 0.769, 0.802 |

An initial unchanged-input control still had three stale private links
after the last graphics B run. Exclude that warmup. Subsequent ABBA
runs took 3.832, 3.234, 3.096, 3.161 with only the timestamped product
linked each time. No dependable no-op improvement claimed.

### Review

- Performance: smaller invalidation set. No VM speed or fixed delivery
  deadline claim. All 313 src compile records matched including commands,
  as did PE .text SHA-256
  0c930b3271e3cd23a4764c8705ae1bce061764ed3e08068147d0123e9d43683c.
- Complexity: source estimate for touched C and header bodies counts
  one per function and each if, for, while, case, logical and/or and
  conditional operator, excluding comments, literals and directive lines.
  Functions 211 to 218, aggregate 1104 to 1114, peak 39 unchanged.
  Device main 20 to 19 and sound main 6 to 4. The registration check
  adds one duplicate-command decision.
- Ownership: no new full VM binary. Existing suites and test-only Compat
  interface hold the split cases. No new public ABI or production edits.
- Size: CMake, tests and verifier combined +617/-496 across 20 paths
  counting the partition move once. New launches add setup code.
- Dependencies: no inner component changes. The three programs no
  longer contain VM objects or Machine archives. Keep actual controller,
  speaker and CPU consumers where behavior requires them.
- Correspondence: every retained assertion has a receiver. Sound and
  executor workflows must be selected as integrations for targeted
  coverage. No broadening of private header access.
- Execution: parallel preparation with serial qualification. Reuse the
  existing graph and vary link jobs separately from host load. Full
  run-14025-22501 took 53.149 s through checks with 193 unit, 19
  integration and 20 checks, including desktop and native audio.
  Both fresh releases matched SHA-256
  51be0126b7637d720ebdd88ad50586918ad9a23f4ba7f2b0ea01b11401a6a3cd
  with unchanged INIs. The technical timing excludes Git.
