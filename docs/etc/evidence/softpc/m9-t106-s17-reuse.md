# T106 S17 repeated work audit

## Population and method

Baseline ff68642e. Git tree order from
`git ls-tree -r --name-only ff68642e -- src test` gives 978 distinct paths.
SHA-256 of the LF-terminated path list is
`becb22adc547fc6833e68ec26bdcc9a3ba5ded8cf137c695f5138bbb14f5cdaf`.
Three parallel reviews covered shared Lib and Emulator (268), mirror
base and templates (476), Compat, mirror host, ROMs and their tests
(120). The coordinator covered the other 114, reconciled callers,
ran the probes and merged findings by resource owner. Reviewed by
directory and consumer group, with individual investigation for hotspots.
This does not assert instruction-level optimality or dynamic coverage
of every file.

A identifies measured candidates for separate review, U requires more
evidence. The exact paths below own or consume each finding. Assign
every remaining path J by the directory groups below. J means retain
for the stated use in this audit. One file can have additional
observations but is counted only once. No changes to frozen packages,
product code, tests, archive format or user assets.

| ID | Subject | Paths |
| --- | --- | --- |
| A1 | Visible pixel validation | `src/lib/kvm-window/frame_interface.h` |
| A2 | Complete overlay page replacement | `src/lib/storage/medium.c` and `src/app-softpc/compat/media_snapshot.c` |
| A3 | PCM FIFO spans | `src/lib/audio/pcm/stream.c` |
| A4 | Static graphics console notice | `src/emulator/machine/machine.c` and `src/emulator/ui/ui.c` |
| U1 | Complete frame conversion and text preflight | `src/app-softpc/machine/driver.c` |
| U2 | Font banks and invalidation | `src/app-softpc/compat/video.c` and `src/app-softpc/compat/dib_surface.c` |
| U3 | Backpressure | `src/app-softpc/compat/audio.c` |
| U4 | Terminal mapping | `src/lib/kvm-console/worker.c` |
| U5 | Physical blocks | `src/app-softpc/softpc.new/base/ccpu386/ccpusas4.c` |
| U6 | TLB index | `src/app-softpc/softpc.new/base/ccpu386/c_tlb.c` |
| U7 | Overlapping debugger access | `src/x86-debug/product/command.c` |

### Coverage reconciliation

| Group | J | A | U | Basis for retaining the other paths |
| --- | ---: | ---: | ---: | --- |
| src/app-softpc root and product | 10 | 0 | 0 | SB resource values, startup options, INI, firmware and monitor adapters. One bounded file read, terminator and in-place line parsing. Path copies outlive the input. Save opens lazily. |
| machine | 14 | 0 | 1 | Executor checkpoint and owned staging separate validation from destructive reset. Input translates per event. Debug preflights before bus mutation. Stopped floppy existence and later mounting can observe different files. Cold POST builds device bindings before restore. |
| compat | 46 | 1 | 3 | Archive staging and exclusive reopen protect identity. CPU and device bindings retain distinct lifetimes. Host callbacks, port queues, EOI, PCM/MIDI progress, pointer background and presentation surfaces have independent receivers. |
| softpc.new/base | 400 | 0 | 2 | BIOS 9, CPU 262, comms 4, C-VID 14, disks 7, inc 71, keyboard/mouse 4, support 2, system 11 and video 18 before exceptions. Includes define contracts. BIOS staging protects failed reads. Sector, PIO, DMA, keyboard and port progress survive guest calls. Dirty resets follow consumption. See queue control below. |
| softpc.new host and roms | 40 | 0 | 0 | 24 binding headers, 12 host sources and four fixed ROM inputs. Device progress, MIDI volume observation, palette interpretation and scaled paint output serve different boundaries. |
| src/mvdm-templates | 74 | 0 | 0 | 37 original comparison files, 34 adapted rule inputs and three fragments. All 1062 malloc spellings in rule inputs are behind constant false size tests. Nested LocalStorage frames remain necessary. |
| src/lib | 126 | 3 | 1 | Types vocabulary and platform calls, Base timing, hash, input and sync, file and stream ownership, console/broker binding, KVM exchange lifetime, terminal and window rendering. CMake and manifests select or verify those providers. |
| src/emulator | 26 | 2 | 0 | Executor mailbox, request ordering, published generations, session and UI ownership, monitor and composition. Worker publication and UI consumption are distinct. |
| src/x86-debug | 14 | 0 | 1 | Protocol bounds, assembler mutable statement and private output protect caller capacity and failure behavior. Decoder and formatter have different consumers. |
| src/x86-ibmpc | 13 | 0 | 0 | Hotkey registration checks uniqueness on construction. Later lookup dispatches live events. Entry, provider and keyboard own separate scope. |
| test/app-softpc | 54 | 0 | 0 | Six root fixtures, Compat 15, machine 16, product 2 and mirror 15. Different CPU, state, mode and failure variants provide controls. |
| test/lib and test/emulator | 110 | 0 | 0 | 87 and 23 paths. Owner tests, platform leaves, fixtures, negative checks and registration provide independent reference and lifecycle observations. |
| test/x86-debug and test/x86-ibmpc | 16 | 0 | 0 | Nine and seven paths. Protocol bounds, search, keyboard, entry and negative corpus checks. |
| test root and integration | 21 | 0 | 0 | Eight test authorities and 13 fixture, package, restart, media, audio, input, shutdown and cross-process paths. Independent process and user-facing checks exercise different endpoints. |
| Total | 964 | 6 | 8 | 777 source-tree and 201 test-tree paths. |

