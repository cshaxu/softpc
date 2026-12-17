# M9 T106 S14 Sound Blaster resource boundary

## Boundary proof

At 08fa2ff2 the existing x86 check returned zero on the Product import
of compat/sb_resources.h. Adding that spelling to the negative fixture
made the old gate fail its expected rejection. With the revised check
and original production code, CMake identified product/config.c importing
app-softpc/compat/sb_resources.h. The corrected tree accepts the value
contract and the composition entry. Negative cases cover the old spelling,
a bare header, mixed-case qualified paths, private machine and mirror
paths, the Product test and a root header importing Compat.

Seven launcher and Product unit compile entries expose no app-softpc
private search root. Replaying the launcher preprocessor rejected the
old short include and accepted app-softpc/sb_config.h. Mixed device
fixtures still need private roots. The literal include gate checks Product
sources independently of those extra test paths.

## Review

- Product parses the same three bits. Composition passes the byte to
  Machine, which selects startup or saved resources before calling
  softpc_host_configure_sb. Only the private header declares the operation.
  No conversion, new state, runtime call, archive or XP change.
- config_smoke tests default zero, all eight combinations against independent
  even byte values 0 through 14, partial updates and invalid inputs.
  The device contract retains reset, port, IRQ, DMA and snapshot checks.
- Against 08fa2ff2, compiling each pair under the same release flags
  with GCC -S gave byte-identical assembly for config.c, composed_machine.c,
  machine.c and nt_sb.c. No runtime speed claim or timing extrapolation.
- GCC -O0 CFG, one plus excess outgoing edges per function, unchanged
  totals 89, 8, 169 and 124 respectively (390 combined, peak 24).
  The configuration test uses one loop over profiles.
- Source +14/-9 including one value header, tests +15/-12.
  CMake and boundary scripts +44/-16. The private include path is scoped
  to device targets and fixtures. Shared packages and firmware unchanged.
- One fixture served both pre-fix and post-fix probes. The cached second
  build reused the device objects. No second test harness or runtime path.

## Qualification history

Initial background run at eight jobs passed 210/213. The root inventory
rejected the new header. Added that exact filename, included it in the
source checks and reused the file set for interface checks. Root values
must have no includes. The standalone gate passed with the generated
C-VID directory. x86-debug.corpus-negative and lib.test-types-boundary-selftest
timed out. Reconfigured and rebuilt the final tree and repeated the
full inventory with two background workers and serial native tests,
keeping all timeout limits. All three passed in 4.94, 15.85 and 21.93 seconds respectively.
The negative boundary fixture passed in 17.44 seconds. The Sound Blaster
archive and snapshot cross-process integration cases passed.

Two cached x86 builds refreshed the compiler timestamp. The previous
package failed the new timestamp check. Matching CTest names across
background and serial native sessions covered 221 cases
(186 unit, 16 integration, 19 checks).
Both publications matched the package and the new timestamp.

SHA-256 `bb999401da919745a5b39d7676cc2bced5daa864c5d316ff9f2b4aaafc7eb28c`
