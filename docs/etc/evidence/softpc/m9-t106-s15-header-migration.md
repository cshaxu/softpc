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
| Lib | 49/128 | 45/65 | +56/-81 | +149/-129 |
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

## P4 Compat, Machine, Product and integration

Resolved 18 production and 129 test sites. Renamed the shared value
contract, 16 Compat, two Machine, two Product and four fixture headers
in place. Four mixed headers kept their private halves. Exposed console
declarations, machine operations, snapshot operations and configuration
values. Machine execution state, snapshot control and INI parsing remain
internal. C/H production 77 paths +244/-218, tests 46 +144/-144.

The old boundary checker missed the new negative control. Rechecked
qualified, relative, short, mixed case and separator variants, forbidden
directions, test-only and implementation imports. Native Compat test
drivers use the public Machine harness for setup. Production Compat
cannot include Machine. Twelve focused checks passed after restoring
the internal debug header and testing Compat mutex macros in the
owning platform probe on both CPU models.

Audit-MirrorDiff.mjs against fixed XP SP1 before and after P4 found
479 paths, 82 changed, 636 U0, 450 U3 and +2480/-2481 both times.
Excluding six disconnected deletions in [S8](m9-t106-s8-p3-restoration.md)
leaves 630 effective sites and +2480/-1514 (3994 lines) both ways.
Every point retains its coordinates, spans, anchor and deleted text.
Only 20 existing added lines in 17 files insert _interface before .h.
The XP conapi.h and nt_graph.h pairs in nt_cga, nt_ega, nt_graph,
nt_munge and nt_vga stay unchanged to avoid new differences.

| Mirror file | XP U0 start | Previous include |
| --- | ---: | --- |
| base/ccpu386/c_main.c | 45 | `#include <lifecycle.h>` |
| base/ccpu386/c_tlb.c | 37 | `#include "snapshot.h"` |
| base/comms/com.c | 43 | `#include "compat/devices/snapshot.h"` |
| base/comms/printer.c | 91 | `#include "compat/devices/snapshot.h"` |
| base/disks/fdisk.c | 231 | `#include "compat/devices/snapshot.h"` |
| base/disks/fla.c | 68 | `#include "compat/devices/snapshot.h"` |
| base/keymouse/keyba.c | 71 | `#include "compat/devices/snapshot.h"` |
| base/keymouse/mouse.c | 52 | `#include "compat/devices/snapshot.h"` |
| base/keymouse/ppi.c | 32 | `#include "compat/devices/snapshot.h"` |
| base/system/cmos.c | 43 | `#include "compat/devices/snapshot.h"` |
| base/system/ica.c | 149 | `#include "compat/devices/snapshot.h"` |
| base/system/ica.c | 149 | `#include "compat/eoi.h"` |
| base/system/quick_ev.c | 83 | `#include "compat/devices/quick_snapshot.h"` |
| base/system/timer.c | 59 | `#include "compat/devices/snapshot.h"` |
| base/video/vga_prts.c | 361 | `#include "compat/devices/snapshot.h"` |
| host/inc/nt_sb.h | 1 | `#include "compat/devices/snapshot.h"` |
| host/src/nt_sb.c | 11 | `#include "compat/sb_resources.h"` |
| host/src/nt_sb.c | 11 | `#include "compat/ccpu/lifecycle.h"` |
| host/src/nt_sbdsp.c | 11 | `#include "compat/sb_pcm.h"` |
| host/src/nt_sbdsp.c | 21 | `#include "compat/eoi.h"` |

## S15 through P4 and seven-area review

Repeat `git diff -M --numstat 7b8e7b3b HEAD -- src test tools` at P4.
Count C/H paths once per rename including brace-form destinations.
Exclude README and digest ledgers. The corrected P1 count includes all
19 renamed Types paths. The layers overlap across P commits.

| Area | Paths | Added | Removed | Net |
| --- | ---: | ---: | ---: | ---: |
| Production C/H | 129 | 313 | 312 | 1 |
| Test C/H | 152 | 1309 | 1267 | 42 |
| Source package checks | 4 | 7 | 8 | -1 |
| Test build and checks | 9 | 35 | 22 | 13 |
| Repository checks | 4 | 117 | 75 | 42 |

1. Performance. Production .c changes concern preprocessing only.
   No workload, rendering loop, storage layout or dispatch optimization
   changed. Tested real playback and desktop behavior. No comparative
   runtime benchmark or speed claim.
