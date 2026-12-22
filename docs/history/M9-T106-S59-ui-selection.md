# M9 T106 S59 UI selection and fullscreen

Owner accepted and closed P1 through P4 (8284cfc8, 800a4308, e524ac99,
4b40e390). T106 remains open. Shared components are frozen again.

## M9 T106 S59 Packet

| Field | Required record |
| --- | --- |
| Identifier Mode | Continuation |
| Admission And Approval | Owner accepted S58 and admitted S59 with affected shared components unfrozen only for this change. |
| Objective | Give Emulator UI process-wide Console and Window selection through Ctrl+Alt+I. |
| Non-goals | No guest, mirror, user configuration or external repository edits. |
| Reference Baseline | f978e933 |
| Candidate Proposal | [UI selection](#process-wide-console-and-window-selection) |
| Files And ABI Surface | KVM hotkey delivery, Emulator UI and Session, IBM PC and SoftPC composition, commands, tests and documentation. |
| Applicable Rules | Execution, documentation, architecture, source layout and coding rules. |
| Verification | Parallel consumer and input review, lifecycle and desktop tests, full Windows delivery from Lib. |
| Expected Markers | Console on process launch, preference survives guest changes, no synthetic Alt+Enter. |
| Asset Needs | Own build/s59 and delivery runs. Two hours, six GiB, five minutes without progress. Preserve both INIs and media. |
| Reporting Requirements | Seven areas, NXVM migration, limits and timing. |
| Stop Conditions | No regression in guest isolation or input ownership. |
| Exit Criteria | Full qualification, review and push. Await acceptance. |
| Original Owner Request | 好，准入T106 S59，按照方案正式实施，相关公共组件仅限本次整改解冻。采用多agent并行预研，严格落实七项代码质量要求，由emulator/ui独立管理界面选择及初始化，彻底与guest生命周期解耦。仅修改SoftPC，注意NXVM兼容性，老规矩大五件套。 |
| Additional Owner Request | 非常好，接下来准入S59 P2，目标是实现 kvm-window的全屏往返。这里的全屏要求是符合win11的语义，即窗口铺满屏幕、无边框，遮挡任务栏。kvm-window本身需要由合适的接口告诉它要从普通窗口变为全屏，或者从全屏变为普通窗口；而且，变为全屏之后，kvm-window的模式要自动切换为 adaptive; 从全屏返回的话，如果之前窗口化的时候是scale，就要恢复为scale。也就是，全屏状态下要自动忽略kvm-window的scaling mode。建议是kvm-window里面由两个状态flag来定义： full-screen = true/false, scaling-mode = scale/adaptive。对，用Ctrl+Alt+F，仅kvm-window的时候有效（当然了，无论是kvm-console还是kvm-window下，用户按下快捷键，会交给session统一处理，session再交给ui，emulator/ui判定和调用kvm-window设定 full-screen |
| P4 Owner Request | Capture the mouse on fullscreen entry just like a click, hide the host pointer and keep CAM release effective. |
| P3 Owner Request | Align help and dispatch order as I-F-M-P-D-T for emulator, machine and system controls. |
| P2 Follow-up | full-screen下，除了无视 scaling-mode的设定、总是adaptive以外，也无视 keep-mouse-captured-on-unfocus的设定、总是true. kvm-window x text mode -> CAF -> console -> CAF -> still full screen in kvm-window。这个产品行为要记得测试。 |
| P2 Clarification | sorry, 我说错了。我意思是：kvm-console->CAI->kvm-window窗口->CAF->kvm-window全屏->CAI->console->CAF->无效->CAI->kvm-window全屏->CAF->kvm-window窗口。合理吗？ 对啊，emulator/ui是面向用户的kvm状态维护者啊。kvm-console, kvm-window里面只记录当前存活的自己实例的状态。 |
| P2 Scope | 8284cfc8. KVM Window owns borderless monitor placement and effective policy. Types provides SDK names. UI accepts CAF from the current Window via Session. Exercise both policies, release, stale sources, monitor bounds and placement restoration. Use build/s59p2 and full delivery from Lib. No OS display mode changes. |
| Similar-Issue Sweep | Inspect obsolete selection, CAF, help, hotkey repeats, graphics fallback and NXVM adopters. |

## Process-wide Console and Window selection

Prioritize this change before the planned Lib Console review. Limit changes to SoftPC. Review NXVM consumers for compatibility. Keep NXVM and NTVDM64 read-only.

- Emulator UI owns the only preference and initializes it to KVM Console at process startup. App, Product and Session must neither seed nor mirror it. Session supplies guest state and frame facts. UI derives active presenters independently of the stored preference. Ctrl+Alt+I changes that preference between Console and Window. Keep it in the host UI across guest start, stop, reset, pause, resume and snapshot loads. Do not store it in guest state.
- Remove fixed UI selection from the INI and Monitor. Keep console_control=1 and its existing routing semantics. A graphical frame may require a window without changing the preference.
- Retire Ctrl+Alt+F as a synthetic guest Alt+Enter shortcut. Preserve direct guest Alt+Enter. Check help, configuration parsing, product hotkey registration and input delivery.
- Verify both directions, including key repeats and releases. With Window selected, stop and start the guest, reset it and load a snapshot. Check that a text frame still uses Window. Repeat with Console selected across a graphics-to-text transition. Exit and relaunch SoftPC to verify the Console default.

## Acceptance

Trace the current Product to Session display option and remove the redundant selection path. Keep all guest lifecycle transitions independent of the UI choice. Preserve one control path for keyboard selection and avoid a second state in the hotkey handler.

Review all seven [execution areas](../rules/EXECUTION.md) with evidence. Compare matched switching and redraw timings, complexity totals and peaks, file and component ownership, production and test line deltas, dependency direction, behavior-to-test mapping and delivery efficiency. Include repeated toggles, failure handling and a fresh process alongside the guest lifecycle cases. Check NXVM call sites read-only and identify any adoption changes.

## P1 delivery

The product registers Ctrl+Alt+I for release. KVM Base matches the physical
chord, holds its disposition until I is released and emits a single identifier
through the active KVM component. Session consumes the queued event on the
control thread and calls UI before dispatching other actions to the product.
UI initializes its own selection on creation. Session borrows that field and
reconciles UI plans against completed actions. Returning to the cooked reader
rearms the prompt even for text. Existing valid display keys are inert.
Invalid values are still rejected. Both user INIs retain console_control=1.

### Seven-area review

1. Performance. Three fresh overlay package processes with the final candidate
   measured Console to Window in 44, 40, 36 ms and back in 26, 29, 30 ms.
   The observations include fixture polling and DOS prompt detection. There
   was no live switch in the baseline. Matched three-run CTest medians for
   frame copy, damage/mouse and Session frame were 0.02/1.28/0.02 s before
   and 0.03/1.06/0.03 s after. These are process times, not frame latency.
   Package time grew from a 3.00 s median for one static route to 10.97 s
   in full qualification with both routes, save, reset and load exercised.
2. Complexity. Changed C/H before and after, one per function plus if, for,
   while, case, logical operators and ternaries excluding comments and strings.
   Production total 609 to 609, peak 26 unchanged. Matcher transition 23 to
   21 after separating release. Tests 702 to 743, peak 41 to 44 including
   positive and negative command checks. Desktop switching and reload are
   separate checks in the existing package fixture.
3. Ownership. The presentation plan and its test move from Session to UI.
   A redundant private declaration file disappears. KVM has no knowledge of
   the UI action identifier or guest lifecycle.
4. Size. Changed production C/H 20 to 19 files, 2398 to 2375 lines. Tests
   14 to 14 files, 3771 to 3897 lines. No XP or template edits.
5. Layering. Product supplies the chord and help. Session has no saved
   preference or display option. No Machine, BIOS or snapshot fields added.
   NXVM read-only review at adc03da77 found no CAI collision. Adoption needs
   synchronized rebuild, removal of display arguments in IBM PC factories and
   app composition, review of MyNES text routing and MyRaidenII window-only
   configuration, and replacement of RunOS CAF. Independent registries should
   use the same UI identifier and release policy. Positional hotkey initializers
   need the new trailing flag under missing-field warnings. No external builds.
6. Coverage. Hotkey policy checks default repeats, release after modifier
   changes and re-press. Command tests check normal Alt+Enter and CAF key
   delivery and help. Plan and state tests cover both console_control values
   and graphics returning to text. Each package starts in Console despite
   legacy display=window. The full route exercises both input sources, DOS
   input, pause, save, reset, stop, load, resume, debugger and cold restart.
   Snapshot scratch stays in the build package. Shutdown failure tests remain.
7. Execution. Three parallel investigations covered input, product consumers
   and desktop tests. Targeted tests passed 20/20. Full delivery from Lib
   passed three times. Staging deletions changed the file inventory. The
   final staged run-17574-29417 recorded configure 1.402 s, cached build
   1.735 s, timestamp rebuild 1.709 s, dual publish 1.103 s and tests 26.983 s
   (32.932 s excluding Git). Checks 20, unit 193,
   integration 19 including desktop and native audio. Both releases have SHA-256
   28113ca3e9a6c230a018bfb5be8d72285f187deeaa676a04dd5bafb59c2971a6.

## P2 delivery

Owner accepted P1 and assigned Ctrl+Alt+F to host fullscreen. The P1 test
that forwarded ordinary CAF is superseded. Physical Alt+Enter is unchanged.

1. Timing. Three independent package runs observed initial fullscreen
   after 25/29/24 ms and return after Window recreation after 28/29/28 ms.
   Bounds already matched at the first poll following recreation in all
   three. An additional same-instance round trip at a non-default rectangle
   took 31/23/26 ms entering and 33/28/28 ms leaving. These are bounds
   polling intervals, not rendering throughput or shell animation timings.
2. Complexity. P1 counting method across affected C/H. Production 888 to
   912, peak 30 unchanged. Control validation and execution share a single
   dispatch. Tests 1006 to 1072, peak 50 to 51 in the motion fixture.
3. Ownership. UI remembers two independent user choices. Only a successful
   enqueue changes fullscreen intent. The live Window worker owns native
   placement, actual state and its unmodified creation policy. A recreated
   Window has its own placement. Session stores neither choice.
4. Size. Production 15 C/H files, 3257 to 3352 lines. Tests eight C/H files,
   3704 to 3903 lines. Existing fixtures and FIFO only. XP delta zero.
5. Dependencies. PC registers a release action, Session dispatches to UI,
   UI checks live identity and uses the public idempotent Window control.
   Win32 SDK names stay in Types. No new Linux or external implementation.
   NXVM adoption must retire the RunOS private CAF mapping and help.
6. Coverage. The package switches from Console to a text Window, enters
   fullscreen, switches back to Console, inserts CAF inside DOS ver,
   returns to fullscreen and exits to a decorated Window. It checks native
   monitor bounds, client extent, style and same-instance position restoration.
   The fixture covers both policies, negative monitor coordinates, repeated
   requests and failed resize. Focus loss retains capture in fullscreen,
   while native loss, freeze and explicit release still take precedence.
   UI tests include stale events and enqueue failure. No physical second
   monitor or independent taskbar z-order capture was required or measured.
7. Execution. Parallel product, UI and package candidates were reviewed
   together. Isolated an accumulated mock count from destruction cases.
   An earlier desktop repeat stopped at the pre-CAF stage 9 prompt check
   with wrapped Console output. Its cause is unresolved. Assertions stayed
   intact. The revised sequence passed 19 targeted tests and three repeated
   runs of the package, UI and capture tests. Full run-23817-2066 from Lib
   passed 20 checks, 193 unit and 19 integration tests. Configure 2.174 s,
   cached build 2.286 s, timestamp rebuild 2.204 s, dual publish 1.467 s and tests
   29.828 s (37.959 s before Git). Both executables
   have SHA-256 01c0ff1f389f9f90da04e823f5fc3c78f4d3afe747d247bbcef848bffeb0d06c.

## P3 Delivery

On 800a4308 the IBM PC registration table supplies both help surfaces.
Order I/F/M, P, D/T follows emulator, machine and system controls. UI
already handles I then F. Keyboard checks M before P and D before T.
The provider keeps lifecycle ownership. No extra dispatch, state, files,
production lines or decision points. The same number of comparisons in
a full scan bounds lookup cost. The matching command smoke test verifies
all six rows in both startup and explicit help, replacing three presence
checks. One layered full run from x86-ibmpc included App and reused
unchanged inner owners. Run 25401-4931 passed 20 gates,
82 units and 15 integrations in 30.957 s including
cached builds and dual publication. No guest or mirror changes.

## P4 Delivery

From e524ac99, successful fullscreen entry calls the existing mouse capture
path once, including when UI recreates a fullscreen Window. No per-frame
work, new API, state, file or dependency. The Win32 worker gains one
decision and three net lines. Frozen input and desktop capture refusal
follow click policy. No synthetic guest click or forced retry.

The matching capture fixture exercises active and frozen Scale and Adaptive
windows, capture ownership, transparent cursor selection, clipping,
release followed by duplicate fullscreen, and failed resize. Run 26358-8486
failed this fixture because active Adaptive reports a viewport event.
The fixture now verifies source and viewport state separately from mouse
events. Full Lib-outward run 26573-29753 passed 20 checks, 193 units and
19 integrations including desktop in 37.680 s including dual publication.
Capture assertions use Win32 fixtures, not visual inspection.
