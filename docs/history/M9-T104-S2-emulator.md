# T104 S2 emulator closure

The owner delegated execution through the end of T104. Reviewed the
[ordered changes](../etc/evidence/softpc/m9-t104-s2.md) against the
[plan](M9-T104-shared-component-simplification-proposal.md) through f1c9daaf.
All 51 paths are accounted for. Reproduce line counts with
`git diff --numstat 39dd22cd f1c9daaf -- src/emulator test/emulator`.

Nine production C files changed +116/-140, CCN 1018 to 986, peak 33.
Seven test C files changed +91/-96, CCN 972 to 922, peak 47 to 39.
One CMake test changed +9/-3. No files moved or new dependency was added.
All six deliveries passed 185 units, 15 integrations and 17 checks.
The first package run in P1 saw an extra comma. The unchanged retries
and full rerun passed, with no cause established.

Rechecked all paths including P1 using the quoted include graph,
target_link_libraries, shared_register_test, and a search for session and
product names in machine and UI. There is no internal include cycle.
Product binds Session, Machine and UI. Session uses Machine and UI.
Machine owns the executor and input queue. UI and Machine depend on Lib.
Both report facts through their own contracts, with no direct calls to
Session or Product. Session policy stays above the queue. Callback
validation belongs to Machine creation and runtime refusal to Monitor.
White-box fixtures include their own implementation for isolation and
failure injection. No Emulator test includes private Lib code.
