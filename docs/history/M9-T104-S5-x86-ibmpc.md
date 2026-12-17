# T104 S5 x86-ibmpc closure

The owner delegated execution through the end of T104. Reviewed the
[ordered changes](../etc/evidence/softpc/m9-t104-s5.md) against the
[plan](M9-T104-shared-component-simplification-proposal.md) through a18ee906.
All 20 paths are accounted for. Reproduce line counts with
`git diff --numstat 39dd22cd a18ee906 -- src/x86-ibmpc test/x86-ibmpc`.

Production CCN 117 to 106, peak 10. Tests 166 to 146, peak 39 to 41
after adding two command rejection cases. Five production C/H changes
+108/-109 and three test changes +48/-35. No file moves. Both deliveries
passed 185 units, 15 integrations and 17 checks.

Entry composes Command and Emulator Product. Command owns Monitor help,
registration, extensions and Debug. The declaration and implementation of
x86_ibmpc_product_keyboard_configure now belong to command_interface.h
and command.c with the same signature. Consumers using keyboard_interface.h
alone for configuration must include command_interface.h and link Command.
No such external caller was found in either reviewed source tree.
Provider routes input to Keyboard. Keyboard consumes Machine, Session and
Lib with no Command or Debug dependency. The Debug result fixture includes
only its own Command implementation. Header, target and direct call review
found no reverse dependency or cycle. Key sequences and failure positions
are checked independently of their production tables.
