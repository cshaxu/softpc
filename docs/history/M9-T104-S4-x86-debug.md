# T104 S4 x86-debug closure

The owner delegated execution through the end of T104. Reviewed the
[ordered changes](../etc/evidence/softpc/m9-t104-s4.md) against the
[plan](M9-T104-shared-component-simplification-proposal.md) through 1f3f5735.
All 24 paths are accounted for. Reproduce line counts with
`git diff --numstat 39dd22cd 1f3f5735 -- src/x86-debug test/x86-debug`.

Production CCN 4414 to 3759, peak 383 to 263. Test CCN 297 to 289,
peak 50 to 43. C/H +542/-2241 across four production and three test
files. No file moves. All three runs passed 185 units, 15 integrations
and 17 checks each. The paired MOV check was fixed in P1 and counted once.
P3 adds numeric and text assertions. The remaining scanner peak reflects
distinct lexical transitions. No grammar changes were required.

Product uses Machine, Lib and Xasm32. Xasm32 uses Lib and owns its
instruction tables, byte consumption and formatting. No dependency on
Product or the composing PC layer. Local fixtures exercise private command
and emitter boundaries inside the same component. Include, link and
direct call review found no reverse dependency or internal cycle.
The i686 assembly and disassembly comparisons covered 17350 and 97728
records respectively, with identical outputs before and after.
