# M9 T106 S65 Independent KVM front end

Accepted and closed through P89 (b1e72c7b). The retained brief predates the S66–S68 insertion.

## M9 T106 S65 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner approved P83–P89 at feb62a2c, isolated candidate before production. Owner approved P78–P82 at b6a183ee as one shared contract delivery, with read-only peers. Owner reopened S65 for P77 at ada421cf in place of a separate S. P69–P76 authorized at 4da0197b with isolated qualification before adoption. P66–P68 approved on eb237ba1. Owner approved P60–P65 on a5039099 for Lib/KVM and test gates. Owner accepted S64 and inserted S65. Owner approved P2–P9 in order, parallel research, coordinator review and full delivery. P10–P15 approved on 30ee8675 with limited shared unfreeze. Owner approved P16–P21 on 2f80747b for this shared boundary change only. P22–P28 approved on a70bb67c with shared changes limited to redundant defenses. P29–P35 approved on f57fa8ca including earlier P34 research and evidence before P32 changes. P36–P42 approved on ee6b49ee with parallel research and coordinator review. Owner approved P43–P47 on 18ef76ed and separate initial fullscreen work with no Lib/KVM changes in the feature commit. Owner approved P48–P50 on 14013b16, KVM Session options first, then shared propagation and product integration. Owner approved P51–P58 on 2039b46e including isolated hotkey research and repeat audit. Owner approved the ddbfcb80d focus import on 6bee17a4. |
| Objective | One KEY contract without TEXT or per-product delivery options. Preserve original Console records through shared hotkey matching and keep separate Console owners isolated. P77 unifies monitor and runtime exit results under Product-owned shutdown. Implement one independent KVM front end with full mouse input, reliable acknowledgement, ordered shutdown and separate Monitor ownership. |
| Non-goals | No Linux enablement, guest changes or peer edits. |
| Reference Baseline | SoftPC e6645bad, NXVM 874baad07 plus working changes, NTVDM64 91d31121be. |
| Candidate Proposal | Archived below |
| Files And ABI Surface | Ten shared source/test roots, affected consumers, build, qualification, dependency gates and documentation. Keep default behavior and allow opt-in startup fullscreen. |
| Applicable Rules | Execution, documentation, architecture, coding, UI and shared ownership. |
| Verification | P83–P89 isolated ten roots, focused input and full delivery. P78–P82 negative control, focused input tests, independent ten roots and full repository delivery. P77 full from Emulator, excluding unchanged Lib and KVM. Earlier stages: Focused contracts, standalone closure, full delivery including both publications, all checks, units and integrations. |
| Expected Markers | Input semantics, cursor evidence, STOP decision, ACK protocol, ownership graph, cost, regression matrix and peer impact. |
| Asset Needs | Coordinator owns build/s65*, delivery and test children. Limit 4 GiB and 15 min per run, investigate after two minutes without progress. Preserve configuration and media. |
| Reporting Requirements | Eight quality dimensions, separate source and test scale, evidence limits and explicit approval boundary. |
| Stop Conditions | Stop on failed qualification, cross-repository dependency or loss of coverage. |
| Exit Criteria | Qualify P2–P89 including isolated P68 research and full-frame performance, review eight quality dimensions and submit for acceptance. |
| Original Owner Request | 好，批准S65追加P83至P89，按照你的建议统一为KEY，取消TEXT和两种交付模式。采用多agent并行预研，核实三仓实际消费者及字符合成的必要性，先隔离实测完整候选再合入。公共十组件仅限本次整改解冻，严格落实八项质量规范，不降低有效测试覆盖。NXVM和NTVDM64保持只读，自行设定目标持续执行到全部完成，老规矩大五件套。 好，批准S65追加P78至P82，按照修订后的方案依次实施。公共十组件仅限本次整改解冻，采用多agent并行预研，主会话负责复核、验证和合入。保持Console之间的输入隔离，严格落实八项质量规范，保持架构统一、代码极简，不降低有效测试覆盖。NXVM和NTVDM64保持只读，自行设定目标持续执行到全部完成，老规矩大五件套。 重开S65，加P提交处理。审计并完善 Emulator Session 的统一退出契约，与 NXVM 保持公共组件一致。先整体 code complete，再统一执行一次必要的构建、测试、发布和七项质量自检，按治理规范提交推送。好，批准S65追加P69至P76，按照你的建议采用方案C，采用多agent并行预研，主会话负责复核、验证和合入。P69至P72作为完整架构迁移候选先隔离实测，解决整帧性能退化问题后再合入。公共组件仅限本次整改解冻，严格落实八项质量规范，不降低有效测试覆盖，自行设定目标持续执行到全部完成，老规矩大五件套。好，批准S65追加P66至P68，按照你的建议依次执行。公共组件仅限本次整改解冻，采用多agent并行预研，严格落实八项质量规范。P66、P67直接实施，老规矩大五件套。P68先隔离实测四种方案，核实三仓实际消费者，给我完整的架构设计、性能和内存对比、代码规模及圈复杂度变化，暂不实施。同意你的审计结论 请你转交给主会话负责解决。好，验收通过，收口S64，插入一个新的S65. 给我你的反馈意见，再执行。 Full attached request in the linked proposal. 好，批准S65追加P2至P9，按照你的建议依次实施。公共组件仅限本次整改解冻，采用多agent并行预研，主会话负责复核、验证和合入，严格落实八项质量规范，保持架构统一、代码极简、圈复杂度最低，不降低有效测试覆盖。NXVM和NTVDM64保持只读。自行设定目标持续执行到全部完成，老规矩大五件套。好，接下来，组建新的kvm组件，和lib、emulator平行，构建新的src/kvm, test/kvm两个公共组件，从公共八组件变为公共十组件。lib/kvm-types => kvm/types, lib/kvm-base => kvm/base, lib/kvm-window => kvm/window, lib/kvm-console => kvm/console, emulator/kvm => kvm/session。原 lib/console, lib/console-broker, emulator/control 保持位置不动。通用按键和输入类型应该交回 lib/types。好，按照你的规划来，开始执行，做好组件内外分层严格单向引用，src/test/脚本/门禁对称齐全，按照代码质量8项标准严格执行。准许多agent同时执行加快速度。好，批准S65追加P16至P21，按照你的建议依次实施。采用多agent并行预研，公共组件仅限本次整改解冻，严格落实八项质量规范，平台层只提供操作系统基础能力，业务逻辑统一归属根层，Linux和Win32保持职责对称，Linux暂不新增实现或编译。补齐programmatic门禁，不降低有效测试覆盖，自行设定目标持续执行到全部完成，老规矩大五件套。好，批准S65追加P22至P28，按照你的建议依次实施。公共组件仅限本次整改解冻，采用多agent并行预研，结合上下游生产契约清理冗余防御性编程，严格落实八项质量规范，不降低有效测试覆盖。P27先隔离实测，确认有收益且不影响正确性后再实施。自行设定目标持续执行到全部完成，老规矩大五件套。好，批准S65追加P29至P35，按照你的建议和修正方案依次实施，提前开展P34门禁预研。公共Lib和KVM仅限本次整改解冻，采用多agent并行执行，主会话负责复核、验证和合入，严格落实八项质量规范，不降低有效测试覆盖。P32先实测确认，P35补充审计其余八个热点。自行设定目标持续执行到全部完成，老规矩大五件套。需要你帮我研究。其他的我都支持，请你按照建议自行设定目标，按照规划有序执行，完成后自行进行新一轮审计和迭代，确保真实符合拟定规范。请审计并原样导入 NXVM 已经完成的 Console 焦点管理修复。按 SoftPC 当前治理规范在本S/本P内执行，完成必要验证、发布、提交及推送。无需运行性能对照组。 |
| Similar-Issue Sweep | Track Console and Window, raw and normalized delivery, held keys, release, reset, owner replacement and cancellation. P77 checks all command-result producers and shutdown consumers. Both input paths, stale bindings, concurrent producers, modal shutdown, shared reader and standalone build dependencies. |

## Current Technical Baseline

