# M9 Td S29 documentation audit

## Coverage

At ddb4dba9 the [ledger](../../../history/M9-Td-S29-documentation-audit-proposal.md)
covers 1,419 tracked documents. Enumerate with `git ls-tree -rz --name-only ddb4dba9`.
Select .md, .tsv and .txt case-insensitively, excluding CMakeLists.txt.
This gives 877 Markdown, 538 TSV and four text documents. Images, manifests,
configuration, scripts and source are reference material.

| Reviewer | Paths | Count | Review |
| --- | --- | ---: | --- |
| Coordinator | AGENTS, CONTRIBUTING, docs guide, rules, states, proposals | 21 | Authority, status, task allocation, commands and independent link scan |
| Design | README and docs/design | 6 | Product behavior and build contracts |
| Archive | docs/history and docs/etc | 1,374 | Encoding, references, headings, tabular shape and selected historical claims |
| Components | src, test, tools and assets | 18 | Local instructions, dependencies, paths and nine driver hashes |

Every path received a structural check. Unflagged paths have no issue
identified by those checks. Historical claims were sampled. No historical
run was repeated, no guest driver was installed and external URLs were
not tested. All coordinates below use the frozen tree.

## High priority

1. **Build and verification owners.** EXECUTION lines 20–21, 96, 108 and
   190 retain dual-host verification or permission to publish softpc64.exe.
   CODING rule 78 still refers to x86/x64. Root CMakeLists lines 30 and
   309 require i386 and name softpc32. Publish.cmake line 48 agrees.
   Distinguish x86 host, SPC386/SPC486 guest profiles and the x64 test
   supervisor. Preserve historical dual-host evidence. Acceptance requires
   one current package contract consistent with presets and publisher.
2. **Test documentation owner.** Design CODING 159–167 and test/README
   44–51 should use one qualification recipe. CMakePresets 50–53 excludes
   both native labels in background runs. Desktop alone omits three audio
   tests. Use the Ninja/ccache recipe and serial native union in README
   148–168. Compare the union with CTest discovery (212 + 8 at baseline).
   Correct test/README 26–28. Both package cases use the generated overlay
   INI and installed Win3.1 disk in CMakeLists 954–971. They do not prove
   that the user's INI was tested.
3. **Product and media owners.** README 35–38 describes console as shipped.
   The tracked INI line 17 selects window. Console is the program fallback
   in product/main.c. Avoid duplicating a mutable owner setting. Add save
   and load to design/UI 33–40 and 61–68. Product extensions.c 56–98 allows
   save while running or paused, load before start or after stop. Both
   succeed paused. Move the hardware contract out of the SB paragraph.
   Explain archived direct-write modes, required base images and local
   output paths. Check the matrix against monitor tests.
   Both mpu401-win9x and sb20-win9x README.TXT line 4 refer to absent
   floppy images. Supply a procedure using the tracked INF and driver
   files with user-prepared media. Identify package defaults and IRQ7
   conflicts separately from configurable SB hardware. Verify the
   instructions from a clean checkout. Leave the owner INI untouched.
4. **Separate implementation review for the App boundary.** Design
   ARCHITECTURE 33 and 108–109 prohibit App access to Compat. Product
   config.c 3 and 123–128 imports compat/sb_resources.h for three flags.
   CMakeLists 51 exports the include root. The x86 compile command for
   config.c contains both src and src/app-softpc. The boundary script
   (20–32) maps this prefix under app-softpc only for the mirror, so the
   real check returns success. Put the shared resource values on the
   existing VM configuration contract or its neutral input header. Resolve
   actual target include roots in the gate and reject a Product-to-Compat
   fixture. Preserve one encoding and rerun all eight SB combinations.
   Do not weaken the architecture rule to match the leak.

## Medium priority

- **Records owner.** QUEUE has no pending candidates. All 11 baseline
  proposals are linked under Previously admitted, three for open T106
  and eight for completed work. The T85 proposal still says open at line
  65 despite its completion audit. Retain original context, archive closed
  proposals with their tasks and repair inbound links together. The checker
  at Verify-DocumentationGovernance.cmake 74–81 searches the whole queue.
  Test that a history-only mention cannot satisfy candidate admission.
  The governance-row counter at 239–243 recognizes a bold prefix absent
  from the current linked rows. Test its actual format and an over-limit
  fixture before relying on it. Document the exact waiting-task marker
  needed for an open T during Td (157–158).
