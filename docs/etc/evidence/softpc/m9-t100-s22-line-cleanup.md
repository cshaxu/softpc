# T100 S22 P2: redundant mirror line controls

Baseline: SoftPC d20d69d2a1afbaf34f7d4e4994c22c53f78fc05e; XP `a2f6d7c93aa4f11efc51147566d5961c59a8ef89`; NTVDM64 21c171e43934c214d0b9ee87ef242dc6a9c3a114. NTVDM64 was read only.

The current token-similarity screen found 61 files, not the earlier historical 57. This is a candidate screen, not equivalence proof: it removes comments, whitespace and line/error directives but preserves other tokens. All 61 are accounted for below. Broader scanning found the same redundant-line class outside that screen.

Only numeric line controls followed solely by whitespace to EOF, or by whitespace and another numeric line control, were removed. Exact XP directives were protected. No conditional body, error directive, comment, padding or executable statement changed. Conditional identity candidates were retained because an earlier line directive need not execute in every configuration.

## Candidate dispositions

| File | Disposition |
| --- | --- |
| `base/bios/equipmnt.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/bios/mem_size.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/bios/rom_basc.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/bios/slave_bs.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/ccpu386/c_bsic.h` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/ccpu386/c_debug.h` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/ccpu386/c_main.h` | Remove only proven redundant line controls; retain remaining configuration/comment differences. |
| `base/ccpu386/c_mem.h` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/ccpu386/c_oprnd.h` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/ccpu386/c_page.h` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/ccpu386/c_reg.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/ccpu386/c_reg.h` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/ccpu386/c_seg.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/ccpu386/c_stack.c` | Remove only proven redundant line controls; retain remaining configuration/comment differences. |
| `base/ccpu386/c_stack.h` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/ccpu386/c_tsksw.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/ccpu386/c_xfer.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/ccpu386/c_xtrn.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/ccpu386/ccpupig.h` | Remove only proven redundant line controls; retain remaining configuration/comment differences. |
| `base/ccpu386/ccpusas4.h` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/ccpu386/in.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/ccpu386/iret.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/ccpu386/lldt.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/ccpu386/mov.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/ccpu386/out.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/ccpu386/ret.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/ccpu386/shld.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/ccpu386/shrd.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/comms/rs232_io.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/cvidc/j_c_lang.h` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/disks/gfi.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/inc/cga.h` | Remove only proven redundant line controls; retain remaining configuration/comment differences. |
| `base/inc/cpu_vid.h` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/inc/debug.h` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/inc/dsktrace.h` | Remove only proven redundant line controls; retain remaining configuration/comment differences. |
| `base/inc/egagraph.h` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/inc/egamode.h` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/inc/equip.h` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/inc/gendrvr.h` | Remove only proven redundant line controls; retain remaining configuration/comment differences. |
| `base/inc/gispsvga.h` | Remove only proven redundant line controls; retain remaining configuration/comment differences. |
| `base/inc/gmi.h` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/inc/gvi.h` | Remove only proven redundant line controls; retain remaining configuration/comment differences. |
| `base/inc/host.h` | Remove only proven redundant line controls; retain remaining configuration/comment differences. |
| `base/inc/host_sas.h` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/inc/hunter.h` | Remove only proven redundant line controls; retain remaining configuration/comment differences. |
| `base/inc/keyba.h` | Remove only proven redundant line controls; retain remaining configuration/comment differences. |
| `base/inc/mouse.h` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/inc/vgaports.h` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/inc/yoda.h` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/system/dummy_nt.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/video/cga.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/video/ega_dmmy.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/video/ega_writ.c` | Remove only proven redundant line controls; retain remaining configuration/comment differences. |
| `base/video/egawrtm0.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `base/video/gvi.c` | Remove only proven redundant line controls; retain remaining configuration/comment differences. |
| `base/video/vga_vide.c` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `host/inc/host_hfx.h` | Remove only proven redundant line controls; retain remaining configuration/comment differences. |
| `host/inc/host_rrr.h` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `host/inc/nt_cga.h` | Remove only proven redundant line controls; retain remaining configuration/comment differences. |
| `host/inc/nt_event.h` | Retain: no redundant line control under the admitted proof; no token-similarity-based rewrite. |
| `host/inc/nt_fulsc.h` | Remove only proven redundant line controls; retain remaining configuration/comment differences. |

## Complete removal ledger

Line numbers below are physical lines in the frozen SoftPC baseline. EOF has no later source-location consumer; overridden directives have no intervening token or conditional and their final directive remains unchanged. This also preserves the next retained token's logical location.

