# Reduce differences against XP SP1 on x86

Measure each batch against XP SP1 a2f6d7c93aa4f11efc51147566d5961c59a8ef89
under Source/XPSP1/NT/base/mvdm/softpc.new. The
[ordered ledger](../etc/evidence/softpc/m9-t100-s23-dir.tsv) and
[prior audit](../history/M9-T100-S23-reduction-proposal.md) provide the
starting inventory. Use LF-normalized native Git counts, report logical
sites separately from context hunks and verify the full manifest each round.

## First step

The sole SoftPC target is i386 Windows. Remove the x64 package and
its preset family. Refuse non-x86 configuration and deploy only the
x86 candidate with recovery, timestamp and digest checks. Preserve
both guest CPU test profiles. Keep the standalone test supervisor and
shared projects independent of the product target.

## Later review candidates

Re-evaluate native-width GDP and pointer adaptations in directory order.
Recheck generated tail calls against surviving same-file parent reads.
Other leads include SAS page counts, quick-event linkage, PIT wire IDs,
VGA dirty spans, the empty-drive diagnostic mapping, mouse and sound
snapshot state, and MIDI prefix ownership. The former dual-host probes
are historical evidence. Re-establish the production caller and XP
metric before touching each site. No further source batch is admitted
with S1.

## S1 P1 verification

The root project accepts i386 only. Its three configure, six build and
four test presets all select x86. An explicit x64 configuration failed
before compiler detection. The preset gate and its dual-preset rejection
fixture passed. The external headless-run supervisor remains a test tool.

Two full cached Ninja builds refreshed the embedded timestamp at
23:34:44 and 23:34:48 on 2026-12-11. The old package failed the fresh
timestamp check. Build.cmd --no-pause published the PE32 i386 image at
23:34:56. The package and candidate SHA-256 both equal
`0c90a8277dcc715992ae6dfc5a02babd0d5f297d841d24d734c7fbd2c3569748`.
A staged x64 file was rejected without replacing the destination.
An interrupted transaction blocked publication and recovered its original.
A legacy two-image journal was refused and preserved for the prior tool.

The complete rerun passed 204 background cases (182 units, 15 checks,
7 integrations) and 8 serial native integrations (5 desktop, 3 audio).
The first runner was still active outside the sandbox when the rerun
started. Both exited successfully. Count each test once. Documentation
checks and the updated negative fixture were also rerun separately.

Against 8cd05142, git diff --numstat over CMakeLists.txt,
CMakePresets.json, tools/Build.cmd, tools/Publish.cmake and
tools/Verify-DocumentationGovernance.cmake gives +110/-196, net -86.
No production or test source changes. XP mirror delta is zero sites
and +0/-0. The repository no longer ships softpc64.exe. Existing
external installations, INI, media and caches were left alone.
