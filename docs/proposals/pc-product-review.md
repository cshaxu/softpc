# PC product review

## Frozen review ledger

At SoftPC 3ad2a917 review all four implementation and interface pairs under src/x86-ibmpc/product, four matching smoke tests, production and test registration, dependency and package checks. Trace PC and non-PC users in SoftPC, NXVM and NTVDM64. Classify each unit as retain, correction candidate or measurement required with evidence and owner. Finish P1 when all units, actual consumers, failed operations and eight areas have findings or explicit limits. No implementation. [Remaining sequence](../history/M9-T106-S71-xasm32-review.md#remaining-plan-after-this-review) resumes at S74 after this step.

## P1 findings and decisions

Review only. SoftPC 3ad2a917, NXVM af53a52787 and NTVDM64 5172321472. The eight production and four test files under the two product directories match NXVM byte for byte. No build or acceptance dependency on either peer.

### Consumers and ownership

- SoftPC src/app-softpc/product/main.c:53 supplies PC configuration from config.c:187-196. Preserve its UI options and policy. PC Entry supplies the six Machine state translations, names, status and one registry to both leaves. KVM retains display preference and handles its controls.
- NXVM app-nxvm, my5160, my5170, mypc110 and myob300 use x86-nxvm/product/startup.c:100-129. Preserve the zero-initialized Console default, MyPC110 extension composition and MyOB300 main.c:103-112 help-only registration with key zero. Only real bindings require a hotkey handler. RunOS controls.c:68 uses the independent keyboard path for Ctrl+Alt+Delete and owns its close policy. MyNES and MyRaidenII use separate composition.
- No NTVDM64 production consumer found. No reason to move PC policy down to Emulator, merge the keyboard library into Entry or impose the PC close action on independent products.

### Independent probes

1. Lifetime. In the Release PC archive probe wrap emulator_product_run and emulator_machine_debug_cancel at link time. Configure the actual provider with a non-dereferenced Machine token. Mark the borrow over immediately before simulated Product failure return. Count only non-null cancellations. Debug left open gave zero inside and one after the borrow. Explicit q gave one inside and zero after. This measures order, not an observed application crash.
2. Prompt. In the same real command path, stopped debug returned a minus sign and v returned a colon. reject_line armed the Monitor prompt (> followed by space). Submitting A still returned 41 from the debugger. A synthetic stopped-to-running notification also armed the Monitor prompt while Debug remained active. No live transition claimed. Session session.c:365-368 really dispatches rejected lines to this callback.
3. Link enforcement. In an isolated Ninja configuration of test/x86-ibmpc, defer additions to x86-ibmpc-product-command-smoke. Registration accepted direct base, then also an INTERFACE helper linking kvm-session. Both resolved to actual targets. component_dependencies.cmake allows lib/types and the KVM Session header exception, neither of these implementation edges. This is a missing rejection, not evidence that current units link those targets directly.
4. Existing gcc-x86-release CTest selection x86-ibmpc|command_provider_smoke passed 11/11 in 1.17 s at four jobs. Four behavior units, six structural checks and the app provider integration passed. Existing binaries only. No full build, release, live guest benchmark or cross-repo run.

### Source ledger and recommendation order

- High. entry.c and entry_interface.h own the composition scope. Entry lines 80-87 dispose the PC command after emulator_product_run. The borrow ends on return per composition_interface.h. Session can leave on failure at session.c:405-407 without q. Product composition.c:55-73 shuts down, destroys Session, unbinds and destroys Machine before returning on successful cleanup. machine.c:818 releases it. command.c:213-216 calls x86_debug_destroy which calls close and cancels through the retained Machine (x86-debug/product/command.c:2400-2422). End the binding before Machine teardown on every path. First evaluate existing shutdown/unbind ownership and separate live cancellation from final storage disposal. Do not suppress live cancellation or add a generic callback without proving need. Cover failed loop, explicit q, no debug, failed configuration and pending debug work in production order. The integration fixture near command_provider_smoke.c:1154 disposes earlier.
- Medium. command.c and command_provider.c own active mode. Provider wires Monitor rejection directly. Runtime handling starts with Monitor output and copy_debug returns early without prompt_ready. When a prompt is already armed, select the stored prompt for the active mode on both paths. Preserve silent results, lifecycle requests, continuation and q. Test paused, running, stopped, reset and error. The current observation maps non-running/non-paused to stopped and supplies OK. Verify the actual runtime information available before changing that mapping. Do not infer a new error ABI.
- Low. command_interface.h has unused TEXT and PATH capacity definitions. Keep command_provider_interface.h as the registration boundary. Consider publishing the provider only after command initialization succeeds. Current callers check failure. Keep validation of identifiers separate from KVM chord validation. Keep close-to-pause policy and invalid pause handling through Monitor unless a real mismatch is shown.
- Low. keyboard.c and keyboard_interface.h can keep handle_hotkey public and make deliver_input, release_ctrl_alt and submit_ctrl_alt_del internal. keyboard_configure belongs locally in command.c. The sole send_keys sink is the same Machine adapter. Evaluate direct submission preserving synthetic origin, extended scan codes, ordered releases, INVALID_STATE handling and immediate termination on other failures. No new layers.

### Tests and build ownership

- entry_smoke.c has two obsolete Session substitutes (lines 30-37 and 55-59, confirmed absent from the Entry archive undefined references). Failure cases 2 and 5 repeat a pre-configure failure. Replace duplication with real extension failure, argument forwarding and cleanup order assertions.
- command_smoke.c should dispose the successfully initialized command and check missing callback with a real registration alongside the help-only control. debug_result_smoke.c should observe state and status, rejection and prompt continuation. Retain keyboard_smoke.c synthetic events and all failed-prefix checks.
- Keep production dependency and package checks. In test/x86-ibmpc/CMakeLists.txt use shared_register_test consistently for Entry and Command alongside Keyboard and Debug Result. Preserve working directory, assertions and labels. Supply the missing owner hook to test/lib/support/register.cmake:99 via the existing shared_unit_links traversal and check_edge. Recognize all three PC library targets. Add both negative probes and legal header, local and transitive controls. No second dependency graph.

### Eight-area review

1. Performance. Changes proposed are control-path corrections. No measured throughput claim. No new polling or per-frame work warranted.
2. Complexity. Physical C/H lines and lexical estimates using one per function plus if, for, while, case, conditional, logical AND and OR outside comments and literals. Production 8 files, 585 lines, 23 functions, CC 95. Entry 11, Command 52, Provider 15, Keyboard 17. Peak 10 in keyboard_configure and provider_hotkey. Tests 4 files, 579 lines, 25 functions, CC 177. Entry 63, Command 79, Debug Result 8, Keyboard 27. Peak 45 in command_smoke main includes assertion logic. These are estimates, not a reason to split data or remove assertions.
3. File and component boundaries. Retain four file pairs and independent keyboard target. Fix the borrow first.
4. Simplicity. Narrow four declarations and remove two unused constants only after consumer verification. No new abstraction for prompt or input policy.
5. Layering. Keep PC policy above Emulator. Close the test-only dependency gap.
6. Source/test correspondence. Four paired units exist. Add behavior to those owners and exercise real disposal order in integration.
7. Execution efficiency. Parallel consumer, production and test audits plus focused existing tests and isolated probes. Reserve publication and full validation for authorized implementation.
8. Consistency. Unify prompt selection and registration mechanisms, preserve two independent product policies and peer compatibility. No implementation approved in P1.

## P2-P7 corrections and verification

Owner approved one coordinated qualification of the in-place repairs from ca24a0d0. No new files, renames, package moves or peer writes.

- P2. Product pairs every configure attempt with optional unconfigure before Machine shutdown. Existing bind belongs to the app machine, which does not own the PC command context. Moving cancellation there or omitting it on live destruction would violate ownership. PC Entry now disposes at this boundary, including partial failure. The Release probe from P1 now counts one in-scope and zero late cancellations with and without q. The simulated error return is an ordering test. The real composition fixture separately verifies order, exactly once, failed bind, configuration, Session creation, loop exit, failed join/unbind and the omitted callback. Rebuild all consumers with the revised definition. NXVM non-PC initializers use named fields and can omit unconfigure.
- P3. PC owns prompt selection after rejected input and already armed runtime results. Debug silence stays silent. Error and reset use the corresponding existing observer states. Session supplies no operation status. Kept OK for that reason. The old paused-result assertion failed. The final probe shows colon after rejection, 41 for A and minus on the armed running notification. App integration repeats actual v, rejection, A and q for INIT and STOPPED.
- P4. Kept the standalone keyboard target and handle_hotkey. Removed three exported keyboard helpers, internalized keyboard_configure, removed two unused constants and the indirect key sink. Command now links kvm-base directly. Publish provider only on success. Keep the existing pause fallback so Monitor handles inapplicable requests. No new guest behavior.
- P5. Entry replaces obsolete Session substitutes with actual extension failure and disposal assertions. Command checks failed registration, help-only entries, normal disposal and both prompt owners. Debug Result covers state, status and silent output. Existing Keyboard checks exercise every failed prefix.
- P6. All four tests use shared registration. Reuse the production edge table and shared target traversal. Standalone and final gates accepted a helper supplying Types and rejected a helper alias to KVM Session and direct Base with the expected diagnostics.
- Sweep. Searched src and test for emulator_product_run, x86_debug_destroy, x86_debug_close, debug_cancel, reject_line, note_runtime, keyboard exports and provider initialization. PC Entry was the sole production PC composition and final disposer. Debug close/reopen and output failure still cancel while bound. Generic Monitor retains its own prompt. PC command and registration are the two mode-aware boundaries. No further SoftPC production callers of removed declarations. Cross-checked the peer consumers in P1. No peer qualification claimed.

### P7 eight-area recheck

1. Same-host x86 GCC O3, actual command provider with a token Machine and cancellation stub, 100000 stopped debug/v/A/q sequences per batch. Alternating baseline and candidate milliseconds in two series. Baseline 245 223 177 230 233 then 236 252 293 331 287 299 212 205. Candidate 242 256 203 208 239 then 191 281 321 287 328 412 212 225. Medians 236 and 242 ms, overlapping ranges 177-331 and 191-412. No reliable speed claim or guest benchmark.
2. P1 lexical method. PC production CC 95 to 91, peak 10 unchanged. Keyboard 17 to 13. Composition C 33 to 34, peak 16 to 17 for the optional callback. PC tests 177 to 206, peak 45 to 53 in Command assertions. Composition test 155 to 161. Retain negative controls.
3. Four PC pairs unchanged. Composition owns the lifetime boundary. PC owns resources and callback policy.
4. PC production 585 to 583 lines, Emulator pair +6. PC tests 579 to 630, composition +23 and integration +7. No additional runtime flags.
5. No reverse dependencies. New callback precedes shared context. No peer build inputs.
6. Owner-local tests plus actual app command route as above. CTest names retained.
7. Initial run-9553-31731 passed 152/153. Emulator corpus found the new callback after context. Corrected field order, kept the check, reran the focused gate and full layered delivery. Final run-9877-14479 from emulator reused unchanged Lib and KVM. Configure 2.159 s, builds 3.780 and 2.696 s, dual publish 1.938 s, tests 24.838 s. Passed 20 checks, 118 unit, 15 integration including desktop and native audio. Both INIs unchanged, stale timestamps rejected. Published SHA-256 45031a83aa24ca3fc573863f960e45c5e517e9ea23a6b2da15081f5217328b3d.
8. Callback order, test registration, manifests, and contracts aligned. Synchronize Emulator and PC together, including tests. No second compatibility path. Await owner acceptance.