- **Shared owners.** src/emulator/README 134–143 omits test-root support
  required by test/emulator/CMakeLists 22, 27, 73 and 76. Link to the
  prerequisites in test/emulator/README 6–10 and test a clean export.
  Recheck the Windows-only description at 30–35 against the unconditional
  registration at 60–61 and portable fixture. Platform registration
  alone does not prove Linux execution. Clarify async ACK in the Window
  guide against window_interface.h 52–56. Coordinate upstream manifest
  updates before importing frozen files.

## Archive repairs

The coordinator and archive reviewer reconciled 53 unavailable inline
link destinations in 29 documents, plus three bad fragments on existing
targets. Exclude fenced and inline code, resolve relative paths from the
source parent, check exact Git names and compare decoded fragments with
heading slugs. The width expression in m3-t3-s1-boundary-and-cvid-width
line 44 is code. Do not count it as a link.

| Receiver and location | Count | Repair and check |
| --- | ---: | --- |
| Evidence T55 S19–21 and T104 S1–5 | 8 | Use `../../history/` and `../../../proposals/` respectively, updating the latter if archived. |
| History T99 S21–30 | 20 | Correct the two sibling TODO and QUEUE links per record. Use historical revisions where the recorded state matters. |
| History T66 snapshot proposal | 9 | Pin original source paths to the corresponding Git revision. |
| History T66, T73 twice, T82, T84 and Td S14 | 6 | Locate the retained proposal or its historical revision. |
| History T67 S1 and T81 S2, S3, S5, S6 | 10 | Replace machine-local executable links with historical artifact identities. |
| T100 S4 audit 134 and T102 S4 proposal 676, 717 | 3 | Use `#counting-convention`, `#round-132-sound-attachment` and `#round-144-winme-floppy-change-after-reset`. |

The records owner should validate the corrected links before enabling
a local-link gate. Quote the condition field containing a tab on rows
16–17 of m9-t99-s20-bfs-baseline-candidates.tsv. Reparse to eight fields
without losing the source comment. Preserve metadata preambles in other
TSVs. Fix the leading plus on the T55 S18 heading. Review historical M5
local media paths against DOCUMENT before replacing examples with relative
names. Preserve evidence identity and original quotations.

## Lower priority

Design owners should add M9 to ROADMAP after the historical M8 section,
include mvdm-templates and compat/devices in design/CODING 6–15, and
clarify single-instance versus configurable hardware in GOAL 12–17.
DOCUMENT calls root guides pointers only. Define the permitted quick-start
summary and link to canonical behavior and qualification instructions.
Keep the public entry useful. Verify current diagrams against tracked
directories and preserve the old milestone context.

These are recommendations. No corrections to the audited subjects or
changes to executable behavior were admitted by this review.

## Remediation review

The owner approved P2 through P7 after the P1 report. This section
records the dispositions of the findings above.

| Part | Verified result |
| --- | --- |
| P2 a494a061 | [Numeric T closure](../../../rules/EXECUTION.md#numeric-task-closure) requires all seven reviews, repairs, rechecks and the large five on the final candidate. Verified x86 presets, test labels and the package fixture against CMake. |
| P3 3d422f88 | UI, README and both driver guides agree with the monitor implementation, INF defaults and tracked files. The five driver binaries match the supplied digests. No guest installation claimed. |
| P4 bd43d2b2 | Archived 11 briefs, including three completed steps of open T106. Verified 87 staged paths against the intended transformations, including five T104 reference fixes. Only the current brief remains in proposals. |
| P5 749c1e83 | Repaired remaining references and three fragments, normalized another fragment's case and checked nine historical links against Git objects. The corrected TSV parses as 19 rows of eight fields. |
| P6 782e27a9 | Documentation structure, 23 governance fixtures and link detection passed. The complete checks label passed 19/19. CTest now registers 213 background and eight native cases. |
| P7 | Reconciled M9, hardware ownership, directory and dependency descriptions, documentation roles and outstanding items. Rechecked references, CTest inventory and build hygiene. |

The [remaining debt](../../../states/TODO.md) separates the VM boundary
repair from upstream shared package documentation. Neither belongs to the
approved documentation changes. The current architecture records the actual
edge without relaxing the constraint. No changes to product sources, shared
packages, guest data, user configuration, package binaries or XP inventory.

Qualification used the existing Ninja tree. The review checked the changed
CTest gates and their negative controls. No guest runtime suite, publication
or external URL availability claim is made for this Td.
