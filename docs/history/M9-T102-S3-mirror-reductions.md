# M9 T102 S3 mirror reductions

The owner accepted the delivered work and closed S3 on 2026-12-12:

> 好，验收通过，收口S3，保持T102开放。

T102 remains open. This closes S3 only and admits no subsequent subtask.
The shared T102 proposal remains available for its earlier S1/S2 evidence;
[CURRENT](../states/CURRENT.md) is the sole current task authority.

## Scope and completion review

The original admission requested the three verified reductions and further
investigation of snapshot fields and C-VID continuations. The owner then
extended S3 with six remaining host questions, and approved joint review and
large-five delivery of the pending source and documentation changes.

Review covered the actual P1 `f2293537` and P2 `370548ee` changes against
the admitted request, the fixed XP baseline and their retained evidence.
The finite scope and dispositions are:

| Requested work | Accepted result and evidence |
| --- | --- |
| Three initial reductions | Restored XP text-scroll rectangle, calibration placement and DMA split condition while retaining the required split size. [P1 evidence](../history/M9-T102-S3-mirror-reductions-proposal.md#s3-p1-evidence). |
| Snapshot ownership | Removed two unused PIC archive fields and the keyboard alias; retained the active IRQ field. SCPA conversion and supplied-image round trips were verified. |
| C-VID continuations | Investigated all 17 calls in 12 rules, including five mixed addressing sites. Paired timings support retaining local transfers; no template changes. [Measurements](../etc/evidence/softpc/m9-t102-s3-continuations.tsv). |
| VGA #2 and #4 | Restored three XP lines' absence after 224 paired register-driven cases and 30 further boundary/transition pairs. |
| VGA #7 | Retained the effective source-height bound, supported by actual sequential-addressing requests exceeding the source extent. |
| MIDI #15 | Retained Compat/Lib initialization ownership. A tested forwarding initializer saved ten lines but added four sites and an unnecessary forwarding entry. |
| MIDI #30 | Restored XP modulo on the bounded short-message path. No ring-buffer prototype ships. |
| DSP #28 | Restored initialization block placement and removed redundant rebinding after in-place DMA archive restore. |
| Pending docs and fixture | Accepted product-boundary clarification and evidence records; corrected only the two VGA painters' out-of-contract synthetic requests. [P2 review](../history/M9-T102-S3-mirror-reductions-proposal.md#p2-joint-review-and-reductions). |

The separately reproduced VGA pitch/partial-update issue remains in
[TODO](../states/TODO.md), with an owner and admission trigger. It is outside
these restorations; this closure does not claim that issue was repaired.

## Verification and delivery

P2 passed the full cached x86 build and unchanged repeat, with SPC386 and
SPC486 profiles. All 182 unit tests and all 15 integration tests passed without
skips. All 16 governance checks passed; the cleanup selftest needed an
unsandboxed rerun to create its temporary directory junction. The initial
VGA fixture failure and its correction are retained in the P2 evidence.

Both published softpc32.exe copies have SHA-256
`b63669dbd35856ca228b08bcbd02b5d6ad9c3f08c4f5bce47f9e16a70f2d0392`.
INI files remained unchanged. Source, publication and evidence were committed
and pushed before owner acceptance. Completed scratch was removed and the
global build-residue check passed.

Using the existing selected-body XP projection, excluding #error bodies and
counting templates once: P1 removed six U0 sites and 24 changed lines; P2
removed three U0 sites and eleven lines. S3 therefore removes nine sites and
35 lines. The accepted baseline is 894 U0, +3528/-3723 (7251 changed lines),
615 U3, across 480 paths with 89 differing paths. This counts XP differences,
not the size of mirror source files.

The closure commit changes documentation only. It does not rebuild or replace
the accepted executable, modify source or tests, or close T102.
