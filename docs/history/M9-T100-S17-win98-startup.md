# M9 T100 S17 Win98 Startup

Owner closes S17 on 2026-12-10 and requests submission of the investigation
record. T100 remains open; S18 is ordered future optimization, not activated
by this closure.

Production delivery ba8cfec32f37b63828982c114991e3752d7aa741 repairs RTC register
B initialization and absent-drive SENSE status. Its production change is
+5/-0, tests +33/-0. Cached x86/x64 builds and publication completed, with
406/406 background/native cases passing. The actual installation subsequently
progressed through hardware and personal settings to the desktop. See the
[evidence](../etc/evidence/softpc/m9-t100-s17-win98-startup.md).

The later WELCOME divide exception is independently reproduced and traced to
a PIT/VTD performance-counter plateau. Task-only running-clock prototypes
reach the normal Welcome page; focused x86/x64 assertions cover elapsed count,
IRQ requests, paused time, snapshot phase and clock failure reporting. These
experiments are not published fixes or full qualification of a PIT redesign.
The owner decides the observed application impact does not justify the broader
timer behavior change and requests closure. The proposed estimator removal,
PIT clock port and snapshot-format change are withdrawn without implementation.
No claim is made that the delivered EXEs fix WELCOME or that its calibration
is proven to serve animation exclusively. Transient display distortion and
separate diagnostic exceptions are not claimed repaired.

Closure scope is the accepted two-device delivery and completed investigation,
with the broader PIT repair explicitly declined. No new guest patch, old-format
compatibility path, public-package change or production change is delivered
with this documentation-only closure. The supplied investigation snapshot and
package configuration are not changed by closure. No additional runtime suite
or EXE publication is warranted for the documentation change.

S17 diagnostic processes and scratch are retired after promoting results into
the evidence record. The independent Win98 side-investigation directory is
preserved; global cache-only cleanliness must not be claimed while it remains.
The actual closure diff, documentation gate, published artifact identity and
remote commit are checked before reporting completion.

Cleanup verification finds no remaining S17 process and removes its disposable
directory. The global cleanup check reports only the preserved independent
side-investigation directory, so that check is explicitly not a cache-only pass.
Published SHA-256 values remain 5ceb7f116d8776ee9e3ca7d12a68f46738600fe345380bf8d602deb9e097d254
(x86) and 520fc3b609cc03413ad505fffc25508d0579155cf854e6fc52af73aa7293bed1
(x64), matching P1. The first documentation-gate attempt required the exact
open-task waiting marker; CURRENT now supplies it without falsely closing T100.