2. Complexity. Same lexical method as P2 on changed non-mirror P4 C
   files. 354 production functions remain at 1511 total, peak 30.
   538 test functions remain at 2975, peak 39. The only C flow delta
   across S15 is the P2 fixture split, net minus three.
3. Boundaries. Kept native probes with Lib owners and separate drivers
   for public integration behavior. Removed broad native test imports.
   No forwarding headers. Rechecked manifests for all eight packages.
4. Simplicity. Net production growth of one line reflects declaration
   boundaries. No extra runtime state or fallback. Test growth preserves
   platform-specific observations behind test-only declarations.
5. Dependencies. Repeated the S30 literal scan. Production now has
   226 own, 260 interface, 115 mirror and 55 external includes.
   Tests have 209 own, 445 interface, 146 mirror and 98 external.
   No unresolved quoted header, private cross-owner or implementation
   import remains outside the mirror. The two device_bop.c macro
   includes still resolve via the original bindings.
6. Source and tests. PCM fake output belongs to PCM. Broker and Window
   probes expose observations to integration tests. The VGA driver uses
   the original screen declaration. Compat tests retain the single
   executor macro checks. Rechecked registration and rejection cases.
7. Efficiency. Used focused builds between providers and reused GCC x86
   Ninja and ccache for final qualification. The first integration and
   UI fixture failures showed why to check test registration and direct
   link dependencies before expanding a migration. Rechecked those
   gates before the two-worker background and serial native runs.

## P4 qualification

Two cached Windows x86 builds refreshed the timestamp. The previous EXE
failed the new timestamp check as intended. Background 213/213 in
348.23 seconds and serial native 8/8 in 14.31 seconds matched every
registered CTest name exactly (186 unit, 16 integration, 19 checks).
Both assets/binary and O:/assets/softpc-win95 passed the timestamp
and package identity checks for softpc32.exe.

SHA-256 `7d5db94e8cfcf3704849e1ae34c01d4669c0ba7cbedf3e311825c2639884f215`

## P5 compiler search paths and fixture authorization

Base 855e8d3b. P4 closed the non-mirror inventory but missed five
project imports originating inside the mirror. The 816-entry CMake
database supplied 35 ordered search contexts for this check. The
compiler probes used the matching GCC options before -o, followed by
-E -H on the translation unit or -E -H -x c - for a literal probe.
XP comparisons used Git blobs at a2f6d7c93aa4f11efc51147566d5961c59a8ef89.
No external checkout participates in the automated checks.

| Mirror path | XP U0 start | Previous name |
| --- | ---: | --- |
| base/ccpu386/c_main.c | 45 | host_callbacks.h |
| base/ccpu386/c_page.c | 28 | host_callbacks.h |
| base/system/cmos.c | 35 | cmos/port.h |
| host/inc/nt_sb.h | 1 | compat/sb_device.h |
| host/src/nt_sound.c | 38 | speaker_port.h |

All five names now end in _interface.h. The platform interface and
audio consumer follow the same rename. The selected mirror comparison
before and after differs only by these five added include spellings.
All 636 U0 positions, 450 U3 blocks, +2480/-2481 and the effective
630 positions, +2480/-1514 stay fixed. Updated five local digests.

The original 17 private sites become 12 in the named translation units.
All ten painter bindings and both cfpu_def.h bindings are XP lines.
Including -iquote adds two more original bindings, reset.c to bios/host_def.h
and illegalp.c to system/error.h. Verified both with GCC and the fixed
blobs. The final scan found 39 distinct mirror-to-Compat imports, 25
interface and 14 exact original overlays. The overlay contract checks
the source, quoted or angle-bracket spelling and resolved provider.

### Seven-area follow-up

1. Performance. There is no changed executable C statement, data layout
   or workload. The compiler database and Node checker run at validation
   time only. No guest performance claim.
2. Complexity. Production and test C cyclomatic deltas zero. For the
   mixed-language gates count decision sites separately (CMake if,
   elseif, foreach, while and JS if, for, while, case and ternary).
   The x86 checker goes from 29 to 40 including its CMake launcher,
   its negative suite from 1 to 2 and test ownership from 25 to 29.
   The extra decisions cover actual lookup and authorization. A table
   records overlay bindings and a separate table records fixture users.
3. Boundaries. One Node lookup implementation replaces the CMake
   heuristic. Headers inherit each includer's search context. Uncompiled
   files use static project roots. This is a literal include check for
   the current GCC builds, not a general preprocessor.
