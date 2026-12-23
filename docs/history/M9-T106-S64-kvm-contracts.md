# M9 T106 S64 KVM contracts and platform ownership

Accepted and closed through P18 (e6645bad). The following plan predates the S65 insertion.

## M9 T106 S64 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S63, admitted S64 and approved parallel implementation of P2–P7 after P1. Owner approved P9 with Window root owning transition policy. |
| Objective | Implement the approved KVM proposal with Machine depending only on KVM types within that family. |
| Non-goals | No XP edits, external repository changes, guest media changes or unrelated redesign. |
| Reference Baseline | SoftPC 61ff3c96, NXVM f1e2666f5, NTVDM64 286cff4621. Compare working source only. |
| Candidate Proposal | Archived proposal below |
| Files And ABI Surface | Lib platform providers, KVM contracts and workers, Emulator publication and consumers, impacted outer callers, verification and documentation. |
| Applicable Rules | Execution, documentation, architecture, coding, UI and shared ownership. |
| Verification | Full cached Lib outward delivery, dual publication, unit and integration, standalone shared check, isolated performance experiments. |
| Expected Markers | Source and test counts, real peers, responsibility split, migration order, risks and controls. |
| Asset Needs | build/s64 and delivery run directories, 3 GiB, ten minutes per job, investigate after two minutes without progress. Preserve INIs and media. |
| Reporting Requirements | Eight review areas, alternatives, limitations and recommended next decisions. |
| Stop Conditions | No assumption of one active reader, no producer-dependent KVM, no unapproved implementation. |
| Exit Criteria | Complete P2–P18 with evidence and eight-area review for owner acceptance. |
| Original Owner Request | 好，验收通过，收口S63，准入T106 S64，采用多agent并行联合深度审计KVM Base、KVM Console、KVM Window，从第一性原理重新审视架构、职责划分及上下游接口契约，核实三仓实际消费者，严格按照八项质量规范，特别注意统一性、对称性及防御性编程。先给我完整的审计报告和整改建议，暂不实施。注意了：“真正值得优先解决的是 Machine 对 kvm-window 和 kvm-console 的直接依赖，这可能是进一步消除重复代码、内存和计算的架构突破口”。目前machine对 kvm-base, kvm-window, kvm-console的依赖，我认为，我们应该拆分，这样emulator/machine只需要依赖 kvm-types。我们可以有 kvm-types, kvm-base, kvm-window, kvm-console四个子组件，然后让emulator不要依赖于kvm的实现部分，wdyt 好 按你说的来 自行设定目标 多agent并行实施。P9 从任何其他状态，切换到 全屏且解冻，那么就自动捕获鼠标。冻结或非全屏不自动捕获。这个捕获逻辑应该在 kvm-window，不可以在kvm-window/win32里！好，批准S64追加P10至P18，依次实施。公共Lib仅限本次整改解冻，允许同步整改受影响的外层消费者。采用多agent并行预研，严格落实八项质量规范，平台层只提供操作系统基础能力，业务逻辑统一归属子组件root。Linux暂不新增实现或编译，不降低有效测试覆盖，自行设定目标持续执行到全部完成，老规矩大五件套。关键是还要有programmatic门禁 防止此类现象再次发生 |
| Similar-Issue Sweep | Include non-Emulator publishers, observers, raw commits, callback order, private helpers, lifecycle, redraw and frame release. |

## Archived plan

## KVM contracts and ownership

S64 P1 is an audit only. No implementation has been admitted.

## Scope and method

SoftPC 61ff3c96, NXVM f1e2666f5 and NTVDM64 286cff4621 working sources.
Three parallel inspections covered Machine and clients, KVM Base, and both
leaves. Coordinator checked declarations, build targets, call sites, transfer
and retirement code and peer byte equality. No build, runtime or performance
claim. Count all C/H recursively in the three named src/lib and test/lib
owners including both platform variants. Use S63 splitlines and source CC
(one per named definition plus if, for, while, case, ternary, logical AND
and OR after excluding comments and literals). This excludes separate
integration, fixture and Emulator owners, which are migration consumers.

