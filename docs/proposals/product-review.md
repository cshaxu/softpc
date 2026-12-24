# App Product review

## P1 audit

Freeze at e7125c75. Account for each tracked file in src/app-softpc/product and test/app-softpc/product, following callers into shared PC and Emulator composition, Machine, integrations and build gates. Each file needs a keep, investigate or correct recommendation supported by a caller or test. Complete when the ledger and all eight quality areas have dispositions. No implementation. [Remaining sequence](../history/M9-T106-S75-pc-policy.md#remaining-plan) continues at S78.

### File ledger and ownership

Same lexical method as [Machine](../history/M9-T106-S76-machine-review.md#p1-audit), count all physical lines including headers and resources. Columns after the file give lines, functions, total CC and peak where applicable.

| Product member | Lines | Functions | CC | Peak | Recommendation and evidence |
| --- | ---: | ---: | ---: | ---: | --- |
| composed_machine.c | 52 | 4 | 8 | 4 | Keep sole VM adapter, empty paths to null, required bind and typed destroy. Emulator Product composition calls bind on creation and detachment. |
| composed_machine_interface.h | — | — | — | — | Keep opaque config and ownership handoff. Test failure output in config_smoke. |
| config.c | 197 | 13 | 81 | 21 | Correct byte handling at 153–175. Keep case-sensitive settings and legacy display validation. |
| config.h | — | — | — | — | Keep private parsing. Consider making single-path resolution static after moving tests to app_resolve_paths. |
| config_interface.h | — | — | — | — | Keep Product-owned writable paths and UI contract used by presentation_shutdown_smoke. Do not import VM headers here. |
| extensions.c | 166 | 10 | 49 | 12 | Correct floppy state policy, review overwrite semantics separately. Remove unused context after checking callback consumers. |
| extensions_interface.h | — | — | — | — | Keep typed registration for x86-ibmpc. No new dispatch layer. |
| firmware.rc | — | — | — | — | Keep three embedded resources 101–103, CMakeLists.txt:38. No new runtime files. |
| main.c | 54 | 1 | 7 | 7 | Compose directly into definition.ui then definition.machine. Keep timestamp and error ordering. |
| test/config_smoke.c | 156 | 3 | 17 | 13 | Extend byte fixture, failed VM handoff and actual default coverage. |
| test/extensions_smoke.c | 151 | 7 | 24 | 12 | Extend media call count assertions and preserve write failure boundaries. |

### Findings and proposed sequence

1. P2. Correct ERROR policy. UI lines 82–85 prohibit media requests. Emulator Product monitor.c:272 dispatches extensions before its snapshot rejection. App extensions.c:107 only excludes RUNNING. Integration command_provider_smoke.c:888–896 supplies ERROR to the monitor while the backend permits eject, then restores the fixture. In genuine Machine ERROR the request mask in Emulator machine.c:678–681 refuses it. No evidence of successful real ERROR ejection. Reject both operations at the recognized floppy command, issue the existing restart guidance and rearm prompt. Assert zero calls for ERROR and RUNNING, unchanged media, accepted INIT, STOPPED and PAUSED, and preserve help and exit.
2. P3. Reject embedded NUL before parsing. Storage returns exact bytes. A direct hard disk setting followed by NUL and a later readonly setting currently succeeds using direct. Test with explicit lengths rather than strlen. Preserve empty input, mixed line endings, quoted comment characters, no final newline and size boundaries. Do not change unknown-key, legacy display or monitor syntax as a side effect.
3. P4. Reconcile integration/app-softpc/package_smoke.c:56–117 with real INI grammar. An explicit empty floppy resolves to the package directory there. It also cuts quoted semicolons and ignores hash comment syntax. Prefer sharing the production parser via an authorized Product contract if link impact is small. Keep independent containment, file existence and required disk checks. Test positive and negative examples on disposable files. Review UTF-8 vs narrow host APIs and MAX_PATH separately. The package target currently links Base and host services (CMakeLists.txt:929–946).
4. P5. Simplify assembly in place. Eliminate two local copies in main and the unused extensions.context binding at extensions.c:159. x86-ibmpc command.c:29–45 supplies Machine independently. Optional cleanup of redundant pointer casts. Check omitted memory_mb against Machine's 16 MiB fallback before removing the explicit default. Exercise unsupported arguments, failure output prefilled with a sentinel, and success through presentation_shutdown_smoke. Preserve NULL endpoints, two different command/config grammars and real conversion of initial_full_screen into display and fullscreen. Keep the sole allowed VM include per tools/checks/x86_boundary.mjs:52–55. Do not export Machine options into config or move product policy into shared packages.
5. Separate decision. Save delays TRUNCATE until the first nonempty block. extensions_smoke.c:103–109 expects a partial file after a later failure. This is a documented test expectation, not a real disk fault reproduction. If preserving the previous save is required, evaluate sibling temporary output, close then replace, rejected writes, close/replace failures and cleanup in Storage. Budget temporary disk space and obtain scope approval before changing the shared contract. No full archive memory copy or App-specific OS calls.

### Eight quality areas

- Performance. Configuration is a bounded startup operation. No guest hot loop identified and no speed claim. Measure any replacement save path separately.
- Complexity. Production 532 lines, 28 functions, CC 145, peak 21 in app_apply_setting. Its alternatives encode 13 settings. A dispatch table would still need typed validation. Tests 307 lines, 10 functions, CC 41, peak 13. No target reduction by moving decisions.
- Components and files. Retain the current layout. Main assembles, PC owns commands and hotkeys, Emulator owns stop and teardown. Entry and composition preserve callbacks through shutdown. No missing cleanup established.
- Simplicity. Limit changes to proven redundant copies, registration state and private surface. Never remove cleanup on errors or zero-length writer protection.
- Dependencies. Product stays outside shared packages. Machine access restricted to composition. App-specific media operations stay in the extension.
- Test correspondence. Local tests registered at CMakeLists.txt:330–339 plus fixture_vm, command provider, presentation shutdown and package tests. Correct contradictory expectations while retaining independent integration checks.
- Execution efficiency. Three parallel reviews, coordinator source and registration checks. Documentation gates only. Future app-only work qualifies from app-softpc unless lower owners change.
- Consistency and symmetry. Align ERROR across lifecycle, snapshot and media. Preserve genuine differences between guest hardware and host preferences and between startup and restore.

Static review only. No executable changes, workload measurements, guest observations or acceptance claims for proposed fixes.