| File | Removed baseline lines and proof |
| --- | --- |
| `base/bios/reset.c` | 1021 (EOF) |
| `base/bios/tape_io.c` | 339 (EOF) |
| `base/ccpu386/c_main.h` | 214 (EOF) |
| `base/ccpu386/c_page.c` | 693 (EOF) |
| `base/ccpu386/c_stack.c` | 558 (EOF) |
| `base/ccpu386/c_tlb.c` | 921 (EOF) |
| `base/ccpu386/ccpupig.h` | 15 (EOF) |
| `base/comms/com.c` | 839 (overridden) |
| `base/comms/printer.c` | 179 (overridden), 315 (overridden), 493 (overridden), 893 (EOF) |
| `base/disks/diskbios.c` | 289 (overridden), 1298 (EOF) |
| `base/disks/floppy.c` | 3327 (EOF) |
| `base/disks/floppy_i.c` | 339 (EOF) |
| `base/inc/bios.h` | 391 (EOF) |
| `base/inc/cga.h` | 90 (EOF) |
| `base/inc/cpu4.h` | 108 (EOF) |
| `base/inc/dsktrace.h` | 102 (EOF) |
| `base/inc/egaports.h` | 78 (EOF) |
| `base/inc/egavideo.h` | 119 (EOF) |
| `base/inc/floppy.h` | 566 (EOF) |
| `base/inc/gendrvr.h` | 29 (EOF) |
| `base/inc/gfx_upd.h` | 322 (EOF) |
| `base/inc/gispsvga.h` | 26 (EOF) |
| `base/inc/gvi.h` | 324 (EOF) |
| `base/inc/host.h` | 60 (EOF) |
| `base/inc/hunter.h` | 20 (EOF) |
| `base/inc/ica.h` | 227 (EOF) |
| `base/inc/keyba.h` | 38 (EOF) |
| `base/inc/rs232.h` | 173 (overridden), 249 (overridden), 307 (overridden) |
| `base/inc/sas.h` | 810 (EOF) |
| `base/inc/timer.h` | 127 (EOF) |
| `base/inc/timeval.h` | 66 (EOF) |
| `base/inc/video.h` | 292 (EOF) |
| `base/keymouse/keyba.c` | 2719 (overridden), 2819 (EOF) |
| `base/keymouse/keybd_io.c` | 1709 (EOF) |
| `base/support/ios.c` | 953 (EOF) |
| `base/support/time_day.c` | 798 (EOF) |
| `base/system/ica.c` | 2089 (EOF) |
| `base/system/illegalp.c` | 183 (EOF) |
| `base/system/quick_ev.c` | 1757 (EOF) |
| `base/video/ega_read.c` | 496 (overridden), 765 (EOF) |
| `base/video/ega_vide.c` | 127 (overridden), 640 (overridden), 760 (overridden), 1861 (overridden), 1887 (overridden) |
| `base/video/ega_writ.c` | 162 (overridden), 582 (EOF) |
| `base/video/gfx_updt.c` | 4131 (EOF) |
| `base/video/gvi.c` | 343 (EOF) |
| `base/video/vga_mode.c` | 569 (EOF) |
| `base/video/video.c` | 147 (overridden), 933 (overridden), 966 (overridden), 1373 (overridden), 1404 (overridden), 2251 (overridden) |
| `base/video/video_io.c` | 78 (EOF) |
| `host/inc/host_hfx.h` | 23 (EOF) |
| `host/inc/nt_cga.h` | 26 (EOF) |
| `host/inc/nt_fulsc.h` | 198 (EOF) |
| `host/src/nt_cga.c` | 622 (EOF) |
| `host/src/nt_ega.c` | 1663 (EOF) |
| `host/src/nt_graph.c` | 2456 (EOF) |
| `host/src/nt_sound.c` | 394 (EOF) |
| `host/src/nt_vga.c` | 1663 (EOF) |

## Measured differences

Counts use LF-normalized `git diff --no-index --numstat` against the fixed XP blob over exactly the 55 changed files. The NTVDM64 comparison covers 54 same-path counterparts: quick_ev.c has no such counterpart and is excluded from that subtotal. Unchanged files contribute zero delta. Raw counts include exclusion scaffolding; they do not claim fewer behavioral patches.

| Comparison | Before + / - | After + / - |
| --- | --- | --- |
| XP to SoftPC | 4639 / 27798 | 4566 / 27798 |
| NTVDM64 to SoftPC | 12275 / 35879 | 12203 / 35879 |

Production change: 55 files, +0/-73. Tests: +0/-0. Existing compact exclusions and all actual repairs remain.

## Qualification and self-review

Both cached full builds completed successfully. All 1,778 pre-existing object
files were SHA-256 compared: 1,776 are byte-identical; only the two mandatory
emulator-product composition timestamp objects changed. The x86 and x64 mirror
and documentation gates, including their selftests, pass 8/8. All 73 deletions
were independently replayed against the frozen Git baseline and checked for
their EOF/overridden predicate; the resulting bytes match the worktree after
newline normalization. No added code, changed error directive or changed
condition was found. The existing mirror CRLF convention is retained.
As a deliberate excluded-configuration negative check, preprocessing the real
old and new ccpupig.h with PIG defined rejects both at line 13, column 2 with
the same error message. This focused check is not an exhaustive unsupported-
configuration matrix; all error directives themselves remain byte-identical.

The owner-approved small delivery does not repeat P1's 424-case runtime suite
or claim new manual guest acceptance. This is justified by identical runnable
objects, not merely successful compilation. Timestamp checks pass on both
published EXEs, and publication verifies their SHA-256 values:

| EXE | Compiler timestamp | SHA-256 |
| --- | --- | --- |
| softpc32.exe | Dec 11 2026 11:31:44 | 7bba8a7054925c50430723bbbd5727effb43c575a29d7c5134123926715e962c |
| softpc64.exe | Dec 11 2026 11:33:35 | a31f9cef2c854c4159519f35e97ce256bf9c909f7a3fcd9bcffa2287ea12ab16 |

There is no new implementation, state, shared-component change or runtime path.
The manifest records the 55 reviewed new file identities. Meaningful repair
comments, effective line mappings and compact excluded bodies are retained.

## Read-only alignment advice for NTVDM64

- Prefer XP placement for original whitespace and comments. SoftPC c_bsic.h already retains the original surrounding placement.
- Keep short compressed exclusions where padding would add dozens of empty lines; ccpupig.h is the clearest example. Retain effective line controls and XP-authored directives.
- Keep project-specific registration identifiers in the ledger, not shared explanatory comments (for example c_tsksw.c).
- A common neutral unsupported-configuration diagnostic can be agreed separately; this delivery does not churn existing error wording or erase genuinely different supported branches.
- Keep meaningful DR6 and CHAIN2 explanations. Removing all comments is not an audit method.
