# M9 T106 S12 quality evidence

The previous paired projection did not expose a changed #if with equal
arm counts and identical bodies. The new conditions array records guard
coordinates separately, including continued lines and leading spaces.
A rejected arm can control a later retained arm. A rejected suffix with
no retained alternative is skipped. Tests distinguish those cases.
The existing research parser still rejects ambiguous alignments and
does not evaluate general C expressions.

Ran Audit-MirrorDiff --selected-original-repository with XP SP1
a2f6d7c93aa4f11efc51147566d5961c59a8ef89. Independently compared the
old and new selectedBodies text and both source-line maps on 442 Git
blobs against the worktree. All matched. The 37 template pairs still
account for 70 edits. Total 479 paths, 82 different, 636 U0 and 450 U3,
+2480/-2481, or 630 sites and +2480/-1514 after the same six whole
deletions are excluded. No mirror or template rewrite.

One condition changed at base/inc/ios.h line 23 on both sides.
SOFTPC_STANDALONE selects 65536 entries instead of 1024 in both CPU
preprocessor checks. Keep this condition. See the [PIC control](m9-t102-s4-rounds.md)
at 0420 and 0421, and verify_io_port_isolation in device_contract_smoke.
The current device_contract_eoi case checks the real poll state.
There is no build or runtime dependency on XP or another project.

Two reporting tools +21/-10 and their tests +19/-0. One private guard
comparison, no production or runtime flow change. The S11 accounting
correction uses committed Git numstat, +114/-93, unchanged net +21.

The initial two native package cases failed at stage 16 after the console
displayed nxvpause and ?pause instead of pause. The fixture issues pause
at package_smoke.c:451. Origin of the extra characters is unknown.
Both variants passed three consecutive runs each, then the full native
selection passed 8/8 on the same candidate. No test was disabled.

Two cached x86 builds refreshed the compiler timestamp. The previous
package failed the new timestamp check. Matching CTest names across
background and serial native sessions covered 220 cases
(186 unit, 16 integration, 18 checks).
Both publications matched the package and the new timestamp.

SHA-256 `67a482e067112b499ce5dfa54a7b0963c86d1dec08fbc39ed56fd9b8c40c2010`
