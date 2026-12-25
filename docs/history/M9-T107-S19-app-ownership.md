# App ownership and verification

Baseline b482d1c2. No changes inside the shared pairs, XP mirrors or templates. Preserve system ABI, externally mandated names and exact test doubles. Preserve existing CPU, media, snapshot and UI semantics. Follow [source layout](../design/CODING.md).

1. Record scope, ABI inventory and baseline. The audit counted 143 App C/H files with 90 compiled C inputs.
2. Extend name and dependency controls using the existing include scanner.
3. Normalize Compat-owned declarations with binding exceptions.
4. Verify Compat probes, fakes and failure contracts.
5. Normalize Machine declarations and imports.
6. Audit keyboard and DIB ownership against conversion cost.
7. Review Machine dispatch complexity and boundary validation.
8. Normalize Product and verify construction and extension callbacks.
9. Align shared App fixtures, Machine and Product probes.
10. Align integration drivers and keep selector identities.
11. Review device, VGA and restart workloads for repeated setup and assertions.
12. Align root target owners, bindings, helpers and registration gates.
13. Compare actual Product object generation and incremental cost before reuse.
14. Align internal tool entry names and CMake commands with negative controls.
15. Audit the complete candidate, qualify, verify release and remote, clean and await acceptance.

Use coordinated changes where provider and consumer names must change together. Validate current and proposed paths before adopting performance changes. Preserve independent checks and all guest variants.

## P1–P15 implementation review

The App uses its full directory prefix with a trailing test owner for fixtures. The 143 C and header files include 75 production and 68 test files. The source gate checks file-scope names, including private definitions. External spellings are pinned by file, kind and name in [the binding list](../../tools/checks/app_bindings.txt). These include XP callbacks, Win32 substitutes, explicit imports and linked test doubles. Entry points retain main. Macro-generated symbols still require compiler and link verification.

- Performance. With the original GCC commands the two Product inputs produced identical objects in three consumers. Sequential uncached milliseconds for six compiles were 1371, 1277, 1296 and 1271. Two compiles took 453, 445, 428 and 434. Sharing those objects removes four compiles without merging test executables. CPU-specific and fault-injection builds stay separate. No guest speedup is claimed.
- Control flow. The same lexical count of decisions plus functions for App C/H changed from 1642 to 1639 in production and stayed at 3178 in tests. Peaks remain 35 and 39. Debug opcode dispatch and device and VGA boundary assertions represent distinct behavior. Retain independent restart and monitor checks.
- File boundaries. Machine owns keyboard and DIB conversion at the guest edge. Moving them would split the producer from the conversion contract. No additional runtime layer or buffer. Keep Product bind for its required lifecycle callback.
- Minimality. Entry supplies writable extension storage. The internal non-owning driver constructor gets a live machine and an output slot at all call sites. Removed those redundant checks and retained admission, allocation and snapshot errors. Production and test C/H remain 8451 and 18650 lines.
- Dependencies. Machine imports only the Machine contract and the two Debug interfaces from those outer packages. Product assembly uses the VM facade. The test gate exercises forbidden product and session imports. No shared or XP changes.
- Test ownership. Keep selector IDs, fixtures, two CPU profiles, integration processes and native coverage. During rename-only verification, 109 of 110 C preprocess results matched after reversing identifiers. The remaining difference was the build timestamp.
- Execution. The first release exposed a missed zero-argument cleanup declaration. Recovered its committed journal. Subsequent checks identified the old template script path and fixture helper consumers. Repaired these and repeated the complete run.
- Consistency. CMake production and test targets, helper commands and internal filenames follow the same owners. Documented external commands and softpc32.exe remain stable. Direct build users must select app-softpc-product or use the existing presets.

Windows x86 SPC386 and SPC486. Global full 246/246 in 50.29 s including 40.14 s of verification tests. Both releases verified SHA-256 730a85a4be7c364bac7b4cd72c91c1c703e9f34d397769cb5ab09cb68e20e56f with INIs preserved. Shared ten directories and XP sources unchanged.
