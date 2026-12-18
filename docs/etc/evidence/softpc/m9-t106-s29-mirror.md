# T106 S29 P3 mirror decisions

Scope is two decisions on the 6c21b2c3 product, unchanged through d00ab9cf.
Both must have a production trace, controls and a retain or restore decision.
The other 650 sites were outside this delivery. No host timing policy change.

## Option ROM, XP base/system/rom.c line 585

Restore the UCHAR cast. The defect remains real for a hypothetical option
ROM. BIOS reset calls search_for_roms. With the prior test installing a
valid image through c_GetPhyAdd at C8000 and return code at 8003, XP
enters 0000:8003 instead of C000:8003. Both CPU archives failed the old
CS assertion in isolated runs. Reintroduce the segment correction and
the positive extension test before supporting such an image.

The shipped firmware.rc embeds only the 18832 byte VGA ROM at C0000
and BIOS pieces at F0000 and FE000. SAS calls rom_init, which maps
C0000 through FFFFF as ROM. host_rom_init installs no extension. The
physical bus ignores writes there. The snapshot archive copies memory
and page types from the running machine. It can preserve existing bytes,
but no supported installer supplies an extension. An externally altered
archive or a host-side write is outside this finding.

Replace the direct host insertion test with a check of the installed
machine. At 80 boundaries spaced 2 KiB apart in C8000 through EFFFF,
verify the ROM mapping and that a physical write cannot install 55 AA.
Run the scanner and retain all three CMOS shutdown/reset-return cases.
The new check passed with both isolated CPU archives.

## GC3 rotation, XP base/video/ega_writ.c line 684

Restore the positive-count condition in place of the redundant line
directive. The preceding line 500 mapping places ROTATION at 683 and
the brace at 685. With zero rotation the generic writer can stay selected
until another dispatch update. Historical 500000-store samples favored
the specialized writer (T102 S4 round 106). That experiment presupposed
a nonzero rotation followed by zero.

Disposable Release SPC486 probes linked the checkpoint fixture's machine,
firmware and audio doubles. Count all ega_write_routines_update calls and
the ROTATION case separately by zero/nonzero count. Use fresh processes
and overlay disks. Resume through reset for image, clock reset, archive
restore and CPU continuation. Inject Ctrl-Esc, Esc and F5 scan sequences
during the snapshot windows. No keyboard injection in the long boot runs.
Scan ROM signatures before guest entry. Times are observation windows,
not boot timings or assertions of desktop completion.

| Workload | ms | Updates | Nonzero | Zero | ROM signatures |
| --- | ---: | ---: | ---: | ---: | ---: |
| Windows 95 resume | 8031 | 635 | 0 | 0 | 0 |
| Windows Me resume | 8031 | 361 | 0 | 0 | 0 |
| DOS 6.22 boot | 6000 | 26 | 0 | 0 | 0 |
| Windows 3.1 disk boot | 25000 | 26 | 0 | 0 | 0 |
| Windows 95 boot | 65046 | 2525 | 0 | 0 | 0 |
| Windows Me boot | 85047 | 2105 | 0 | 0 | 0 |

The pre-change Me boot logged SAS writes above installed RAM at
power-of-two addresses. The probe completed. No timing conclusion uses
these diagnostics. Across 5678 updates the optimization had no opportunity
to help. This does not exclude a benefit for a different application.

For both CPUs the isolated VGA fixture counted seven nonzero transitions
and one return to zero. Current and XP dispatch produced identical expected
plane bytes after byte and word stores. Deliberately setting rotation to one
on the zero transition failed the new plane check on both CPUs. The final
fixture folds the zero case into the same loop, covering 1 through 7 then
0 for three bytes on four planes. No pointer identity requirement.

## Sweep and size

Searched src and test for search_for_roms, ADAPTOR_ROM, EXPANSION_ROM,
host_rom_init, setCS with UCHAR, setVideorotate, getVideorotate and
ega_write_routines_update with ROTATION. One scanner serves both windows.
Both EGA and VGA GC3 handlers notify the same dispatch. ev_glue selects
the generic writer and egawrtm0 applies data rotation. Those are separate
responsibilities. The other mask selection tests remain.

Audit-MirrorDiff with fixed XP a2f6d7c93aa4f11efc51147566d5961c59a8ef89
and 479 paths gives 82 different files, 656 U0, 467 U3, +2556/-2497.
The same six excluded deletions matched by payload hash (967 lines).
Effective 652 to 650, +2557/-1532 to +2556/-1530. rom.c now has no
effective sites. ega_writ.c retains the word-fill declaration only.

Git numstat against d00ab9cf gives two production files +2/-2 and two
test files +13/-23. The restored guard adds one decision. The cast adds
none. Each test replaces one loop with one loop. No new function, layer,
dependency, ABI, cache or device state. Reuse existing fixtures, two CPU
archives and the persistent Ninja tree. Isolated probe setup needed a
PowerShell path correction and earlier counter declarations.

## Qualification

Two complete x86 Release builds with the Ninja ccache presets passed.
The timestamp advanced from 18:15:37 to 18:20:10 on Dec 17 2026.
Both prior publications failed the freshness control as expected.
Both new EXEs passed, with identical SHA-256
69366a6629cc838d1e649b35f6d17e85fd009dc8b65a1dcfafb165873cc44fb0.
Both INI hashes stayed unchanged.

First pass 213/216 background and 8/8 desktop or native audio. Three
parallel timeouts passed serially on the same build with unchanged
limits: lib.test-boundaries-selftest 21.77 s, x86-debug.corpus-negative
11.47 s and x86-ibmpc.corpus-negative 6.49 s. Successful JUnit names
matched the full CTest inventory exactly, 189 unit, 16 integration and
19 checks. No skips. S29 remains open for owner acceptance.
