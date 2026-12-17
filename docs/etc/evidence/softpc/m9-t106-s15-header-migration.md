# T106 S15 project header migration

Use the [S30 inventory](m9-td-s30-headers.md) frozen at ce2be0fb.
7b8e7b3b changed documentation only. Count literal sites by provider,
including tests of the mirror. Compare tracked C/H with git diff -M
--numstat. Renames count once. Track CMake, manifests and guides separately.

## P1 Types

19 contracts renamed in place. Native aggregate test headers removed.
Types scalar.h remains private. Test declarations stay test-only.
The x86 launcher, package and all test targets built after correcting
three missed mirror test imports. The 27 manifest, boundary, Types,
corpus and standalone checks passed. This host did not run a Linux build.

| Consumer | Previous Types private sites src/test | C/H files src/test | Lines src | Lines test |
| --- | --- | --- | --- | --- |
| Lib | 49/128 | 26/65 | +50/-75 | +149/-129 |
| Emulator | 3/23 | 3/19 | +3/-3 | +23/-23 |
| x86-debug | 2/11 | 2/6 | +2/-2 | +13/-11 |
| x86-ibmpc | 2/3 | 2/3 | +2/-2 | +3/-3 |
| App with integration | 6/15 | 6/12 | +6/-6 | +17/-15 |

All 242 previous Types imports now use authorized contract names.
No C control flow, function or state changed. Cyclomatic delta zero
in every layer. Explicit native declarations replace the broad test
includes. No new production component edge. Remaining candidates 165.
