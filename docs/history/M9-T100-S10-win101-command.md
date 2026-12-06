# M9 T100 S10: Win1 COMMAND investigation closure

Owner accepts and closes S10 on 2026-12-06: "那你把 S10收口了吧。然后 S11已经收口了。所以本T100目前所有S任务都收口了，但是T任务请给我保持开放，我后面随时追加新的S任务。"
Accepted deliveries: investigation P1 2a2bd54b and local media P2 b02e098d.
[Investigation and retained packet](../etc/evidence/softpc/m9-t100-s10-win101-command.md)
retain the original scope and evidence. DOS 6.22 reproduces the reported input
failure; the same 31 Windows files with DOS 3.30 accept VER. The delivered
disk additionally boots from its own hard disk without a floppy. No emulator
repair or guest binary patch was needed. The precise guest-internal
incompatibility was not traced instruction by instruction; closure does not
broaden those findings or claim all DOS versions were tested.

This closure changes documentation only. No source, test, EXE, configuration
or guest-media changes; no runtime rebuild/regression is needed. Documentation
governance, whitespace and build-residue checks pass. Scratch was already
retired after P2; the owner-requested external image remains available.
S11 remains closed, all admitted T100 S tasks are closed, and T100 remains
open for future owner admission. No new S is admitted by this closure.
