# T106 S23 P5 snapshot digest batches

The Win32 Base implementation already uses incremental CNG SHA-256.
The packet evaluates the digest, without skipping any comparison or
changing hashes. The smallest lever is the batch used by the Storage
owner before base_sha256_update. For each block it performs an absolute
seek, exact read, hash update and optional per-page visitor. Nothing
can presume a callback left the file position unchanged.

Use fresh x86 Release SPC486 processes for snapshot.95 and snapshot.me
with read-only locks on the original images and overlay storage.
Measure QPC before machine creation to successful state load, excluding
resume. Rebuild only medium.c with a different multiple of the 4 KiB
page. Each diagnostic includes a checked restore. This code runs before
guest execution and does not select a CCPU variant. S22 measured the
bulk SHA-256 cost. These trials measure total restore, with no claim
of faster SHA instructions.

The screen permutes 64/16/256 KiB in all six orders. An independent
quiet repeat pinned to logical CPU 8 uses ABBA BAAB ABBA, A 64 and B
256. Each row gives seconds in run order for that arm.

- Screen, 95, 16 KiB. 1.072067, 1.078404, 1.08914, 1.084569, 1.23711, 1.06407. Median 1.081487.

- Screen, 95, 64 KiB. 0.945716, 0.921665, 1.068239, 0.96181, 0.909359, 0.94939. Median 0.947553.

- Screen, 95, 256 KiB. 0.887086, 0.880649, 0.914965, 0.899062, 0.905359, 0.899165. Median 0.899114.

- Screen, me, 16 KiB. 2.157502, 2.119321, 2.130717, 2.134379, 2.167677, 2.254097. Median 2.145941.

- Screen, me, 64 KiB. 1.864428, 1.807933, 1.879923, 1.863776, 1.944612, 1.895437. Median 1.872175.

- Screen, me, 256 KiB. 1.744738, 1.761624, 1.744075, 1.7932, 1.822695, 1.880526. Median 1.777412.

- Repeat, 95, 64 KiB. 0.917076, 0.911918, 0.916709, 0.918627, 0.957045, 0.938246. Median 0.917852.

- Repeat, 95, 256 KiB. 0.898714, 0.900094, 0.907865, 0.881897, 0.905539, 0.893085. Median 0.899404.

- Repeat, me, 64 KiB. 1.911651, 1.997399, 1.890638, 1.900723, 1.94939, 1.909713. Median 1.910682.

- Repeat, me, 256 KiB. 1.879674, 1.866374, 1.834418, 1.881151, 1.913201, 1.951472. Median 1.880413.

The larger batch saves 5.1% on each image in the parallel screen.
Quiet reductions are 2.0% and 1.6%, with 6/6 and 5/6 pairs faster,
respectively. Costs include an extra 192 KiB of temporary stack per
call. The 16 KiB variant consistently costs more. A private extension
of storage_read_smoke compared 64 pages plus seven bytes with two
changed pages. The original required five reads and the candidate two,
both matching an independent digest, ordered callbacks and the complete
overlay after subsequent writes and fills.

## Decision

Keep 64 KiB. The quiet repeat saved 18 and 30 ms at load. It gives
no evidence of a benefit to guest execution. This is a change in the
frozen shared Storage caller, outside the Base hash experiment. The
additional temporary stack has not been qualified for other consumers.
No change to Storage, Base, their manifests or tests.
