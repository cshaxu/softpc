# Build reuse investigation

Freeze the default cached Release x86 graph at 5afc8de0. Classify every
reachable compilation by source and effective command, then every archive
and executable by input object set. Distinguish cold graph multiplicity,
incremental work and actual archive extraction. Report evidence, reuse
candidates, configuration boundaries and limits. P1 was investigation only. P2 through P5 qualify the four groups below in order.

## Findings and optimization order

The [census](../etc/evidence/softpc/m9-t106-s36-build-reuse.md) maps 478
paths to 831 compile edges and 158 actual final links. The full graph
describes invalidation exposure. A warm build skips unchanged objects.
The prior log ends with the required main.c timestamp refresh and product
link. Do not remove freshness verification or count cold work as daily cost.

1. Share firmware.rc first. All 24 flag combinations produce the same COFF
   object. Replay the 64 original windres commands into isolated outputs
   with eight workers, interleaving one launcher compile in AB BA AB order.
   Every hash matched. Full samples in seconds were 6.914, 6.313, 6.450
   against 0.321, 0.293, 0.310. Use one resource OBJECT target directly
   in the launcher and 63 tests. Preserve ROM dependencies, identity checks
   and resource IDs 101 through 103. Check embedded bytes in every EXE,
   rebuild on each ROM change and verify no-op behavior. Avoid archive
   extraction for a resource without a referenced symbol. This saves 63
   edges when invalidated. The median gap of 6.14 s excludes linking and
   competing Ninja work. A shared object alone does not reduce relinks.
2. Partition the two machine builds by actual CPU dependence. Of 253
   pairs differing by SPC486, 151/165 CPU, 82/83 device and 5/5 Compat
   pairs match both preprocessing and object bytes, including all 34
   generated C units. Reuse common objects inside both existing archives.
   Keep fourteen CPU sources and tape_io.c separate. Six SPC386 objects
   never enter any link (bswap, cmpxchg, invd, invlpg, wbinvd, xadd).
   Check source ownership and instruction tests before omitting those six.
   Require an automated dual-profile comparison on relevant input changes
   before sharing, including transitive headers. Measure its cost outside
   the daily fast path. The 238 pairs are an upper bound. Preprocessing
   all 566 candidates took 265.1 s at six workers and cannot be a routine
   extra pass. Preserve both CPU suites and compare final guest behavior.
3. Reuse the two exact C command pairs first among fixture candidates.
   Investigate the four owners of config.c, sb_midi.c, nt_sbmid.c and
   integration machine_fixture.c and three owners of composed_machine.c,
   extensions.c, mirror_driver.c, snapshot_stream.c, nt_sbmxr.c and
   sb_pcm.c. Keep test assertions, mocks, fixture-local definitions and
   production include visibility separate even if current bytes match.
4. For frequent VM changes benchmark incremental LTO in isolated,
   target-specific caches against the current launcher-only cache. Never
   share a writable cache across concurrent linkers without locking.
   debug.c, c_main.c and c_page.c reach 49 links (38 default and 11
   SPC386). Six-worker map replay took 121.17 s elapsed. These links
   accounted for 519.49 of 723.72 summed process seconds including wait
   time. This measures whole links, not LTO alone. Check cold, warm and
   single-edit rebuilds, disk cost and guest throughput before adopting.
   Preserve process isolation and test coverage. Removing repeated library
   arguments alone has no demonstrated benefit.

## Scope check

No executable, architectural dependency, complexity, source/test pairing
or deployment change. Reused the stable graph, isolated all replay output
and checked documentation. No product regression run or publication.

## P2 qualification

Replaced the 64 per-target RC compilations with a single direct object
while preserving all 64 consumers. In the isolated CMake trial the first
host-default windres output was x64. Applying the repository pe-i386 flag
matched all 64 original hashes. Touching each of the three copied ROMs
rebuilt the object once, followed by a no-op. The real graph now has
768 compile edges. Reading RCDATA 101 through 103 from every linked EXE
as data verified all 192 payloads against the pinned ROMs.

Global full delivery used consecutive builds (81.635 and 4.037 s),
both publications with preserved INIs and 189 units, 16 integrations and
20 checks passed in 54.12 s. Concurrent trials affect elapsed timings.
Root CMake +5/-5, no new decisions, no runtime, test or layering changes.

## P3 profile split

The shared list now feeds both archives once. Only the 15 distinct
sources identified by the census feed both profile-specific targets.
Keep all six unused SPC386 objects in the source contract so they still
receive compilation coverage. No CPU selector, C-VID change or new runtime
dependency. The forced two-line GCC header makes direct and transitive
SPC486 uses fail on shared inputs. This avoids a daily preprocessing pass.
Thirty checks on the real shared and variant compiler options covered
direct and nested ifdef, defined, numeric if, SPC386 and comments/strings.
All 529 C commands matched the isolated candidate after root normalization.

Four-way uncached replay took 194.898 s for 268 objects against 293.482 s
for 506 (one run each, concurrent load). This first probe poisoned the
defined token directly. The final header undefines it first to avoid a
warning. A separate BA AB trial on 13 sources using that header produced
identical objects in 13.501 and 8.869 s against 14.357 and 14.761 s for
26 compilations. These are isolated rebuild costs only. The initial
absolute-path replay changed separators in c_reg.c's __FILE__ string.
Comparing with the original spelling removed that discrepancy.

