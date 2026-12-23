# Supporting Material Index

`etc/` contains owner-approved supporting material only. It never defines
active work, current architecture, rules, or queue order.

| Indexed subtree | Owner and purpose | Promotion or retirement condition |
| --- | --- | --- |
| `evidence/` | The creating task; reproducible audits, verification notes, and retained migration ledgers. | Retain while linked history/current design needs it; promote a current decision into `design/` or `rules/`, or retire it through an admitted task. |
| [KVM text publication study](evidence/softpc/t106-s65-text-study.md) | T106 S65 isolated A–D comparison. | Retain until the text design decision is superseded. |
| [BIOS large-HDD experiment](evidence/softpc/bios-large-hdd-experiment.md) | Historical CHS prototype and verification limits. | Superseded for BIOS CHS by [P138](evidence/softpc/m9-t102-s4-rounds.md#round-138-bios-chs). |
| [T106 build census](evidence/softpc/m9-t106-s36-build-reuse.md) | Compile owners and actual link consumers. | Frozen at 5afc8de0. |
| [T106 S41 RAM](evidence/softpc/m9-t106-s41-ram.md) | GCC paired measurements and guest checks. | Retain with the S41 decision. |
| [T104 Lib review](evidence/softpc/m9-t104-s1.md) | Ordered file decisions and batch qualification. | Retain with T104. |
| [T104 emulator review](evidence/softpc/m9-t104-s2.md) | Ordered file decisions and batch qualification. | Retain with T104. |
| [T104 Lib internal layering review](evidence/softpc/m9-t104-s3.md) | Ordered file decisions and batch qualification. | Retain with T104. |
| [T104 x86-debug review](evidence/softpc/m9-t104-s4.md) | Ordered file decisions and batch qualification. | Retain with T104. |
| [T104 x86-ibmpc review](evidence/softpc/m9-t104-s5.md) | Ordered file decisions and batch qualification. | Retain with T104. |
| `evidence/softpc/m9-t103-s1-*` | T103 S1 file order, structural review and delivery evidence. | Update through S1, retain with T103. |
| `evidence/softpc/m9-t103-s2-*` | T103 S2 file order, structural review and delivery evidence. | Update through S2, retain with T103. |
| `evidence/softpc/m9-t103-s3-*` | T103 S3 mirror identities, XP coordinates and comparison decisions. | Update through S3, retain with T103. |
| `evidence/softpc/m9-t103-s4-throughput.md` | T103 S4 guest timing and experimental controls. | Retain with T103. |
| `evidence/softpc/m9-t102-s4-*` | T102 S4 frozen file/point universe and per-round necessity evidence. | Update dispositions and predecessor links through convergence; retain with T102. |
| `evidence/softpc/m9-t102-s3-continuations.tsv` | T102 S3 paired C-VID rule timings. | Retain with T102. |
| `evidence/softpc/m9-t102-s2-review.tsv` | T102 S2 point review, old control outcomes and causal checks. | Retain with T102. |
| `evidence/softpc/m9-t101-s1*-controls.tsv` | S10–S15 frozen XP controls and dispositions plus S16 ordinary three-way counts. | Retain with T101. |
| `evidence/softpc/m9-t101-s15-templates.tsv`, `m9-t101-s15-units.tsv` | S15 template comparison and compiled unit hashes. | Refresh with template changes. |
| `evidence/softpc/m9-t101-s9-*.tsv` | S9 template counts and rendered hashes. | Refresh on reviewed changes. |
| `evidence/softpc/m9-t101-s8-*.tsv` | S8 per-point controls, template counts and rendered hashes. | Refresh on reviewed changes. |
| `evidence/softpc/m9-t101-s7-*.tsv` | S7 ordinary paths, roles and reviewed C-VID evidence. | Update with verified changes. |
| `evidence/softpc/m9-t101-s6-*.tsv` | S6 rendered hashes and template comparisons. | Refresh only with reviewed changes. |
| `evidence/softpc/m9-t101-s5-units.tsv` | S5 XP blob and pre-migration Git and working copy pins. | Preserve as migration evidence. |
| `evidence/softpc/m9-t101-s5-templates.tsv` | S5 original and peer template counts and roles. | Refresh on reviewed template changes. |
| `evidence/softpc/m9-t101-s4-dir.tsv` | S4 before and after XP deltas in manifest order. | Retain with S4 verification. |
| `evidence/softpc/m9-t101-s4-sites.tsv` | S4 selected differences by file, block, purpose and evidence. | Retain with the S4 directory table. |
| `evidence/softpc/m9-t101-s3-dir.tsv` | S3 enabled XP deltas for each delivery round. | Retain with S3 verification. |
| `evidence/softpc/m9-t101-s2-dir.tsv` | T101 S2 per-path enabled-branch XP counts and host-width review. | Retain with the S2 verification record. |
| `evidence/softpc/m9-t100-*` | T100 frozen file order, audit progress and original-first evidence; no existing exclusion-body records. | Retain with T100 audit history; update through the ordered audit. |
| `evidence/m9-t85-s7-ibmpc-import-ledger.md` | T85 S7 frozen IBM PC import and prior test-exclusion dispositions. | Retain through shared import acceptance; update only through a newly admitted corpus audit. |
| `evidence/softpc/m9-t99-s20-*.tsv` | T99 S20 frozen mirror file, conditional-arm and macro-state inventories with bounded x86/x64 observations. | Retain as audit evidence until superseded by an admitted mirror-selection audit. |
| `evidence/softpc/pristine-divergence-current.md` | T61 frozen MVDM/OpenNT inventory, per-file reasons and cleanup dispositions; old M1 table is separately marked historical. | Recompute during admitted mirror changes; T61 S6 reconciles every original member and final disposition. |
| `evidence/softpc/xp-sp1-hunk-semantic-audit-zh.md` | Owner-requested Chinese, per-file semantic audit of the XP SP1/OpenNT/local SoftPC A/B differences. | Retain while the XP SP1 mirror-rebase proposal is queued or active; replace only through its admitted hunk-level re-audit. |
| `evidence/m9-nxvm-lib-common-scope-feedback-zh.md` | Owner-requested Chinese feedback to NXVM narrowing the prospective common-library surface to present common capabilities and explicitly owner-directed near-term Linux/media capabilities. | Retain while NXVM library adoption is queued; replace after NXVM implements the requested scope and a new unchanged-import audit fixes the approved revision. |
| `evidence/softpc/m9-t41-s1-nonmvdm-lib-ledger.md` | M9 T41 S1 file-level disposition of every current non-MVDM production source during the NXVM lib import. | Retain through T41 closure; revise only through the admitted ownership audit when the reviewed NXVM manifest changes. |
| `evidence/softpc/m9-t41-palette-contract-issue.md` | M9 T41 evidence brief for the Win3.1 splash palette-channel regression, its SoftPC adapter cause, and the separate NXVM text-palette contract correction. | Retain through resolution and full-lib re-import; supersede with the verification record of that admitted repair. |
| `evidence/softpc/m9-t41-s5-console-design-review-record-zh.md` | Owner-requested Chinese retained decision excerpts and cross-audit for the active S5 Console-object/UX design review. | Retain through T41 S5 implementation and owner runtime acceptance; supersede only with an admitted final design/verification record. |
| `evidence/softpc/m9-t51-s1-lib-normalization-ledger.md` | M9 T51 S1 frozen source/build consumer and component-target ledger for the shared-library `types`/`console`/`ui-*` normalization. | Retain through T51 closure; update only through an admitted change to T51’s frozen migration universe. |
| `evidence/m9-t55-s21-kvm-corpus-rename.md` | M9 T55 S21 evidence for the mechanical keyboard/video/mouse corpus rename and its positive/negative naming gates. | Retain through S21 owner runtime acceptance; supersede only through an admitted shared-corpus rename. |
| `operations/policy/` | Current supporting procedures for source provenance, research material, external binaries, and license-decision boundaries. | Promote enforceable constraints into `rules/`; revise only through an admitted governance task or retire after an authoritative replacement. |

New supporting files require an owner-approved task and an indexed subtree or
exact-file row. `etc/` is not a shortcut for a new principal authority.
