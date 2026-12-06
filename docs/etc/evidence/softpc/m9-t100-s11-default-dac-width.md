# M9 T100 S11: BIOS default DAC width

Owner request: 在当前t任务准入新s修复这个bug.

Status: owner-accepted and closed; T100 remains open.
[Closure audit](../../../history/M9-T100-S11-default-dac-width.md) records the decision.
Baseline: 2a2bd54b. The [retained packet](../../../history/M9-T100-S11-default-dac-width.md#retained-admission-packet) records execution scope.
[Investigation](m9-t100-owner-decisions.md#win31-fullscreen-dos-text-dac-width-investigation)
proves six-bit default values interpreted under retained eight-bit C1.

## Requirement and convergence ledger

| Unit | Required outcome | Evidence |
| --- | --- | --- |
| BIOS tables0/1/2 | Six-bit default-table loading through existing C1 owner | Both widths: old fails, repaired passes all three tables |
| State preservation | Other C1 bits, Sequencer index and extension enable preserved | Both widths: unit passes |
| Guest eight-bit path | Explicit C1 writes still support full RGB | Both widths: unit passes |
| Win31 flow | Fullscreen text brightness across repeated window/fullscreen transitions | Both widths: focused runtime fixture passes |
| Delivery | Dual cached build/publication, full regression, self-review, commit/push | 392/392 full tests; this independent S11 P1 carries the reviewed delivery |

Production owner remains original BIOS initialization and original V7 port
handler. No new production state, API or alternate rendering path. Temporary
work is owned under build/t100-s11 and retired after promoting concise evidence.

## Implementation and focused evidence

The single production change in base/video/vga_vide.c:init_vga_dac uses
existing outb dispatch to clear only C1 bit0 before loading any BIOS default
table. It restores the sequencer index and extension enable. The original
V7 handler remains the sole owner of C1/width/mask updates; no direct derived
state write, new helper, ABI, guest selector or rendering compensation exists.
Existing conditional bodies remain intact; line control restores original
line149 immediately before the unchanged Macintosh conditional.

Before repair, both architectures failed the added unit assertion for
DAC_data_bits=6/mask3F and the real Win31 fixture observed gray2A2A2A and
white3F3F3F. The initial post-fix unit passed, while the integration assertion
caught a transitional frame on returning from windowed mode (grayC0C0C0,
whiteFF3F3F). That fixture was corrected to wait for both mode and palette
within its existing ten-second deadline, instead of failing on the first
mode notification. Persistent wrong colours still fail and report the last
palette. This is a test-observation correction, not an additional production
change or a relaxed expected colour.

The unit covers all three default tables with V7 extensions initially enabled
and disabled, preservation of C1 bits7:1 and selected index, six-bit write
masking, explicit eight-bit reentry, and the BIOS mode-set caller. Existing
VGA tests also cover six/eight-bit rendered colours and snapshot reconstruction.
The runtime fixture verifies actual fullscreen text RGB A8A8A8/FCFCFC during
COMMAND launch and repeated Alt+Enter transitions, then return to the desktop.

## Similar-issue sweep and actual-change review

Search: rg for init_vga_dac calls and assignments to DAC_data_bits and
DAC_data_mask across src/app-softpc. Exactly three production callers, all
low_set_mode branches selecting tables0/1/2, converge on the repaired helper.
vga_init already resets C1/width/mask; the C1 port handler updates all three;
snapshot replay restores the saved register through that handler. These paths
retain distinct bootstrap, explicit guest programming and restore duties.
No other default-table initialization bypass was found in this searched scope.
A permanent behavioural regression is used instead of a brittle source-text
gate for this state-transition defect.

Against 2a2bd54b, git diff --numstat -- src test counts one production path
+17/-0 and two test paths +43/-2 (net+41). The preserved mirror grows by one
local patch location, +17/-0 including guard/comment/line control; unchanged
upstream/subset hashes and an updated local hash keep that difference visible.
No firmware, shared package, Compat, Machine, INI, guest media or snapshot
schema changes. The original port implementation remains the only state owner.

## Published artifact identity

Full cached dual builds passed without compiler warnings. Publication verified
embedded timestamps Dec 6 2026 12:29:22 (x64) and 12:29:26 (x86).
The owner's external x64 test location received the identical executable;
no INI or media file accompanied publication.

| Artifact | SHA-256 |
| --- | --- |
| softpc64.exe | aede50ba293f6e2ba5acfc519a5f9ddeb02f5a4eb609c4a3e314dec6d487ffda |
| softpc32.exe | 02e4acd2dd087677e5882365274da81ff70c6673c50c8302f11e2198318bee99 |

Focused tests passed 2/2 on each architecture after the observation fix.
Original-source diagnostic mappings for the Macintosh exclusions, table switch
and DAC loading loop were compared with HEAD and remain identical. The mirror
manifest gate verifies all472 local bodies; documentation governance passes.

## Full qualification and executor audit

| Architecture | Background | Native desktop/audio | Result |
| --- | --- | --- | --- |
| x64 | 188/188, 151.59 seconds | 8/8, 17.89 seconds | 196/196 |
| x86 | 188/188, 133.56 seconds | 8/8, 16.43 seconds | 196/196 |

Both full suites passed on their first qualification attempt, including the
corrected Win31 colour observation and all package Console tests. No retry
was needed for the separately recorded Console-startup debt. Prior deliberate
negative controls and the initial transitional-frame test failure are recorded
above and are not represented as successful first-attempt focused tests.

Actual production/test diffs were reviewed against the owner request and
packet: one BIOS default-table state transition, no second renderer or state
owner, no original media edits, and no unrelated implementation. State
preservation and explicit eight-bit reentry are asserted; real Win31 mode
roundtrips prove the visible colour contract. Tests and both publications
travel with this independent S11 P1. Disposable scripts/logs are retired after
all owned jobs exit, with cleanup preview/apply/check. At P1 delivery, owner manual acceptance
was pending; that delivery did not claim S11 or T100 closed. S10's prior delivered
investigation is retained without deciding its acceptance.
