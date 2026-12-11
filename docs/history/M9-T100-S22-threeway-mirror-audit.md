# M9 T100 S22 Three-way Mirror Audit Closure

Owner accepted and closed S22 on 2026-12-11:

> 验收通过，加载播放 MIDI 的快照不再重启了。提交新snapshot，收口本S，保持T100开放，确保工作区干净。

T100 remains open. This closure does not close S19, S21 or Td S25.
The [retained proposal](M9-T100-S22-threeway-mirror-audit-proposal.md)
records the admitted changes and their evidence. The
[remaining audit](../etc/evidence/softpc/m9-t100-s22-remaining-audit.md)
and its frozen inventory retain source conclusions, downstream recommendations
and unverified runtime boundaries. Owner acceptance does not certify every
NTVDM64 path or every shared source file at runtime; NTVDM64 was not modified.

## Delivered baseline

- P9, 4a187af0: retain the four existing quick-event calibration values across
  snapshot restore, before queue conversion, and rebaseline existing calibration.
  SCP8 has no legacy compatibility, fixed multiplier or second timing mechanism.
  Production +21/-2; tests +29/-2; XP mirror increment +15/-0.
- P9 passed both complete architecture suites: 182 unit tests, 15 integration
  tests and 15 gates each. The format assertion and manifest hash failures were
  corrected and rerun; these are not first-run clean results. Same-fixture negative
  control, cross-process/architecture restore and bounded MIDI replay are recorded
  in the evidence, independently of the owner's subsequent manual acceptance.
- P10, 20571525: remove 42 XP-relative added lines at 28 proven redundant guard
  points. No change to P9 semantics or non-mirror production/tests. Both full
  cached builds, 182 unit tests and 15 gates per architecture passed, followed by
  dual EXE publication. P10 did not claim a new integration-suite run.
- P11, 55240886: migrate the three owner-named acceptance snapshots to SCP8,
  verify preserved original payload bytes and actual loads with published x64.
  No legacy reader or converter was added to production. Migration probes were
  retired. The new owner snapshot below supersedes the package's P11 asset.

## P12 owner snapshot and closure

Commit the owner's current assets/binary/snapshot unchanged:

| Property | Value |
| --- | --- |
| Format | SCP8 |
| Bytes | 18658972 |
| Section bytes | 17831622 / 617659 / 209651 |
| SHA-256 | d14435b1b49aebaa970838ef743132b6398bcc20643ab85080c9e4d34ade674a |

The format, all three section extents and final file boundary were checked.
Owner reports that loading the MIDI-playing snapshot no longer restarts the
machine. This P contains only the snapshot and governance closure; it does not
change source, tests, build scripts or EXEs and does not repeat the existing
build/test delivery. Documentation gate and actual diff review cover closure.

Published EXEs remain the verified P10 artifacts:

| File | SHA-256 |
| --- | --- |
| softpc32.exe | 24cf4a25ebafe0018437d44f0a0e84a72a3a40d4bebab2e051b8956971e3deab |
| softpc64.exe | 1c6ac961a7ffd3f24d8207888916120fe4c27ba92a21c4821d73af97ca434af3 |

S22-owned comparison scratch is retired after evidence promotion. Reusable
Ninja/ccache roots are retained. S19, S21 and independent Win98/three-way input
scratch is preserved rather than deleted as part of another task's closure;
its presence is not a claim of a globally empty build directory. No running
user product or sibling build is stopped for this documentation/asset commit.

Closure checks: documentation governance and git diff --check passed.
Clean-Build --check reports retained t100-s19, t100-s21, threeway-audit and
win98-side-investigation inputs; the S22-owned child was removed. The global
residue check is therefore not reported as passing. These independent inputs
are preserved under the admitted non-interference constraint.
