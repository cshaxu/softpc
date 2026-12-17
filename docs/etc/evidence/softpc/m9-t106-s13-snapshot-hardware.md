# M9 T106 S13 snapshot hardware evidence

S12 rejected the 16 MiB Win95 image after the eight-byte SCPW header
on a 48 MiB startup configuration. Matching RAM allowed restore even
with different startup media. Changing SB port, IRQ or DMA separately
or configuring COM/LPT files also prevented restore. No format change
or archive migration was needed.

Load now validates the RAM length against the core section, SAS size
and page map. It checks base images before committing attachments.
The same reset selects the archived or configured RAM, SB resources
and media. The CCPU reset inside c_cpu_init precedes sas_init because
rom_init uses linear sas_stores. In an intermediate build the second
Windows load stalled in diskette_post, drive_detect, motor_on and
c_cpu_simulate. Moving CPU reset ahead of SAS alone unblocked all five
loads. SAS now frees both RAM and the page map when resizing.
COM and LPT keep the local sinks. Printer and serial tests verify
append behavior. External output already written cannot be rolled back.

The cross-process cases use opposite sound profiles, 16 vs 32 MiB
and different media. The startup disk does not exist until after load.
They exercise both populated and empty saved floppy slots, resume,
redraw through guest code, and start with paging left on. A first
suite run caught a cold reset regression after ejecting the only disk.
Removed the unnecessary disk requirement and retained the FDC test.

A disposable integration probe used the actual VM driver and archives
with the fixture's host audio substitutes. In one process, load, check
paused, resume, observe running after 1200 ms, then stop. Win95, ME,
Win95, ME, Win95 consumed 18977907 and 52310480 bytes respectively.
RAM alternated 16 and 48 MiB, each with its own overlay base and
A220 I5 D1. Start then selected the configured ME overlay, 48 MiB
and A240 I7 D3. Both source snapshot hashes and the local INI stayed
unchanged. No desktop interaction or performance benchmark claimed.

The 15 production files changed +89/-112, seven test files +56/-32.
No XP, frozen component or wire changes. GCC x86 -O0 CFG score per
function is one plus excess outgoing edges. The sum across the nine
changed production C translation units went from 1053 to 1043.
Machine creation went from 19 to 15. The reset body grew from 12 to
16 with hardware selection and resizing. Machine peak fell from 19
to 16. The image reader grew from 20 to 21 for section capacity,
while restore dropped from 5 to 4. The peak across units stayed 31.
The old attachment accessor and startup path copying were removed.
No second decoder, machine, or guest-specific path was introduced.

The first qualification also timed out in the Lib types layout selftest.
It passed on the final package build in 95.35 s. The final background
suite passed 211/212 on first run. The x86-debug corpus negative case
exceeded 30 s under parallel load and passed alone in 9.73 s under the
same timeout. No test or limit was relaxed.

Two cached x86 builds refreshed the compiler timestamp. The previous
package failed the new timestamp check. Matching CTest names across
background and serial native sessions covered 220 cases
(186 unit, 16 integration, 18 checks).
Both publications matched the package and the new timestamp.

SHA-256 `9c880afc28ec4ef583ca03ac259ed4b6a6b8f4a5abd0488f20ff25ee92e7e4d1`