| Owner | Files | Lines | Functions | CC | Peak |
| --- | ---: | ---: | ---: | ---: | --- |
| Base | 14 | 1287 | 53 | 276 | 21 hotkey_transition |
| Console | 7 | 443 | 21 | 98 | 14 console_receive_event |
| Window | 21 | 2622 | 115 | 794 | 30 win32_window_proc |
| Base tests | 9 | 1393 | 47 | 228 | 20 synthesis_lifetimes and main |
| Console tests | 6 | 987 | 41 | 171 | 33 check_character_banks |
| Window tests | 12 | 3280 | 169 | 805 | 51 check_surface_damage and check_raw_motion |

NXVM matches all 42 production and 27 test files byte for byte. NTVDM64
uses src/lib-nxvm/lib and test/lib-nxvm/lib. Its 35 production and 21 test
files for Base and Window match, with no KVM Console package. This does
not imply identical callers, build metadata or user behavior.

## Findings by production path

- Emulator machine/CMakeLists.txt:5 publicly links base, kvm-base,
  kvm-window, kvm-console and storage. machine_interface.h:4–6,75–103,
  139–156 exposes leaf storage, two exchange getters, status production
  and an observation copy. machine.c:77–130,652–665,842–914,1001–1004
  manages exchanges, retirement, validation, invalidation, sequence,
  generation and observers. The executor already has a real job scheduling
  safe capture. It never needs to draw or choose an interface.
- component_dependencies.cmake:3 and verify_corpus.cmake:42–54 permit
  both frame headers by name. The headers include exchange declarations,
  allocation, validation, release and commit. Changing PUBLIC to PRIVATE
  or forwarding through a header would leave implementation coupling.
- Product composition.c:144 injects UI's status source into Machine.
  ui/ui.c:299–354 makes a separate 80 by 25 graphical-mode status
  surface. session/session.c:188–204 reads sequence and graphics then
  passes both exchange pointers. control_state.c:112–157 allows Console
  activation before Window destruction. A desired target is not evidence
  that its predecessor has released its displayed or processing slot.
- SoftPC machine/driver.c:334–376 decodes guest text once, then saves and
  restores the second allocation around a structure copy, copies the
  cells, and populates both character banks. Both validations rescan the
  logical cells. For 80 by 25 the avoidable copy is 10000 bytes per text
  publication, plus a second 2000-cell walk. Four populated Console slots
  would contain 40000 bytes of repeated cells. Creation allocates metadata
  only. This is neither measured RSS nor a guaranteed saving after shared
  lifetime costs. Two 256-entry UTF-16 maps (1024 bytes) and two 8192-byte
  bitmap banks encode different information. Graphics has no second RGB
  buffer in Machine. Window high-byte validation is one extra visible image
  pass, not evidence that it can be dropped for untrusted producers.
- NXVM x86-nxvm/machine/frame.c:91–157 and app-mynes/machine/driver.c:581–638
  have the same text duplication. MyRaidenII driver.c:268–286 only needs
  graphics. RunOS machine/console.c:43,85 and scanout.c:148–187 use the
  latest frame and writer identity. session.c:225 registers post-publication
  observation. Preserve those capabilities on the producer side.
- NTVDM64 ntcon-exe/window_controller.c:207–243 owns exchange, typed
  commit, freeze, ACK and full-screen use independently. window_keyboard.c
  uses the matcher. window_input_queue.c:82 clears the borrowed pointer.
  Keep a supported Window-only publisher without requiring maps, Console
  or Emulator. Do not add a peer dependency.

## Recommended split

Keep four KVM owners in Lib. Introduce a header-only kvm-types INTERFACE
target. It depends on scalar values and the Base key vocabulary. Separate
neutral input facts, source identity and display values from native worker
events and options. Keep sequence, text geometry, stride, capacity, cursor,
palette, cells, pixel format and the optional font and character resources
as data contracts. No allocations, locks, matcher, lifecycle, exchange,
native handles or inline rendering helpers. Preserve dimensions and
0x00RRGGBB. A const outer structure alone does not make a writable cell
pointer immutable. Express the writer and published view explicitly.

Keep KVM Base responsible for common preparation, extent and shared payload
validation, exchange and retirement, mailbox, input and hotkey mechanics.
Keep worker controls, DIB, viewport and capture in Window. Console owns
native mapping, cursor approximation and logical console delivery. UI
owns host selection and the graphics-mode status policy. Machine and UI
remain peers. Session coordinates, Product wires lifetimes. Keep real UI
implementation dependencies private where possible. Removing all KVM
implementations from all of Emulator would require a separate host adapter
and a second interface across all UI operations. No benefit established.

