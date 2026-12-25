# Independent PC hotkey policy

S20 P1. Align headers, build graph, isolated consumption and product documentation in one delivery. Only the PC product source and test pair is open. See [package usage](../../src/ibmpc-product/README.md).

## Delivery and eight-area review

Global full 246/246 (206 unit, 20 integration, 20 checks), 73.99 s including 6.38 s build, 1.79 s rebuild, 1.47 s dual publication and 47.44 s testing. Both releases verified SHA-256 80301eb98a6b9c046bc8f07984152f850528711b86c8c4bce5e4471c5365c5f0 with INIs preserved.

- Performance. No runtime statement, allocation or dispatch changed. No comparative workload was run.
- Complexity. Production C/H retains 26 functions, lexical CC 95 and maximum 11. The five test C files retain 33 functions, CC 246 and maximum 24. Counts exclude the generated standalone consumer.
- Boundaries. Entry now compiles only entry.c. Hotkey owns sequences and policy in separate archive members. Floppy consumes the narrow command extension contract.
- Size. Production C/H moves from 653 to 660 lines. The extra header separates command extensions from both debugger and policy. No new library or runtime field.
- Dependencies. The five PC translation units each occur once in the product compile database. The policy map extracts the two Hotkey objects and Emulator Monitor. The isolated chord probe extracts no policy or monitor implementation. Building the target now also builds Emulator Product dependencies.
- Tests. Existing injection oracle retained. Header-first compilation and transitive dependency checks cover all eight public headers. The standalone build physically excludes Command, Entry, Floppy and Debug. App-specific display selection remains outside the package.
- Execution. One full run. The standalone and negative suite took 28.07 s of its 30 s budget, leaving limited margin under contention.
- Symmetry. Command and Hotkey keep independent interfaces and contexts. Entry alone binds PC callbacks. The existing aggregate and optional Floppy remain separate. No changes to adjacent repositories or other public pairs.
