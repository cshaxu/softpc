# M9 T106 S16 snapshot load latency

Owner accepted P4 at ff68642e. S16 is closed. T106 remains open.
The [brief](M9-T106-S16-snapshot-load-proposal.md) and
[measurements and review](../etc/evidence/softpc/m9-t106-s16-snapshot-load.md)
cover P1 instrumentation, P2 contiguous Storage reads, P3 Base and Storage
digests and P4 verified medium transfer. Compat keeps archive ownership.
Exclusive conflicts require a new check after detaching the live medium.

Against 0ff23afa, git diff --numstat through ff68642e over tracked C
and headers gives eight production paths +294/-184 (net +110) and
three test paths +129/-31 (net +98). Mirror and template changes were
zero. The final cached x86 candidate passed 188 unit, 16 integration
and 19 governance checks. Both published executables matched the
recorded digest on acceptance. The archive format is unchanged.
Shared packages remain frozen. Native Linux execution was outside the
Windows qualification. The broader repeated-work review follows in S17.