Within the KVM family, Machine should depend only on kvm-types. Keep Base,
Types and Storage as independently justified. Replace direct access to
staging and exchange getters with one publication owner built by Product
for the lifetime of the machine, independent of view recreation. On the
executor, Machine requests capture for its run generation. Publication
invokes the driver fill on a borrowed writer, validates a complete result,
then updates the latest sequence and generation and notifies after unlocking.
No produced frame leaves the previous one intact. Stop/reset invalidates the
generation before reuse. Bind invalidation and capture together. Keep UI
policy immutable on that path, never invoke native drawing there. Bind the
reader end at composition, so Session coordinates readiness without carrying
exchange pointers. Preserve headless capture, explicit diagnostic observation
and stale-generation rejection. Do not make Machine call UI, lift native
resources into the contract or mirror every exchange method in a vtable.

### Options and acceptance

1. Types-only extraction reduces include surface but leaves runtime coupling
   and both text arrays. Use as a transition only.
2. Recommended first landing: separate the publisher as above, preserving
   both single-reader exchanges, the same admission checks and timing.
   Move neutral value contracts first. Verify real link closure before
   changing lifetime or storage. This may initially cost code.
3. Next evaluate one immutable text payload. Keep independent presentation
   roles. Prefer a single consumer handoff only with proven quiescence,
   replay of latest after detach, no held stale pointers, forced refresh and
   an independent status page. Otherwise measure a bounded shared payload
   with separate reader holds against the existing two allocations. Reject
   extra reference management if total cost grows without measured benefit.
   Never point two current single-consumer mailboxes at the same exchange,
   alias separately retired cells, or assume four slots suffice for two
   readers. Never require GUI activity to make guest execution progress.

## Eight review areas and disposition

1. Performance: instrument bytes copied, cells validated, allocations,
   high-water payload memory, frame latency and executor wait separately.
   Alternate uninstrumented runs for text scroll, banking, resolution changes,
   static graphics, full redraw, rapid switching and slow or absent readers.
   Console worker.c:77–105 reallocates on count changes. Test reuse by
   capacity but track actual geometry and bound retained memory. Preserve
   the previous-content invalidation even at equal cell counts.
2. Complexity: prioritize win32_window_proc (30), win32_window_management
   (28), kvm_win32_mouse_move (26), hotkey_transition (21) and keyboard
   character submission (19). Separate native message routing from policy
   only where decisions disappear or become independently testable. Keep
   consumed breaks, repeats, modifier replay and malformed-prefix recovery.
3. Boundaries: distinguish payload and implementation as above. The
   frame_exchange, mailbox and component manage different things: slot
   references, admitted work and worker lifetime. Keep independent control
   locks, reserved STOP, terminal wake and join. Base requires no empty
   platform files. Both Linux leaf starts explicitly return unsupported.
4. Simplicity: investigate removal of the borrowed event source and setter
   after typed consumer verification. Keep monotonic source_identity and
   retirement. Review duplicate private checks in component.c:60–82,130–134,
   mailbox.c:56–66, Console win32/component.c:28 and Window counterpart:725.
   Publish console worker_state after stop creation and before thread start.
   Keep public validation, identity exhaustion, fault and close admission,
   terminal wake, Window ready versus exit and post-resize reentrancy checks.
   A failed wake after acceptance is not permission to submit twice.
5. Dependencies: restrict Machine includes and actual transitive links,
   including white-box tests and dependencies of kvm-types itself. Remove
   unused user32 authorization for Base in verify_component_dependencies.cmake:112
   after a negative control. No new lower-to-upper dependency.
6. Source/test correspondence: preserve keyboard lifetime, source reuse,
   pairing failure, acknowledge order, broker display, rendering, mouse,
   fault injection, resize, capture, retirement and shutdown. Move testing
   of the published copy to its owner, retain restart_boot and snapshot
   observers. Split independent scenarios within the two peak-51 tests
   without multiplying fixtures. Test legal pure headers, forbidden leaf
   frame headers, indirect leakage, reverse links, direct exchange access
   and wrong-way links despite interface suffixes.
