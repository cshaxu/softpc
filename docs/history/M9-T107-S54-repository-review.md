# Independent repository audit

## P1 scope

Freeze review at 63d63ae3. Use the [previous delivery](../history/M9-T107-S53-shared-contracts.md) as historical evidence. Review tracked source and test roots, CMake and presets, tools, CI and package checks. Group by owner and use whole-tree inventory and targeted source review. Treat retained XP code, generated inputs and executable logic separately. Classify findings as actionable, retained by contract or needing reproduction. Require evidence and a recommendation for each area before reporting. Do not edit code or rerun delivery.

## Findings and disposition

The baseline inventory has 1,193 tracked paths under src (854), test (283), tools (52), cmake (1), .github (1) and the two root CMake inputs. Three independent reviews covered shared packages, the App and local tests. The coordinator reviewed tooling, inspected call sites and ran in-memory selector probes. This is an inventory and risk-based source review, not a line-by-line proof or a fresh runtime qualification.

1. Performance. Keep four slots, desktop isolation and resource locks. S53 recorded a 0.401 s median setup and 28.083 s total median. Independent alternating gate comparisons averaged 17.485 versus 17.313 slot seconds in six runs each. No demonstrated product regression or reason to relax verification.
2. Complexity. Screen C function bodies with one plus branches for if, for, while, logical conjunction, disjunction and conditional expressions. Exclude generated inputs, XP and case labels. The App peak estimate is 20 for snapshot reads and disk transfer. Retain section bounds and failure ownership. Local DMA and SB checks at 39 and shared Linear main at 74 are assertion-heavy. Leave xasm32 syntax dispatch and the SHL/SAL aliases intact. The 176 estimate for parsearg_mem is not an instruction table size or a remediation target.
3. File boundaries. Machine hand-declares the Compat video vector installer at src/app-softpc/machine/machine.c line 26. Move the declaration to an authorized CCPU interface shared with compat/ccpu/facade.c. Keep XP ABI declarations separate.
4. Simplicity. In test/integration/app-softpc/win32/package_smoke.c line 124 the incoming handle is checked and then overwritten. Remove the stale argument while preserving reopening of the active buffer. Remove the duplicate unknown-owner assertion in tools/checks/qualification.mjs lines 106 and 120. The unused EMULATOR_TEST_ROOT branch in src/emulator/verify_corpus.cmake lines 117-124 can wait for package maintenance. The shared test boundary already checks portability. Keep independent PCM wakeups and reap ownership. Revisit internal cancel null handling only with the platform contract.
5. Dependencies. Shared direct package includes follow the declared directions. The 12 manifests match 428 entries in the 440 public files. No urgent reason to unfreeze shared production. Retain separate repository and package checks where they cover distinct wiring.
6. Test ownership. Prioritize package_smoke lines 578-615. Capture AttachConsole success and failure at the call, separate follow-up console availability and preserve stage errors before cleanup. GetConsoleCP alone does not establish which console was attached. The two historical stage 1 failures remain unexplained. Reproduce on the private desktop before changing behavior or timing.
7. Execution. Invoking selectChecks with only src/lib/verify_fixed_scalars.cmake selected neither the inward selftest nor convergence negatives. The former consumes lib_c_tokens directly and the latter reaches it via verify_vocabulary. Cover the dependency especially for inward comment and identifier probes. Include an unrelated-change exclusion. Real positive scans still run. No evidence justifies merging publication, rollback or handoff checks across mutation boundaries.
8. Regularity. Four App headers use 17 output names ending in _out across machine.h, machine_interface.h, surface_interface.h and dib_surface_interface.h. Align project-owned names with out_ and move the driver creation output after its input in driver_interface.h and callers. Preserve external signatures and avoid mirror changes.

Recommended order is test diagnostics, targeted selector coverage, then App interface consistency and incidental cleanup. Keep the [existing deferred items](../states/TODO.md) separate. P1 was read-only.

## P2 through P6 delivery

Owner approved these corrections except PCM. Scope reverts to frozen after this delivery.

- P2. On a private desktop, 24 real package starts all returned error 6 before successful attachment at 312–516 ms. Holding the primary thread for 5.3 s twice left the process live at the old deadline with wait 258 and error 6. Continuing the isolated probe succeeded at 5.812 and 5.657 s. The original complete driver reproduced stage 1 with that delay. This isolates a test deadline before console availability. S53 did not record enough to identify why the two historical starts stalled.
- The driver now allocates its private console first. The normal console child inherits it without any attach loop, process startup flags or product changes. Hide only that console. Keep the monitor prompt check and all guest, window, debugger and restart assertions. Both delayed complete trials passed (16.52 and 16.11 s), including the final version. Three normal final trials passed (11.05, 10.79 and 11.00 s). No artificial delay ships. Active viewport reads reopen CONOUT$ without passing a stale handle. Stage errors are saved before diagnostics and cleanup.
- P3. A fixed scalars tokenizer change now selects both actual consumers' negative suites. The exact-path control rejects a .bak suffix and excludes unrelated checks. The comment probe exercises token handling through the vocabulary checker.
- P4. Compat CCPU owns the video installer declaration used by both sides. Removed the hand declaration and its binding exemption. Aligned 17 App output names and the private driver constructor with its callers. No XP, PCM, exported ABI or guest execution changes.
- P5. Removed a duplicate unknown selector assertion and the unused EMULATOR_TEST_ROOT branch. Emulator test portability remains under its own test boundary. Updated its production checker manifest.

## P6 quality review

Performance and execution efficiency. No product algorithm change or speedup claim. Four-slot private desktop full run-892-22305 passed 238/238 with all selftests requested. Non-hot total 76.851 s including two verified publications. Build took 165.931 slot seconds and 45.988 elapsed (115 steps, 80 objects, 30 links, archive fan-out warning). Setup used 1.340/1.340, L0 128 used 15.474/5.868, repository checks 17 used 16.595/11.932, L1 73 used 25.802/8.963 and L2 20 used 42.156/19.337 slot/elapsed seconds. Groups overlap. The full package test took 15.23 s.

Complexity and simplicity. Same P1 branch screen on changed C files, production 90 functions 368 to 368 peak 16, tests 151 functions 873 to 871 peak 37. Package monitor verification fell from 15 to 10. Its main rose from 5 to 10 to own allocation and the single shared shutdown path. Production C/H +58/-56 and test C/H +46/-70. No extra persistent state.

Ownership, dependencies, test correspondence and regularity. P2 owns the process fixture at L2. P3 protects both selector edges without unconditional work. P4 keeps the Compat interface inward and updates direct unit and integration callers. P5 preserves independent test checks. No new dependency, platform exception or duplicate implementation.

## P7 acceptance

Owner accepted d8448f37 and closed S54. T107 stays open. Ordinary four-slot private desktop warm full run-2084-13314 passed 226/226 in 25.667 s before Git. Build 3.524/1.898 slot/elapsed seconds, foundation 0.429/0.429, L0 128 tests 16.615/8.617, L1 73 units 17.760/6.428 and 5 repository checks 5.271/3.425 (combined 23.031/12.852), L2 20 tests 39.313/17.513. Overlapping groups use a common queue. Change selection omitted 12 forced selftests compared with P6. Two preceding publication cleanup interruptions (5.090 and 4.749 s) were recovered from committed journals and excluded. Both destinations verified the new host and backend with user configurations preserved.