The file-by-file assignment digest is
`21f0f5baac24d588f5a2b8851d50b66d35bf49cbecfad67cbc3a12c8653888c9`
for SHA-256 of each disposition letter, space, Git path and LF in
inventory order. The explicit sets were checked for unique membership
and the remainder reconciled by directory.

## Measurements and priorities

Disposable x86 Release probes used the cached GCC compilation commands,
Ninja link inputs and QPC. In-memory controls or fixture substitutions
are identified below. Timings are elapsed on this host, without cache
flushes. They cannot be summed across experiments or interpreted as
whole-VM speedups. No acceptance depends on another repository.

### A1 and U1 — graphics and text frames

Machine driver lines 287–312 consume the dirty rectangle as a boolean.
Emulator validates the resulting complete RGB frame at machine.c:99.
The window derives its own damage against the last displayed frame.
Its consumer can skip publications and exchange writers rotate.
Patching only the current rectangle into an arbitrary slot can resurrect
old pixels. No second graphics validation on the normal display path
was found. Diagnostic frame copying validates separately.

Actual overlay loads followed by five seconds running, three fresh
processes per archive in alternating order. The snapshot transaction
fixture used its audio substitutes and no native presentation. In a
disposable copy of the driver we timed conversion, then compared
consecutive resolved pixels outside that timer. Counts include initial
publication through stop. All six loads paused, resumed and stopped.
File sizes and mtimes of input files stayed fixed.

| Input | Frames | Partial rectangles | Under 10% area | Conversion ms per run |
| --- | --- | --- | --- | --- |
| ME | 20,20,17 | 13,12,9 | 11,11,8 | 6.238,5.213,4.801 |
| 95 | 12,12,12 | 6,6,6 | 6,6,6 | 4.230,5.328,3.151 |

All 93 graphics frames were 640×480. No identical adjacent pair in
87 comparisons. The 52 partial rectangles show work outside reported
damage, not proof that a writer already owns valid outside pixels.
With a synthetic indexed DIB and actual conversion loop, median cost
over three batches of 200 frames was 188 / 172 µs at 640×480 for one
pixel / full damage and 483 / 477 µs at 1024×768. Clean calls were
below 0.05 µs. Before changing U1, replay moving windows, palette-only
updates, frame drops, held readers and geometry changes with pixel
comparison against complete output. Use vga_frame_smoke and
kvm_frame_damage_mouse_smoke. Do not add a shadow frame on this evidence.

A1 is the best bounded follow-up for busy graphics. The existing
validator branches on every visible pixel's high byte. In scratch,
OR reduction per frame preserves the complete check and still skips
stride padding. Six alternating batches of 400 valid frames per
variant, padded by three pixels, microseconds per validation:

| Size | Current | Reduction |
| --- | --- | --- |
| 640×480 | 287,192,203,210,229,212 | 162,159,162,160,156,166 |
| 1024×768 | 644,567,634,558,667,581 | 425,433,424,413,415,406 |

Medians 211→161 and 608→419 µs. Both rejected corrupt first,
middle and last visible pixels and accepted nonzero padding.
The reduction scans the rest on early invalid input. Require existing
extent, overflow and null checks, kvm_frame_copy_smoke, both shared
platforms and an actual busy guest comparison before adoption.
At the ME sample cadence the potential gain is small.

Rejected a second pass doing row memcmp before the window pixel loop.
Four alternating batches of 80 padded frames at 1024×768 gave median
1142→1109 µs for one moving value, 1050→2027 for a change at the end
of every row and 2218→2375 for full updates including test mutations.
Pixels and final damage matched, but changed rows were read twice.

U1 also includes driver.c:372 checking the decoded text before it is
copied into the console frame. Emulator checks the same window again.
One 80×25 check cost 3.14–3.93 µs. Direct driver callers expect
UNSUPPORTED at glyph height 33 in vga_frame_smoke:1118. Determine
whether that precondition alone can replace a cell scan while keeping
all driver errors and validation of separately owned console cells.

### A2 — Storage materialization

The archive decoder at media_snapshot.c:167–170 requires an aligned
complete logical page. Restore writes it through medium.c:279–290,
which reads the old backing page at line 217 on first allocation.
The Storage fill control saw one seven-byte read even for a complete
seven-byte tail. Updating one byte in each of 129 full pages required
129 reads and preserved adjacent data. Replacing the entire pages
also produced 129 reads. The write and fill APIs share this path.

Real archives decoded using the transaction fixture. The first probe
link description assumed a standalone media object. Corrected it to
use the existing static library and the instrumented provider. Verified
the base, then applied archived pages to three fresh overlays per
input and compared every page to its recorded bytes. QPC around the
underlying exact read excludes seek and includes timing overhead.

| Input | Excess reads / bytes per pass | Reads ms | Entire apply ms |
| --- | --- | --- | --- |
| ME | 73 / 299008 | 0.493,0.316,0.258 | 0.884,0.452,0.481 |
| 95 | 129 / 528384 | 0.715,0.556,0.567 | 1.366,0.811,0.866 |

Base verification alone took 1693 and 856 ms once each. Keep the
S16 verified handoff and exclusive reopen check. The remaining waste
is small. Let Storage skip prefill only when a new page's valid extent
is fully supplied. Never expose uninitialized bytes. Use storage_read_smoke
and media_snapshot_smoke for write, fill, short tail, partial edges
around full interior pages, dirty reuse, allocation failure and read
failure. Confirm that a full overwrite need not propagate an unused
backing read error. Compat is a consumer, with no new API needed.

The snapshot sizing pass also looked suspicious. Its callback adds
lengths without copying pointed-to bytes. Replaying the three writers
into a counting sink for three batches of 100 took 3.52/3.41/3.33 µs
per ME image and 4.02/3.91/3.88 µs per 95 image. Each had only one
span of at least 1 MiB among 979 or 1147 callbacks. Keep the single
layout and discard the idea of caching sizes. Staging the decoded
image protects the running machine until validation succeeds.

### A3 — PCM ring

stream.c:63–67 and 266–270 copy frame by frame under the stream lock.
A full 1024-frame batch crossing both interfaces can make 2048 copy
calls. Keep the FIFO and private worker batch for cancellation, epoch
ownership and partial acceptance. Two contiguous spans per direction
suffice, including wrap. Isolated read-side comparison with the actual
copy_head loop, alternating order for six runs of 4096000 frames, yielded
these medians in microseconds per batch.

| 1024 frames | Mono | Stereo |
| --- | --- | --- |
| Contiguous | 6.835→0.055 | 4.362→0.066 |
| Wrapped | 5.755→0.075 | 4.533→0.098 |