7. Execution: three parallel source reviews, single coordinator verification.
   No performance, build or runtime claims in this read-only phase. For
   implementation require three-peer source rechecks, eight-directory
   standalone build, full Lib-outward qualification, both CPU profiles,
   desktop and native audio. Retain diagnostics for failed candidates.
8. Regularity: place sinks before contexts in component_interface.h:20–23
   and check positional initializers. Make hotkey registration take the
   complete binding, avoiding writes to entries[count-1].on_release in
   x86-ibmpc/product/command.c:184 and NXVM app-runos/product/controls.c:129.
   Preserve product identifier policy and library chord uniqueness.
   Correct stale fixed-80-capacity language in kvm-base/README.md. Keep
   async ACK ordering, Window-specific controls and platform semantics.

## Approved implementation order

- P2 establish the type boundary, naming and dependency controls.
- P3 separate publication and stop exposing exchanges from Machine.
- P4 isolate shared text experiments, choose only after lifetime, failure
  and workload evidence. Preserve single-leaf use.
- P5 normalize input registration, identity and defensive checks.
- P6 review both leaf workers, controls, allocation and native hotspots.
- P7 complete tests, architecture and guide updates, three-peer migration
  notes, standalone verification and eight-area delivery review.

Limit S64 outward edits to integration required by KVM. S65 UI, S66 Machine,
S67 Session, S68 x86-ibmpc, S69 x86-debug and S70 App SoftPC retain their
separate reviews. No later task has been admitted.

## P2 — Separate KVM value contracts from frame operations

KVM Types is header-only. Frame storage layout and event vocabulary have no worker dependencies. The two original typed writer headers now live with their exchange in Base. Machine lost both leaf links. The first qualification exposed an obsolete verifier expectation and missing keyboard permission. Corrected both, retained leaf rejection and added a negative user32 link probe for Base.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 194, integration: 19 } passed. Stage seconds {'configure': 1.424, 'build': 1.834, 'rebuild': 1.866, 'publish': 1.203, 'tests': 29.255}. Published 9c4b66da SHA-256 dca6ba7fab84b2fba72f400ef2b7e7ebe07b4a2201dcc859e6a04ab02f77db01.

## P3 — Bind paired frame publication outside Machine

Product owns a paired publisher. The executor borrows capture and invalidation together. Both exchanges and their lock retire after UI and executor shutdown. Session passes no exchange, and the driver sees the same writers. No frame or pixel copy was added. Publisher tests now exercise the real fill, failure, held-slot, wrap and invalidation paths. Product owns the threaded combination. Scripted Machine and debug tests use only the output contract. Ninja machine_wait links emulator-machine, storage and base only. Initial verifier failures exposed three stale dependencies, now removed. In one full run the Win3.1 prompt received lcs instead of CLS. The same restart case passed alone in 24.34 seconds and in the complete rerun. Cause unconfirmed, no timing or acceptance changes.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 195, integration: 19 } passed. Stage seconds {'configure': 1.368, 'build': 2.141, 'rebuild': 1.886, 'publish': 1.246, 'tests': 28.501}. Published cd048736 SHA-256 a977f44e3824e4873bbea728b360d1e02eb10264a355ab5f07333f4521e099f0.

## P4 — Simplify text cell validation without sharing reader storage

A held Console frame changed from glyph 1 to 4 when independently recycled Window cells were aliased. The second take of a single exchange was rejected until finish and detach. A seven-payload pool saved 30,000 bytes in the simulated high-water case (112596 to 82596) but raised allocation count from six to nine. With validation held constant it changed paired delivery from 127.355 to 126.088 ms and absent Console from 134.106 to 134.163 ms. Retain both exchanges, independent validation and separate backing.

On the original 61ff3c96 source, six alternating i686 Release synthetic runs of 20,000 80x25 publications with real exchange, fill and validation gave medians 240.466 to 197.876 ms with both readers current and 248.559 to 190.575 ms with Console held for seven frames. These scripted interleavings exclude native drawing and full font writes. No guest throughput claim. OR compares two unsigned bytes with the same allowed bits, cutting two decisions. Permanent tests enumerate all 131072 field pairs against independent bounds with invalid padding.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 195, integration: 19 } passed. Stage seconds {'configure': 1.649, 'build': 17.754, 'rebuild': 2.019, 'publish': 1.477, 'tests': 28.409}. Published 784fd0af SHA-256 b71ff4101186f89e0007c7f343fa6101514675e25622eae969b380fa53c954a3.

