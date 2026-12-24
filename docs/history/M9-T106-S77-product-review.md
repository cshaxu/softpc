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

## P2-P7 verification

Baseline 40bdcb37. Parallel media, configuration and save-strategy reviews with coordinator integration. Searched app and integration callers for set_removable_media, ERROR, read_owned, strpbrk, config.c, verify_fixed_ini and extension registration. The single App extension handles both media commands. Only config.c parses owned INI bytes in Product. Package preflight previously parsed a second grammar.

- P2. Isolated new assertions failed against the previous implementation on ERROR media dispatch, then passed. Reject insert and eject before any media call, restore the restart prompt, retain RUNNING refusal, help and exit. Successful eject and insert now run under allowed states.
- P3. New fixture refused embedded NUL only after the correction. Check the exact owned byte span before applying any record. Cover empty, 64 KiB, final NUL, one over the limit and cleared output on both VM construction failures.
- P4. Nine isolated package preflight cases. Original missed explicit empty floppy, hash comment, and quoted Unicode with comment characters. Revised passed all nine including parent traversal, missing image, outside floppy, invalid mode and absent disk rejection. Use the same parser and path resolution with separate wide-character directory and file checks. This is lexical containment, not link resolution. Two desktop package modes now use disposable quoted configuration with empty floppy and omitted RAM. No user configuration altered.
- P5. Compose UI then Machine directly into the definition. Machine owns the tested 16 MiB default. Remove ignored extension context and redundant casts. Candidate with an extra argument exited 2. Preserve the bind and destruction adapters. No need to change the private single-path helper's scope within Product and its white-box tests.

### P6 save alternatives

Research only. The snapshot callback opens on the first nonempty write. The failure fixture accepts a three-byte partial file after overwriting a prior snapshot. A real disk error was not induced.

| Approach | Extra resources | Decision |
| --- | --- | --- |
| Current lazy truncate | No second file | Retained for this delivery. Protects only before the first write. |
| Buffer then overwrite | One snapshot in process memory | Reject. Disk write failure still loses prior content. |
| Same-directory staged stream | One new snapshot on disk, bounded working memory | Rejected by owner. Do not implement temporary files. |
| Rename original then install | Old and new files plus recovery state | Avoid a missing-name interval and rollback complexity. |

The owner chose current streaming overwrite semantics and ruled out temporary files. The rejected design would let Storage exclusively create a unique sibling file on first output and commit only after stream success and checked close. Abandon failed transactions, never truncate the old file as fallback. Confirm target sharing, permissions, replace failure, first creation, cleanup, Unicode and loading the original after injected errors. Measure elapsed time and disk footprint. No claim about power loss or network volumes. Estimate 80–150 production and 80–140 test lines pending interface review. No Storage API, format or durability change here.

### P7 quality and delivery

1. Performance. Startup and test setup only. Four prior config compilations produced identical preprocessed bytes (195019 bytes each). One object now serves Product, config test, shutdown and package. Command provider did not consume it. No guest throughput claim.
2. Complexity. P1 method, Product CC 145 to 146, peak 21. The additional decision is ERROR rejection. Local test CC 41 to 48. Across all five affected test files CC 519 to 498, peak 20.
3. Boundaries. Same files and roles. Product exports existing parse and resolve declarations through its interface. Package retains media policy.
4. Simplicity. Product 532 to 527 lines, 28 functions. Local tests 307 to 339 lines. All affected tests 3151 to 3123 lines, 122 to 119 functions. Root CMake +11/-6.
5. Dependencies. Package link adds Storage to Base, no VM objects. No shared component changes, mirror and templates unchanged.
6. Correspondence. Product owns dispatch and parser regressions. Machine checks omitted capacity. Command provider, shutdown and both package runs exercise actual composition.
7. Execution. Global qualification for root CMake changes, run-3841-18854. Configure 2.524 s, cached build 8.535 s, freshness rebuild 2.430 s, publish 1.808 s, tests 39.756 s. Passed 20 checks, 205 unit and 20 integration cases. Both INIs preserved. Both executable digests cf83448c8180db4531cc036c2bde63fbcf1f5dcb462273ae07676fb87782aca6.
8. Symmetry. Failed-state media and snapshot refusal now agree. INI and monitor retain distinct case rules. Full setup and teardown ordering unchanged.

