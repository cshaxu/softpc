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

## P2 Lib probes

All 18 remaining Lib sites (15 in Lib tests, three in App tests) resolved.
Three fixture interfaces renamed. Three new test-only contracts separate
PCM delivery, Broker output inspection and Window fault injection.
Production +0/-0. Test C/H 21 paths +970/-952 including two split fixtures
whose original integration filenames remain. No change to product coupling.
The App uses the real PCM stream and one recording platform instead of
including stream.c and providing two platform doubles. The desktop drivers
still switch and publish or destroy through the public API.

Lexical C complexity counts one per function plus if, for, while, case,
conditional and short-circuit operators before macro expansion. Affected
PCM functions 84 to 73, Broker 95 to 99 and Window 93 to 97. Combined
272 to 269, peak 27 unchanged. The extra test functions separate native
observations from public assertions. The initial attempt to register a
desktop unit failed the registration guard. Kept both original native
integration registrations and linked owner fixtures instead.
All nine focused cases passed including desktop and both real PCM tests.
Integration positive and private header and implementation negatives
passed on recheck with the manifest. Remaining App sites 147.

## P3 Emulator, x86-debug and x86-ibmpc

Reviewed in that order. The P1 signature changes left zero private
imports for each provider. No new interface, C/H line, file or complexity
delta at this step. Each verifier now has a private Types negative.
Tests use the provider's dependency graph across package boundaries too.
The first 45-case run exposed a legitimate UI test dependency on Base:
composition_smoke drives input through a real Base task. Made its test
link direct and recorded the Base edge in the test graph only.
44 other cases passed. All seven boundary, manifest and UI composition
cases passed on rerun. No production graph change. App inventory 147.