## P5 — Register complete chords and copy only stable input identities

Single registration now copies release policy and uses the existing chord matcher. Identifier uniqueness stays with the product. Window and Console validate both callbacks on admission. Internal dispatch requires those live sinks, with closing, exhaustion, replay and failed-wake rules unchanged. Removed the component pointer and its setter. Contract tests verify the copied event is attributed without mutating its source and check positional sink/context pairs, duplicates and malformed identifiers.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 195, integration: 19 } passed. Stage seconds {'configure': 1.784, 'build': 10.038, 'rebuild': 2.134, 'publish': 1.412, 'tests': 28.449}. Published 83bb513d SHA-256 4b0c0f57fbc11f7211b230c16552b109aa6332664cdd31fe7b253a0f2a0d922d.

## P6 — Align worker lifetime and isolate capture scenarios

Private starts follow validated creation. Join follows successful thread creation including Window failed readiness. Preserve STOP, exit and terminal wake, capture, resize and reentrancy checks. Both leaf files lose eight lines combined. Motion and damage tests retain 13 motion samples and five rectangles with independent checks. Native message switches retain real cases.

Isolated i686 Release Console worker with a recording sink, 10000 frames each, compared exact count allocation to capacity reuse. Nine rounds at 80x25 gave median 70.851 vs 73.876 ms and alternating 25/50 rows 108.605 vs 104.425 ms. Pinned 22 rounds gave 68.369 vs 63.666 and 93.814 vs 93.765 ms respectively. Alternating won 11/22 despite 10000 to two allocations. No stable timing case for holding peak memory. Retain count allocation. Checked padded 132x60, unchanged geometry, allocation failure and retry, shrink and release.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 195, integration: 19 } passed. Stage seconds {'configure': 1.497, 'build': 7.082, 'rebuild': 2.002, 'publish': 1.271, 'tests': 27.962}. Published 956691cf SHA-256 f1e1e76164c046f2e6d70d173883a395ecbad0ac8a7d7be6747f9e693c768044.

## P7 — Verify standalone KVM boundaries and document migration

1. Performance. P4 reports measured text validation only. P6 rejected capacity retention. No new payload copy, worker or queue. One indirect capture dispatch per request replaces direct execution inside Machine. No whole-guest speedup claim.
2. Complexity. Using the P1 C/H definition, KVM production 1168 to 1180, Emulator 899 to 873. Overall production decisions plus named definitions fall by 14. Window production peak remains 30 for native dispatch. Window test peak falls from 51 to 38. Both previous 51-point cases now have separate cursor, damage, motion and delivery assertions.
3. Ownership. KVM Types has two headers, no compiled source. KVM Base owns preparation, validation and paired publication. Product owns publisher lifetime. UI privately links leaves. Machine and Session both directly reference only KVM Types within KVM. Session still depends on UI for host operations.
4. Size. KVM production 42 to 45 files and 4352 to 4528 lines. Emulator 3811 to 3673. App driver +2 and x86-ibmpc −1. Net production +39 lines, including the actual publication boundary. KVM tests 27 to 28 files, 5660 to 5921 lines, Emulator tests 4505 to 4398. Removed obsolete source handle, setter, private admission checks and out-of-band release mutation.
5. Inward dependencies. Matrix checks include Types header and link edges, worker-only headers, raw commits and forbidden Machine implementation links. KVM Types also rejects C sources and ordinary inline function bodies. Only UI and Product need the publisher definition in Emulator. No XP or templates changed.
6. Correspondence. Publication moves from the Machine scheduling fixture to its own Lib test, including held frames across invalidation. Machine injects capture failures and validates generation. Product exercises both together. Existing native teardown, hardware and guest checks retained.
7. Execution. Three parallel candidate owners, coordinator review, isolated synthetic experiments and separate qualification for each landing. Corrected stale test ownership and initialization failure cleanup before shipping. Run one standalone shared build at the final interface boundary.
8. Regularity. Both sinks precede their contexts. The same contract binds capture and invalidation. Console and Window start with established resources and join only admitted workers. Linux unsupported starts unchanged.

