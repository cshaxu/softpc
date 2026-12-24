# PC policy composition

Entry assembles Command and Hotkey as peers. Preserve independent RunOS use of Hotkey. Check all existing PC tests, consumers and dependency gates before release.

## Remaining plan

| Step | Owner | Scope |
| --- | --- | --- |
| S76 | App SoftPC Machine | Review executor, device composition, input, debugger and snapshot lifecycle. Include the restart CLS trace from TODO and preserve its prompt oracle. |
| S77 | App SoftPC Product | Verify INI ownership, assembly, startup, failure teardown and shared policy reuse. |
| S78 | Repository tests | Map behavior to owning tests, fixtures, isolation, coverage density and link scope. Require equivalent positive and negative coverage. |
| S79 | Build and governance | Audit invalidation, cache, link fanout, executable gates and delivery cost using matched workloads. Rule edits require separate Td authority. |
| S80 | T106 acceptance | Map cumulative diff and all admitted steps to original requests, regress real guests, review eight areas, complete global full delivery and seek owner closure. |

## P1 delivery

S74 accepted at bb3834f0. The inserted PC policy work shifts Machine through T106 closure to S76-S80. The user approved this scope only. No changes to peer repositories, Emulator internals, preserved source or templates.

1. Performance. No new event loop, allocation or asynchronous work. Provider construction keeps caller-owned storage and commits callbacks only on success. Tests exercise input sequences and shutdown, without a guest speed claim.
2. Complexity. Same lexical count before and after for product C/H (function plus decisions, cases, ternaries and logical operators). Production 23 functions, CC 91 to 81, peak 10. Four unit fixtures 27 to 34 functions, CC 208 to 227, peak 53 to 24. Additional checks and separately reported scenarios cost branches.
3. Ownership. Entry supplies the single Monitor context, close policy, state mapping and both Session bindings during Emulator Product configuration. Command owns line, rejection, completion, debug and extensions. Hotkey owns chord registration, help, dispatch and sequences. KVM retains its host actions. Preserve disposal before machine teardown.
4. Scale. Production eight to seven C/H files, 583 to 548 lines. Unit fixtures 630 to 683 lines. Removed the provider pair and one persistent extensions copy. Retain stable machine storage for the SoftPC extension context. Integration uses assembled callbacks instead of referencing a private command function.
5. Dependencies. Three archives. Ninja links Hotkey smoke without Command, Entry or Debug. Debug Result links Command without Hotkey. Runtime tests no longer link the unrelated key archive. Five new negative cases cover peer linkage, Hotkey to Debug and callback registration outside Entry.
6. Test correspondence. Preserve missing and help-only extensions, conflicts, rejection and continuation prompts, machine states, cleanup, partially accepted key sequences and INVALID_STATE. Check the paired callback context and paused input. In an empty tree containing only the ten shared directories the x86-ibmpc Release suite passed 10/10.
7. Efficiency. Global qualification for build and gate edits. Run-21381-1307 passed 244/245, with both new documents missing from the Git-based link inventory. Indexed both, completed shared context ownership and extension naming and ran full again. Run-21741-3983 passed checks 20, units 205, integrations 20 including desktop and native audio. Configure/build/rebuild/publish/test seconds 1.813/7.356/2.294/1.703/43.486. Both destinations rejected stale output, retained INIs and matched SHA-256 b155d24e599ad0e0c83c794ffbc570f07e4860b14dd37b9a38fce2716b7b08a9.
8. Symmetry. Entry, Command and Hotkey each have an interface. Private product.h declares assembly operations. Command and Hotkey do not dispatch through one another.

### Peer migration

NXVM 5c79f4bdad read only. Replace the shared x86-ibmpc pair together. RunOS controls and its build/test targets switch to hotkey_interface.h, x86_ibmpc_product_hotkey_handle and x86-ibmpc-product-hotkey. Retain RunOS pause and display handling. Rename the combined x86_ibmpc_product_command_extensions type to x86_ibmpc_product_extensions in PC bindings and tests. MyPC110 integration uses entry_interface.h, x86_ibmpc_product_context, x86_ibmpc_product_initialize and x86_ibmpc_product_dispose. Link the composed target there. Retain MyOB300 help-only rows. No peer execution claimed.

### Final verification

Indexing the deleted paths changed the input inventory, so review refused the earlier build. Requalified with the final index. Run-22227-32632 passed 244/245. Compact Console failed before input at the host attachment deadline (stage 1, error 6). Root cause unconfirmed. Three independent unchanged repeats passed in 7.25, 7.77 and 7.24 seconds. Global run-22580-13812 then passed 20 checks, 205 units and 20 integrations including Compact Console. Configure/build/rebuild/publish/test seconds 2.152/2.653/2.323/1.816/41.186. Dual release digest bf58ef2d3549ce1d4373b2f9a1680700bdbf72e57a5ff502c6c5020d491fdac7. Both INIs preserved. No change to timeouts or assertions.
