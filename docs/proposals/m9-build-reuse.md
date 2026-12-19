# Build reuse investigation

Freeze the default cached Release x86 graph at 5afc8de0. Classify every
reachable compilation by source and effective command, then every archive
and executable by input object set. Distinguish cold graph multiplicity,
incremental work and actual archive extraction. Report evidence, reuse
candidates, configuration boundaries and limits. No implementation.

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