Peer handoff. Rechecked NXVM 7e36e7c60 and NTVDM64 dc037909f0 working files. The 42+27 and 35+21 C/H groups respectively still match the SoftPC P1 starting contents. Rebuild all consumers together. NXVM RunOS controls and MyNES/MyRaidenII composition must register complete bindings. RunOS console and scanout require a latest-frame observation supplied by their product binding instead of the removed Machine getter. Preserve its comparison and post-publication behavior. NTVDM64 can retain its single Window exchange, switch the header paths and remove the source clearing in ntcon-exe/window_input_queue.c. Check positional options in both ports. No peer implementation or runtime validation here.

The clean eight-directory copy compiled 264 Ninja steps. The first standalone run found two self-test diagnostics. Corrected a fixture argument and kept mutex diagnostics first. Reconfigured and verified all 127 tests (123 unit, four integration, desktop and native audio included) in 11.99 s. Compared with c9f36b19, matching all modified, added and deleted C/H paths without rename folding, production +416/−377, CC 1266 to 1252. Tests +678/−491, CC 2588 to 2588. S64 awaits acceptance.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 195, integration: 19 } passed. Stage seconds {'configure': 2.002, 'build': 4.021, 'rebuild': 2.281, 'publish': 1.438, 'tests': 29.554}. Published 63b49d60 SHA-256 fc116012f0efb40459dde12418a96b04434ad17b737bc04cea236ddc873253db.

## P8 — Publication evidence reconciliation

Verified each recorded SHA-256 against its committed executable and last candidate digest. The initial summary took the first matching log line, which could precede the mandatory timestamp rebuild. Both final published copies match 63b49d60. Documentation only.

## P9 — Capture on entry into unfrozen fullscreen

The Window root owns the transition predicate and the fullscreen overrides for adaptive sizing and retention on focus loss. Two existing flags form one private mode value. The worker compares before and after each successful FIFO control, then uses the native click operation before the next ACK. No additional saved state, polling, frame work, exported API or dependency on guest execution. Console resume and Ctrl+Alt+P converge on the existing unfreeze control in SoftPC and the inspected NXVM source. NXVM was read only and was not run.

The original capture fixture failed on ack.captured after thaw. The extended fixture passes for both scaling policies and both initial freeze states, including freeze release, thaw capture, cursor and clip, manual release with repeated controls, windowed thaw and failed fullscreen entry. Native refusal does not cause retries. Review against 67ea3422 found unchanged file boundaries, 20 Window C/header files (+17 lines, estimated aggregate complexity 736 to 741, peak 30), 12 test files (+10 lines, 772 to 774, peak 38). Private root policies keep the same division of labor for either platform. No Linux implementation added. Reused the existing contract fixture and one full Lib-outward run after the targeted negative and positive checks.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 195, integration: 19 } passed. Stage seconds {'configure': 1.702, 'build': 7.266, 'rebuild': 2.03, 'publish': 1.373, 'tests': 28.159}. SHA-256 b1ef192849d3c78eda036b8a047b25658192377cff5192dcdab9d5298ce2b15d.

## Platform ownership extension

P10 establishes a two-way gate. P11 reviews Types, Base and Storage.
P12 and P13 cover MIDI and PCM, P14 and P15 Broker and VM Console,
P16 and P17 Window control and presentation, P18 independent qualification.
Keep native resources, ABI conversion and required native ordering local.
Own decisions, portable state and protocols once per service. Test both
directions in the standalone Lib layout verifier as each provider moves.
Baseline 09eefa45 has 35 Win32 and 18 Linux C/H files (4320 and 753 lines).
Linux is scanned as source only. No new Linux capability is requested.

## P10 — Enforce platform ownership in the shared Lib verifier

The standalone layout scan reuses existing owner resolution and C tokens. It rejects native vocabulary in portable code, mixed OS aliases and native references to service-only protocol families. A previous positive fixture using a Win32 handle in Base common code is now negative. Both hosts have policy probes, with comment and string controls. No runtime code, new execution path, platform implementation or binary dependency. Reused the existing test to avoid extra verifier launches. The marker list is tightened with each provider. It cannot infer arbitrary semantic equivalence.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 195, integration: 19 } passed. Stage seconds {'configure': 2.059, 'build': 2.56, 'rebuild': 2.276, 'publish': 1.447, 'tests': 29.489}. SHA-256 4a3d8a3f560638e20bbab54fa117f0c52ea797723ba40d30977ecf0728502c52.