Both outputs and tail sentinels matched an independent oracle across
4096 heads, eleven power-of-two sizes and two channel counts (90112
cases). At 48 kHz the mono read saving is about 0.32 ms per second.
This is a small local opportunity. No enqueue, scheduling or native
latency claim. Extend audio/pcm/stream_smoke with odd counts, both
directions, wrap, partial acceptance, reset and backpressure. Keep
one owner for span arithmetic if the change is worthwhile.

### A4 — console notice

x86-ibmpc entry.c:59 binds the graphics notice. Product composition
installs its producer. Emulator machine.c:101–114 produces, validates
and publishes 2000 cells and 512 glyph mappings on each graphics
publication. ui.c:320–331 already suppresses repeat delivery.
The status builder plus validation took 5.33/4.69/5.39 µs per call
in three 10000-call batches with a fixed short notice. Low priority.
The real guest probe used a machine fixture without this UI callback.
Only consider reuse where the source is known stable. Preserve generic
callback semantics, latest-frame replay, hidden/reopened consoles,
text transitions, changes of source/context and run generation.
Use machine_wait_smoke and UI composition_smoke with producer counts.
Avoid an extra flag or cache just for this gain.

## Other open questions

- U2. Dirty text gathers two 8192-byte font banks even if their
  indices coincide. At height 16 the second bank repeats 4096 strided
  reads. Measure equal-bank frequency and compare a bank copy while
  preserving padding and invalid heights. An identical palette after
  rebinding can require full damage. vga_frame_smoke:282,315–317,
  1017–1038 and 3039–3063 cover palette and font transitions. Trace
  cursor and pointer changes before suppressing invalidation.
- U3. audio.c:93–140 can calculate samples again after partial enqueue.
  The audio_failure_smoke 60-of-512 control leaves 452 samples outside
  accepted progress. Measure actual occurrence and changing tone/phase
  across waits before retaining any suffix.
- U4. Console worker.c:67,86–116 can revisit 2000 cells on redraw.
  Prove prior mapping validity through retirement, missed frames,
  palette, underline and cursor-only changes. Instrument
  text_frame_contract_smoke and console_broker_display_smoke first.
- U5. GFI through at_dma.c:878/896 and Compat physical access reach
  ccpusas4.c:630/688. One forward 512-byte sector performs 512 byte
  dispatches. A device-contract fixture reset with scratch media
  measured median write/read 0.640/0.702 µs in-page, 0.633/0.681 µs
  across a page and 84.35/91.78 µs for 64 KiB. Three batches each
  transferred 4 MiB per direction, with final bytes checked. No new
  mirror diff justified without guest frequency and both CPU profiles.
  Keep A20, ROM, video, overlap and direction handling. Physical blocks
  must not use linear translation. Test device_contract_smoke and VGA.
- U6. c_tlb.c:135,148 moves a 1 MiB index at snapshot boundaries.
  Test-register writes can leave entries without corresponding index
  mappings. Do not infer lookup state from valid bits alone. Require
  measured capture/restore impact and checkpoint_smoke and cpu_profile_smoke
  round trips before changing representation.
- U7. XS in command.c:2160 reads overlapping pattern windows. In the
  linear_smoke fake executor a 64 KiB nonmatching search took 65536
  requests for one byte versus 65529 requests and 524232 bytes for
  eight. Median 5.87 vs 6.26 ms. XM must preserve overlap direction
  and disassembly must respect instruction boundaries. No claim about
  production executor timings. Prove ordinary RAM stability, page-end
  behavior, video read side effects and first-error semantics before
  considering reuse. Retain overlapping-match and address-wrap tests.

The event queue is J for these samples. quick_ev.c:1000–1019 can
walk n(n−1)/2 links when encoding hash order. Both archives decode
one quick and two tick entries from the first nine device words, one
extra link total. Object identity matters on handle wrap. Keep the
existing ordering and queue_archive_smoke. Revisit only with evidence
of large live queues.

## Decision

Prioritize a busy-graphics validation comparison, then complete-page
writes and PCM spans. Defer static notice work behind proof of source
invalidation. No measured opportunity here warrants a second rendering
path, a new snapshot format or a persistent cache. No production,
shared package, test, binary or external repository changes. This is
an audit with isolated controls, not a fresh product qualification.
