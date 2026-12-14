# T103 S3 three-way comparison

[File identities](m9-t103-s3-files.tsv) use SoftPC e127f509 directory order
and NTVDM64 911444610 working bytes. Match exact relative paths in the
host (430) and guest (4) against XP SP1 a2f6d7c93aa4f11efc51147566d5961c59a8ef89
under Source/XPSP1/NT/base/mvdm/softpc.new. Eight paths have no counterpart.
Same basenames in other XP directories are not equivalent baselines.
The 37 template pairs use byte-identical original trees and render.cmake.
Compare new against original exactly, never count generated C again.

[Point coordinates](m9-t103-s3-points.tsv) use Git no-index U0 without
rename detection after tools/mirror-projection.mjs selectedBodies on each
pair. Preserve binary bytes. Apply the six existing SoftPC disconnected
deletion exclusions by file and deleted text hash from the T102 S4 ledger.
Peer counts are comparative selected text, without claiming peer runtime
reachability. Each side lists physical XP start, local start, removal
and addition counts. Zero-length ranges use the preceding line.
Group intersecting XP intervals or insertions at the same gap. IDs restart
per file. Shared exact changes require identical ranges and text. Adjacent
insertions and alternate host surfaces need separate semantic review.

Of 471 pairs, 379 have no selected change on either side. The remaining
92 split into 55 both, 26 SoftPC alone and 11 peer alone. SoftPC contributes
781 sites (+2320/-2274), peer 585 (+1402/-1444). Across 911 coordinate
groups, 413 match, 37 differ, 329 are SoftPC only and 132 peer only.
SoftPC overall stays at 818 sites and 4952 lines including unmatched paths.

Each delivery includes cached x86 release and repeat, stale timestamp
rejection, both CPU profiles, both softpc32.exe destinations and their
verified SHA-256 below. Protected INIs and snapshots stay unchanged.
Recommendations concern source inspection. SoftPC tests exercise the
delivered implementation, without certifying speculative ports or peer builds.

## Build condition filter

Use existing release build inputs only. Check conditional selection with
temporary per-logical-line tokens in copies of the changed sources and
included headers. Use GCC -E from SoftPC compile_commands.json and MSVC
/EP with NTVDM64 worker flags for x86 SPC386 and SPC486. The x64 launcher
has no separate softpc.new CPU build. Probe deletions at the surviving
gap. Follow Compat includes back into the copied host headers. Templates
have no conditional arms and their generated units are in both build graphs.
Of 519 SoftPC and 328 peer non-template hunks before this filter, only
two lack a token hit. Keep nt_cga.c at XP 486 because debug.h still parses
six sub_note_trace4 arguments before discarding them. Skip peer nt_sbdsp.c
at XP 1294 (comment only). Count complete U0 spans for selected changes,
including formatting within a span. Skip all unchanged pairs.

## P1 base/bios/reset.c through base/ccpu386/c_oprnd.h

Files both/SoftPC/peer 7/1/2. SoftPC 58 (+97/-29), peer 67 (+156/-42).
Groups same/different/SoftPC/peer 30/7/21/30.

- reset.c drops the DOS mouse driver lifecycle only on standalone hardware. Keep NT guest driver registration separate. Both slave_bs.c copies must send EOI to the PIC command port, not the mask register.
- tape_io.c uses a full-width limit pointer in the peer PM descriptor branch. SoftPC selects CPU_30_STYLE there. Keep the peer correction with its descriptor provider and c_bsic.c DPMI binding, without porting the unused entry.
- c_bsic.h groups 1 and 2 declare the same IU32 c_getEFLAGS one blank line apart. Prefer the SoftPC placement next to getFLAGS on the next peer edit. Neither side should fall back to implicit int.
- c_debug.c and c_debug.h keep debug delivery pending independently of sticky DR6. c_intr.c must load the full new ESP across a stack switch. c_oprnd.h checks both ends of x87 operands through 94/108 bytes and preserves signed bit offsets and address wrapping.
- c_main.c 1–11, 13–17, 26–27, 31–47 and 50–68 separate standalone checkpoints, dispatch and debug retirement from NT event atomics, waits, hooks and exception unwinding. Keep FRAMES=20 on the standalone jump stack to match the prior NT depth. NT uses its thread stack. Groups 52–53 both consume a stale IRQ without vector dispatch. Group 10 increments an unused-result counter equivalently. Prefix spelling would align text without saving an XP edit. Keep 12, 18–25, 28–30 and 48–49 together for conditional EIP width, operand ordering and pending debug delivery. No joint rollback identified.

Passed 184 units and 17 checks. Both publications match be815dc01500f03714dae80c6a10482e9f335fa6131ee8e42cfa8c8a77f578d9.

## P2 base/ccpu386/c_page.c through base/ccpu386/ntthread.c

Files both/SoftPC/peer 5/3/2. SoftPC 45 (+76/-33), peer 34 (+270/-16).
Groups same/different/SoftPC/peer 11/4/30/19.

- c_page.c reports original linear addresses, widths and values for normal and split accesses. Moving this down to physical memory loses the guest address. c_tlb.c captures cached translations for standalone resume. Neither service belongs in the NT worker by default.
- c_tsksw.c group 2 is a peer adoption candidate. SET_DR in peer c_reg.h only assigns. Clearing LOCAL_BRK_ENABLE leaves c_debug.c instruction/data tables stale. Rebuild once with setup_breakpoints, as MOV_DR does. Reproduce T102 S4 P12 local versus global TSS switches on both peer profiles before accepting. Group 3 T-bit delivery already agrees modulo comment.
- c_xcptn.c needs all five peer brace pairs. XP unconditionally continues even when the protected-mode exception hook declines. Standalone excludes that hook. call.c needs full ESP for the same reason as c_intr.c.
- ccpusas4.c keeps width-aware physical bounds, CPL checks and VM word/dword results. Peer protected-selector returns fix IU8 truncation in an NT-only branch. External remap and guest range services follow peer ownership. No standalone import.
- cpu4gen.h has 13 peer signature candidates. Its IUH segment setter and IBOOL flag getter declarations disagree with ISM32 definitions in c_reg.c (unsigned int or int versus long in insignia.h). Match definitions even on ILP32 after checking peer callback types. fpu.c agrees on rounding before CVTFPHI64. Retain XP comment where present.
- mov.c should converge on SoftPC CR0_VALID_BITS filtering. SPC386 discards WP, so the peer needlessly evicts a warm translation. SPC486 needs the flush. See the warm-map and unchanged-write controls in the T102 S4 record near line 785.
- ntthread.c completion flags pair with NT exceptional unwinding and frame reuse in c_main.c. Do not introduce this second frame owner on standalone.

Passed 184 units and 17 checks. Both publications match 7b84f70022a3f2b7dd05d76ea5bcda4de7509e237e969029478d751d8ffc7449.