## P11 — Select portable Base digest outside the OS providers

Portable SHA-256 moved byte-for-byte. Windows keeps CNG. Provider files and signatures are checked for both hosts without compiling Linux. Corrected CMake grouping after the missing-provider probe initially received a signature error. Repeated full qualification after staging the rename for source inventory consistency. No C/H logic, runtime cost, API or dependency change. Types aliases, native Storage conversion, locks and seeks stay local with no duplicate scanning.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 195, integration: 19 } passed. Stage seconds {'configure': 1.886, 'build': 2.295, 'rebuild': 2.164, 'publish': 1.448, 'tests': 27.971}. SHA-256 80f8ba7c85557361b3b3bed5274a6c15bbcd843617228d0554571bb61699d566.

## P12 — Own MIDI ordering and output faults in the portable provider

MIDI short packing, SysEx admission, realtime bypass, capacity ordering, cancellation and first fault policy have one owner. WinMM retains prepared header lifetime and interrupted Reset EOX completion. The common prefix is embedded in one native allocation. No second queue, message traversal, exported change or Linux capability. Public MIDI calls and parsers are forbidden in both backends. Existing root and WinMM fixtures passed in isolation and in the full suite. The private contract increases source size but removes two copies of request validation.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 195, integration: 19 } passed. Stage seconds {'configure': 1.939, 'build': 7.075, 'rebuild': 2.214, 'publish': 1.417, 'tests': 29.196}. SHA-256 07257352f7cd50207a7f0032ed578d12b065fc34b9fb531283cccb1b89f3e96b.

## P13 — Apply shared PCM gain once per worker batch

Root snapshots two channel gains under the existing mutex when taking a batch. Native endpoint writes use the shared renderer directly, with no new buffer, per-frame allocation or extra copy. Removed the duplicate provider gain state, control call and redundant private channel validation. The common test checks zero rate, unsupported channels, actual stereo samples and wake/completion failures. The native test retains the endpoint byte-rate limit. A separate x86 comparison matched 10,616,832 values against a wide integer reference. A legacy probe needed a predeclared loop counter and the verifier needed to distinguish calls from the options type. Reran full after both corrections. No new native Linux support. The historical Win95 and Me startup instrumentation was not replayed.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 195, integration: 19 } passed. Stage seconds {'configure': 1.892, 'build': 2.163, 'rebuild': 2.164, 'publish': 1.592, 'tests': 27.789}. SHA-256 c8f6fdb4f6854043f211dbe541d8cc887de5feabee3cef767d3d407a09c674fc.

## P14 — Separate Broker line policy and logical input delivery

Broker owns line assembly and rejection, event selection, generation checks for both outputs and raw versus cooked rollback decisions. Native console code retains bounded UTF-16 decoding, input cancellation, handle lifetime and physical screen caches. The shared input translation unit avoids recompiling backend code into portable tests. No second reader or heap buffer. Both OS trees reject logical event production and rollback policy. Checked isolated reader failures and terminal shutdown as well as the complete suite. The added private event declarations trade source volume for one portable owner.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 195, integration: 19 } passed. Stage seconds {'configure': 1.999, 'build': 6.067, 'rebuild': 2.299, 'publish': 1.422, 'tests': 28.215}. SHA-256 298db2bedba0f7697319267933623ee2904a0b27a14cdf942e00645a344a49d6.

## P15 — Keep Console subscription and shutdown policy in the worker

Install the event sink before launching the worker so early retirement cannot be overwritten. Undo on creation failure. The callback no longer races the native handle assignment or depends on a fake test handle. Root owns stop signaling, failure disposition and disposal. Native join retains the required zero-time check after a failed wake. Base Task offers no equivalent bounded join. Removed a native state allocation and avoided a new abstraction. Kept keyboard lifetime and shutdown fault cases. Linux retains unsupported startup.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 195, integration: 19 } passed. Stage seconds {'configure': 1.812, 'build': 4.707, 'rebuild': 2.148, 'publish': 1.424, 'tests': 28.999}. SHA-256 5d0110dbcaf78bd90df7695ac0cd2cf53aa4b19050350c2e170ab94951b6f276.

## P16 — Move Window control and ACK ordering to the root worker

