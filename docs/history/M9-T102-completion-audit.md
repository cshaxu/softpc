# M9 T102 completion audit

The owner closed T102 through S4 on 2026-12-13 and admitted T103.

> 好，收口S4和T102，准入T103.不过，不是性能优化，是性能+架构优化

## Request and delivery review

Review covers the main tree from 692f23d0 to d4a32426. The final
qualification uses the latter production sources, including P155.

| Step | Request and disposition |
| --- | --- |
| [S1](M9-T102-S1-hardware-acknowledgement.md) | 6168ad27 restored the symbolic CPU event and tested actual host delivery for -1, 0 and 255 on both profiles. No mirror change. |
| [S2](M9-T102-S2-mirror-review.md) | c7d61605 reconciled 903 differences, including prior failures. The review passed the viable candidates to S3. |
| [S3](M9-T102-S3-mirror-reductions.md) | f2293537 and 370548ee reduced nine sites and 35 lines, reviewed snapshot and C-VID ownership and resolved six questions. The remaining VGA pitch case was transferred to S4 and fixed in P155. |
| [S4](M9-T102-S4-mirror-convergence.md) | Through d4a32426, rechecked the complete mirror, reduced redundant adaptations and delivered separately admitted device fixes. All remaining differences have a recorded disposition. |

## Final state

The original controllers and renderer own guest behavior. Compat owns
host interfaces and serialization. Machine owns lifecycle. The CPU
thread wrappers and the extra clear template are gone. XP SP1 blobs
and the peer tree remain independent of production builds. The
effective XP comparison counts expanded C zero times. On the same
basis, S4 moved from 888 sites and 6284 lines to 818 sites and 4952
lines. Six unconnected deletions totaling 967 lines are excluded at
both ends. The final raw projection has 479 paths, 84 differing,
824 U0, 603 U3 and +2629/-3290. Effective +2629/-2323.

Tracked changes from git diff --shortstat 692f23d0 d4a32426 by path:

| Area | Paths | Added | Removed | Net |
| --- | ---: | ---: | ---: | ---: |
| Mirror and templates | 63 | 1708 | 2072 | -364 |
| Compat | 19 | 299 | 529 | -230 |
| Machine | 5 | 7 | 34 | -27 |
| Tests | 27 | 2723 | 470 | +2253 |

No open T102 debt remains in TODO or Queue. The former runtime
performance candidate now belongs to T103 with architecture added.

## Final large five

Full cached x86 build and repeat, stale executable rejection,
184/184 unit tests, 15/15 integration tests and 17/17 checks passed.
Both published softpc32.exe copies match SHA-256
`10f9bc1930e1fc6907827b79ef8358c116e29a004d8f96f7ecb17f51e344fc6a`.
The Win95 publication committed before cleanup was blocked by the prior
instance. After authorized exit, journal recovery completed. The packaged
EXE and both destinations matched. The final run left both INIs and all three existing snapshots unchanged.
The closure delivery includes the requalified executable and records.