4. Simplicity. P5 C/H +7/-7 across 11 paths including four pure renames.
   Test gates +30/-0, repository checks +145/-104, root CMake +2/-0.
   No forwarding alias, new runtime path or duplicate resolver.
5. Dependencies. Only platform_failure_smoke and text_console_compat_smoke
   in Compat tests may create real hardware via the Machine interface.
   The PCM probe is limited to audio_first_delivery_smoke and sound_smoke.
   Shared Lib fixtures require the provider graph and a matching consumer.
6. Correspondence. Both added suites failed with P4 rules. The VGA
   command resolved <../../../compat/ccpu/cfpu_def.h> to private Compat
   storage. The revised checker rejected that spelling and its mixed-case
   backslash variant in a relocated fixture and accepted the corresponding
   host_callbacks_interface.h. Tests cover local shadowing, wrong XP
   delimiters, ordinary Compat tests, wrong-way fixture edges and an
   unauthorized consumer even with the proper suffix.
7. Efficiency. Reused cached build trees and grouped identical include
   paths. Three focused cases passed before final table consolidation.
   Added the two stronger rejection cases to the full rerun.

Cumulative through P5 using `git diff -M --numstat 7b8e7b3b HEAD -- src test tools CMakeLists.txt`
and excluding docs and manifests as above. Production C/H 134 paths
+320/-319, test C/H 152 paths +1309/-1267. Root, source, test and
repository build or verification scripts together 19 paths +248/-121.

### P5 final qualification

Two x86 cached builds refreshed the timestamp and the prior executable
failed the new marker check. Background 213/213 in 311.03 s, native
desktop and audio 8/8 in 16.77 s. Matched all 221 registered names,
186 unit, 16 integration and 19 checks. Both softpc32.exe publications
in assets/binary and O:/assets/softpc-win95 matched the candidate
timestamp and SHA-256.

`2cd3689edab67cc1ffaa0ee05cc03f8eae81c18577d3e0787bf4529d6fac4621`

## P6 literal preprocessing and implementation ownership

Base 5dd160b6. Only the x86 repository gate and its existing negative
suite changed, apart from records and the required package. The production,
template, shared component and test trees have identical Git contents.
No XP projection or ledger input changed. The P5 effective 630 points
and 3994 lines therefore remain unchanged.

### Controls and self-review

1. Replayed the Machine debug.c GCC command before -o using -E -H -x c -
   with normal, block-comment, LF continuation and CRLF continuation
   spellings of compat/snapshot_stream.h. All four returned zero and
   selected that private header. P5 rejected only the normal spelling.
   P6 rejects all four in a relocated fixture using the same search order.
2. GCC entered host/src/nt_sound.c from Machine and failed later on
   dependencies. P5 accepted the include. P6 rejects it on ownership,
   independent of the exemption for original header names. The legitimate
   mirror nt_graph.h and the commented Compat platform interface passed.
3. The gate splices physical lines before replacing comments. It keeps
   quoted tokens intact. Fixtures cover escaped quotes, comment markers
   inside strings, a block with a false directive, a continued line
   comment and a legitimate white-box include.
4. Source ownership and dependencies are unchanged. The existing queue
   and sound owner tests still include quick_ev.c and nt_sound.c directly.
   No header alias or extra exemption was needed.
5. No executable C or test C changes, hence zero C complexity change or
   new guest workload. Only the repository scan normalizes each cached
   source text once. No guest performance claim.
6. Gate +10/-1 and controls +22/-0. With P5 decision counting the JS
   goes from 39 to 41 and CMake controls from two to three. One rejection,
   one token selection and one table loop cover the added cases.
7. Reused the existing resolver, fixture runner, cached build and case
   inventory. The approved small delivery covers all units and checks.
   Full integration remains part of numeric task closure.

The first CTest run caught Windows text conversion in the new CRLF
fixture. Its bytes were CR CR LF. Changed only the test to use explicit
NEWLINE_STYLE, inspected LF and CRLF bytes and reran the negative suite.
Both real queue and sound white-box tests passed unchanged.

### P6 small delivery

Two full cached x86 builds refreshed the timestamp. The prior EXE was
rejected. All 186 unit tests and 18 checks passed first time. After
the fixture-only fix the remaining check passed in CTest (29.87 s).
The combined 205 names exactly matched the unit and checks inventory.
No integration run in this delivery. Both publications matched the
package timestamp and SHA-256.

`30d5e065b8881cc17f91ab51cbed31c77853cf967de57a5822532332a754738c`