The selected backend embeds the owner-thread state. The shared worker consumes the FIFO, gates frozen input and requests capture after successful changes before the next ACK. No new dispatch table, wake, thread or public interface. Kept synchronous native placement and fault injection. Expanded the notifier guard to the root unit and added negative control and ACK probes. The atomic dependency gate caught the missing direct include, corrected before rerunning full. Isolated capture, input, keyboard lifetime and four terminal negatives passed.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 195, integration: 19 } passed. Stage seconds {'configure': 1.96, 'build': 4.949, 'rebuild': 2.253, 'publish': 1.517, 'tests': 28.957}. SHA-256 e13141a04e13baedc64428f6977dac3290db7962012ee876b754a5fbd9ea5c80.

## P17 — Own viewport input and frame transitions in the Window worker

Moved frame mailbox ownership, cursor deadlines, scale math, button and motion delivery, close requests, focus loss decisions and the latest viewport to the root. The native allocation begins with the context and its logic state. No side allocation, new thread, virtual dispatch or extra frame copy. Win32 retains synchronous geometry, raw messages, SRW locking, GDI and native mouse operations. Removed the private input adapter permission. The compiler caught a name collision with public asynchronous release. The immediate worker operation now has a distinct private name. Native backends reject logical events, frame consumption and cursor/viewport state. Retained white-box tests plus the full suite.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 195, integration: 19 } passed. Stage seconds {'configure': 1.806, 'build': 7.638, 'rebuild': 2.23, 'publish': 1.451, 'tests': 32.855}. SHA-256 bcdd14af8c573732378241257efed2f1e618110d8e28951b362e0bc2c526db02.

## P18 — Qualify platform ownership and all capture transitions

Compared with 09eefa45, Win32 C/H went from 4320 to 3884 lines, Linux from 753 to 622. Across Lib, production C/H changed +986/-778 and tests +254/-250. The five affected services below use the same source estimate (function base plus decisions, short-circuit operators and ternaries). Types and Storage are unchanged, Base has only the unchanged provider relocation in C/H.

| Service | C/H lines | Functions | Estimated CC sum | Peak |
| --- | --- | --- | --- | --- |
| MIDI | 397 → 429 | 28 → 35 | 135 → 128 | 20 |
| PCM | 1081 → 1074 | 51 → 50 | 294 → 279 | 19 |
| Broker | 1194 → 1257 | 55 → 62 | 303 → 309 | 17 |
| Console leaf | 358 → 352 | 16 → 18 | 67 → 70 | 14 → 13 |
| Window | 2451 → 2577 | 109 → 126 | 741 → 761 | 30 |

Eight-area review

1. Performance. Preserved native buffer writes, one worker per leaf and event waking. Removed one Console allocation. Qualification measures run time, not guest throughput. No new guest performance claim.
2. Complexity. The aggregate increases by seven including 32 more function bases. Counted decisions fall by 25. The native message procedure remains the largest function at 30.
3. Ownership. Added Broker input and a Window worker C/header pair. Kept native handles, screen caches, conversions and native transition ordering local.
4. Simplicity. Net +208 production lines is the cost of explicit private contracts and separated operations. No fallback paths, duplicated rendering buffers or new public functions.
5. Dependencies. No outward runtime edges or sibling repository imports. No changes to guest code, emulator policy or XP sources.
6. Tests. Preserved existing test inventory. Extended the root control fixture for all 16 ordered transitions. Native negatives exercise both OS source paths, continued lines, event ownership and the former MIDI and PCM expressions. A legal options type and inert strings pass.
7. Execution. Used isolated parallel candidates and serial release ownership. Verified an empty-tree copy of only the eight shared directories with 127/127 tests in 20.55 s. No Linux target configured. Existing Windows-hosted stub checks retained.
8. Symmetry. Identical owner rules run over both trees. OS-specific capabilities stay behind build selection. The gate inspects C tokens, not general semantic equivalence. Renamed or algebraically rewritten policy still requires review.

Lib outward, cached pair, both publications and INI checks passed. { checks: 20, unit: 195, integration: 19 } passed. Stage seconds {'configure': 1.937, 'build': 9.001, 'rebuild': 2.135, 'publish': 1.39, 'tests': 28.601}. SHA-256 cb70a40814015c248b5ceb54fef96746bbd78ebc1cbad119a3a102a4d0db36df.
