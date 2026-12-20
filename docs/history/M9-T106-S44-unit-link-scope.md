# M9 T106 S44 Machine-linked unit tests

## Closure

The owner requested closure after one more full delivery. P1 5c1a93fb, P2 ea1cd564, P3 aa75ed62, P4 d4697e1b and P5 48dab66e preceded P6 91d72164. All 232 tests passed. The successful delivery took 46.32 s for technical verification and 10.48 s for Git review, commit, push and remote verification, totaling 56.80 s. T106 remains open.

## Admitted packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted P1 and authorized parallel P2-P5 implementation in sequence. |
| Objective | Isolate three leaf links, separate seven suite responsibilities and three workflows, measure incremental effects. |
| Non-goals | No product changes, public component changes, lost assertions, profile changes or reduction in validation. |
| Reference Baseline | P1 5c1a93fb, S43 binaries from 799d3a35. |
| Candidate Proposal | [Unit link scope](#coverage-ledger) |
| Files And ABI Surface | Root assembly, private tests, matching registration and ownership checks, design, delivery evidence and release. No ABI change. |
| Applicable Rules | [Execution](../rules/EXECUTION.md), [documentation](../rules/DOCUMENT.md), [architecture](../rules/ARCHITECTURE.md), [coding](../rules/CODING.md). |
| Verification | Inspect actual edges, run affected cases and global full delivery including both CPU profiles. Verify releases and Git. |
| Expected Markers | Every P1 registration mapped to observations, distinct launches and matched incremental measurements. |
| Asset Needs | build/t106-s44, delivery runs and existing caches. Allow 4 GiB, 60 minutes, review after three minutes idle. Preserve INIs and guest media. |
| Reporting Requirements | Report dependency, coverage, complexity, scope and measured time per change. |
| Stop Conditions | Reject lost assertions, weakened production boundaries, input drift or an unverified release. |
| Exit Criteria | Reconcile all 51 rows and indirect consumers. Complete global qualification and submit for acceptance. |
| Original Owner Request | 好，批准S44追加P2至P5，按照你的建议依次实施。采用多agent并行执行，主会话负责复核、验证和合入，保持架构统一、代码极简、圈复杂度最低，不降低任何有效测试覆盖，实测增量构建效率变化，老规矩大五件套。 |
| Similar-Issue Sweep | Recheck the Machine archive consumers, selectors, wrappers, fixture and firmware ownership. |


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

## P6 repeat qualification

Repeated full delivery on 48dab66e without source changes. The first publication
left a retired binary in use and stopped before tests. After owner approval to
close the instance, publication recovery completed and the full run restarted.
The successful run took 46.32 s before Git. Both releases matched the candidate,
both INIs stayed unchanged and the product code section still matched P1.
All 193 units, 19 integrations and 20 checks passed with no skips.

CTest elapsed time fell from 33.02 to 29.42 s on the same 232 names. Summed
case time fell from 215.85 to 190.46 s, with 155 cases faster. The largest
change was cvid_templates at 3.46 s less. Cases overlap, so individual savings
cannot be added to explain wall time. One repeat does not establish a speedup.

### Case comparison

Elapsed seconds per case, P5 / P6. Combine the prefix and case name to identify each test.

| Prefix | Cases |
| --- | --- |
| `app-softpc/compat/` | `audio_failure_smoke` 0.07/0.07, `audio_first_delivery_smoke` 0.15/0.10, `audio_first_tone_smoke` 0.37/0.18, `gfi_image_failure_smoke` 0.21/0.08 |
| `app-softpc/compat/` | `hdd_media_failure_smoke` 0.07/0.08, `media_snapshot_smoke` 0.27/0.64, `mirror_types_smoke` 0.06/0.26, `parallel_failure_smoke` 0.26/0.12 |
| `app-softpc/compat/` | `quick_time_smoke` 0.28/0.37, `sb_midi_smoke` 0.09/0.07, `sb_pcm_smoke` 0.09/0.10 |
| `app-softpc/compat/ccpu/` | `host_environment_smoke` 0.10/0.07 |
| `app-softpc/machine/` | `bit_index_spc386` 1.94/1.52, `bit_index_spc486` 1.97/1.50, `bop_smoke` 0.17/0.13, `checkpoint_smoke` 1.34/1.31 |
| `app-softpc/machine/` | `cpu_profile_spc386` 5.07/4.18, `cpu_profile_spc486` 4.69/4.50, `debug_watch_smoke` 0.06/0.05, `debug_watch_spc386` 0.45/0.06 |
| `app-softpc/machine/` | `device_contract_cmos` 0.24/0.24, `device_contract_descriptor` 0.27/0.21, `device_contract_disk` 0.25/0.25, `device_contract_dma` 0.15/0.13 |
| `app-softpc/machine/` | `device_contract_eoi` 0.18/0.17, `device_contract_irq` 0.14/0.11, `device_contract_memory` 0.10/0.12, `device_contract_rom` 0.12/0.11 |
| `app-softpc/machine/` | `device_contract_sb_archive` 0.21/0.16, `device_contract_sb_commands` 0.20/0.21, `device_contract_sb_dma` 0.10/0.11, `dual_media_smoke` 0.25/0.09 |
| `app-softpc/machine/` | `event_queue_smoke` 0.07/0.07, `fdc_smoke` 0.52/0.68, `irq_smoke` 0.13/0.12, `irq_spc386` 0.08/0.09 |
| `app-softpc/machine/` | `keyboard_smoke` 0.19/0.08, `keyboard_spc386` 0.10/0.09, `lifecycle_smoke` 0.18/0.06, `machine_smoke` 0.68/0.59 |
| `app-softpc/machine/` | `machine_spc386` 0.69/0.53, `mouse_smoke` 0.17/0.10, `pit_smoke` 0.18/0.16, `pit_spc386` 0.21/0.16 |
| `app-softpc/machine/` | `platform_failure_smoke` 0.31/0.23, `platform_failure_smoke_spc386` 0.38/0.32, `printer_smoke` 0.16/0.14, `serial_smoke` 0.13/0.17 |
| `app-softpc/machine/` | `snapshot_boundary_smoke` 0.11/0.09, `sound_smoke` 0.15/0.14, `text_console_compat_smoke` 0.34/0.14, `tss_debug_spc386` 0.83/0.38 |
| `app-softpc/machine/` | `tss_debug_spc486` 0.55/0.37, `vga_frame_smoke` 9.29/8.19, `vga_frame_spc386` 8.80/8.33, `x87_page_spc386` 0.58/0.48 |
| `app-softpc/machine/` | `x87_page_spc486` 0.58/0.52, `x87_span_spc386` 0.39/0.10, `x87_span_spc486` 0.37/0.11 |
| `app-softpc/product/` | `config_smoke` 0.06/0.11, `extensions_smoke` 0.07/0.06 |
| `app-softpc/softpc.new/base/ccpu386/` | `bios_access_smoke` 0.64/0.27, `bios_access_spc386` 0.51/0.49 |
| `app-softpc/softpc.new/base/cvidc/` | `chain2_rule_smoke` 0.36/0.24, `gdp_state_smoke` 0.08/0.09 |
| `app-softpc/softpc.new/base/system/` | `queue_archive_smoke` 0.20/0.09 |
| `app-softpc/softpc.new/host/inc/` | `x87_layout_smoke` 0.06/0.12 |
| `app-softpc/softpc.new/host/src/` | `keycode_smoke` 0.16/0.13, `sb_fm_smoke` 2.59/2.14, `sb_midi_smoke` 0.07/0.07, `sb_mixer_smoke` 0.12/0.06 |
| `app-softpc/softpc.new/host/src/` | `sound_state_smoke` 0.09/0.25 |
| `checks/build_cleanup/` | `selftest` 4.88/4.00 |
| `checks/` | `build_ownership_negative` 0.30/0.30, `cvid_local_storage` 0.71/0.74, `cvid_templates` 22.35/18.89, `documentation_governance` 0.34/0.72 |
| `checks/` | `documentation_links` 2.77/2.24, `inward_component_boundaries` 1.07/0.94, `kvm_naming` 0.95/0.91, `lib_types_base_convergence` 0.79/0.54 |
| `checks/` | `lib_types_base_convergence_negative` 0.27/0.19, `mirror_projection` 0.35/0.26, `qualification` 6.05/4.83, `standalone_source_boundary` 3.65/2.99 |
| `checks/` | `test_registration` 1.08/0.65, `win32_presentation_manifest` 0.70/0.57, `x86_boundary_negative` 1.98/1.92, `xp_mirror` 0.71/0.61 |
| `checks/documentation_governance/` | `selftest` 3.77/2.43 |
| `checks/inward_component_boundaries/` | `selftest` 0.33/0.31 |
| `checks/xp_mirror/` | `selftest` 0.59/0.69 |
| Root | `emulator.corpus` 1.22/0.54, `emulator.manifest` 0.74/0.74, `emulator.test-boundaries` 0.87/0.40, `emulator.test-manifest` 0.67/0.90 |
| Root | `emulator.test-types-boundary` 1.22/0.68, `emulator.verifier-negative` 2.10/2.64, `lib.component-control-ownership` 0.97/0.68, `lib.component-dag` 0.62/0.61 |
| Root | `lib.component-dag-forbidden-include` 1.08/0.75, `lib.component-dag-relative-include` 1.22/0.70, `lib.component-dag-unknown-include` 0.78/0.32, `lib.kvm-naming` 0.71/0.40 |
| Root | `lib.kvm-naming-forbidden` 1.07/0.64, `lib.linux-build-contract` 0.22/0.19, `lib.manifest` 0.79/0.80, `lib.test-boundaries` 0.89/0.63 |
| Root | `lib.test-boundaries-selftest` 1.43/1.30, `lib.test-manifest` 0.76/0.60, `lib.test-registration` 1.89/2.14, `lib.test-types-boundary` 1.05/0.74 |
| Root | `lib.test-types-boundary-selftest` 1.72/1.32, `lib.types-layout` 1.70/1.46, `lib.types-layout-selftest` 7.44/7.71, `x86-debug.corpus` 1.05/0.94 |
| Root | `x86-debug.corpus-negative` 3.04/2.36, `x86-debug.manifest` 0.97/0.57, `x86-debug.test-boundaries` 1.00/0.73, `x86-debug.test-manifest` 0.48/0.39 |
| Root | `x86-debug.test-types-boundary` 0.90/0.91, `x86-ibmpc.corpus` 0.56/0.79, `x86-ibmpc.corpus-negative` 1.27/0.97, `x86-ibmpc.manifest` 0.51/0.51 |
| Root | `x86-ibmpc.test-boundaries` 0.45/0.68, `x86-ibmpc.test-manifest` 0.54/0.50, `x86-ibmpc.test-types-boundary` 0.63/0.63 |
| `emulator.machine/` | `input_queue_capacity` 0.11/0.08, `input_queue_mouse_fifo` 0.11/0.10, `input_queue_ownership` 0.06/0.05, `machine` 0.15/0.14 |
| `emulator.machine/` | `machine_wait` 0.18/0.14 |
| `emulator.product/` | `composition` 0.11/0.06, `monitor` 0.11/0.15 |
| `emulator.session/` | `control_reconciler` 0.10/0.10, `control_state_matrix` 0.13/0.12, `physical_key_identity` 0.13/0.06, `presentation_plan` 0.13/0.18 |
| `emulator.session/` | `reconciler` 0.09/0.08, `session_frame` 0.12/0.06, `session_monitor` 0.09/0.11, `session_queue_failure` 0.06/0.10 |
| `emulator.session/` | `sync` 0.15/0.19 |
| `emulator.ui/` | `composition` 0.16/0.12 |
| `integration/app-softpc/` | `audio_lifecycle_smoke` 1.30/0.48, `command_provider_smoke` 1.44/0.75, `package_smoke` 4.10/4.08, `partition_image_smoke` 0.11/0.09 |
| `integration/app-softpc/` | `presentation_shutdown_smoke` 0.42/0.31, `runtime_input_continuation_smoke` 0.85/0.78, `runtime_restart_boot_smoke` 25.23/24.54, `runtime_smoke` 1.03/1.05 |
| `integration/app-softpc/` | `sb_archive_cross_process` 0.72/0.68, `sb_executor_smoke` 0.17/0.14, `sb_midi_native_smoke` 1.26/0.88, `snapshot_cross_process` 2.35/2.26 |
| `integration/app-softpc/` | `snapshot_transaction_smoke` 0.81/0.83, `sound_delivery_smoke` 0.75/0.76 |
| `integration/app-softpc/package_smoke/` | `compact_console` 4.09/3.99 |
| `lib.audio/midi/linux/` | `output` 0.12/0.11 |
| `lib.audio/midi/` | `midi_output` 0.13/0.13 |
| `lib.audio/midi/win32/` | `output` 0.15/0.15 |
| `lib.audio/pcm/linux/` | `stream` 0.07/0.62 |
| `lib.audio/pcm/` | `stream` 0.44/0.46 |
| `lib.audio/pcm/win32/` | `stream` 0.51/0.07 |
| `lib.base/` | `base_text` 0.11/0.12, `clock` 0.06/0.07, `process_directory` 0.15/0.10, `sha256` 0.06/0.07 |
| `lib.base/linux/` | `clock_failure` 0.12/0.10, `keyboard_decode` 0.11/0.12, `sync` 0.47/0.05 |
| `lib.base/win32/` | `clock_failure` 0.10/0.14, `keyboard_decode` 0.08/0.05, `keyboard_layout` 0.15/0.10, `sync` 0.12/0.05 |
| `lib.console-broker/` | `broker_failure_output` 0.16/0.13, `console_broker` 0.13/0.18 |
| `lib.console-broker/linux/` | `console` 0.07/0.06 |
| `lib.console-broker/win32/` | `broker_blocking_gate` 0.14/0.10, `console` 0.15/0.24, `console_broker_cancel` 0.66/0.33, `console_broker_reader_failure` 0.11/0.08 |
| `lib.console/` | `console_blocking_gate` 0.11/0.11, `lib_console` 0.10/0.09, `lib_console_event_gate` 0.17/0.14 |
| `lib.integration/` | `console_broker_display` 1.33/1.40, `kvm_window_modal` 0.65/0.73, `kvm_window_retirement` 5.63/5.47, `native_midi_output` 0.99/0.89 |
| `lib.kvm-base/` | `frame_exchange` 0.25/0.13, `hotkey_policy` 0.09/0.63, `input_delivery` 0.09/0.08, `kvm_component_contract` 0.09/0.15 |
| `lib.kvm-base/` | `kvm_frame_lock` 0.17/0.08, `kvm_keyboard_lifetime` 0.09/0.06, `kvm_mailbox_selection` 0.59/0.06, `text_cursor` 0.13/0.16 |
| `lib.kvm-console/` | `console_failure_output` 0.08/0.06, `text_frame_contract` 0.17/0.14 |
| `lib.kvm-console/linux/` | `component` 0.14/0.14 |
| `lib.kvm-console/win32/` | `console_keyboard_lifetime` 0.10/0.22, `kvm_console_retirement_barrier` 0.09/0.10, `kvm_shutdown_failure` 0.74/0.99 |
| `lib.kvm-window/` | `geometry` 0.08/0.58, `kvm_frame_copy` 0.08/0.13, `kvm_frame_damage_mouse` 1.74/1.42, `kvm_leaf_control_capacity` 0.10/0.08 |
| `lib.kvm-window/` | `window_failure_output` 0.10/0.08 |
| `lib.kvm-window/linux/` | `component` 0.15/0.11 |
| `lib.kvm-window/win32/` | `kvm_input_admission` 0.09/0.13, `kvm_window_capture_contract` 0.54/0.67, `modifier_state` 0.10/0.60, `window_keyboard_lifetime` 0.08/0.10 |
| `lib.storage/linux/` | `file` 0.10/0.11 |
| `lib.storage/` | `storage_failure_output` 0.08/0.20, `storage_file_writer_binary` 0.23/0.11, `storage_position` 0.13/0.16, `storage_read` 0.08/0.26 |
| `lib.storage/` | `storage_utf8` 0.11/0.12 |
| `lib.storage/win32/` | `file` 0.49/0.12 |
| `lib.types/` | `types_contract` 0.09/0.08 |
| `x86-debug.product/` | `linear` 0.19/0.17, `machine` 0.14/0.17, `output` 0.08/0.06 |
| `x86-debug.xasm32/` | `xasm32` 0.17/0.13, `xasm32_bounds` 0.14/0.08, `xasm32_contract` 0.15/0.08 |
| `x86-ibmpc.product/` | `command` 0.15/0.09, `debug_result` 0.12/0.11, `entry` 0.08/0.05, `keyboard` 0.17/0.08 |