[S65 P83–P89](#p89-quality-audit) unified KEY delivery. Shared 136/136 and full 243/243. Both x86 publications SHA-256 014965379dac0943f38795d35853d237113090cdc7b8e4c8ebd8401e8ccc884b.

[S65 P78–P82](#p82-quality-audit) Console records and input isolation. Shared 136/136, full 243/243 after compact Console retry. Both x86 publications SHA-256 2934e907486e8438a1c45137ec395c75d37693d6fd987ac702cf3cd55793d974.

[S65 P77](#p77-shared-exit-contract) unified exit. Full from Emulator 153/153. Both x86 publications SHA-256 ac0079ca7da8e7802f7147c286beaf8ba2a52b5d5f1b46509d6df41988f56c7e.

[S65 P69–P76](#p69p76-qualification) unified text. Shared 136/136, full x86 243/243, both publications SHA-256 97d367a53379a9fc4aa68af8339c80fcddddaff83ecd83888ee939fc4dadd474.


## Decision boundary

T106 S65 P1 is a source audit at e6645bad. The three steps in the attachment are stages within S65. The next planned reviews shift to S66 (post-split UI), S67 Machine, S68 Session, S69 x86-ibmpc, S70 x86-debug and S71 App SoftPC. None of those steps is admitted. Keep the queue intact.

No product code, tests, build or measurements in P1. The witnesses below follow source statements and current test assertions. Dynamic reproduction, performance and programmatic isolation remain acceptance requirements.

## A. Complete input and correct cursor positioning

- Broker win32/reader.c maps INPUT_RECORD to logical Console input through Broker input.c. KVM Console worker.c lines 22–52 converts cells to deltas, then Base routes input via UI into the Session FIFO and Machine. Window win32/mouse.c and component.c supply native movement and buttons to the root worker. Both share the Base input and hotkey contract. Preserve the existing keyboard normalization, key-up suppression and hotkey order. Linux has no enabled equivalent backend to validate.
- From cell (10,5) to (12,6), current Console yields (16,16) and loses the cells. Keep relative true. Add one cell_valid bit to the existing mouse event. When set, absolute_x/y are zero-based buffer cells in [0,width) and [0,height), independent of viewport. Window relative events leave it clear. Preserve existing nonrelative coordinate semantics. Neither relative nor a zero value distinguishes a real (0,0) from a synthetic release. First native record has zero delta. Every actual record including pure button and release carries its position. Reset, retirement and synthetic release carry no cell, no wheel and zero delta. Clear the previous baseline before the next record.
- Broker currently decodes left and right only. The reader failure fixture even expects middle to be ignored. Keep bits 1/2/4 and add X1/X2 bits 8/16. Add signed wheel_x/y to raw Console and pass through existing KVM fields, 120 units per detent, positive right/up. Preserve partial ticks, decode high word separately from held low bits. Use native raw motion and one button/wheel message source in Window, verify capture flags and avoid duplicate raw and legacy dispatch. Root owns held state. Merge consecutive motion only, flush before transitions and wheel. Test a held left button with +30 wheel and X1 followed by release. Test focus loss with and without capture retention, CAM, freeze, source retirement and switch during drag. Release a departing owner's held buttons before suppressing that owner, reject delayed releases from retired sources. Session control.c currently clears keys, UI suppresses raw mouse when a Window is live. A stuck drag remains a risk to reproduce.
- Broker win32/output.c lines 86–119 and 307–330 can call SetConsoleCursorPosition on every visible frame even for unchanged cells. Compare the final host cursor from the existing post-resize buffer query, including externally moved cursors. Keep shape and visibility, restore, palette, cell and tail processing. Frame coordinates start at buffer origin. No proven need to add viewport offsets. Count calls for repeat, changed cells, shape, hidden/show, external displacement, nonzero viewport, constrained dimensions and resize. NTCON surface.inc lines 189–196 is a reference only. No SoftPC visual flicker claim yet.

## B. Single control protocol

- Replace Window-specific control and event with KVM_COMPONENT_CONTROL_REQUEST_ACK and KVM_EVENT_ACK. Expose one Base enqueue operation through existing typed leaf access and a frontend target selection. Keep the FIFO and latest-wins exchange separate. Base processes preceding controls, asks the leaf to consume the latest pending frame, and emits one result through the existing source sink. Never run a worker ACK through the reader's mutable hotkey matcher. Check sink concurrency and release locks before callbacks.
- Window worker.c lines 144–148 currently emits after a void consume that can return early. Console console.c lines 140–151 treats unbound writes as OK. Broker win32/output.c can also skip stale bindings. Propagate performed/skipped/error through the actual locked operation. No preflight binding check. An active idle barrier with no work may succeed. Skipped, failed or detached work cannot be acknowledged as presented. Test a skip before dequeue as well as during ACK. Preserve the outcome for the current source until superseded or invalidated if the earlier consume can empty the exchange. Ordinary background skips must remain nonfatal. Reuse the status contract for failure or cancellation. ACK promises consumption only, never scan-out or a particular superseded frame.
- Match accepted requests by source identity and FIFO order with one coordinator per source. Reject enqueue failures without creating debt. Consecutive requests each receive an outcome. A synchronous caller serializes waits. On timeout, drain the old result or terminate the generation before another wait. Retirement or delivery failure resolves outstanding waits as failure. No new polling, serial numbers or channels unless independent abandonment becomes necessary.
- Delete STOP, the reserved slot 33 and both special dispatches. Close submission under existing frame then control locks in mailbox.c. Under control lock distinguish item, open empty and closed empty. Drain accepted controls in order before normal exit. Consume as required by ACK, release remaining frames exactly once. Preserve worker stopping separately from admission closed and final SOURCE_RETIRED. Faults may abort the drain with explicit failure. Termination events at Console worker.c:146 and Window win32/component.c:498 must converge on normal drain, even if signalled first. Preserve fallback terminal wake on failed ordinary notification, modal message wake and WM_CANCELMODE. Stop producers and detach reader before final retirement, join before freeing. No new synchronization primitive.
- Exercise both leaves using component contract, frame lock, control capacity, Console retirement, Window capture and modal fixtures. Cover idle, 32 occupied slots, close racing frame publish, wake failure, reentrant callbacks, late ACK, backend failure, post-close rejection, one retirement and resource counts.

## C. Ownership and independent adoption

- Replace emulator/ui entirely. emulator/control owns cooked Monitor Console, line request/cancel, output, prompt and Monitor events. Keep command execution in its existing owner. emulator/kvm owns raw Console, leaf creation/destruction, user choice, fullscreen preference, CAI/CAF/CAM actions, title, redraw, source attach/detach, frame publication, ACK, input and fault delivery. Window root retains automatic capture on entering fullscreen and thawed. Platform providers only translate or perform OS operations.
- Session composes those peers with Machine. Move presentation_plan, first frame, status fallback, run generation, Monitor vs Raw, title policy and live Window mouse exclusivity there. Replace UI event repacking with direct typed delivery into the existing FIFO. Decide the mouse source at ingress, using actual live presentation, preserving concurrent raw keyboard and hotkeys. Guest start/stop/reset cannot reset user preference. Machine still uses only kvm-types within KVM. Product owns outer lifetime and composition.
- Session coordinates one Broker with borrowed logical endpoints. A standalone host can create the same Broker with Raw only. No Monitor requirement. Unbind, cancel old requests, finish reader and detach frame source before reuse. Preserve callback recipients and publishers through retirement. Keep native modes, separate screen buffer, active buffer restoration and failure rollback. Broker win32/console.c:135,173 and reader.c:223–225 flush at cutover or cleanup. Test same-binding no-op, valid raced completion, stale input and cancellation wake separately before changing flush policy.
- Keep existing text projections and graphics representation. No native tokens in public interfaces, product protocols, Unicode redesign, extra buffers, thread, periodic tick or queue. Only generic context pointers. Preserve hotkey routing and Session decisions for machine actions.
- Build a test-only executable from an empty tree containing the eight Lib sources and emulator/kvm plus test harness and shared build definitions. Factor the target declarations used by both builds. src/lib/CMakeLists.txt currently also registers Audio and Storage. Replace obsolete UI assumptions in component_dependencies.cmake and standalone_source_boundary.cmake with explicit allowed edges. Inspect transitive targets, real link inputs and symbols. Reject injected Machine, Session, Control, Product and unrelated Lib links. Exercise raw-only creation, both frame types, switch/fullscreen, capture/release, input, close, ACK, detach/rebind and leak-free destruction. Preserve full emulator tests, including Monitor cancellation, graphics with concurrent Console, exit races and publisher lifetime.

## D. Consumer evidence and quality budget

NXVM working sources at 874baad07 including local edits match all 119 files in the eight Lib directories plus UI. x86-nxvm/machine/mouse_mapper.c masks 0x07. RunOS uses relative input and updates motion lifetime, PC110 distinguishes absolute pen input, OB300 passes the button mask. Exercise wheel-only input without fabricated motion. SoftPC machine/driver.c consumes movement and left/right. Leave vintage hardware unchanged.

NTVDM64 91d31121be has matching Types, differing Base and KVM Base/Window, and lacks the other five directories in its imported set. ntcon-exe/window_mouse.c:63 rejects a whole event for buttons above 3 or nonzero wheel. Project supported bits and deltas at the NTCON adapter before protocol validation. window_controller.c already serializes ACK waits and treats timeout as failure. NTCON owns protocol, logical screen and lifecycle. No peer edits or runtime dependencies. After qualification hand off one pinned version of the nine directories, build definitions and relevant tests, with peer adapter notes.

Tracked C and header physical lines at P1. No change in this round.

| Directory | Production | Test |
| --- | ---: | ---: |
| Lib Types | 1121 | 131 |
| Base | 1262 | 955 |
| Console | 298 | 371 |
| Console Broker | 1257 | 1955 |
| KVM Types | 196 | 0 |
| KVM Base | 1540 | 1626 |
| KVM Console | 352 | 987 |
| KVM Window | 2577 | 3332 |
| Emulator UI | 527 | 580 |
| Session | 1145 | 1453 |
| Machine | 1146 | 796 |
| All tracked src or test C/H | 177109 | 39259 |

Proposed delivery order after approval, with estimated net physical lines. Test estimates exclude build scripts.

| Batch | Production | Tests |
| --- | ---: | ---: |
| Input and cursor | +45 to +100 | +90 to +180 |
| ACK, write outcome and shutdown | +5 to +55 | +110 to +210 |
| Split and standalone consumer | -20 to +90 | +130 to +260 |
| Total | +30 to +245 | +330 to +650 |

Prioritize removing duplicated dispatch, event translation and state. Measure idle CPU, burst input latency, cursor calls, frame throughput/copies and shutdown latency against the same workload. Count decisions and peak complexity alongside lines. Review ownership, simplicity, dependency closure, test mapping, execution cost and cross-platform symmetry. Keep platform policy gates, shared standalone and full delivery coverage. No savings or performance result is assumed.

## Approved implementation ledger

Scope is limited to the P1 contracts at 0360e1d6. Each row requires retained behavior with proof or a tested replacement. Record source review and delivery results here. Complete when every row has evidence and the final isolated and integrated inventories pass.

| P | Responsibility | Proof |
| --- | --- | --- |
| 2 | Raw Console facts and cells | Broker and Console input |
| 3 | Window transitions and merging | Window capture and input |
| 4 | Cursor and binding handoff | Native calls and cutover |
| 5 | ACK and outcome | Both leaves, ordering and failure |
| 6 | Close and retirement | Capacity, wake and modal exit |
| 7 | UI replacement | Session, Product and shared ownership |
| 8 | Independent consumer | Source and link closure, full lifecycle |
| 9 | Final review and adoption | Full delivery and peer inventory |

## P2 — Preserve Console mouse cells, wheel units and five held buttons

Searched raw mouse construction and reset in src and test. The reader decodes the signed high word separately from five held bits. Cell zero remains valid, reset is positionless. The retirement and reader tests cover these paths. Production +25/-4 and tests +23/-4, two decisions replaced by two. The first 234 passes were rejected after manifest refresh during build. Repeated with frozen inputs.

Full cached pair, timestamp and both publication checks passed. { checks: 20, unit: 195, integration: 19 }. configure 1.649 s, build 2.175 s, rebuild 1.903 s, publish 1.422 s, tests 27.452 s. SHA-256 c25726531bf271dddc70c7fdb8ac0182101e4b0d96db35c0bc0cd5d5bbc2f87a.

## P3 — Preserve Window mouse transitions across motion merging

Reviewed WM_INPUT, button and wheel handlers and capture loss. Native motion remains the sole delta producer. One root held mask replaces two flags and the redundant pending mask. Capture and admission fixtures cover ordered motion, signed wheels, five buttons and capture release. Production +50/-28, tests +39/-21.

Full cached pair, timestamp and both publication checks passed. { checks: 20, unit: 195, integration: 19 }. configure 1.428 s, build 14.216 s, rebuild 1.854 s, publish 1.32 s, tests 29.839 s. SHA-256 5f47de6c2cfa8b8018d73db314c5d727c04f9182b5e17894a949160836872d81.

## P4 — Reuse the final Console surface query for cursor placement

Before changing output.c the real output fixture failed cursor_positions==0 at line 407. It passed after comparing host position, with one reposition after external motion. Shape and visibility still update. Checked native cutover, cleanup and cancellation flushes against reader and binding tests. Preserve their old-generation boundary and buffer-origin coordinates. Production +12/-9, tests +14/-4, no extra calls or cache.

Full cached pair, timestamp and both publication checks passed. { checks: 20, unit: 195, integration: 19 }. configure 2.001 s, build 4.261 s, rebuild 2.039 s, publish 1.408 s, tests 28.665 s. SHA-256 0d9fc3a73a9e7e0002b87597abcdac28cf6bee9946bad587deb0da22a82fea0b.

## P5 — Unify asynchronous frame barriers across KVM leaves

Swept window ACK tokens and all text frame writers. Both leaves use Base request and delivery, avoiding concurrent hotkey matcher access. The first run exposed stale success assertions for absent frame output in lib_console. Corrected both unbound cases while preserving success when only the text sink is absent. Retained stale-binding, failure and ordered consecutive acknowledgement checks.

Full cached pair, timestamp and both publication checks passed. { checks: 20, unit: 195, integration: 19 }. configure 1.501 s, build 1.845 s, rebuild 1.989 s, publish 1.365 s, tests 28.437 s. SHA-256 ee21e2028f4221010ac39b6c8a9593537111cbe4c37d2f24e0df5545993d83bc.

## P6 — Drain accepted controls on close without a reserved stop record

Searched all STOP kinds and capacity consumers in source and tests. Closing under ordered locks consumes zero slots. Worker drain distinguishes empty from closed, terminal faults still abort and native modal cancellation remains. Fixtures cover full FIFO, consecutive ACK before immediate destroy, retirement and notification failures. No additional queue or thread.

Full cached pair, timestamp and both publication checks passed. { checks: 20, unit: 195, integration: 19 }. configure 1.482 s, build 10.428 s, rebuild 1.803 s, publish 1.21 s, tests 28.61 s. SHA-256 38d09e85734cc494b98d7a75f67ce9a79c72cae47dbbcd7ee5d48656ad4b4f3e.

## P7 — Separate Monitor and standalone KVM from Session policy

Replaced UI in source, tests, targets and gates. Session serializes mouse ownership with Window completion and releases an active drag. Only its presentation test may supply leaf doubles. The first full run passed. After tightening test ownership a second run observed lcs in the guest instead of cls. That fixture bypasses Session via emulator_machine_enqueue_input. Unmodified isolated repeats passed in 24.59 and 24.22 s, followed by a full pass. Cause of that single ordering failure remains unknown. Staging removed UI paths changed the qualification inventory, so the final staged source set was qualified again.

Full cached pair, timestamp and both publication checks passed. { checks: 20, unit: 196, integration: 19 }. configure 1.472 s, build 1.994 s, rebuild 1.86 s, publish 1.278 s, tests 29.296 s. SHA-256 7d8551ec6f0e433b067a8cd6350841b2e151c272e494fa886533c04bdc1cf909.

## P8 — Qualify an independent nine-directory KVM desktop consumer

In a fresh Win32 GCC Ninja tree the test checks target edges, link-map members from seven archives and the runtime lifecycle. Disabling assertions during isolated research left Broker unreferenced and the archive gate rejected it. Kept assertions on. First isolated run 25.18 s. With compiler paths normalized, independent repeats took 24.02 and 5.47 s. Both use fresh trees. The new integration shares desktop locks. No product sources added.

Full cached pair, timestamp and both publication checks passed. { checks: 20, unit: 196, integration: 20 }. configure 1.764 s, build 1.926 s, rebuild 1.726 s, publish 1.262 s, tests 36.604 s. SHA-256 38fdfb1128fa0b52031698dc6420e350e805988fdfe3dafd8fc7008bc8f3919b.

## Final review and downstream handoff

The accepted source set for peer review is the P9 tree including the corrected LF manifest for the standalone test. Import together, including private source files, platform declarations and target definitions.

- Eight Lib directories under src/lib are types, base, console, console-broker, kvm-types, kvm-base, kvm-console and kvm-window. Use the build scripts selected by test/emulator/integration/standalone.cmake and src/emulator/kvm. Rebuild consumers for the new event layout. Do not copy old UI headers.
- Import the relevant Lib tests and the two independent consumer files in test/emulator/integration. Keep assertion checks enabled. Use the full shared manifests only for full identical packages. The independent subset uses its own closure proof.
- NXVM also needs the coordinated changes in Emulator Control, Session and Product, their dependency checks and tests, plus x86-ibmpc keyboard, command and entry integration. Preserve local application work and recheck RunOS, PC110 and OB300. Session owns input policy.
- NTCON should consume only the isolated runtime subset. Supply its own broker coordination, logical screen and frame production. Update the mouse protocol adapter and replace WINDOW_ACK matching with source-ordered KVM_EVENT_ACK status. Do not import Session, Monitor or simulated hardware. Neither peer was modified or run.

### Eight-area audit

1. Performance. No new worker, timer, wait queue, frame copy or periodic redraw. P4 eliminated repeated cursor placement using the existing geometry query. The same restart workload at P2/P3/P4/P5/P6/P7/P9 took 25.01/25.59/25.34/24.26/24.55/24.02/24.27 s in successful deliveries. These are regression observations, not an input latency benchmark. Desktop isolation adds 7.24 s on the final run. No controlled pre-S65 idle or throughput measurement.
2. Complexity. For C/H paths touched since 0360e1d6, a lexical estimate counts one per recognized definition and if, for, while, case, conditional and logical short-circuit operators after removing strings and comments. Production 252 to 275 functions, sum 1235 to 1283. Extracting native pointer translation brought win32_window_proc from intermediate 37 to 28 against initial 30. Test peak 43 to 44, sum 1898 to 1997. Added decisions cover real input, outcome and lifetime cases.
3. Ownership. Control holds the logical monitor. KVM owns leaf instances and preferences. Session presentation owns binding, status text and coordination. Machine remains unchanged. Removed UI and the STOP admission protocol.
4. Size. Git diff --no-renames --numstat from 0360e1d6 restricted to C/H. Production 43 paths +1042/-776, tests 33 paths +1196/-826. Net production +266 exceeds the forecast by 21. Lib +104, Emulator +166 (Control +50, KVM +213, Session +430, UI -527), x86-ibmpc -4. Independent ownership, drag handoff, cursor and event contracts cost more than the removed flags and STOP slot saved. No compatibility UI or replacement frame storage.
5. Dependencies. The real standalone executable used seven archive providers and two header providers. No external peer, Monitor, Machine, CPU or Product dependency. Both current and staged shared manifests verified against file bytes. Linux remains unqualified.
6. Tests. Reused reader, retirement, admission, modal, mailbox and display fixtures. Moved UI tests to Session, added cooked Control tests and a desktop integration. The staged Git archive matched all 347 entries of eight manifests after normalizing the new consumer to LF. No legacy test was silently skipped.
7. Efficiency. Isolated candidates were developed concurrently, merged serially and qualified on the shared cached tree. Freeze manifests and stage removed paths before building. Two input-identity rejections and the observed guest command ordering anomaly are recorded above. Normalize only scratch paths for compiler caching.
8. Symmetry. Both leaves share the same queue, ACK status, source lifetime and held-button vocabulary. Console has cells and native output binding. Window retains capture, damage and modal exit. Both keep policy outside OS translation. Source search for the removed UI path, Window ACK and STOP control found no active implementation references.

## P9 — Qualify the shared frontend and isolate native pointer translation

Full repository scope on the final source tree. Reviewed the native mouse message range, default handling, capture and signed wheel delivery. Source, test, publication, and peer limits are recorded in the final review.

Full cached pair, timestamp and both publication checks passed. { checks: 20, unit: 196, integration: 20 }. configure 1.583 s, build 6.455 s, rebuild 1.944 s, publish 1.263 s, tests 35.59 s. SHA-256 8d0bfde5ebed3ba2992df2198a1ebfb212461183fbee70f0df3b282df3d98f21.

## Ten package migration

After P9, replace the original nine-directory handoff with the five shared
source and test pairs. The original import inventory above describes P9 only.
P10 moves generic values to Types after peer review. P11 moves four KVM roots
and their tests. P12 transfers Session, actions and ownership. P13 checks
production, test and tool boundaries. P14 proves layered and standalone
builds. P15 records final qualification. Combine coupled changes where an
intermediate state would introduce a reverse edge. Keep all previous scenarios,
including desktop, fault injection and the minimum frontend.

## P10 — Own portable key input in Lib Types

Physical key events share one value including extended identity. Base decodes, KVM Types depends only on Types. Reviewed physical consumers in SoftPC machine/input, NXVM 07cbe3de7 keyboard_mapper and MyNES driver, and NTVDM64 e4ca020863 window_keyboard and window_input_queue. Peer code unchanged. No additional pass or allocation. Changed production C/H 3190 to 3179 lines and lexical CC 682 to 681, tests 7549 to 7557 and CC 1390 to 1391. Same function counts. Keyboard ownership and forbidden duplicates checked at their definitions, layout and delivery checked by consumers. Single input header move, no Linux enablement.

Full cached pair, timestamp and both publication checks passed. { checks: 20, unit: 196, integration: 20 }. configure 1.469 s, build 29.231 s, rebuild 1.878 s, publish 1.319 s, tests 49.958 s. SHA-256 afdcc7ea54e30909e23c06351df0c239adb618dbfa67bfbe33c226a64b694b87.

## P11–P15 — Qualify the ten-directory boundary

P11 relocated the four front-end owners and their tests. P12 moved the host
session and its action names in the same changeset. P13 and P14 updated the
dependency checks, layer registry and build consumers with the move. Splitting
the graph here would require old paths or a reverse edge. P15 qualifies that
candidate against P10 df90b102.

- Performance. The move adds no calls, buffering, dispatch or synchronization.
  No guest speed claim. Cached technical stages took 1.572 + 33.100 + 2.125
  + 1.580 + 46.536 = 84.913 seconds including two checked releases.
- Complexity. Across touched C and header files the same lexical count
  (functions plus decisions, short circuits and ternaries) stayed at 1849
  for production and 2591 for tests. The respective maxima stayed 28 and 44.
- Boundaries. Five matching source and test packages. Types holds portable
  definitions, Base decodes. Console, Audio and Storage are siblings.
  Console Broker remains in Lib. KVM Session owns the two leaves and
  Emulator Control owns the Monitor. Machine uses KVM Types only.
- Simplicity. 66 production files, 7645 to 7646 lines, 358 functions.
  50 test files, 13878 lines, 438 functions. No forwarding headers.
  New text is mainly ownership, build registration, manifests and checks.
- Dependencies. Qualified edges distinguish same-named Session and Base
  providers. Checked header cycles, platform locality, leaf-private grants,
  reverse links and test-only fixture consumers. Compat video needs only
  the frame value. The PC hotkey table needs no frontend instance.
- Source and test. The previous 107 Lib and Emulator registrations have 106
  direct counterparts. The remaining control ownership rejection runs
  inside the KVM corpus self-test. Seven new gate registrations bring the
  shared subtotal for those three layers to 113. Desktop locks retained.
- Execution. Independent Win32 GCC builds with two, four and six directories
  passed their respective outer suites 51/51, 38/38 and 24/24. A clean
  ten-directory import passed 135/135 including five interactive or native
  audio tests. Its 159 compile commands stayed inside the copied tree for
  project sources and include directories. Full product qualification passed
  20 checks, 202 unit and 20 integration tests. Both products had SHA-256
  a1215216a1eb6d18d2c7fb5b0c6aae31fb333975761c1662d417d6e600aaaacf.
- Symmetry. Component names match between source, test labels, CMake targets
  and layer selection. Leaves alone own platform files. Linux remains
  unbuilt. Independent consumers must migrate headers, input records, targets
  and session names together. No peer repository was built or edited.

## P16-P21 — Isolate KVM window policy and guard direct consumers

P16 restricts KVM Base consumers by header in production and tests. Emulator uses the publisher, its Product tests also inspect frames, and PC Product uses hotkeys. SoftPC grants Compat the frame type, Machine the event and frame contracts, and integration the publisher. No change to the public ABI, guest or peer trees.

P17 makes the root own capture transitions, freeze, focus and restoration on failed fullscreen placement. P18 puts sizing, snap interpretation, scale retention and viewport publication in layout and Window. P19 moves cursor spans, blink and damage planning above GDI. P20 places keyboard normalization and frame consumption in the portable worker. The native providers own host operations. Linux remains unsupported, with no new implementation or Linux build. P21 checks both provider directories for policy leakage and both leaves for missing unconditional sources. Negative fixtures also exercise forbidden consumers. These checks cover named patterns and declared build forms, not arbitrary semantic equivalents.

One transaction keeps private declarations, definitions, tests and manifests synchronized. The parallel review split geometry, presentation and authorization. Window C and header lines fell from 2598 to 2590 across 22 to 26 files. Two private source/header pairs separate layout from painting. Functions rose from 128 to 136. Lexical complexity fell from 768 to 761, native Win32 from 457 to 345, peak unchanged at 28. The existing mailbox lock replaces a second viewport lock. No new worker or queue. Window tests grew from 3349 to 3354 lines and complexity from 734 to 736, retaining the fixture and checking failed transitions and cursor plans. No guest speed improvement claimed.

Targeted KVM passed 32/32. The staged ten directories alone passed all manifest hashes and an independent Release run of 130 units and five integrations in 16.82 seconds including desktop and native audio. The first full run rejected a KVM path in generic Lib test support. The test driver now passes the relative caller and Emulator owns the exact presentation fixture grant. Rechecked the inward boundary and repeated the isolated and full suites.

Full cached pair, timestamp and both publication checks passed. { checks: 20, unit: 202, integration: 20 }. configure 1.894 s, build 2.205 s, rebuild 2.228 s, publish 1.461 s, tests 33.884 s. SHA-256 b8a026176aa9215df011fb575d8cc4073b35571555bd48b1f41f46ac02d47f58.

## P22–P28 contract review

Freeze the candidates at a70bb67c. Review each group against callers and error tests.
P22 covers pointer and geometry inputs, P23 Window messages and freeze, P24
embedded mailboxes and both leaves, P25 PCM attachment, P26 Broker, Console,
Base and Storage, P27 frame content scans. Remove a check only where the
owner establishes the invariant. Keep reachable failures and record rejected
candidates. P27 requires isolated timing and equivalent rejection of invalid
frames. P28 requires all groups accounted for, paired manifests, independent
imports and full regression.

## P22-P28 — Consolidate Lib and KVM validation at contract boundaries

One reviewed delivery against a70bb67c. Search with rg for null checks, mailbox calls, message producers, platform attachment and validation in src/lib, src/kvm and their tests. Cross-check the consuming applications in SoftPC and the peer trees read-only. Keep an error path whenever validity may change across a callback or host operation.

- P22. Window supplies its embedded mouse and stack outputs. Share client fitting for outer bounds. Keep lost capture, clipping, empty geometry, missing frames and overflow handling.
- P23. Window copies validated terminated titles and normalizes frozen values before enqueue. Assert maximum title bytes and normalization at that boundary. Keep unknown commands and platform failures. Reset checks running immediately after capture release.
- P24. Mailboxes are embedded and controls are caller-owned. Both leaves pass their initial component to the same publish, ACK and destroy contracts. Keep nullable frames, lifecycle checks, stop semantics and public null results.
- P25. Only a successful PCM worker attachment enters the loop and reaches detach. A failed attachment releases its own resources. The endpoint client indicates occupancy. Keep wait cancellation, COM pairing, backend errors and destroy refusal. Test a missing acceptance output with a real stream.
- P26. Broker supplies the address of its backend. Test the public output requirement. Keep partial teardown, Console event and encoding checks, Base waits and Storage bounds. Types and Session need no change. Linux stubs only, no new Linux implementation or Linux build.
- P27. Isolated i686 GCC O3 Release, five interleaved rounds per variant, 750 graphics validations per round at 640x480 and 8000 paired text validations at 80x25. Median microseconds for graphics and text were 165.739 and 5.071 original, 0.006 and 0.010 for structure only, 163.142 and 5.347 for contiguous row fusion. Structure only admitted a final high byte FF, foreground 16 and secondary map surrogate D800. Fusion preserved rejection but graphics ranges overlapped (162.559–167.024 and 161.393–169.127). Independent rerun reproduced all three rejection differences. Keep the original for distinct producers including downstream NTCON and NXVM. No guest speed claim.
- P28. Production C/H across 15 paths fell from 2403 to 2337 lines and 127 to 125 functions. Lexical complexity counting functions, decisions, short circuits and ternaries fell from 697 to 612 (KVM 537 to 487, Lib 160 to 125). Peak 28 unchanged. Eight test files grew from 3511 to 3513 lines, complexity 687 to 685, peak 27 unchanged. No new files, dependencies or public ABI. Root owns validation, providers implement matching private contracts. Parallel investigation, coordinated review and one integrated run. Staged standalone ten-directory manifests and 135/135 tests passed in 26.88 seconds including desktop and native audio.

Full cached pair, timestamp and both publication checks passed. { checks: 20, unit: 202, integration: 20 }. configure 1.836 s, build 15.875 s, rebuild 2.19 s, publish 1.527 s, tests 44.025 s. SHA-256 f028cf8b1b40e109f4f284f9da4ad8ebf97229cd1a80f353dda375511c58d57b.

## P29–P35 review ledger

Baseline f57fa8ca. Resolve empty Console writes, Window viewport authority,
Publisher observations, ACK failure reachability, Session and native fixture
ownership, and shared include and target grants in order. Start grant probes
early. For P35 review every production C/H function in Lib and KVM at lexical
complexity 17 or higher on this baseline. Record changes with regressions or
retain with reason. Finish with matched manifests, independent ten-directory
qualification and full delivery. Keep peer code read-only.

## P29-P35 — Unify KVM viewport and validation contracts

Coordinated implementation against f57fa8ca. Parallel Session and ACK experiments and early dependency probes used disposable build trees. One shared delivery keeps removed declarations with their tests and registrations. Search scope was rg on lib_console_write_text, console_broker_backend_write_bound, kvm_publisher_published_frame_, take_viewport, note_viewport, frame completion and target edges in src and test, with read-only peer consumer review.

| Group | Decision and proof | Production C/H lines, lexical complexity delta |
| --- | --- | --- |
| P29 | Console accepts zero bytes before binding. Both empty strings and null empty input leave the output unchanged. Removed the private Win32 repeat. Kept conversion, generation and native error checks. | −1, −1 |
| P30 | Scale plus CAF produced a live viewport that Session refused at the first take after ACK. Delegate to Window. The same desktop test now covers stale identity, single consumption, freeze, thaw and return to Scale. Existing modal tests cover adaptive coalescing. Delegate optional teardown and lookup to nullable leaf APIs. Fixed the Emulator fixture that failed on null teardown, retaining non-null identity checks and counters. | −1, −4 |
| P31 | Removed two metadata getters with no production consumers. Concurrent readers use the known generation with locked presentation reads, including before and after copying a stable frame. Only the single-threaded Base test directly inspects sequence on failed publication and wrap. | −22, −4 |
| P32 | Kept async ACK production code. Six isolated FIFO probes below. Extended the native damage fixture to assert pixels at ACK and a nested notification while consuming. | 0, 0 |
| P33 | One Session unit with test leaf substitutes and the real Publisher covers selection, ignored and stale CAF, preferences, recreation, binding, deduplication and retry. Moved all eight geometry edge cases out of the native fixture. Retained actual GDI, capture, callback and split cursor painting. | 0, 0 |
| P34 | Old probes admitted a Session worker include and a Base test linking Window. One KVM edge rule now consumes the header for production and tests. Existing registration invokes the owner check on configured targets. Fixtures cover allowed headers, forbidden worker, mailbox and input, white boxes, integration, aliases, helper propagation, multiple sources and reverse links. Inactive configurations retain static checks. | 0, 0 |
| P35 | Consolidated cursor restore and geometry decisions, removed duplicate initializations and the native running wrapper. No new production interface or source. | −11, −3 |

### ACK and performance limits

With the real Win32 dispatch and test platform, both WM_SIZE alone and nested mailbox readiness returned one success after an 8-wide valid surface. Empty pending input acknowledged once. Coalesced input acknowledged the latest pixel 998877 hex. Placement failure stopped with status 5 and emitted no ACK. Only fixture mutation of surface width to 1 caused success before retry. Native WM_SIZE updates client metrics and cannot mutate the allocated bitmap width. Nested drains set notified and return while consuming. Normal failure stops the component and suppresses success. Console retains inactive output for redraw. Neither path promises completion of host paint. No live desktop failure inferred from injected width corruption.

### Hotspot dispositions and eight-area review

- Keep win32_window_proc and win32_window_management message cases, including different defaults for activation and keyboard translation. The context exists before dispatch and WM_NCCREATE owns the handle. Mouse motion initializes both outputs and still checks raw device, clipping and coordinate-space changes. The worker must handle quit, wait faults and startup errors independently.
- Keep resize_client scale history, enforce_aspect side and top restore rules and native reentrancy guards. constrain_sizing now computes a single driving axis. consume_frame keeps previous cursor damage, failure rollback and final exchange ownership. Split and overlapping spans in text_cursor_shape have distinct visible results.
- Keep hotkey_transition deferred release and replay, keyboard_submit_character held-key ownership and reverse release, MIDI message lengths and statuses, PCM attach resource unwinding and Linux wait_many timeout and signal semantics. Console display restoration checks capacity before and after host calls. No Linux enablement, new synchronization, application rewrite or P27 validation bypass.
- Original C/H lexical comparison for Lib and KVM counts 132 production files, 11086 to 11051 lines, 499 to 496 functions and 2385 to 2373 complexity, peak 28. Tests 83 to 84 files, 12704 to 12836 lines, 441 to 446 functions and 2427 to 2452 complexity, peak 38. That historical pattern misses compact definitions. Counting balanced bodies including single-line definitions gives production 556 to 553 functions and 2446 to 2434 complexity, tests 584 to 600 functions and 2568 to 2604 complexity. Both count function entries, decisions, short circuits and ternaries. Three affected outer tests add 13 lines, no production dependency. No guest performance claim.
- NXVM adoption requires migrating five test files across library, Emulator, display cadence and MyNES. RunOS already requests Adaptive. No NTVDM64 getter caller found. Neither peer was built or edited. Independent ten-directory rebuild passed 131 units and five integrations in 15.06 seconds with desktop and native audio. No missing or skipped required tests.

Full cached pair, timestamp and both publication checks passed. { checks: 20, unit: 203, integration: 20 }. configure 1.87 s, build 13.378 s, rebuild 2.203 s, publish 1.358 s, tests 43.514 s. SHA-256 4aad138ef106399a26aa2d8e2280ec4adb4613352b6ca50368f96440efe50972.

## Original owner brief

```text
新任务：公共 KVM 架构统一、输入契约补全与 Emulator UI 职责拆分
请在 SoftPC 当前任务治理体系中准入一个新的独立任务，完成公共 KVM 组件的架构改造。

本次改造由 SoftPC 首先设计、实现、验证和发布。完成后，NXVM 和 NTVDM64 将同步采用相同的公共组件。
一、任务背景
目前 SoftPC 与 NXVM 已经共享以下组件的相同实现。
src/lib/types
src/lib/base
src/lib/console
src/lib/console-broker
src/lib/kvm-types
src/lib/kvm-base
src/lib/kvm-console
src/lib/kvm-window
src/emulator/ui
NTVDM64 当前已经采用其中的部分组件，后续计划完整采用公共 Console、KVM 和界面切换机制，删除 NTCON 自行维护的重复前端实现。

三个项目具有不同的产品需求。
- SoftPC 使用模拟 CPU、VGA、键盘和鼠标设备。
- NXVM 支持多种模拟机器、设备模型及宿主交互方式。
- NTVDM64 的 NTCON 是独立前端，接收其他进程提供的文本帧、图形帧及 Console 操作。
三者应当尽可能共享相同的底层界面实现。

本次任务的基本原则：
1. 从第一性原理重新审视公共组件职责。
2. 优先消除重复状态、重复逻辑和重复抽象。
3. 不为某个下游产品增加专用接口。
4. 不允许 Windows 原生类型污染跨平台公共接口。
5. 不允许公共组件依赖上层模拟器、虚拟机或产品实现。
6. 优先使用已有事件、字段、线程和消息机制。
7. 不新增无必要的线程、轮询、队列、锁、回调、状态或生命周期机制。
8. 保持现有产品能力、运行语义及性能，争取降低总代码量和运行开销。
9. 严格遵循现有架构规范、代码质量规范、组件依赖规范和测试治理规范。
10. 本次仅修改 SoftPC，NXVM 和 NTVDM64 作为只读上下游研究材料，由各自项目后续同步采用。
先阅读仓库 AGENTS.md 及其要求的全部治理文档。
S1：公共鼠标事件契约补全及 Console Broker 缺陷修复
1.1 审计现有输入调用链
完整审计以下路径：
Windows / Linux 原生输入
    ↓
console-broker
    ↓
console
    ↓
kvm-console
    ↓
kvm-base
    ↓
emulator/ui
    ↓
emulator/session
    ↓
machine / guest device
以及：
Windows / Linux 原生窗口输入
    ↓
kvm-window
    ↓
kvm-base
    ↓
emulator/ui
    ↓
emulator/session
    ↓
machine / guest device
结合 NXVM 中其他实际消费者，尤其是 RunOS、PC110、OB300 等实现，确认公共事件的原始设计、当前语义和实际使用情况。
1.2 修复 Console 鼠标原始位置丢失
当前：
typedef struct {
    lib_i32 delta_x;
    lib_i32 delta_y;
    lib_i32 absolute_x;
    lib_i32 absolute_y;
    lib_i32 wheel_x;
    lib_i32 wheel_y;
    lib_u32 buttons;
    lib_bool relative;
} mouse;
公共 KVM 鼠标事件已经同时具备相对坐标和绝对坐标字段。

当前 kvm-console 从 Console 获取字符格绝对坐标后，只计算相对移动：
delta_x = (column - previous_column) * 8;
delta_y = (row - previous_row) * 16;
然后丢失原始字符格坐标。

重点检查：
src/lib/kvm-types/event_interface.h
src/lib/console/console_interface.h
src/lib/console-broker/win32/reader.c
src/lib/kvm-console/worker.c
src/lib/kvm-window/worker.c
要求：
- 保留已有相对移动计算和产品行为。
- Console 正常鼠标输入同时提供原始字符格绝对坐标。
- 优先复用现有 absolute_x、absolute_y。
- 不新增第二种鼠标事件结构。
- 不得将字符格坐标误当成像素坐标。
- 明确坐标原点、单位、有效范围及字段有效性。
- Console 坐标优先保留原始屏幕缓冲区的零基字符格坐标，逻辑视口转换由相应消费者负责。
- 保持现有 relative 消费者的兼容性。
- 明确首次移动、纯按键、释放、输入重置、来源退役等事件的位置语义。
- 不得将缺失位置的合成事件误解释为移动到 (0,0)。
- 如果已有事件结构确实无法表达有效性，先说明原因，再采用最小的平台无关扩展。
例如，在现有换算规则下，从 (10,5) 移动至 (12,6)，期望事件可以表达：
.mouse = {
    .delta_x = 16,
    .delta_y = 16,
    .absolute_x = 12,
    .absolute_y = 6,
    .relative = LIB_TRUE
}
最终以审计后的明确事件契约为准。
1.3 修复滚轮、中键及额外按键丢失
已发现 Windows Console Broker 当前主要提取鼠标左右键，其他信息可能在进入公共事件之前丢失。

同时审计 Console 和 Window 两套输入实现。

要求：
- 支持纵向滚轮。
- 支持横向滚轮，在宿主确实提供时传递。
- 支持鼠标中键。
- 审计额外鼠标按键，优先复用现有通用按钮位。
- 保留按下、维持、释放状态。
- 保留滚轮方向、增量及高分辨率滚轮的有效信息。
- 明确公共滚轮单位。
- 不得将滚轮信息编码为鼠标移动或普通按钮。
- 检查事件合并是否错误吞掉滚轮、按键变化或释放事件。
- 检查失焦、捕获释放、输入源切换后是否遗留按键状态。
底层公共 KVM 应能表达完整输入事实。具体模拟机器是否消费中键、滚轮和其他按钮，仍由机器设备实现自行决定。

不要求为不支持这些能力的历史鼠标设备增加新功能。
1.4 修复 Console 重复设置光标位置
重点审计：
src/lib/console-broker/win32/output.c
当前已知问题为可见光标在每次画面提交时可能重复执行：
SetConsoleCursorPosition(...)
Windows ConHost 重复定位相同位置会重置打字光标闪烁周期，导致持续画面更新期间光标看起来僵硬、不正常闪烁。

NTVDM64 中已有对应的真实复现及修复经验，可只读参考：
O:\repos.hobby\ntvdm64\src\ntcon-exe\surface.inc
frontend_session_project_text()
要求：
- 仅在实际宿主坐标发生变化时重新定位光标。
- 正确保留光标形状、显隐及位置变化。
- 不得通过缓存整屏、过滤画面发布或简单跳过全部光标更新来掩盖问题。
- 优先复用当前帧已有的宿主 Console 信息，避免额外系统调用。
- 验证非零视口偏移、画面尺寸变化和视口受限场景。
- 核实当前从原点写入的假设是否始终成立，有真实缺陷再修复。
- 保持已有调色板、字符格及尾部清理行为。
1.5 永久回归测试
至少覆盖：
- Console 首次鼠标位置。
- Console 相对和绝对坐标同时有效。
- Console 与 Window 原有相对移动行为。
- 左右中键按下与释放。
- 横向及纵向滚轮。
- 合并移动不丢失按钮和滚轮。
- 输入重置与来源退役。
- 相同光标位置重复提交不重复定位。
- 字符格发生变化但光标位置不变。
- 光标实际位置、形状和显隐变化。
- 非零视口偏移。
优先使用已有单元测试框架及后端 API 调用计数，避免依赖真实前台焦点、人工操作或脆弱的像素采样。
S2：统一 ACK 和 STOP 控制机制，精简 kvm-base 生命周期
2.1 当前问题
现有公共 KVM 已经具有独立的控制队列和画面交换机制：
Control Mailbox     FIFO
Frame Exchange      Latest Wins
Wake                共享唤醒
保持这一设计。

当前还存在以下实现：
KVM_COMPONENT_CONTROL_STOP
KVM_WINDOW_CONTROL_REQUEST_ACK
KVM_EVENT_WINDOW_ACK
KVM_EVENT_SOURCE_RETIRED
component->stopping
mailboxes->closed
Console 独立停止事件
Window 独立停止唤醒
以及普通控制容量为 32、额外为 STOP 预留第 33 个槽位的实现。

重点审计：
src/lib/kvm-base/component.c
src/lib/kvm-base/mailbox.c
src/lib/kvm-base/mailbox_interface.h
src/lib/kvm-base/worker_interface.h
src/lib/kvm-console/worker.c
src/lib/kvm-window/window.c
src/lib/kvm-window/worker.c
src/lib/kvm-window/window_interface.h
src/lib/kvm-types/event_interface.h
要求从零思考整个控制和终止契约，避免简单将已有代码搬到另一份文件中。
2.2 ACK 统一为 kvm-base 公共能力
当前 Window 已经支持 ACK，Console 尚未支持。

建议将：
KVM_WINDOW_CONTROL_REQUEST_ACK
KVM_EVENT_WINDOW_ACK
统一为类似：
KVM_COMPONENT_CONTROL_REQUEST_ACK
KVM_EVENT_ACK
具体命名遵循项目规范。

统一以下职责：
- ACK 请求提交。
- 公共控制队列入队。
- 已提交控制请求的执行顺序。
- 待处理画面消费。
- ACK 事件回送。
- 失败和来源退役时的等待解除。
- 请求生命周期与确认匹配。
Console 和 Window 只负责各自确有差异的画面消费与平台操作。

必须明确现有 ACK 的语义：
- 前序控制操作已处理。
- 按当前契约处理最新待消费画面。
- 普通画面允许合并。
- 不默认承诺物理屏幕已经完成绘制。
- 不得把失败、已解绑或未执行的画面误报为成功。
- 不得把过期 ACK 用于满足下一次请求。
不为 ACK 新增独立消息通道、等待线程、定时轮询或无必要的编号机制。
2.3 深入研究删除 STOP 专用消息
目标是尽可能将 ACK、停止、关闭、退役的公共机制统一到 kvm-base。

重点研究以下模型：
普通 ACK
    ↓
按 FIFO 处理已有控制
    ↓
消费待处理画面
    ↓
发送 ACK
请求销毁
    ↓
关闭新的控制和画面提交
    ↓
唤醒消费者
    ↓
按照既定契约处理剩余工作
    ↓
来源退役
    ↓
join
    ↓
释放资源
尝试消除：
- STOP 专用消息。
- STOP 专用预留槽位。
- STOP 特殊入队代码。
- Console 和 Window 各自重复的 STOP 分派。
- 可以由已有关闭状态直接表达的重复状态。
- 不必要的重复终止唤醒机制。
允许设计更简洁的统一控制模型，例如将正常确认和最终确认纳入相同的控制处理流程。

但不得为了删除 STOP 名称而丢失停止语义。

必须保持：
1. 停止请求不会因普通控制队列满而无法执行。
2. 停止后不允许新控制和画面提交。
3. 正常关闭不会破坏已承诺的控制顺序。
4. 普通唤醒失败时仍然能够可靠退场。
5. 后端异常退出能够解除相关等待。
6. 来源退役事件仍是最终输入生命周期事实。
7. join 完成前不会释放消费者仍在使用的对象。
8. 不产生死锁、忙轮询、重复释放及失效回调。
如果 STOP 消息经过完整审计仍证明有独立必要性，可以保留最小实现，但必须明确说明无法合并的原因、对应调用链及替代设计的实际成本。
2.4 永久回归测试
至少覆盖：
- Console 和 Window 正常 ACK。
- 前序控制完成后 ACK。
- 待处理画面与 ACK 的顺序。
- 连续 ACK。
- 控制队列满时关闭。
- 空闲等待期间关闭。
- 正在发布画面时关闭。
- 后端异常退役。
- 唤醒失败后的可靠清理。
- 不再接受关闭后的新请求。
- 不发生过期 ACK、重复退役和资源泄漏。
尽可能复用现有测试，不增加庞大的测试辅助架构。
S3：拆分 emulator/ui，建立可独立复用的 KVM 组件
3.1 目标架构
当前 emulator/ui 混合承担：
- 模拟器 Monitor。
- Cooked Console。
- 用户界面模式选择。
- Console / Window 切换。
- 热键。
- 全屏。
- 鼠标捕获。
- 画面发布。
- 输入分派。
- 部分模拟器运行策略。
要求按照职责重新设计并拆分为：
src/emulator/control
src/emulator/kvm
src/emulator/session
原 emulator/ui 在完成迁移后删除，不保留旧实现、兼容包装或双路径。
3.2 emulator/control
负责模拟器自有的交互控制能力：
- Monitor 逻辑 Console。
- Cooked 行输入。
- Monitor 输入请求及取消。
- 命令行文本输出。
- 控制台提示及交互事件。
- 与现有命令执行机制衔接。
不负责：
- Window。
- 客户机画面渲染。
- 全屏。
- 鼠标捕获。
- 虚拟机设备实现。
- 决定当前应该显示哪一套界面。
如果已有其他组件已经承担命令解释和执行职责，继续复用，禁止重新实现。
3.3 emulator/kvm
这是本次重构最重要的公共成果。

该组件必须能够被 SoftPC、NXVM、NTVDM64 独立采用。

负责：
- KVM Console 和 KVM Window 的创建、使用与销毁。
- 用户选择的 Console / Window 界面状态。
- 用户选择的全屏及窗口状态。
- CAI 界面切换。
- CAF 全屏切换。
- 鼠标捕获与释放。
- 已有热键及其通用交互机制。
- 文本帧和图形帧发布。
- 键盘及鼠标事件传递。
- 画面来源变化及必要重绘。
- 通用 KVM 控制及 ACK。
- 窗口关闭、恢复、标题和尺寸等通用交互。
不得依赖：
emulator/session
emulator/control
emulator/machine
emulator/product
具体 CPU
具体 VGA
具体虚拟机
具体客户机操作系统
NTVDM64 产品协议
不得要求使用者必须创建 Monitor、模拟器 Session 或虚拟机实例。

外部程序应当能够仅采用：
lib/types
lib/base
lib/console
lib/console-broker
lib/kvm-types
lib/kvm-base
lib/kvm-console
lib/kvm-window
emulator/kvm
即可完成 KVM 前端运行。

保持公共接口的平台无关性，禁止出现：
HANDLE
HWND
INPUT_RECORD
CHAR_INFO
CONSOLE_SCREEN_BUFFER_INFO
其他 Windows 专有类型
不得通过 void *native_event、void *native_handle 等不透明参数变相泄漏平台协议。

已有符合规范的通用上下文指针和对象封装不受影响。
3.4 emulator/session
Session 继续作为模拟器产品运行策略的权威，负责：
- 虚拟机运行、暂停、恢复和退出。
- Monitor 与客户机 Console 的选择。
- Console Broker 绑定和解绑协调。
- Control Console 与 KVM Console 的切换。
- 客户机尚未提供首帧时的行为。
- 图形模式下的界面选择策略。
- Console 和 Window 同时存在时的输入来源策略。
- 模拟器状态与前端交互之间的协调。
特别注意当前 SoftPC 已经存在的行为：
- 图形 Window 可以与 Raw Console 同时存在。
- Console 仍可以处理键盘和热键。
- 图形 Window 独占客户机鼠标。
这些属于 Session 的产品策略。

公共 KVM 必须支持上层作出相应选择，但不得自行假定所有使用者具有相同的模拟器交互需求。

NTVDM64 后续不会导入 emulator/session 和 emulator/control，由 NTCON 自行承担其产品会话协调。
3.5 Console Broker 所有权
审计并统一 Console Broker 的创建、绑定和销毁职责。

目标：
                 emulator/session
                    │       │
                    ▼       ▼
                control    kvm
                    │       │
                    ▼       ▼
                  console console
                     ╲     ╱
                  console-broker
要求：
- 同一个宿主 Console 只有一个实际输入读取权威。
- 不允许 Control 和 KVM 各自独立争抢同一个宿主 Console。
- 保持已存在 Console 的正常接管与恢复。
- 保持独立 Raw 屏幕缓冲区的能力。
- 保持输入模式、活动缓冲区及必要宿主状态恢复。
- 审计切换时的输入清空行为，区分必要的输入取消与无条件丢弃有效输入。
- 不增加 NTVDM64 专用的 Console 所有权模式。
- 不要求公共组件了解宿主 Console 是由哪个产品进程创建的。
3.6 保持现有文本帧契约
现有 SoftPC 已采用：
kvm_text_frame
    ├─ kvm_console_text_frame
    └─ kvm_window_text_frame
继续沿用。

当前阶段：
- 不主动新增 Unicode 文本帧类型。
- 不新增 Windows 原生屏幕缓冲区接口。
- 不主动重新设计已有 VGA 字形、字体库、调色板和光标表达。
- 保持图形帧表示。
- 保持事件驱动和最新帧合并机制。
- 不新增固定刷新周期。
- 不为 NTVDM64 增加 Console API 解释器。
NTVDM64 的 Write、Fill、Scroll、Read 等操作由 NTCON 自行处理，并在产品层转换成公共 KVM 文本帧。

只有发现确切的公共表达缺陷，才提出必要的平台无关扩展。
3.7 独立复用验证
必须通过程序化测试证明 emulator/kvm 可以脱离完整模拟器运行。

至少建立一个最小测试消费者，验证：
- 无 Monitor。
- 无完整 Session。
- 无 CPU 和设备模拟器。
- 创建 KVM 前端。
- 发布文本帧。
- 发布图形帧。
- Console / Window 切换。
- 全屏切换。
- 鼠标捕获与释放。
- 接收输入事件。
- 用户关闭窗口。
- ACK 和组件销毁。
- 解除画面来源后重新绑定。
- 无资源残留。
必须验证构建和链接依赖闭包，避免仅在头文件层面解耦，实际链接时仍依赖完整 emulator。

该消费者属于正式测试，不得进入生产代码。
四、目标架构汇总
SoftPC / NXVM                         NTVDM64
──────────────────────────            ──────────────────

emulator/session                      NTCON
    │                                     │
    ├── emulator/control                  ├── NTSRV 控制
    │        │                            ├── Worker I/O
    │        │                            ├── 逻辑屏幕
    │        │                            └── 帧生成
    │        │                                 │
    └─────┐  │                       ┌─────────┘
          ▼  │                       ▼
       emulator/kvm（公共组件）
          │  │
    ┌─────┴──┴──────────┐
    ▼                   ▼
kvm-window         kvm-console
    │                   │
    ├──── kvm-base ─────┤
    ├──── kvm-types ────┤
    │                   ▼
    │                console
    │                   │
    │             console-broker
    │                   │
    └─────────┬─────────┘
              ▼
          OS Backend
最终保证三个项目能够共享相同的公共 KVM 交互机制，同时各自掌握自己的产品生命周期和用户交互策略。
五、规模与性能要求
当前预研规模仅作为挑战参考。
工作项	预计生产代码净变化
鼠标输入补齐	+15～40
光标缺陷修复	+3～10
ACK 公共化	+10～25
消除 STOP 特殊实现	−15～35
UI 拆分及 Session 重组	−50～+50
目标如下：
- 尽最大努力使生产代码总量下降。
- 不得为了数字而压缩可读性、删除必要功能或转移复杂度。
- 新增代码必须对应真实功能缺口或明确的架构收益。
- 保持既有输入响应速度和画面更新性能。
- 不增加空闲 CPU 开销。
- 不增加不必要的画面复制。
- 不新增常驻线程或轮询机制。
- 不因公共化而引入额外固定帧延迟。
- 测试代码规模与生产代码分别统计。
每轮汇报：
1. 各组件原始规模、当前规模和净变化。
2. 整个项目生产代码净变化。
3. 已删除的重复职责和状态。
4. 公共接口变化及上下游影响。
5. 实际测试和性能结果。
6. 尚未验证的兼容性边界。
六、执行流程
第一阶段采用多 agent 并行只读审计，建议分为以下方向：
- Agent A：鼠标事件、键盘输入及平台后端。
- Agent B：ACK、STOP、Mailbox、线程退出和失败处理。
- Agent C：emulator/ui、control、session 和 kvm 职责拆分。
- Agent D：SoftPC、NXVM、NTVDM64 实际生产消费者及公共依赖闭包。
主会话负责统一架构设计、消除方案冲突和最终审计。

先向我提交：
1. 当前真实调用链和职责边界。
2. 每项已确认的缺陷及其复现依据。
3. 公共 API 修改清单。
4. STOP 专用消息是否可以删除的明确结论。
5. ACK 最小统一方案。
6. emulator/ui 拆分后的目录、接口和依赖关系。
7. 预计代码规模变化。
8. 永久回归测试计划。
9. 对 NXVM 和 NTVDM64 同步采用的影响。
先完成审计和设计，等待批准后再实施。

批准后按照上述顺序连续执行，完整验证现有 SoftPC 产品能力，并按照仓库治理要求完成正式构建、测试、发布、提交和推送。

最终交付时，提供一份明确的公共组件同步清单以及固定提交号，供 NXVM 和 NTVDM64 原样同步采用。
```

## P36–P42 coverage ledger

Freeze ee6b49ee Lib and KVM production and tests, their component graphs, fixture users and affected outer callers. P36 checks configured unit targets, direct and indirect edges. P37 resolves Broker fixture ownership. P38 checks metadata against retained frames for every generation. P39 traces create, restore and retirement. P40 maps equivalent assertions and preserves failure injection. P41 reviews native messages, geometry, input, presentation and lifetime. P42 checks every owner via manifests, rules, independent ten-directory tests and global delivery. For each group record correction or retention and proof. No Linux enablement, peer writes, mirror changes or Emulator redesign. Completion requires full coverage, eight-part review, verified publication and remote, then owner acceptance.

### Decisions and regression map

- **P36**. In isolated configured projects Types linked Base and Storage, Base linked Broker, MIDI linked Storage and Console linked Broker without rejection. KVM Base to Window or Lib Console already failed. All seven now fail. Both suites share one source and link walk, rooted at each consumer, stopping at production leaves. Resolve aliases, helper exports, object references, mixed sources and direct production sources. Keep one owner map per package. Unknown unit sources and ownerless executables fail. Integration drivers can join leaves but cannot hide a unit source. Positive controls include same-owner and inward dependencies. The tests exercise actual target names inside conditional and LINK_ONLY expressions, not arbitrary dynamically constructed target names. No change to production edges.
- **P37**. Select A. Lib registers one OBJECT with the same assertions enabled as the driver, compiling display.c once even for standalone KVM. Only the Broker display integration may link it. Target aliases, wrong driver and foreign source probes exercise the configured gate. Header permission remains independently checked. Whitespace no longer defines authorization. B retained direct foreign compilation and needed a second ownership rule. C would move either native white-box injection or the real cross-leaf handoff out of its owner. No new executable or source copy. Fixture changes still recompile one object and relink one driver.
- **P38**. Machine initializes generation at zero and increments on start and restore without skipping zero. Presentation queries it before first capture. Original initialized and invalidated queries for zero returned metadata while copy failed. Use NONE/TEXT/GRAPHICS instead of the boolean in the same 36-byte i686 Publisher. This keeps zero valid, retains the monotonic sequence across invalidation and skips zero on sequence wrap. Keep the existing frame lock and exchange ownership. Update Machine's incorrect initial expectation to check unchanged outputs. Real exchange probes covered empty, stale, failed publication, wrapped sequence and valid zero. A separate 100000 publish/100000 read race invalidated every 16 writes. All 25514 stable sequence samples agreed with copied pixels. No claim of atomicity across different sequences.
- **P39**. Select caller teardown. Forced rejection followed by immediate create reproduced the stale non-null short circuit. No production retry before destruction was found. Fresh mailbox capacity is available, retirement can close admission and accepted wake failure is asynchronous. Presentation action failure exits through Session cleanup. A second rollback owner or a new creation option would duplicate that lifecycle. Test rejection, exact destruction count, preference restoration on recreation, stale identity, viewport and CAF. No guest state change.
- **P40**. The peak rendering function belonged to the damage/mouse test. Move cursor rectangles to Geometry, covering 25 rows at explicit and default heights, 16 scanline starts, scaled, clipped, invalid, maximum and split spans. Replace computed 2×2 glyph expectations with independent rows of 16 pixels. Retain font banks, 256 attributes, cursor rendering and damage. Console fills unused capacity with distinct glyphs then copies active rows for four extents. Its Unicode mapping, Broker Win32 fault injection, logical Console generation and Window rasterization have different observers. Preserve their fixtures, process isolation and all failures. No fixture C/H changes.
- **P41**. Select A. Both key transitions check running once in the existing native adapter before querying modifiers. Stopped input returns rejected, never unmapped. Only unmapped keydown translates. WM_INPUT reaches the common default cleanup exactly once. B moving admission below native conversion could call GetKeyState on stopped workers. C splitting the dispatch would add forwarding without changing ownership. No additional host calls, files, protocol, locks or threads. Keep management (24), raw motion (23), resize, frame consume and hotkey transition (21 each). Native focus return values, clip ownership, desktop coordinate changes, nested resize/paint, FIFO drain and worker join failures remain distinct. Root retains scaling, frozen policy, cursor and frame decisions. Linux unchanged.

### P42 eight-part review

1. Six alternating baseline/final process runs per case. Median milliseconds for Publisher 17.5/19, Console retirement 23/23, geometry 12/13, frame damage 1090.5/1092.5, capture 21/21 and keyboard lifetime 19/18.5. These include process startup. No guest or frame throughput claim.
2. For column-one C definitions in Lib and KVM C/H strip comments and literals, balance bodies including single-line definitions, count entry, if/for/while/case, short circuits and ternaries separately per definition. Production 553 functions unchanged, CC 2434 to 2435, peak 28 to 26. Publisher +2, Window −1. Tests 600 to 601, CC 2604 to 2599, peak 38 to 31. Publisher +2, Session +3, Console −2, Window −8 including geometry. Rendering 38 to 18.
3. No production or test C/H file split. Shared target traversal owns mechanics. Lib and KVM retain policy. No public operation added. Publisher's exposed field changed, consumers rebuild together.
4. Relative to ee6b49ee production 132 files +13/−13 (11051 lines), Lib and KVM tests 84 files +135/−92 (12879 lines), outer Machine test +5/−4. CMake +195/−63 including self-tests and one new shared checker, manifests separate. P38 production +9/−8 and tests +19/−7 including Machine. P39 tests +19/−4. P40 tests +102/−85. P41 production +4/−5.
5. Rechecked both manifests and inward edges from Types through Base, Console, Broker, Storage, PCM and MIDI, then KVM Types, Base, Console, Window and Session. No peer build input. NXVM ca45c386a still uses its earlier UI Publisher and needs the same zero-generation test change at adoption. NTVDM64 7a4397cfec has no matching Publisher/Session caller. Neither peer was built or changed.
6. Fresh ten-directory Release Ninja builds passed before and after, 94 test executables each, 131 units and five integrations including four desktop and one native audio. Baseline 41.68 s and final 16.46 s, heavily affected by standalone frontend compiler cache warmth.
7. Parallel isolated probes followed by one shared delivery. Three sets of ten registrations averaged 47.637/41.956/43.569 ms before and 32.235/34.595/39.831 ms after for both packages. Load dependency rules once per directory. Warm standalone configure medians 0.912/0.856 s. These measurements do not establish a general speedup.
8. Source and test driver permissions remain separate. Same target assertions for the fixture and executable, same transition guard on press and release, same metadata availability for all generations. No platform policy moved to Linux, no guest or mirror change.

Full global delivery with CMake and CTest 4.4.1. Configure 1.754 s, cached build 10.939 s, timestamp rebuild 1.829 s, dual publication 1.253 s, tests 38.701 s. Technical total 54.476 s. All 20 checks, 203 units and 20 integrations passed. Product stamp Dec 22 2026 23:34:04. Both copies SHA-256 8FBE1E994DAEB636149C0696F81F4F2C24F52A9EEDC67D7D02F758132C0BB690. Keep both INIs and guest media unchanged.

## P43–P47 scope

Freeze 18ef76ed component identity, failure sinks, Window controls, Session lifetime and shared test links. Review each owner and its callers, correct proven redundancy and test gaps, retain OS and async errors. Require wrap, sink and link probes, independent imports and full delivery. Keep startup presentation separate. No private input synthesis, guest or peer changes.

### P43–P47 results

- P43 keeps relaxed CAS and permanent zero exhaustion. Unsigned increment after MAX needs no conditional or conversion. Both creation sites reject missing callbacks per worker contract. Six direct white-box callers also supply them. Keep success filtering and first-failure CAS. Seven focused tests passed. Eight workers issued 262144 unique identities through MAX, then 1000 rejections left outputs unchanged.
- P44 uses the initial member conversion already used for ACK. Common admission rejects null handles without taking a member address. Title validation precedes copying. Session release requires a live session like title and freeze. Replace the artificial null session call in the outer test with an owned no-window test and verify four null Window commands.
- P45 configured Types tests originally accepted Storage via INTERFACE_SOURCES and integration sources via object and interface helpers. All three now fail. Same-owner and genuine integration consumers pass. Reuse the direct and exported source walk, retaining the Broker driver and legitimate Window retirement fixture.
- P46 records destroy-before-retry after a failed fullscreen submission. Keep the Lib-owned Broker fixture registration beside shared assertion setup. Moving it into a separate Broker build file needs another cross-package script permission and path while standalone KVM must still construct it without registering Lib tests.
- P47 eight checks. No extra synchronization or performance claim. Lib/KVM C/H 11051 to 11045 (+9/−15), 553 functions, CC 2435 to 2430, peak 26. Same file and thread owners, no redundant checks or new public functions. No reverse links. Tests +6/−1 with 601 functions, CC 2599 peak 31, outer test −1. Gate and probes +20/−3. Parallel research, isolated import 136/136 in 19.77 s and global 20 checks, 203 units and 20 integrations in 37.53 s. Configuration 1.523 s, cached build 7.358 s, timestamp rebuild 1.876 s and publication 1.278 s. Both EXEs 5146FF695AD966D11B20626DB46608DD98DF68818DB38007528EBBB68CCEE0CA, Dec 22 2026 23:49:03. Symmetric leaf admission and existing platform ownership retained. No peer or Linux change.

## P48–P50 startup preferences

Freeze 14013b16 Session constructors, UI bindings and SoftPC INI consumers. P48 gives KVM sole mutable display and fullscreen ownership. P49 passes creation values via Emulator and PC composition. P50 exposes opt-in startup fullscreen in SoftPC. Keep Monitor available before guest start, process defaults and snapshot independence. Verify all constructors, first event and frame, FIFO, identity, recreation, teardown, real desktop, standalone import and full delivery. No peer or guest changes.

P48 removes duplicate fields and owns both choices in the Session copy. The enum lives in KVM Types. CAF commits on successful enqueue only. No new lifecycle, function, synchronization or platform branch. KVM C/H +15/−13, shared Lib and KVM CC unchanged at 2430 (553 functions, peak 26). Tests +26, CC +8 to 2607, peak 31. Real Window creation, capture, first CAF and recreation covered alongside independent selection and preference. Ten-directory test 136/136 in 28.29 s. Full 243/243 (20 checks, 203 units, 20 integrations), 1.959/22.763/1.889/1.242/45.563 s for configure/build/rebuild/publish/tests. Both EXEs 4F118F25A57FD14FA82B912C6C31FAE4EFB1A10E866E97063878622F3BF6D675, Dec 22 2026 23:55:30. Parallel review separated outer bindings from KVM delivery.

### P49–P50 delivery and eight checks

- Runtime and ownership. Emulator keeps six runtime values, dropping the registry and preference copy. No per-frame branch, duplicate state machine or performance claim. The generation is set before first Window input. Failed fullscreen enqueue retains a destroyable Window.
- Complexity and size. Emulator and PC production CC unchanged. Including App product, C/H +49/−19, lexical CC 1104 to 1106 (peak 33). Sharing one strict flag parser reduces app_apply_setting from 23 to 21. Test C/H +41/−2, CC 1196 to 1209 (peak 44 to 49, compound fixture assertions).
- Boundaries, direction and symmetry. No new files or Lib/KVM changes since 2b4ae243. PC composition passes display, full_screen, capture and scaling to Emulator, then KVM Session. No platform-specific logic. Import the ten shared directories together. NXVM products requesting fullscreen must supply KVM_SESSION_WINDOW and full_screen true together, retaining their capture and content policy. No peer build or edits.
- Test ownership. Entry passes both fields. Presentation checks synchronous first event, source, generation and single destruction after failure. App covers both values, defaults, legacy display and bad flags. Isolated real product default, 0 and 1 passed in 4.535/4.414/4.542 s. Monitor first, DOS Console for default and 0. With 1 the first running Window filled the monitor. CAM sent, first CAF restored borders, CAF returned fullscreen, CAI to Console, ignored Console CAF, CAI back fullscreen, pause/resume retained fullscreen. No independent pointer release measurement in this probe.
- Execution. Parallel preparation and separate KVM verification. Fresh ten-directory import 136/136 in 16.85 s. Global 20 checks, 203 units and 20 integrations passed. Configure/build/rebuild/publish/tests 1.578/6.038/1.833/1.230/34.743 s. Dec 22 2026 23:58:46, both published EXEs A580FF19CBC03895016F4C5AE3F0959A20B48ABAA8C30D5F5DEF32889FF085DE.

## P51–P58 construction review

Freeze 2039b46e. Cover each construction contract and its caller in Lib
(Types, Base, PCM/MIDI, Storage, Console, Broker), KVM (Types, Base, both
leaves and Session) and Emulator (Control, Machine, Session and Product).
Review PC and App product consumers, read peer trees only. For each record
a change with owner test, a retained boundary with reason or a deferred
candidate with evidence and receiver. Require a second scan, no unassigned
contract, standalone import, full delivery and eight quality checks.

P51 review PCM and logical Console/Broker admission. P52 check KVM contracts.
P53 measure registry sharing before changing ownership. P54 embed existing
KVM options, P55 unify product configuration, P56 give Session a complete
construction and teardown boundary. P57 guard the contract and P58 repeat
the review. Preserve STOP ordering, generations, asynchronous teardown,
independent input streams, coverage and user settings. No Machine executor
rewrite or peer edit. Temporary work under build/p53 and build/s65 only.


### Findings and second review

- P51. PCM Win32 embeds the existing immutable format and keeps the native
  alignment/range conversion. The stream test mutates the caller's options
  after construction. Broker create and replace share target validation,
  with invalid mode and unchanged binding checks. Keep Console output
  rejection as public behavior. Types, Base, MIDI and Storage take scalar
  inputs or perform real platform conversion. No new options type needed.
- P52. KVM Base requires initialized storage addresses for its two initializers.
  Retain optional registry and nullable ledger semantics used by input tests.
  Window documents automatic capture on the fullscreen/unfrozen transition.
  Console reuses component options. Keep both Types packages free of startup
  policy. Keep KVM Session layout intact. Window titles and frozen state are
  per creation, while display and fullscreen survive leaf replacement.
- P53. Seven alternating x86 GCC -O3 isolated trials with the real matcher,
  six IFMPDT registrations and two matchers. Value versus borrowed registry,
  1,000,000 initializations median 70.038 vs 2.411 ms. One million make/break
  pairs alternating ordinary and deferred keys produced 2,500,000 in both.
  Medians 71.378 vs 67.891 ms, ranges 60.531–90.981 and 65.326–74.592 ms.
  No reliable event throughput win. Session options stay 2360 bytes. Borrowing
  from stable Session tables saves 1152 bytes per matcher but cannot cover
  standalone leaves receiving temporary options. Keep owned matcher copies,
  independent pressed state and deferred-entry lifetime. No second mode.
- P54–P56. Embed the existing Session contract through PC and Presentation.
  Product configures once, maps initial state and installs machine callbacks
  only after Session creation. Session queues the initial fact before Broker
  input, owns Presentation and destroys it before the queue. Control borrows
  Broker. Machine still shuts down first. Preserve machine mapping and frame
  notification semantics. Session tests cover synchronous first input,
  enqueue failure, rollback and consumed cleanup errors. Product tests cover
  live callback sinks, failed shutdown, unbind and destruction order.
- P57. Repeat scans of src and test for old configure/bind names and copied
  preference declarations found no remaining production copies in Emulator
  or PC. Corpus checks scope PC to the public Session header without a direct
  link. Repository checks reject the four original typed field declarations
  and retired bind entry in outer shared code and verify teardown ownership.
  These checks cover known spellings, not arbitrary semantic equivalents.
- P58. The second pass removed an extra 1156-byte registry from Presentation
  options, leaving the two independently supplied KVM input tables. Test
  distinct registries, status callback removal and first-generation failure.
  SoftPC sets both registries from one PC command provider. NXVM MyNES,
  MyRaidenII and RunOS must merge their two callbacks into configure and
  populate presentation.kvm including both leaf hotkeys. PC consumers use
  ui.kvm. Do not carry callbacks into guest snapshots. Peer comparison only,
  no peer build or modification. No Linux implementation added.

Eight checks. No guest performance claim. Lexical C/H counts use one per
function plus decisions, cases, conditional operators and logical AND/OR.
Lib 6182 lines unchanged, CC 1209 to 1208. KVM 4865 unchanged, 1221 to 1219.
Emulator 3640 to 3580, 867 to 852. Production peaks 20/26/33 unchanged.
Three-package tests 17483 to 17478, CC 3607 to 3576, peak 49 to 47 after
separating first-event failure. All production C/H including callers +103/−175,
tests +192/−193. Existing file owners retained. No new thread or public
forwarder. Matching callbacks, tests, manifests and package direction checked.
Parallel investigation and one coordinated ABI delivery. A stale test counter
and two obsolete integration fixture accesses failed compilation before
correction. First full 243/243. Fresh independent final import 136/136 in
27.57 s, including four desktop and one native audio case.
Final global 20 checks, 203 unit and 20 integration tests passed.
Configure/build/rebuild/publish/tests 1.857/7.691/1.983/1.433/35.678 s.
Both releases Dec 23 2026 00:54:35, SHA-256
14F73691C044F360A621F016893ECDCC190357ADD0C87DA9DBA39CBD1867F7CB.

## P59 Console focus import

Compare all eight ddbfcb80d paths against 9675eb67 and 6bee17a4.
Preserve the peer delta except proven integration requirements. Verify
normal and fullscreen Window startup, graphics status, guest text takeover,
interactive Monitor return and repeated refresh, including asynchronous
completion and failure. No KVM, App behavior, polling, delay or peer edits.
Qualify globally without performance comparison.

### P59 delivery and review

All eight NXVM parent blobs matched 9675eb67. Broker API and both
platform files match ddbfcb80d byte for byte. Linux retains the peer
no-op and was not built. Presentation and its test preserve subsequent
SoftPC composition and lifetime changes. Three manifests reflect local
contents. No peer dependency or KVM change.

RAW activation only binds input. Presentation requests focus after a
successful non-running handoff to the cooked Monitor or the first successful
guest text presentation without a Window. Window startup in either size,
graphics status, and repeated guest text do not request it. OS focus is
best effort. Failed publication does not advance the surface.

The frame fixture observed sequence 5 delivered while Window destruction
was outstanding. The unchanged peer delta marked guest text current too
soon. The presentation fixture failed the second focus request assertion
when replaying that sequence after completion. Keep the surface empty
during retirement until text can take focus. Both fixtures then passed.
Coverage checks requests independently of host foreground policy.

Production C/H +18/-7, tests +29/-5. Lexical complexity totals for Lib
1208 unchanged, Emulator 852 to 859 (peak 33 unchanged), Emulator tests
969 to 972. The existing presentation owner replaces one flag with one
surface value. No new files, upward dependencies, per-refresh OS calls,
polling or performance comparison. Reused two owner fixtures before one
full cached delivery. Configure/build/rebuild/publish/tests took
2.003/4.845/2.116/1.338/39.156 s. All 20 checks, 203 units and 20
integrations passed. Both published binaries match SHA-256
dbf736cb45fd6bb44d830079887d92f7ed350ca1e439e5631b9c3e2e7d197893
(build timestamp Dec 23 2026 01:01:50).

## P60–P65 targeted review

Baseline a5039099. Coordinator owns each decision and proof. Review P60 Session
construction across three repos, P61 matcher pointer contracts, P62 direct and
transitive test sources and links, P63 Broker focus calls, P64 large Window,
PCM, Broker and Console fixtures. Retain with consumer evidence or simplify
with focused tests. P65 requires each row resolved, manifest verification,
standalone ten-directory tests, global full delivery and eight quality checks.
No peer changes or unrelated Emulator work. Stop on coverage loss.

### P60–P65 results

- P60. Searched `rg kvm_window_create` across SoftPC a5039099, NXVM
  888525c3db and NTVDM64 fac6b42dce. Session assembles three stable values
  plus per-create title and freeze. Console already takes component options.
  Nesting the entire Window options would retain transient inputs. Splitting
  it would change the standalone NXVM linear diagnostic and NT console
  controller contract for three assignments. Keep leaf headers private to
  authorized callers, independent input tables, display and fullscreen in
  Session, and the existing failed-restore destruction contract.
- P61. Searched matcher submit, discard, held_key and component emit_to.
  Both leaves require sinks. Component supplies embedded storage and a
  copied event, Window also supplies its own callback. NXVM follows that
  pattern. NT console keyboard supplies an embedded matcher, local event
  and forward callback. All discard calls supply storage. Require these
  inputs explicitly, preserve optional ledger lookup, terminal failure,
  release, replay and registry copies. No new transfer of ownership.
- P62. A configured Ninja unit executable with direct integration source
  passed before and now fails with Mixed unit and integration sources.
  The reciprocal integration driver still configures. Use the registration
  class at the existing traversal. Lib and KVM probes cover both directions
  including aliases, helper sources and outward links. Raw names cover
  non-target links while traversal resolves aliases and objects. Keep both.
  Warm independent configure seconds in alternating pairs, old 1.137,
  1.208, 1.092 and new 1.148, 1.035, 1.029. No speed claim.
- P63. The existing display fixture records window lookup, minimized query,
  optional restore, foreground, active and focus calls. Missing handle ends
  at lookup. Rejection ends without retry. Any implicit request in cooked
  or raw binding fails the exhausted trace. Preserve all host operations.
  Only the fixture substitutes focus APIs. Presentation timing stays covered.
- P64. Reviewed setup, fault isolation and cleanup and compared six-line
  stripped blocks in test/kvm/window, test/lib/audio/pcm, console-broker
  and console. Window already shares init_window_probe across capture,
  sizing and controls in one process. No repeated blocks there or in
  Console or Broker. Two PCM overlaps were signatures and function edges
  around different writable waits and progress simulation. Keep the
  blocking fake separate from the immediate probe. No test split or removal.
- P65. Production C/H +3/-4, 132 files, 11049 lines and 555 functions.
  Lexical CC delta from a5039099 is -4 (submit 9 to 6, discard 2 to 1),
  total 2423, peak 26. Test C/H +36/-2, 84 files, 12951 lines, 602
  functions, CC +2 to 2609, peak 31. Counts use source decisions inside
  functions, excluding macro expansion. Test CMake +15/-1. No new target,
  dependency edge, platform implementation, runtime state or product ABI.
  Paired Lib and KVM checks share one rule. No guest performance claim.

Independent ten-directory build first caught an unclassified synthetic
KVM integration probe. Labelled it and the authorized display probe,
added the direct negative and reran 136/136 (131 unit, 5 integration,
28.63 s). Final import contents rechecked bytewise. Global cached
configure/build/rebuild/publish/tests 2.136/20.646/2.250/1.799/48.738 s,
20 gates, 203 units and 20 integrations passed. Both binaries Dec 23 2026
08:04:35, SHA-256
ba60e4d8f49f58cb81db8f4420e7be079d68ced9de56da33559b57105560c724.
Peers checked statically only. Windows x86 qualification only.

## P66–P68 admission

Baseline eb237ba1. Coordinator reviews and releases each production change.
P66 covers host double clicks in Console and Window, including all five
buttons, capture, merging, reset and source retirement. P67 covers resize
invalidation, latest frame redraw, viewport, cursor, clipping, feedback
and unbinding. Require focused owner tests, independent Lib/KVM import,
full cached build, dual release and global regression for each.
P68 compares A current, B shared eight-byte, C compact font mapping and
D publisher redesign in isolation only. Inspect three consumer trees,
four sizes, costs and limits. No peer edits, production text changes or
new dependency. Keep product semantics and VGA precision.

### P66

Win32 owns class registration and native message decoding. Both event
contracts use a transient double_click flag. Console reports only the full
held mask, so a multi-button record cannot identify a specific trigger.
Window treats each client double-click as a down through the same capture
and motion-flush path. No added timer, persistent state or guest dispatch.
Search of mouse.buttons and emit_mouse covered both producers, queued
motion, resets and Session drag cleanup. Five-button reader and Window
tests, loss of focus, source reset and actual class registration covered.
Recompile peer consumers together. IA32 raw record 20 to 24 bytes, Console
event 1036 and KVM input 80 unchanged. No new allocation or dependency.

Lib/KVM C/H +10/+14 net, tests +5/+13. Function-body lexical decisions
+0/+4 (four message cases), peaks 20/26 unchanged. Test deltas +4/+11,
peaks 31/35 including assertion conditions. Same owners and fixtures.
Independent four-directory Windows run 90/90 in 38.57 s. Global 243/243
(20 checks, 203 unit, 20 integration). Configure/build/rebuild/publish/test
2.527/57.371/3.668/2.181/61.946 s. Concurrent experiments make this a
qualification timing only. No input throughput claim. Both releases
eb7a8df4cec45f7fd84e9e19a093e399f891c7ab624c33c07852c9dbdcca585b.

### P67

On 383a0bf4 the RAW reader ignored buffer resize. Native backing reuse can
survive a host content loss with identical logical geometry. The reader
cannot take the output lock because binding replacement joins it under
that lock. A per-binding atomic i32 coalesces resize until a valid write
consumes it before geometry query. The root constructs generation-tagged
control events at one site. Console redraw follows activation's latest
frame and notify path. No input reset, guest work, extra queue, new lock,
timer, buffer or focus call. Both desktop peers can consume this as-is.
Keep origin-based full backing, scrolled viewport, palette and cursor
rules. Rejected or ineffective required growth still returns IO_ERROR.

Searched activation, redraw, previous_columns/rows, cells_unchanged and
all reader controls. Negative probes removing resize detection, cache
invalidation and redraw reception each failed the matching owner test.
An attempted direct platform event selection failed the platform gate.
The final mapping stays at root. The Broker white-box fixture includes
real input delivery alongside lease logic. Final tests cover generation,
empty/retired, pending newer, coalesced and unchanged-cursor paths.
Isolated Windows Console used a single 80x25 publication, overwrote
cell zero before five actual backing resizes (120x31/32), read back A
each time and retained a manually overwritten sentinel for 500 ms when
idle. No live Windows Terminal claim.

Production +38/-12 across 11 C/H files, tests +42/-6 across four.
Lib/KVM net +25/+1 lines and function CC +6/+1 (peaks 20/26).
Tests +25/+11 lines, CC +5/+1 (peaks 33/35). No new package edges.
Reused four-directory fixture cache. Independent 90/90 in 24.76 s,
global 243/243 (20 checks, 203 units, 20 integrations), stages
1.648/15.557/2.053/1.474/43.197 s. Both x86 publications
f93c40a1a76e2b213e92085a4d4ff336c8980b3579e127364228046753541d66.

### P68

[Text publication study](../etc/evidence/softpc/t106-s65-text-study.md)
records four isolated designs, consumer and lifecycle evidence, native
probes, cost estimates and rollout conditions. Keep production text at
04b3ab52. Prefer a compact font-backed prototype for subsequent validation.

## S65 compact text migration

P69 defines the tagged cell and optional font. P70 consolidates production
and validation. P71 binds independent readers to one publication. P72
qualifies bitmap rasterization and gates the entire isolated candidate on
full-frame results. P73 and P74 cover native Console and Window output.
P75 evaluates cursor-only reuse separately. P76 reviews peer adoption,
quality, standalone closure and full delivery. Peer worktrees stay read-only.

### P69–P76 qualification

Authorized on 4da0197b. A single cutover keeps the changed fill ABI,
the two readers, all consumers and their test contracts buildable together.
The [P68 study](../etc/evidence/softpc/t106-s65-text-study.md) remains historical.

#### Performance and memory

Isolated 32-bit MinGW GCC -O3, nine alternating old/new runs per size.
Synthetic VGA fill uses 16 scanlines, rotating 512 banked references,
changing attributes and underline. Three warmups then floor(230000 / cells)
frames per sample. Each iteration uses the production publisher, validation,
both take/finish paths, Window raster on a retained surface and Console cell
projection to a memory sink. Cursor-only keeps symbols fixed and advances
the cursor. Compared final pixels, Console output cells and damage storage
byte for byte for all eight cases. Times are microseconds per frame,
median with min–max. No desktop scheduling, actual guest instruction timing
or host paint latency is inferred from this benchmark.

| Size | Full A | Full final | Cursor A | Cursor final |
|---|---|---|---|---|
| 80×25 | 849 (741–946) | 482 (418–709) | 324 (306–479) | 26 (21–33) |
| 80×50 | 1693 (1406–1813) | 948 (848–1124) | 689 (605–842) | 37 (36–57) |
| 120×40 | 1777 (1662–2187) | 1127 (1011–1323) | 765 (730–943) | 44 (42–64) |
| 160×96 | 4909 (4692–6222) | 3653 (3208–7216) | 2542 (2282–2765) | 152 (119–186) |

P72 compares changed endpoints of each eight-pixel scan. Without P75,
full medians improved by 37–47% in the first paired run, but unchanged
160×96 cost 2903 vs 2522. P75 compared Window reuse with C alone.
Full medians with/without reuse were 416/418, 828/823, 1002/1040 and
3275/3387. Repeated payloads took 23/335, 35/707, 43/811 and 119/2664.
Use the displayed pin only with a valid matching surface. Cursor overlay
still advances. Avoid an extra Console prepass. In 15 alternating x86
projection trials the full 80×25 median rose from 5.43 to 7.99 with
whole-payload comparison and 5.20 to 6.26 with prefix skipping. Both
variants saved cursor work but lost on full changes. Keep comparison
during projection so map changes and host rebinds remain observable.

Per VGA publication, excluding headers, 10N + 17408 bytes becomes
4N + 17408 for N allocated cells. At 80×25 this saves 12000 bytes.
Six fully occupied slots can cost 152448 bytes versus 149632 across
the old two four-slot pools at that size. Slots are lazy, not preallocated.
The independent status page needs no font. A direct-text Window adds a
lazy 512×height RGB mask strip (32 KiB at height 16). Console retains
four bytes per projected cell.

#### Quality and integration

- Complexity. Same lexical function scan before/after on changed C/H,
  one per function plus if, for, while, case, ternary and logical decisions.
  Production 884→964, peak 26 unchanged. Tests 2482→2533, peak 48→47.
  Split the initial CC 23 validator into frame 12 and row 9. Window text
  rises 9→17 for mixed strips and bitmap raster, equality costs 12.
- Component boundaries. Types holds values. Base owns packing, validation
  and opaque slot sharing with one private pair header. Window chooses
  run extents and palette, Win32 supplies a clipped GDI mask. Console
  uses Lib Console projection. Machine fills once without leaf rendering.
- Simplicity. Git numstat vs 4da0197b on changed C/H, excluding manifests,
  prose and artifacts, production 28 files +561/−315, tests 31 +787/−592.
  The second guest fill, allocation and validation disappear. Independent
  status remains necessary while the other reader shows graphics. No
  revision counters, dirty protocol, new workers or guest-specific paths.
- Dependencies. Independent ten-directory build with a minimal parent,
  matching source/test manifests and real dependency gates. No external
  source, runtime or validation dependency. No XP or template edits.
- Test ownership. Base tests all scalar values, surrogates, glyph and
  attribute combinations, wide-pair failures, both stalled orders, stale
  frames, allocation failures and shared identity. Separate three-thread
  stress reached 100000 publications with both readers. Window exercises
  native mixed text across a strip boundary, secondary bank, injected
  flush failure and full retry. Console tests projection, map changes,
  native UTF-16 readback and clipping. Independent native probe verified
  2000 cells. VGA producer, runtime boot and snapshot consumers stay in
  product tests. Host glyph fallback and complex shaping remain limited.
- Execution. Parallel isolated work initially found stale five-byte
  assertions, the previous fill arity, an unfinished native link and
  manifest skew while edits continued. Rebuilt after freezing inputs,
  reran all standalone tests and qualified the global product. After
  validator simplification repeated the benchmark, fresh ten-directory
  build and full delivery. No failures counted as passes.
- Symmetry. Both leaves use the same immutable text, optional font and
  lifetime. Both prepare calls take a final with_font argument. Only
  Console uses maps. Only Window uses bitmap data. No Linux implementation
  added. Existing ACK, STOP and graphics ownership remain independent.

#### Peer handoff

Read-only NXVM 4aa0afa08a and NTVDM64 fac6b42dce. Import source and test
packages together. NXVM x86 machine should preserve padded stride, glyph
height, font selection, both maps and cursor conversion while dropping its
second fill. RunOS must update the pipe reader for tagged symbols and keep
Mode 3 pixel output. MyNES can emit direct ASCII without a font. Raiden
needs the reduced fill signature only. NT Console should preserve both
banks, split cursor and underline. NT Window's upstream CP437 conversion
must change before arbitrary native scalars can survive its transport.
Neither peer was modified or built.

#### Delivery

A preliminary full run passed 243/243 before the final row check split.
Fresh independent shared packages passed 136/136 in 30.38 s.
The final x86 cached configure/build/rebuild/publish/test stages took
1.996/20.017/2.576/1.862/38.016 s. Both timestamp checks and publications
passed with SHA-256 97d367a53379a9fc4aa68af8339c80fcddddaff83ecd83888ee939fc4dadd474.
All 20 checks, 203 units and 20 integrations passed including desktop,
native audio, both CPU VGA fixtures and restart boot. No cases skipped.

### P77 shared exit contract

Owner reopened S65 instead of allocating S66. Audit NXVM T27 S5 at
9fa4d69e0a plus the reviewed working changes. Monitor submission and current
runtime completion must honor exit_requested without requiring STOPPED,
storing an exit latch or dispatching STOP on exit. Keep explicit stop,
stale filtering, initial STOPPED suppression, pause/resume/reset, error and
presentation behavior. No new API, ABI, configuration, polling, threads or
App power policy. Audit Product and Machine teardown before importing.
Verify both sources, no-exit behavior, cleanup failures and thread retirement.
One cached full qualification from Emulator after code completion. Keep
unchanged inner Lib and KVM frozen. No external build or test dependency.

#### Review and proof

- Scope and ownership. Searched src and test for exit_requested,
  emulator_session_run, note_runtime, dispatch_request and shutdown.
  Product Monitor sets exit on exit. The x86 provider reports lifecycle
  and debug outcomes without requesting automatic exit. CCPU exit flags
  control the guest executor only. Open and KVM control handlers have no
  product exit producer. No SoftPC shutdown policy changed.
- Session drops stale runtime events before callback, records completion
  and clears terminal requests. The initial stopped notice stays silent.
  Monitor and runtime now share one exit decision before output, new
  requests and prompt arming. Explicit stop still uses request dispatch.
- Product calls machine shutdown before releasing Session or driver state.
  Machine stops execution, signals terminate and wake, destroys the worker
  via cancellation and platform join, then clears its handle. Failed shutdown
  returns before releasing callbacks. Later destruction sees no live worker.
  Existing composition failure and real worker tests cover these owners.
- Cost and complexity. No new thread, timer, state, API or ABI. One redundant
  stop dispatch removed. No speed claim. Lexical CC (functions plus branches,
  ternaries and short circuits) in session.c stays 165. Peak 25 to 26 from
  the event loop routing both result sources. Test CC 137 to 142, peak 44.
  Git numstat vs ada421cf, production one C file +53/−47, tests two +25/−17.
- Correspondence and symmetry. Session Monitor covers exit without STOP,
  stale generation before current STOPPED and PAUSED exits, initial silence
  and explicit dispatch. Frame covers reset without exit. Reused existing
  tests and kept the real Product/Machine and UI paths. Compared with the
  uncommitted T27 S5 files, session.c and session_monitor_smoke.c match
  byte for byte. First compilation caught an older Window-specific text
  initializer in the peer frame fixture. Preserved the single local unified
  text initializer, then recomputed the affected manifest entries. The
  remaining three production and five test file differences across Emulator
  are the prior text migration. Import with matching KVM and outer adapters.
- Efficiency and validation. The first compilation stopped before publication.
  One successful full delivery from Emulator through x86-debug, x86-ibmpc
  and app-softpc reused unchanged Lib/KVM. Configure, cached builds, dual
  publication and tests took 1.726/2.289/1.986/1.512/24.812 s. Both timestamps
  and published digests verified. Passed 20 checks, 118 units, 15 integrations
  including desktop, native audio and packaged startup. No skipped selections.
  NXVM was read only. Its RunOS shutdown behavior was not tested here.

### P78–P82 Console keyboard delivery

Owner approved one coordinated contract change on b6a183ee. Only affected
shared owners thaw for this delivery. No peer edits. P78 reproduce loss,
P79 preserve records through Lib, P80 select delivery at KVM Console with
one matcher, P81 verify isolation, P82 qualify both trees and publish.
Convergence ledger: one disposition per native key field (edge, repeat,
virtual key, scan, UTF-16 unit, control state), both input sinks, both
keyboard delivery modes, both matcher outcomes, reset and all four RAW /
COOKED replacement combinations. Require a focused witness or documented
unchanged owner for each, independent shared tests and full delivery.

#### P78–P81 input findings

- Searched src/test in SoftPC b6a183ee and read-only NXVM c060f2178b
  and NTVDM64 0d7b5ccd0b for raw_key, base_keyboard_decode, console_input,
  kvm_keyboard_submit_input and matcher_submit. The Win32 Broker projected
  away the original state before matching. Window already uses independent
  physical and character inputs. Keep its normalized path and IFMPDT owners.
- P78 isolated x86 GCC -O2, original reader emit function through Base and
  KVM matcher with a direct sink in place of the Console queue. SPACE scan
  39h with 0020h and 3000h became identical, control 88h/24h both became
  Ctrl, make count 4 expanded, break count 5 became one, orphan break lost.
  Record candidate retained 8/8 inputs. The original matcher and a version
  recognizing only the new tag both failed the pending-repeat assertion.
- P79 Types owns the six raw fields. Broker copies them once. Base keeps
  common decoding under the architecture rule. Its transient adapter also
  represents Window transitions and characters, so it cannot stand in for
  an original Console edge. KVM Console now owns the decoder lifetime.
- P80 normalized is zero/default. Set console_input.keyboard_delivery to
  KVM_CONSOLE_KEYBOARD_RECORD for a record-aware KVM sink. Consume
  KVM_EVENT_KEY_RECORD via data.record, not the normalized matching view.
  Keep the Console lease across worker changes. No worker routing,
  receipt or Peek/Prepend logic in shared code. The same ledger stores
  one entry per unresolved repeat in record mode until the chord resolves
  or input resets. No second matcher, reader or synthetic text.
- P81 hidden Console with retired reader substitute: queued before
  retirement, during reset and after activation for RAW to RAW, RAW to
  COOKED, COOKED to RAW and COOKED to COOKED. Only new-owner keys survived.
  Retain both flushes and cooked cancellation. Existing reset, failure,
  rollback and completed-line tests retained. Broker emit through logical
  Console and KVM delivered two distinct SPACE records with repeat 3 once
  each. This uses injected input, not a live IME or downstream worker.
- First standalone run 135/136 caught an unintended decoder clear on
  mouse motion between a high surrogate and stale reset. Removed it,
  retained the assertion. Both subsequent standalone runs 136/136.

#### P82 quality audit

1. Performance. Warmed x86 probe, six permutations of 4M alternating
   SPACE edges, excluding OS reads and queue transport. Final M edges/s:
   original 15.682/16.122/14.920/14.698/13.900/15.038, normalized
   15.256/14.707/13.215/12.774/14.816/13.473, record
   12.820/11.975/14.448/13.815/13.813/14.822. Medians 14.979/14.090/13.814.
   Default cost increased by about 4 ns per edge. No guest throughput
   claim. Record 16 bytes, Console event 1036, KVM event 80 and matcher
   1172, the latter three unchanged. Pending raw modifiers use existing
   dynamic storage proportional to outstanding records.
2. Complexity. Same source heuristic as preceding reviews (function plus
   branches, cases, boolean operators and ternaries). Lib+KVM production
   2453 to 2467, peak 26 unchanged. Hotkey transition 21 to 13 with make
   matching split out. Test estimate 2529 to 2577, peak 35 unchanged.
3. Boundaries. Zero new files or threads. One native reader, one matcher
   implementation, separate per-source state, product-defined actions.
4. Scale. C/H against b6a183ee production 19 files +162/-87 and tests
   17 files +313/-109. Use existing event union and held storage.
5. Dependencies. Generic values in Types, decode in Base, raw transport
   in Console, delivery in KVM. Session embeds Console options, product
   and presentation reuse component options. No upward link or peer import.
6. Tests. Existing suites extended for Base projection, Broker field
   fidelity, Console reset, both delivery policies, deferred prefixes,
   interleaved mouse input and all owner changes. No removed test target.
7. Execution. Parallel isolated probe, matcher and handoff fixtures.
   First full run 242/243: compact Console stage 14 showed wver instead
   of injected ver. Source of w unconfirmed. Existing package isolation
   TODO retained. Unmodified isolated repeat passed 3/3 in 22.81 s.
8. Symmetry. Both leaves share normalized input and matching. Only
   Console transports original records. Linux test option nesting follows
   Win32. No Linux implementation or validation. In NXVM change six
   non-shared hotkey accesses across RunOS, MyNES and MyRaidenII from
   console_input.hotkeys to console_input.component.hotkeys. NTCON must
   retain one binding and validate its own worker transfer after import.

Standalone ten-directory x86 Release 136/136 (131 unit, 5 integration).
Full rerun 243/243 (20 checks, 203 unit, 20 integration including desktop
and native audio). Configure 1.893 s, cached build 2.647 s, timestamp
rebuild 2.398 s, dual publish 1.674 s, tests 36.265 s. Both EXEs SHA-256
2934e907486e8438a1c45137ec395c75d37693d6fd987ac702cf3cd55793d974.
INI and guest media unchanged. Shared owners refrozen pending acceptance.

### P83–P89 unified key delivery

Owner approved one migration from feb62a2c. P83 peer consumer audit,
P84 Lib contract, P85 KVM leaves, P86 matching, P87 consumers, P88
isolated validation before import, P89 full delivery. Shared edits limited
to this migration, peers read-only. Ledger: Console and Window, physical
and character input, six Console fields, match and replay, repeats, reset,
source retirement, freeze and product projection. Require a test witness
or preserved owner for each, no obsolete event or delivery selection and
successful standalone and repository qualification.

### P89 quality audit

P83 checked SoftPC feb62a2c, NXVM (final read ca966cea5b) and NTVDM64
0d7b5ccd0b. Peers were read-only. P84 retains intact Broker records and
projects both source and decoded fields in Lib. P85 removes the delivery
selector and TEXT and KEY_RECORD events. P86 keeps physical hotkey matching
and prefix replay in KVM. P87 projects guest repeats and character chords
in Emulator Session. Only the receiver chooses an interpretation. No
clipboard reader, product selection or cross-Console forwarding was added.

Consumer notes for an atomic shared import and rebuild:

- SoftPC machine/input.c requires a physical mapping. The two package
  tests inject ver and cls with no VK or scan for letters. This proves
  an existing input contract, not that any particular clipboard or IME
  generates those records. Window translates unmapped transitions only.
- NXVM app-mynes/machine/driver.c and affected controller and linear input
  tests should use a pressed KEY with zero key and nonzero scalar for the
  character tap. Preserve ordinary make/break for physical bindings.
- NTVDM64 ntcon-exe/window_keyboard.c and frontend_window_keyboard_test.c
  should consume scalar-only Window keys once, and use virtual_key,
  source_scan_code, utf16, control_state, repeat_count and pressed for
  Console records before guest projection. Keep its own delivery and buffer
  ownership. Neither peer was built or run here.

P88 qualified the ten standalone directories before import. First builds
caught a missing layout declaration and a test-only space constant. The
Window admission assertion missed the reset on entry to freeze. A make
before freezing is discarded, a frozen prefix keeps denied replay across
unfreeze even on repeat. Both directions and all three flush causes pass.
The first full run passed 242/243. The naming gate rejected the scan
field prefix. Renamed to source_scan_code with the rule unchanged and
repeated isolated verification (136/136, 36.59 s) before final import.

1. Performance. x86 GCC -O2 QPC, three ABBA rounds, 500000 Space down/up
   pairs through Console decode, delivery and matching to a counting sink.
   Single repeat ms before 51.03/58.04/59.07/53.87/51.16/61.29, after
   43.89/52.56/51.72/45.37/49.71/46.50. Repeat 32 before
   414.69/388.65/430.65/353.83/374.71/395.36, after
   42.77/46.28/45.74/47.12/49.95/45.82. Both represent 16.5M guest
   edges at 32, with 1M KVM callbacks after. Excludes Session expansion,
   guest execution and actual paste. Key payload 12 to 28 B, KVM event
   unchanged at 80 B. Separate executable for each implementation.
2. Complexity. Same lexical branch estimate over affected four source
   roots 3317 to 3294, peak 33 unchanged. KVM -41, Base -1, Emulator
   +19, x86-ibmpc unchanged. Test CC 3656 to 3717, peak 47 unchanged
   overall, KVM test peak 35 to 40. More test branches cover record fields,
   repeat and character matrices. No new production state machine.
3. Boundaries. Base exposes the existing layout operation separately from
   the restricted decoder. KVM has no guest synthesis or delivery policy.
4. Scale. Production C/H 19 files +179/-224. Tests 22 files +351/-278.
   One public header added and the obsolete KVM layout fixture retired.
5. Dependencies. Session uses Base through its interface, no leaf or
   external dependency. Removed obsolete adapter grants.
6. Coverage. Decoder and lifetime tests preserve Unicode, U+0020/U+3000,
   modifiers, releases, repeat grouping, resets and source isolation.
   Guest layout tests moved to session_queue_failure with held keys,
   sided modifiers, repeat and rejection matrices. Corpus negative cases
   reject both old event types and delivery selection.
7. Execution. Parallel peer, matcher and option work, then coordinator
   verification of one candidate. No desktop input or clipboard automation
   beyond project tests. Full retry includes both publication checks.
8. Symmetry. Both leaves use KEY. Source metadata is retained when supplied.
   No Linux presenter change. Rebuild consumers together due to ABI changes.

Pre-stage run-14922-32113 passed 243/243 (20 checks, 203 unit, 20 integration,
including six desktop and three native audio). Configure 1.735 s, build
40.093 s, rebuild 2.787 s, publish 1.865 s, tests 37.235 s. Both published
executables matched, configuration and guest media unchanged. All 60
shared paths matched the standalone candidate including the fixture removal.
Shared components refrozen pending owner acceptance.

Staging removed the deleted fixture from the input inventory. Recomputed
both hashes with and without that missing path and qualified again.
An open executable blocked cleanup in run-15396-17768. Owner approved
closing that instance and Publish recovered its committed transaction.
Final run-15631-5222 passed all 243 again. Configure 1.914 s, cached
build 2.449 s, rebuild 2.371 s, double publish 1.687 s and tests
36.191 s (stage sum 44.612 s excluding Git). Both publications matched.