Each archive retains 253 members. Of 506 old object references 504
matched directly. Both c_page.c matches required a fixed LTO random seed
(the first probe accidentally included the guard twice, corrected for all
three configurations). IRQ smoke linked the same 261/255 project members
on SPC486/SPC386. The new grouping changes PE layout. Repacking the new
objects in the original Ninja archive order reproduced both original EXEs
byte for byte with PE timestamps disabled. Compile database order was
insufficient for that control because it lists Compat before devices.

Global full delivery passed 189 units, 16 integrations and 20 checks in
55.71 s. The first build invalidated the common objects and took 247.205 s,
the second 5.471 s. Both releases verified. CMake +28/-29 and a two-line
compile guard, one fewer explicit CMake if, no runtime or test-source change.

## P4 test object reuse

Share four test-only OBJECT targets across ten executables. Integration
machine_fixture.c had four owners, mirror_driver.c three, nt_sbmid.c and
sb_midi.c two test owners each. The product keeps its separate audio
objects. Only the test targets receive the unified assertion policy.
No shared executable, new mock, or test source change. Other candidates
retain distinct production, assertion or device contracts. Compile count
is now 523. All eleven former test objects matched their four replacements
by SHA-256. The isolated graph retained each of ten direct object name
multisets. Actual CTest names, commands and properties matched P3.

Two-worker forced rebuilds in AB BA AB order, seconds for these inputs:

| Cache | Before | After |
| --- | --- | --- |
| Warm | 1.949, 1.916, 2.062 | 0.841, 0.854, 0.923 |
| Disabled | 10.523, 10.083, 10.770 | 4.756, 3.893, 3.736 |

The initial invalid CCACHE_DISABLE=false trial was discarded. Warm runs
unset that variable and disabled runs set it to 1. The median savings
were 1.095 and 6.630 s respectively.

Global builds took 14.601 and 4.875 s. Both publications verified and
189 units, 16 integrations and 20 checks passed in 51.546 s. CMake
+30/-25 with two fewer assertion-selection branches.

## P5 incremental machine links

Keep the existing Ninja/GNU 16 condition. Propagate cache options from
the two machine archives to each final executable. The launcher keeps
its own cache. MinGW warns about missing file locking. Directory creation
precedes linking and each concurrent target has a distinct directory.
One active build per tree remains mandatory. All 49 machine links and no
other links received the option out of 158 executables.

Isolated IRQ smoke link times in seconds. Each pair compares the same
command with PE timestamps disabled and an independent cache of size 8.

| Profile | Cold off/on | Three warm off | Three warm on | Non-LTO fixture edit off/on |
| --- | --- | --- | --- | --- |
| SPC486 | 8.660/9.415 | 7.912, 7.802, 7.397 | 2.717, 2.292, 1.720 | 6.110/1.191 |
| SPC386 | 8.378/9.516 | 7.704, 7.682, 7.281 | 2.857, 2.453, 1.813 | 8.447/4.999 |

All 16 pairs including LTO changes, relink and restore matched in executable
content. The initial SPC386 edit selected the wrong fixture and was rerun
with the correct profile. LTO changes caused new entries. No speedup assumed
for a miss. Removing repeated library arguments changed both comparison
binaries and gave inconsistent timings, so archive lists remain unchanged.

The first full build with new cache flags took 76.464 s, then 6.386 s.
Both releases verified against the same timestamp and SHA-256 with unchanged
INIs. Global full passed 189 units, 16 integrations and 20 checks in
52.743 s. Rechecked 192 ROM payloads in the final 64 resource consumers.

A separate eight-worker replay of all 48 machine test EXEs used the final
link commands with PE timestamps disabled and import outputs suppressed.
With the two incremental options removed it took 72.810 s. With isolated
copies of the populated target caches it took 27.561 s. All 48 pairs had
identical SHA-256. This is one off/on sample excluding the launcher and
cache copy time. The populated caches for 49 targets occupied 24,634,641
bytes at measurement. Fresh links still pay the cold cost.

## Delivery review

Each technical run included desktop and native audio. Published SHA-256:

| Part | Digest |
| --- | --- |
| P2 | dfaed0e09b2fb0431813982652af876133a4520796ff2b2b30dd6fdeae63f16f |
| P3 | 016b542114f2451c9ce88347259f8e0b03827deac4b031efab82e9cff1b91bd3 |
| P4 | 383b9169bfd856473ea5a9ab7fcc6ea16ff3b27022b5924d386b6b2923824847 |
| P5 | b9806966e496b4a9ce6166a413d48cbde733b13b362081adbf1dfbe84fae7983 |

Relative to P1, root CMake +72/-63 and one two-line build-only guard.
The root script has 19 to 16 if/elseif sites and 20 to 23 foreach sites,
a flat combined count. Runtime and test cyclomatic complexity, files and
line counts are unchanged. Source ownership and dependencies remain in
their original layers. Only root composition and compile policy changed.
523 commands cover the original 478 paths, with no identical normalized
commands left. All 45 additional compilations retain distinct flags.
The reductions concern invalidated work, not an unchanged daily run.
Parallel experiments and a single integration owner avoided concurrent
builds on the same tree. The isolated full replay revealed the cost of
forced cache invalidation, so prefer focused probes before full delivery.

## Closure

The owner accepted T106 S36 through P5 at b1bf79e7. P2 through P5 each
passed all 225 checks and tests. The final graph has 523 compile edges
for 478 paths. Both releases and the remote branch were verified.
T106 remains open.