## P8 rename

Owner authorized the rename and associated governance edit together in S77. From b10534f3 flatten the PC product source and test roots to ibmpc-product. Include ibmpc-product/entry_interface.h and link ibmpc-product for the composed PC. The standalone hotkey target ibmpc-product-hotkey uses ibmpc-product/hotkey_interface.h. Replace the former x86_ibmpc_product_ prefix with ibmpc_product_. No compatibility aliases. Entry continues to bind peer Command and Hotkey policies.

All 19 affected C and header files match after substituting names and include paths, 3201 lines with unchanged functions and control complexity. No runtime work added, no performance comparison claimed. The five source/test pairs remain independent. Production checks reject nested paths and invalid links. Test ownership now recognizes a root unit, verifies its private white-box rights and rejects obsolete nesting and reverse links. The workflow export includes the missing KVM pair. Manifests, labels, layer selection and the rule naming the PC owner follow the same spelling. No guest, mirror or INI change.

First isolated tests passed. The separate inward gate treated a literal path in the test checker as a dependency. Resolved by matching the parsed dependency layer and retested both directions. Final standalone Windows GCC export 138/138 including 10 PC cases, CTest 28.49 s. Global run-6087-8189 passed 20 checks, 205 unit and 20 integration cases. Configure/build/rebuild/publish/test seconds 2.152/7.773/2.468/1.75/37.204. Both releases 40cf4b50375b62718e3d1b73d56f164190a4c61f165bf0169a967f45963ef0a2, INIs unchanged. No peer checkout changed or tested.

## P9 Shared symbol ownership

Qualify KVM, Emulator and Lib (except Types) symbols by their defining directory from df57f709. Preserve platform selection, layouts and behavior. Synchronize consumers, gates and manifests in SoftPC only.

1. Performance. No new runtime work or optimization claim. Compared the changed C and header lines token by token against df57f709. Only identifiers changed. No strings, operators, literal values or layout changes.
2. Complexity. Same lexical count on both versions of the changed files (function base plus if, while, for, case, conditional and logical operators). Production 763 functions, CC 3657, peak 29. Tests 999 functions, CC 4966, peak 38. All individual counts unchanged.
3. Boundaries. No files moved. Base, Console, Console Broker, Audio PCM and MIDI, Storage and Window keep separate owners. Types source and tests unchanged. KVM Types owns event and frame values. Presentation belongs to Emulator Session.
4. Simplicity. Production C/H 126 files +2388/-2388. Tests 124 files +3462/-3462. No aliases or parallel entry paths.
5. Dependencies. Rebuild consumers with the new headers and libraries together. Windows GCC nm found 183 Lib, 130 KVM and 85 Emulator external definitions across 15 archives, all matching their owners. No peer tree used for acceptance.
6. Coverage. Preserved test paths and changed white-box references. Fixed Base signature and keyboard checks after isolated negatives failed. Windows standalone ten-directory export passed 138/138 in 34.53 s. No Linux product build.
7. Execution. First global build took 93.155 s. In run-11668-27136 two Console attachments and the Broker display transition failed. Both package cases passed separately. Both and Broker passed in run-12370-11515, where windowed restart prompt stage 3 failed. Cause unresolved. No changes to candidate inputs, scheduling, timeouts or assertions between full runs. Final run-12638-8148 passed all 20 checks, 205 units and 20 integrations. Configure/build/rebuild/publish/tests seconds 2.454/2.951/2.894/2.060/41.512. Both releases 6b6286f513438d6cd8632fbe433d11d2bdb63ad681fe0342d9cf3c144f40dd3d with INIs preserved.
8. Symmetry. Use the logical directory for shared platform declarations and the native directory for private helpers. The source boundary check covers conventional function declarations, callback types, named types and macros. Positive and negative fixtures distinguish private providers and complete prefix boundaries. This lexical check does not parse every C declarator.
